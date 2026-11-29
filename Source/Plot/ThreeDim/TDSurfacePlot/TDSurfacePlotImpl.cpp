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
#include <math.h>
#include "TDSurfacePlotImpl.h"
#include "../../Accessary/Numerical/Powell/Powell.h"
#include "../../Accessary/Numerical/NlFit/NlFit.h"

#include <vector>

using namespace NsCChart;

// [P2-4] Software Bézier evaluation helpers that replace the GL glMap1f/glMap2f
// evaluators (removed in the GL 3.3 core migration). They reproduce the legacy
// GL_MAPn_VERTEX_3/COLOR_4 + GL_AUTO_NORMAL behaviour so the rendered surface is
// bit-for-bit equivalent to the evaluator path.
static void TDBernstein(int n, float t, std::vector<float> &b)
{
	b.assign((size_t)n+1, 0.0f);
	if(n < 0) return;
	if(t <= 0.0f){ b[0] = 1.0f; return; }
	if(t >= 1.0f){ b[(size_t)n] = 1.0f; return; }
	double om = 1.0 - (double)t;
	double tpow = 1.0, ompow = pow(om, (double)n);
	double binom = 1.0;
	for(int k=0;k<=n;++k)
	{
		b[(size_t)k] = (float)(binom * tpow * ompow);
		tpow *= (double)t;
		ompow /= om;                 // om != 0 because 0 < t < 1 here
		binom *= (double)(n-k)/(double)(k+1);
	}
}

// Derivative basis: bd[k] = d/dt B_k^n(t) = n*(B_{k-1}^{n-1}(t) - B_k^{n-1}(t))
// (with B_{-1}=0 and B_n^{n-1}=0). This is the true derivative of the degree-n
// Bernstein basis; a tensor-product Bézier derivative is then exactly
//   d/du Σ_i B_i^n(u) Q_i = Σ_i bd[i] Q_i
// — the same summation form as the position, so no (P[i+1]-P[i]) juggling.
static void TDBernsteinDeriv(int n, float t, std::vector<float> &bd)
{
	bd.assign((size_t)n+1, 0.0f);
	if(n < 1) return;
	std::vector<float> b;
	TDBernstein(n-1, t, b);   // B_0^{n-1} .. B_{n-1}^{n-1}
	for(int k=0;k<=n;++k)
	{
		float bkm1 = (k-1 >= 0) ? b[(size_t)(k-1)] : 0.0f;
		float bk   = (k < (int)b.size()) ? b[(size_t)k]   : 0.0f;
		bd[(size_t)k] = (float)n * (bkm1 - bk);
	}
}

// Evaluate a degree (uorder-1)x(vorder-1) tensor-product Bézier surface at (u,v) in
// [0,1]^2 (replicates glMap2f(GL_MAP2_VERTEX_3/COLOR_4) + GL_AUTO_NORMAL). cpPos/
// cpCol point at the patch origin; cu is the number of POINTS per v-row of the
// global grid (row stride). Writes position, interpolated colour and the normal.
static void TDEvalBezierSurface(const GLfloat *cpPos, const GLfloat *cpCol, int uorder, int vorder, int cu,
                                float u, float v, float pos[3], float col[4], float nrm[3])
{
	int pu = uorder-1, pv = vorder-1;
	std::vector<float> bu, bv, bud, bvd;
	TDBernstein(pu, u, bu);   TDBernstein(pv, v, bv);
	TDBernsteinDeriv(pu, u, bud); TDBernsteinDeriv(pv, v, bvd);
	float P[3]={0,0,0}, C[4]={0,0,0,0}, dPdu[3]={0,0,0}, dPdv[3]={0,0,0};
	for(int j=0;j<=pv;++j)
	{
		for(int i=0;i<=pu;++i)
		{
			size_t base = (size_t)3*((size_t)j*cu + i);
			float w   = bu[(size_t)i]*bv[(size_t)j];
			float wdu = bud[(size_t)i]*bv[(size_t)j];   // d/du weight
			float wdv = bu[(size_t)i]*bvd[(size_t)j];   // d/dv weight
			P[0]+=w*cpPos[base+0]; P[1]+=w*cpPos[base+1]; P[2]+=w*cpPos[base+2];
			dPdu[0]+=wdu*cpPos[base+0]; dPdu[1]+=wdu*cpPos[base+1]; dPdu[2]+=wdu*cpPos[base+2];
			dPdv[0]+=wdv*cpPos[base+0]; dPdv[1]+=wdv*cpPos[base+1]; dPdv[2]+=wdv*cpPos[base+2];
			if(cpCol){ size_t bc=(size_t)4*((size_t)j*cu + i); C[0]+=w*cpCol[bc+0]; C[1]+=w*cpCol[bc+1]; C[2]+=w*cpCol[bc+2]; C[3]+=w*cpCol[bc+3]; }
		}
	}
	pos[0]=P[0]; pos[1]=P[1]; pos[2]=P[2];
	if(cpCol){ col[0]=C[0]; col[1]=C[1]; col[2]=C[2]; col[3]=C[3]; }
	float nx = dPdu[1]*dPdv[2] - dPdu[2]*dPdv[1];
	float ny = dPdu[2]*dPdv[0] - dPdu[0]*dPdv[2];
	float nz = dPdu[0]*dPdv[1] - dPdu[1]*dPdv[0];
	float len = sqrtf(nx*nx + ny*ny + nz*nz);
	if(len > 1e-12f){ nrm[0]=nx/len; nrm[1]=ny/len; nrm[2]=nz/len; }
	else { nrm[0]=0.0f; nrm[1]=0.0f; nrm[2]=1.0f; }
}

