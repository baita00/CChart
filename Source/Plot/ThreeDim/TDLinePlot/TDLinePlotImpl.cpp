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
#include "TDLinePlotImpl.h"
#include "../TDPlot/Axis3DImpl.h"
#include "../../Basic/PlotUtility.h"
#include "../../Basic/MyDeclares.h"
#include <vector>

using namespace NsCChart;

// [P2-3] Evaluate a degree (order-1) Bezier curve at parameter u via de Casteljau.
// Replaces the GL glMap1f/glEvalCoord1f evaluator path (removed in the GL 3.3 core
// migration). cp points to 3*order floats (x,y,z interleaved).
static void TDEvalBezier3(const GLfloat *cp, int order, float u, float out[3])
{
	if(order <= 0) { out[0]=out[1]=out[2]=0.0f; return; }
	std::vector<float> x(order), y(order), z(order);
	for(int i=0;i<order;++i){ x[i]=cp[3*i]; y[i]=cp[3*i+1]; z[i]=cp[3*i+2]; }
	for(int r=1;r<order;++r)
	{
		for(int i=0;i<order-r;++i)
		{
			x[i]=(1.0f-u)*x[i]+u*x[i+1];
			y[i]=(1.0f-u)*y[i]+u*y[i+1];
			z[i]=(1.0f-u)*z[i]+u*z[i+1];
		}
	}
	out[0]=x[0]; out[1]=y[0]; out[2]=z[0];
}

CTDLinePlotImpl::CTDLinePlotImpl(HWND hWnd) : CTDPlotImpl(hWnd)
{
}

CTDLinePlotImpl::~CTDLinePlotImpl()
{
}

void	CTDLinePlotImpl::CopySettings(const CTDLinePlotImpl *src)
{
	CTDLinePlot::CopySettings(src);
	CTDPlotImpl::CopySettings(src);
	CDataSet3DImpl<CTDLinePlotImpl>::CopySettings(src);
}

void	CTDLinePlotImpl::CopyAll(const CTDLinePlotImpl *src)
{
	CTDLinePlot::CopyAll(src);
	CTDPlotImpl::CopyAll(src);
	CDataSet3DImpl<CTDLinePlotImpl>::CopyAll(src);
}

void	CTDLinePlotImpl::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForTDLinePlotImpl);

	CTDLinePlot::Serialize(ar);
	CTDPlotImpl::Serialize(ar);
	CDataSet3DImpl<CTDLinePlotImpl>::Serialize(ar);
}

void	CTDLinePlotImpl::GetDataRange1D( int whichDim, double *range )
{
	int i;
	for(i=0; i<GetPlotDataCount(); ++i)
	{
		GetAbsPlotData(i)->GetDataRange(whichDim);
	}
	range[0] = 1e63;
	range[1] = -1e63;
	for(i=0; i<GetPlotDataCount(); ++i)
	{
		if(range[0]>GetAbsPlotData(i)->GetDataRange1D(whichDim)[0])range[0]=GetAbsPlotData(i)->GetDataRange1D(whichDim)[0];
		if(range[1]<GetAbsPlotData(i)->GetDataRange1D(whichDim)[1])range[1]=GetAbsPlotData(i)->GetDataRange1D(whichDim)[1];
	}
}

void	CTDLinePlotImpl::GetPlotRange( double *xRange, double *yRange, double *zRange )
{
	GetDataRanges(xRange, yRange);
	GetDataRange1D(2, zRange);
	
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
		GetOptimalRange( pRange, optRange, &optNTicks, &optMinorTicks, false, true, true, true, false, false );
		memcpy(pRange, optRange, 2*sizeof(double));
		GetClsRange(i)->SetRange(pRange[0],pRange[1]);
		GetClsRange(i)->SetTickCount(optNTicks);
		GetClsRange(i)->SetMinorTickCount(optMinorTicks);
	}
}

