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
#include "../CChartNameSpace.h"
#include "../MyString.h"
#include <windows.h>

Declare_Namespace_CChart

void			GradientLine( HDC hDC, POINT pt1, POINT pt2, int lineStyle, int lineSize, COLORREF cr1, COLORREF cr2, int alpha1=255, int alpha2=255);
void			GradientSides( HDC hDC, POINT pt1, POINT pt2, POINT pt3, POINT pt4, COLORREF crCt, COLORREF crS1, COLORREF crS2);
void			GradientSides( HDC hDC, POINT point[6], COLORREF crCt, COLORREF crS1, COLORREF crS2);
void			GradientRect( HDC hDC, const RECT &rect, int type, COLORREF cr1, COLORREF cr2);
void			GradientRect( HDC hDC, const RECT &rect, bool bHoriz, COLORREF *pCr, long *pCord, int nCord);
void			GradientEllipse( HDC hDC, const RECT &rect, COLORREF cr1, COLORREF cr2);
//void			MyGetTextExtentPoint(HDC hDC, const LOGFONT *logFont, tstring str, UINT uFormat, LPSIZE lpSize);
void			EraseRectGap( HDC hDC, const RECT &outerRect, const RECT &innerRect, COLORREF color);
void			EraseEllipse( HDC hDC, const RECT &rect, COLORREF color);
void			FillRct(HDC hDC, const RECT &rect, COLORREF color);
void			DrawPixel(HDC hDC, int x, int y, COLORREF color);	/* [DX-FULLSWAP-P4D-api] */
bool			FillPolygonSolid(HDC hDC, const POINT *pts, int nCount, HBRUSH hBrush);	/* [DX-FULLSWAP-P4J-api] */
bool FillPolygonBrush(HDC hDC, HRGN hRgn, HBRUSH hBrush);	/* [DX-P5A-api] */
bool FillCurrentPathBrush(HDC hDC, HBRUSH hBrush);	/* [DX-P5A-api] */
bool DrawRectBrushGuarded(HDC hDC, const RECT &rect);	/* [DX-P5A-rect-api] */
bool StretchBitmapHalftone(HDC hDC, int x, int y, int w, int h, HBITMAP hbm, int sw, int sh);	/* [DX-P5B-api] */
bool			DrawRectEdgeGuarded(HDC hDC, const RECT &rect);	/* [DX-FULLSWAP-P4K-api] */
bool			DrawRectMixedGuarded(HDC hDC, const RECT &rect);	/* [DX-FULLSWAP-P4L-api] */
bool			DrawRectFillGuarded(HDC hDC, const RECT &rect);	/* [DX-FULLSWAP-P4M-api] */
void			DrawRectEdge(HDC hDC, const RECT &rect, COLORREF color, int nLineSize, int nLineStyle);

