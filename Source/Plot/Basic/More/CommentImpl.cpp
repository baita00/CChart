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

#include "../../Basic/MyGdiPlus.h"

#include "CommentImpl.h"
#include "../Global.h"
#include "../../Resources/PlotResources.h"
#include "../Renderring/RenderActions.h"	/* [DX-FULLSWAP-P4I-include] */
#include "../AxisImpl.h"
#include "../PlotImpl.h"

using namespace NsCChart;

CCommentImpl::CCommentImpl(CPlotImpl *plot)
{
	m_pPlot = plot;

	if(CGlobal::m_bLoadDefPatterns)
	{
		HBITMAP hb = (HBITMAP)LoadImage(CGlobal::MyGetModuleHandle(), MAKEINTRESOURCE(IDB_LEDBULB_ON), IMAGE_BITMAP, 0, 0, LR_DEFAULTCOLOR);
		if(hb)
		{
			SetCommentBitmap(hb);
			DeleteObject(hb);
		}
	}
}

CCommentImpl::~CCommentImpl()
{

}

void	CCommentImpl::OnDraw( HDC hDC )
{
	if(!m_bCommentShow)return;

	if(m_bTextComment)DrawTextComments(hDC);
	else DrawPictureComments(hDC);
}

void	CCommentImpl::DrawTextComments( HDC hDC )
{
	if(m_strStrComment.length()<=0)
	{
		return;
	}

	RECT commentRect;
	commentRect = GetTextCommentRect(hDC);

	HFONT hFont, hOldFont;
	HPEN hPen, hOldPen;
	HBRUSH hBrush, hOldBrush;

	if(m_bTransparent)hBrush = (HBRUSH)GetStockObject(NULL_BRUSH);
	else hBrush = CreateSolidBrush(m_crCommentBkColor);
	hOldBrush = (HBRUSH)SelectObject(hDC, hBrush);
	
	hFont = CreateFontIndirect(&m_lfCommentFont);
	hOldFont = (HFONT)SelectObject(hDC, hFont);
	hPen = CreatePen(m_nBorderStyle, m_bDragMode?m_nBorderSize+1:m_nBorderSize, GetTextColor());
	hOldPen = (HPEN)SelectObject(hDC, hPen);

	COLORREF oldColor = SetTextColor(hDC, m_crCommentColor);
	
	if(m_bBorderShow || m_bDragMode)
	{
		RECT mixedBorderRect = {commentRect.left, commentRect.top, commentRect.right+1, commentRect.bottom+1};
		if(!DrawRectMixedGuarded(hDC, mixedBorderRect))	/* [DX-FULLSWAP-P4L-commentcall] */
			if(!DrawRectFullGuarded(hDC, commentRect.left, commentRect.top, commentRect.right+1, commentRect.bottom+1)) Rectangle(hDC, commentRect.left, commentRect.top, commentRect.right+1, commentRect.bottom+1) /* [DX-P6D-rect] */;
	}
	else
	{
		if(m_bTransparent)
			FillRect(hDC, &commentRect, hBrush);	/* [DX-FULLSWAP-P4I-transparent] */
		else
			FillRct(hDC, commentRect, m_crCommentBkColor);	/* [DX-FULLSWAP-P4I-call] */
	}
	if(!m_bColorText)
	{
		if(!DrawTextGuarded(hDC, m_strStrComment.c_str(), (int)m_strStrComment.length(), &commentRect, m_nCommentFormat)) DrawText(hDC, m_strStrComment.c_str(), (int)m_strStrComment.length(), &commentRect, m_nCommentFormat) /* [DX-P6A-text] */;
	}
	else
	{
		DrawColorTextInRect(hDC, commentRect, m_strStrComment, &m_lfCommentFont, TRANSPARENT, m_crCommentColor);
	}
	
	SetTextColor(hDC, oldColor);
	
	SelectObject(hDC, hOldPen);
	DeleteObject(hPen);
	SelectObject(hDC, hOldBrush);
	if(!m_bTransparent)DeleteObject(hBrush);
	SelectObject(hDC, hOldFont);
	DeleteObject(hFont);
}

