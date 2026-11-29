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
#include "../PlotUtility.h"
#include "../MyConst.h"

#include "RenderActions.h"
#include "RenderBackend.h"	/* [FIX RB-3] */
#include "RenderBackendD3D11.h"	/* [FIX P2-2] */
#include "RenderBackendD3D11P3.h"	/* [FIX P3-1] */

#include <math.h>

using namespace NsCChart;

Declare_Namespace_CChart

/* [FIX RB-1] current backend. Set by CRenderBackendContext.
   [FIX RB-R3] thread-local: concurrent draws on separate threads never
   overwrite each other's dispatch state. File-static => zero ABI impact. */
static __declspec(thread) int g_nCurrentRenderBackend = kRenderBackendGDI;

int	RBGetCurrentBackend()
{
	return g_nCurrentRenderBackend;
}

void	RBSetCurrentBackend(int nBackend)
{
	if(nBackend < 0 || nBackend >= kRenderBackendCount)nBackend = kRenderBackendGDI;
	g_nCurrentRenderBackend = nBackend;
}

/* [FIX RB-3] P1 stubs. D3D11 has no drawing implementation yet: always
   return false so every call falls through to the original GDI code. */
bool	RBDrawFillRect(HDC hDC, const RECT &rect, COLORREF color)
{
	if(g_nCurrentRenderBackend != kRenderBackendD3D11)return false;
	return RBD3D11FillRect(hDC, rect, color);	/* [FIX P2-2] false -> GDI fallback */
}

bool	RBDrawLine(HDC hDC, POINT pt1, POINT pt2, int style, int width, COLORREF cr)
{
	if(g_nCurrentRenderBackend != kRenderBackendD3D11)return false;
	return RBD3D11DrawLine(hDC, pt1, pt2, style, width, cr);	/* [FIX P2-2] */
}

bool	RBDrawRectEdge(HDC hDC, const RECT &rect, COLORREF color, int nLineSize, int nLineStyle)
{
	if(g_nCurrentRenderBackend != kRenderBackendD3D11)return false;
	return RBD3D11DrawRectEdge(hDC, rect, color, nLineSize, nLineStyle);	/* [FIX P2-2] */
}

void	GradientLine( HDC hDC, POINT pt1, POINT pt2, int lineStyle, int lineSize, COLORREF cr1, COLORREF cr2, int alpha1, int alpha2)
{
	Point *points = new Point[2];
	Color *colors = new Color[2];

	Graphics graph(hDC);
	graph.SetSmoothingMode(SmoothingModeHighQuality);

	points[0].X = pt1.x;
	points[0].Y = pt1.y;
	points[1].X = pt2.x;
	points[1].Y = pt2.y;

	ARGB argb1 = Color::MakeARGB(alpha1, GetRValue(cr1), GetGValue(cr1), GetBValue(cr1));
	colors[0].SetValue(argb1);
	ARGB argb2 = Color::MakeARGB(alpha2, GetRValue(cr2), GetGValue(cr2), GetBValue(cr2));
	colors[1].SetValue(argb2);

	LinearGradientBrush lgBrush(points[0], points[1], colors[0], colors[1]);
	
	Pen Mypen(&lgBrush,(float)lineSize);
	Mypen.SetDashStyle((enum Gdiplus::DashStyle)lineStyle);
	graph.DrawLine(&Mypen, points[0], points[1]);

	delete []points;
	delete []colors;
}

void	GradientSides(HDC hDC, POINT pt1, POINT pt2, POINT pt3, POINT pt4, COLORREF crCt, COLORREF crS1, COLORREF crS2)
{
	Point pt[] = {Point(pt1.x, pt1.y), Point((pt1.x+pt2.x)/2, (pt1.y+pt2.y)/2), Point(pt2.x, pt2.y), Point(pt3.x, pt3.y), Point((pt3.x+pt4.x)/2, (pt3.y+pt4.y)/2), Point(pt4.x, pt4.y)};
	//PathGradientBrush *brush = new PathGradientBrush(pt, sizeof(pt)/sizeof(pt[0]));
	PathGradientBrush brush(pt, sizeof(pt)/sizeof(pt[0]));
	brush.SetCenterColor(Color(GetRValue(crCt), GetGValue(crCt), GetBValue(crCt)));
	Color crCent = Color(GetRValue(crCt), GetGValue(crCt), GetBValue(crCt));
	Color crSide1 = Color(GetRValue(crS1), GetGValue(crS1), GetBValue(crS1));
	Color crSide2 = Color(GetRValue(crS2), GetGValue(crS2), GetBValue(crS2));
	Color crRound[] = {crSide1, crCent, crSide2, crSide2, crCent, crSide1};
	int nCr=6;
	brush.SetSurroundColors(crRound, &nCr);
	
	Graphics graph(hDC);
	graph.FillPolygon(&brush, pt, 6);
}

void	GradientSides(HDC hDC, POINT point[6], COLORREF crCt, COLORREF crS1, COLORREF crS2)
{
	Point pt[] = {Point(point[0].x, point[0].y), Point(point[1].x, point[1].y), Point(point[2].x, point[2].y), Point(point[3].x, point[3].y), Point(point[4].x, point[4].y), Point(point[5].x, point[5].y)};
	//PathGradientBrush *brush = new PathGradientBrush(pt, sizeof(pt)/sizeof(pt[0]));
	PathGradientBrush brush(pt, sizeof(pt)/sizeof(pt[0]));
	brush.SetCenterPoint(Point( (point[1].x+point[4].x)/2, (point[1].y+point[4].y)/2 ));
	brush.SetCenterColor(Color(GetRValue(crCt), GetGValue(crCt), GetBValue(crCt)));
	Color crCent = Color(GetRValue(crCt), GetGValue(crCt), GetBValue(crCt));
	Color crSide1 = Color(GetRValue(crS1), GetGValue(crS1), GetBValue(crS1));
	Color crSide2 = Color(GetRValue(crS2), GetGValue(crS2), GetBValue(crS2));
	Color crRound[] = {crSide1, crCent, crSide2, crSide2, crCent, crSide1};
	int nCr=6;
	brush.SetSurroundColors(crRound, &nCr);
	
	Graphics graph(hDC);
	graph.FillPolygon(&brush, pt, 6);
}

//也可以用LinearGradientBrush实现，要用SetBlendTriangularShape
void	GradientRect( HDC hDC, const RECT &rect, int type, COLORREF cr1, COLORREF cr2)
{
	if(g_nCurrentRenderBackend == kRenderBackendD3D11 &&
		RBD3D11P3GradientRect(hDC, rect, type, cr1, cr2))return;	/* [FIX P3-1] */
	TRIVERTEX			vert[4];
	GRADIENT_RECT		gRect;
	GRADIENT_TRIANGLE	gTri[2];
	UINT r,g,b;
	DWORD dwMode;

	switch(type)
	{
	case kGradientL2R:
	case kGradientT2B:
		r=GetRValue(cr1);
		g=GetGValue(cr1);
		b=GetBValue(cr1);

		vert [0] .x      = rect.left;
		vert [0] .y      = rect.top;
		vert [0] .Red    = r*256;
		vert [0] .Green  = g*256;
		vert [0] .Blue   = b*256;
		vert [0] .Alpha  = 0x0000;
		
		r=GetRValue(cr2);
		g=GetGValue(cr2);
		b=GetBValue(cr2);

		vert [1] .x      = rect.right;
		vert [1] .y      = rect.bottom;
		vert [1] .Red    = r*256;
		vert [1] .Green  = g*256;
		vert [1] .Blue   = b*256;
		vert [1] .Alpha  = 0x0000;

		gRect.UpperLeft  = 0;
		gRect.LowerRight = 1;

		
		if(type == kGradientL2R)
		{
			dwMode=GRADIENT_FILL_RECT_H;
		}
		else
		{
			dwMode=GRADIENT_FILL_RECT_V;
		}
		GradientFill(hDC, vert, 4, &gRect, 1, dwMode);
		return;
	case kGradientLT2RB:
		r=GetRValue(cr1);
		g=GetGValue(cr1);
		b=GetBValue(cr1);
		
		vert [0] .x      = rect.left;
		vert [0] .y      = rect.top;
		vert [0] .Red    = r*256;
		vert [0] .Green  = g*256;
		vert [0] .Blue   = b*256;
		vert [0] .Alpha  = 0x0000;

		r=( GetRValue(cr1)+GetRValue(cr2) )/2;
		g=( GetGValue(cr1)+GetGValue(cr2) )/2;
		b=( GetBValue(cr1)+GetBValue(cr2) )/2;
		
		vert [1] .x      = rect.right;
		vert [1] .y      = rect.top;
		vert [1] .Red    = r*256;
		vert [1] .Green  = g*256;
		vert [1] .Blue   = b*256;
		vert [1] .Alpha  = 0x0000;

		vert [2] .x      = rect.left;
		vert [2] .y      = rect.bottom;
		vert [2] .Red    = r*256;
		vert [2] .Green  = g*256;
		vert [2] .Blue   = b*256;
		vert [2] .Alpha  = 0x0000;

		r=GetRValue(cr2);
		g=GetGValue(cr2);
		b=GetBValue(cr2);

		vert [3] .x      = rect.right;
		vert [3] .y      = rect.bottom;
		vert [3] .Red    = r*256;
		vert [3] .Green  = g*256;
		vert [3] .Blue   = b*256;
		vert [3] .Alpha  = 0x0000;

		gTri[0].Vertex1 = 0;
		gTri[0].Vertex2 = 1;
		gTri[0].Vertex3 = 2;

		gTri[1].Vertex1 = 3;
		gTri[1].Vertex2 = 1;
		gTri[1].Vertex3 = 2;
		
		
		dwMode=GRADIENT_FILL_TRIANGLE;
		
		GradientFill(hDC, vert, 4, &gTri, 2, dwMode);
		return;

	case kGradientLB2RT:
		r=GetRValue(cr1);
		g=GetGValue(cr1);
		b=GetBValue(cr1);
		
		vert [0] .x      = rect.left;
		vert [0] .y      = rect.bottom;
		vert [0] .Red    = r*256;
		vert [0] .Green  = g*256;
		vert [0] .Blue   = b*256;
		vert [0] .Alpha  = 0x0000;
		
		r=( GetRValue(cr1)+GetRValue(cr2) )/2;
		g=( GetGValue(cr1)+GetGValue(cr2) )/2;
		b=( GetBValue(cr1)+GetBValue(cr2) )/2;
		
		vert [1] .x      = rect.right;
		vert [1] .y      = rect.bottom;
		vert [1] .Red    = r*256;
		vert [1] .Green  = g*256;
		vert [1] .Blue   = b*256;
		vert [1] .Alpha  = 0x0000;
		
		vert [2] .x      = rect.left;
		vert [2] .y      = rect.top;
		vert [2] .Red    = r*256;
		vert [2] .Green  = g*256;
		vert [2] .Blue   = b*256;
		vert [2] .Alpha  = 0x0000;

		r=GetRValue(cr2);
		g=GetGValue(cr2);
		b=GetBValue(cr2);
		
		vert [3] .x      = rect.right;
		vert [3] .y      = rect.top;
		vert [3] .Red    = r*256;
		vert [3] .Green  = g*256;
		vert [3] .Blue   = b*256;
		vert [3] .Alpha  = 0x0000;

		gTri[0].Vertex1 = 0;
		gTri[0].Vertex2 = 1;
		gTri[0].Vertex3 = 2;
		
		gTri[1].Vertex1 = 3;
		gTri[1].Vertex2 = 1;
		gTri[1].Vertex3 = 2;
		
		dwMode=GRADIENT_FILL_TRIANGLE;
		
		GradientFill(hDC, vert, 4, &gTri, 2, dwMode);
		return;

	case kGradientCt2Bd:
		if(true)
		{
			Point pt[] = {Point(rect.left, rect.bottom), Point(rect.right, rect.bottom), Point(rect.right, rect.top), Point(rect.left, rect.top)};
			PathGradientBrush *brush = new PathGradientBrush(pt, sizeof(pt)/sizeof(pt[0]));
			brush->SetCenterColor(Color(GetRValue(cr1), GetGValue(cr1), GetBValue(cr1)));
			Color crBd = Color(GetRValue(cr2), GetGValue(cr2), GetBValue(cr2));
			int nCr=1;
			brush->SetSurroundColors(&crBd, &nCr);

			Graphics graph(hDC);
			graph.FillRectangle(brush, rect.left, rect.top, rect.right-rect.left, rect.bottom-rect.top);
			delete brush;   // FIX: was leaked every call (held a GDI+ brush -> GDI handle)
		}
		return;
	case kGradientHCt2Bd:
		POINT pt[4];
		pt[0].x = rect.left;
		pt[0].y = rect.top;
		
		pt[1].x = rect.left;
		pt[1].y = rect.bottom;
		
		pt[2].x = rect.right;
		pt[2].y = rect.bottom;
		
		pt[3].x = rect.right;
		pt[3].y = rect.top;
		GradientSides(hDC, pt[0], pt[1], pt[2], pt[3], cr1, cr2, cr2);
		return;
	case kGradientVCt2Bd:
		//POINT pt[4];
		pt[0].x = rect.left;
		pt[0].y = rect.top;
		
		pt[3].x = rect.left;
		pt[3].y = rect.bottom;
		
		pt[2].x = rect.right;
		pt[2].y = rect.bottom;
		
		pt[1].x = rect.right;
		pt[1].y = rect.top;
		GradientSides(hDC, pt[0], pt[1], pt[2], pt[3], cr1, cr2, cr2);
		return;
	case kGradientRadial:
		{
			int ctx = (rect.left+rect.right)/2;
			int cty = (rect.top+rect.bottom)/2;
			int wid	= rect.right - rect.left;
			int	hei	= rect.bottom - rect.top;
			double sqrt2 = sqrt(2.0);

			int x0 = int(ctx - wid*sqrt2/2.0);
			int y0 = int(cty - hei*sqrt2/2.0);

			GraphicsPath *path = new GraphicsPath;
			path->AddEllipse(x0, y0, int(wid*sqrt2), int(hei*sqrt2));

			PathGradientBrush *brush = new PathGradientBrush(path);
			
			brush->SetCenterColor(Color(GetRValue(cr1), GetGValue(cr1), GetBValue(cr1)));
			Color crBd = Color(GetRValue(cr2), GetGValue(cr2), GetBValue(cr2));
			int nCr=1;
			brush->SetSurroundColors(&crBd, &nCr);


			Graphics graph(hDC);

			Point polyPoints[] = {Point(rect.left, rect.top), Point(rect.right, rect.top), 
				Point(rect.right, rect.bottom), Point(rect.left, rect.bottom)};
			GraphicsPath clippath;
			clippath.AddPolygon(polyPoints, 4);
			// Construct a region based on the path.
			Region region(&clippath);
			// Set the clipping region of the Graphics object.
			graph.SetClip(&region);
			
			graph.FillEllipse(brush, x0, y0, int(wid*sqrt2), int(hei*sqrt2));
			delete brush;   // FIX: was leaked every call (held a GDI+ brush -> GDI handle)
			delete path;    // FIX: was leaked every call
		}
		return;
	}
}