// Evaluate a degree (order-1) Bézier curve at u (replicates glMap1f + glEvalMesh1),
// returning position and colour along a 1-D control-point run.
static void TDEvalBezierCurve3(const GLfloat *cpPos, const GLfloat *cpCol, int order, float u, float out[3], float col[4])
{
	if(order <= 0){ out[0]=out[1]=out[2]=0.0f; col[0]=col[1]=col[2]=col[3]=0.0f; return; }
	std::vector<float> x(order), y(order), z(order), r(order), g(order), b(order), a(order);
	for(int i=0;i<order;++i){ x[i]=cpPos[3*i]; y[i]=cpPos[3*i+1]; z[i]=cpPos[3*i+2]; if(cpCol){ r[i]=cpCol[4*i]; g[i]=cpCol[4*i+1]; b[i]=cpCol[4*i+2]; a[i]=cpCol[4*i+3]; } }
	for(int s=1;s<order;++s)
	{
		for(int i=0;i<order-s;++i)
		{
			x[i]=(1.0f-u)*x[i]+u*x[i+1];
			y[i]=(1.0f-u)*y[i]+u*y[i+1];
			z[i]=(1.0f-u)*z[i]+u*z[i+1];
			if(cpCol){ r[i]=(1.0f-u)*r[i]+u*r[i+1]; g[i]=(1.0f-u)*g[i]+u*g[i+1]; b[i]=(1.0f-u)*b[i]+u*b[i+1]; a[i]=(1.0f-u)*a[i]+u*a[i+1]; }
		}
	}
	out[0]=x[0]; out[1]=y[0]; out[2]=z[0];
	if(cpCol){ col[0]=r[0]; col[1]=g[0]; col[2]=b[0]; col[3]=a[0]; }
}

CTDSurfacePlotImpl::CTDSurfacePlotImpl(HWND hWnd) : CTDPlotImpl(hWnd)
{
	m_fTextureParams[0] = 0.0f;
	m_fTextureParams[1] = 0.0f;
	m_fTextureParams[2] = 2.0f;
	m_fTextureParams[3] = 0.0f;

	// [P2-4] Surface-geometry cache starts empty; built lazily on first draw.
	m_bSurfaceGeomValid = false;
	m_nSurfaceGeomGen = 0;
	m_bSurfaceGeomFill = true;
	m_bSurfaceGeomDirty = false;

	GetClsRange(0)->SetRange(-5, 5);
	GetClsRange(1)->SetRange(-5, 5);
	GetZDataRange();
	SetZRangeSet(false);
}

CTDSurfacePlotImpl::~CTDSurfacePlotImpl()
{
}

void	CTDSurfacePlotImpl::CopySettings(const CTDSurfacePlotImpl *src)
{
	CTDSurfacePlot::CopySettings(src);
	CTDPlotImpl::CopySettings(src);
}

void	CTDSurfacePlotImpl::CopyAll(const CTDSurfacePlotImpl *src)
{
	CTDSurfacePlot::CopyAll(src);
	CTDPlotImpl::CopyAll(src);
}

void	CTDSurfacePlotImpl::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForTDSurfacePlotImpl);

	CTDSurfacePlot::Serialize(ar);
	CTDPlotImpl::Serialize(ar);
}

void	CTDSurfacePlotImpl::GetDataRanges(double xRange[2], double yRange[2], double zRange[2])
{
	//memcpy(xRange, m_fXRange, 2*sizeof(double));
	//memcpy(yRange, m_fYRange, 2*sizeof(double));
	GetClsRange(0)->GetRange(xRange);
	GetClsRange(1)->GetRange(yRange);
	GetZDataRange();
	//memcpy(zRange, m_fZRange, 2*sizeof(double));
	GetClsRange(2)->GetRange(zRange);
}

void	CTDSurfacePlotImpl::SetContourRange(double xRange[2], double yRange[2])
{
	GetClsRange(0)->SetRange(xRange);
	GetClsRange(0)->SetRangeSet(true);
	GetClsRange(1)->SetRange(yRange);
	GetClsRange(1)->SetRangeSet(true);
	GetZDataRange();
}

void	CTDSurfacePlotImpl::SetContourRange(double xl, double xu, double yl, double yu)
{
	double xRange[2], yRange[2];
	xRange[0] = xl; xRange[1] = xu;
	yRange[0] = yl; yRange[1] = yu;
	SetContourRange(xRange, yRange);
	SetZRangeSet(false);
}

