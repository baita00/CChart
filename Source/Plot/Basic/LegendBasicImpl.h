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

#include "Legend.h"

Declare_Namespace_CChart

template<class PlotImplT>
class CLegendBasicImpl :  public CLegend
{
public:
	CLegendBasicImpl();
	virtual ~CLegendBasicImpl();
protected:
	bool				m_bCanShow;
	int					m_nRealLineLength;
	int					m_nRealFontHeight;

	void				EraseLegendBkgnd(HDC hDC, const RECT &legendRect);
	virtual RECT		GetInitialPlotRect(HDC hDC, const RECT &chartRect);

public:
	virtual	RECT		GetLegendRect(HDC hDC, const RECT &chartRect, const RECT &clientRect);
	RECT				GetLegendRectCache(HDC hDC, const RECT &chartRect, const RECT &clientRect);
	virtual	SIZE		GetLegendSize(HDC hDC, const RECT &chartRect);
	SIZE				GetLegendSizeCache(HDC hDC, const RECT &chartRect);
	virtual	int			LegendRegionIdentify(HDC hDC,POINT point)=0;
	virtual	const	tstring		&GetLegendTitle(int nIndex);
	virtual	const	tstring		&GetLegendAppendix(int nIndex);
	COLORREF			GetLegendColor(int nIndex);

	RECT				AdjustByLegend( HDC hDC, const RECT &plotRect);

protected:
	virtual	SIZE		GetLegendSizeEach(HDC hDC, const RECT &chartRect);
	SIZE				GetLegendSizeEachCache(HDC hDC, const RECT &chartRect);
	RECT				GetLegendRectEach(HDC hDC, const RECT &chartRect, const RECT &clientRect, int nIndex);
public:
	RECT				GetBoxRect(HDC hDC, const RECT &chartRect, const RECT &clientRect, int nIndex);

protected:
	void				SetLegends();

};

template<class PlotImplT>
CLegendBasicImpl<PlotImplT>::CLegendBasicImpl()
{
	this->m_bCanShow = true;

	this->m_nRealLineLength = this->m_nLegendLineLength;
	this->m_nRealFontHeight = this->m_lfLegendFont.lfHeight;
}

template<class PlotImplT>
CLegendBasicImpl<PlotImplT>::~CLegendBasicImpl()
{
	
}

void	MyDrawLegendRoundBorder(HDC hDC, const RECT &legendRect, COLORREF bordercolor, int lineSize, int lineStyle, int width, int height);

