/*============================================================================*/
/*                                                                            */
/*                            C O P Y R I G H T                               */
/*                                                                            */
/*                       (C) Copyright 2006-2024 by                           */
/*                              Yang Guojun                                   */
/*                           All Rights Reserved                              */
/*                                                                            */
/*      The author assumes no responsibility for the use or reliability of    */
/*      his software.                                                         */
/*                                                                            */
/*============================================================================*/
////////////////////////////////////////////////////////////////////////////////
//                                  版权申明                                  //
//                         版权所有(C)2006-2024，杨国君                       //
//                                保留所有权利                                //
////////////////////////////////////////////////////////////////////////////////
/* ############################################################################################################################## */

//#include "StdAfx.h"
#include <windows.h>
#include "TDPlotImpl.h"
#include "Axis3Dimpl.h"
#include "GlFont.h"

using namespace NsCChart;

CTDPlotImpl::CTDPlotImpl(HWND hWnd)
{
	AddAxes();
	InitializeOpenGL(hWnd);
	m_hWnd = hWnd;

	// [P1-B/P2] Static-geometry cache starts empty; built lazily on first draw.
	m_bStaticGeomValid = false;
	m_nStaticGeomGen = 0;
}

CTDPlotImpl::~CTDPlotImpl()
{
	FinallizeOpenGL();
	DeleteAxes();
}

void	CTDPlotImpl::FinallizeOpenGL()
{
	// [P1-B/P1-C] Invalidate RC-bound caches before the context is torn down. The
	// display lists are released by the driver when the RC dies; we only drop our
	// references (via OnGLContextLost) so a later draw rebuilds them in the new RC.
	OnGLContextLost();
	CTDPlot::FinallizeOpenGL();
}

void	CTDPlotImpl::OnGLContextLost()
{
	// [P1-C] Glyph display lists are RC-bound; drop them so we never call a dead list.
	m_glTitleFont.InvalidateGlyphCache();
	// [P1-B/P2] Release the static-geometry VBO/VAO (RC-bound GPU resource) and
	// force a rebuild on the next draw.
	TDGL().FreeCaptured(m_capturedStatic);
	// Bump the RC generation so both the static-geometry cache and the
	// per-dataset line-geometry cache (in CTDLinePlotImpl) rebuild on next draw.
	++m_nRCGen;
	m_bStaticGeomValid = false;
}

void	CTDPlotImpl::CopySettings(const CTDPlotImpl *src)
{
	CTDPlot::CopySettings(src);
	CPlotBasicImpl::CopySettings(src);
	CRanges3DImpl<CTDPlotImpl>::CopySettings(src);
	// [P1-A] Do not tear down and recreate the GL context when the target window
	// is unchanged: recreating the RC discards every display list / texture for no
	// reason. Only rebuild when the HWND actually changes (or no RC exists yet).
	if(m_hWnd != src->m_hWnd || m_hGLRC == NULL)
	{
		m_hWnd = src->m_hWnd;
		FinallizeOpenGL();
		InitializeOpenGL(m_hWnd);
	}
	else
	{
		m_hWnd = src->m_hWnd;
	}
}

void	CTDPlotImpl::CopyAll(const CTDPlotImpl *src)
{
	CTDPlot::CopyAll(src);
	CPlotBasicImpl::CopyAll(src);
	CRanges3DImpl<CTDPlotImpl>::CopyAll(src);
	// [P1-A] See CopySettings: only rebuild the GL context if the HWND changed.
	if(m_hWnd != src->m_hWnd || m_hGLRC == NULL)
	{
		m_hWnd = src->m_hWnd;
		FinallizeOpenGL();
		InitializeOpenGL(m_hWnd);
	}
	else
	{
		m_hWnd = src->m_hWnd;
	}
}

void	CTDPlotImpl::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForTDPlotImpl);

	CTDPlot::Serialize(ar);
	CPlotBasicImpl::Serialize(ar);
	CRanges3DImpl<CTDPlotImpl>::Serialize(ar);

	if(m_hWnd)
	{
		// [P1-A] Only (re)create the GL context if one does not already exist.
		// Destroying+recreating on every deserialize discards GPU resources for
		// no benefit; the per-frame state is rebuilt in InitEnv/FinalDraw anyway.
		if(m_hGLRC == NULL)
		{
			InitializeOpenGL(m_hWnd);
		}
	}
	
}

