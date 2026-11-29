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

#include "HeatPlot.h"
#include "../../Basic/PlotImpl.h"
#include "../../Basic/DragStatus.h"
#include "../CloudPlot/CloudLegendImpl.h"
#include "../CloudPlot/CloudHandler.h"
#include "../CloudPlot/CloudReactStatus.h"

Declare_Namespace_CChart

class CHeatPlotImpl	:	public CHeatPlot,
						public CPlotImpl,
						public CCloudLegendImpl<CHeatPlotImpl>,
						public CDragStatus<CHeatPlotImpl>
{
public:
	CHeatPlotImpl();
	virtual ~CHeatPlotImpl();
	inline	bool	IsMapRangeLog10(){return false;} //[FIX M17] HeatPlot never stores a log10 map range

	DECLARE_SETTING_FUNCS_FULL(CHeatPlotImpl);
	DECLARE_MYSERIAL(CHeatPlotImpl);
	DECLARE_CHILD_CREATING_NOREACT(CHeatPlotImpl);

protected:
	void		DrawHeatMap( HDC hDC, RECT plotRect );

public:
	void		FinalDraw( HDC hDC, const RECT &destRect );

public:
	TCHAR*		GetTypeName(){return _TEXT("HeatPlot");}
	void		GetDataRange1D( int whichDim, double *range );
	int			RegionIdentifyEx(HDC hDC, POINT point, bool &legendRegion, int &centerAxisRegion);

	void		SetAxisLegend(int location, bool set);
	void		SetAllAxesLegend();

public:
	inline	bool		IsDatalessPlot(){return true;}
	inline	bool		IsEmpty(){return this->m_pHeatData==0 || this->m_nHeatWidth<=0 || this->m_nHeatHeight<=0;}
	inline	const	tstring		&GetAbsDataTitle( int which ){return CGlobal::m_strNull;}
	inline	const	tstring		&GetAbsDataAppendix( int which ){return CGlobal::m_strNull;}
	virtual const	tstring		&GetAbsVisibleDataTitle( int which ) {return GetAbsDataTitle(which);}
	virtual const	tstring		&GetAbsVisibleDataAppendix( int which ) {return GetAbsDataAppendix(which);}
	virtual const	tstring		&GetAbsShownDataTitle( int which ) {return GetAbsDataTitle(which);}
	virtual const	tstring		&GetAbsShownDataAppendix( int which ) {return GetAbsDataAppendix(which);}
	inline	int			GetPlotDataCount( void ){return GetLegends();}
	virtual	int			GetVisiblePlotDataCount( void ) {return GetPlotDataCount();}
	virtual	int			GetShownPlotDataCount( void ) {return GetPlotDataCount();}
	inline	bool		CheckLogSafety(bool bX){return true;}
	inline	int			GetMaxMarkerSize(){return 0;}

public:
	void		MyLockData(){}
	void		MyUnlockData(){}

	static	void	MyBarDraw(HDC hDC, const RECT &barRect, bool bX, void *pData);

};

class	CHeatPlotImplI :	public CHeatPlotImpl,
							public CCloudHandler<CHeatPlotImplI>,
							public CCloudReactStatus<CHeatPlotImplI>
{
public:
	CHeatPlotImplI();
	virtual ~CHeatPlotImplI();
	
	DECLARE_SETTING_FUNCS_FULL(CHeatPlotImplI);
	DECLARE_MYSERIAL(CHeatPlotImplI);
	DECLARE_CHILD_CREATING(CHeatPlotImplI);
};

void	InitPageParaSpecial(CHeatPlotImplI *plot, vPagePara &vPP);
void	CreateOscilloPopup(CHeatPlotImplI *plot, HMENU menu);
int		InterpretOscilloPopupItem( CHeatPlotImplI *plot, HWND hWnd, int result );
void	CreateExtraFunctionPopup(CHeatPlotImplI *plot, HMENU subMenu);
void	CreateTooltipPopup(CHeatPlotImplI *plot, HMENU subMenu);
int		InterpretExtraFunctionPopupItem( CHeatPlotImplI *plot, HWND hWnd, int result );
int		InterpretTooltipPopupItem( CHeatPlotImplI *plot, HWND hWnd, int result );

void	CreateDataPopup(CHeatPlotImplI *plot, HMENU menu);
int		InterpretDataPopupItem( CHeatPlotImplI *plot, HWND hWnd, int result );
void	CreateStatusPopup(CHeatPlotImplI *plot, HMENU menu);
int		InterpretStatusPopupItem( CHeatPlotImplI *plot, HWND hWnd, int result );

void	InitPageParaAutoSetting(CHeatPlotImplI *plot, vPagePara &vPP);

Declare_Namespace_End