void		GradientRect( HDC hDC, const RECT &rect, bool bHoriz, COLORREF *pCr, long *pCord, int nCord)
{
	if(!pCr || !pCord)return;
	if(nCord < 0)return;	// [FIX FE8] contract: pCr must hold nCord+2 colors (confirmed by sole WfPlot caller); guard degenerate nCord
	int i;
	for(i=0; i<nCord-1; ++i)
	{
		if(bHoriz)
		{
			if(pCord[i]>pCord[i+1])return;
		}
		else
		{
			if(pCord[i]<pCord[i+1])return;
		}
	}
	if(bHoriz)
	{
		if(pCord[0]<rect.left)return;
		if(pCord[nCord-1]>rect.right)return;
	}
	else
	{
		if(pCord[0]>rect.bottom)return;
		if(pCord[nCord-1]<rect.top)return;
	}

	LinearGradientBrush *linGrBrush;
	if(bHoriz)
	{
		linGrBrush = new LinearGradientBrush(Point(rect.left, rect.top), Point(rect.right, rect.top), Color(255, GetRValue(pCr[0]), GetGValue(pCr[0]), GetBValue(pCr[0])), Color(255, GetRValue(pCr[nCord+1]), GetGValue(pCr[nCord+1]), GetBValue(pCr[nCord+1])));
	}
	else
	{
		linGrBrush = new LinearGradientBrush(Point(rect.left, rect.bottom), Point(rect.left, rect.top), Color(255, GetRValue(pCr[0]), GetGValue(pCr[0]), GetBValue(pCr[0])), Color(255, GetRValue(pCr[nCord+1]), GetGValue(pCr[nCord+1]), GetBValue(pCr[nCord+1])));
	}
	Color *colors = new Color[nCord+2];
	for(i=0; i<nCord+2; ++i)
	{
		colors[i] = Color(255, GetRValue(pCr[i]), GetGValue(pCr[i]), GetBValue(pCr[i]));
	}
	float *ratio = new float[nCord+2];
	ratio[0] = 0.0f;
	ratio[nCord+1] = 1.0f;
	for(i=1; i<nCord+1; ++i)
	{
		if(bHoriz)
		{
			ratio[i] = (pCord[i-1] - rect.left)/(float)Width(rect);
		}
		else
		{
			ratio[i] = (rect.bottom - pCord[i-1])/(float)Height(rect);
		}
	}
	linGrBrush->SetInterpolationColors(colors, ratio, nCord+2);

	Graphics graphics(hDC);
	graphics.FillRectangle(linGrBrush, rect.left, rect.top, Width(rect), Height(rect)); 

	delete linGrBrush;
	delete[] colors;   // FIX: was leaked every call
	delete[] ratio;    // FIX: was leaked every call
}

void		GradientEllipse(HDC hDC, const RECT &rect, COLORREF cr1, COLORREF cr2)
{
	Graphics graph(hDC);
	graph.SetSmoothingMode(SmoothingModeHighQuality);		
	float ctx = (float)GetCenterX(rect);
	float cty = (float)GetCenterY(rect);
	
	Color cr[2];
	cr[0].SetFromCOLORREF(cr1);
	cr[1].SetFromCOLORREF(cr2);
	
	REAL seg[2];
	seg[0] = 0.0f;
	seg[1] = 1.0f;
	
	GraphicsPath gp;
	gp.AddEllipse(rect.left, rect.top, Width(rect), Height(rect));
	
	PathGradientBrush brush(&gp);
	PointF ctr(ctx, cty);
	brush.SetCenterPoint(ctr);
	brush.SetCenterColor(cr[0]);
	brush.SetInterpolationColors(cr, seg, 2);
		
	graph.FillEllipse(&brush, rect.left, rect.top, Width(rect), Height(rect));
}

// void		MyGetTextExtentPoint(HDC hDC, const LOGFONT *logFont, tstring str, UINT uFormat, LPSIZE lpSize)
// {
// 	HFONT hFont, hOldFont;
// 	if(logFont!=0)
// 	{
// 		hFont = CreateFontIndirect(logFont);
// 	}
// 	else
// 	{
// 		LOGFONT lf = { 0 };
// 		::GetObject(::GetStockObject(DEFAULT_GUI_FONT), sizeof(LOGFONT), &lf);
// 		hFont = CreateFontIndirect(&lf);
// 	}
// 	hOldFont = (HFONT)SelectObject(hDC, hFont);
// 
// 	RECT rect = {0, 0, 0, 0};
// 	DrawText(hDC, str.c_str(), (int)str.length(), &rect, uFormat | DT_CALCRECT);
// 	lpSize->cx = rect.right - rect.left;
// 	lpSize->cy = rect.bottom - rect.top;
// 
// 	SelectObject(hDC, hOldFont);
// 	DeleteObject(hFont);
// }

void		EraseRectGap(HDC hDC, const RECT &outerRect, const RECT &innerRect, COLORREF color)
{
	RECT tempRect;
	// Left top
	SetRect(&tempRect, outerRect.left, outerRect.top, innerRect.left, innerRect.top);
	InflateRect(&tempRect, 1, 1);
	FillRct(hDC, tempRect, color);
	// Top
	SetRect(&tempRect, innerRect.left, outerRect.top, innerRect.right, innerRect.top);
	InflateRect(&tempRect, 1, 1);
	FillRct(hDC, tempRect, color);
	// Left right
	SetRect(&tempRect, innerRect.right, outerRect.top, outerRect.right, innerRect.top);
	InflateRect(&tempRect, 1, 1);
	FillRct(hDC, tempRect, color);
	// Left
	SetRect(&tempRect, outerRect.left, innerRect.top, innerRect.left, innerRect.bottom);
	InflateRect(&tempRect, 1, 1);
	FillRct(hDC, tempRect, color);
	// Right
	SetRect(&tempRect, innerRect.right, innerRect.top, outerRect.right, innerRect.bottom);
	InflateRect(&tempRect, 1, 1);
	FillRct(hDC, tempRect, color);
	// bottom top
	SetRect(&tempRect, outerRect.left, innerRect.bottom, innerRect.left, outerRect.bottom);
	InflateRect(&tempRect, 1, 1);
	FillRct(hDC, tempRect, color);
	// bottom
	SetRect(&tempRect, innerRect.left, innerRect.bottom, innerRect.right, outerRect.bottom);
	InflateRect(&tempRect, 1, 1);
	FillRct(hDC, tempRect, color);
	// bottom right
	SetRect(&tempRect, innerRect.right, innerRect.bottom, outerRect.right, outerRect.bottom);
	InflateRect(&tempRect, 1, 1);
	FillRct(hDC, tempRect, color);
}

void		EraseEllipse( HDC hDC, const RECT &rect, COLORREF color)
{
	if(g_nCurrentRenderBackend == kRenderBackendD3D11 &&
		RBD3D11P3FillEllipseRect(hDC, rect, color))return;	/* [DX-FULLSWAP-P1] */
	HBRUSH hBrush, hOldBrush;
	hBrush = CreateSolidBrush(color);
	hOldBrush = (HBRUSH)SelectObject(hDC, hBrush);
	
	HPEN hPen, hOldPen;
	hPen = (HPEN)GetStockObject(NULL_PEN);
	hOldPen = (HPEN)SelectObject(hDC, hPen);
	
	Ellipse(hDC, rect.left, rect.top, rect.right, rect.bottom);
	
	SelectObject(hDC, hOldPen);
	DeleteObject(hPen);
	SelectObject(hDC, hOldBrush);
	DeleteObject(hBrush);
}

void		FillRct(HDC hDC, const RECT &rect, COLORREF color)
{
	if(RBDrawFillRect(hDC, rect, color))return;	/* [FIX RB-3] */
	
	HBRUSH hBrush = CreateSolidBrush(color);
	
	FillRect(hDC, &rect, hBrush);
	
	DeleteObject(hBrush);
}

bool FillPolygonSolid(HDC hDC, const POINT *pts, int nCount, HBRUSH hBrush)	/* [DX-FULLSWAP-P4J-impl] */
{
	if(!pts || nCount < 3 || !hBrush)return false;
	if(RBGetCurrentBackend() != kRenderBackendD3D11)return false;

	/* Only a solid brush has a single fill colour; anything else keeps GDI. */
	LOGBRUSH lb;
	if(GetObject(hBrush, sizeof(lb), &lb) != sizeof(lb) || lb.lbStyle != BS_SOLID)return false;

	HRGN hRgn = CreatePolygonRgn(pts, nCount, ALTERNATE);
	if(!hRgn)return false;

	DWORD cb = GetRegionData(hRgn, 0, NULL);
	if(cb < sizeof(RGNDATA)){DeleteObject(hRgn); return false;}

	BYTE *pBuf = new BYTE[cb];
	if(!pBuf){DeleteObject(hRgn); return false;}
	DWORD got = GetRegionData(hRgn, cb, (LPRGNDATA)pBuf);
	DeleteObject(hRgn);
	if(got != cb){delete [] pBuf; return false;}

	LPRGNDATA pData = (LPRGNDATA)pBuf;
	const RECT *spans = (const RECT *)pData->Buffer;
	bool ok = pData->rdh.nCount > 0;
	for(DWORD i = 0; ok && i < pData->rdh.nCount; ++i)
	{
		/* RBDrawFillRect already rejects non-D3D11 backends and reports
		   failure; a partial fill is harmless because the caller repaints
		   the whole region with the identical solid colour. */
		if(!RBDrawFillRect(hDC, spans[i], lb.lbColor))ok = false;
	}
	delete [] pBuf;
	return ok;
}