void	CTDPlotImpl::FinalDraw( HDC hDC, const RECT &destRect )
{
	if(!hDC)
	{
		CGlobal::SetLastError(_TEXT("HDC for Drawing is null."));
		return;
	}

	TDGL().Enable(GL_CULL_FACE);
	TDGL().CullFace(GL_FRONT);
	TDGL().Enable(GL_DEPTH_TEST);
	TDGL().DepthFunc(GL_LEQUAL);
	TDGL().Clear(GL_DEPTH_BUFFER_BIT);

	TDGL().Hint(GL_LINE_SMOOTH_HINT, GL_NICEST);

	TDGL().CheckErr("base-afterHint"); // [DEBUG] surface any setup-phase GL error

	double xRange[2], yRange[2], zRange[2];
	GetPlotRange(xRange, yRange, zRange);
	SetLastPlotRange(xRange, yRange, zRange);

	EraseBkgnd(hDC, destRect);
	// [DIAG] Scan a horizontal line of pixels IMMEDIATELY after the colour clear
	// (before any geometry) to decide if the clear covered the whole window or a
	// sub-strip. The red channel of each sample is logged at 0..100% of width.
	{
		char ll[300]; int n=0; n+=_snprintf(ll+n,300-n,"[TDGL] POSTCLEAR R@x%:");
		GLint vp[4]; glGetIntegerv(GL_VIEWPORT, vp);
		for(int fx=0; fx<=10; ++fx){
			int x = (int)(vp[2]*fx/10.0f);
			unsigned char p[4]={0};
			glReadPixels(x, vp[3]/2, 1,1, GL_RGBA, GL_UNSIGNED_BYTE, p);
			n+=_snprintf(ll+n,300-n," %d",(int)p[0]);
		}
		TDGL().LogText(ll);
	}
	m_fStretchFactor = m_bStretch?(Width(destRect)/(GLfloat)(Height(destRect)!=0?Height(destRect):1)):1.0f;
	InitFrameLength();

	SetProjection( abs(Width(destRect)), abs(Height(destRect)) );
		
	InitialTransform();
	TDGL().Scalef(1.0f, 1.0f, m_fZCompressFactor);

	// [P1-C] Keep the persistent title-font glyph cache in sync with the public
	// title LOGFONT before any text is drawn.
	EnsureTitleFont();

	// [P1-B/P2] Axes frame + grids are cached into a VBO (rebuilt only when the
	// geometry signature or the RC generation changes) and replayed every frame.
	DrawStaticGeometry(xRange, yRange, zRange);

	// [P2-5] Text (axis labels / ticks / title) is drawn by the rewritten GlFont
	// through the TDGL shader pipeline (texture-atlas quads), so no fixed-function
	// boundary is needed here. The shader stays bound from the static-geometry draw.
	DrawAxisLabel();
	DrawAxisTick(xRange, yRange, zRange);
	
	if(m_bTitleShow)DrawTitle();
	
	TDGL().CheckErr("base-afterTitle"); // [DEBUG] did the base draw phase introduce an error?


	//m_rctLastClientRect = destRect;
	SetLastClientRect(destRect);
}

void	CTDPlotImpl::EraseBkgnd( HDC hDC, RECT destRect )
{
	// [P2-FIX] Clear the WHOLE window. glClear is limited by the scissor box (off
	// here) but the resulting colour/contents are only meaningful across the area
	// the GL drawable actually covers; force a full-window viewport so the colour
	// clear unambiguously owns every pixel (and any OS/GDI background bleed from a
	// prior frame is overwritten). This also makes the clear independent of the
	// call order relative to SetProjection.
	TDGL().SetViewport(0, 0, abs(Width(destRect)), abs(Height(destRect)));
	TDGL().ClearColor(m_fvBkgndColor[0], m_fvBkgndColor[1], m_fvBkgndColor[2], 0.0f);
	TDGL().Clear(GL_COLOR_BUFFER_BIT);
	// [DIAG] scissor state at the moment of the colour clear — if a scissor box is
	// active here it would confine the clear (and subsequent draws) to a sub-rect.
	{
		GLboolean sE = glIsEnabled(GL_SCISSOR_TEST);
		GLint sbox[4] = {0,0,0,0}; glGetIntegerv(GL_SCISSOR_BOX, sbox);
		char sl[200]; _snprintf(sl,200,"[TDGL] ERASE sciOn=%d sciBox=[%d,%d,%d,%d]",
			(int)sE, sbox[0],sbox[1],sbox[2],sbox[3]);
		TDGL().LogText(sl);
	}
}

void	CTDPlotImpl::SetProjection(int cx, int cy)
{
	int	w = cx;
	int h = cy;
	
	GLfloat fRange = m_fProjectionRange;
	
	if(h == 0) h = 1;
	if(w == 0) w = 1;

	// [P2-FIX] Aspect MUST be computed in floating point: w and h are ints, so the
	// classic (w>h)?(w/h):(h/w) does integer division (1264/676 -> 1), forcing
	// aspect=1 and stretching the scene horizontally to fill the window.
	float fAspect = (w>h) ? (float)w/(float)(h>0?h:1) : (float)h/(float)(w>0?w:1);

	// [DIAG] Log the actual ortho inputs so the 45x-bounds anomaly can be pinned
	// to m_pfLen/m_fZoomFactor/m_fStretchFactor/w/h.
	{
		char dl[256]; _snprintf(dl,256,"[TDGL] SetProjection w=%d h=%d aspect=%.3f pfLen0=%.4f pfLen1=%.4f zoom=%.4f stretch=%.4f bStretch=%d projRange=%.3f",
			w,h,fAspect,
			(float)m_pfLen[0],(float)m_pfLen[1], (float)m_fZoomFactor, (float)m_fStretchFactor, (int)m_bStretch, (float)m_fProjectionRange);
		TDGL().LogText(dl);
	}

	TDGL().SetViewport(0, 0, w, h);
	TDGL().MatrixMode(TD_PROJECTION);
	
	TDGL().LoadIdentity();
	if(m_bPerspective)
	{
		TDGL().Perspective(m_fFovy, fAspect, m_fZNear, m_fZFar);
	}
	else
	{
		TDGL().Ortho(-m_pfLen[0]/m_fZoomFactor*(w>h?(float)w/(float)h:1.0f), m_pfLen[0]/m_fZoomFactor*(w>h?(float)w/(float)h:1.0f), -m_pfLen[1]/m_fZoomFactor*(h>w?(float)h/(float)w:1.0f), m_pfLen[1]/m_fZoomFactor*(h>w?(float)h/(float)w:1.0f), 1.0f, 1.0f+m_fProjectionRange);
// 		if( w <= h )
// 		{
// 			glOrtho(-m_pfLen[0]/m_fZoomFactor, m_pfLen[0]/m_fZoomFactor, -m_pfLen[1]/m_fZoomFactor*h/w, m_pfLen[1]/m_fZoomFactor*h/w, 1.0f, 1.0f+m_fProjectionRange);
// 		}
// 		else
// 		{
// 			glOrtho(-m_pfLen[0]/m_fZoomFactor*w/h, m_pfLen[0]/m_fZoomFactor*w/h, -m_pfLen[1]/m_fZoomFactor, m_pfLen[1]/m_fZoomFactor, 1.0f, 1.0f+m_fProjectionRange);
// 		}
	}
	TDGL().MatrixMode(TD_MODELVIEW);
	TDGL().LoadIdentity();
}