void	CTDSurfacePlotImpl::GetZDataRange()
{
	if(IsZRangeSet())return;
	
	double zl, zu;
	m_pParaField = this;
	bool bCreated = (m_vSurfaceCtrlPoints.size()==3*m_nXSteps*m_nYSteps);
	double x, y, val;
	double xRange[2], yRange[2], zRange[2];
	GetLastPlotRange(xRange, yRange, zRange);

	zl = fMaxVal;
	zu = -fMaxVal;
	for(int j=0; j<m_nYSteps; ++j)
	{
		for(int i=0; i<m_nXSteps; ++i)
		{
			if(bCreated)
			{
				val = m_vSurfaceCtrlPoints[3*(m_nXSteps*j+i)+2];
			}
			else
			{
				x = xRange[0] + i*(xRange[1] - xRange[0])/(m_nXSteps-1);
				y = yRange[0] + j*(yRange[1] - yRange[0])/(m_nYSteps-1);
				val = m_fcnField(x, y, m_pParaField);
			}
			if(val<zl)zl=val;
			if(val>zu)zu=val;
		}
	}
	GetClsRange(2)->SetOptimalRange(zl, zu);
	GetClsRange(2)->SetRangeSet(true);
}

void	CTDSurfacePlotImpl::GetZDataRange(double zRange[2])
{
	GetClsRange(2)->GetRange(zRange);
}

void	CTDSurfacePlotImpl::SetZDataRange(double zRange[2])
{
	SetZDataRange(zRange[0], zRange[1]);
}

void	CTDSurfacePlotImpl::SetZDataRange(double low, double high)
{
	GetClsRange(2)->SetRange(low, high);
	GetClsRange(2)->SetRangeSet(true);
}

void	CTDSurfacePlotImpl::GetPlotRange( double *xRange, double *yRange, double *zRange )
{
	GetDataRanges(xRange, yRange, zRange);
	
	double *pRange;
	double optRange[2];
	int	optNTicks, optMinorTicks;
	for(int i=0; i<3; ++i)
	{
		if(i==0)pRange = xRange;
		else if(i==1)pRange = yRange;
		else pRange = zRange;

		if(i==0)
		{
			if(IsXRangeSet())GetXRange(xRange);
		}
		else if(i==1)
		{
			if(IsYRangeSet())GetYRange(yRange);
		}
		if(i==2)
		{
			if(IsZRangeSet())GetClsRange(2)->GetRange(zRange);
		}

		if(pRange[0]==pRange[1])
		{
			if(pRange[0]==0.0)
			{
				pRange[0]-=0.5;
				pRange[1]+=0.5;
			}
			else
			{
				pRange[0]-=pow(10,floor(log10(fabs(pRange[0]))));;
				pRange[1]+=pow(10,floor(log10(fabs(pRange[0]))));;
			}
		}
		GetOptimalRangeExact( pRange, optRange, &optNTicks, &optMinorTicks );

		memcpy(pRange, optRange, 2*sizeof(double));
		GetClsRange(i)->SetRange(pRange[0],pRange[1]);
		if(GetClsRange(i)->IsAutoMajorTick())
			GetClsRange(i)->SetTickCount(optNTicks);
		if(GetClsRange(i)->IsAutoMinorTick())
			GetClsRange(i)->SetMinorTickCount(optMinorTicks);
	}
}

void	CTDSurfacePlotImpl::FinalDraw( HDC hDC, const RECT &destRect )
{
	if(!hDC)
	{
		CGlobal::SetLastError(_TEXT("Drawing HDC is null."));
		return;
	}

	wglMakeCurrent( hDC, m_hGLRC );
	TD3D11BeginFrame(hDC, destRect);

	// Draw the basics (frame / grids / labels — text still uses the legacy
	// fixed-function path inside the base, so TDGL is left in that state).
	CTDPlotImpl::FinalDraw( hDC, destRect );

	// [P2-4] Switch back to the shader pipeline for the dataset (surface) draw.
	TDGL().UseShader();

	// Draw the Datasets
	double xRange[2], yRange[2], zRange[2];
	GetLastPlotRange(xRange, yRange, zRange);

	TDGL().PushMatrix();
	InitEnv();
	DrawSurface(destRect, xRange, yRange, zRange);

	// [P3] OVERLAY axis-tip markers + text ON TOP of the surface. The base
	// FinalDraw drew them BEFORE DrawSurface, so the surface (which spans the
	// whole 10x10 base) painted over them. Re-apply the plot transform and draw
	// with depth/cull disabled so the reference markers and labels stay legible.
	TDGL().MatrixMode(TD_MODELVIEW); TDGL().LoadIdentity();
	InitialTransform();
	TDGL().Scalef(1.0f, 1.0f, m_fZCompressFactor);
	{
		bool dE = TDGL().IsEnabled(GL_DEPTH_TEST); TDGL().Disable(GL_DEPTH_TEST);
		bool cE = TDGL().IsEnabled(GL_CULL_FACE);  TDGL().Disable(GL_CULL_FACE);
		TDGL().Begin(TD_POINTS);
		TDGL().Color3f(1.0f,0.0f,0.0f); TDGL().Vertex3f(m_pfLen[0],0.0f,0.0f);
		TDGL().Color3f(0.0f,1.0f,0.0f); TDGL().Vertex3f(0.0f,m_pfLen[1],0.0f);
		TDGL().Color3f(0.0f,0.0f,1.0f); TDGL().Vertex3f(0.0f,0.0f,m_pfLen[2]);
		TDGL().Color3f(0.0f,0.0f,0.0f); TDGL().Vertex3f(0.0f,0.0f,0.0f);
		TDGL().End();
		if(cE) TDGL().Enable(GL_CULL_FACE);
		if(dE) TDGL().Enable(GL_DEPTH_TEST);
	}
	DrawAxisLabel();
	DrawAxisTick(xRange, yRange, zRange);
	if(m_bTitleShow) DrawTitle();

	if(TD3D11IsActive()) TD3D11EndFrame(hDC, destRect); else SwapBuffers( hDC );
 	ResetEnv();

	TDGL().PopMatrix();
	wglMakeCurrent(	hDC, NULL);
	
	//m_rctLastClientRect = destRect;
	SetLastClientRect(destRect);
}