template<class PlotImplT>
void	CLegendBasicImpl<PlotImplT>::EraseLegendBkgnd(HDC hDC, const RECT &legendRect)
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
	if(pT->IsEmpty())return;
	
	COLORREF bordercolor;
	if(this->m_bLegendLighted)
	{
		bordercolor = pT->GetLightColor();
	}
	else
	{
		bordercolor = this->m_crLegendBorderColor;
	}
	HPEN		hBorderPen, hOldPen;
	if(this->m_bLegendBorderShow)
	{
		hBorderPen = CreatePen( this->m_nLegendBorderLineStyle, this->m_nLegendBorderLineSize, bordercolor );
	}
	else
	{
		hBorderPen = (HPEN)GetStockObject(NULL_PEN);
	}
	hOldPen = (HPEN)SelectObject( hDC,hBorderPen );
	
	HBRUSH		hBrush, hOldBrush;
	if(this->m_bLegendTransparent)
	{
		hBrush = (HBRUSH) GetStockObject(NULL_BRUSH);
	}
	else
	{
		switch(this->m_nLegendBkgndBrushType)
		{
		case kBrushSolid:
			hBrush = CreateSolidBrush(this->m_crLegendBkgndColor);
			break;
		case kBrushHatch:
			hBrush = CreateHatchBrush( this->m_nLegendBkgndHatchStyle, this->m_crLegendBkgndHatchColor);
			break;
		case kBrushPattern:
			hBrush = CreatePatternBrush( this->m_hLegendBkgndPattern );
			break;
		default:
			hBrush = (HBRUSH)GetStockObject(NULL_BRUSH);
			break;
		}
	}
	hOldBrush = (HBRUSH)SelectObject(hDC,hBrush);

	if(this->m_bLegendShadow && this->m_bLegendBorderShow && !this->m_bLegendTransparent)
	{
		HBRUSH hShadowBrush = CreateSolidBrush(this->m_crLegendShadowColor);
		RECT shadowRect = legendRect;
		OffsetRect(&shadowRect, this->m_sizeLegendShadowOffset.cx, this->m_sizeLegendShadowOffset.cy);
		FillRect(hDC, &shadowRect, hShadowBrush);
		DeleteObject(hShadowBrush);
	}
	
	if(!this->m_bLegendRound)
		Rectangle(hDC,legendRect.left,legendRect.top,legendRect.right+1,legendRect.bottom+1);
	else
	{
		float width, height;
		width = (float)this->m_nLegendRoundRadius;
		height = width * Height(legendRect)/(float)Width(legendRect)*this->m_nMaxVerticalNumOfLegend*this->m_nHorizontalNumOfLegend/(float)this->m_nLegends;
		
		if(this->m_bLegendBorderShow)
		{
			MyDrawLegendRoundBorder(hDC, legendRect, bordercolor, this->m_nLegendBorderLineSize, this->m_nLegendBorderLineStyle, width, height);
		}
		
		//Fill only
		HPEN NullPen;
		NullPen = (HPEN)GetStockObject(NULL_PEN);
		SelectObject(hDC, NullPen);
		RoundRect(hDC,legendRect.left+this->m_nLegendBorderLineSize,legendRect.top+this->m_nLegendBorderLineSize,legendRect.right,legendRect.bottom, (int)width, (int)height);
		SelectObject(hDC, hBorderPen);
		DeleteObject(NullPen);
	}
	
	SelectObject(hDC,hOldBrush);
	DeleteObject(hBrush);
	SelectObject(hDC, hOldPen);
	DeleteObject(hBorderPen);
}

template<class PlotImplT>
RECT		CLegendBasicImpl<PlotImplT>::GetInitialPlotRect(HDC hDC, const RECT &chartRect)
{
	RECT legendRect = {0,0,0,0};
	
	int dragmarginsize = 0;
	if(this->m_bLegendDragMarginShow)
		dragmarginsize = this->m_nLegendDragMarginSize;
	
	// init position
	legendRect.bottom = (7*chartRect.top+chartRect.bottom)/8;
	legendRect.top = chartRect.top;
	legendRect.left = (chartRect.left+2*chartRect.right)/3;
	legendRect.right = chartRect.right;
	
	SIZE legendSize = GetLegendSizeCache(hDC, chartRect);
	
	legendRect.right = legendRect.left + legendSize.cx;
	legendRect.bottom = legendRect.top + legendSize.cy;

	OffsetRect(&legendRect, 0, 5);
	
	// 
	if(this->m_nLegendPosition != kLegendArbitrary )return legendRect;
	
	this->m_bCanShow = true;
	// if it is too large
	if( abs(legendRect.right-legendRect.left)>abs(chartRect.right-chartRect.left) || abs(legendRect.bottom-legendRect.top)>abs(chartRect.bottom-chartRect.top) )
	{
		this->m_bCanShow = false;
		RECT nullRect = {0,0,0,0};
		return nullRect;
	}
	
	if(!this->m_bLegendConfined)return legendRect;
	
	// if it is out of range
	if(legendRect.right > chartRect.right)//over the right border
	{
		legendRect.left -= (legendRect.right - chartRect.right);
		legendRect.right = chartRect.right;
	}
	if(legendRect.bottom > chartRect.bottom)
	{
		legendRect.top -= (legendRect.bottom - chartRect.bottom);
		legendRect.bottom = chartRect.bottom;
	}
	return legendRect;
}