void	CTDPlotImpl::InitialTransform()
{
	TDGL().Translatef(m_pfOffset[0], m_pfOffset[1], m_pfOffset[2]);
	TDGL().Translatef(-m_pfLen[0]/2.0f*m_fStretchFactor, -m_pfLen[1]/2.0f, -1.0f-m_fProjectionRange/2.0f);

	// [P1-E] apply the view-orientation quaternion (replaces the 3 Euler glRotatef).
	// TDQuatDefault() builds the identical Rx*Rz*Ry matrix, so the initial view is
	// unchanged; the quaternion only changes the (gimbal-lock-free) orbit interaction.
	GLfloat mRot[16];
	TDQuatToMatrix(m_qRot, mRot);
	TDGL().MultMatrixf(mRot);
}

void	CTDPlotImpl::InitFrameLength()
{
	m_pfLen[0] = 10.0f/m_fStretchFactor;
	m_pfLen[1] = 10.0f;
	m_pfLen[2] = 10.0f;
}

/* [WGRAD] Draw one axis wall as a stack of flat-colour strips (subtle
   vertical gradient) instead of a single flat quad. Each strip is its own
   Begin/End group, so the [P2] replay path delivers one uniform colour per
   strip - the only reliable per-primitive colour channel for GL_TRIANGLES
   on the AMD Radeon 610M driver. Gradient runs from 0.78*base at the wall's
   low edge to 1.05*base (clamped to 1) at its high edge. */
static void TDDrawGradientWall(int axis, float lenA, float lenGrad,
                               const float base[4])
{
	const int nStrips = 12;
	float bot[3] = { base[0]*0.78f, base[1]*0.78f, base[2]*0.78f };
	float top[3] = { base[0]*1.05f, base[1]*1.05f, base[2]*1.05f };
	for(int ci = 0; ci < 3; ++ci) if(top[ci] > 1.0f) top[ci] = 1.0f;
	for(int s = 0; s < nStrips; ++s)
	{
		float t0 = (float)s/(float)nStrips, t1 = (float)(s+1)/(float)nStrips;
		float tm = 0.5f*(t0+t1);
		TDGL().Color3f(bot[0] + (top[0]-bot[0])*tm,
		               bot[1] + (top[1]-bot[1])*tm,
		               bot[2] + (top[2]-bot[2])*tm);
		float g0 = t0*lenGrad, g1 = t1*lenGrad;
		TDGL().Begin(TD_QUADS);
		if(axis == 0)          /* XY floor (z=0): x in [0,lenA], grad along y */
		{
			TDGL().Vertex3f(0.0f, g0, 0.0f);
			TDGL().Vertex3f(lenA, g0, 0.0f);
			TDGL().Vertex3f(lenA, g1, 0.0f);
			TDGL().Vertex3f(0.0f, g1, 0.0f);
		}
		else if(axis == 1)     /* YZ wall (x=0): y in [0,lenA], grad along z */
		{
			TDGL().Vertex3f(0.0f, 0.0f, g0);
			TDGL().Vertex3f(0.0f, lenA, g0);
			TDGL().Vertex3f(0.0f, lenA, g1);
			TDGL().Vertex3f(0.0f, 0.0f, g1);
		}
		else                   /* ZX wall (y=0): x in [0,lenA], grad along z */
		{
			TDGL().Vertex3f(0.0f, 0.0f, g0);
			TDGL().Vertex3f(0.0f, 0.0f, g1);
			TDGL().Vertex3f(lenA, 0.0f, g1);
			TDGL().Vertex3f(lenA, 0.0f, g0);
		}
		TDGL().End();
	}
}