bool FillPolygonBrush(HDC hDC, HRGN hRgn, HBRUSH hBrush)	/* [DX-P5A-impl] */
{
	if(!hDC || !hRgn || !hBrush)return false;
	if(RBGetCurrentBackend() != kRenderBackendD3D11)return false;
	if(GetROP2(hDC)  !=  R2_COPYPEN)return false;	/* [DX-P5A-rop2-double] */
	LOGBRUSH lb = {};
	if(GetObject(hBrush, sizeof(lb), &lb) != (int)sizeof(lb))return false;
	if(lb.lbStyle != BS_HATCHED && lb.lbStyle != BS_PATTERN)return false;
	return RBD3D11P3FillRegionBrush(hDC, hRgn, hBrush);
}

bool FillCurrentPathBrush(HDC hDC, HBRUSH hBrush)	/* [DX-P5A-impl] */
{
	if(!hDC || !hBrush || RBGetCurrentBackend() != kRenderBackendD3D11)return false;
	HRGN hRgn = PathToRegion(hDC);
	if(!hRgn)return false;
	bool ok = FillPolygonBrush(hDC, hRgn, hBrush);
	DeleteObject(hRgn);
	return ok;
}

bool StretchBitmapHalftone(HDC hDC, int x, int y, int w, int h,
                           HBITMAP hbm, int sw, int sh)	/* [DX-P5B-impl] */
{
	if(!hDC || !hbm || !w || !h || sw <= 0 || sh <= 0)return false;
	if(RBGetCurrentBackend() != kRenderBackendD3D11)return false;
	if(GetROP2(hDC)  !=  R2_COPYPEN)return false;	/* [DX-P5B-rop2-double] */
	if(GetStretchBltMode(hDC) != HALFTONE)return false;
	return RBD3D11P3StretchBitmapHalftone(hDC, x, y, w, h, hbm, sw, sh);
}

bool DrawRectBrushGuarded(HDC hDC, const RECT &rect)	/* [DX-P5A-rect-impl] */
{
	if(!hDC || RBGetCurrentBackend() != kRenderBackendD3D11)return false;
	if(GetROP2(hDC)  !=  R2_COPYPEN)return false;	/* [DX-P5A-rect-rop2-double] */
	HPEN hp = (HPEN)GetCurrentObject(hDC, OBJ_PEN);
	HBRUSH hb = (HBRUSH)GetCurrentObject(hDC, OBJ_BRUSH);
	if(!hp || !hb)return false;
	LOGPEN lp; LOGBRUSH lb;
	if(GetObject(hp, sizeof(lp), &lp) != (int)sizeof(lp))return false;
	if(GetObject(hb, sizeof(lb), &lb) != (int)sizeof(lb))return false;
	if(lb.lbStyle != BS_HATCHED && lb.lbStyle != BS_PATTERN)return false;
	bool nullPen = (lp.lopnStyle == PS_NULL);
	if(!nullPen && (lp.lopnStyle != PS_SOLID || lp.lopnWidth.x!=1))return false;
	/* Rectangle reserves its last column/row for the pen; fill [l,r)x[t,b). */
	RECT fr = {rect.left, rect.top, rect.right - 1, rect.bottom - 1};
	HRGN rgn = CreateRectRgn(fr.left, fr.top, fr.right, fr.bottom);
	if(!rgn)return false;
	bool ok = FillPolygonBrush(hDC, rgn, hb);
	DeleteObject(rgn);
	if(!ok)return false;
	if(nullPen)return true;
	return RBDrawRectEdge(hDC, rect, lp.lopnColor, 1, PS_SOLID);
}

bool DrawRectEdgeGuarded(HDC hDC, const RECT &rect)	/* [DX-FULLSWAP-P4K-impl] */
{
	if(RBGetCurrentBackend() != kRenderBackendD3D11)return false;
	/* ROP2 must be the default copy pen; NOT/XOR pens are kept on GDI. */
	if(GetROP2(hDC) != R2_COPYPEN)return false;
	HPEN hp = (HPEN)GetCurrentObject(hDC, OBJ_PEN);
	HBRUSH hb = (HBRUSH)GetCurrentObject(hDC, OBJ_BRUSH);
	if(!hp || !hb)return false;
	LOGPEN lp;
	if(GetObject(hp, sizeof(lp), &lp) != (int)sizeof(lp))return false;
	LOGBRUSH lb;
	if(GetObject(hb, sizeof(lb), &lb) != (int)sizeof(lb))return false;
	/* Only NULL_BRUSH + solid 1px pen is pixel-identical to GDI Rectangle. */
	if(lb.lbStyle != BS_NULL || lp.lopnStyle != PS_SOLID || lp.lopnWidth.x != 1)return false;
	return RBDrawRectEdge(hDC, rect, lp.lopnColor, 1, PS_SOLID);
}

bool DrawRectMixedGuarded(HDC hDC, const RECT &rect)	/* [DX-FULLSWAP-P4L-impl] */
{
	if(RBGetCurrentBackend() != kRenderBackendD3D11)return false;
	if(GetROP2(hDC) != R2_COPYPEN)return false;
	HPEN hp = (HPEN)GetCurrentObject(hDC, OBJ_PEN);
	HBRUSH hb = (HBRUSH)GetCurrentObject(hDC, OBJ_BRUSH);
	if(!hp || !hb)return false;
	LOGPEN lp;
	if(GetObject(hp, sizeof(lp), &lp) != (int)sizeof(lp))return false;
	LOGBRUSH lb;
	if(GetObject(hb, sizeof(lb), &lb) != (int)sizeof(lb))return false;
	/* Only BS_SOLID + PS_SOLID + width 1 is pixel-identical to GDI Rectangle.
	   BS_NULL / hatched brush, wide or dashed pens stay on native GDI. */
	if(lb.lbStyle != BS_SOLID || lp.lopnStyle != PS_SOLID || lp.lopnWidth.x != 1)return false;
	FillRct(hDC, rect, lb.lbColor);	/* brush colour comes from the live brush */
	return RBDrawRectEdge(hDC, rect, lp.lopnColor, 1, PS_SOLID);
}

bool DrawRectFillGuarded(HDC hDC, const RECT &rect)	/* [DX-FULLSWAP-P4M-impl] */
{
	if(RBGetCurrentBackend() != kRenderBackendD3D11)return false;
	if(GetROP2(hDC)!=R2_COPYPEN)return false;	/* [DX-FULLSWAP-P4M-rop2-nospace] */
	HPEN hp = (HPEN)GetCurrentObject(hDC, OBJ_PEN);
	HBRUSH hb = (HBRUSH)GetCurrentObject(hDC, OBJ_BRUSH);
	if(!hp || !hb)return false;
	LOGPEN lp;
	if(GetObject(hp, sizeof(lp), &lp) != (int)sizeof(lp))return false;
	LOGBRUSH lb;
	if(GetObject(hb, sizeof(lb), &lb) != (int)sizeof(lb))return false;
	/* NULL_PEN + solid brush only. Rectangle(NULL_PEN) reserves its last
	   column/row for the pen, so shrink by one for FillRct's [l,r)x[t,b). */
	if(lp.lopnStyle != PS_NULL || lb.lbStyle != BS_SOLID)return false;
	RECT fr = {rect.left, rect.top, rect.right-1, rect.bottom-1};
	FillRct(hDC, fr, lb.lbColor);
	return true;
}

void		DrawPixel(HDC hDC, int x, int y, COLORREF color)	/* [DX-FULLSWAP-P4D-impl] */
{
	RECT rect;
	rect.left = x; rect.top = y; rect.right = x + 1; rect.bottom = y + 1;
	if(RBDrawFillRect(hDC, rect, color))return;
	SetPixel(hDC, x, y, color);
}

void		DrawRectEdge(HDC hDC, const RECT &rect, COLORREF color, int nLineSize, int nLineStyle)
{
	if(RBDrawRectEdge(hDC, rect, color, nLineSize, nLineStyle))return;	/* [FIX RB-3] */
	HPEN hOldPen, hPen = CreatePen(nLineStyle, nLineSize, color);
	HBRUSH hOldBrush, hBrush = (HBRUSH)GetStockObject(NULL_BRUSH);

	hOldPen = (HPEN)SelectObject(hDC, hPen);
	hOldBrush = (HBRUSH)SelectObject(hDC, hBrush);

	if(!DrawRectFullGuarded(hDC, rect.left, rect.top, rect.right, rect.bottom)) Rectangle(hDC, rect.left, rect.top, rect.right, rect.bottom) /* [DX-P6D-rect] */;

	SelectObject(hDC, hOldPen);
	DeleteObject(hPen);
	SelectObject(hDC, hOldBrush);
}


RECT	GetTextRectAroundEllipse(HDC hDC, const RECT &ellipseRect, RECT *outerRect, double tht, double scalex, double scaley, tstring str, LOGFONT &logFont, int innerGap/* = 4*/, bool outer/* = true*/)
{
	RECT textRect = {0, 0, 0, 0};
	
	SIZE tmSize;
	int cx, cy;
	MyGetTextExtentPoint(hDC, &logFont, str, DT_LEFT, &tmSize);
	cx = tmSize.cx;
	cy = tmSize.cy;
	
	float ctX, ctY;
	ctX = GetCenterX(ellipseRect);
	ctY = GetCenterY(ellipseRect);
	float a, b;
	a = (float)Width(ellipseRect)/2.0f;
	b = (float)Height(ellipseRect)/2.0f;
	
	int x0, y0;
	x0 = int(ctX + a * cos(tht) * scalex);
	y0 = int(ctY - b * sin(tht) * scaley);

	int delta;
	
	textRect.left = x0;
	textRect.top = y0;
	textRect.right = x0 + cx;
	textRect.bottom = y0 + cy;
	
	double rng = tht/3.14159265358979323846264336328*2.0;
	double rmd = rng - 4 * (floor(rng/4.0));
	
	double precise = 0.05;

	double x, y, dx, dy;
	x = fabs(a * cos(tht) * scalex);
	y = fabs(b * sin(tht) * scaley);
	if(outer)
	{
		if(fabs(rmd) < precise)
		{
			dx = -innerGap;
			dy = cy/2.0;
		}
		else if(fabs(rmd - 1.0) < precise)
		{
			dx = cx/2.0;
			dy = (cy+innerGap);
		}
		else if(fabs(rmd - 2.0) < precise)
		{
			dx = (cx+innerGap);
			dy = cy/2.0;
		}
		else if(fabs(rmd - 3.0) < precise)
		{
			dx = cx/2.0;
			dy = -innerGap;
		}
		else if( rmd > 0.0 && rmd < 1.0 )
		{
			dx = ( (a - x)*cx/2.0 + (x - 0)*(-innerGap) )/a;
			dy = ( (y - 0)*(cy+innerGap) + (b - y)*cy/2.0 )/b;
		}
		else if( rmd > 1.0 && rmd < 2.0)
		{
			dx = ( (x - 0)*(cx+innerGap) + (a - x)*cx/2.0 )/a;
			dy = ( (b - y)*cy/2.0 + (y - 0)*(cy+innerGap) )/b;
		}
		else if( rmd > 2.0 && rmd < 3.0)
		{
			dx = ( (a - x)*cx/2.0 + (x - 0)*(cx+innerGap))/a;
			dy = ( (y - 0)*(-innerGap) + (b - y)*cy/2.0 )/b;
		}
		else if( rmd > 3.0 && rmd < 4.0)
		{
			dx = ( (x - 0)*(-innerGap) + (a - x)*cx/2.0 )/a;
			dy = ( (b - y)*cy/2.0 + (y - 0)*(-innerGap) )/b;
		}
		textRect.left -= (long)dx;
		textRect.right -= (long)dx;
		textRect.top -= (long)dy;
		textRect.bottom -= (long)dy;
		
		if(outerRect)
		{
			if(textRect.left < outerRect->left)
			{
				delta = outerRect->left - textRect.left;
				textRect.left += delta;
				textRect.right += delta;
			}
			if(textRect.right > outerRect->right)
			{
				delta = textRect.right - outerRect->right;
				textRect.left -= delta;
				textRect.right -= delta;
			}
			if(textRect.top < outerRect->top)
			{
				delta = outerRect->top - textRect.top;
				textRect.bottom += delta;
				textRect.top += delta;
			}
			if(textRect.bottom > outerRect->bottom)
			{
				delta = textRect.bottom - outerRect->bottom;
				textRect.bottom -= delta;
				textRect.top -= delta;
			}
		}
	}
	else
	{
		if(fabs(rmd) < precise)
		{
			dx = (cx+innerGap);
			dy = cy/2.0;
		}
		else if(fabs(rmd - 1.0) < precise)
		{
			dx = cx/2.0;
			dy = -innerGap;
		}
		else if(fabs(rmd - 2.0) < precise)
		{
			dx = - innerGap;
			dy = cy/2.0;
		}
		else if(fabs(rmd - 3.0) < precise)
		{
			dx = cx/2.0;
			dy = (cy+innerGap);
		}
		else if( rmd > 0.0 && rmd < 1.0 )
		{
			dx = ( (a - x)*cx/2.0 + (x - 0)*(cx + innerGap) )/a;
			dy = ( (y - 0)*(-innerGap) + (b - y)*cy/2.0 )/b;
		}
		else if( rmd > 1.0 && rmd < 2.0)
		{
			dx = ( (x - 0)*(-innerGap) + (a - x)*cx/2.0 )/a;
			dy = ( (b - y)*cy/2.0 + (y - 0)*(-innerGap) )/b;
		}
		else if( rmd > 2.0 && rmd < 3.0)
		{
			dx = ( (a - x)*cx/2.0 + (x - 0)*(-innerGap) )/a;
			dy = ( (y - 0)*(cy+innerGap)+ (b - y)*cy/2.0 )/b;
		}
		else if( rmd > 3.0 && rmd < 4.0)
		{
			dx = ( (x - 0)*(cx+innerGap) + (a - x)*cx/2.0 )/a;
			dy = ( (b - y)*cy/2.0 + (y - 0)*(cy+innerGap) )/b;
		}

		textRect.left -= (long)dx;
		textRect.right -= (long)dx;
		textRect.top -= (long)dy;
		textRect.bottom -= (long)dy;
	}	
	return textRect;
}