template<class PlotImplT>
RECT		CLegendBasicImpl<PlotImplT>::GetLegendRect(HDC hDC, const RECT &chartRect, const RECT &clientRect)
{
	
	PlotImplT* pT = static_cast<PlotImplT*>(this);
	RECT legendRect = {0, 0, 0, 0};

	SIZE legendSize, axisSize;
//	CAxisImpl *axis;

	legendSize = GetLegendSizeCache(hDC, chartRect);
	switch(this->m_nLegendPosition)
	{
	case kLegendBottom:
		
		legendRect.left = (chartRect.left+chartRect.right)/2 - legendSize.cx/2;
		legendRect.right = legendRect.left + legendSize.cx;
		legendRect.top = chartRect.bottom + this->m_nLegendGap;
/*		axis = pT->GetAxisByLocation(kLocationBottom);
		if(axis)
		{
			axisSize = axis->GetSize(hDC);
			legendRect.top += axisSize.cy;
		}*/
		axisSize = pT->GetAxisSize(hDC, kLocationBottom);
		legendRect.top += axisSize.cy;
		legendRect.bottom = legendRect.top + legendSize.cy;
		break;
	case kLegendBottomLeft:
		legendRect.left = chartRect.left;
		legendRect.right = legendRect.left + legendSize.cx;
		legendRect.top = chartRect.bottom + this->m_nLegendGap;
/*		axis = pT->GetAxisByLocation(kLocationBottom);
		if(axis)
		{
			axisSize = axis->GetSize(hDC);
			legendRect.top += axisSize.cy;
		}*/
		axisSize = pT->GetAxisSize(hDC, kLocationBottom);
		legendRect.top += axisSize.cy;
		legendRect.bottom = legendRect.top + legendSize.cy;
		break;
	case kLegendBottomRight:
		legendRect.right = chartRect.right;
		legendRect.left = legendRect.right - legendSize.cx;
		legendRect.top = chartRect.bottom + this->m_nLegendGap;
/*		axis = pT->GetAxisByLocation(kLocationBottom);
		if(axis)
		{
			axisSize = axis->GetSize(hDC);
			legendRect.top += axisSize.cy;
		}*/
		axisSize = pT->GetAxisSize(hDC, kLocationBottom);
		legendRect.top += axisSize.cy;
		legendRect.bottom = legendRect.top + legendSize.cy;
		break;
	case kLegendTop:
		legendRect.left = (chartRect.left+chartRect.right)/2 - legendSize.cx/2;
		legendRect.right = legendRect.left + legendSize.cx;
		legendRect.bottom = chartRect.top - this->m_nLegendGap;
/*		axis = pT->GetAxisByLocation(kLocationTop);
		if(axis)
		{
			axisSize = axis->GetSize(hDC);
			legendRect.bottom -= axisSize.cy;
		}*/
		axisSize = pT->GetAxisSize(hDC, kLocationTop);
		legendRect.bottom -= axisSize.cy;
		legendRect.top = legendRect.bottom - legendSize.cy;
		break;
	case kLegendTopLeft:
		legendRect.left = chartRect.left;
		legendRect.right = legendRect.left + legendSize.cx;
		legendRect.bottom = chartRect.top - this->m_nLegendGap;
/*		axis = pT->GetAxisByLocation(kLocationTop);
		if(axis)
		{
			axisSize = axis->GetSize(hDC);
			legendRect.bottom -= axisSize.cy;
		}*/
		axisSize = pT->GetAxisSize(hDC, kLocationTop);
		legendRect.bottom -= axisSize.cy;
		legendRect.top = legendRect.bottom - legendSize.cy;
		break;
	case kLegendTopRight:
		legendRect.right = chartRect.right;
		legendRect.left = legendRect.right - legendSize.cx;
		legendRect.bottom = chartRect.top - this->m_nLegendGap;
/*		axis = pT->GetAxisByLocation(kLocationTop);
		if(axis)
		{
			axisSize = axis->GetSize(hDC);
			legendRect.bottom -= axisSize.cy;
		}*/
		axisSize = pT->GetAxisSize(hDC, kLocationTop);
		legendRect.bottom -= axisSize.cy;
		legendRect.top = legendRect.bottom - legendSize.cy;
		break;
	case kLegendLeft:
		legendRect.top = (chartRect.top + chartRect.bottom)/2 - legendSize.cy;
		legendRect.bottom = legendRect.top + legendSize.cy;
		legendRect.right = chartRect.left - this->m_nLegendGap;
/*		axis = pT->GetAxisByLocation(kLocationLeft);
		if(axis)
		{
			axisSize = axis->GetSize(hDC);
			legendRect.right -= axisSize.cx;
		}*/
		axisSize = pT->GetAxisSize(hDC, kLocationLeft);
		legendRect.right -= axisSize.cx;
		legendRect.left = legendRect.right - legendSize.cx;
		break;
	case kLegendLeftTop:
		legendRect.top = chartRect.top;
		legendRect.bottom = legendRect.top + legendSize.cy;
		legendRect.right = chartRect.left - this->m_nLegendGap;
/*		axis = pT->GetAxisByLocation(kLocationLeft);
		if(axis)
		{
			axisSize = axis->GetSize(hDC);
			legendRect.right -= axisSize.cx;
		}*/
		axisSize = pT->GetAxisSize(hDC, kLocationLeft);
		legendRect.right -= axisSize.cx;
		legendRect.left = legendRect.right - legendSize.cx;
		break;
	case kLegendLeftBottom:
		legendRect.bottom = chartRect.bottom;
		legendRect.top = legendRect.bottom - legendSize.cy;
		legendRect.right = chartRect.left - this->m_nLegendGap;
/*		axis = pT->GetAxisByLocation(kLocationLeft);
		if(axis)
		{
			axisSize = axis->GetSize(hDC);
			legendRect.right -= axisSize.cx;
		}*/
		axisSize = pT->GetAxisSize(hDC, kLocationLeft);
		legendRect.right -= axisSize.cx;
		legendRect.left = legendRect.right - legendSize.cx;
		break;
	case kLegendRight:
		legendRect.top = (chartRect.top + chartRect.bottom)/2 - legendSize.cy;
		legendRect.bottom = legendRect.top + legendSize.cy;
		legendRect.left = chartRect.right + this->m_nLegendGap;
/*		axis = pT->GetAxisByLocation(kLocationRight);
		if(axis)
		{
			axisSize = axis->GetSize(hDC);
			legendRect.left += axisSize.cx;
		}*/
		axisSize = pT->GetAxisSize(hDC, kLocationRight);
		legendRect.left += axisSize.cx;
		legendRect.right = legendRect.left + legendSize.cx;
		break;
	case kLegendRightTop:
		legendRect.top = chartRect.top;
		legendRect.bottom = legendRect.top + legendSize.cy;
		legendRect.left = chartRect.right + this->m_nLegendGap;
/*		axis = pT->GetAxisByLocation(kLocationRight);
		if(axis)
		{
			axisSize = axis->GetSize(hDC);
			legendRect.left += axisSize.cx;
		}*/
		axisSize = pT->GetAxisSize(hDC, kLocationRight);
		legendRect.left += axisSize.cx;
		legendRect.right = legendRect.left + legendSize.cx;
		break;
	case kLegendRightBottom:
		legendRect.bottom = chartRect.bottom;
		legendRect.top = legendRect.bottom - legendSize.cy;
		legendRect.left = chartRect.right + this->m_nLegendGap;
/*		axis = pT->GetAxisByLocation(kLocationRight);
		if(axis)
		{
			axisSize = axis->GetSize(hDC);
			legendRect.left += axisSize.cx;
		}*/
		axisSize = pT->GetAxisSize(hDC, kLocationRight);
		legendRect.left += axisSize.cx;
		legendRect.right = legendRect.left + legendSize.cx;
		break;
	case kLegendInnerLeftTop:
		legendRect.top = chartRect.top;
		legendRect.bottom = legendRect.top + legendSize.cy;
		legendRect.left = chartRect.left;
		legendRect.right = legendRect.left + legendSize.cx;
		break;
	case kLegendInnerLeftBottom:
		legendRect.bottom = chartRect.bottom;
		legendRect.top = legendRect.bottom - legendSize.cy;
		legendRect.left = chartRect.left;
		legendRect.right = legendRect.left + legendSize.cx;
		break;
	case kLegendInnerLeft:
		legendRect.top = (chartRect.top + chartRect.bottom - legendSize.cy)/2;
		legendRect.bottom = (chartRect.top + chartRect.bottom + legendSize.cy)/2;
		legendRect.left = chartRect.left;
		legendRect.right = legendRect.left + legendSize.cx;
		break;
	case kLegendInnerRightTop:
		legendRect.top = chartRect.top;
		legendRect.bottom = legendRect.top + legendSize.cy;
		legendRect.right = chartRect.right;
		legendRect.left = legendRect.right - legendSize.cx;
		break;
	case kLegendInnerRightBottom:
		legendRect.bottom = chartRect.bottom;
		legendRect.top = legendRect.bottom - legendSize.cy;
		legendRect.right = chartRect.right;
		legendRect.left = legendRect.right - legendSize.cx;
		break;
	case kLegendInnerRight:
		legendRect.top = (chartRect.top + chartRect.bottom - legendSize.cy)/2;
		legendRect.bottom = (chartRect.top + chartRect.bottom + legendSize.cy)/2;
		legendRect.right = chartRect.right;
		legendRect.left = legendRect.right - legendSize.cx;
		break;
	case kLegendInnerTop:
		legendRect.top = chartRect.top;
		legendRect.bottom = legendRect.top + legendSize.cy;
		legendRect.left = (chartRect.left + chartRect.right - legendSize.cx)/2;
		legendRect.right = (chartRect.left + chartRect.right + legendSize.cx)/2;
		break;
	case kLegendInnerBottom:
		legendRect.bottom = chartRect.bottom;
		legendRect.top = legendRect.bottom - legendSize.cy;
		legendRect.left = (chartRect.left + chartRect.right - legendSize.cx)/2;
		legendRect.right = (chartRect.left + chartRect.right + legendSize.cx)/2;
		break;
	case kLegendTitleLeft:
		legendRect = pT->GetTitleRect(hDC);
		legendRect.right = legendRect.left + legendSize.cx;
		legendRect.top = legendRect.bottom - legendSize.cy;
		break;
	case kLegendTitleRight:
		legendRect = pT->GetTitleRect(hDC);
		legendRect.left = legendRect.right - legendSize.cx;
		legendRect.top = legendRect.bottom - legendSize.cy;
		break;
	case kLegendArbitrary:
	default:
		legendRect = GetInitialPlotRect(hDC, chartRect);
		if(!this->m_bCanShow)
		{
			return legendRect;
		}

		// add the offset
		OffsetRect(&legendRect,this->m_sizeLegendOffset.cx,this->m_sizeLegendOffset.cy);
		if(!this->m_bLegendConfined)return legendRect;
		
		// restrict in the rectangle
		int width = legendRect.right-legendRect.left;
		int height = legendRect.bottom - legendRect.top;
		if(legendRect.right > chartRect.right)
		{
			legendRect.right = chartRect.right;
			legendRect.left = legendRect.right - width;
		}
		if(legendRect.left < chartRect.left)
		{
			legendRect.left = chartRect.left;
			legendRect.right = legendRect.left + width;
		}
		if(legendRect.top < chartRect.top)
		{
			legendRect.top = chartRect.top;
			legendRect.bottom = legendRect.top + height;
		}
		if(legendRect.bottom > chartRect.bottom)
		{
			legendRect.bottom = chartRect.bottom;
			legendRect.top = legendRect.bottom - height;
		}
	}
	
	
	return legendRect;
}