void	CCommentImpl::DrawPictureComments( HDC hDC )
{
	RECT commentRect = GetPictureCommentRect(hDC);
	HBITMAP hBitmap = CopyHBitmap(m_hCommentBitmap);
	if(hBitmap != NULL)
	{
		/* [FIX M1] GDI+ Bitmap(HBITMAP) does NOT own the handle: keep a scope so
		   gp/bm destruct first, then DeleteObject the CopyHBitmap() result. */
		{
		Graphics gp(hDC);
		Bitmap bm(hBitmap, NULL);

		if(!m_bTransparent)
		{
			gp.DrawImage(&bm, (INT)commentRect.left, (INT)commentRect.top, (INT)Width(commentRect), (INT)Height(commentRect));
		}
		else
		{
			/* [FIX M3] COLORREF is 0x00BBGGRR; Color(ARGB) would give alpha=0 and
			   swap R/B.  Construct from explicit channels (library convention). */
			COLORREF crLow = min(m_crTransColorLow, m_crTransColorHigh);
			COLORREF crHigh = max(m_crTransColorLow, m_crTransColorHigh);
			Color crlow(GetRValue(crLow), GetGValue(crLow), GetBValue(crLow));
			Color crhigh(GetRValue(crHigh), GetGValue(crHigh), GetBValue(crHigh));

			ImageAttributes imAtt;
			imAtt.SetColorKey(crlow, crhigh, ColorAdjustTypeBitmap);
			
			gp.DrawImage(&bm, Rect(commentRect.left, commentRect.top, Width(commentRect), Height(commentRect)), 0, 0, Width(commentRect),Height(commentRect), UnitPixel, &imAtt);
		}
		}
		DeleteObject(hBitmap);
	}
}

SIZE CCommentImpl::GetCommentSize(HDC hDC)
{
	if(m_bTextComment)return GetTextCommentSize(hDC);
	else return GetPictureCommentSize();
}

RECT	CCommentImpl::GetCommentRect(HDC hDC)
{
	if(m_bTextComment)return GetTextCommentRect(hDC);
	else return GetPictureCommentRect(hDC);
}

void	CCommentImpl::SetCommentCornerEdgePos(double x, double y, int nWhere)
{
	if(!m_pPlot)return;
	HWND hWnd = m_pPlot->GetWnd();
	if(!hWnd)return;
	HDC hDC = GetDC(hWnd);

	RECT plotRect = m_pPlot->GetLastPlotRect();

	double xRange[2], yRange[2];
	m_pPlot->GetXRange(xRange);
	m_pPlot->GetYRange(yRange);

	SIZE commentSize = GetCommentSize(hDC);
	double dx = GetGapValue(commentSize.cx, plotRect, xRange, true);
	double dy = GetGapValue(commentSize.cy, plotRect, yRange, false);

	m_fDataX = x;
	m_fDataY = y;

	switch(nWhere)
	{
	case kCommentSetLeftTop:
		break;
	case kCommentSetLeftBottom:
		m_fDataY += dy;
		break;
	case kCommentSetRightTop:
		m_fDataX -= dx;
		break;
	case kCommentSetRightBottom:
		m_fDataX -= dx;
		m_fDataY += dy;
		break;
	case kCommentLeftCenter:
		m_fDataY += dy/2;
		break;
	case kCommentBottomCenter:
		m_fDataX -= dx/2;
		m_fDataY += dy;
		break;
	case kCommentRightCenter:
		m_fDataX -= dx;
		m_fDataY += dy/2;
		break;
	case kCommentTopCenter:
		m_fDataX -= dx/2;
		break;
	case kCommentCenterCE:
		m_fDataX -= dx/2;
		m_fDataY += dy/2;
		break;

	default:
		break;
	}

	if(!IsPosRelative())
	{
		m_pPlot->DataToLPX(m_fDataX, m_nPosX);
		m_pPlot->DataToLPY(m_fDataY, m_nPosY);
	}
	else
	{			
		m_pPlot->DataToLPX(m_fDataX+xRange[0], m_nPosX);
		m_pPlot->DataToLPY(m_fDataY+yRange[0], m_nPosY);
	}

	ReleaseDC(hWnd, hDC);
}