void	CTDSurfacePlotImpl::DrawSurface( const RECT &destRect, double *xRange, double *yRange, double *zRange )
{
	TDGL().CheckErr("DS-start"); // [DEBUG]
	if(IsCreateMeshNeeded(destRect))
	{
		CreateMesh(xRange, yRange, zRange, m_pfLen);
		m_bPlotChanged = false;
		// [P2-4] The control-point cloud changed (field re-sampled / aspect
		// changed) → the cached Bézier-surface mesh must be rebuilt.
		m_bSurfaceGeomDirty = true;
	}

	// [P2-4] The lit, tessellated surface is drawn with back-face culling OFF
	// (the legacy code also disabled culling for the surface so both sides show).
	TDGL().Disable(GL_CULL_FACE);

	if(m_bSurfaceShow)
	{
		DrawSurfaceMesh();
	}

	// [P2-4] Control points + grid lines are drawn UNLIT (flat per-vertex colour,
	// matching the legacy glDisable(GL_LIGHTING) that bracketed the overlays).
	TDGL().SetLighting(false, 0.0f, 0.0f, 1.0f, 0.3f);
	DrawSurfaceOverlays(xRange, yRange, zRange);
	TDGL().CheckErr("DS-end"); // [DEBUG]
}

// [P2-4] Tessellate the piecewise-continuous tensor-product Bézier surface into a
// VBO (captured once, replayed each frame). This replaces the legacy
//   glMap2f(GL_MAP2_VERTEX_3/COLOR_4) + glMapGrid2f + glEvalMesh2(GL_FILL/GL_LINE)
// evaluator path (deleted in the GL 3.3 core migration). The geometry is built
// from the same control-point tiling and at the same mesh density, so the rendered
// surface is visually identical; the analytic normal from TDEvalBezierSurface is
// the GL_AUTO_NORMAL equivalent. The mesh is rebuilt only when the control points,
// the RC generation, or the fill/wireframe mode change.
void	CTDSurfacePlotImpl::DrawSurfaceMesh()
{
	// [P2-4] Resolve the z-range so the surface can be coloured by height via the
	// multicolour colormap (legacy GL_MAP2_COLOR_4 / per-vertex height colour).
	double zRange[2];
	{ double xr[2], yr[2]; GetLastPlotRange(xr, yr, zRange); }

	bool rebuild = (!m_bSurfaceGeomValid)
	              || (m_nSurfaceGeomGen != m_nRCGen)
	              || (m_bSurfaceGeomFill != m_bFill)
	              ||  m_bSurfaceGeomDirty;

	if(rebuild)
	{
		TDGL().CaptureBegin();

		int nX = (int)ceil((m_nXSteps-1.0)/(nMaxOpenGLUOrder-1.0));
		int nY = (int)ceil((m_nYSteps-1.0)/(nMaxOpenGLVOrder-1.0));

		bool haveCol = (m_vSurfaceCtrlColors.size() == (size_t)(4*m_nXSteps*m_nYSteps));

		for(int j=0; j<nY; ++j)
		{
			int ny1 = j*(nMaxOpenGLVOrder-1);
			int ny2 = ny1 + (nMaxOpenGLVOrder-1);
			if(ny2>=m_nYSteps)ny2 = m_nYSteps-1;
			int vorder = (j<nY-1) ? nMaxOpenGLVOrder : (m_nYSteps - (nY-1)*(nMaxOpenGLVOrder-1));

			for(int i=0; i<nX; ++i)
			{
				int nx1 = i*(nMaxOpenGLUOrder-1);
				int nx2 = nx1 + (nMaxOpenGLUOrder-1);
				if(nx2>=m_nXSteps)nx2 = m_nXSteps-1;
				int uorder = (i<nX-1) ? nMaxOpenGLUOrder : (m_nXSteps - (nX-1)*(nMaxOpenGLUOrder-1));

				const GLfloat *cpPos = &m_vSurfaceCtrlPoints[3*((size_t)ny1*m_nXSteps + nx1)];
				const GLfloat *cpCol = haveCol ? &m_vSurfaceCtrlColors[4*((size_t)ny1*m_nXSteps + nx1)] : NULL;

				int nu = nx2-nx1+1;   // = uorder (legacy glEvalMesh2 0..nu)
				int nv = ny2-ny1+1;   // = vorder

				if(m_bFill)
				{
					// GL_FILL: triangle mesh over the (nu x nv) sub-grid.
					TDGL().Begin(TD_TRIANGLES);
					for(int iv=0; iv<nv; ++iv)
					{
						float v0 = (float)iv/nv;
						float v1 = (float)(iv+1)/nv;
						for(int iu=0; iu<nu; ++iu)
						{
							float u0 = (float)iu/nu;
							float u1 = (float)(iu+1)/nu;
							float p00[3],c00[4],n00[3], p10[3],c10[4],n10[3];
							float p01[3],c01[4],n01[3], p11[3],c11[4],n11[3];
							TDEvalBezierSurface(cpPos,cpCol,uorder,vorder,m_nXSteps, u0,v0, p00,c00,n00);
							TDEvalBezierSurface(cpPos,cpCol,uorder,vorder,m_nXSteps, u1,v0, p10,c10,n10);
							TDEvalBezierSurface(cpPos,cpCol,uorder,vorder,m_nXSteps, u0,v1, p01,c01,n01);
							TDEvalBezierSurface(cpPos,cpCol,uorder,vorder,m_nXSteps, u1,v1, p11,c11,n11);
							// [P2-4] Derive the per-vertex colour from the height via the
							// multicolour colormap when no per-vertex control colours are
							// supplied. This restores the height-shaded surface that the
							// pre-migration evaluator produced (the legacy GL evaluated a
							// colour per vertex from z). Leaves cpCol-driven colour intact.
							if(!haveCol)
							{
								const GLfloat *m0=GetMapColor(p00[2],zRange); c00[0]=m0[0];c00[1]=m0[1];c00[2]=m0[2];c00[3]=m0[3];
								const GLfloat *m1=GetMapColor(p10[2],zRange); c10[0]=m1[0];c10[1]=m1[1];c10[2]=m1[2];c10[3]=m1[3];
								const GLfloat *m2=GetMapColor(p11[2],zRange); c11[0]=m2[0];c11[1]=m2[1];c11[2]=m2[2];c11[3]=m2[3];
								const GLfloat *m3=GetMapColor(p01[2],zRange); c01[0]=m3[0];c01[1]=m3[1];c01[2]=m3[2];c01[3]=m3[3];
							}
							// triangle 1: (00,10,11)
							TDGL().Normal3f(n00[0],n00[1],n00[2]); TDGL().Color4fv(c00); TDGL().Vertex3f(p00[0],p00[1],p00[2]);
							TDGL().Normal3f(n10[0],n10[1],n10[2]); TDGL().Color4fv(c10); TDGL().Vertex3f(p10[0],p10[1],p10[2]);
							TDGL().Normal3f(n11[0],n11[1],n11[2]); TDGL().Color4fv(c11); TDGL().Vertex3f(p11[0],p11[1],p11[2]);
							// triangle 2: (00,11,01)
							TDGL().Normal3f(n00[0],n00[1],n00[2]); TDGL().Color4fv(c00); TDGL().Vertex3f(p00[0],p00[1],p00[2]);
							TDGL().Normal3f(n11[0],n11[1],n11[2]); TDGL().Color4fv(c11); TDGL().Vertex3f(p11[0],p11[1],p11[2]);
							TDGL().Normal3f(n01[0],n01[1],n01[2]); TDGL().Color4fv(c01); TDGL().Vertex3f(p01[0],p01[1],p01[2]);
						}
					}
					TDGL().End();
				}
				else
				{
					// GL_LINE: wireframe of the same mesh (all u- and v- grid lines).
					for(int iv=0; iv<=nv; ++iv)
					{
						float v = (float)iv/nv;
						TDGL().Begin(TD_LINE_STRIP);
						for(int iu=0; iu<=nu; ++iu)
						{
							float u = (float)iu/nu;
							float p[3],c[4],n[3];
							TDEvalBezierSurface(cpPos,cpCol,uorder,vorder,m_nXSteps, u,v, p,c,n);
							TDGL().Normal3f(n[0],n[1],n[2]); TDGL().Color4fv(c); TDGL().Vertex3f(p[0],p[1],p[2]);
						}
						TDGL().End();
					}
					for(int iu=0; iu<=nu; ++iu)
					{
						float u = (float)iu/nu;
						TDGL().Begin(TD_LINE_STRIP);
						for(int iv=0; iv<=nv; ++iv)
						{
							float v = (float)iv/nv;
							float p[3],c[4],n[3];
							TDEvalBezierSurface(cpPos,cpCol,uorder,vorder,m_nXSteps, u,v, p,c,n);
							TDGL().Normal3f(n[0],n[1],n[2]); TDGL().Color4fv(c); TDGL().Vertex3f(p[0],p[1],p[2]);
						}
						TDGL().End();
					}
				}
			}
		}

		TDGL().CaptureEnd(m_capturedSurface);
		m_bSurfaceGeomValid = true;
		m_nSurfaceGeomGen   = m_nRCGen;
		m_bSurfaceGeomFill  = m_bFill;
		m_bSurfaceGeomDirty = false;
	}

	// [P2] Build the height-colormap stops and hand them to the shader. Triangle
	// primitives on the AMD Radeon 610M driver cannot read per-vertex colour, so
	// the surface fill is coloured in the shader from a_pos.z (which spans
	// [0, m_pfLen[2]] by the CreateMesh zScale mapping). This reproduces the
	// legacy per-vertex GetMapColor shading exactly for ht in [0,1].
	float stops[8][4];
	int nStops = 0;
	stops[nStops][0] = 0.0f; stops[nStops][1] = m_pfColor1[0]; stops[nStops][2] = m_pfColor1[1]; stops[nStops][3] = m_pfColor1[2]; ++nStops;
	if(m_bMultiColor)
	{
		int nMc = GetMultiColorCount();
		for(int j=0; j<nMc && nStops<7; ++j)
		{
			stops[nStops][0] = (float)m_vMultiColorPoint[5*j+0];
			stops[nStops][1] = (float)m_vMultiColorPoint[5*j+1];
			stops[nStops][2] = (float)m_vMultiColorPoint[5*j+2];
			stops[nStops][3] = (float)m_vMultiColorPoint[5*j+3];
			++nStops;
		}
	}
	if(nStops < 8)
	{
		stops[nStops][0] = 1.0f; stops[nStops][1] = m_pfColor2[0]; stops[nStops][2] = m_pfColor2[1]; stops[nStops][3] = m_pfColor2[2]; ++nStops;
	}
	TDGL().SetHeightColor(true, m_pfLen[2], nStops, stops);

	// [P2-4] Lambert shading (model-space directional light + ambient) for the
	// surface, matching the legacy GL_LIGHT0 setup; replay then drops lighting so
	// the overlays that follow stay unlit.
	TDGL().SetLighting(true, 0.4f, 0.5f, 1.0f, 0.35f);
	TDGL().Replay(m_capturedSurface, m_bFill);
	TDGL().CheckErr("DS-afterMeshReplay"); // [DEBUG]
	TDGL().SetLighting(false, 0.0f, 0.0f, 1.0f, 0.3f);
	TDGL().SetHeightColor(false, 0.0f, 0, NULL);
}

