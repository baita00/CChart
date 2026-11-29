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
#include "Canvas.h"

Declare_Namespace_CChart

template <class PlotImplT>
class CCanvasImpl : public CCanvas
{
public:
	CCanvasImpl();
	virtual ~CCanvasImpl();

public:
	void	DrawCanvas( HDC hDC );
	void	DrawBkgndInRectRgn( HDC hDC, const RECT &clipRect);
protected:
	void	DrawBkgnd( HDC hDC );
	void	DrawBkgndFinal( HDC hDC );
	void	DrawPlotEdge( HDC hDC );
	virtual	void	DrawFrame( HDC hDC );
};

template <class PlotImplT>
CCanvasImpl<PlotImplT>::CCanvasImpl()
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);

	if(CGlobal::m_bLoadDefPatterns)
	{
		HBITMAP hb = 0;
		hb = (HBITMAP)LoadImage(CGlobal::MyGetModuleHandle(), MAKEINTRESOURCE(IDB_BACKGROUND_IMAGE), IMAGE_BITMAP, 0, 0, LR_DEFAULTCOLOR);
		if(hb)
		{
			SetBkgndImage(hb);
			SetBkgndPattern(hb);
			SetDataRegionPattern(hb);
			DeleteObject(hb);
		}
	}
}

template <class PlotImplT>
CCanvasImpl<PlotImplT>::~CCanvasImpl()
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
}

template <class PlotImplT>
void	CCanvasImpl<PlotImplT>::DrawCanvas(HDC hDC)
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
	
	if(!pT->IsNothingElse())DrawBkgnd(hDC);
	DrawPlotEdge(hDC);
	DrawFrame(hDC);
	
}

template <class PlotImplT>
void	CCanvasImpl<PlotImplT>::DrawBkgndInRectRgn( HDC hDC, const RECT &clipRect )
{
	HRGN hRgn = CreateRectRgn(clipRect.left, clipRect.top, clipRect.right, clipRect.bottom);
	SelectClipRgn(hDC, hRgn);
	DrawBkgnd(hDC);
	SelectClipRgn(hDC, NULL);
	DeleteObject(hRgn);   // [FIX G1] 释放区域句柄，避免每次局部重绘泄漏一个 HRGN
}

void	DrawWaterMark( HDC hDC, const RECT &plotRect, const tstring &str, int nSize, COLORREF cr, int alpha, const tstring &fontname);

template <class PlotImplT>
void	CCanvasImpl<PlotImplT>::DrawBkgnd( HDC hDC )
{
	if( !this->m_bEraseBkgnd ) return;
	DrawBkgndFinal(hDC);
}

template <class PlotImplT>
void	CCanvasImpl<PlotImplT>::DrawBkgndFinal( HDC hDC )
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);

	if(this->m_bSimpleBkgnd)
	{
		FillRct(hDC, pT->GetLastClientRect(), this->m_crBkgndColor);
		return;
	}
	
	RECT destRect = pT->GetLastClientRect();
	RECT plotRect = pT->GetLastPlotRect();

	HDC hTmpDC;
	HBITMAP hbmPlotRect, hbmOld;
	if(this->m_bEraseReservePlotRect)
	{
		hTmpDC = CreateCompatibleDC(hDC);
		hbmPlotRect = CreateCompatibleBitmap(hDC, Width(plotRect), Height(plotRect));
		hbmOld = (HBITMAP)SelectObject(hTmpDC, hbmPlotRect);
		BitBlt(hTmpDC, 0, 0, Width(plotRect), Height(plotRect), hDC, plotRect.left, plotRect.top, SRCCOPY);
	}
	
	// Erase backgound
	HBRUSH			hBrush;//, hBrush1;
	
	// Gradient Bkgnd
	if(this->m_bBkgndImage)
	{
		if(this->m_hBkgndImage)
		{
			HDC	hdc = CreateCompatibleDC(hDC);
			HBITMAP hOldBm = (HBITMAP)SelectObject(hdc, this->m_hBkgndImage);
			BITMAP bm;
			GetObject(this->m_hBkgndImage, sizeof(BITMAP), &bm);
			SetStretchBltMode(hDC, HALFTONE);
			SetBrushOrgEx(hDC, 0, 0, NULL);
			StretchBlt(hDC, destRect.left, destRect.top, Width(destRect), Height(destRect),
				hdc, 0, 0, bm.bmWidth, bm.bmHeight, SRCCOPY);
			SelectObject(hdc, hOldBm);
			DeleteDC(hdc);
		}
		else
		{
			if(this->m_bGradientBkgnd)
				goto EraseGradient;
			else
				goto EraseSolidBrush;
		}
	}
	else if(this->m_bGradientBkgnd)
	{
EraseGradient:
	GradientRect(hDC, destRect, this->m_nGradientType, this->m_crGradientColor1, this->m_crGradientColor2);
	}
	else if(this->m_bBkgndFillBrush)
	{
		switch(this->m_nBkgndBrushType)
		{
		case kBrushSolid:
EraseSolidBrush:
			hBrush = CreateSolidBrush( this->m_crBkgndColor );
			break;
		case kBrushHatch:
			hBrush = CreateHatchBrush( this->m_nBkgndHatchStyle, this->m_crBkgndHatchColor);
			break;
		case kBrushPattern:
			if(this->m_hBkgndPattern)
				hBrush = CreatePatternBrush( this->m_hBkgndPattern );
			else
				hBrush = CreateSolidBrush( this->m_crBkgndColor );
			break;
		default:
			hBrush = (HBRUSH)GetStockObject(NULL_BRUSH);
			break;
		}
		FillRect(hDC, &destRect, hBrush);
		DeleteObject(hBrush);
	}
	
	// Set data region color
	if(  this->m_bUseDataRegionBrush )
	{
		if(this->m_bGradientDataRegion)
		{
			GradientRect(hDC, plotRect, this->m_nDataRegionGradientType, this->m_crDataRegionGradientColor1, this->m_crDataRegionGradientColor2);
		}
		else
		{
			switch(this->m_nDataRegionBrushType)
			{
			case kBrushSolid:
				hBrush = CreateSolidBrush( this->m_crDataRegionColor );
				break;
			case kBrushHatch:
				hBrush = CreateHatchBrush( this->m_nDataRegionHatchStyle, this->m_crDataRegionHatchColor);
				break;
			case kBrushPattern:
				if(this->m_hDataRegionPattern)
					hBrush = CreatePatternBrush( this->m_hDataRegionPattern );
				else
					hBrush = CreateSolidBrush( this->m_crDataRegionColor );
				break;
			default:
				hBrush = (HBRUSH)GetStockObject(NULL_BRUSH);
				break;
			}
			FillRect( hDC, &plotRect, hBrush );
			DeleteObject(hBrush);
		}
	}

	if(pT->IsWaterMarking())DrawWaterMark(hDC, plotRect, pT->GetWaterMarkString(), (int)pT->GetWaterMarkSize(), pT->GetWaterMarkColor(), pT->GetWaterMarkAlpha(), pT->GetWaterMarkFontname());
	if(this->m_bEraseReservePlotRect)
	{
		BitBlt(hDC, plotRect.left, plotRect.top, Width(plotRect), Height(plotRect), hTmpDC, 0, 0, SRCCOPY);
		SelectObject(hTmpDC, hbmOld);
		DeleteObject(hbmPlotRect);
		DeleteDC(hTmpDC);
	}
}

