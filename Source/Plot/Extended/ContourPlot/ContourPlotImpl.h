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

#include "ContourPlot.h"
#include "../ContourLinePlot/ContourLinePlotImpl.h"
#include "../CloudPlot/CloudPlotImpl.h"

Declare_Namespace_CChart

class CContourPlotImpl :	public CContourPlot,
							public CContourLinePlotImpl,
							public CCloudPlot,
							public CCloudLegendImpl<CContourPlotImpl>
{
public:
	CContourPlotImpl();
	virtual	~CContourPlotImpl();

	DECLARE_SETTING_FUNCS_FULL(CContourPlotImpl);
	DECLARE_MYSERIAL(CContourPlotImpl);
	DECLARE_CHILD_CREATING_NOREACT(CContourPlotImpl);
public:
	virtual	void		FinalDraw( HDC hDC, const RECT &destRect );

protected:
	//void	DrawCloud(HDC hDC, RECT plotRect);
	RECT	AddtionalPlotRectAdjust(HDC hDC, const RECT &plotRect);

	void	SetAxisLegend(int location, bool set);
	void	SetAllAxesLegend();

	RECT	GetCloudRect( RECT plotRect );
	bool	InitContour( HDC hDC, RECT destRect );
	void	RealizeContourLineShow(bool bShow);
public:
	virtual	int			GetPlotDataCount( void );// { return ((CCloudLegendImpl *)m_pLegend)->GetLegends(); }
	virtual	int			GetVisiblePlotDataCount( void ) {return GetPlotDataCount();}
	virtual	int			GetShownPlotDataCount( void ) {return GetPlotDataCount();}
	virtual const	tstring		&GetAbsDataTitle( int which );
	virtual const	tstring		&GetAbsDataAppendix( int which );
	virtual const	tstring		&GetAbsVisibleDataTitle( int which ) {return GetAbsDataTitle(which);}
	virtual const	tstring		&GetAbsVisibleDataAppendix( int which ) {return GetAbsDataAppendix(which);}
	virtual const	tstring		&GetAbsShownDataTitle( int which ) {return GetAbsDataTitle(which);}
	virtual const	tstring		&GetAbsShownDataAppendix( int which ) {return GetAbsDataAppendix(which);}

//	inline	void		SetXRange( double low, double high ) {SetContourXRange(low, high); CPlotImpl::SetXRange(low, high);}
//	inline	void		SetYRange( double low, double high ) {SetContourYRange(low, high); CPlotImpl::SetYRange(low, high);}

public:
	inline	bool		IsLegendShow(){return CCloudLegendImpl<CContourPlotImpl>::IsLegendShow();}
	inline	int			GetInitSteps(){return CContourLinePlot::GetInitSteps() + CCloudPlot::GetInitSteps();}

	static	void		MyBarDraw(HDC hDC, const RECT &barRect, bool bX, void *pData);

	virtual	TCHAR*		GetTypeName(){return _TEXT("ContourPlot");}

};

class CContourPlotImplI :	public CContourPlotImpl,
							public CCloudHandler<CContourPlotImplI>,
							public CCloudReactStatus<CContourPlotImplI>
{
public:
	CContourPlotImplI();
	virtual	~CContourPlotImplI();

	DECLARE_SETTING_FUNCS_FULL(CContourPlotImplI);
	DECLARE_MYSERIAL(CContourPlotImplI);
	DECLARE_CHILD_CREATING(CContourPlotImplI);
//	bool		ShowDlgBySelection(HDC hDC);
	bool		OnLButtonDown( HDC hDC, POINT point, UINT ctrlKey );

};

void	InitPageParaSpecial(CContourPlotImplI *plot, vPagePara &vPP);
void	CreateOscilloPopup(CContourPlotImplI *plot, HMENU menu);
int		InterpretOscilloPopupItem( CContourPlotImplI *plot, HWND hWnd, int result );
void	CreateExtraFunctionPopup(CContourPlotImplI *plot, HMENU subMenu);
void	CreateTooltipPopup(CContourPlotImplI *plot, HMENU subMenu);
int		InterpretExtraFunctionPopupItem( CContourPlotImplI *plot, HWND hWnd, int result );
int		InterpretTooltipPopupItem( CContourPlotImplI *plot, HWND hWnd, int result );

void	CreateDataPopup(CContourPlotImplI *plot, HMENU menu);
int		InterpretDataPopupItem( CContourPlotImplI *plot, HWND hWnd, int result );
void	CreateStatusPopup(CContourPlotImplI *plot, HMENU menu);
int		InterpretStatusPopupItem( CContourPlotImplI *plot, HWND hWnd, int result );

void	InitPageParaAutoSetting(CContourPlotImplI *plot, vPagePara &vPP);

Declare_Namespace_End