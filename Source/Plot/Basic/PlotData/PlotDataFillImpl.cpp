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

#include "../MyGdiPlus.h"
#include "PlotDataFillImpl.h"

Declare_Namespace_CChart

void	MyDrawFill(HDC hDC, HRGN hFillRgn, COLORREF color, int alpha)
{
//	HRGN hRgn = PathToRegion(hDC);
//	Region rgn(hRgn);
	Region rgn(hFillRgn);
	
	byte a, r, g, b;
	a = alpha;
	r = GetRValue(color);
	g = GetGValue(color);
	b = GetBValue(color);
	Color fillColor(a, r, g, b);
	SolidBrush brush(fillColor);
	
	Graphics graph(hDC);
	graph.FillRegion(&brush, &rgn);
	
//	DeleteObject(hRgn);
}

void	MyDrawFill(HDC hDC, COLORREF color, int alpha)
{
	HRGN hRgn = PathToRegion(hDC);
	MyDrawFill(hDC, hRgn, color, alpha);
	
	DeleteObject(hRgn);
}

void	MyDrawFillGradient(HDC hDC, const RECT &plotRect, HRGN hFillRgn, int nFillType, COLORREF color0, COLORREF color, int alpha)
{
	Region rgn(hFillRgn);
	
	byte a, r, g, b;
	a = alpha;

	r = GetRValue(color);
	g = GetGValue(color);
	b = GetBValue(color);
	Color fillColor(a, r, g, b);
	
	r = GetRValue(color0);
	g = GetGValue(color0);
	b = GetBValue(color0);
	Color fillColor0(a, r, g, b);

//	PointF pt1((float)barRect.left, (float)barRect.top);
//	PointF pt2((float)barRect.right, (float)barRect.bottom);
	PointF pt1, pt2;
	switch(nFillType)
	{
	case kDataFillFromTopAxis:
		pt1.X = (float)plotRect.left;
		pt1.Y = (float)plotRect.top;
		pt2.X = (float)plotRect.left;
		pt2.Y = (float)plotRect.bottom;
		break;
	case kDataFillFromLeftAxis:
		pt1.X = (float)plotRect.left;
		pt1.Y = (float)plotRect.top;
		pt2.X = (float)plotRect.right;
		pt2.Y = (float)plotRect.top;
		break;
	case kDataFillFromRightAxis:
		pt1.X = (float)plotRect.right;
		pt1.Y = (float)plotRect.top;
		pt2.X = (float)plotRect.left;
		pt2.Y = (float)plotRect.top;
		break;
	case kDataFillFromBottomAxis:
	default:
		pt1.X = (float)plotRect.left;
		pt1.Y = (float)plotRect.bottom;
		pt2.X = (float)plotRect.left;
		pt2.Y = (float)plotRect.top;
		break;
	}
	
	//SolidBrush brush(Color(GetRValue(m_crWholeCircleColor), GetGValue(m_crWholeCircleColor), GetBValue(m_crWholeCircleColor)));
	LinearGradientBrush brush(pt1, pt2, fillColor0, fillColor);
	
	Graphics graph(hDC);
	graph.FillRegion(&brush, &rgn);
}
void	MyDrawFillGradient(HDC hDC, const RECT &plotRect, int nFillType, COLORREF color0, COLORREF color, int alpha)
{
	HRGN hRgn = PathToRegion(hDC);
	MyDrawFillGradient(hDC, plotRect, hRgn, nFillType, color0, color, alpha);
	
	DeleteObject(hRgn);
}

Declare_Namespace_End
