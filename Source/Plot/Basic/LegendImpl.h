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

#include "LegendBasicImpl.h"

Declare_Namespace_CChart

template<class PlotImplT>
class CLegendImpl : public CLegendBasicImpl<PlotImplT>
{
public:
	CLegendImpl();
	virtual ~CLegendImpl();
	
public:
	
	virtual	int			LegendRegionIdentify(HDC hDC,POINT point);
	
	virtual	void		DrawLegend( HDC hDC );
};

template<class PlotImplT>
CLegendImpl<PlotImplT>::CLegendImpl()
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
}

template<class PlotImplT>
CLegendImpl<PlotImplT>::~CLegendImpl()
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
}


template<class PlotImplT>
int			CLegendImpl<PlotImplT>::LegendRegionIdentify(HDC hDC,POINT point)
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);

	RECT plotRect,theRect;
	
	int dragmarginsize = 0;
	if(this->m_bLegendDragMarginShow)
		dragmarginsize = this->m_nLegendDragMarginSize;
	
	//data region
	//plotRect = pT->GetPlotRect(hDC,pT->GetLastClientRect());
	plotRect = pT->GetLastPlotRect();

	// in legend rect
	//theRect = GetLegendRect(hDC, plotRect, pT->GetLastClientRect());
	theRect = GetLastLegendRect();
	if(!PtInRect(&theRect,point) )
	{
		return -1;
	}
	theRect.left += this->m_nLegendMarginSizeXOuter + dragmarginsize;
	theRect.right -= this->m_nLegendMarginSizeXOuter;
	theRect.top += this->m_nLegendMarginSizeYOuter;
	theRect.bottom -= this->m_nLegendMarginSizeYOuter;

	if(PtInRect(&theRect,point))
	{
		SIZE eachSize = this->GetLegendSizeEach(hDC, plotRect);

		SetLegends();

		int nLegend = min(this->m_nLegends, this->m_nMaxVerticalNumOfLegend*this->m_nHorizontalNumOfLegend);
		int nH, nV;
		nV = (nLegend - 1) / this->m_nHorizontalNumOfLegend + 1;
		if(nV == 1)
			nH = nLegend;
		else
		nH = this->m_nHorizontalNumOfLegend;

		int ix, iy;
		ix = (point.x - theRect.left)/eachSize.cx;
		iy = (point.y - theRect.top)/eachSize.cy;
		if(ix<0)ix = 0;
		else if(ix >= nH)ix = nH - 1;
		if(iy<0)iy = 0;
		else if(iy >= nV)iy = nV - 1;

		if(iy * nH + ix >= nLegend)
			return pT->GetPlotDataCount();
		else
			return iy *nH + ix;
	}
	else
	{
		return pT->GetPlotDataCount();
	}
}

void	MyDrawLegendLine(HDC hDC, RECT rt, COLORREF lineCr, int lineSize, int lineStyle, int nMarginSizeXInner, int nRealLineLength, int boxH);