void	CTDPlotImpl::DrawFrame()
{
	TDGL().PushMatrix();
	/* [WGRAD-FIX3] Lift every frame line off its wall plane (into the box),
	   same epsilon as the grid lines. With DepthFunc(GL_LEQUAL) the wall
	   quads - really rendered since [WGRAD-FIX2] - otherwise overwrite the
	   coplanar frame lines: the Z axis, lying on the shared edge of the two
	   visible walls, was completely eaten. */
	const float fx = 0.002f * m_pfLen[0];
	const float fy = 0.002f * m_pfLen[1];
	const float fz = 0.002f * m_pfLen[2];
	//Draw axes start and end points	
	TDGL().PointSize(10.0f);
	TDGL().Color3f(1.0f, 0.0f, 0.0f);
	TDGL().Begin(TD_POINTS);
		TDGL().Vertex3f(m_pfLen[0], 0.0f, 0.0f);
	TDGL().End();
	TDGL().Color3f(0.0f, 1.0f, 0.0f);
	TDGL().Begin(TD_POINTS);
		TDGL().Vertex3f(0.0f, m_pfLen[1], 0.0f);
	TDGL().End();
	TDGL().Color3f(0.0f, 0.0f, 1.0f);
	TDGL().Begin(TD_POINTS);
		TDGL().Vertex3f(0.0f, 0.0f, m_pfLen[2]);
	TDGL().End();
	TDGL().Color3f(0.0f, 0.0f, 0.0f);
	TDGL().Begin(TD_POINTS);
		TDGL().Vertex3f(0.0f, 0.0f, 0.0f);
	TDGL().End();
//	
	// Draw the axis lines
	TDGL().Begin(TD_LINES);
	TDGL().Color4fv(m_fvFrameColor);
	// the three axis line
	TDGL().Vertex3f(0.0f, fy, fz);
	TDGL().Vertex3f(m_pfLen[0], fy, fz);
	
	TDGL().Vertex3f(fx, 0.0f, fz);
	TDGL().Vertex3f(fx, m_pfLen[1], fz);
	
	TDGL().Vertex3f(fx, fy, 0.0f);
	TDGL().Vertex3f(fx, fy, m_pfLen[2]);
	
	// others
	TDGL().Vertex3f(m_pfLen[0], 0.0f, fz);
	TDGL().Vertex3f(m_pfLen[0], m_pfLen[1], fz);
	
	TDGL().Vertex3f(m_pfLen[0], fy, 0.0f);
	TDGL().Vertex3f(m_pfLen[0], fy, m_pfLen[2]);
	
	TDGL().Vertex3f(0.0f, m_pfLen[1], fz);
	TDGL().Vertex3f(m_pfLen[0], m_pfLen[1], fz);
	
	TDGL().Vertex3f(fx, m_pfLen[1], 0.0f);
	TDGL().Vertex3f(fx, m_pfLen[1], m_pfLen[2]);
	
	TDGL().Vertex3f(0.0f, fy, m_pfLen[2]);
	TDGL().Vertex3f(m_pfLen[0], fy, m_pfLen[2]);
	
	TDGL().Vertex3f(fx, 0.0f, m_pfLen[2]);
	TDGL().Vertex3f(fx, m_pfLen[1], m_pfLen[2]);
	TDGL().End();
	
	// Draw the outer frame
	GLfloat color[4];
	TDGL().GetFloatv(GL_CURRENT_COLOR, color);
	TDGL().Color4fv(m_fvAxisPlaneColor);
	GLfloat	lineWidth;
	TDGL().GetFloatv(GL_LINE_WIDTH, &lineWidth);
	TDGL().LineWidth(2.0f);
	if(m_bShowXYFrame)
	{
		TDGL().Normal3f(0.0f, 0.0f, 1.0f);
		/* [WGRAD] floor: subtle gradient along +y (away from the origin
		   corner, toward the viewer side) */
		TDDrawGradientWall(0, m_pfLen[0], m_pfLen[1], m_fvAxisPlaneColor);
	}
	if(m_bShowYZFrame)
	{
		TDGL().Normal3f(1.0f, 0.0f, 0.0f);
		/* [WGRAD] back-left wall: gradient along +z (vertical) */
		TDDrawGradientWall(1, m_pfLen[1], m_pfLen[2], m_fvAxisPlaneColor);
	}
	if(m_bShowZXFrame)
	{
		TDGL().Normal3f(0.0f, 1.0f, 0.0f);
		/* [WGRAD] back-right wall: gradient along +z (vertical) */
		TDDrawGradientWall(2, m_pfLen[0], m_pfLen[2], m_fvAxisPlaneColor);
	}

	TDGL().LineWidth(lineWidth);
	TDGL().Color4fv(color);
	TDGL().PopMatrix();

//	glDisable(GL_DEPTH_TEST);
//	glDisable(GL_CULL_FACE);
}

void	CTDPlotImpl::DrawAxisLabel()
{
	CGlFont &glFont = m_glTitleFont;
	GLfloat length, height;
	
	GLfloat color[4];
	TDGL().GetFloatv(GL_CURRENT_COLOR, color);
	TDGL().Color4fv(m_fvAxisColor);
	
	length = glFont.Get3DLength(GetAxis(1)->GetTitle().c_str());
	height = glFont.Get3DHeight();

	// Draw "X"
	TDGL().PushMatrix();
	TDGL().Translatef(m_pfLen[0], -length*1.5f/m_fStretchFactor, -height*2.0f);
	TDGL().Scalef(m_fSF4AxisLabel, m_fSF4AxisLabel/m_fStretchFactor, m_fSF4AxisLabel/m_fZCompressFactor);
	TDGL().Rotatef(90.0f, 0.0f, 0.0f, 1.0f);
	TDGL().Rotatef(90.0f, 1.0f, 0.0f, 0.0f);
	glFont.Draw3DText(GetAxis(0)->GetTitle().c_str());
	TDGL().PopMatrix();

	// Draw "Y"
	TDGL().PushMatrix();
	TDGL().Translatef(0.0f, m_pfLen[1]+length*0.2f, 0.0f);
	TDGL().Scalef(m_fSF4AxisLabel, m_fSF4AxisLabel/m_fStretchFactor, m_fSF4AxisLabel/m_fZCompressFactor);
	TDGL().Rotatef(90.0f, 0.0f, 0.0f, 1.0f);
	TDGL().Rotatef(90.0f, 1.0f, 0.0f, 0.0f);	
	glFont.Draw3DText(GetAxis(1)->GetTitle().c_str());
	TDGL().PopMatrix();
	
	// Draw "Z"
	TDGL().PushMatrix();
	length = glFont.Get3DLength(GetAxis(1)->GetTitle().c_str());
	height = glFont.Get3DHeight();
	TDGL().Translatef(0.0f, 0.0f, m_pfLen[2]+height*0.2f);
	TDGL().Scalef(m_fSF4AxisLabel, m_fSF4AxisLabel/m_fStretchFactor, m_fSF4AxisLabel/m_fZCompressFactor);
	TDGL().Rotatef(90.0f, 0.0f, 0.0f, 1.0f);
	TDGL().Rotatef(90.0f, 1.0f, 0.0f, 0.0f);	
	glFont.Draw3DText(GetAxis(2)->GetTitle().c_str());
	TDGL().PopMatrix();

	TDGL().Color4fv(color);
}