void	DrawCircleEdge(HDC hDC, double ctx, double cty, double radius, bool toInner, double thick, double angle1, COLORREF cr1, COLORREF cr2)
{
	Graphics graph(hDC);	
	graph.SetSmoothingMode(SmoothingModeAntiAlias);//SmoothingModeHighQuality);

	Color color1(GetRValue(cr1), GetGValue(cr1), GetBValue(cr1));
	Color color2(GetRValue(cr2), GetGValue(cr2), GetBValue(cr2));

	if(!toInner)radius += thick;

	double myPi = 3.14159265358979323846264338328;
	PointF pt1(float(ctx + radius*cos(angle1*myPi/180.0)), float(cty - radius*sin(angle1*myPi/180.0)));
	PointF pt2(float(ctx - radius*cos(angle1*myPi/180.0)), float(cty + radius*sin(angle1*myPi/180.0)));

	LinearGradientBrush brush(pt1, pt2, color1, color2);
	
	Pen pen(&brush, (float)thick);
	pen.SetAlignment(PenAlignmentInset);
	graph.DrawEllipse(&pen, float(ctx - radius), float(cty - radius), float(2.0 * radius), float(2.0 * radius));
}

void	DrawArrowInCircle(HDC hDC, POINT point, int nRadius, double angle, COLORREF fillColor, COLORREF arrowColor)
{
	Graphics g(hDC);

	Color crf(255, GetRValue(fillColor), GetGValue(fillColor), GetBValue(fillColor));
	SolidBrush brush(crf) ;

	g.FillEllipse(&brush, point.x-nRadius, point.y-nRadius, 2*nRadius, 2*nRadius);
	
	g.SetSmoothingMode(SmoothingModeHighQuality);
	Color cra(255, GetRValue(arrowColor), GetGValue(arrowColor), GetBValue(arrowColor));
	Pen pen(cra, (Gdiplus::REAL)nRadius/3);
	//pen.SetEndCap(LineCapArrowAnchor);   //{终点线帽，这里是圆形锚头帽}
	AdjustableArrowCap cap(4, 3, true);
	pen.SetCustomEndCap(&cap);

	double ang = angle*myDeg;
	
	g.DrawLine(&pen, int(point.x-(nRadius-1)*cos(ang)), int(point.y+(nRadius-1)*sin(ang)), int(point.x+nRadius*cos(ang)), int(point.y-nRadius*sin(ang)));
}

void	FillEllipse(HDC hDC, POINT point, int a, int b, COLORREF fillColor)
{
	if(g_nCurrentRenderBackend == kRenderBackendD3D11 &&
		RBD3D11P3FillEllipse(hDC, point, a, b, fillColor))return;	/* [FIX P3-1] */
	Graphics g(hDC);
	
	Color crf(255, GetRValue(fillColor), GetGValue(fillColor), GetBValue(fillColor));
	SolidBrush brush(crf) ;
	
	g.FillEllipse(&brush, point.x-a, point.y-b, 2*a, 2*b);
}

void	DrawLine(HDC hDC, const RECT &plotRect, double *pt1, double *pt2, double *xRange, double *yRange, COLORREF cr, int nLineWidth, int nLineStyle)
{
	DrawLine(hDC, plotRect, pt1[0], pt1[1], pt2[0], pt2[1], xRange, yRange, cr, nLineWidth, nLineStyle);
}

void	DrawLine(HDC hDC, const RECT &plotRect, double x1, double y1, double x2, double y2, double *xRange, double *yRange, COLORREF cr, int nLineWidth, int nLineStyle)
{
	POINT point1, point2;
	point1.x = long(plotRect.left + (x1-xRange[0])*Width(plotRect)/(xRange[1]-xRange[0]));
	point1.y = long(plotRect.bottom - (y1-yRange[0])*Height(plotRect)/(yRange[1]-yRange[0]));
	point2.x = long(plotRect.left + (x2-xRange[0])*Width(plotRect)/(xRange[1]-xRange[0]));
	point2.y = long(plotRect.bottom - (y2-yRange[0])*Height(plotRect)/(yRange[1]-yRange[0]));
	
	HPEN hPen = CreatePen(nLineStyle, nLineWidth, cr);
	HPEN hOldPen = (HPEN)SelectObject(hDC, hPen);
	MoveToEx(hDC, point1.x, point1.y, NULL);
	if(!LineToGuarded(hDC, point2.x, point2.y)) LineTo(hDC, point2.x, point2.y) /* [DX-P6B-line] */;
	SelectObject(hDC, hOldPen);
	DeleteObject(hPen);
}

void	DrawLine(HDC hDC, POINT pt1, POINT pt2, int style, int width, COLORREF cr)
{
	if(RBDrawLine(hDC, pt1, pt2, style, width, cr))return;	/* [FIX RB-3] */
	DrawLine(hDC, pt1.x, pt1.y, pt2.x, pt2.y, style, width, cr);
}

void	DrawLine(HDC hDC, long x1, long y1, long x2, long y2, int style, int width, COLORREF cr)
{
	if(g_nCurrentRenderBackend == kRenderBackendD3D11 && style == PS_SOLID &&
		RBD3D11P3DrawAALine(hDC, x1, y1, x2, y2, width, cr))return;	/* [FIX P3-1] */
	Graphics g(hDC);
	
	g.SetSmoothingMode(SmoothingModeHighQuality);
	
	Color color(255, GetRValue(cr), GetGValue(cr), GetBValue(cr));
	Pen pen(color, (Gdiplus::REAL)width);
	switch(style)
	{
	case PS_SOLID:
		pen.SetDashStyle(DashStyleSolid);
		break;
	case PS_DASH:
		pen.SetDashStyle(DashStyleDash);
		break;
	case PS_DOT:
		pen.SetDashStyle(DashStyleDot);
		break;
	case PS_DASHDOT:
		pen.SetDashStyle(DashStyleDashDot);
		break;
	case PS_DASHDOTDOT:
		pen.SetDashStyle(DashStyleDashDotDot);
		break;
	}
	g.DrawLine(&pen, x1, y1, x2, y2);
}

void	DrawArrowLine(HDC hDC, POINT pt1, POINT pt2, int alpha, COLORREF cr, int nLineWidth, int nLineStyle)
{
	Graphics g(hDC);
	
	g.SetSmoothingMode(SmoothingModeHighQuality);
	
	Color color(alpha, GetRValue(cr), GetGValue(cr), GetBValue(cr));
	Pen pen(color, (Gdiplus::REAL)nLineWidth);
	
	//设置箭头大小
	AdjustableArrowCap cap(4, 3, true);
	pen.SetCustomEndCap(&cap);
	pen.SetStartCap(LineCapRoundAnchor); //{起点线帽，这里是箭头状锚头帽}
	//pen.SetEndCap(LineCapArrowAnchor);   //{终点线帽，这里是圆形锚头帽}
		
	g.DrawLine(&pen, pt1.x, pt1.y, pt2.x, pt2.y);
}

void	DrawRect(HDC hDC, const RECT &plotRect, double *lt, double *rb, double *xRange, double *yRange, COLORREF cr, int nLineSize, int nLineStyle, bool bFill, COLORREF fillColor)
{
	DrawRect(hDC, plotRect, lt[0], lt[1], rb[0], rb[1], xRange, yRange, cr, nLineSize, nLineStyle, bFill, fillColor);
}

void	DrawRect(HDC hDC, const RECT &plotRect, double left, double top, double right, double bottom, double *xRange, double *yRange, COLORREF cr, int nLineSize, int nLineStyle, bool bFill, COLORREF fillColor)
{
	HPEN hOldPen, hPen;
	hPen = CreatePen(nLineStyle, nLineSize, cr);
	HBRUSH hOldBrush, hBrush;
	if(bFill)
		hBrush = CreateSolidBrush(fillColor);
	else
		hBrush = (HBRUSH)GetStockObject(NULL_BRUSH);

	hOldPen = (HPEN)SelectObject(hDC, hPen);
	hOldBrush = (HBRUSH)SelectObject(hDC, hBrush);

	long l, r, t, b;

	l = long(plotRect.left + (left - xRange[0])*Width(plotRect)/(xRange[1] - xRange[0])); 
	r = long(plotRect.left + (right - xRange[0])*Width(plotRect)/(xRange[1] - xRange[0])); 
	t = long(plotRect.bottom - (top - yRange[0])*Height(plotRect)/(yRange[1] - yRange[0])); 
	b = long(plotRect.bottom - (bottom - yRange[0])*Height(plotRect)/(yRange[1] - yRange[0])); 

	if(!DrawRectFullGuarded(hDC, l, t, r, b)) Rectangle(hDC, l, t, r, b) /* [DX-P6D-rect] */;

	SelectObject(hDC, hOldPen);
	SelectObject(hDC, hOldBrush);

	DeleteObject(hPen);
	if(bFill)
		DeleteObject(hBrush);
}

void	DrawRect3Sides(HDC hDC, const RECT &rect, int nWhichLost, COLORREF crLine, int nLineSize, int nLineStyle)
{
	if(nWhichLost<0 || nWhichLost>=4)return;

	HPEN hOldPen, hPen;
	hPen = CreatePen(nLineStyle, nLineSize, crLine);
	hOldPen = (HPEN)SelectObject(hDC, hPen);
	
	switch(nWhichLost)
	{
	case 0://bottom
		MoveToEx(hDC, rect.left, rect.bottom, NULL);
		if(!LineToGuarded(hDC, rect.left, rect.top)) LineTo(hDC, rect.left, rect.top) /* [DX-P6B-line] */;
		if(!LineToGuarded(hDC, rect.right, rect.top)) LineTo(hDC, rect.right, rect.top) /* [DX-P6B-line] */;
		if(!LineToGuarded(hDC, rect.right, rect.bottom)) LineTo(hDC, rect.right, rect.bottom) /* [DX-P6B-line] */;
		break;
	case 1://top
		MoveToEx(hDC, rect.left, rect.top, NULL);
		if(!LineToGuarded(hDC, rect.left, rect.bottom)) LineTo(hDC, rect.left, rect.bottom) /* [DX-P6B-line] */;
		if(!LineToGuarded(hDC, rect.right, rect.bottom)) LineTo(hDC, rect.right, rect.bottom) /* [DX-P6B-line] */;
		if(!LineToGuarded(hDC, rect.right, rect.top)) LineTo(hDC, rect.right, rect.top) /* [DX-P6B-line] */;
		break;
	case 2://left
		MoveToEx(hDC, rect.left, rect.top, NULL);
		if(!LineToGuarded(hDC, rect.right, rect.top)) LineTo(hDC, rect.right, rect.top) /* [DX-P6B-line] */;
		if(!LineToGuarded(hDC, rect.right, rect.bottom)) LineTo(hDC, rect.right, rect.bottom) /* [DX-P6B-line] */;
		if(!LineToGuarded(hDC, rect.left, rect.bottom)) LineTo(hDC, rect.left, rect.bottom) /* [DX-P6B-line] */;
		break;
	case 3://right
		MoveToEx(hDC, rect.right, rect.top, NULL);
		if(!LineToGuarded(hDC, rect.left, rect.top)) LineTo(hDC, rect.left, rect.top) /* [DX-P6B-line] */;
		if(!LineToGuarded(hDC, rect.left, rect.bottom)) LineTo(hDC, rect.left, rect.bottom) /* [DX-P6B-line] */;
		if(!LineToGuarded(hDC, rect.right, rect.bottom)) LineTo(hDC, rect.right, rect.bottom) /* [DX-P6B-line] */;
	}

	SelectObject(hDC, hOldPen);	
	DeleteObject(hPen);
}