SIZE	CCommentImpl::GetTextCommentSize(HDC hDC)
{
	SIZE commentSize = {0, 0};
	RECT commentRect = {0, 0, 0, 0};

	tstring text = m_strStrComment;
	if(m_bColorText)trimpattern(text, _TEXT("<\\s*[Cc][Oo][Ll][Oo][Rr](\\s+\\w=\\d+){3}\\s*>"));
	//if(m_bColorText)trimpattern(text, _TEXT("<.+>"));
		
	HFONT hFont, hOldFont;
	hFont = CreateFontIndirect(&m_lfCommentFont);
	hOldFont = (HFONT)SelectObject(hDC, hFont);
	if(!DrawTextGuarded(hDC, text.c_str(), (int)text.length(), &commentRect, m_nCommentFormat|DT_CALCRECT)) DrawText(hDC, text.c_str(), (int)text.length(), &commentRect, m_nCommentFormat|DT_CALCRECT) /* [DX-P6A-text] */;
	SelectObject(hDC, hOldFont);
	DeleteObject(hFont);
	
	commentSize.cx = Width(commentRect);
	commentSize.cy = Height(commentRect);
	
	return commentSize;
}

SIZE	CCommentImpl::GetPictureCommentSize()
{
	SIZE commentSize = {0, 0};
		
	HBITMAP hBm = m_hCommentBitmap;
	if(!hBm)return commentSize;
	
	return GetBitmapSize(hBm);
}

RECT	CCommentImpl::GetTextCommentRect(HDC hDC)
{
	RECT commentRect = {0, 0, 0, 0};
	
	POINT pos;
	pos = GetInitCommentPoint(hDC, m_nPosition, m_nPosX, m_nPosY, m_bExcludeTitle);
	
	commentRect.left = commentRect.right = pos.x;
	commentRect.bottom = commentRect.top = pos.y;
	SIZE commentSize = GetTextCommentSize(hDC);
	commentRect.right = commentRect.left + commentSize.cx;
	commentRect.bottom = commentRect.top + commentSize.cy;
	
	RecalcCommentRect(m_nPosition, m_sizeOffset, commentRect);
	
	return commentRect;
}

RECT	CCommentImpl::GetPictureCommentRect(HDC hDC)
{
	RECT commentRect = {0, 0, 0, 0};
		
	POINT pos;
	pos = GetInitCommentPoint(hDC, m_nPosition, m_nPosX, m_nPosY, m_bExcludeTitle);
	
	commentRect.left = commentRect.right = pos.x;
	commentRect.bottom = commentRect.top = pos.y;
	SIZE commentSize = GetPictureCommentSize();
	commentRect.right = commentRect.left + commentSize.cx;
	commentRect.bottom = commentRect.top + commentSize.cy;
	
	RecalcCommentRect(m_nPosition, m_sizeOffset, commentRect);
	
	return commentRect;
}