void	CTDLinePlotImpl::FinalDraw( HDC hDC, const RECT &destRect )
{
	if(!hDC)
	{
		CGlobal::SetLastError(_TEXT("Drawing HDC is null."));
		return;
	}

	if(GetPlotDataCount() <= 0)
	{
		// [P2-3] No data: clear to the background colour. Driven through TDGL; the
		// base (CTDPlotImpl::FinalDraw) is intentionally not called here so the bare
		// white frame matches the historical no-data path.
		if(TD3D11BeginFrame(hDC, destRect))
		{
			TDGL().ClearColor(1.0f, 1.0f, 1.0f, 0.0f);
			TDGL().Clear(GL_COLOR_BUFFER_BIT);
			TD3D11EndFrame(hDC, destRect);
			return;
		}
		TDGL().ClearColor(1.0f, 1.0f, 1.0f, 0.0f);
		TDGL().Clear(GL_COLOR_BUFFER_BIT);
		return;
	}

	double xRange[2], yRange[2], zRange[2];
	GetPlotRange(xRange, yRange, zRange);

	wglMakeCurrent( hDC, m_hGLRC);
	TD3D11BeginFrame(hDC, destRect);

	// [P2-3] CTDPlotImpl::FinalDraw already configures CULL_FACE/DEPTH_TEST, clears
	// the depth buffer, sets up the projection + model-view (via TDGL) and draws the
	// cached static geometry + text. We simply re-bind the modern pipeline (the base
	// ends on the fixed-function text path) and draw the dataset on top.
	CTDPlotImpl::FinalDraw( hDC, destRect );
	TDGL().UseShader();
	SetPlotColors();
	DrawDataSet(xRange, yRange, zRange);
	
	if(TD3D11IsActive()) TD3D11EndFrame(hDC, destRect); else SwapBuffers( hDC );
	
	wglMakeCurrent(	hDC, NULL);
	//m_rctLastClientRect = destRect;
	SetLastClientRect(destRect);
}

void	CTDLinePlotImpl::DrawDataSet( double *xRange, double *yRange, double *zRange )
{
	for(int i=0; i<GetPlotDataCount(); ++i)
	{
		TDGL().PushMatrix();
		DrawSinglePlotData(i, xRange, yRange, zRange);
		TDGL().PopMatrix();
	}
}

