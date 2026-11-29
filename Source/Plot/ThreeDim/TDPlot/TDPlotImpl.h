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

#include "TDPlot.h"
#include "Ranges3DImpl.h"
#include "../../Basic/Global.h"
#include "../../Basic/PlotBasicImpl.h"

Declare_Namespace_CChart

class CTDPlotImpl : public CTDPlot,
					public CPlotBasicImpl,
					public CRanges3DImpl<CTDPlotImpl>
{
public:
	CTDPlotImpl(HWND hWnd);
	~CTDPlotImpl();

	DECLARE_SETTING_FUNCS(CTDPlotImpl);
	DECLARE_MYSERIAL(CTDPlotImpl);

	// [REFACTOR] Disambiguate GetTitleFont for the 3D plot. CTDPlotImpl inherits
	// both CTDPlot (which declares its own TitleFont via DECLARE_FIELD_GENE_REFER)
	// and CPlotBasicImpl (which carries the query-surface virtual GetTitleFont).
	// Without this override the two GetTitleFont bases are ambiguous (C2385).
	// Delegates to the real 3D title font held by CTDPlot.
	LOGFONT&	GetTitleFont() override { return CTDPlot::GetTitleFont(); }

	virtual	void		FinalDraw( HDC hDC, const RECT &destRect );

protected:
	void		SetProjection(int cx, int cy);
	void		EraseBkgnd( HDC hDC, RECT destRect );
	void		InitialTransform();
	void		InitFrameLength();

	// [P1-B/P2] Static geometry cache for the axes frame + grids, stored as a VBO
	// (replaces the legacy display list). The frame/grid geometry only depends on
	// m_pfLen, the show flags, the grid/frame colours and the tick counts (NOT on
	// the view angle or the data ranges), so it is captured once into a VBO and
	// replayed on every redraw — a big win while the user rotates the scene. The
	// capture is rebuilt only when a self-correcting signature (see
	// DrawStaticGeometry) or the RC generation changes.
	TDCapturedGeom	m_capturedStatic;
	bool		m_bStaticGeomValid;
	int			m_nStaticGeomGen;
	double		m_dStaticSig[40];
	void		DrawStaticGeometry( double *xRange, double *yRange, double *zRange );

	// [P1-B/P1-C] Override the base teardown so RC-bound caches are invalidated
	// before the GL context is destroyed/recreated.
	virtual	void	FinallizeOpenGL() override;
	virtual	void	OnGLContextLost() override;

protected:
	void		DrawFrame();
	void		DrawGrids( double *xRange, double *yRange, double *zRange );
	void		DrawMajorGrids( double *xRange, double *yRange, double *zRange );
	void		DrawMinorGrids( double *xRange, double *yRange, double *zRange );
	void		DrawTitle();
	void		DrawAxisLabel();
	void		DrawAxisTick( double *xRange, double *yRange, double *zRange );
public:

	CAxis		*GetAxis(int which);
	int			GetAxisCount();// { return 3; }

	void		AddAxes();
	void		DeleteAxes();

public:
	bool		IsVirtualMode(){return false;}
	void		VirtualDraw( HWND hWnd, RECT destRect ){ OnDraw(hWnd, destRect); }
	void		VirtualDraw( HDC hDC, RECT destRect ){ OnDraw(hDC, destRect); }
};

//////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////

Declare_Namespace_End