template<class PlotImplT>
RECT		CLegendBasicImpl<PlotImplT>::GetLegendRectCache(HDC hDC, const RECT &chartRect, const RECT &clientRect)
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);

	static RECT clRect, chRect, rRect;

	if(!RectEqual(chRect, chartRect) || !RectEqual(clRect, clientRect) || this->m_bForceUpdateLegend)
	{
		rRect = GetLegendRect(hDC, chartRect, clientRect);
		chRect = chartRect;
		clRect = clientRect;
	}
	return rRect;
}

template<class PlotImplT>
SIZE		CLegendBasicImpl<PlotImplT>::GetLegendSize(HDC hDC, const RECT &chartRect)
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);

	RECT legendRect = {0, 0, 0, 0};
	SIZE legendSize = {0, 0};
	
	int dragmarginsize = 0;
	if(this->m_bLegendDragMarginShow)
		dragmarginsize = this->m_nLegendDragMarginSize;
	
	SetLegends();
	
	int nLegend = GetRealLegends();
	int nH, nV;
	nV = (nLegend - 1) / this->m_nHorizontalNumOfLegend + 1;
	if(nV == 1)
		nH = nLegend;
	else
		nH = this->m_nHorizontalNumOfLegend;
	
	bool		keepGoing = true;
	SIZE		eachSize;
	LOGFONT		logFont;
	
	//adjust the font size
	logFont = this->m_lfLegendFont;
	this->m_nRealLineLength = this->m_nLegendLineLength;
	if(this->m_bLegendMarkerShow)this->m_nRealLineLength += 2*pT->GetMaxMarkerSize();
	this->m_nRealFontHeight = this->m_lfLegendFont.lfHeight;
	
	while( keepGoing == true )
	{
		eachSize = GetLegendSizeEachCache(hDC, chartRect);
		legendSize.cx = dragmarginsize + 2*this->m_nLegendMarginSizeXOuter + eachSize.cx * nH;
		legendSize.cy = 2*this->m_nLegendMarginSizeYOuter + eachSize.cy * nV;
		
		if(legendSize.cx > abs(chartRect.right - chartRect.left)
			|| legendSize.cy > abs(chartRect.bottom - chartRect.top) )
		{
			if(this->m_nRealLineLength > 30)
			{
				this->m_nRealLineLength--;
			}
			else if(this->m_nRealFontHeight > 8)
			{
				this->m_nRealFontHeight--;
			}
			else
			{
				keepGoing = false;
			}
		}
		else
		{
			keepGoing = false;
		}
	}
	return legendSize;
}

