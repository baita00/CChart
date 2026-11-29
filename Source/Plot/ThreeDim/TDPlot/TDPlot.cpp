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
#include <cstdlib>
#include "TDPlot.h"
//#include "../../Basics/XYPlot.h"
//#include "../../Basics/PlotUtility.h"

using namespace NsCChart;

CTDPlot::CTDPlot()
{
	SetDefaults();
	m_pAxes[0] = m_pAxes[1] = m_pAxes[2] = NULL;
	m_nRCGen = 0;
}

CTDPlot::~CTDPlot()
{
//	DeleteAxes();
}

void	CTDPlot::SetDefaults()
{
	m_fvBkgndColor[0] = 0.9f;
	m_fvBkgndColor[1] = 0.9f;
	m_fvBkgndColor[2] = 0.9f;
	m_fvBkgndColor[3] = 0.0f;
	m_fvFrameColor[0] = 0.20f;
	m_fvFrameColor[1] = 0.22f;
	m_fvFrameColor[2] = 0.28f;
	m_fvFrameColor[3] = 0.0f;
	m_fvAxisPlaneColor[0] = 0.86f;
	m_fvAxisPlaneColor[1] = 0.88f;
	m_fvAxisPlaneColor[2] = 0.92f;
	m_fvAxisPlaneColor[3] = 0.0f;
	m_fvAxisColor[0] = 0.0f;
	m_fvAxisColor[1] = 0.0f;
	m_fvAxisColor[2] = 1.0f;
	m_fvAxisColor[3] = 0.0f;
	m_fvTickLabelColor[0] = 0.6f;
	m_fvTickLabelColor[1] = 0.1f;
	m_fvTickLabelColor[2] = 0.1f;
	m_fvTickLabelColor[3] = 0.0f;

	m_bPerspective = true;
	m_fFovy = 45;
	m_fZNear = 1.0;
	m_fZFar = 100.0;

	m_bShowXYFrame = true;
	m_bShowYZFrame = true;
	m_bShowZXFrame = true;

	m_bShowXYMajorGrid = true;
	m_bShowXYMinorGrid = false;
	m_bShowYZMajorGrid = true;
	m_bShowYZMinorGrid = false;
	m_bShowZXMajorGrid = true;
	m_bShowZXMinorGrid = false;
	m_fvMajorGridColor[0] = 0.55f;
	m_fvMajorGridColor[1] = 0.58f;
	m_fvMajorGridColor[2] = 0.65f;
	m_fvMajorGridColor[3] = 0.0f;
	m_fvMinorGridColor[0] = 0.75f;
	m_fvMinorGridColor[1] = 0.78f;
	m_fvMinorGridColor[2] = 0.84f;
	m_fvMinorGridColor[3] = 0.0f;

	m_pfOffset[0] = 0.0f;
	m_pfOffset[1] = 0.0f;
	m_pfOffset[2] = 0.0f;
	m_pfLen[0] = 10.0f;
	m_pfLen[1] = 10.0f;
	m_pfLen[2] = 10.0f;
	m_fZCompressFactor = 1.0f;
	// [P1-E] default view orientation quaternion (matches legacy Euler -90/5/-100)
	TDQuatDefault(m_qRot);

	m_fProjectionRange = 50.0f;
	m_fZoomFactor = 1.3f;

	m_fSF4AxisLabel = 1.0f;
	m_fSF4Title = 1.2f;
	m_fSF4AxisTickLabel = 0.6f;

	HFONT	hFont=CreateFont(-16, 0, 0, 0, FW_BOLD, FALSE, FALSE, 0,
		DEFAULT_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
		ANTIALIASED_QUALITY, FF_DONTCARE|DEFAULT_PITCH, _TEXT("宋体") );
	GetObject(hFont, sizeof(LOGFONT), &m_lfTitleFont);
	DeleteObject(hFont);

	// [P1-C] Seed the persistent title-font glyph cache with the default title
	// LOGFONT so the first draw does not rebuild it. The cache stays self-correcting
	// (see EnsureTitleFont) if the title font is changed later.
	m_glTitleFont.InitFont(m_lfTitleFont);

	m_fvTitleColor[0] = 0.5f;
	m_fvTitleColor[1] = 0.5f;
	m_fvTitleColor[2] = 0.0f;
	m_fvTitleColor[3] = 0.0f;
	m_strTitle = _TEXT("3D Plot");
	m_bTitleShow = true;

	m_nNurbsPoints = 40;

	m_bStretch = false;
	m_fStretchFactor = 2.0;
}

