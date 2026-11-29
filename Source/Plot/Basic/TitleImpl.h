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

#pragma warning(disable:4786)

#include "Title.h"
#include "Plot.h"
#include "PlotUtility.h"
#include "../Resources/PlotResources.h"

Declare_Namespace_CChart

template <class PlotImplT>
class CTitleImpl : public CTitle
{
public:
	CTitleImpl();
	virtual ~CTitleImpl();

protected:
	RECT	AdjustByTitle( HDC hDC, const RECT &plotRect );

public:
	SIZE	GetTitleTextSize( HDC hDC );
	RECT	GetTitleRect( HDC hDC );
	RECT	GetTitleRectCache( HDC hDC );
	SIZE	GetTitleSize( HDC hDC );

	void	DrawTitle( HDC hDC );
};

template <class PlotImplT>
CTitleImpl<PlotImplT>::CTitleImpl()
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);

	if(CGlobal::m_bLoadDefPatterns)
	{
		HBITMAP hb = (HBITMAP)LoadImage(CGlobal::MyGetModuleHandle(), MAKEINTRESOURCE(IDB_BACKGROUND_IMAGE), IMAGE_BITMAP, 0, 0, LR_DEFAULTCOLOR);
		if(hb)
		{
			SetTitlePattern(hb);
			DeleteObject(hb);
		}
	}
}

template <class PlotImplT>
CTitleImpl<PlotImplT>::~CTitleImpl()
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
}

template <class PlotImplT>
RECT	CTitleImpl<PlotImplT>::AdjustByTitle( HDC hDC, const RECT &plotRect )
{
	if(!IsTitleRealyShow())return plotRect;

	SIZE size = GetTitleTextSize(hDC);
	RECT pltRect = plotRect;
	
	switch(this->m_nTitlePosition)
	{
	case kPositionL:
		pltRect.left += ( size.cx + this->m_nTitleGap );
		break;
	case kPositionR:
		pltRect.right -= ( size.cx + this->m_nTitleGap );
		break;
	case kPositionT:
		pltRect.top += ( size.cy + this->m_nTitleGap );
		break;
	case kPositionB:
		pltRect.bottom -= ( size.cy + this->m_nTitleGap );
		break;
	}

	
	
	return pltRect;
}

template <class PlotImplT>
SIZE	CTitleImpl<PlotImplT>::GetTitleTextSize( HDC hDC )
{
	SIZE size={0,0};
	
	tstring strTitle=GetTitle();
	if( strTitle != _TEXT("") )
	{
		MyGetTextExtentPoint( hDC, &GetTitleFont(), strTitle, DT_LEFT, &size);
	}
	if(this->m_nTitleOrientation == kOrientationTB || this->m_nTitleOrientation == kOrientationBT)
	{
		std::swap(size.cx, size.cy);
	}
	
	return size;
}

template <class PlotImplT>
RECT	CTitleImpl<PlotImplT>::GetTitleRect(HDC hDC)
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
	RECT titleRect, clientRect, plotRect;
	clientRect = pT->GetLastClientRect();
	plotRect = pT->GetLastPlotRect();

	SIZE size=GetTitleTextSize(hDC);
	titleRect = clientRect;
	switch(this->m_nTitlePosition)
	{
	case kPositionL:
	case kPositionR:
		if(this->m_nTitlePosition == kPositionL)
		{
			titleRect.left += pT->GetMarginLeft();
			titleRect.right = titleRect.left + size.cx;
		}
		if(this->m_nTitlePosition == kPositionR)
		{
			titleRect.right -= pT->GetMarginRight();
			titleRect.left = titleRect.right - size.cx;
		}		
		titleRect.top = plotRect.top;
		titleRect.bottom = plotRect.bottom;
		break;

	case kPositionT:
	case kPositionB:
		if(this->m_nTitlePosition == kPositionT)
		{
			titleRect.top += pT->GetMarginTop();
			titleRect.bottom = titleRect.top + size.cy;
		}
		if(this->m_nTitlePosition == kPositionB)
		{
			titleRect.bottom -= pT->GetMarginBottom();
			titleRect.top = titleRect.bottom - size.cy;
		}
		titleRect.left = plotRect.left;
		titleRect.right = plotRect.right;
		break;
	}
	titleRect = pT->AdjustTitleRect(hDC, titleRect);//for headernote or footnote
	return titleRect;
}