void		CTDLinePlotImpl::DrawSinglePlotData( int which, double *xRange, double *yRange, double *zRange )
{
	if(which<0 || which >= GetPlotDataCount() )return;
	CPlotData<DataPoint3D> *pDataSet = GetAbsPlotData(which);
	if(pDataSet->GetDataCount()<=0)return;

	double xScale, yScale, zScale;
	double x, y, z;
	DataPoint3D dp;
	xScale = m_pfLen[0]/(xRange[1] - xRange[0]);
	yScale = m_pfLen[1]/(yRange[1] - yRange[0]);
	zScale = m_pfLen[2]/(zRange[1] - zRange[0]);

	int plottype = GetAbsPlotData(which)->GetPlotType();
	if(plottype == kTDPlotBezier && pDataSet->GetDataCount()<4)
		plottype = kTDPlotConnected;

	// [P1-B] Bezier curves are interactive, normally small, and use a transient
	// control-point array + glMap1f, so they are drawn directly (not cached).
	if(plottype == kTDPlotBezier)
	{
		GLfloat *CtrlPoints;
		int NumOfCP;
		if(pDataSet->GetDataCount() <= 32)
			NumOfCP = pDataSet->GetDataCount();
		else
			NumOfCP = 32;
		CtrlPoints = new GLfloat[3*NumOfCP];
		int j;
		for(int i=0; i<NumOfCP; ++i)
		{
			if(pDataSet->GetDataCount() <= 32)
			{
				j=i;
			}
			else
			{
				j=int(i*(pDataSet->GetDataCount()-1.0f)/GLfloat(NumOfCP-1.0f));
			}
			dp = pDataSet->GetData()[j];
			x = xScale * ( dp.val[0] - xRange[0] );
			y = yScale * ( dp.val[1] - yRange[0] );
			z = zScale * ( dp.val[2] - zRange[0] );
			
			CtrlPoints[3*i+0] = (GLfloat)x;
			CtrlPoints[3*i+1] = (GLfloat)y;
			CtrlPoints[3*i+2] = (GLfloat)z;
		}

		// [P2-3] Replace the GL evaluator (glMap1f + glEvalCoord1f) with a software
		// de-Casteljau subdivision: the same Bezier curve, emitted through the TDGL
		// immediate-mode emulator and drawn with the current MVP.
		TDGL().Color3fv(GetAbsPlotData(which)->GetGlPlotColor());
		TDGL().LineWidth(1.0f);
		TDGL().Begin(TD_LINE_STRIP);
		{
			float pt[3];
			const int nSub = (m_nNurbsPoints>0)?m_nNurbsPoints:40;	/* [FIX G-26] */
			for(int i=0; i<=nSub; ++i)
			{
				TDEvalBezier3(CtrlPoints, NumOfCP, (GLfloat)i/(GLfloat)nSub, pt);	/* [FIX G-26] */
				TDGL().Vertex3f(pt[0], pt[1], pt[2]);
			}
		}
		TDGL().End();

		delete []CtrlPoints;
		
		if(GetAbsPlotData(which)->IsMarkerShow())
			DrawMarkers(which, xRange, yRange, zRange);
		return;
	}

	// [P1-B] Scatter / connected: compile the vertex stream into a per-dataset
	// display list and replay it on every redraw. The list is rebuilt only when a
	// self-correcting signature changes (point count, ranges, m_pfLen, colour,
	// marker settings), when the dataset's "data changed" flag is set, or when the
	// RC generation (m_nRCGen) changes. Rotating/zooming the scene leaves the
	// signature intact, so the cached list is reused as-is.
	double sig[16];
	int n = 0;
	sig[n++] = (double)pDataSet->GetDataCount();
	sig[n++] = xRange[0]; sig[n++] = xRange[1];
	sig[n++] = yRange[0]; sig[n++] = yRange[1];
	sig[n++] = zRange[0]; sig[n++] = zRange[1];
	sig[n++] = m_pfLen[0]; sig[n++] = m_pfLen[1]; sig[n++] = m_pfLen[2];
	GLfloat *clr = GetAbsPlotData(which)->GetGlPlotColor();
	sig[n++] = clr[0]; sig[n++] = clr[1]; sig[n++] = clr[2];
	sig[n++] = (double)plottype;
	sig[n++] = (double)(GetAbsPlotData(which)->IsMarkerShow()?1:0);
	sig[n++] = (double)GetAbsPlotData(which)->GetMarkerSize();
	const int nSig = n; // 16 entries; must stay <= 16

	// Consume the dataset's "data changed" flag as a forced rebuild trigger.
	bool force = GetAbsPlotData(which)->IsForceUpdate();
	GetAbsPlotData(which)->SetForceUpdate(false);

	SLineGeomCache &entry = m_mapLineGeom[which];
	bool rebuild = (!entry.valid) || (entry.gen != m_nRCGen) || force;
	if(!rebuild)
	{
		for(int i=0; i<nSig; ++i)
		{
			if(entry.sig[i] != sig[i]) { rebuild = true; break; }
		}
	}

	if(rebuild)
	{
		// [P2-3] Replace the legacy display list with a VBO capture. DrawDataSet has
		// already pushed the per-dataset model-view, so the vertices are recorded in
		// model space and replayed under the current MVP on every redraw (identical
		// to the old display-list behaviour, including correct rotation/zoom).
		// Free a stale VBO/VAO first if the RC generation changed (the old handle
		// belongs to a now-dead context).
		if(entry.gen != m_nRCGen) TDGL().FreeCaptured(entry.geom);

		TDGL().CaptureBegin();
		TDGL().Color3fv(clr);
		TDGL().LineWidth(1.0f);
		if(plottype == kTDPlotScatter)
		{
			TDGL().PointSize((GLfloat)GetAbsPlotData(which)->GetMarkerSize());
			TDGL().Begin(TD_POINTS);
			for(int i=0; i<(int)pDataSet->GetDataCount(); ++i)
			{
				dp = pDataSet->GetData()[i];
				x = xScale * ( dp.val[0] - xRange[0] );
				y = yScale * ( dp.val[1] - yRange[0] );
				z = zScale * ( dp.val[2] - zRange[0] );
				TDGL().Vertex3f((GLfloat)x, (GLfloat)y, (GLfloat)z);
			}
			TDGL().End();
		}
		else // kTDPlotConnected
		{
			TDGL().Begin(TD_LINE_STRIP);
			for(int i=0; i<(int)pDataSet->GetDataCount(); ++i)
			{
				dp = pDataSet->GetData()[i];
				x = xScale * ( dp.val[0] - xRange[0] );
				y = yScale * ( dp.val[1] - yRange[0] );
				z = zScale * ( dp.val[2] - zRange[0] );
				TDGL().Vertex3f((GLfloat)x, (GLfloat)y, (GLfloat)z);
			}
			TDGL().End();
		}

		// [P2-3] Markers are recorded into the same capture so they replay with the
		// data (as a separate POINTS group carrying its own point size).
		if(GetAbsPlotData(which)->IsMarkerShow())
			DrawMarkers(which, xRange, yRange, zRange);

		TDGL().CaptureEnd(entry.geom);
		entry.valid = true;
		entry.gen = m_nRCGen;
		for(int i=0; i<nSig; ++i) entry.sig[i] = sig[i];
	}

	TDGL().Replay(entry.geom);
}