template<class PlotImplT>
SIZE		CLegendBasicImpl<PlotImplT>::GetLegendSizeCache(HDC hDC, const RECT &chartRect)
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);

	static RECT cRect;
	static SIZE rSize;

	if(!RectEqual(cRect, chartRect) || this->m_bForceUpdateLegend)
	{
		rSize = GetLegendSize(hDC, chartRect);
		cRect = chartRect;
	}
	return rSize;
}

template<class PlotImplT>
const	tstring		&CLegendBasicImpl<PlotImplT>::GetLegendTitle(int nIndex)
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
	
	if(this->m_nLegendLevel==0)
	{
		return pT->GetAbsDataTitle(nIndex);//GetAbsoluteDataTitle(i);
	}
	else if(this->m_nLegendLevel==1)
	{
		return pT->GetAbsVisibleDataTitle(nIndex);//GetAbsoluteDataTitle(i);
	}
	else
	{
		return pT->GetAbsShownDataTitle(nIndex);//GetAbsoluteDataTitle(i);
	}
	return CGlobal::m_strNull;
}

template<class PlotImplT>
const	tstring		&CLegendBasicImpl<PlotImplT>::GetLegendAppendix(int nIndex)
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
	
	if(this->m_nLegendLevel==0)
	{
		return pT->GetAbsDataAppendix(nIndex);
	}
	else if(this->m_nLegendLevel==1)
	{
		return pT->GetAbsVisibleDataAppendix(nIndex);
	}
	else
	{
		return pT->GetAbsShownDataAppendix(nIndex);
	}
	return CGlobal::m_strNull;
}