/* [DX-P6A-text] Strict opt-in text presentation. Canonical GDI raster in a
   private DIB, then D3D11 1:1 blit. Default GDI is untouched. */
bool DrawTextGuarded(HDC hDC, LPCTSTR lpString, int nCount, LPRECT lpRect, UINT uFormat)
{
	if(!hDC || !lpString || !lpRect)return false;
	if(uFormat & DT_CALCRECT)return false;
	if(RBGetCurrentBackend() != kRenderBackendD3D11)return false;
	int w = lpRect->right - lpRect->left, h = lpRect->bottom - lpRect->top;
	if(w <= 0 || h <= 0 || w > 8192 || h > 8192)return false;
	BITMAPINFO bi; memset(&bi, 0, sizeof(bi));
	bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
	bi.bmiHeader.biWidth = w; bi.bmiHeader.biHeight = -h;
	bi.bmiHeader.biPlanes = 1; bi.bmiHeader.biBitCount = 32;
	bi.bmiHeader.biCompression = BI_RGB;
	unsigned char *bits = 0;
	HDC mem = CreateCompatibleDC(hDC);
	if(!mem)return false;
	HBITMAP dib = CreateDIBSection(mem, &bi, DIB_RGB_COLORS, (void **)&bits, 0, 0);
	if(!dib){DeleteDC(mem);return false;}
	HGDIOBJ oldBmp = SelectObject(mem, dib);
	if(!BitBlt(mem, 0, 0, w, h, hDC, lpRect->left, lpRect->top, SRCCOPY))
	{
		SelectObject(mem, oldBmp); DeleteObject(dib); DeleteDC(mem); return false;
	}
	HFONT hf = (HFONT)GetCurrentObject(hDC, OBJ_FONT);
	HGDIOBJ oldFont = hf ? SelectObject(mem, hf) : 0;
	int oldBk = GetBkMode(hDC);
	COLORREF oldColor = GetTextColor(hDC), oldBkColor = GetBkColor(hDC);
	int oldROP = GetROP2(hDC);
	SetBkMode(mem, oldBk); SetTextColor(mem, oldColor);
	SetBkColor(mem, oldBkColor); SetROP2(mem, oldROP);
	RECT r = {0, 0, w, h};
	BOOL drawn = DrawText(mem, lpString, nCount, &r, uFormat);
	SetBkMode(mem, oldBk); SetTextColor(mem, oldColor);
	SetBkColor(mem, oldBkColor); SetROP2(mem, oldROP);
	if(oldFont)SelectObject(mem, oldFont);
	SelectObject(mem, oldBmp);
	bool ok = drawn ? RBD3D11P3BlitBitmap(hDC, lpRect->left, lpRect->top, dib) : false;
	DeleteObject(dib); DeleteDC(mem);
	return ok;
}

bool TextOutGuarded(HDC hDC, int x, int y, LPCTSTR lpString, int nCount)
{
	if(!hDC || !lpString)return false;
	if(RBGetCurrentBackend() != kRenderBackendD3D11)return false;
	if(nCount < 0)nCount = lstrlen(lpString);
	if(nCount <= 0)return false;
	SIZE sz; memset(&sz, 0, sizeof(sz));
	if(!GetTextExtentPoint32(hDC, lpString, nCount, &sz))return false;
	int w = sz.cx + 8, h = sz.cy + 8;
	if(w <= 0 || h <= 0 || w > 8192 || h > 8192)return false;
	BITMAPINFO bi; memset(&bi, 0, sizeof(bi));
	bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
	bi.bmiHeader.biWidth = w; bi.bmiHeader.biHeight = -h;
	bi.bmiHeader.biPlanes = 1; bi.bmiHeader.biBitCount = 32;
	bi.bmiHeader.biCompression = BI_RGB;
	unsigned char *bits = 0;
	HDC mem = CreateCompatibleDC(hDC);
	if(!mem)return false;
	HBITMAP dib = CreateDIBSection(mem, &bi, DIB_RGB_COLORS, (void **)&bits, 0, 0);
	if(!dib){DeleteDC(mem);return false;}
	HGDIOBJ oldBmp = SelectObject(mem, dib);
	if(!BitBlt(mem, 0, 0, w, h, hDC, x - 4, y - 4, SRCCOPY))
	{
		SelectObject(mem, oldBmp); DeleteObject(dib); DeleteDC(mem); return false;
	}
	HFONT hf = (HFONT)GetCurrentObject(hDC, OBJ_FONT);
	HGDIOBJ oldFont = hf ? SelectObject(mem, hf) : 0;
	int oldBk = GetBkMode(hDC);
	COLORREF oldColor = GetTextColor(hDC), oldBkColor = GetBkColor(hDC);
	int oldROP = GetROP2(hDC);
	SetBkMode(mem, oldBk); SetTextColor(mem, oldColor);
	SetBkColor(mem, oldBkColor); SetROP2(mem, oldROP);
	BOOL drawn = TextOut(mem, 4, 4, lpString, nCount);
	SetBkMode(mem, oldBk); SetTextColor(mem, oldColor);
	SetBkColor(mem, oldBkColor); SetROP2(mem, oldROP);
	if(oldFont)SelectObject(mem, oldFont);
	SelectObject(mem, oldBmp);
	bool ok = drawn ? RBD3D11P3BlitBitmap(hDC, x - 4, y - 4, dib) : false;
	DeleteObject(dib); DeleteDC(mem);
	return ok;
}

/* [DX-P6B-impl] Strict opt-in hard-line/polyline/Pie presentation.
   Canonical GDI raster in a private DIB, then D3D11 1:1 blit. Default GDI is
   untouched; every failure returns false so the caller keeps the native call. */
static long P6BMin(long a, long b){return a < b ? a : b;}
static long P6BMax(long a, long b){return a > b ? a : b;}

static bool P6BVisibleBox(HDC hDC, const RECT *raw, RECT *out)
{
	RECT clip; memset(&clip, 0, sizeof(clip));
	int type = GetClipBox(hDC, &clip);
	if(type == 0 || clip.left >= clip.right || clip.top >= clip.bottom)return false;
	out->left   = P6BMax(raw->left,   clip.left);
	out->top    = P6BMax(raw->top,    clip.top);
	out->right  = P6BMin(raw->right,  clip.right);
	out->bottom = P6BMin(raw->bottom, clip.bottom);
	if(out->left >= out->right || out->top >= out->bottom)return false;
	if(out->right - out->left > 8192 || out->bottom - out->top > 8192)return false;
	return true;
}

static int P6BPenPad(HDC hDC)
{
	LOGPEN lp; memset(&lp, 0, sizeof(lp));
	HPEN pen = (HPEN)GetCurrentObject(hDC, OBJ_PEN);
	if(pen && GetObject(pen, sizeof(lp), &lp))
	{
		int w = lp.lopnWidth.x; if(w < 0)w = -w;
		if(w < 1)w = 1;
		return w + 3;
	}
	return 4;
}

static bool P6BInitCanvas(HDC hDC, const RECT *box, HDC *pMem, HBITMAP *pBmp,
                          HGDIOBJ *pOld, unsigned char **pBits)
{
	LONG w = box->right - box->left, h = box->bottom - box->top;
	if(w <= 0 || h <= 0 || w > 8192 || h > 8192)return false;
	BITMAPINFO bi; memset(&bi, 0, sizeof(bi));
	bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
	bi.bmiHeader.biWidth = w; bi.bmiHeader.biHeight = -h;
	bi.bmiHeader.biPlanes = 1; bi.bmiHeader.biBitCount = 32;
	bi.bmiHeader.biCompression = BI_RGB;
	unsigned char *bits = 0;
	HDC mem = CreateCompatibleDC(hDC);
	if(!mem)return false;
	HBITMAP dib = CreateDIBSection(mem, &bi, DIB_RGB_COLORS, (void **)&bits, 0, 0);
	if(!dib){DeleteDC(mem);return false;}
	HGDIOBJ old = SelectObject(mem, dib);
	if(!BitBlt(mem, 0, 0, (int)w, (int)h, hDC, (int)box->left, (int)box->top, SRCCOPY))
	{
		SelectObject(mem, old); DeleteObject(dib); DeleteDC(mem); return false;
	}
	*pMem = mem; *pBmp = dib; *pOld = old; if(pBits)*pBits = bits;
	return true;
}

static void P6BCopyState(HDC src, HDC dst, LONG left, LONG top)
{
	HPEN pen = (HPEN)GetCurrentObject(src, OBJ_PEN);
	if(pen)SelectObject(dst, pen);
	HBRUSH brush = (HBRUSH)GetCurrentObject(src, OBJ_BRUSH);
	if(brush)SelectObject(dst, brush);
	SetROP2(dst, GetROP2(src));
	SetBkMode(dst, GetBkMode(src));
	SetBkColor(dst, GetBkColor(src));
	POINT org; memset(&org, 0, sizeof(org));
	if(GetBrushOrgEx(src, &org))SetBrushOrgEx(dst, org.x - left, org.y - top, 0);
	HRGN clip = CreateRectRgn(0, 0, 0, 0);
	if(clip)
	{
		if(GetClipRgn(src, clip) == 1)
		{
			OffsetRgn(clip, -(int)left, -(int)top);
			SelectClipRgn(dst, clip);
		}
		DeleteObject(clip);
	}
}

static bool P6BPresent(HDC hDC, HDC mem, HGDIOBJ old, HBITMAP dib, const RECT *box)
{
	SelectObject(mem, old);
	bool ok = RBD3D11P3BlitBitmap(hDC, (int)box->left, (int)box->top, dib);
	DeleteObject(dib); DeleteDC(mem);
	return ok;
}

bool LineToGuarded(HDC hDC, int x, int y)
{
	if(!hDC || RBGetCurrentBackend() != kRenderBackendD3D11)return false;
	POINT cur; memset(&cur, 0, sizeof(cur));
	if(!GetCurrentPositionEx(hDC, &cur))return false;
	int pad = P6BPenPad(hDC);
	RECT raw;
	raw.left   = P6BMin(cur.x, x) - pad;
	raw.top    = P6BMin(cur.y, y) - pad;
	raw.right  = P6BMax(cur.x, x) + pad + 1;
	raw.bottom = P6BMax(cur.y, y) + pad + 1;
	RECT box;
	if(!P6BVisibleBox(hDC, &raw, &box))return false;
	HDC mem = 0; HBITMAP dib = 0; HGDIOBJ old = 0; unsigned char *bits = 0;
	if(!P6BInitCanvas(hDC, &box, &mem, &dib, &old, &bits))return false;
	P6BCopyState(hDC, mem, box.left, box.top);
	BOOL ok = MoveToEx(mem, (int)(cur.x - box.left), (int)(cur.y - box.top), 0);
	if(ok)ok = LineTo(mem, (int)(x - box.left), (int)(y - box.top));
	if(!ok){SelectObject(mem, old); DeleteObject(dib); DeleteDC(mem); return false;}
	if(!P6BPresent(hDC, mem, old, dib, &box))return false;
	MoveToEx(hDC, x, y, 0);  /* keep the native current position in sync */
	return true;
}

