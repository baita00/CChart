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

#ifndef __COUNTOURLINEPLOTIMPL_H_122333444455555__
#define __COUNTOURLINEPLOTIMPL_H_122333444455555__

#include "../../Basic/XYPlotBasicImpl.h"
#include "ContourLinePlot.h"
#include "ContourLineHandler.h"

Declare_Namespace_CChart

///////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////
//
class CContourLinePlotImpl :	public CContourLinePlot,
								public CXYPlotBasicImpl
{
public:
	CContourLinePlotImpl();
	virtual ~CContourLinePlotImpl();

	DECLARE_SETTING_FUNCS_FULL(CContourLinePlotImpl);
	DECLARE_MYSERIAL(CContourLinePlotImpl);
	DECLARE_CHILD_CREATING_NOREACT(CContourLinePlotImpl);

public:
	virtual	TCHAR*		GetTypeName(){return _TEXT("ContourLinePlot");}
public:
	virtual	void		FinalDraw( HDC hDC, const RECT &destRect );
public:
	void	SetDataInfoShow(bool bDraw);
	bool	IsDataInfoShow();
	
	bool	CreateContour();
	bool	CreateContour(int nPlanes);
	bool	CreateContour(int nPlanes,bool bExponential);
	bool	CreateContourAsync();

	void	AddContourPointsDisplayOptimal();

	int		GetPlotDataLevels();//{return m_listContour.GetNPlanes();}

	bool	IsContourCreated();

	bool	IsEmpty(){return false;}//otherwise the dblplot will terminate drawing
protected:
	bool	m_bDataInfoShow;

	bool	InitContourLines( HDC hDC, RECT destRect );

};

class CContourLinePlotImplI :	public CContourLinePlotImpl,
								public CContourLineHandler<CContourLinePlotImplI>,
								public CXYReactStatus<CContourLinePlotImplI>
{
public:
	CContourLinePlotImplI();
	virtual	~CContourLinePlotImplI();

	DECLARE_SETTING_FUNCS_FULL(CContourLinePlotImplI);
	DECLARE_MYSERIAL(CContourLinePlotImplI);
	DECLARE_CHILD_CREATING(CContourLinePlotImplI);

public:
	void		SetForceUpdateLegend(bool bForce){}//空函数，避免编译错误
};
//
///////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////
//
void	InitPageParaSpecial(CContourLinePlotImplI *plot, vPagePara &vPP);
void	CreateOscilloPopup(CContourLinePlotImplI *plot, HMENU menu);
int		InterpretOscilloPopupItem( CContourLinePlotImplI *plot, HWND hWnd, int result );
void	CreateExtraFunctionPopup(CContourLinePlotImplI *plot, HMENU subMenu);
int		InterpretExtraFunctionPopupItem( CContourLinePlotImplI *plot, HWND hWnd, int result );
void	CreateTooltipPopup(CContourLinePlotImplI *plot, HMENU subMenu);
int		InterpretTooltipPopupItem( CContourLinePlotImplI *plot, HWND hWnd, int result );

void	CreateLegendPopup(CContourLinePlotImplI *plot, HMENU menu);
int		InterpretLegendPopupItem( CContourLinePlotImplI *plot, HWND hWnd, int result );

void	InitPageParaLegend(CContourLinePlotImplI *pPlot, vPagePara &vPP);
void	SetupDataForLegend(HWND hWnd, CContourLinePlotImplI *plot, LOGFONT	&lfLegendFont);
void	SaveDataForLegend(HWND hWnd, CContourLinePlotImplI *plot, LOGFONT	lfLegendFont);

//
///////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////

Declare_Namespace_End

#endif