void	CTDPlot::EnsureTitleFont()
{
	// [P1-C] Self-correcting sync between the public title LOGFONT (m_lfTitleFont)
	// and the persistent glyph-cache font. We only re-initialise (which wipes the
	// glyph cache) when the LOGFONT actually differs, so ordinary draws — where the
	// font is unchanged — pay no cache-invalidation cost.
	if(memcmp(&m_glTitleFont.GetLogFont(), &m_lfTitleFont, sizeof(LOGFONT)) != 0)
	{
		m_glTitleFont.InitFont(m_lfTitleFont);
	}
}

void	CTDPlot::CopySettings(const CTDPlot *src)
{
//	CAxis			*m_pAxes[3];
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
	memcpy_s(m_fvBkgndColor, 4*sizeof(GLfloat), src->m_fvBkgndColor, 4*sizeof(GLfloat));
	memcpy_s(m_fvFrameColor, 4*sizeof(GLfloat), src->m_fvFrameColor, 4*sizeof(GLfloat));
	memcpy_s(m_fvAxisPlaneColor, 4*sizeof(GLfloat), src->m_fvAxisPlaneColor, 4*sizeof(GLfloat));
	memcpy_s(m_fvAxisColor, 4*sizeof(GLfloat), src->m_fvAxisColor, 4*sizeof(GLfloat));
	memcpy_s(m_fvTickLabelColor, 4*sizeof(GLfloat), src->m_fvTickLabelColor, 4*sizeof(GLfloat));;
	
	memcpy_s(m_pfOffset, 3*sizeof(GLfloat), src->m_pfOffset, 3*sizeof(GLfloat));
	memcpy_s(m_pfLen, 3*sizeof(GLfloat), src->m_pfLen, 3*sizeof(GLfloat));
	memcpy_s(m_qRot, 4*sizeof(GLfloat), src->m_qRot, 4*sizeof(GLfloat));

	memcpy_s(m_fvMajorGridColor, 4*sizeof(GLfloat), src->m_fvMajorGridColor, 4*sizeof(GLfloat));
	memcpy_s(m_fvMinorGridColor, 4*sizeof(GLfloat), src->m_fvMinorGridColor, 4*sizeof(GLfloat));

	memcpy_s(m_fvTitleColor, 4*sizeof(GLfloat), src->m_fvTitleColor, 4*sizeof(GLfloat));
#else
	memcpy(m_fvBkgndColor, src->m_fvBkgndColor, 4*sizeof(GLfloat));
	memcpy(m_fvFrameColor, src->m_fvFrameColor, 4*sizeof(GLfloat));
	memcpy(m_fvAxisPlaneColor, src->m_fvAxisPlaneColor, 4*sizeof(GLfloat));
	memcpy(m_fvAxisColor, src->m_fvAxisColor, 4*sizeof(GLfloat));
	memcpy(m_fvTickLabelColor, src->m_fvTickLabelColor, 4*sizeof(GLfloat));;
	
	memcpy(m_pfOffset, src->m_pfOffset, 3*sizeof(GLfloat));
	memcpy(m_pfLen, src->m_pfLen, 3*sizeof(GLfloat));
	memcpy(m_qRot, src->m_qRot, 4*sizeof(GLfloat));
	
	memcpy(m_fvMajorGridColor, src->m_fvMajorGridColor, 4*sizeof(GLfloat));
	memcpy(m_fvMinorGridColor, src->m_fvMinorGridColor, 4*sizeof(GLfloat));

	memcpy(m_fvTitleColor, src->m_fvTitleColor, 4*sizeof(GLfloat));
#endif
	DECLARE_MEMBER_SET(ZCompressFactor, f);
	
	DECLARE_MEMBER_SET(Perspective, b);
	DECLARE_MEMBER_SET(Fovy, f);
	DECLARE_MEMBER_SET(ZNear, f);
	DECLARE_MEMBER_SET(ZFar, f);

	DECLARE_MEMBER_SET(ShowXYFrame, b);
	DECLARE_MEMBER_SET(ShowYZFrame, b);
	DECLARE_MEMBER_SET(ShowZXFrame, b);
	
	DECLARE_MEMBER_SET(ShowXYMajorGrid, b);
	DECLARE_MEMBER_SET(ShowXYMinorGrid, b);
	DECLARE_MEMBER_SET(ShowYZMajorGrid, b);
	DECLARE_MEMBER_SET(ShowYZMinorGrid, b);
	DECLARE_MEMBER_SET(ShowZXMajorGrid, b);
	DECLARE_MEMBER_SET(ShowZXMinorGrid, b);
	
	DECLARE_MEMBER_SET(NurbsPoints, n);
	
	DECLARE_MEMBER_SET(ProjectionRange, f);
	DECLARE_MEMBER_SET(ZoomFactor, f);
	DECLARE_MEMBER_SET(SF4AxisLabel, f);
	DECLARE_MEMBER_SET(SF4Title, f);
	DECLARE_MEMBER_SET(SF4AxisTickLabel, f);

	DECLARE_MEMBER_SET(TitleFont, lf);
	
	DECLARE_MEMBER_SET(TitleShow, b);
	DECLARE_MEMBER_SET(Title, str);

	DECLARE_MEMBER_SET(Stretch, b);
	DECLARE_MEMBER_SET(StretchFactor, f);
}