bool PolylineGuarded(HDC hDC, const POINT *pts, int nCount)
{
	if(!hDC || !pts || nCount < 2 || RBGetCurrentBackend() != kRenderBackendD3D11)return false;
	int pad = P6BPenPad(hDC);
	long l = pts[0].x, t = pts[0].y, r = pts[0].x, b = pts[0].y;
	for(int i = 1; i < nCount; ++i)
	{
		l = P6BMin(l, pts[i].x); t = P6BMin(t, pts[i].y);
		r = P6BMax(r, pts[i].x); b = P6BMax(b, pts[i].y);
	}
	RECT raw;
	raw.left = l - pad; raw.top = t - pad;
	raw.right = r + pad + 1; raw.bottom = b + pad + 1;
	RECT box;
	if(!P6BVisibleBox(hDC, &raw, &box))return false;
	HDC mem = 0; HBITMAP dib = 0; HGDIOBJ old = 0; unsigned char *bits = 0;
	if(!P6BInitCanvas(hDC, &box, &mem, &dib, &old, &bits))return false;
	P6BCopyState(hDC, mem, box.left, box.top);
	POINT *local = new POINT[nCount];
	for(int i = 0; i < nCount; ++i)
	{
		local[i].x = (LONG)(pts[i].x - box.left);
		local[i].y = (LONG)(pts[i].y - box.top);
	}
	BOOL ok = Polyline(mem, local, nCount);
	delete[] local;
	if(!ok){SelectObject(mem, old); DeleteObject(dib); DeleteDC(mem); return false;}
	return P6BPresent(hDC, mem, old, dib, &box);
}

bool PieGuarded(HDC hDC, int x1, int y1, int x2, int y2,
                int xr, int yr, int xs, int ys)
{
	if(!hDC || RBGetCurrentBackend() != kRenderBackendD3D11)return false;
	int pad = P6BPenPad(hDC) + 2;
	long l = P6BMin(x1, x2), t = P6BMin(y1, y2);
	long r = P6BMax(x1, x2), b = P6BMax(y1, y2);
	l = P6BMin(l, P6BMin(xr, xs)) - pad;
	t = P6BMin(t, P6BMin(yr, ys)) - pad;
	r = P6BMax(r, P6BMax(xr, xs)) + pad + 1;
	b = P6BMax(b, P6BMax(yr, ys)) + pad + 1;
	RECT raw; raw.left = l; raw.top = t; raw.right = r; raw.bottom = b;
	RECT box;
	if(!P6BVisibleBox(hDC, &raw, &box))return false;
	HDC mem = 0; HBITMAP dib = 0; HGDIOBJ old = 0; unsigned char *bits = 0;
	if(!P6BInitCanvas(hDC, &box, &mem, &dib, &old, &bits))return false;
	P6BCopyState(hDC, mem, box.left, box.top);
	BOOL ok = Pie(mem, (int)(x1 - box.left), (int)(y1 - box.top),
	              (int)(x2 - box.left), (int)(y2 - box.top),
	              (int)(xr - box.left), (int)(yr - box.top),
	              (int)(xs - box.left), (int)(ys - box.top));
	if(!ok){SelectObject(mem, old); DeleteObject(dib); DeleteDC(mem); return false;}
	return P6BPresent(hDC, mem, old, dib, &box);
}
/* [DX-P6B-impl-end] */

/* [DX-P6C-impl] Strict opt-in bitmap composition: canonical GDI raster in a
   private DIB, then D3D11 1:1 blit. Reuses the P6B canvas/state/present helpers
   so the RGB path stays byte-identical to the native GDI call. */
static RECT P6CRectFromXYWH(long x, long y, long w, long h)
{
	RECT r;
	r.left   = P6BMin(x, x + w);
	r.top    = P6BMin(y, y + h);
	r.right  = P6BMax(x, x + w);
	r.bottom = P6BMax(y, y + h);
	return r;
}

static bool P6CBegin(HDC hDC, const RECT *raw, RECT *box, HDC *mem,
                     HBITMAP *dib, HGDIOBJ *old)
{
	if(!P6BVisibleBox(hDC, raw, box))return false;
	if(!P6BInitCanvas(hDC, box, mem, dib, old, 0))return false;
	P6BCopyState(hDC, *mem, box->left, box->top);
	return true;
}

static bool P6CFinish(HDC hDC, HDC mem, HGDIOBJ old, HBITMAP dib,
                      const RECT *box, BOOL ok)
{
	if(!ok){SelectObject(mem, old); DeleteObject(dib); DeleteDC(mem); return false;}
	return P6BPresent(hDC, mem, old, dib, box);
}

bool BitBltGuarded(HDC hDC, int xDest, int yDest, int wDest, int hDest,
                   HDC hSrcDC, int xSrc, int ySrc, DWORD rop)
{
	if(!hDC || !hSrcDC || RBGetCurrentBackend() != kRenderBackendD3D11)return false;
	RECT raw = P6CRectFromXYWH(xDest, yDest, wDest, hDest);
	RECT box; HDC mem = 0; HBITMAP dib = 0; HGDIOBJ old = 0;
	if(!P6CBegin(hDC, &raw, &box, &mem, &dib, &old))return false;
	BOOL ok = BitBlt(mem, (int)(xDest - box.left), (int)(yDest - box.top),
	                 (int)wDest, (int)hDest, hSrcDC, (int)xSrc, (int)ySrc, (DWORD)rop);
	return P6CFinish(hDC, mem, old, dib, &box, ok);
}

bool StretchBltGuarded(HDC hDC, int xDest, int yDest, int wDest, int hDest,
                       HDC hSrcDC, int xSrc, int ySrc, int wSrc, int hSrcH,
                       DWORD rop)
{
	if(!hDC || !hSrcDC || RBGetCurrentBackend() != kRenderBackendD3D11)return false;
	RECT raw = P6CRectFromXYWH(xDest, yDest, wDest, hDest);
	RECT box; HDC mem = 0; HBITMAP dib = 0; HGDIOBJ old = 0;
	if(!P6CBegin(hDC, &raw, &box, &mem, &dib, &old))return false;
	int mode = GetStretchBltMode(hDC);
	if(mode)SetStretchBltMode(mem, mode);
	BOOL ok = StretchBlt(mem, (int)(xDest - box.left), (int)(yDest - box.top),
	                     (int)wDest, (int)hDest, hSrcDC, (int)xSrc, (int)ySrc,
	                     (int)wSrc, (int)hSrcH, (DWORD)rop);
	return P6CFinish(hDC, mem, old, dib, &box, ok);
}

bool AlphaBlendGuarded(HDC hDC, int xDest, int yDest, int wDest, int hDest,
                       HDC hSrcDC, int xSrc, int ySrc, int wSrc, int hSrcH,
                       BLENDFUNCTION blend)
{
	if(!hDC || !hSrcDC || RBGetCurrentBackend() != kRenderBackendD3D11)return false;
	RECT raw = P6CRectFromXYWH(xDest, yDest, wDest, hDest);
	RECT box; HDC mem = 0; HBITMAP dib = 0; HGDIOBJ old = 0;
	if(!P6CBegin(hDC, &raw, &box, &mem, &dib, &old))return false;
	BOOL ok = AlphaBlend(mem, (int)(xDest - box.left), (int)(yDest - box.top),
	                     (int)wDest, (int)hDest, hSrcDC, (int)xSrc, (int)ySrc,
	                     (int)wSrc, (int)hSrcH, blend);
	return P6CFinish(hDC, mem, old, dib, &box, ok);
}

bool PlgBltGuarded(HDC hDC, const POINT *parallel, HDC hSrcDC, int xSrc, int ySrc,
                   int wSrc, int hSrcH, HBITMAP hbmMask, int xMask, int yMask)
{
	if(!hDC || !hSrcDC || !parallel || wSrc <= 0 || hSrcH <= 0 ||
	   RBGetCurrentBackend() != kRenderBackendD3D11)return false;
	long p3x = parallel[1].x + parallel[2].x - parallel[0].x;
	long p3y = parallel[1].y + parallel[2].y - parallel[0].y;
	long l = P6BMin(parallel[0].x, P6BMin(parallel[1].x, P6BMin(parallel[2].x, p3x)));
	long t = P6BMin(parallel[0].y, P6BMin(parallel[1].y, P6BMin(parallel[2].y, p3y)));
	long r = P6BMax(parallel[0].x, P6BMax(parallel[1].x, P6BMax(parallel[2].x, p3x)));
	long b = P6BMax(parallel[0].y, P6BMax(parallel[1].y, P6BMax(parallel[2].y, p3y)));
	RECT raw; raw.left = l - 2; raw.top = t - 2; raw.right = r + 3; raw.bottom = b + 3;
	RECT box; HDC mem = 0; HBITMAP dib = 0; HGDIOBJ old = 0;
	if(!P6CBegin(hDC, &raw, &box, &mem, &dib, &old))return false;
	POINT local[3];
	for(int i = 0; i < 3; ++i)
	{
		local[i].x = (LONG)(parallel[i].x - box.left);
		local[i].y = (LONG)(parallel[i].y - box.top);
	}
	BOOL ok = PlgBlt(mem, local, hSrcDC, (int)xSrc, (int)ySrc, (int)wSrc, (int)hSrcH,
	                 hbmMask, (int)xMask, (int)yMask);
	return P6CFinish(hDC, mem, old, dib, &box, ok);
}
/* [DX-P6C-impl-end] */

/* [DX-P6D-impl] Full-state opt-in Rectangle: canonical GDI raster in a
   private DIB, then D3D11 1:1 blit. Accepts wide/dashed pens, all ROP2 codes
   and every brush type because the native GDI call produces the pixels. */
bool DrawRectFullGuarded(HDC hDC, int left, int top, int right, int bottom)
{
	if(!hDC || RBGetCurrentBackend() != kRenderBackendD3D11)return false;
	int pad = P6BPenPad(hDC) + 2;
	RECT raw;
	raw.left   = P6BMin(left, right) - pad;
	raw.top    = P6BMin(top, bottom) - pad;
	raw.right  = P6BMax(left, right) + pad + 1;
	raw.bottom = P6BMax(top, bottom) + pad + 1;
	RECT box;
	if(!P6BVisibleBox(hDC, &raw, &box))return false;
	HDC mem = 0; HBITMAP dib = 0; HGDIOBJ old = 0;
	if(!P6BInitCanvas(hDC, &box, &mem, &dib, &old, 0))return false;
	P6BCopyState(hDC, mem, box.left, box.top);
	BOOL ok = Rectangle(mem, (int)(left - box.left), (int)(top - box.top),
	                    (int)(right - box.left), (int)(bottom - box.top));
	if(!ok){SelectObject(mem, old); DeleteObject(dib); DeleteDC(mem); return false;}
	return P6BPresent(hDC, mem, old, dib, &box);
}
/* [DX-P6D-impl-end] */

/* [DX-OPT-impl] Resolve the process-level renderer option and guard D3D11
   activation. Pure file-static state: no object layout or export change. */
static volatile long g_rbOptConfigured = -1;
static volatile long g_rbOptForceUnavailable = 0;

int RBGetConfiguredBackend()
{
	long cfg = InterlockedCompareExchange(&g_rbOptConfigured, -1, -1);
	if(cfg < 0)
	{
		char value[32];
		value[0] = 0;
		DWORD n = GetEnvironmentVariableA("CCHART_RENDER_BACKEND", value, (DWORD)sizeof(value));
		cfg = kRenderBackendGDI;
		if(n > 0 && n < (DWORD)sizeof(value))
		{
			if(lstrcmpiA(value,"2")==0 || lstrcmpiA(value,"hardware")==0 ||
			   lstrcmpiA(value,"hw")==0 || lstrcmpiA(value,"d3d11-hw")==0 ||
			   lstrcmpiA(value,"dx-hw")==0)
			{
				cfg = kRenderBackendD3D11;	/* [DX-DRV-config] */
				RBSetD3D11DriverPreference(kDXPrefHardware);
			}
			else if(lstrcmpiA(value,"3")==0 || lstrcmpiA(value,"warp")==0 ||
			        lstrcmpiA(value,"software")==0 || lstrcmpiA(value,"sw")==0 ||
			        lstrcmpiA(value,"d3d11-warp")==0 || lstrcmpiA(value,"dx-warp")==0)
			{
				cfg = kRenderBackendD3D11;	/* [DX-DRV-config] */
				RBSetD3D11DriverPreference(kDXPrefWarp);
			}
			else if(lstrcmpiA(value,"1")==0 || lstrcmpiA(value,"d3d11")==0 ||
			        lstrcmpiA(value,"directx")==0 || lstrcmpiA(value,"dx")==0)
			{
				cfg = kRenderBackendD3D11;
				RBSetD3D11DriverPreference(kDXPrefAuto);
			}
			else if(lstrcmpiA(value,"4")==0 || lstrcmpiA(value,"gpuhw")==0 ||
			        lstrcmpiA(value,"gpuhwaccel")==0 || lstrcmpiA(value,"gpu")==0)
			{
				cfg = kRenderBackendGpuHw;	/* [GPUHW-P8A] */
			}
		}
		InterlockedCompareExchange(&g_rbOptConfigured, cfg, -1);
		cfg = InterlockedCompareExchange(&g_rbOptConfigured, -1, -1);
	}
	return (cfg >= 0 && cfg < kRenderBackendCount) ? (int)cfg : (int)kRenderBackendGDI;
}

