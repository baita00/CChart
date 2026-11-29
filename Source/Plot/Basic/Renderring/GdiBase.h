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

void			MyGetTextExtentPoint(HDC hDC, const LOGFONT *logFont, tstring str, UINT uFormat, LPSIZE lpSize);

void			OffsetPoints(POINT *pPoint, int nLen, long dx, long dy);
void			OffsetPoint(POINT &point, long dx, long dy);
void			OffsetPoint(POINT *point, long dx, long dy);

HDC				CreateMemDC(HDC hDC, HBITMAP &hOldBmp);
void			ReleaseMemDC(HDC hMemDC, HBITMAP hOldBmp);
HBITMAP			HBitmapFromFile(tstring fileName);
HBITMAP			HBitmapFromWnd(HWND hWnd);
HBITMAP			HBitmapFromWnd(HWND hWnd, const RECT &rect);
HBITMAP			HBitmapFromDC(HDC hDC);
HBITMAP			HBitmapFromDC(HDC hDC, const RECT &rect);
void			HBitmapToDC(HBITMAP hBm, HDC &hDC);
HBITMAP			CopyHBitmap(HBITMAP hSourceBitmap);
bool			HBitmapCmp(HBITMAP hb1, HBITMAP hb2);
COLORREF		MyGetPixel(HBITMAP hBm, int x, int y);
SIZE			GetBitmapSize(HBITMAP hBitmap);
bool			CopyImageToClipBrd(HWND hWnd);
bool			CopyImageToClipBrd(HWND hWnd, const RECT &rect);
bool			CopyImageToClipBrd(HDC hDC);
bool			CopyImageToClipBrd(HDC hDC, const RECT &rect);
bool			SaveImageToFile(HWND hWnd, tstring fileName, tstring fileext);
bool			SaveImageToFile(HDC hDC, tstring fileName, tstring fileext);
bool			SaveHBitmapToFile(HBITMAP hBm, tstring fileName, tstring fileext);

BOOL			MyClientToScreen(HWND hWnd, LPRECT lpRect);
BOOL			MyScreenToClient(HWND hWnd, LPRECT lpRect);

bool			RectValid(const RECT &rect);
bool			RectEqual(const RECT &rect1, const RECT &rect2);
long			Width(const RECT &rect);
long			Height(const RECT &rect);
float			GetCenterX(const RECT &rect);
float			GetCenterY(const RECT &rect);
bool			SquareRect(RECT &rect);
bool			ScaleRect(RECT &rect, double xlow, double xhigh, double ylow, double yhigh);
void			NormalizeRect(RECT &rect);
void			ConfineRect(RECT &rect, RECT edgeRect);

long			GetPlotCord(double val, const RECT &plotRect, const double *range, bool bOpposite, bool bX, double fScale);
double			GetPlotValue(int cord, const  RECT &plotRect, const double *range, bool bOpposite, bool bX, double fScale);
long			GetGapCord(double fGapVal, const RECT &plotRect, const double *range, bool bX, double fScale = -1);
double			GetGapValue(long nGapCord, const RECT &plotRect, const double *range, bool bX, double fScale = -1);
double			GetPlotScale(const RECT &plotRect, const double *range, bool bX);

bool			PtNearLine(POINT point, POINT point1, POINT point2);

Declare_Namespace_End