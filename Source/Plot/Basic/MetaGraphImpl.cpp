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

#include "MyGdiPlus.h"
#include "MetaGraphImpl.h"

Declare_Namespace_CChart

void	MyDrawMetaGraph(HDC hDC, MetaGraph &meta, const RECT &plotRect, double *xRange, double *yRange, bool bXOppo, bool bYOppo)
{
	if(!meta.bVisible)return;

	Graphics graph(hDC);
	graph.SetSmoothingMode(SmoothingModeHighQuality);

	Color crLine(GetRValue(meta.crLineColor), GetGValue(meta.crLineColor), GetBValue(meta.crLineColor));
	Pen pen(crLine, (Gdiplus::REAL)meta.nLineWidth);
	pen.SetDashStyle((enum Gdiplus::DashStyle)meta.nLineStyle);

	double xscale, yscale;
	POINT pt1, pt2;
	RECT rect;
	POINT ct;

	SolidBrush brush(Color(meta.nFillAlpha, GetRValue(meta.crFillColor), GetGValue(meta.crFillColor), GetBValue(meta.crFillColor)));
	switch(meta.nCode)
	{
	case kMetaLine:
		pt1.x = GetPlotCord(meta.mtLine.x1, plotRect, xRange, bXOppo, true, -1.0);
		pt1.y = GetPlotCord(meta.mtLine.y1, plotRect, yRange, bYOppo, false, -1.0);
		if(!meta.mtLine.bInf)
		{
			pt2.x = GetPlotCord(meta.mtLine.x2, plotRect, xRange, bXOppo, true, -1.0);
			pt2.y = GetPlotCord(meta.mtLine.y2, plotRect, yRange, bYOppo, false, -1.0);
		}
		else
		{
			MetaGraphLineEndpoints(meta.mtLine.endAxis, pt1, pt2, plotRect); // [FIX FD1] factored (now unit-testable)
		}
		graph.DrawLine(&pen, (INT)pt1.x, (INT)pt1.y, (INT)pt2.x, (INT)pt2.y);
		break;
	case kMetaRect:
		rect.left = GetPlotCord(meta.mtRect.left, plotRect, xRange, bXOppo, true, -1.0);
		rect.top = GetPlotCord(meta.mtRect.top, plotRect, yRange, bYOppo, false, -1.0);
		rect.right = GetPlotCord(meta.mtRect.right, plotRect, xRange, bXOppo, true, -1.0);
		rect.bottom = GetPlotCord(meta.mtRect.bottom, plotRect, yRange, bYOppo, false, -1.0);
		NormalizeRect(rect);
		InflateRect(&rect, -meta.nLineWidth/2, -meta.nLineWidth/2);
		if(meta.bFill)graph.FillRectangle(&brush, (INT)rect.left, (INT)rect.top, (INT)Width(rect),(INT)Height(rect));
		graph.DrawRectangle(&pen, (INT)rect.left, (INT)rect.top, (INT)Width(rect),(INT)Height(rect));
		break;
	case kMetaEllipse:
		ct.x = GetPlotCord(meta.mtEllipse.ctx, plotRect, xRange, bXOppo, true, -1.0);
		ct.y = GetPlotCord(meta.mtEllipse.cty, plotRect, yRange, bYOppo, false, -1.0);
		xscale = Width(plotRect)/MyRange(xRange);
		yscale = Height(plotRect)/MyRange(yRange);
		double ra, rb;
		ra = meta.mtEllipse.a*xscale;
		rb = meta.mtEllipse.b*yscale;

		if(meta.bFill)graph.FillEllipse(&brush, ct.x-int(ra), ct.y-int(rb), int(2*ra), int(2*rb));
		graph.DrawEllipse(&pen, ct.x-int(ra), ct.y-int(rb), int(2*ra), int(2*rb));
		break;
	case kMetaCircle:
		ct.x = GetPlotCord(meta.mtCircle.ctx, plotRect, xRange, bXOppo, true, -1.0);
		ct.y = GetPlotCord(meta.mtCircle.cty, plotRect, yRange, bYOppo, false, -1.0);
		xscale = Width(plotRect)/MyRange(xRange);
		yscale = Height(plotRect)/MyRange(yRange);
		double radius;
		radius = meta.mtCircle.radius*(meta.mtCircle.xdir?xscale:yscale);
		if(meta.bFill)graph.FillEllipse(&brush, ct.x, ct.y, int(2*radius), int(2*radius));
		graph.DrawEllipse(&pen, ct.x-int(radius), ct.y-int(radius), int(2*radius), int(2*radius));
		break;
	}

/*	hPen = ::CreatePen(m_vGraphs[i].nLineStyle, m_vGraphs[i].nLineWidth, m_vGraphs[i].crLineColor);
	hOldPen = (HPEN)SelectObject(hDC, hPen);
	hBrush = ::CreateSolidBrush(m_vGraphs[i].crFillColor);
	hOldBrush = (HBRUSH)SelectObject(hDC, hBrush);
	switch(m_vGraphs[i].nCode)
	{
	case kMetaLine:

		POINT pt1, pt2;
		pt1.x = GetPlotCord(m_vGraphs[i].mtLine.x1, plotRect, xRange, pT->IsXOpposite(), true, -1.0);
		pt1.y = GetPlotCord(m_vGraphs[i].mtLine.y1, plotRect, yRange, pT->IsYOpposite(), false, -1.0);
		pt2.x = GetPlotCord(m_vGraphs[i].mtLine.x2, plotRect, xRange, pT->IsXOpposite(), true, -1.0);
		pt2.y = GetPlotCord(m_vGraphs[i].mtLine.y2, plotRect, yRange, pT->IsYOpposite(), false, -1.0);

		MoveToEx(hDC, pt1.x, pt1.y, NULL);
		LineTo(hDC, pt2.x, pt2.y);

		break;
	}
*/

}


// [FIX FD1] factored endpoint geometry (was inline inside MyDrawMetaGraph's bInf switch).
// Extracted so the case-3 vs case-4 distinction can be unit-tested without GDI+
// rendering, which does not paint reliably into headless/offscreen DCs. The `break;`
// terminating case 3 (the original S2 fallthrough fix) is preserved here.
void MetaGraphLineEndpoints(int endAxis, POINT &pt1, POINT &pt2, const RECT &plotRect)
{
	switch(endAxis)
	{
	case 0:
		pt2.x = plotRect.left;
		pt2.y = pt1.y;
		break;
	case 1:
		pt2.x = pt1.x;
		pt2.y = plotRect.bottom;
		break;
	case 2:
		pt2.x = plotRect.right;
		pt2.y = pt1.y;
		break;
	case 3:
		pt2.x = pt1.x;
		pt2.y = plotRect.top;
		break;
	case 4:
		pt2.y = pt1.y;
		pt2.x = plotRect.right;
		pt1.x = plotRect.left;
		break;
	case 5:
	default:
		pt2.x = pt1.x;
		pt2.y = plotRect.bottom;
		pt1.y = plotRect.top;
		break;
	}
}


Declare_Namespace_End