void	CTDPlot::CopyAll(const CTDPlot *src)
{
	CopySettings(src);
}

void	CTDPlot::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForTDPlot);

	for(int i=0; i<4; ++i)
	{
		DECLARE_SERIAL_MEMBER(BkgndColor[i], fv);
		DECLARE_SERIAL_MEMBER(FrameColor[i], fv);
		DECLARE_SERIAL_MEMBER(AxisPlaneColor[i], fv);
		DECLARE_SERIAL_MEMBER(AxisColor[i], fv);
		DECLARE_SERIAL_MEMBER(TickLabelColor[i], fv);
	}
	
	for(int i=0; i<3; ++i)
	{
		DECLARE_SERIAL_MEMBER(fOffset[i], p);
		DECLARE_SERIAL_MEMBER(fLen[i], p);
	}
	// [P1-E] Serialize the view orientation. On disk we keep the legacy 3 Euler
	// angles (backward-compatible with old 3D-plot files); convert to/from the
	// runtime quaternion (Rx*Rz*Ry convention, see TDQuat.h).
	{
		GLfloat ea[3];
		if(ar.IsStoreing())
		{
			TDQuatToEulerXYZ(m_qRot, ea);
			ar << ea[0]; ar << ea[1]; ar << ea[2];
		}
		else
		{
			ar >> ea[0]; ar >> ea[1]; ar >> ea[2];
			TDQuatFromEulerXYZ(ea[0], ea[1], ea[2], m_qRot);
		}
	}
	DECLARE_SERIAL_MEMBER(ZCompressFactor, f);

	DECLARE_SERIAL_MEMBER(Perspective, b);
	DECLARE_SERIAL_MEMBER(Fovy, f);
	DECLARE_SERIAL_MEMBER(ZNear, f);
	DECLARE_SERIAL_MEMBER(ZFar, f);

	DECLARE_SERIAL_MEMBER(ShowXYFrame, b);
	DECLARE_SERIAL_MEMBER(ShowYZFrame, b);
	DECLARE_SERIAL_MEMBER(ShowZXFrame, b);
	
	DECLARE_SERIAL_MEMBER(ShowXYMajorGrid, b);
	DECLARE_SERIAL_MEMBER(ShowXYMinorGrid, b);
	DECLARE_SERIAL_MEMBER(ShowYZMajorGrid, b);
	DECLARE_SERIAL_MEMBER(ShowYZMinorGrid, b);
	DECLARE_SERIAL_MEMBER(ShowZXMajorGrid, b);
	DECLARE_SERIAL_MEMBER(ShowZXMinorGrid, b);

	for(int i=0; i<4; ++i)
	{
		DECLARE_SERIAL_MEMBER(MajorGridColor[i], fv);
		DECLARE_SERIAL_MEMBER(MinorGridColor[i], fv);
	}
	
	
	DECLARE_SERIAL_MEMBER(NurbsPoints, n);
	
	DECLARE_SERIAL_MEMBER(ProjectionRange, f);
	DECLARE_SERIAL_MEMBER(ZoomFactor, f);
	DECLARE_SERIAL_MEMBER(SF4AxisLabel, f);
	DECLARE_SERIAL_MEMBER(SF4Title, f);
	DECLARE_SERIAL_MEMBER(SF4AxisTickLabel, f);

	DECLARE_SERIAL_MEMBER(TitleFont, lf);
	for(int i=0; i<4; ++i)
	{
		DECLARE_SERIAL_MEMBER(TitleColor[i], fv);
	}
	DECLARE_SERIAL_MEMBER(TitleShow, b);
	DECLARE_SERIAL_MEMBER(Title, str);

	DECLARE_SERIAL_MEMBER(Stretch, b);
	DECLARE_SERIAL_MEMBER(StretchFactor, f);
}

