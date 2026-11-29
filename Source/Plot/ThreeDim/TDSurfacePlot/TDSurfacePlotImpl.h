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

/* ############################################################################################################################## */
#pragma once

#include "../TDPlot/TDPlotImpl.h"
#include "../TDPlot/TDHandler.h"
#include "TDSurfacePlot.h"
#include "../TDPlot/TDGL.h"


Declare_Namespace_CChart

const int nTextureWidth = 64;
class CTDSurfacePlotImpl : public CTDSurfacePlot, public CTDPlotImpl
{
public:
	CTDSurfacePlotImpl(HWND hWnd);
	~CTDSurfacePlotImpl();

	DECLARE_SETTING_FUNCS_FULL_PARENT_INITOR(CTDSurfacePlotImpl, CTDPlotImpl, plot->GetWnd());
	DECLARE_MYSERIAL(CTDSurfacePlotImpl);

	virtual	TCHAR*		GetTypeName(){return _T("TDSurfacePlot");}
	virtual	void		FinalDraw( HDC hDC, const RECT &destRect );

protected:
	void		GetPlotRange( double *xRange, double *yRange, double *zRange );
	void		DrawSurface( const RECT &destRect, double *xRange, double *yRange, double *zRange );

	double		GetStepValue( int index, double v1, double v2, int nSegs, bool bExponential);

	void		InitEnv();
	void		ResetEnv();

public:
	void		SetContourRange(double xRange[2], double yRange[2]);
	void		SetContourRange(double xl, double xu, double yl, double yu);

protected:
	void		GetDataRanges(double xRange[2], double yRange[2], double zRange[2]);
	void		GetZDataRange();

public:
	void		GetZDataRange(double zRange[2]);
	void		SetZDataRange(double zRange[2]);
	void		SetZDataRange(double low, double high);

	void		GetDataRange1D( int whichDim, double *range ){};//virtual funciton from CRanges

protected:
	GLubyte		m_mImage[3*nTextureWidth];
	GLfloat		m_fTextureParams[4];
	void		BuildImage();

	bool		IsCreateMeshNeeded( const RECT &destRect );

	// [P2-4] Cached Bézier-surface geometry (VBO capture). The tessellated surface
	// mesh is expensive (a tensor-product Bézier evaluated per patch), so it is
	// captured once and replayed each frame — rebuilt only when the mesh changes
	// (m_bPlotChanged / aspect) or the RC generation (m_nRCGen) changes.
	TDCapturedGeom	m_capturedSurface;
	bool			m_bSurfaceGeomValid;
	int				m_nSurfaceGeomGen;
	bool			m_bSurfaceGeomFill;
	bool			m_bSurfaceGeomDirty;

	void	DrawSurfaceMesh();
	void	DrawSurfaceOverlays( double *xRange, double *yRange, double *zRange );

	// [P2-4] Free the surface VBO/VAO before the GL context is torn down, then
	// defer to the base (which bumps m_nRCGen and frees the static-geometry cache).
	virtual	void	OnGLContextLost() override;
};

class CTDSurfacePlotImplI : public CTDSurfacePlotImpl, public CTDHandler<CTDSurfacePlotImplI>
{
public:
	CTDSurfacePlotImplI( HWND hWnd );
	virtual ~CTDSurfacePlotImplI();

	DECLARE_MYSERIAL(CTDSurfacePlotImplI);

	DECLARE_SETTING_FUNCS_FULL_PARENT_INITOR(CTDSurfacePlotImplI, CTDSurfacePlotImpl, plot);
};

Declare_Namespace_End