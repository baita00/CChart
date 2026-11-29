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

#pragma once

#include <map>
#include "../TDPlot/TDPlotImpl.h"
#include "../TDPlot/TDHandler.h"
#include "TDLinePlot.h"
#include "DataSet3DImpl.h"

Declare_Namespace_CChart

class CTDLinePlotImpl : public CTDLinePlot,
						public CTDPlotImpl,
						public CDataSet3DImpl<CTDLinePlotImpl>
{
public:
	CTDLinePlotImpl(HWND hWnd);
	~CTDLinePlotImpl();

	DECLARE_SETTING_FUNCS_FULL_PARENT_INITOR(CTDLinePlotImpl, CTDPlotImpl, plot->GetWnd());
	DECLARE_MYSERIAL(CTDLinePlotImpl);

	virtual	TCHAR*		GetTypeName(){return _TEXT("TDLinePlot");}
	virtual	void		FinalDraw( HDC hDC, const RECT &destRect );

protected:
	void		GetDataRange1D( int whichDim, double *range );//virtual funciton from CRanges
	void		GetPlotRange( double *xRange, double *yRange, double *zRange );

	void		DrawDataSet( double *xRange, double *yRange, double *zRange );
	void		DrawSinglePlotData( int which, double *xRange, double *yRange, double *zRange );
	void		DrawMarkers( int which, double *xRange, double *yRange, double *zRange );

	// [P2-3] Free every per-dataset line-geometry VBO/VAO (RC-bound GPU resources)
	// before the context is torn down, so we never replay a dead handle. The base
	// then bumps m_nRCGen and invalidates the static-geometry cache.
	virtual	void	OnGLContextLost() override;

	// [P2-3] Per-dataset line/scatter geometry cache. Replaces the legacy display
	// list with a VBO capture (mirrors CTDPlotImpl::DrawStaticGeometry). The vertex
	// stream (scaled into model space) is captured once into a VBO and replayed on
	// every redraw, so rotating/zooming a dense point cloud no longer re-emits
	// thousands of glVertex calls. Rebuilt only when the self-correcting signature
	// (point count, ranges, m_pfLen, colour, marker settings) changes, when the
	// dataset's "data changed" flag is set, or when the RC generation (m_nRCGen)
	// changes. Bezier curves are excluded (interactive, small, and subdivided in
	// software via de Casteljau — see DrawSinglePlotData).
	struct SLineGeomCache { TDCapturedGeom geom; bool valid; int gen; double sig[16]; };
	std::map<int, SLineGeomCache> m_mapLineGeom;

};

class CTDLinePlotImplI : public CTDLinePlotImpl, public CTDHandler<CTDLinePlotImplI>
{
public:
	CTDLinePlotImplI( HWND hWnd );
	virtual ~CTDLinePlotImplI();

	DECLARE_MYSERIAL(CTDLinePlotImplI);

	DECLARE_SETTING_FUNCS_FULL_PARENT_INITOR(CTDLinePlotImplI, CTDLinePlotImpl, plot);
};

Declare_Namespace_End