void	CTDLinePlotImpl::DrawMarkers( int which, double *xRange, double *yRange, double *zRange )
{
	if(which<0 || which >= GetPlotDataCount() )return;
	CPlotDataImpl<DataPoint3D> *pDataSet = GetAbsPlotData(which);
	
	double xScale, yScale, zScale;
	double x, y, z;
	DataPoint3D dp;
	xScale = m_pfLen[0]/(xRange[1] - xRange[0]);
	yScale = m_pfLen[1]/(yRange[1] - yRange[0]);
	zScale = m_pfLen[2]/(zRange[1] - zRange[0]);

	TDGL().Color3fv(GetAbsPlotData(which)->GetGlPlotColor());
	TDGL().PointSize((GLfloat)GetAbsPlotData(which)->GetMarkerSize());
	TDGL().Begin(TD_POINTS);
	for(int i=0; i<(int)pDataSet->GetDataCount(); ++i)
	{
		dp = pDataSet->GetData()[i];
		x = xScale * ( dp.val[0] - xRange[0] );
		y = yScale * ( dp.val[1] - yRange[0] );
		z = zScale * ( dp.val[2] - zRange[0] );
		
		TDGL().Vertex3f((GLfloat)x, (GLfloat)y, (GLfloat)z);
	}
	TDGL().End();
}

void	CTDLinePlotImpl::OnGLContextLost()
{
	// [P2-3] Free every per-dataset line-geometry VBO/VAO before the GL context is
	// torn down, so we never replay a dead handle. The base then bumps m_nRCGen and
	// invalidates the static-geometry cache.
	for(std::map<int, SLineGeomCache>::iterator it = m_mapLineGeom.begin(); it != m_mapLineGeom.end(); ++it)
		TDGL().FreeCaptured(it->second.geom);
	CTDPlotImpl::OnGLContextLost();
}

//////////////////////////////////////////////////////////////////////////////////
//

CTDLinePlotImplI::CTDLinePlotImplI( HWND hWnd) : CTDLinePlotImpl(hWnd)
{

}

CTDLinePlotImplI::~CTDLinePlotImplI()
{

}

void	CTDLinePlotImplI::CopySettings(const CTDLinePlotImplI *src)
{
	CTDLinePlotImpl::CopySettings(src);
	CTDHandler<CTDLinePlotImplI>::CopySettings(src);
}

void	CTDLinePlotImplI::CopyAll(const CTDLinePlotImplI *src)
{
	CTDLinePlotImpl::CopyAll(src);
	CTDHandler<CTDLinePlotImplI>::CopyAll(src);
}

void	CTDLinePlotImplI::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForTDLinePlotImplI);

	CTDLinePlotImpl::Serialize(ar);
	CTDHandler<CTDLinePlotImplI>::Serialize(ar);
}