// [P2-7] WGL_ARB_create_context constants/typedef — not present in the GL 1.1
// <gl/gl.h>; defined locally so we can request a GL 3.3 core-profile context.
static const int kWGL_CONTEXT_MAJOR_VERSION_ARB     = 0x2091;
static const int kWGL_CONTEXT_MINOR_VERSION_ARB     = 0x2092;
static const int kWGL_CONTEXT_PROFILE_MASK_ARB      = 0x9126;
static const int kWGL_CONTEXT_CORE_PROFILE_BIT_ARB  = 0x00000001;
typedef HGLRC (APIENTRY *PFNWGLCREATECONTEXTATTRIBSARBPROC)(HDC hDC, HGLRC hShareContext, const int *attribList);

void	CTDPlot::InitializeOpenGL(HWND hWnd)
{
	PIXELFORMATDESCRIPTOR	pfd =
	{
		sizeof(PIXELFORMATDESCRIPTOR),
		1,
		PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER, 
		PFD_TYPE_RGBA,
		24,
		0, 0, 0, 0, 0, 0,
		0,
		0,
		0,
		0, 0, 0, 0, 
		24,   // [P2-FIX] cDepthBits: 32 is non-standard; hardware exposes 24+8. 32 made ChoosePixelFormat fall back to a depth-less format, so GL_DEPTH_TEST discarded every fragment (nothing rendered).
		0,
		0,
		PFD_MAIN_PLANE,
		0,
		0, 0, 0
	};
	HDC hDC = GetDC(hWnd);
	int pf = ChoosePixelFormat(hDC, &pfd);
	BOOL rt = SetPixelFormat(hDC, pf, &pfd);
	if(!rt)
	{
		// Pixel format could not be applied (e.g. already set on this HWND;
		// each window may only set it once). The DC keeps its existing format.
		OutputDebugString(_TEXT("CChart TDPlot: SetPixelFormat failed; keeping existing pixel format.\n"));
	}
	m_hGLRC = 0;

	// [P2-DIAG] Confirm the chosen pixel format actually carries a depth buffer.
	// If rt==0 (SetPixelFormat failed) or depth==0, GL_DEPTH_TEST will discard
	// every fragment and the 3D plot renders nothing.
	{
		PIXELFORMATDESCRIPTOR real = {0};
		real.nSize = sizeof(PIXELFORMATDESCRIPTOR);
		if(DescribePixelFormat(hDC, pf, sizeof(real), &real))
		{
			char buf[256];
			_snprintf(buf, sizeof(buf),
				"[TDGL] SetPixelFormat rt=%d pf=%d color=%d depth=%d stencil=%d alpha=%d dbl=%d\n",
				(int)rt, pf, (int)real.cColorBits, (int)real.cDepthBits,
				(int)real.cStencilBits, (int)real.cAlphaBits,
				(real.dwFlags & PFD_DOUBLEBUFFER) ? 1 : 0);
			const char *dp = getenv("TDGL_DIAG");
			if(dp && *dp){ FILE *lf = fopen(dp, "a"); if(lf){ fputs(buf, lf); fclose(lf); } }
		}
	}
	// [P2-7] Prefer a GL 3.3 core-profile context. wglCreateContextAttribsARB is
	// itself an extension, so we must have a current context to query it: spin up
	// a throwaway legacy context, fetch the ARB entry point, then create the real
	// core context. Any failure falls back to a legacy compatibility context, so
	// the renderer still works on drivers / headless setups without core support.
	HGLRC tempRC = wglCreateContext(hDC);
	bool tookCore = false;
	if(tempRC && wglMakeCurrent(hDC, tempRC))
	{
		PFNWGLCREATECONTEXTATTRIBSARBPROC pfnCreateCtxAttribs =
			(PFNWGLCREATECONTEXTATTRIBSARBPROC)wglGetProcAddress("wglCreateContextAttribsARB");
		if(pfnCreateCtxAttribs)
		{
			int attribs[] = {
				kWGL_CONTEXT_MAJOR_VERSION_ARB, 3,
				kWGL_CONTEXT_MINOR_VERSION_ARB, 3,
				kWGL_CONTEXT_PROFILE_MASK_ARB,  kWGL_CONTEXT_CORE_PROFILE_BIT_ARB,
				0, 0
			};
			HGLRC coreRC = pfnCreateCtxAttribs(hDC, 0, attribs);
			if(coreRC)
			{
				m_hGLRC = coreRC;
				tookCore = true;
				TDGL().SetCoreProfile(true);    // [P2-7] 3.3 core profile active
				wglMakeCurrent(hDC, coreRC);   // switch before deleting temp
				wglDeleteContext(tempRC);
				tempRC = 0;
			}
		}
	}
	if(!m_hGLRC)
	{
		// Fallback: legacy compatibility context.
		m_hGLRC = tempRC ? tempRC : wglCreateContext(hDC);
		TDGL().SetCoreProfile(false);   // [P2-7] legacy/compatibility fallback
		if(!m_hGLRC)
			OutputDebugString(_TEXT("CChart TDPlot: failed to create any GL context.\n"));
	}
	if(m_hGLRC && !wglMakeCurrent(hDC, m_hGLRC))
		OutputDebugString(_TEXT("CChart TDPlot: wglMakeCurrent failed after context creation.\n"));

	// [DEBUG] Log which context branch actually executed and the live GL identity.
	if(m_hGLRC)
	{
	    TDGL().LogContext();
	    TDGL().LogInit(tookCore, (void*)m_hGLRC);
	}
	else
	{
	    TDGL().LogInit(false, NULL);
	}

	ReleaseDC(hWnd, hDC);
}

void	CTDPlot::FinallizeOpenGL()
{
	wglDeleteContext(m_hGLRC);
}

void	CTDPlot::OnGLContextLost()
{
	// Base default: no RC-bound resources to drop at this level. Derived classes
	// (CTDPlotImpl) override this to invalidate their display-list caches.
}

void	CTDPlot::ResetTransform()
{
	m_pfOffset[0] = 0.0f;
	m_pfOffset[1] = 0.0f;
	m_pfOffset[2] = 0.0f;
	
	// [P1-E] restore default view orientation quaternion
	TDQuatDefault(m_qRot);

	m_fProjectionRange = 50.0f;
}