template<class PlotImplT>
void		CLegendImpl<PlotImplT>::DrawLegend( HDC hDC )
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
	if(pT->IsEmpty() || !this->m_bLegendShow)
	{
		return;
	}
	
	if(!this->m_bCanShow)
	{
		this->m_bCanShow = true;
		return;
	}

	RECT plotRect = pT->GetLastPlotRect();

	RECT legendRect = this->GetLegendRect(hDC,plotRect, pT->GetLastClientRect());
	this->m_rctLastLegendRect = legendRect;
	SIZE eachSize = this->GetLegendSizeEach(hDC, plotRect);
	
	this->EraseLegendBkgnd(hDC, legendRect);

	int dragmarginsize = 0;
	if(this->m_bLegendDragMarginShow)
		dragmarginsize = this->m_nLegendDragMarginSize;

	SetLegends();

	int nLegend = min(this->m_nLegends, this->m_nMaxVerticalNumOfLegend*this->m_nHorizontalNumOfLegend);
	

	HFONT	hOldFont, hFont;
	LOGFONT logFont;
	HPEN hLinePen, hOldPen;
	COLORREF crText;
	SIZE	tmSize;
	tstring	strName, strAppendix;
	RECT eachRect, textRect;
	int boxH = 0;
	RECT boxRect;

	CPlotDataImpl<DataPoint2D> *pd;

	int nOldBkMode = GetBkMode(hDC);
	SetBkMode( hDC,TRANSPARENT );

	logFont = this->m_lfLegendFont;
	logFont.lfHeight = this->m_nRealFontHeight;
	hFont = CreateFontIndirect(&logFont);
	hOldFont = (HFONT)SelectObject(hDC,hFont);
	for(int i = 0;i<nLegend;++i)
	{
		pd = pT->GetAbsPlotDataByLevel(i, GetLegendLevel());
		if(!pd)continue;
		
		hLinePen = CreatePen(pd->GetPlotLineStyle(),min(eachSize.cy, pd->GetPlotLineSize()),pd->GetPlotColor());
		hOldPen = (HPEN)SelectObject( hDC,hLinePen );

		crText = pd->GetPlotColor();
		SetTextColor( hDC,crText );

		strName = this->GetLegendTitle(i);
		strAppendix = this->GetLegendAppendix(i);

		if(strName.empty())strName = CGlobal::GetStrUntitle();
		MyGetTextExtentPoint(hDC,&logFont,strName,DT_LEFT,&tmSize);

		eachRect = this->GetLegendRectEach(hDC, plotRect, pT->GetLastClientRect(), i);
		
		//Draw Check Box
		if(IsCheckBoxShow())
		{
			boxH = Height(eachRect);
			boxRect.left = eachRect.left + this->m_nLegendMarginSizeXInner;
			boxRect.right = boxRect.left + Height(eachRect) - 2*this->m_nLegendMarginSizeYInner;
			boxRect.top = eachRect.top + this->m_nLegendMarginSizeYInner;
			boxRect.bottom = boxRect.top + Height(eachRect) - 2*this->m_nLegendMarginSizeYInner;

			DrawCheckBox(hDC, boxRect, RGB(128, 128, 128), pd->IsVisible());
		}
		
		//Draw Line
		if(!this->m_bLegendColorRect)
		{
			if( pd->GetPlotType() != kXYPlotScatter && this->m_bLegendLineShow)
			{
				if( pd->GetDataLineSize() == 1 )
				{
					MoveToEx(hDC, eachRect.left+this->m_nLegendMarginSizeXInner+boxH, (eachRect.bottom + eachRect.top)/2, NULL);
					LineTo(hDC, eachRect.left+this->m_nLegendMarginSizeXInner+boxH+this->m_nRealLineLength, (eachRect.bottom + eachRect.top)/2);
				}
				else
				{
					MyDrawLegendLine(hDC, eachRect, pd->GetPlotColor(), min(eachSize.cy, pd->GetPlotLineSize()), pd->GetPlotLineStyle(), this->m_nLegendMarginSizeXInner, this->m_nRealLineLength, boxH);
				}
			}
		}
		else
		{
			HBRUSH hDataBrush;

			hDataBrush = CreateSolidBrush(this->GetLegendColor(i));
			HBRUSH hOldBrush = (HBRUSH)SelectObject( hDC,hDataBrush );
			//RECT colorRect={legendRect.left+m_nMarginSize+dragmarginsize, legendRect.top+i*tmSize.cy+m_nMarginSize, legendRect.left+m_nMarginSize+dragmarginsize+m_nRealLineLength, legendRect.top+(i+1)*tmSize.cy+m_nMarginSize};
			RECT colorRect={eachRect.left+this->m_nLegendMarginSizeXInner, eachRect.top, eachRect.left+this->m_nLegendMarginSizeXInner+this->m_nRealLineLength, eachRect.bottom};
			Rectangle(hDC, colorRect.left, colorRect.top+this->m_nLegendColorRectShrink, colorRect.right, colorRect.bottom-this->m_nLegendColorRectShrink);
			SelectObject(hDC, hOldBrush);
			DeleteObject(hDataBrush);
		}

		//Draw Marker
		if(this->m_bLegendMarkerShow)
		{
			POINT pt = {eachRect.left + this->m_nLegendMarginSizeXInner + boxH + this->m_nRealLineLength/2, (eachRect.bottom + eachRect.top)/2};
			if(pd->GetMarkerType() != kXYMarkerImage)
				pd->DrawSolelyMarker(hDC, pt, true); // [FIX FD3]
		}

		//Draw Title and appendix, title aligned left, appendix aligned right
		//TextOut(hDC,legendRect.left+m_nMarginSize+dragmarginsize+m_nRealLineLength,legendRect.top+i*tmSize.cy+m_nMarginSize,strName.c_str(),strName.length());
		textRect.left = eachRect.left + this->m_nLegendMarginSizeXInner + boxH + this->m_nRealLineLength;
		textRect.right = eachRect.right - this->m_nLegendMarginSizeXInner;
		textRect.top = eachRect.top + this->m_nLegendMarginSizeYInner;
		textRect.bottom = eachRect.bottom - this->m_nLegendMarginSizeYInner;
		DrawText(hDC, strName.c_str(), (int)strName.length(), &textRect, DT_TOP | DT_LEFT);
		DrawText(hDC, strAppendix.c_str(), (int)strAppendix.length(), &textRect, DT_TOP | DT_RIGHT);
		
		SelectObject(hDC, hOldPen);
		DeleteObject(hLinePen);

	}

	SelectObject(hDC, hOldFont);
	DeleteObject(hFont);

	SetBkMode(hDC, nOldBkMode);

	
}

Declare_Namespace_End