void	CTDPlotImpl::DrawAxisTick( double *xRange, double *yRange, double *zRange )
{

	CGlFont &glFont = m_glTitleFont;

	GLfloat length, height;

	height = glFont.Get3DHeight();

	tostringstream ostr;
	tstring str;
	
	GLfloat color[4];
	TDGL().GetFloatv(GL_CURRENT_COLOR, color);
	TDGL().Color4fv(m_fvTickLabelColor);
	
	int i, nTicks;
	nTicks = GetXTickCount();
	for(i=0; i<=nTicks+1; ++i)
	{
		TDGL().PushMatrix();
		ostr.str(_TEXT(""));
		ostr<<xRange[0]+i*(xRange[1]-xRange[0])/(nTicks+1);//<<_TEXT("(x)");
		str = ostr.str();
		TDGL().Translatef(i*m_pfLen[0]/(nTicks+1), m_pfLen[1], height*m_fSF4AxisTickLabel/m_fStretchFactor);
		TDGL().Scalef(m_fSF4AxisTickLabel, m_fSF4AxisTickLabel/m_fStretchFactor, m_fSF4AxisTickLabel/m_fZCompressFactor);
		TDGL().Rotatef(90.0f, 0.0f, 0.0f, 1.0f);
		TDGL().Rotatef(90.0f, 1.0f, 0.0f, 0.0f);
		glFont.Draw3DText(str.c_str());
		TDGL().PopMatrix();
	}
// 	// Draw "X1"
// 	TDGL().PushMatrix();
// 	ostr.str(_TEXT(""));
// 	ostr<<xRange[0];//<<_TEXT("(x)");
// 	str = ostr.str();
// 	TDGL().Translatef(0.0f, m_pfLen[1], height*m_fSF4AxisTickLabel/m_fStretchFactor+height);
// 	TDGL().Scalef(m_fSF4AxisTickLabel, m_fSF4AxisTickLabel/m_fStretchFactor, m_fSF4AxisTickLabel/m_fZCompressFactor);
// 	TDGL().Rotatef(90.0f, 0.0f, 0.0f, 1.0f);
// 	TDGL().Rotatef(90.0f, 1.0f, 0.0f, 0.0f);
// 	glFont.Draw3DText(str.c_str());
// 	TDGL().PopMatrix();
// 	
// 	// Draw "X2"
// 	TDGL().PushMatrix();
// 	ostr.str(_TEXT(""));
// 	ostr<<xRange[1];//<<_TEXT("(x)");
// 	str = ostr.str();
// 	TDGL().Translatef(m_pfLen[0], m_pfLen[1], height*m_fSF4AxisTickLabel/m_fStretchFactor+height);
// 	TDGL().Scalef(m_fSF4AxisTickLabel, m_fSF4AxisTickLabel/m_fStretchFactor, m_fSF4AxisTickLabel/m_fZCompressFactor);
// 	TDGL().Rotatef(90.0f, 0.0f, 0.0f, 1.0f);
// 	TDGL().Rotatef(90.0f, 1.0f, 0.0f, 0.0f);
// 	glFont.Draw3DText(str.c_str());
// 	TDGL().PopMatrix();

	nTicks = GetYTickCount();
	for(i=0; i<=nTicks+1; ++i)
	{
		TDGL().PushMatrix();
		ostr.str(_TEXT(""));
		ostr<<yRange[0]+i*(yRange[1]-yRange[0])/(nTicks+1);//<<_TEXT("(y)");
		str = ostr.str();
		length = glFont.Get3DLength(str.c_str());
		TDGL().Translatef(m_pfLen[0], i*m_pfLen[1]/(nTicks+1)-length/2.0f, -height*m_fSF4AxisTickLabel/m_fStretchFactor-height);
		TDGL().Scalef(m_fSF4AxisTickLabel, m_fSF4AxisTickLabel/m_fStretchFactor, m_fSF4AxisTickLabel/m_fZCompressFactor);
		TDGL().Rotatef(90.0f, 0.0f, 0.0f, 1.0f);
		TDGL().Rotatef(90.0f, 1.0f, 0.0f, 0.0f);
		glFont.Draw3DText(str.c_str());
		TDGL().PopMatrix();
	}

// 	// Draw "Y1"
// 	TDGL().PushMatrix();
// 	ostr.str(_TEXT(""));
// 	ostr<<yRange[0];//<<_TEXT("(y)");
// 	str = ostr.str();
// 	TDGL().Translatef(m_pfLen[0], 0.0f, -height*m_fSF4AxisTickLabel/m_fStretchFactor-height);
// 	TDGL().Scalef(m_fSF4AxisTickLabel, m_fSF4AxisTickLabel/m_fStretchFactor, m_fSF4AxisTickLabel/m_fZCompressFactor);
// 	TDGL().Rotatef(90.0f, 0.0f, 0.0f, 1.0f);
// 	TDGL().Rotatef(90.0f, 1.0f, 0.0f, 0.0f);
// 	glFont.Draw3DText(str.c_str());
// 	TDGL().PopMatrix();
// 
// 	// Draw "Y2"
// 	TDGL().PushMatrix();
// 	ostr.str(_TEXT(""));
// 	ostr<<yRange[1];//<<_TEXT("(y)");
// 	str = ostr.str();
// 	TDGL().Translatef(m_pfLen[0], m_pfLen[1], -height*m_fSF4AxisTickLabel/m_fStretchFactor-height);
// 	TDGL().Scalef(m_fSF4AxisTickLabel, m_fSF4AxisTickLabel/m_fStretchFactor, m_fSF4AxisTickLabel/m_fZCompressFactor);
// 	TDGL().Rotatef(90.0f, 0.0f, 0.0f, 1.0f);
// 	TDGL().Rotatef(90.0f, 1.0f, 0.0f, 0.0f);
// 	glFont.Draw3DText(str.c_str());
// 	TDGL().PopMatrix();

	nTicks = GetClsRange(2)->GetTickCount();
	for(i=0; i<=nTicks+1; ++i)
	{
		TDGL().PushMatrix();
		ostr.str(_TEXT(""));
		ostr<<zRange[0]+i*(zRange[1]-zRange[0])/(nTicks+1);//<<_TEXT("(z)");
		str = ostr.str();
		length = glFont.Get3DLength(str.c_str());
		TDGL().Translatef(m_pfLen[0], -length/2.0f/m_fStretchFactor, i*m_pfLen[2]/(nTicks+1));
		TDGL().Scalef(m_fSF4AxisTickLabel, m_fSF4AxisTickLabel/m_fStretchFactor, m_fSF4AxisTickLabel/m_fZCompressFactor);
		TDGL().Rotatef(90.0f, 0.0f, 0.0f, 1.0f);
		TDGL().Rotatef(90.0f, 1.0f, 0.0f, 0.0f);
		glFont.Draw3DText(str.c_str());
		TDGL().PopMatrix();

	}

// 	// Draw "Z1"
// 	TDGL().PushMatrix();
// 	ostr.str(_TEXT(""));
// 	ostr<<zRange[0];//<<_TEXT("(z)");
// 	str = ostr.str();
// 	length = glFont.Get3DLength(str.c_str());
// 	TDGL().Translatef(m_pfLen[0], -length/2.0f/m_fStretchFactor, 0.0f);
// 	TDGL().Scalef(m_fSF4AxisTickLabel, m_fSF4AxisTickLabel/m_fStretchFactor, m_fSF4AxisTickLabel/m_fZCompressFactor);
// 	TDGL().Rotatef(90.0f, 0.0f, 0.0f, 1.0f);
// 	TDGL().Rotatef(90.0f, 1.0f, 0.0f, 0.0f);
// 	glFont.Draw3DText(str.c_str());
// 	TDGL().PopMatrix();
// 
// 	// Draw "Z2"
// 	TDGL().PushMatrix();
// 	ostr.str(_TEXT(""));
// 	ostr<<zRange[1];//<<_TEXT("(z)");
// 	str = ostr.str();
// 	length = glFont.Get3DLength(str.c_str());
// 	TDGL().Translatef(m_pfLen[0], -length/2.0f/m_fStretchFactor, m_pfLen[2]);
// 	TDGL().Scalef(m_fSF4AxisTickLabel, m_fSF4AxisTickLabel/m_fStretchFactor, m_fSF4AxisTickLabel/m_fZCompressFactor);
// 	TDGL().Rotatef(90.0f, 0.0f, 0.0f, 1.0f);
// 	TDGL().Rotatef(90.0f, 1.0f, 0.0f, 0.0f);
// 	glFont.Draw3DText(str.c_str());
// 	TDGL().PopMatrix();

	TDGL().Color4fv(color);
}