bool RBBackendUsable(int nBackend)
{
	if(nBackend == kRenderBackendGDI)return true;
	if(nBackend == kRenderBackendGpuHw)return RBGpuHwAvailable();	/* [GPUHW-P8A] */
	if(nBackend != kRenderBackendD3D11)return false;
	if(InterlockedCompareExchange(&g_rbOptForceUnavailable, 0, 0))return false;
	return RBD3D11Available() && RBD3D11P3Available();
}

/* [GPUHW-P8B] adapter preference lives in RenderActions.cpp so the public
 * setter resolves in both Plotu.lib and CChart.dll without a bridge dependency. */
static volatile long g_gpuHwAdapterPolicy = 0;
int RBGetGpuHwAdapterPolicy()
{
	return (int)InterlockedCompareExchange(&g_gpuHwAdapterPolicy, 0, 0);
}
void RBSetGpuHwAdapterPolicy(int policy)
{
	if(policy >= 0 && policy <= 2)
		InterlockedExchange(&g_gpuHwAdapterPolicy, policy);
}

void RBSetDirectXUnavailableForTest(bool bUnavailable)
{
	InterlockedExchange(&g_rbOptForceUnavailable, bUnavailable ? 1 : 0);
}
/* [DX-OPT-impl-end] */

void	DrawTextInRect(HDC hDC, const RECT &rect, const tstring &text, const LOGFONT *logFont, int backmode, COLORREF color, UINT format, LOGFONT *lfReal)
{
	if( text == _TEXT("") )return;
	
	HFONT		hOldFont, hFont;
	bool		keepGoing = true;
	SIZE		tmSize;
	COLORREF	oldColor;
	int			oldMode;

	LOGFONT		lf;
	if(logFont)
	{
		lf = *logFont;
	}
	else
	{
		memset(&lf, 0, sizeof(LOGFONT));
		::GetObject(::GetStockObject(DEFAULT_GUI_FONT), sizeof(LOGFONT), &lf);
	}
	
	// Auto size font. Changes the title font size
	// to smaller if there is not enough space on
	// the plot. Perhaps add a user flag for this?
	while( keepGoing == true )
	{
		MyGetTextExtentPoint(hDC, &lf, text, DT_LEFT, &tmSize);
		if( tmSize.cx > abs(rect.right - rect.left) || 
			tmSize.cy > abs(rect.bottom - rect.top) )
			lf.lfHeight--;
		else
			keepGoing = false;
		
		if( lf.lfHeight <= 4 ) keepGoing = false;
	}

	if(lfReal)(*lfReal) = lf;
	
	// Draw the text. There should be a background transparent mode
	oldMode = SetBkMode( hDC, backmode );
	oldColor = SetTextColor( hDC, color );
	hFont = CreateFontIndirect(&lf);
	hOldFont = (HFONT)SelectObject(hDC, hFont);
	
	if(!DrawTextGuarded(hDC, text.c_str(), (int)text.length(), (RECT *)&rect, format)) DrawText(hDC, text.c_str(), (int)text.length(), (RECT *)&rect, format) /* [DX-P6A-text] */;
	
	SetBkMode(hDC, oldMode);
	SetTextColor(hDC, oldColor);
	SelectObject( hDC, hOldFont );
	DeleteObject( hFont );
}

typedef struct stColorText
{
	COLORREF cr;
	tstring	text;
}ColorText, *pColorText;

void	DrawColorTextInRect(HDC hDC, const RECT &rect, tstring text, const LOGFONT *logFont, int backmode, COLORREF color, UINT format, LOGFONT *lfReal)
{
	tstring pattern = _TEXT("<\\s*[Cc][Oo][Ll][Oo][Rr](\\s+\\w=\\d+){3}\\s*>");
	tstring txt = text;
	trimpattern(txt, pattern);
	if( txt == _TEXT("") )return;
	
	HFONT		hOldFont, hFont;
	bool		keepGoing = true;
	SIZE		tmSize;
	COLORREF	oldColor;
	int			oldMode;
	
	LOGFONT		lf;
	if(logFont)
	{
		lf = *logFont;
	}
	else
	{
		memset(&lf, 0, sizeof(LOGFONT));
		::GetObject(::GetStockObject(DEFAULT_GUI_FONT), sizeof(LOGFONT), &lf);
	}
	
	// Auto size font. Changes the title font size
	// to smaller if there is not enough space on
	// the plot. Perhaps add a user flag for this?
	while( keepGoing == true )
	{
		MyGetTextExtentPoint(hDC, &lf, txt, DT_LEFT, &tmSize);
		if( tmSize.cx > abs(rect.right - rect.left) || 
			tmSize.cy > abs(rect.bottom - rect.top) )
			lf.lfHeight--;
		else
			keepGoing = false;
		
		if( lf.lfHeight <= 4 ) keepGoing = false;
	}
	
	if(lfReal)(*lfReal) = lf;

	//
	vector<StrSplitted> vss;
	splitstring(text, vss, pattern);

	// find colors and texts;
	vector<ColorText> vCrTxt;
	ColorText CrTxt;

	COLORREF curCr = color;
/**/
	int r, g, b;
	size_t i;
	for(i=0; i<vss.size(); ++i)
	{
		CrTxt.text = vss[i].content;
		if(vss[i].token.length()==0)
		{
			CrTxt.cr = curCr;
			vCrTxt.push_back(CrTxt);
			continue;;
		}

		vector<tstring> vParts;
		findpatterns(vss[i].token, vParts, _T("[:alpha:]+\\s*=\\s*\\d+"));
		if(vParts.size()==0)continue;

		r = g = b = 0;
		for(size_t j=0; j<vParts.size(); ++j)
		{
			vector<tstring> vPairs;
			splitstring(vParts[j], vPairs, _T("="));
			if(vPairs.size()<=1)continue;

			string_tolower(vPairs[0]);
			trim(vPairs[0]);
			trim(vPairs[1]);
			if(_T("r") == vPairs[0]) r = _ttoi(vPairs[1].c_str());
			else if(_T("g") == vPairs[0]) g = _ttoi(vPairs[1].c_str());
			else if(_T("b") == vPairs[0]) b = _ttoi(vPairs[1].c_str());
		}
		CrTxt.cr = RGB(r, g, b);
		vCrTxt.push_back(CrTxt);
		curCr = CrTxt.cr;
	}

/*
	tstring::size_type pos1, pos2, curPos;
	tstring curTxt, curPat;

	bool bFound;
	txt = text;
	curPos = pos1 = pos2 = 0;
	curCr = color;
	while(true)
	{
		bFound = find_first_pattern(txt, pattern, pos1, pos2);
		if(pos2>=txt.length())pos2=tstring::npos;
		
		curTxt = txt.substr(0, pos1);
		
		// Set cur values
		if(curTxt.length()>0)
		{
			CrTxt.cr = curCr;
			CrTxt.text = curTxt;
			vCrTxt.push_back(CrTxt);
		}
		

		if(tstring::npos != pos1)
		{
			curPat = txt.substr(pos1, pos2-pos1);
			trimleft(curPat, _TEXT("<"));
			trimright(curPat, _TEXT(">"));
			trim(curPat);

			vector<string> vParts;

			tstring valpat = _TEXT("[:alpha:]+\\s*=\\s*\\d+");
			tstring::size_type p1, p2;
			bool bFnd;
			tstring valstr;
			int r, g, b;
			
			do 
			{
				bFnd = find_first_pattern(curPat, valpat, p1, p2);
				if(!bFnd)break;
				valstr = curPat.substr(p1, p2-p1);
				if(p2 != tstring::npos)curPat = curPat.substr(p2);
				else curPat=_TEXT("");
				
				trim(valstr);

				find_first_pattern(valstr, _TEXT("="), p1, p2);
				tstring token = valstr.substr(0, p1);
				tstring valsz = valstr.substr(p2);
				trim(token);
				trim(valsz);
				string_tolower(valsz);

				tistringstream istr(valsz);
				int val;
				istr>>val;
				if(_TEXT("r")==token)r=val;
				else if(_TEXT("g")==token)g=val;
				else if(_TEXT("b")==token)b=val;
	
				
			} while (true);
			curCr = RGB(r, g, b);
		}
		else
		{
			break;
		}
		
		txt = txt.substr(pos2);
		if(!bFound)break;
	}
*/	
	// Draw the text. There should be a background transparent mode
	oldMode = SetBkMode( hDC, backmode );
	oldColor = SetTextColor( hDC, color );
	hFont = CreateFontIndirect(&lf);
	hOldFont = (HFONT)SelectObject(hDC, hFont);

	int curLen = 0;
	SIZE textSize;
	RECT curRect = rect;
	for(i=0; i<vCrTxt.size(); ++i)
	{
		MyGetTextExtentPoint(hDC, logFont, vCrTxt[i].text, format, &textSize);
		SetTextColor(hDC, vCrTxt[i].cr);
		curRect.left = rect.left + curLen;
		curRect.right = curRect.left + textSize.cx;

		if(!DrawTextGuarded(hDC, vCrTxt[i].text.c_str(), (int)vCrTxt[i].text.length(), &curRect, format)) DrawText(hDC, vCrTxt[i].text.c_str(), (int)vCrTxt[i].text.length(), &curRect, format) /* [DX-P6A-text] */;

		curLen += textSize.cx;
	}
	
	SetBkMode(hDC, oldMode);
	SetTextColor(hDC, oldColor);
	SelectObject( hDC, hOldFont );
	DeleteObject( hFont );
}

RECT	GetTextRect(HDC hDC, POINT ptLT, tstring text, LOGFONT *logFont, bool bConfine, RECT *lpRect, bool bLT)
{
	RECT textRect={0, 0, 0, 0};
	SIZE textSize={0, 0};
	MyGetTextExtentPoint(hDC, logFont, text, DT_LEFT, &textSize);
	textRect.left = ptLT.x;
	textRect.top = ptLT.y;
	textRect.right = textRect.left + textSize.cx;
	textRect.bottom = textRect.top + textSize.cy;
	if(!bLT)
	{
		OffsetRect(&textRect, 0, -textSize.cy);
	}

	if(bConfine && lpRect)
	{
		if(textRect.left<lpRect->left)
		{
			OffsetRect(&textRect, lpRect->left-textRect.left,0);
		}
		if(textRect.right>lpRect->right)
		{
			OffsetRect(&textRect, -(textRect.right-lpRect->right), 0);
		}
		if(textRect.top<lpRect->top)
		{
			OffsetRect(&textRect, 0, lpRect->top-textRect.top);
		}
		if(textRect.bottom>lpRect->bottom)
		{
			OffsetRect(&textRect, 0, -(textRect.bottom-lpRect->bottom));
		}
	}
	return textRect;
}

