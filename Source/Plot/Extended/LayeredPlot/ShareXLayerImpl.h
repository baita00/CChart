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

//#include "../../Basic/XYPlotBasicImpl.h"
#include "PlotLayerBasicImpl.h"
#include "ShareXLayer.h"
#include "ShareXLayerHandler.h"

Declare_Namespace_CChart

class CShareXPlotImpl;


class CShareXLayerImpl :	public CShareXLayer,
							public CPlotLayerBasicImpl
{
public:
	CShareXLayerImpl(CShareXPlotImpl *pParent);
	virtual ~CShareXLayerImpl();

	void		CopySettings(const CShareXLayerImpl *src);
	void		CopyAll(const CShareXLayerImpl *src);
	void		Serialize(CMyArchive &ar);

	void		operator=(const CShareXLayerImpl &rhs);

	virtual	CPlotImpl		*ClonePlotImpl(){CShareXLayerImpl *plot = new CShareXLayerImpl(this->m_pParent); *plot=*this; return plot;}
	virtual	CHandler		*GetChildHandler(){return 0;};
	virtual	CReactStatus	*GetChildReactStatus(){return 0;};
	
	virtual	void		SetXRange( double low, double high);

	bool		IsToCalcXRange();
};

class CShareXLayerImplI :	public CShareXLayerImpl,
							public CShareXLayerHandler<CShareXLayerImplI>,
							public CXYReactStatus<CShareXLayerImplI>
{
public:
	CShareXLayerImplI(CShareXPlotImpl *pParent):CShareXLayerImpl(pParent){};
	virtual	~CShareXLayerImplI(){};

	void		CopySettings(const CShareXLayerImplI *src);
	void		CopyAll(const CShareXLayerImplI *src);
	void		Serialize(CMyArchive &ar);

	void		operator=(const CShareXLayerImplI &rhs);

	virtual	CPlotImpl		*ClonePlotImpl(){CShareXLayerImplI *plot = new CShareXLayerImplI(this->m_pParent); *plot=*this; return plot;}
	virtual	CHandler		*GetChildHandler(){return this;};
	virtual	CReactStatus	*GetChildReactStatus(){return this;};

public:
	tstring				GetDescriptionByMousePos(HDC hDC, POINT point);

public:
	void		SetForceUpdateLegend(bool bForce){}//空函数，避免编译错误
};

void	InitPageParaSpecial(CShareXLayerImplI *plot, vPagePara &vPP);
void	CreateOscilloPopup(CShareXLayerImplI *plot, HMENU menu);
int		InterpretOscilloPopupItem( CShareXLayerImplI *plot, HWND hWnd, int result );
void	CreateExtraFunctionPopup(CShareXLayerImplI *plot, HMENU subMenu);
int		InterpretExtraFunctionPopupItem( CShareXLayerImplI *plot, HWND hWnd, int result );
void	CreateTooltipPopup(CShareXLayerImplI *plot, HMENU subMenu);
int		InterpretTooltipPopupItem( CShareXLayerImplI *plot, HWND hWnd, int result );

void	CreateLegendPopup(CShareXLayerImplI *plot, HMENU menu);
int		InterpretLegendPopupItem( CShareXLayerImplI *plot, HWND hWnd, int result );

void	InitPageParaLegend(CShareXLayerImplI *pPlot, vPagePara &vPP);
void	SetupDataForLegend(HWND hWnd, CShareXLayerImplI *plot, LOGFONT	&lfLegendFont);
void	SaveDataForLegend(HWND hWnd, CShareXLayerImplI *plot, LOGFONT	lfLegendFont);


Declare_Namespace_End