void	CTDPlotImpl::DrawGrids( double *xRange, double *yRange, double *zRange )
{
	TDGL().PushMatrix();
	float lineWidth;
	TDGL().GetFloatv(GL_LINE_WIDTH, &lineWidth);
	TDGL().LineWidth(1.0f);  /* [WGRAD] major grid: full-strength lines */
	DrawMajorGrids(xRange, yRange, zRange);
	TDGL().LineWidth(0.5f);  /* [WGRAD] minor grid: fainter lines */
	DrawMinorGrids(xRange, yRange, zRange);
	TDGL().LineWidth(lineWidth);
	TDGL().PopMatrix();
}

void	CTDPlotImpl::DrawMajorGrids( double *xRange, double *yRange, double *zRange )
{
	if(!m_bShowXYMajorGrid && !m_bShowYZMajorGrid && !m_bShowZXMajorGrid)return;

	GLfloat x, y, z;
	int i;

	int nMajorTicks;

	/* [WGRAD] lift grid lines a hair off the wall planes (into the box)
	   so they never z-fight with the axis-wall quads at grazing angles */
	const float gx = 0.002f * m_pfLen[0];
	const float gy = 0.002f * m_pfLen[1];
	const float gz = 0.002f * m_pfLen[2];

	TDGL().PushMatrix();
	GLfloat color[4];
	TDGL().GetFloatv(GL_CURRENT_COLOR, color);
	TDGL().Color4fv(m_fvMajorGridColor);

	nMajorTicks = GetClsRange(0)->GetTickCount();
	for(i=1; i<=nMajorTicks; ++i)
	{
		x = i * m_pfLen[0]/(nMajorTicks + 1);
		TDGL().Begin(TD_LINES);
		if(m_bShowXYMajorGrid)
		{
			TDGL().Vertex3f(x, 0.0f, gz);
			TDGL().Vertex3f(x, m_pfLen[1], gz);
		}
		if(m_bShowZXMajorGrid)
		{
			TDGL().Vertex3f(x, gy, 0.0f);
			TDGL().Vertex3f(x, gy, m_pfLen[2]);
		}
		
		TDGL().End();
	}
	nMajorTicks = GetClsRange(1)->GetTickCount();
	for(i=1; i<=nMajorTicks; ++i)
	{
		y = i * m_pfLen[1]/(nMajorTicks + 1);
		TDGL().Begin(TD_LINES);
		if(m_bShowXYMajorGrid)
		{
			TDGL().Vertex3f(0.0f, y, gz);
			TDGL().Vertex3f(m_pfLen[0], y, gz);
		}
		if(m_bShowYZMajorGrid)
		{
			TDGL().Vertex3f(gx, y, 0.0f);
			TDGL().Vertex3f(gx, y, m_pfLen[2]);
		}
		TDGL().End();
	}
	if(m_bShowXYMajorGrid)
	{
		nMajorTicks = GetClsRange(2)->GetTickCount();
		for(i=1; i<=nMajorTicks; ++i)
		{
			z = i * m_pfLen[2]/(nMajorTicks + 1);
			TDGL().Begin(TD_LINES);
			if(m_bShowZXMajorGrid)
			{
				TDGL().Vertex3f(0.0f, gy, z);
				TDGL().Vertex3f(m_pfLen[0], gy, z);
			}
			if(m_bShowYZMajorGrid)
			{
				TDGL().Vertex3f(gx, 0.0f, z);
				TDGL().Vertex3f(gx, m_pfLen[1], z);
			}
			TDGL().End();
		}
	}
	

	TDGL().Color4fv(color);
	TDGL().PopMatrix();
}