void	DrawTriangle(HDC hDC, RECT rect, int direction, COLORREF cr, int nLineSize, int nLineStyle, bool bFill, COLORREF fillColor, bool b3D)
{
	long w = Width(rect);
	long h = Height(rect);

	//POINT ct = {rect.left + w/2, rect.top + h/2};
	float ctx = GetCenterX(rect);
	float cty = GetCenterY(rect);

	POINT pt[3];

	switch(direction)
	{
	case 0:
		pt[0].x = long(ctx - max(w/3.0f, 2.0f));
		pt[0].y = long(cty);
		pt[1].x = long(ctx + max(w/4.0f, 2.0f));
		pt[1].y = long(cty - max(h/4.0f, 2.0f));
		pt[2].x = long(ctx + max(w/4.0f, 2.0f));
		pt[2].y = long(cty + max(h/4.0f, 2.0f));
		break;
	case 1:
		pt[0].x = long(ctx + max(w/3.0f, 2.0f));
		pt[0].y = long(cty);
		pt[1].x = long(ctx - max(w/4.0f, 2.0f));
		pt[1].y = long(cty - max(h/4.0f, 2.0f));
		pt[2].x = long(ctx - max(w/4.0f, 2.0f));
		pt[2].y = long(cty + max(h/4.0f, 2.0f));
		break;
	case 2:
		pt[0].y = long(cty + max(h/3.0f, 2.0f));
		pt[0].x = long(ctx);
		pt[1].y = long(cty - max(h/4.0f, 2.0f));
		pt[1].x = long(ctx - max(w/4.0f, 2.0f) - 1);
		pt[2].y = long(cty - max(h/4.0f, 2.0f));
		pt[2].x = long(ctx + max(w/4.0f, 2.0f) - 1);
		break;
	case 3:
		pt[0].y = long(cty - max(h/3.0f, 2.0f));
		pt[0].x = long(ctx);
		pt[1].y = long(cty + max(h/4.0f, 2.0f));
		pt[1].x = long(ctx - max(w/4.0f, 2.0f) - 1);
		pt[2].y = long(cty + max(h/4.0f, 2.0f));
		pt[2].x = long(ctx + max(w/4.0f, 2.0f) - 1);
		break;
	default:
		return;
	}

	HPEN hPen, hOldPen;
	HBRUSH hBrush, hOldBrush;

	hPen = CreatePen(nLineStyle, nLineSize, cr);
	hBrush = CreateSolidBrush(fillColor);

	hOldPen = (HPEN)SelectObject(hDC, hPen);
	hOldBrush = (HBRUSH)SelectObject(hDC, hBrush);

	if(b3D)
	{
		InflateRect(&rect, -2, -2);
		DrawEdge(hDC, &rect, EDGE_RAISED, BF_RECT|BF_MIDDLE);
	}
	

	BeginPath(hDC);

	MoveToEx(hDC, pt[0].x, pt[0].y, NULL);
	LineTo(hDC, pt[1].x, pt[1].y);
	LineTo(hDC, pt[2].x, pt[2].y);
	LineTo(hDC, pt[0].x, pt[0].y);

	EndPath(hDC);

	if(bFill)
	{
		StrokeAndFillPath(hDC);
	}

	SelectObject(hDC, hOldPen);
	SelectObject(hDC, hOldBrush);

	DeleteObject(hPen);
	DeleteObject(hBrush);
}

void	DrawCheckBox(HDC hDC, RECT rect, COLORREF color, bool checked)
{
	InflateRect(&rect, -1, -1);
	DrawEdge(hDC, &rect, EDGE_SUNKEN, BF_RECT|BF_MIDDLE);

	if(checked)
	{
		InflateRect(&rect, -3, -3);
		HPEN hPen = CreatePen(PS_SOLID, 2, color);
		HPEN hOldPen = (HPEN)SelectObject(hDC, hPen);
		MoveToEx(hDC, rect.left, rect.top, NULL);
		if(!LineToGuarded(hDC, rect.right, rect.bottom)) LineTo(hDC, rect.right, rect.bottom) /* [DX-P6B-line] */;
		MoveToEx(hDC, rect.left, rect.bottom, NULL);
		if(!LineToGuarded(hDC, rect.right, rect.top)) LineTo(hDC, rect.right, rect.top) /* [DX-P6B-line] */;
		SelectObject(hDC, hOldPen);
		DeleteObject(hPen);
	}
}

//
//------------------------------------ 绘制圆角矩形-------------------------------
// 作者：Kaven
// 创建时间：2014.07.08
// 参数：
//     pDC：     设备环境
//     x:        矩形的起点横坐标（即矩形左上角的横坐标x）
//     y:        矩形的起点纵坐标（即矩形左上角的纵坐标y）
//     Width：   矩形的宽度（halfWidth表示矩形宽度的一半）
//     Height：  矩形的高度（halfHeight表示矩形高度的一半）
//     arcSize:  调整圆角的弧度（0时弧度最大，为椭圆）
//     lineColor:线条颜色
//     lineWidth：线条宽度

void		DrawRoundRectange(HDC hDC, float x, float y, float width, float height, float arcRatio, COLORREF lineColor, float lineWidth)
{
	// 圆角矩形的半宽（hew）和半高（heh）
	float hew = width*arcRatio;
	float heh = height*arcRatio;
	
	// 圆角修正
	if(fabs(hew-heh)>0.1*min(width, height))
	{
		hew = heh = min(hew, heh);
	}
	if(RBD3D11P3DrawRoundRect(hDC, x, y, width, height, hew, lineWidth, lineColor))return;	/* [DX-FULLSWAP-P1b] */
	// 创建GDI+对象
	Graphics  g(hDC);
	//设置画图时的滤波模式为消除锯齿现象
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
	//创建画笔
	Pen pen(Color(GetRValue(lineColor), GetGValue(lineColor), GetBValue(lineColor)), lineWidth);

	GraphicsPath *path = new GraphicsPath;
	path->StartFigure();
	path->AddArc(x, y, 2.0f*hew, 2.0f*heh, 180.0f, 90.0f);
	path->AddArc(x+width-2.0f*hew, y, 2.0f*hew, 2.0f*heh, 270.0f, 90.0f);
	path->AddArc(x+width-2.0f*hew, y+height-2.0f*heh, 2.0f*hew, 2.0f*heh, 0.0f, 90.0f);
	path->AddArc(x, y+height-2.0f*heh, 2.0f*hew, 2.0f*heh, 90.0f, 90.0f);
	path->CloseFigure();
	g.DrawPath(&pen, path);
	delete path;
}

void	FillRoundRectange(HDC hDC, float x, float y, float width, float height, float arcRatio, COLORREF fillColor)
{
	// 圆角矩形的半宽（hew）和半高（heh）
	float hew = width*arcRatio;
	float heh = height*arcRatio;
	
	// 圆角修正
	if(fabs(hew-heh)>0.1*min(width, height))
	{
		hew = heh = min(hew, heh);
	}
	if(RBD3D11P3FillRoundRect(hDC, x, y, width, height, hew, fillColor))return;	/* [DX-FULLSWAP-P1b] */
	// 创建GDI+对象
	Graphics  g(hDC);
	//设置画图时的滤波模式为消除锯齿现象
	g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);

	SolidBrush brush(Color(GetRValue(fillColor), GetGValue(fillColor), GetBValue(fillColor))); 
	
	GraphicsPath *path = new GraphicsPath;
	path->StartFigure();
	path->AddArc(x, y, 2.0f*hew, 2.0f*heh, 180.0f, 90.0f);
	path->AddArc(x+width-2.0f*hew, y, 2.0f*hew, 2.0f*heh, 270.0f, 90.0f);
	path->AddArc(x+width-2.0f*hew, y+height-2.0f*heh, 2.0f*hew, 2.0f*heh, 0.0f, 90.0f);
	path->AddArc(x, y+height-2.0f*heh, 2.0f*hew, 2.0f*heh, 90.0f, 90.0f);
	path->CloseFigure();
	g.FillPath(&brush, path);
	delete path;
}

void	DrawVectorText(HDC hDC, const tstring &strText, POINT ptPos)
{
	if(strText.empty())
        return;
 
	if(GetMapMode(hDC) != MM_TEXT)
	{
		LPtoDP(hDC, &ptPos, 1);
	}
 
	DWORD dwSize;
 
	MAT2 stM2;
	GLYPHMETRICS stGM;        
	TEXTMETRIC stTM;
 
    // 创建字体
	LOGFONT logFont;
	HFONT hOldFont, hFont = (HFONT)GetCurrentObject(hDC, OBJ_FONT);//CreateFontIndirect(&logFont);
	::GetObject(hFont, sizeof(LOGFONT), &logFont);
	bool bCreate = false;
	if(_tcscmp(logFont.lfFaceName , _TEXT("System"))==0)
	{
#if defined(_MSC_VER) && (_MSC_VER>=1300)
		_tcscpy_s((TCHAR*) logFont.lfFaceName , 16, _TEXT("Courier New"));
#else
		_tcscpy((TCHAR*) logFont.lfFaceName , _TEXT("Courier New"));
#endif
		
		hFont = CreateFontIndirect(&logFont);
		hOldFont = (HFONT)SelectObject(hDC, hFont);
		bCreate = true;
	}
	//HFONT hOldFont = (HFONT)SelectObject(hDC, hFont);
	GetTextMetrics(hDC, &stTM );
 
	// 坐标变换矩阵 , 但这种转换时 , 由于精度舍入的原因 , 取得的字体点阵的质量很差 ,
	// 给 stFont.lfEscapement 变量赋值 , 似乎微软做过优化 , 取得字体点阵勉强能说的过去 ,
	double nAngle = logFont.lfEscapement/10.0;
	double nEscapement = nAngle * 3.1415926 / 180.0;
    stM2.eM11 = FloatToFixed(cos(nEscapement));
	stM2.eM12 = FloatToFixed(sin(nEscapement));
	stM2.eM21 = FloatToFixed(-sin(nEscapement));
	stM2.eM22 = FloatToFixed(cos(nEscapement));
 
 /*		stM2 . eM11 = FloatToFixed (1.0);
	stM2 . eM12 = FloatToFixed (0.0);
	stM2 . eM21 = FloatToFixed (0.0);
	stM2 . eM22 = FloatToFixed (1.0);*/
 
    int nChar = 0; 
    int nSx = ptPos.x;
    int nSy = ptPos.y;
 
	int nFontSpace = 0;
 
	int nCx = 0;
    int nCy = 0;

	COLORREF textColor = GetTextColor(hDC);
 
    for(int i = 0; i < (int)strText.length(); ++i)
    {
		//Get character
#if defined(_UNICODE) || defined(UNICODE)
		nChar = strText.at(i);
#else
        if ( strText.at(i) >= 0)
		{
			nChar = strText.at(i);
		}
        else
        {
			// 宽字节
            int th = strText.at(i);
            int tl = strText.at(i+1);
            nChar = (( th & 0x00ff)<<8) + ( tl & 0x00ff);
            ++i;
        }
#endif
 
		// 得到字体轮廓信息的尺寸
		dwSize = GetGlyphOutline(hDC, nChar, GGO_BITMAP, &stGM, 0L, NULL, &stM2 );
		// 定义缓冲区
		BYTE * pBuffer = new BYTE[dwSize];
		memset ( pBuffer, 0, dwSize );
		// 取得字体轮廓
		GetGlyphOutline(hDC, nChar, GGO_BITMAP, &stGM, dwSize, pBuffer, &stM2 );
		int nStride = dwSize / stGM.gmBlackBoxY;
		
		// 轮廓数据
		OUTLINETEXTMETRIC    stOtm;
		memset( &stOtm , 0, sizeof(stOtm) ); 
		stOtm.otmSize = sizeof(stOtm ); 
		GetOutlineTextMetrics(hDC, sizeof(stOtm ), &stOtm );
 
		//x 的偏移量
		int nXOffset = stGM.gmptGlyphOrigin.x;
		//y 的偏移量    字的顶部 - y 方向原点  都是相对于 baseline 
		int nYOffset = stOtm.otmAscent - stGM.gmptGlyphOrigin.y;

		int x, y, k;
		for (y = 0; y < (int)stGM.gmBlackBoxY; ++y )
		{
			for (x = 0; x < nStride; ++x )
			{
				for (k =0; k < 8; ++k )
				{
					if ( ( pBuffer[y * nStride + x] >> ( 7- k ) ) & 1 )
					{
						int nX = nCx + 8 * x + k + nXOffset;
						int nY = nCy + y + nYOffset;
						
						SetPixel(hDC, nSx + nX , nSy + nY , textColor);
					}
				}
			}
		}
 
		// 设置下一个字符的位置
		nCx += stGM.gmCellIncX ;
        nCx += nFontSpace ;
        nCy += stGM.gmCellIncY ;
		delete []pBuffer ;
    }

    if(bCreate)
	{
		SelectObject(hDC, hOldFont);
		DeleteObject(hFont);
	}
}

Declare_Namespace_End