// [P2-4] Control-point markers and surface grid lines. Replaces the legacy
// immediate-mode GL_POINTS / GL_LINE_STRIP and the glMap1f + glEvalMesh1
// "mapped" grid evaluator. Drawn with lighting OFF so colours are flat per-vertex.
void	CTDSurfacePlotImpl::DrawSurfaceOverlays( double *xRange, double *yRange, double *zRange )
{
	bool haveCol = (m_vSurfaceCtrlColors.size() == (size_t)(4*m_nXSteps*m_nYSteps));

	// ---- Control points ----
	if(m_bCtrlPointsShow)
	{
		TDGL().PointSize(m_fCtrlPointsSize);
		if(m_bCtrlPointsColorMono) TDGL().Color4fv(m_pfCtrlPointsMonoColor);
		TDGL().Begin(TD_POINTS);
		for(int j=0; j<m_nYSteps; ++j)
		{
			for(int i=0; i<m_nXSteps; ++i)
			{
				if(!m_bCtrlPointsColorMono) TDGL().Color4fv(&m_vSurfaceCtrlColors[4*((size_t)m_nXSteps*j+i)+0]);
				TDGL().Vertex3f(m_vSurfaceCtrlPoints[3*((size_t)m_nXSteps*j+i)+0],
				                m_vSurfaceCtrlPoints[3*((size_t)m_nXSteps*j+i)+1],
				                m_vSurfaceCtrlPoints[3*((size_t)m_nXSteps*j+i)+2]);
			}
		}
		TDGL().End();
	}

	// ---- Surface grids (U and/or V) ----
	if(m_bSurfaceGridsUShow || m_bSurfaceGridsVShow)
	{
		TDGL().LineWidth(m_fSurfaceGridsLineWidth);
		if(m_bSurfaceGridsColorMono) TDGL().Color4fv(m_pfSurfaceGridsMonoColor);

		if(!m_bSurfaceGridsMapped)
		{
			// Unmapped grids run directly through the control-point cloud.
			if(m_bSurfaceGridsUShow)
			{
				for(int j=0; j<m_nYSteps; ++j)
				{
					TDGL().Begin(TD_LINE_STRIP);
					for(int i=0; i<m_nXSteps; ++i)
					{
						if(!m_bSurfaceGridsColorMono) TDGL().Color4fv(&m_vSurfaceCtrlColors[4*((size_t)m_nXSteps*j+i)+0]);
						TDGL().Vertex3f(m_vSurfaceCtrlPoints[3*((size_t)m_nXSteps*j+i)+0],
						                m_vSurfaceCtrlPoints[3*((size_t)m_nXSteps*j+i)+1],
						                m_vSurfaceCtrlPoints[3*((size_t)m_nXSteps*j+i)+2]);
					}
					TDGL().End();
				}
			}
			if(m_bSurfaceGridsVShow)
			{
				for(int i=0; i<m_nXSteps; ++i)
				{
					TDGL().Begin(TD_LINE_STRIP);
					for(int j=0; j<m_nYSteps; ++j)
					{
						if(!m_bSurfaceGridsColorMono) TDGL().Color4fv(&m_vSurfaceCtrlColors[4*((size_t)m_nXSteps*j+i)+0]);
						TDGL().Vertex3f(m_vSurfaceCtrlPoints[3*((size_t)m_nXSteps*j+i)+0],
						                m_vSurfaceCtrlPoints[3*((size_t)m_nXSteps*j+i)+1],
						                m_vSurfaceCtrlPoints[3*((size_t)m_nXSteps*j+i)+2]);
					}
					TDGL().End();
				}
			}
		}
		else
		{
			// Mapped grids replicate glMap1f + glEvalMesh1 (Bézier curves, tiled
			// in ≤32-point runs because the legacy evaluator capped the order).
			int nX = (int)ceil((m_nXSteps-1.0)/(nMaxOpenGLUOrder-1.0));
			int nY = (int)ceil((m_nYSteps-1.0)/(nMaxOpenGLVOrder-1.0));
			int nx1, nx2, ny1, ny2, uorder, vorder;

			if(m_bSurfaceGridsUShow)
			{
				for(int j=0; j<m_nYSteps; ++j)
				{
					for(int i=0; i<nX; ++i)
					{
						nx1 = i*(nMaxOpenGLUOrder-1);
						nx2 = nx1 + (nMaxOpenGLUOrder-1);
						if(nx2>=m_nXSteps)nx2 = m_nXSteps-1;
						uorder = (i<nX-1) ? nMaxOpenGLUOrder : (m_nXSteps - (nX-1)*(nMaxOpenGLUOrder-1));
						const GLfloat *cpPos = &m_vSurfaceCtrlPoints[3*((size_t)j*m_nXSteps + nx1)];
						const GLfloat *cpCol = (!m_bSurfaceGridsColorMono && haveCol) ? &m_vSurfaceCtrlColors[4*((size_t)j*m_nXSteps + nx1)] : NULL;
						TDGL().Begin(TD_LINE_STRIP);
						for(int k=0; k<=uorder; ++k)
						{
							float u = (float)k/uorder;
							float p[3],c[4];
							TDEvalBezierCurve3(cpPos,cpCol,uorder,u,p,c);
							TDGL().Color4fv(c);
							TDGL().Vertex3f(p[0],p[1],p[2]);
						}
						TDGL().End();
					}
				}
			}
			if(m_bSurfaceGridsVShow)
			{
				for(int i=0; i<m_nXSteps; ++i)
				{
					for(int j=0; j<nY; ++j)
					{
						ny1 = j*(nMaxOpenGLVOrder-1);
						ny2 = ny1 + (nMaxOpenGLVOrder-1);
						if(ny2>=m_nYSteps)ny2 = m_nYSteps-1;
						vorder = (j<nY-1) ? nMaxOpenGLVOrder : (m_nYSteps - (nY-1)*(nMaxOpenGLVOrder-1));
						const GLfloat *cpPos = &m_vSurfaceCtrlPoints[3*((size_t)ny1*m_nXSteps + i)];
						const GLfloat *cpCol = (!m_bSurfaceGridsColorMono && haveCol) ? &m_vSurfaceCtrlColors[4*((size_t)ny1*m_nXSteps + i)] : NULL;
						TDGL().Begin(TD_LINE_STRIP);
						for(int k=0; k<=vorder; ++k)
						{
							float v = (float)k/vorder;
							float p[3],c[4];
							TDEvalBezierCurve3(cpPos,cpCol,vorder,v,p,c);
							TDGL().Color4fv(c);
							TDGL().Vertex3f(p[0],p[1],p[2]);
						}
						TDGL().End();
					}
				}
			}
		}
	}
}