template<class PlotImplT>
COLORREF		CLegendBasicImpl<PlotImplT>::GetLegendColor(int nIndex)
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);

	COLORREF cr = RGB(0, 0, 0);

	if(GetLegendLevel()==0)
	{
		if(nIndex>=0 && nIndex<pT->GetPlotDataCount())
		{
			cr = pT->GetAbsPlotData(nIndex)->GetPlotColor();
		}
	}
	else if(GetLegendLevel()==1)
	{
		if(nIndex>=0 && nIndex<pT->GetVisiblePlotDataCount())
		{
			cr = pT->GetAbsVisiblePlotData(nIndex)->GetPlotColor();
		}
	}
	else
	{
		if(nIndex>=0 && nIndex<pT->GetShownPlotDataCount())
		{
			cr = pT->GetAbsShownPlotData(nIndex)->GetPlotColor();
		}
	}
	return cr;
}

template<class PlotImplT>
RECT		CLegendBasicImpl<PlotImplT>::AdjustByLegend( HDC hDC, const RECT &plotRect )
{
	RECT pltRect = plotRect;
	SIZE legendSize = GetLegendSizeCache(hDC, pltRect);
	int gap = GetLegendGap();
	switch(GetLegendPosition())
	{
	case kLegendTop:
	case kLegendTopLeft:
	case kLegendTopRight:
		pltRect.top += (legendSize.cy+gap);
		break;
	case kLegendBottom:
	case kLegendBottomLeft:
	case kLegendBottomRight:
		pltRect.bottom -= (legendSize.cy+gap);
		break;
	case kLegendLeft:
	case kLegendLeftTop:
	case kLegendLeftBottom:
		pltRect.left += (legendSize.cx+gap);
		break;
	case kLegendRight:
	case kLegendRightTop:
	case kLegendRightBottom:
		pltRect.right -= (legendSize.cx+gap);
		break;
	}
	
	return pltRect;
}