RECT			GetTextRectAroundEllipse(HDC hDC, const RECT &ellipseRect, RECT *outerRect, double tht, double scalex, double scaley, tstring str, LOGFONT &logFont, int innerGap = 4, bool outer = true);
void			DrawCircleEdge(HDC hDC, double ctx, double cty, double radius, bool toInner = true, double thick = 3, double angle1 = 135, COLORREF cr1 = RGB(150, 150, 150), COLORREF cr2 = RGB(200, 200, 200));
void			DrawArrowInCircle(HDC hDC, POINT point, int nRadius, double angle, COLORREF fillColor, COLORREF arrowColor);
void			FillEllipse(HDC hDC, POINT point, int a, int b, COLORREF fillColor);
void			DrawLine(HDC hDC, const RECT &plotRect, double *pt1, double *pt2, double *xRange, double *yRange, COLORREF cr, int nLineWidth, int nLineStyle);
void			DrawLine(HDC hDC, const RECT &plotRect, double x1, double y1, double x2, double y2, double *xRange, double *yRange, COLORREF cr, int nLineWidth, int nLineStyle);
void			DrawLine(HDC hDC, POINT pt1, POINT pt2, int style, int width, COLORREF cr);
void			DrawLine(HDC hDC, long x1, long y1, long x2, long y2, int style, int width, COLORREF cr);
void			DrawArrowLine(HDC hDC, POINT pt1, POINT pt2, int alpha, COLORREF cr, int nLineWidth, int nLineStyle);
void			DrawRect(HDC hDC, const RECT &plotRect, double *lt, double *rb, double *xRange, double *yRange, COLORREF cr, int nLineSize, int nLineStyle, bool bFill, COLORREF fillColor);
void			DrawRect(HDC hDC, const RECT &plotRect, double left, double top, double right, double bottom, double *xRange, double *yRange, COLORREF cr, int nLineSize, int nLineStyle, bool bFill, COLORREF fillColor);	
void			DrawRect3Sides(HDC hDC, const RECT &rect, int nWhichLost, COLORREF crLine, int nLineSize, int nLineStyle);
void			DrawTextInRect(HDC hDC, const RECT &rect, const tstring &text, const LOGFONT *logFont, int backmode, COLORREF color, UINT format = DT_CENTER | DT_BOTTOM, LOGFONT *lfReal=0);
void			DrawColorTextInRect(HDC hDC, const RECT &rect, tstring text, const LOGFONT *logFont, int backmode, COLORREF color, UINT format = DT_CENTER | DT_BOTTOM, LOGFONT *lfReal=0);
RECT			GetTextRect(HDC hDC, POINT ptLT, tstring text, LOGFONT *logFont, bool bConfine=false, RECT *lpRect=0, bool bLT=true);
void			DrawTriangle(HDC hDC, RECT rect, int direction, COLORREF cr, int nLineSize, int nLineStyle, bool bFill, COLORREF fillColor, bool b3D=true);
void			DrawCheckBox(HDC hDC, RECT rect, COLORREF color, bool checked);
void			DrawRoundRectange(HDC hDC, float x, float y, float width, float height, float arcRatio, COLORREF lineColor, float lineWidth);
void			FillRoundRectange(HDC hDC, float x, float y, float width, float height, float arcRatio, COLORREF fillColor);

//function for elastic text
void			DrawVectorText(HDC hDC, const tstring &strText, POINT ptPos);

bool DrawTextGuarded(HDC hDC, LPCTSTR lpString, int nCount, LPRECT lpRect, UINT uFormat);	/* [DX-P6A-text-api] */
bool TextOutGuarded(HDC hDC, int x, int y, LPCTSTR lpString, int nCount);	/* [DX-P6A-text-api] */
bool LineToGuarded(HDC hDC, int x, int y);	/* [DX-P6B-line-api] */
bool PolylineGuarded(HDC hDC, const POINT *pts, int nCount);	/* [DX-P6B-line-api] */
bool PieGuarded(HDC hDC, int x1, int y1, int x2, int y2, int xr, int yr, int xs, int ys);	/* [DX-P6B-pie-api] */
bool BitBltGuarded(HDC hDC, int xDest, int yDest, int wDest, int hDest, HDC hSrcDC, int xSrc, int ySrc, DWORD rop);	/* [DX-P6C-blt-api] */
bool StretchBltGuarded(HDC hDC, int xDest, int yDest, int wDest, int hDest, HDC hSrcDC, int xSrc, int ySrc, int wSrc, int hSrcH, DWORD rop);	/* [DX-P6C-blt-api] */
bool AlphaBlendGuarded(HDC hDC, int xDest, int yDest, int wDest, int hDest, HDC hSrcDC, int xSrc, int ySrc, int wSrc, int hSrcH, BLENDFUNCTION blend);	/* [DX-P6C-alpha-api] */
bool PlgBltGuarded(HDC hDC, const POINT *parallel, HDC hSrcDC, int xSrc, int ySrc, int wSrc, int hSrcH, HBITMAP hbmMask, int xMask, int yMask);	/* [DX-P6C-plg-api] */
bool DrawRectFullGuarded(HDC hDC, int left, int top, int right, int bottom);	/* [DX-P6D-rect-api] */
Declare_Namespace_End