double		CTDSurfacePlotImpl::GetStepValue(int index, double v1, double v2, int nSegs, bool bExponential)
{
	if(v1 == v2)return v1;

	if(!m_bExponential)
	{
		return v1+index*(v2-v1)/nSegs;
	}
	else
	{
		if(v1!=0.0)
			return v1*pow(pow(fabs(v2/v1), 1.0/nSegs)*sign(v2/v1),index);
		else
			return sign(v2)*exp(log(fabs(v2))/nSegs*index);
	}
}

void	CTDSurfacePlotImpl::InitEnv()
{
// 	GLfloat light_diffuse[]= { 0.0f, 0.0f, 0.4f, 1.0f};   /* 蓝色 */
// 	//GLfloat light_ambient[] = {0.9f, 0.6f, 0.8f, 1.0f};
// 	GLfloat light_position[4];
// 	
// 	GLfloat mat1_ambient[]= { 0.8f, 0.8f, 0.8f, 1.0f };
//     GLfloat mat1_diffuse[]= { 0.8f, 0.0f, 0.8f, 1.0f };    /* 紫色 */
//     GLfloat mat1_specular[] = { 1.0f, 0.0f, 1.0f, 1.0f };
//     GLfloat mat1_shininess[] = { 50.0f };
// 
// 	GLfloat mat2_ambient[]= { 0.8f, 0.8f, 0.8f, 1.0f };
//     GLfloat mat2_diffuse[]= { 0.1f, 0.5f, 0.4f, 1.0f };    /* 紫色 */
//     GLfloat mat2_specular[] = { 1.0f, 0.0f, 1.0f, 1.0f };
//     GLfloat mat2_shininess[] = { 50.0f };
// 	
// 	glEnable(GL_LIGHTING);
// 	glEnable(GL_LIGHT0);
// 	glEnable(GL_LIGHT1);
// 	
// 	light_position[0] = m_pfLen[0];
// 	light_position[1] = m_pfLen[1];
// 	light_position[2] = m_pfLen[2];
// 	light_position[3] = 1.0f;
// 	//glLightfv(GL_LIGHT0, GL_AMBIENT, light_ambient);
// 	glLightfv(GL_LIGHT0, GL_DIFFUSE, light_diffuse);
// 	glLightfv(GL_LIGHT0, GL_POSITION, light_position);
// 	light_position[0] = 0.0f;
// 	light_position[1] = 0.0f;
// 	light_position[2] = 0.0f;
// 	light_position[3] = 1.0f;
// 	//glLightfv(GL_LIGHT1, GL_AMBIENT, light_ambient);
// 	glLightfv(GL_LIGHT1, GL_DIFFUSE, light_diffuse);
// 	glLightfv(GL_LIGHT1, GL_POSITION, light_position);
// 
// 	glMaterialfv(GL_FRONT, GL_AMBIENT, mat1_ambient);
// 	glMaterialfv(GL_FRONT, GL_DIFFUSE, mat1_diffuse);
// 	glMaterialfv(GL_FRONT, GL_SPECULAR, mat1_specular);
// 	glMaterialfv(GL_FRONT, GL_SHININESS, mat1_shininess);
// 	glMaterialfv(GL_BACK, GL_AMBIENT, mat2_ambient);
// 	glMaterialfv(GL_BACK, GL_DIFFUSE, mat2_diffuse);
// 	glMaterialfv(GL_BACK, GL_SPECULAR, mat2_specular);
// 	glMaterialfv(GL_BACK, GL_SHININESS, mat2_shininess);
// 	
// 	glPointSize(5.0f);
// 	glColor3f(1.0f, 0.0f, 0.0f);
// 	glBegin(GL_POINTS);
// 		glVertex3fv(light_position);
// 	glEnd();

	// [P2-4] Depth test is already enabled by the base FinalDraw, so nothing is
	// needed for that here. The surface is lit with the TDGL shader Lambert term
	// (a model-space directional light + ambient), replacing the legacy GL_LIGHT0 /
	// GL_LIGHT_MODEL_TWO_SIDE fixed-function setup. DrawSurfaceMesh brackets the
	// actual lit replay, so this simply establishes the default; ResetEnv clears it.
	TDGL().SetLighting(true, 0.4f, 0.5f, 1.0f, 0.35f);

	//
// 	double xRange[2], yRange[2], zRange[2];
// 	GetDataRanges(xRange, yRange, zRange);
// 	m_fTextureParams[2] = float(1.0f/zRange[1]);
// 	
// 	BuildImage();
// 	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
// 	glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_BLEND);
// 	glTexParameterf(GL_TEXTURE_1D, GL_TEXTURE_WRAP_S, GL_REPEAT);
// 	glTexParameterf(GL_TEXTURE_1D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
// 	glTexParameterf(GL_TEXTURE_1D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
// 	glTexImage1D(GL_TEXTURE_1D, 0, 3, nTextureWidth, 0, GL_RGB, GL_UNSIGNED_BYTE, m_mImage);
// 	glTexGeni(GL_S, GL_TEXTURE_GEN_MODE, GL_OBJECT_LINEAR);
// 	glTexGenfv(GL_S, GL_OBJECT_PLANE, m_fTextureParams);
// 	glEnable(GL_TEXTURE_GEN_S);
// 	glEnable(GL_TEXTURE_1D);
}