template <class PlotImplT>
RECT	CTitleImpl<PlotImplT>::GetTitleRectCache(HDC hDC)
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);

	static RECT clRect, plRect, rRect;
	if(!RectEqual(clRect, pT->GetLastClientRect()) || !RectEqual(plRect, pT->GetLastPlotRect()) || this->m_bForceUpdateTitle)
	{
		rRect = GetTitleRect(hDC);
		clRect = pT->GetLastClientRect();
		plRect = pT->GetLastPlotRect();
	}
	return rRect;
}

template <class PlotImplT>
SIZE	CTitleImpl<PlotImplT>::GetTitleSize( HDC hDC )
{	
	RECT titleRect = GetTitleRectCache(hDC);

	SIZE size = {Width(titleRect), Height(titleRect)};
	
	return size;
}

template <class PlotImplT>
void	CTitleImpl<PlotImplT>::DrawTitle( HDC hDC )
{
	if(this->m_strTitle == _TEXT("") || !this->m_bTitleShow)return;

	PlotImplT* pT = static_cast<PlotImplT*>(this);

	
	RECT titleRect = GetTitleRectCache(hDC);

	//Brush
	HBRUSH hBrush, hOldBrush;
	switch(this->m_nTitleBrushType)
	{
	case kBrushSolid:
		hBrush = CreateSolidBrush(this->m_crTitleBgColor);
		break;
	case kBrushHatch:
		hBrush = CreateHatchBrush(this->m_nTitleHatchStyle, this->m_crTitleHatchColor);
		break;
	case kBrushPattern:
		hBrush = CreatePatternBrush(this->m_hTitlePattern);
		break;
	default:
		hBrush = (HBRUSH)GetStockObject(NULL_BRUSH);
		break;
	}
	hOldBrush = (HBRUSH)SelectObject(hDC, hBrush);
	HPEN hPen, hOldPen;
	if(this->m_bTitleBorderShow)
	{
		hPen = CreatePen(PS_SOLID, this->m_nTitleBorderSize, this->m_crTitleBorderColor);
	}
	else
	{
		hPen = (HPEN)GetStockObject(NULL_PEN);
	}
	hOldPen = (HPEN)SelectObject(hDC, hPen);
	Rectangle(hDC, titleRect.left, titleRect.top, titleRect.right+1, titleRect.bottom+1 );
	SelectObject(hDC, hOldPen);
	DeleteObject(hPen);
	SelectObject(hDC, hOldBrush);
	DeleteObject(hBrush);
	// Border
	if( (this->m_bLightTitle || this->m_bSelectTitle) && this->m_nTitleSLShow==kSLShowEdge )
	{
		if(this->m_bSelectTitle)
		{
			hPen = CreatePen( PS_SOLID, pT->GetSelectLineSize(), pT->GetSelectColor() );
		}
		else
		{
			hPen = CreatePen( this->m_bTitleBorderShow?pT->GetLightLineStyle():PS_DASHDOT, this->m_bTitleBorderShow?pT->GetLightLineSize():1, pT->GetLightColor() );
		}
		
		hOldPen = (HPEN)SelectObject( hDC,hPen );
		
		hBrush = (HBRUSH)GetStockObject(NULL_BRUSH);
		hOldBrush = (HBRUSH)SelectObject(hDC,hBrush);
		Rectangle(hDC,titleRect.left,titleRect.top,titleRect.right+1,titleRect.bottom+1);
		SelectObject(hDC,hBrush);
		SelectObject(hDC,hOldPen);
		DeleteObject(hPen);
		DeleteObject(hBrush);
	}
	
	//Draw Text
	UINT format;
	if(this->m_nTitleAlignment<0) format = DT_LEFT | DT_VCENTER | DT_SINGLELINE;
	else if(this->m_nTitleAlignment>0) format = DT_RIGHT | DT_VCENTER | DT_SINGLELINE;
	else format = DT_CENTER | DT_VCENTER | DT_SINGLELINE;

	COLORREF cr = this->m_crTitleColor;
	if( (this->m_bLightTitle || this->m_bSelectTitle) && this->m_nTitleSLShow==kSLShowText )
	{
		if(this->m_bLightTitle)cr = pT->GetLightColor();
		if(this->m_bSelectTitle)cr = pT->GetSelectColor();
	}
	
	if(this->m_nTitleOrientation == kOrientationLR)
	{
		DrawTextInRect(hDC, titleRect, this->m_strTitle, &this->m_lfTitleFont, TRANSPARENT, cr, format);
	}
	else
	{
		SIZE size = {Width(titleRect), Height(titleRect)};
		if(this->m_nTitleOrientation==kOrientationTB || this->m_nTitleOrientation==kOrientationBT)
		{
			std::swap(size.cx, size.cy);
		}
		RECT rect = {0, 0, size.cx, size.cy};
		
		HDC hMemDC;
		HBITMAP hbm1, hbm0;
		hMemDC = CreateCompatibleDC(hDC);
		hbm1 = CreateCompatibleBitmap(hDC, size.cx, size.cy);//the first parameter shouldn't be hMemDC, or the image will be black
		hbm0 = (HBITMAP)SelectObject(hMemDC, hbm1);
		
		POINT points[3];
		if(this->m_nTitleOrientation == kOrientationRL)
		{
			points[0].x = rect.right; points[0].y = rect.bottom; //left top
			points[1].x = rect.left; points[1].y = rect.bottom;  //right top
			points[2].x = rect.right; points[2].y = rect.top;    //left bottom
		}
		else if(this->m_nTitleOrientation == kOrientationBT)
		{
			points[0].x = rect.right; points[0].y = rect.top;
			points[1].x = rect.right; points[1].y = rect.bottom;
			points[2].x = rect.left; points[2].y = rect.top;
		}
		else if(this->m_nTitleOrientation == kOrientationTB)
		{
			points[0].x = rect.left; points[0].y = rect.bottom;
			points[1].x = rect.left; points[1].y = rect.top;
			points[2].x = rect.right; points[2].y = rect.bottom;
		}
		PlgBlt(hMemDC, points, hDC, titleRect.left, titleRect.top, Width(titleRect), Height(titleRect), (HBITMAP)NULL, 0, 0);
		
		//Draw in memory dc
		DrawTextInRect(hMemDC, rect, this->m_strTitle, &this->m_lfTitleFont, TRANSPARENT, cr, format);
		
		if(this->m_nTitleOrientation == kOrientationRL)
		{
			points[0].x = titleRect.right; points[0].y = titleRect.bottom; //left top
			points[1].x = titleRect.left; points[1].y = titleRect.bottom;  //right top
			points[2].x = titleRect.right; points[2].y = titleRect.top;    //left bottom
		}
		else if(this->m_nTitleOrientation == kOrientationBT)
		{
			points[0].x = titleRect.left; points[0].y = titleRect.bottom;
			points[1].x = titleRect.left; points[1].y = titleRect.top;
			points[2].x = titleRect.right; points[2].y = titleRect.bottom;
		}
		else if(this->m_nTitleOrientation == kOrientationTB)
		{
			points[0].x = titleRect.right; points[0].y = titleRect.top;
			points[1].x = titleRect.right; points[1].y = titleRect.bottom;
			points[2].x = titleRect.left; points[2].y = titleRect.top;
		}	
		PlgBlt(hDC, points, hMemDC, rect.left, rect.top, Width(rect), Height(rect), (HBITMAP)NULL, 0, 0);
		
		hbm1 = (HBITMAP)SelectObject(hMemDC, hbm0);	
		DeleteObject(hbm1);	
		DeleteDC(hMemDC);
	}
	
}

Declare_Namespace_End