void	CTDPlotImpl::DrawMinorGrids( double *xRange, double *yRange, double *zRange )
{
	if(!m_bShowXYMinorGrid && !m_bShowYZMinorGrid && !m_bShowZXMinorGrid)return;

	GLfloat x, y, z;
	int i, j;
	
	TDGL().PushMatrix();
	GLfloat color[4];
	TDGL().GetFloatv(GL_CURRENT_COLOR, color);
	TDGL().Color4fv(m_fvMinorGridColor);

	int nMajorTicks, nMinorTicks;

	/* [WGRAD] same depth epsilon as the major grids */
	const float gx = 0.002f * m_pfLen[0];
	const float gy = 0.002f * m_pfLen[1];
	const float gz = 0.002f * m_pfLen[2];

	nMajorTicks = GetClsRange(0)->GetTickCount();
	nMinorTicks = GetClsRange(0)->GetMinorTickCount();
	for(i=0; i<=nMajorTicks; ++i)
	{
		for(j=1; j<=nMinorTicks; ++j)
		{
			x = i * m_pfLen[0]/(nMajorTicks + 1) + j * m_pfLen[0]/(nMajorTicks + 1)/(nMinorTicks + 1);
			TDGL().Begin(TD_LINES);
			if(m_bShowXYMinorGrid)
			{
				TDGL().Vertex3f(x, 0.0f, gz);
				TDGL().Vertex3f(x, m_pfLen[1], gz);
			}
			if(m_bShowZXMinorGrid)
			{
				TDGL().Vertex3f(x, gy, 0.0f);
				TDGL().Vertex3f(x, gy, m_pfLen[2]);
			}
			TDGL().End();
		}
		
	}
	
	nMajorTicks = GetClsRange(1)->GetTickCount();
	nMinorTicks = GetClsRange(1)->GetMinorTickCount();
	for(i=0; i<=nMajorTicks; ++i)
	{
		for(j=1; j<=nMinorTicks; ++j)
		{
			y = i * m_pfLen[1]/(nMajorTicks + 1) + j * m_pfLen[1]/(nMajorTicks + 1)/(nMinorTicks + 1);
			TDGL().Begin(TD_LINES);
			if(m_bShowXYMinorGrid)
			{
				TDGL().Vertex3f(0.0f, y, gz);
				TDGL().Vertex3f(m_pfLen[0], y, gz);
			}
			if(m_bShowYZMinorGrid)
			{
				TDGL().Vertex3f(gx, y, 0.0f);
				TDGL().Vertex3f(gx, y, m_pfLen[2]);
			}
			TDGL().End();
		}
		
	}

	nMajorTicks = GetClsRange(2)->GetTickCount();
	nMinorTicks = GetClsRange(2)->GetMinorTickCount();
	for(i=0; i<=nMajorTicks; ++i)
	{
		for(j=1; j<=nMinorTicks; ++j)
		{
			z = i * m_pfLen[2]/(nMajorTicks + 1) + j * m_pfLen[2]/(nMajorTicks + 1)/(nMinorTicks + 1);
			TDGL().Begin(TD_LINES);
			if(m_bShowZXMinorGrid)
			{
				TDGL().Vertex3f(0.0f, gy, z);
				TDGL().Vertex3f(m_pfLen[0], gy, z);
			}
			if(m_bShowYZMinorGrid)
			{
				TDGL().Vertex3f(gx, 0.0f, z);
				TDGL().Vertex3f(gx, m_pfLen[1], z);
			}
			TDGL().End();
		}
		
	}
	
	TDGL().Color4fv(color);
	TDGL().PopMatrix();
}

void CTDPlotImpl::DrawTitle()
{
	CGlFont &glFont = m_glTitleFont;
	glFont.SetExtrusion(0.05f);
	
	GLfloat length = glFont.Get3DLength(m_strTitle.c_str());
	GLfloat height = glFont.Get3DHeight();
	
	//GLfloat dy = (GLfloat)(m_pfLen[0]-length*m_fSF4Title/m_fStretchFactor*2.0)/2.0f;
	GLfloat dy = (m_pfLen[0]-length*m_fSF4Title/m_fStretchFactor)/2.0f;

	TDGL().PushMatrix();

	GLfloat color[4];
	TDGL().GetFloatv(GL_CURRENT_COLOR, color);
	TDGL().Color4fv(m_fvTitleColor);

	TDGL().Translatef(0.0f, dy, m_pfLen[2]+(GLfloat)height);
	TDGL().Scalef(m_fSF4Title, m_fSF4Title/m_fStretchFactor, m_fSF4Title/m_fZCompressFactor);
	TDGL().Rotatef(90.0f, 0.0f, 0.0f, 1.0f);
	TDGL().Rotatef(90.0f, 1.0f, 0.0f, 0.0f);

	glFont.Draw3DText(m_strTitle.c_str());

	TDGL().Color4fv(color);
	TDGL().PopMatrix();
}

