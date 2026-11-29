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
#include "CanvasImpl.h"

Declare_Namespace_CChart

void	DrawWaterMark(HDC hDC, const RECT &plotRect, const tstring &str, int nSize, COLORREF cr, int alpha, const tstring &fontname)
{
	Graphics graph(hDC);

	long fontsize = nSize;
#if defined(_UNICODE) || defined(UNICODE)
	FontFamily fontFamily(fontname.c_str());
#else
	FontFamily fontFamily(mymbs2wcs(fontname).c_str());
#endif
	Gdiplus::Font font(&fontFamily, (Gdiplus::REAL)fontsize, FontStyleItalic, UnitPixel);
	SolidBrush solidBrush(Color(alpha, GetRValue(cr), GetGValue(cr), GetBValue(cr)));

	SIZE txtSize;
	LOGFONT logFont;
	wstring wstr;
#if defined(_UNICODE) || defined(UNICODE)
	font.GetLogFontW(&graph, &logFont);
	wstr = str;
#else
	font.GetLogFontA(&graph, &logFont);
	wstr = mymbs2wcs(str);
#endif
	MyGetTextExtentPoint(hDC, &logFont, str, DT_LEFT, &txtSize);
	PointF pointF((Gdiplus::REAL)(plotRect.left+Width(plotRect)/2.0-txtSize.cx/2.0), (Gdiplus::REAL)(plotRect.top+Height(plotRect)/2.0-txtSize.cy/2.0));

	graph.DrawString(wstr.c_str(), (int)wstr.length(), &font, pointF, &solidBrush);
}

void	DrawRoundRect(HDC hDC, RECT destRect, COLORREF edgeColor, int edgeSize, int edgeStyle, int conorRadius)
{
	Graphics graph(hDC);
	graph.SetSmoothingMode(SmoothingModeHighQuality);
	
	Color cr(GetRValue(edgeColor), GetRValue(edgeColor), GetRValue(edgeColor));
	Pen pen(cr, (float)edgeSize);
	pen.SetDashStyle((enum Gdiplus::DashStyle)edgeStyle);
	GraphicsPath path;
	float width, height;
	width = (float)conorRadius;
	height = width * Height(destRect) / (float)Width(destRect);
	path.AddArc(float(destRect.left), float(destRect.top), float(2 * width), float(2 * height), 180.0, 90.0);
	path.AddArc(float(destRect.right - 2 * width), float(destRect.top), float(2 * width), float(2 * height), 270.0, 90.0);
	path.AddArc(float(destRect.right - 2 * width), float(destRect.bottom - 2 * height), float(2 * width), float(2 * height), 0.0, 90.0);
	path.AddArc(float(destRect.left), float(destRect.bottom - 2 * height), float(2 * width), float(2 * height), 90.0, 90.0);
	path.CloseAllFigures();
	graph.DrawPath(&pen, &path);
}

Declare_Namespace_End