void	CCommentImpl::RecalcCommentRect(int nPosition, SIZE sizeOffset, RECT &commentRect)
{
	int cx, cy;
	cx = Width(commentRect);
	cy = Height(commentRect);

	switch(nPosition)
	{
	case kCommentLeftOut:
		commentRect.left -= cx;
		commentRect.right -= cx;
		commentRect.bottom -= cy/2;
		commentRect.top -= cy/2;
		break;
	case kCommentRightOut:
		commentRect.bottom -= cy/2;
		commentRect.top -= cy/2;
		break;
	case kCommentBottomOut:
		commentRect.left -= cx/2;
		commentRect.right -= cx/2;
		break;
	case kCommentTopOut:
		commentRect.left -= cx/2;
		commentRect.right -= cx/2;
		commentRect.top -= cy;
		commentRect.bottom -= cy;
		break;
	case kCommentTopLeftOut:
		commentRect.top -= cy;
		commentRect.bottom -= cy;
		break;
	case kCommentLeftTopOut:
		commentRect.left -= cx;
		commentRect.right -= cx;
		break;
	case kCommentBottomLeftOut:
		break;
	case kCommentLeftBottomOut:
		commentRect.left -= cx;
		commentRect.right -= cx;
		commentRect.top -= cy;
		commentRect.bottom -= cy;
		break;
	case kCommentTopRightOut:
		commentRect.left -= cx;
		commentRect.right -= cx;
		commentRect.top -= cy;
		commentRect.bottom -= cy;
		break;
	case kCommentRightTopOut:
		break;
	case kCommentBottomRightOut:
		commentRect.left -= cx;
		commentRect.right -= cx;
		break;
	case kCommentRightBottomOut:
		commentRect.bottom -= cy;
		commentRect.top -= cy;
		break;
	case kCommentLeftIn:
	case kCommentLeftHighIn:
	case kCommentLeftHigherIn:
	case kCommentLeftLowIn:
	case kCommentLeftLowerIn:
		commentRect.top -= cy/2;
		commentRect.bottom -= cy/2;
		break;
	case kCommentRightIn:
	case kCommentRightHighIn:
	case kCommentRightHigherIn:
	case kCommentRightLowIn:
	case kCommentRightLowerIn:
		commentRect.left -= cx;
		commentRect.right -= cx;
		commentRect.top -= cy/2;
		commentRect.bottom -= cy/2;
		break;
	case kCommentBottomIn:
		commentRect.left -= cx/2;
		commentRect.right -= cx/2;
		commentRect.top -= cy;
		commentRect.bottom -= cy;
		break;
	case kCommentTopIn:
		commentRect.left -= cx/2;
		commentRect.right -= cx/2;
		break;
	case kCommentLeftTopIn:
	case kCommentTopLeftIn:
		break;
	case kCommentLeftBottomIn:
	case kCommentBottomLeftIn:
		commentRect.top -= cy;
		commentRect.bottom -= cy;
		break;
	case kCommentRightTopIn:
	case kCommentTopRightIn:
		commentRect.left -= cx;
		commentRect.right -= cx;
		break;
	case kCommentRightBottomIn:
	case kCommentBottomRightIn:
		commentRect.left -= cx;
		commentRect.right -= cx;
		commentRect.top -= cy;
		commentRect.bottom -= cy;
		break;
	case kCommentCenter:
	case kCommentCenterHigh:
	case kCommentCenterHigher:
	case kCommentCenterLow:
	case kCommentCenterLower:
		commentRect.left -= cx/2;
		commentRect.right -= cx/2;
		commentRect.top -= cy/2;
		commentRect.bottom -= cy/2;
		break;
	}
	
	commentRect.left += sizeOffset.cx;
	commentRect.right += sizeOffset.cx;
	commentRect.top += sizeOffset.cy;
	commentRect.bottom += sizeOffset.cy;

	if(IsConfined())
	{
		// restrict in the rectangle
		int width = Width(commentRect);
		int height = Height(commentRect);
		RECT plotRect = GetLastPlotRect();
		if(commentRect.right > plotRect.right)
		{
			commentRect.right = plotRect.right;
			commentRect.left = commentRect.right - width;
		}
		if(commentRect.left < plotRect.left)
		{
			commentRect.left = plotRect.left;
			commentRect.right = commentRect.left + width;
		}
		if(commentRect.top < plotRect.top)
		{
			commentRect.top = plotRect.top;
			commentRect.bottom = commentRect.top + height;
		}
		if(commentRect.bottom > plotRect.bottom)
		{
			commentRect.bottom = plotRect.bottom;
			commentRect.top = commentRect.bottom - height;
		}
	}
}