template<class PlotImplT>
SIZE	CLegendBasicImpl<PlotImplT>::GetLegendSizeEach(HDC hDC, const RECT &chartRect)
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
	
	LOGFONT	logFont;
	logFont = this->m_lfLegendFont;
	logFont.lfHeight = this->m_nRealFontHeight;
	
	//GetLegends();
	//int nLegend = min(m_nLegends, m_nMaxVerticalNumOfLegend*m_nHorizontalNumOfLegend);
	int nLegend = GetRealLegends();
	
	tstring strName;
	SIZE	legendSize = {0, 0}, tmSize;
	legendSize.cx = legendSize.cy = 0;
	for(int i = 0;i<nLegend;++i)
	{
/*		if(m_nLegendLevel==0)
		{
			strName = pT->GetAbsDataTitle(i);//GetAbsoluteDataTitle(i);
			strName += pT->GetAbsDataAppendix(i);
		}
		else if(this->m_nLegendLevel==1)
		{
			strName = pT->GetAbsVisibleDataTitle(i);//GetAbsoluteDataTitle(i);
			strName += pT->GetAbsVisibleDataAppendix(i);
		}
		else
		{
			strName = pT->GetAbsShownDataTitle(i);//GetAbsoluteDataTitle(i);
			strName += pT->GetAbsShownDataAppendix(i);
		}*/
		strName = GetLegendTitle(i) + GetLegendAppendix(i);

		if(strName.empty())strName = CGlobal::GetStrUntitle();
		MyGetTextExtentPoint(hDC,&logFont,strName,DT_LEFT,&tmSize);
		if(tmSize.cx>legendSize.cx)legendSize.cx = tmSize.cx;
		if(tmSize.cy>legendSize.cy)legendSize.cy = tmSize.cy;
	}
	legendSize.cx += (this->m_nRealLineLength + 2*this->m_nLegendMarginSizeXInner);
	legendSize.cy += 2*this->m_nLegendMarginSizeYInner;

	if(IsCheckBoxShow())legendSize.cx += legendSize.cy;
	
	return legendSize;
}