void	DrawRoundRect(HDC hDC, RECT destRect, COLORREF edgeColor, int edgeSize, int edgeStyle, int conorRadius);

template <class PlotImplT>
void	CCanvasImpl<PlotImplT>::DrawPlotEdge( HDC hDC )
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);

	if( !this->m_bEdgeShow )return;

	RECT destRect = pT->GetLastClientRect();
	
	if(this->m_bEdgeBelowTitle)
	{
		destRect.top = pT->GetTitleRect(hDC).bottom;
	}
	
	if(this->m_bEdgeButton)
	{		
		DrawEdge(hDC, &destRect, this->m_nEdgeType, this->m_nEdgeFlag);
		return;
	}
	
	if( this->m_nEdgeSize <= 0 )return;
	
	COLORREF edgecolor = pT->ChooseLineColor(this->m_crEdgeColor, pT->IsPlotLighted(), pT->IsPlotSelected());
	int edgesize = pT->ChooseLineWidth(this->m_nEdgeSize, pT->IsPlotLighted(), pT->IsPlotSelected(), pT->IsLSLineExpand());
	
	HPEN	hPen,hOldPen;
	HBRUSH hBrush,hOldBrush;
	hPen = CreatePen( this->m_nEdgeStyle, edgesize, edgecolor );
	hBrush=(HBRUSH)GetStockObject(NULL_BRUSH);
	
	hOldPen = (HPEN)SelectObject(hDC, hPen);
	hOldBrush = (HBRUSH)SelectObject(hDC,hBrush);
	
	if(!this->m_bRoundEdgeConor)
	{
		Rectangle(hDC,destRect.left,destRect.top,destRect.right,destRect.bottom);
	}
	else
	{
		DrawRoundRect(hDC, destRect, edgecolor, edgesize, pT->GetEdgeStyle(), pT->GetEdgeConorRadius());
	}
	
	SelectObject(hDC, hOldBrush);
	DeleteObject(hBrush);
	SelectObject(hDC, hOldPen );
	DeleteObject(hPen);
}

template <class PlotImplT>
void	CCanvasImpl<PlotImplT>::DrawFrame( HDC hDC )
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);

	RECT plotRect = pT->GetLastPlotRect();

	if( !this->m_bBorderShow || this->m_nBorderSize <= 0 )return;
	if(this->m_bLightDataRegion && pT->GetLightLineSize() <= 0)return;
	
	COLORREF bordercolor = this->m_bLightDataRegion?pT->GetLightColor():this->m_crBorderColor;
	int bordersize = this->m_nBorderSize;
	
	HPEN	hPen,hOldPen;
	HBRUSH hBrush,hOldBrush;
	hPen = CreatePen( this->m_nBorderStyle, bordersize, bordercolor );
	hBrush=(HBRUSH)GetStockObject(NULL_BRUSH);
	
	hOldPen = (HPEN)SelectObject(hDC, hPen);
	hOldBrush = (HBRUSH)SelectObject(hDC,hBrush);
	
	if(this->m_bDataRegionButton)
	{
		plotRect.bottom+=2;
		plotRect.right+=2;
		DrawEdge(hDC, &plotRect, this->m_nDataRegionEdgeType, this->m_nDataRegionEdgeFlag);
	}
	else
	{
		Rectangle(hDC,plotRect.left,plotRect.top,plotRect.right+1,plotRect.bottom+1);
	}
	
	
	SelectObject(hDC, hOldBrush);
	DeleteObject(hBrush);
	SelectObject(hDC, hOldPen );
	DeleteObject(hPen);
}

Declare_Namespace_End