void	CTDSurfacePlotImpl::ResetEnv()
{
	// [P2-4] Drop the surface lighting so the next frame's overlays / other
	// datasets are drawn unlit (flat per-vertex colour). Depth test is left to
	// the base FinalDraw, which re-enables it every frame.
	TDGL().SetLighting(false, 0.0f, 0.0f, 1.0f, 0.3f);
}

void	CTDSurfacePlotImpl::OnGLContextLost()
{
	// [P2-4] Release the RC-bound surface VBO/VAO, then defer to the base which
	// bumps m_nRCGen (forcing a rebuild of the static-geometry cache too) and
	// invalidates the title-font glyph cache.
	TDGL().FreeCaptured(m_capturedSurface);
	m_bSurfaceGeomValid = false;
	CTDPlotImpl::OnGLContextLost();
}

void	CTDSurfacePlotImpl::BuildImage()
{
	for(int j=0; j<nTextureWidth; ++j)
	{
		m_mImage[3*j+0] = 3*j;
		m_mImage[3*j+1] = 255-3*j;
		m_mImage[3*j+2] = 0;
	}
}

bool	CTDSurfacePlotImpl::IsCreateMeshNeeded( const RECT &destRect)
{
	static double sratio;
	double ratio = Width(destRect)/(Height(destRect)==0?1.0:Height(destRect));
	if(!FloatEqual(sratio, ratio))
	{
		sratio = ratio;
		return true;
	}
	if(m_bPlotChanged)return true;
	if(m_vSurfaceCtrlPoints.size()!=3*m_nXSteps*m_nYSteps)return true;
	if(m_vSurfaceCtrlColors.size()!=4*m_nXSteps*m_nYSteps)return true;

	return false;
}

//////////////////////////////////////////////////////////////////////////////////
//

CTDSurfacePlotImplI::CTDSurfacePlotImplI( HWND hWnd) : CTDSurfacePlotImpl(hWnd)
{
	
}

CTDSurfacePlotImplI::~CTDSurfacePlotImplI()
{
	
}

void	CTDSurfacePlotImplI::CopySettings(const CTDSurfacePlotImplI *src)
{
	CTDSurfacePlotImpl::CopySettings(src);
	CTDHandler<CTDSurfacePlotImplI>::CopySettings(src);
}

void	CTDSurfacePlotImplI::CopyAll(const CTDSurfacePlotImplI *src)
{
	CTDSurfacePlotImpl::CopyAll(src);
	CTDHandler<CTDSurfacePlotImplI>::CopyAll(src);
}

void	CTDSurfacePlotImplI::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForTDSurfacePlotImplI);

	CTDSurfacePlotImpl::Serialize(ar);
	CTDHandler<CTDSurfacePlotImplI>::Serialize(ar);
}