template<class PlotImplT>
SIZE	CLegendBasicImpl<PlotImplT>::GetLegendSizeEachCache(HDC hDC, const RECT &chartRect)
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);

	static RECT cRect;
	static SIZE rSize;

	if(!RectEqual(cRect, chartRect) || this->m_bForceUpdateLegend)
	{
		rSize = GetLegendSizeEach(hDC, chartRect);
		cRect = chartRect;
	}
	return rSize;
}

template<class PlotImplT>
RECT	CLegendBasicImpl<PlotImplT>::GetLegendRectEach(HDC hDC, const RECT &chartRect, const RECT &clientRect, int nIndex)
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
	RECT legendRect = GetLegendRectCache(hDC, chartRect, clientRect);
	RECT singleRect = {0, 0, 0, 0};
	
	//GetLegends();
	//int nLegend = min(m_nLegends, m_nMaxVerticalNumOfLegend*m_nHorizontalNumOfLegend);
	int nLegend = GetRealLegends();
	if(nLegend <= 0)return singleRect;
	if(nIndex < 0 || nIndex >= nLegend)return singleRect;
	
	int nH, nV;
	nV = (nLegend - 1) / this->m_nHorizontalNumOfLegend + 1;
	if(nV == 1)
		nH = nLegend;
	else
		nH = this->m_nHorizontalNumOfLegend;
	
	int ix, iy;
	ix = nIndex%nH;
	iy = nIndex/nH;
	
	int dragmarginsize = 0;
	if(this->m_bLegendDragMarginShow)
		dragmarginsize = this->m_nLegendDragMarginSize;
	
	SIZE eachSize = GetLegendSizeEachCache(hDC, chartRect);
	int cx, cy;
	cx = eachSize.cx;
	cy = eachSize.cy;
	
	singleRect.left = legendRect.left + this->m_nLegendMarginSizeXOuter + dragmarginsize + ix * cx;
	singleRect.right = singleRect.left + cx; // [FIX FD4]
	singleRect.top = legendRect.top + this->m_nLegendMarginSizeYOuter + iy * cy;
	singleRect.bottom = singleRect.top + cy;
	
	return singleRect;
}

template<class PlotImplT>
RECT	CLegendBasicImpl<PlotImplT>::GetBoxRect(HDC hDC, const RECT &chartRect, const RECT &clientRect, int nIndex)
{
	RECT eachRect = {0, 0, 0, 0};

	int nLegend = GetRealLegends();
	if(nLegend <= 0)return eachRect;
	if(nIndex < 0 || nIndex >= nLegend)return eachRect;
	if(!IsCheckBoxShow())return eachRect;

	eachRect =GetLegendRectEach(hDC, chartRect, clientRect, nIndex);

	RECT boxRect = eachRect;
	boxRect.left += this->m_nLegendMarginSizeXInner;
	boxRect.right = boxRect.left + Height(boxRect);
	InflateRect(&boxRect, -1, -1);
	return boxRect;
}

template<class PlotImplT>
void	CLegendBasicImpl<PlotImplT>::SetLegends()
{
	if(this->m_bLegendFlag)return;
	
	PlotImplT* pT = static_cast<PlotImplT*>(this);
	//int num = pT->GetShownPlotDataCount();
	int num;
	if(this->m_nLegendLevel==0)
	{
		num = pT->GetPlotDataCount();
	}
	else if(this->m_nLegendLevel==1)
	{
		num = pT->GetVisiblePlotDataCount();
	}
	else
	{
		num = pT->GetShownPlotDataCount();
	}
	//if(num >= 1 && num <= m_nMaxNumOfLegends)
	if(num >= 0 && num <= this->m_nMaxNumOfLegends)
		this->m_nLegends = num;
	else
		this->m_nLegends = this->m_nMaxNumOfLegends;
}


Declare_Namespace_End