void CTDPlotImpl::DrawStaticGeometry( double *xRange, double *yRange, double *zRange )
{
	// [P1-B] Self-correcting signature of everything that determines the frame +
	// grid geometry. Data ranges and the view angle are intentionally excluded:
	// the grid lines sit at fixed fractions of m_pfLen and the whole list is
	// transformed by the current model-view matrix, so rotating/zooming the scene
	// never forces a rebuild — only a real geometry change does.
	double sig[40];
	int k = 0;
	sig[k++] = m_pfLen[0]; sig[k++] = m_pfLen[1]; sig[k++] = m_pfLen[2];
	sig[k++] = m_fvFrameColor[0];      sig[k++] = m_fvFrameColor[1];
	sig[k++] = m_fvFrameColor[2];      sig[k++] = m_fvFrameColor[3];
	sig[k++] = m_fvAxisPlaneColor[0];  sig[k++] = m_fvAxisPlaneColor[1];
	sig[k++] = m_fvAxisPlaneColor[2];  sig[k++] = m_fvAxisPlaneColor[3];
	sig[k++] = m_fvMajorGridColor[0];  sig[k++] = m_fvMajorGridColor[1];
	sig[k++] = m_fvMajorGridColor[2];  sig[k++] = m_fvMajorGridColor[3];
	sig[k++] = m_fvMinorGridColor[0];  sig[k++] = m_fvMinorGridColor[1];
	sig[k++] = m_fvMinorGridColor[2];  sig[k++] = m_fvMinorGridColor[3];
	sig[k++] = (double)(m_bShowXYFrame?1:0);     sig[k++] = (double)(m_bShowYZFrame?1:0);
	sig[k++] = (double)(m_bShowZXFrame?1:0);
	sig[k++] = (double)(m_bShowXYMajorGrid?1:0); sig[k++] = (double)(m_bShowXYMinorGrid?1:0);
	sig[k++] = (double)(m_bShowYZMajorGrid?1:0); sig[k++] = (double)(m_bShowYZMinorGrid?1:0);
	sig[k++] = (double)(m_bShowZXMajorGrid?1:0); sig[k++] = (double)(m_bShowZXMinorGrid?1:0);
	sig[k++] = (double)GetClsRange(0)->GetTickCount(); sig[k++] = (double)GetClsRange(0)->GetMinorTickCount();
	sig[k++] = (double)GetClsRange(1)->GetTickCount(); sig[k++] = (double)GetClsRange(1)->GetMinorTickCount();
	sig[k++] = (double)GetClsRange(2)->GetTickCount(); sig[k++] = (double)GetClsRange(2)->GetMinorTickCount();
	const int nSig = k; // 34 entries; must stay <= 40

	bool rebuild = (!m_bStaticGeomValid) || (m_nStaticGeomGen != m_nRCGen);
	if(!rebuild)
	{
		for(int i=0; i<nSig; ++i)
		{
			if(m_dStaticSig[i] != sig[i]) { rebuild = true; break; }
		}
	}

	if(rebuild)
	{
		// [P2] Replace the legacy display list with a VBO capture. DrawFrame/DrawGrids
		// emit model-space vertices through the TDGL emulator (captured here); any
		// glGet* they perform reads deterministic state, so recording is safe. The
		// captured geometry is replayed under the current model-view matrix every
		// frame (identical to the old display-list behaviour).
		TDGL().CaptureBegin();
		DrawFrame();
		DrawGrids(xRange, yRange, zRange);
		TDGL().CaptureEnd(m_capturedStatic);
		m_bStaticGeomValid = true;
		m_nStaticGeomGen = m_nRCGen;
		for(int i=0; i<nSig; ++i) m_dStaticSig[i] = sig[i];
	}

	TDGL().Replay(m_capturedStatic);
}

void	CTDPlotImpl::AddAxes()
{
	DeleteAxes();
	
	m_pAxes[0] = new CAxis3DImpl(this);
	m_pAxes[0]->SetLocation(kLocationTDX);
	m_pAxes[0]->SetTitle(_TEXT("x"));
	m_pAxes[1] = new CAxis3DImpl(this);
	m_pAxes[1]->SetLocation(kLocationTDY);
	m_pAxes[1]->SetTitle(_TEXT("y"));
	m_pAxes[2] = new CAxis3DImpl(this);
	m_pAxes[2]->SetLocation(kLocationTDZ);
	m_pAxes[2]->SetTitle(_TEXT("z"));
}

void	CTDPlotImpl::DeleteAxes()
{
	int count = 3;//GetAxisCount();
	for(int i=0; i<count; ++i)
	{
		if(m_pAxes[i])
		{
			delete m_pAxes[i];
			m_pAxes[i] = 0;
		}
	}
}

CAxis	*CTDPlotImpl::GetAxis(int which)
{
	int count = GetAxisCount();
	if(which<0 || which>=count)
		return 0;
	else
		return m_pAxes[which];
}

int CTDPlotImpl::GetAxisCount()
{
	return 3;
}