POINT	CCommentImpl::GetInitCommentPoint(HDC hDC, int nPosition, int nPosX, int nPosY, bool bExcludeTitle)
{
	RECT plotRect = GetLastPlotRect();
	
	POINT pos;

	CAxisImpl *axis;
	SIZE axisSize;
	SIZE titleSize;
	switch(nPosition)
	{
	case kCommentDataRegion:
	case kCommentClientRect:
		pos.x = nPosX;
		pos.y = nPosY;
		break;
	case kCommentLeftOut:
		pos.x = plotRect.left;
		pos.y = (plotRect.bottom + plotRect.top)/2;
		axis = GetPlot()->GetAxisByLocation(kLocationLeft);
		if(axis && axis->IsVisible())
		{
			axisSize = ((CAxisImpl *)axis)->GetSize(hDC);
			pos.x -= axisSize.cx;
		}
		
		break;
	case kCommentRightOut:
		pos.x = plotRect.right;
		pos.y = (plotRect.bottom + plotRect.top)/2;
		axis = GetPlot()->GetAxisByLocation(kLocationRight);
		if(axis && axis->IsVisible())
		{
			axisSize = ((CAxisImpl *)axis)->GetSize(hDC);
			pos.x += axisSize.cx;
		}
		
		break;
	case kCommentBottomOut:
		pos.x = (plotRect.left + plotRect.right)/2;
		pos.y = plotRect.bottom;
		axis = GetPlot()->GetAxisByLocation(kLocationBottom);
		if(axis && axis->IsVisible())
		{
			axisSize = ((CAxisImpl *)axis)->GetSize(hDC);
			pos.y += axisSize.cy;
		}
		
		break;
	case kCommentTopOut:
		pos.x = (plotRect.left + plotRect.right)/2;
		pos.y = plotRect.top;
		axis = GetPlot()->GetAxisByLocation(kLocationTop);
		if(axis && axis->IsVisible())
		{
			axisSize = ((CAxisImpl *)axis)->GetSize(hDC);
			pos.y -= axisSize.cy;
		}
		if(!bExcludeTitle)
		{
			titleSize = GetPlot()->GetTitleSize(hDC);
			pos.y -= titleSize.cy;
		}
		
		break;
	case kCommentTopLeftOut:
	case kCommentLeftTopOut:
		pos.x = plotRect.left;
		pos.y = plotRect.top;
		axis = GetPlot()->GetAxisByLocation(kLocationLeft);
		if(axis && axis->IsVisible())
		{
			axisSize = ((CAxisImpl *)axis)->GetSize(hDC);
			pos.x -= axisSize.cx;
		}
		
		axis = GetPlot()->GetAxisByLocation(kLocationTop);
		if(axis && axis->IsVisible())
		{
			axisSize = ((CAxisImpl *)axis)->GetSize(hDC);
			pos.y -= axisSize.cy;
		}
		if(!bExcludeTitle)
		{
			titleSize = GetPlot()->GetTitleSize(hDC);
			pos.y -= titleSize.cy;
		}
		
		break;
	case kCommentBottomLeftOut:
	case kCommentLeftBottomOut:
		pos.x = plotRect.left;
		pos.y = plotRect.bottom;

		axis = GetPlot()->GetAxisByLocation(kLocationLeft);
		if(axis && axis->IsVisible())
		{
			axisSize = ((CAxisImpl *)axis)->GetSize(hDC);
			pos.x -= axisSize.cx;
		}
		
		axis = GetPlot()->GetAxisByLocation(kLocationBottom);
		if(axis && axis->IsVisible())
		{
			axisSize = ((CAxisImpl *)axis)->GetSize(hDC);
			pos.y += axisSize.cy;
		}
		
		break;
	case kCommentTopRightOut:
	case kCommentRightTopOut:
		pos.x = plotRect.right;
		pos.y = plotRect.top;

		axis = GetPlot()->GetAxisByLocation(kLocationRight);
		if(axis && axis->IsVisible())
		{
			axisSize = ((CAxisImpl *)axis)->GetSize(hDC);
			pos.x += axisSize.cx;
		}
		
		axis = GetPlot()->GetAxisByLocation(kLocationTop);
		if(axis && axis->IsVisible())
		{
			axisSize = ((CAxisImpl *)axis)->GetSize(hDC);
			pos.y -= axisSize.cy;
		}

		if(!bExcludeTitle)
		{
			titleSize = GetPlot()->GetTitleSize(hDC);
			pos.y -= titleSize.cy;
		}
		
		break;
	case kCommentBottomRightOut:
	case kCommentRightBottomOut:
		pos.x = plotRect.right;
		pos.y = plotRect.bottom;

		axis = GetPlot()->GetAxisByLocation(kLocationRight);
		if(axis && axis->IsVisible())
		{
			axisSize = ((CAxisImpl *)axis)->GetSize(hDC);
			pos.x += axisSize.cx;
		}
		
		axis = GetPlot()->GetAxisByLocation(kLocationBottom);
		if(axis && axis->IsVisible())
		{
			axisSize = ((CAxisImpl *)axis)->GetSize(hDC);
			pos.y += axisSize.cy;
		}
		
		break;
	case kCommentLeftIn:
		pos.x = plotRect.left;
		pos.y = (plotRect.top + plotRect.bottom)/2;
		break;
	case kCommentRightIn:
		pos.x = plotRect.right;
		pos.y = (plotRect.top + plotRect.bottom)/2;
		break;
	case kCommentBottomIn:
		pos.x = (plotRect.left + plotRect.right)/2;
		pos.y = plotRect.bottom;
		break;
	case kCommentTopIn:
		pos.x = (plotRect.left + plotRect.right)/2;
		pos.y = plotRect.top;
		break;
	case kCommentLeftTopIn:
	case kCommentTopLeftIn:
		pos.x = plotRect.left;
		pos.y = plotRect.top;
		break;
	case kCommentLeftBottomIn:
	case kCommentBottomLeftIn:
		pos.x = plotRect.left;
		pos.y = plotRect.bottom;
		break;
	case kCommentRightTopIn:
	case kCommentTopRightIn:
		pos.x = plotRect.right;
		pos.y = plotRect.top;
		break;
	case kCommentRightBottomIn:
	case kCommentBottomRightIn:
		pos.x = plotRect.right;
		pos.y = plotRect.bottom;
		break;
	case kCommentLeftHighIn:
		pos.x = plotRect.left;
		pos.y = (plotRect.bottom + 3*plotRect.top)/4;
		break;
	case kCommentLeftHigherIn:
		pos.x = plotRect.left;
		pos.y = (plotRect.bottom + 7*plotRect.top)/8;
		break;
	case kCommentLeftLowIn:
		pos.x = plotRect.left;
		pos.y = (3*plotRect.bottom + plotRect.top)/4;
		break;
	case kCommentLeftLowerIn:
		pos.x = plotRect.left;
		pos.y = (7*plotRect.bottom + plotRect.top)/8;
		break;
	case kCommentRightHighIn:
		pos.x = plotRect.right;
		pos.y = (plotRect.bottom + 3*plotRect.top)/4;
		break;
	case kCommentRightHigherIn:
		pos.x = plotRect.right;
		pos.y = (plotRect.bottom + 7*plotRect.top)/8;
		break;
	case kCommentRightLowIn:
		pos.x = plotRect.right;
		pos.y = (3*plotRect.bottom + plotRect.top)/4;
		break;
	case kCommentRightLowerIn:
		pos.x = plotRect.right;
		pos.y = (7*plotRect.bottom + plotRect.top)/8;
		break;
	case kCommentCenter:
		pos.x = (plotRect.left + plotRect.right)/2;
		pos.y = (plotRect.bottom + plotRect.top)/2;
		break;
	case kCommentCenterHigh:
		pos.x = (plotRect.left + plotRect.right)/2;
		pos.y = (plotRect.bottom + 3*plotRect.top)/4;
		break;
	case kCommentCenterHigher:
		pos.x = (plotRect.left + plotRect.right)/2;
		pos.y = (plotRect.bottom + 5*plotRect.top)/6;
		break;
	case kCommentCenterLow:
		pos.x = (plotRect.left + plotRect.right)/2;
		pos.y = (3*plotRect.bottom + plotRect.top)/4;
		break;
	case kCommentCenterLower:
		pos.x = (plotRect.left + plotRect.right)/2;
		pos.y = (5*plotRect.bottom + plotRect.top)/6;
		break;
	default:
		pos.x = 0;
		pos.y = 0;
	}
	return pos;
}

RECT	CCommentImpl::GetLastPlotRect()
{
	RECT last = {0, 0, 0, 0};
	if(m_pPlot)last = m_pPlot->GetLastPlotRect();
	return last;
}

COLORREF	CCommentImpl::GetTextColor()
{
	return m_bDragMode?GetPlot()->GetSelectColor():m_crBorderColor;
}
