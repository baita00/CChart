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
#include "RenderActions.h"	/* [DX-P6A-text] */
#include "../PlotUtility.h"
#include "../MyConst.h"

#include "GdiBase.h"
#include "RenderBackend.h"	/* [FIX P3-2] */
#include "RenderBackendD3D11P3.h"	/* [FIX P3-2] */

#include <math.h>
#include <float.h>
#include "../../Accessary/Dib/dib.h"

using namespace NsCChart;

Declare_Namespace_CChart

void		MyGetTextExtentPoint(HDC hDC, const LOGFONT *logFont, tstring str, UINT uFormat, LPSIZE lpSize)
{
	HFONT hFont, hOldFont;
	if(logFont!=0)
	{
		hFont = CreateFontIndirect(logFont);
	}
	else
	{
		LOGFONT lf = { 0 };
		::GetObject(::GetStockObject(DEFAULT_GUI_FONT), sizeof(LOGFONT), &lf);
		hFont = CreateFontIndirect(&lf);
	}
	hOldFont = (HFONT)SelectObject(hDC, hFont);

	RECT rect = {0, 0, 0, 0};
	if(!DrawTextGuarded(hDC, str.c_str(), (int)str.length(), &rect, uFormat | DT_CALCRECT)) DrawText(hDC, str.c_str(), (int)str.length(), &rect, uFormat | DT_CALCRECT) /* [DX-P6A-text] */;
	lpSize->cx = rect.right - rect.left;
	lpSize->cy = rect.bottom - rect.top;

	/* [FIX P3-2] DirectWrite metric bridge; GDI remains authoritative. */
	if(RBGetCurrentBackend() == kRenderBackendD3D11 && lpSize)
	{
		SIZE alignedSize;
		if(RBD3D11P3MeasureTextAligned(hDC, logFont, str.c_str(), *lpSize, &alignedSize))
			*lpSize = alignedSize;
	}

	SelectObject(hDC, hOldFont);
	DeleteObject(hFont);
}

void		OffsetPoints(POINT *pPoint, int nLen, long dx, long dy)
{
	for(int i=0; i<nLen; ++i)
	{
		pPoint[i].x += dx;
		pPoint[i].y += dy;
	}
}

void		OffsetPoint(POINT &point, long dx, long dy)
{
	point.x += dx;
	point.y += dy;
}

void		OffsetPoint(POINT *point, long dx, long dy)
{
	point->x += dx;
	point->y += dy;
}

HDC		CreateMemDC(HDC hDC, HBITMAP &hOldBmp)
{
	HDC hMemDC;
	hMemDC = CreateCompatibleDC(hDC);
	
	HBITMAP hBm;
	RECT rt;
	GetClipBox(hDC, &rt);
	if(!RectValid(rt))GetClientRect(WindowFromDC(hDC), &rt);
	hBm = CreateCompatibleBitmap(hDC, rt.right-rt.left, rt.bottom-rt.top);
	hOldBmp = (HBITMAP)SelectObject(hMemDC, hBm);
	BitBlt(hMemDC, rt.left, rt.top, rt.right-rt.left, rt.bottom-rt.top, hDC, rt.left, rt.top, SRCCOPY);
		
	return hMemDC;
}

void	ReleaseMemDC(HDC hMemDC, HBITMAP hOldBmp)
{
	HBITMAP hBm = (HBITMAP)SelectObject(hMemDC, hOldBmp);
	DeleteObject(hBm);
	DeleteDC(hMemDC);
}

HBITMAP HBitmapFromFile(tstring fileName)
{
	wstring name;
#if defined(_UNICODE) || defined(UNICODE)
	name = fileName;
#else
	if(!mymbs2wcs(fileName, name))return 0;
#endif
	Bitmap bitmap(name.c_str());
	if(bitmap.GetLastStatus() != Ok)return NULL;

	HBITMAP hBitmap;
	Color bgColor(255, 255, 255, 255);
	
	bitmap.GetHBITMAP(bgColor, &hBitmap);
	return hBitmap;
	
/*	string name;
#if defined(_UNICODE) || defined(UNICODE)
	name = mywcs2mbs(fileName);
#else
	name = fileName;
#endif
	HANDLE hDIB = OpenDIB(name.c_str());
	HPALETTE hPal = CreateDIBPalette(hDIB);
	HBITMAP hBitmap = BitmapFromDIB(hDIB, hPal);
	DeleteObject(hPal);
	DeleteObject(hDIB);

	return hBitmap;*/
}

HBITMAP HBitmapFromWnd(HWND hWnd)
{
	if(!IsWindow(hWnd))
		return 0;
	HDC hDC = GetDC(hWnd);
	HBITMAP hBm = HBitmapFromDC(hDC);
	ReleaseDC(hWnd, hDC);
	return hBm;
}

HBITMAP HBitmapFromWnd(HWND hWnd, const RECT &rect)
{
	if(!IsWindow(hWnd))
		return 0;
	HDC hDC = GetDC(hWnd);
	HBITMAP hBm = HBitmapFromDC(hDC, rect);
	ReleaseDC(hWnd, hDC);
	return hBm;
}

HBITMAP HBitmapFromDC(HDC hDC)
{
	RECT rt;
	GetClipBox(hDC, &rt);
	if(!RectValid(rt))GetClientRect(WindowFromDC(hDC), &rt);

	return HBitmapFromDC(hDC, rt);
/*	HDC hMemDC;
	hMemDC = CreateCompatibleDC(hDC);
	
	HBITMAP hBm, hOldBm;
	RECT rt;
	GetClipBox(hDC, &rt);
	if(!RectValid(rt))GetClientRect(WindowFromDC(hDC), &rt);
	hBm = CreateCompatibleBitmap(hDC, rt.right-rt.left, rt.bottom-rt.top);
	hOldBm = (HBITMAP)SelectObject(hMemDC, hBm);
	BitBlt(hMemDC, rt.left, rt.top, rt.right-rt.left, rt.bottom-rt.top, hDC, rt.left, rt.top, SRCCOPY);
	hBm = (HBITMAP)SelectObject(hMemDC, hOldBm);
	
	DeleteDC(hMemDC);
	
	return hBm;*/
}

HBITMAP HBitmapFromDC(HDC hDC, const RECT &rect)
{
	HDC hMemDC;
	hMemDC = CreateCompatibleDC(hDC);
	
	HBITMAP hBm, hOldBm;
	hBm = CreateCompatibleBitmap(hDC, rect.right-rect.left, rect.bottom-rect.top);
	hOldBm = (HBITMAP)SelectObject(hMemDC, hBm);
	//BitBlt(hMemDC, rect.left, rect.top, rect.right-rect.left, rect.bottom-rect.top, hDC, rect.left, rect.top, SRCCOPY);
	BitBlt(hMemDC, 0, 0, rect.right-rect.left, rect.bottom-rect.top, hDC, rect.left, rect.top, SRCCOPY);
	hBm = (HBITMAP)SelectObject(hMemDC, hOldBm);
	
	DeleteDC(hMemDC);
	
	return hBm;
}

void	HBitmapToDC(HBITMAP hBm, HDC &hDC)
{
	HBITMAP hOld;

	BITMAP bm;
	GetObject(hBm, sizeof(BITMAP), &bm);
	HDC mdc = CreateCompatibleDC(hDC);
	hOld = (HBITMAP)SelectObject(mdc, hBm);
	::BitBlt(hDC, 0, 0, bm.bmWidth, bm.bmHeight, mdc, 0, 0, SRCCOPY);
	SelectObject(mdc, hOld);
	DeleteDC(mdc);
}

HBITMAP	CopyHBitmap(HBITMAP hSourceBitmap)
{
	if(!hSourceBitmap)
		return 0;

	HBITMAP hBitmapRet = (HBITMAP)CopyImage( hSourceBitmap, IMAGE_BITMAP, 0, 0, LR_COPYRETURNORG );
	return hBitmapRet;
}

bool	HBitmapCmp(HBITMAP hb1, HBITMAP hb2)
{
	if(hb1 == hb2)return true;
	if(!hb1 || !hb2)return false;

	long r1, r2;
	BITMAP bm1, bm2;
	bool res;

	r1 = GetObject(hb1, sizeof(BITMAP), &bm1);
	r2 = GetObject(hb2, sizeof(BITMAP), &bm2);

	if(r1==0 || r2==0 || r1!=r2)return false;

	if(memcmp(&bm1, &bm2, 4*sizeof(LONG)+2*sizeof(WORD))!=0)return false;

	BYTE *lpBit1, *lpBit2;
	lpBit1 = new BYTE[bm1.bmWidth*bm1.bmHeight];
	lpBit2 = new BYTE[bm2.bmWidth*bm2.bmHeight];
	r1 = GetBitmapBits(hb1, bm1.bmWidth*bm1.bmHeight, lpBit1);
	r2 = GetBitmapBits(hb2, bm2.bmWidth*bm2.bmHeight, lpBit2);
	if(r1==0 || r2==0 || r1!=r2)
	{
		res = false;
	}
	else
	{
		res = memcmp(lpBit1, lpBit2, bm1.bmWidth*bm1.bmHeight)==0;
	}
	delete []lpBit1;
	delete []lpBit2;
	return res;
}

COLORREF	MyGetPixel(HBITMAP hBm, int x, int y)
{
	if(!hBm)return RGB(0, 0, 0);

	Bitmap bm(hBm, 0);
	if(x<0 || x>= (int)bm.GetWidth() || y<0 || y>= (int)bm.GetHeight())return RGB(0, 0, 0);

	Color cr;
	bm.GetPixel(x, y, &cr);

	return RGB(cr.GetR(), cr.GetG(), cr.GetB());
}

SIZE	GetBitmapSize(HBITMAP hBitmap)
{
	SIZE bitmapSize = {0, 0};
	
	if(!hBitmap)return bitmapSize;
	
	BITMAP bm;
	int ret = GetObject(hBitmap, sizeof(BITMAP), &bm);
	if(ret)
	{
		bitmapSize.cx = bm.bmWidth;
		bitmapSize.cy = bm.bmHeight;
	}
	return bitmapSize;
}

bool	CopyImageToClipBrd(HWND hWnd)
{
	HDC hDC = GetDC(hWnd);
	bool ret = CopyImageToClipBrd(hDC);
	ReleaseDC(hWnd, hDC);
	return ret;
/*	HBITMAP hBm = HBitmapFromWnd(hWnd);
	if(!hBm)
		return false;

	BITMAP bm;
	GetObject(hBm, sizeof(BITMAP), &bm);

	HANDLE hDib;
	hDib = DIBFromBitmap(hBm, 0, bm.bmBitsPixel, 0);
	if(!hDib)
	{
		DeleteObject(hBm);
		return false;
	}
	
	if (OpenClipboard(hWnd))
	{
		//BeginWaitCursor();
		EmptyClipboard();
		SetClipboardData (CF_DIB, hDib );
		CloseClipboard();
		//EndWaitCursor();

		DeleteObject(hBm);
		DeleteObject(hDib);
		return true;
	}
	DeleteObject(hBm);
	DeleteObject(hDib);
	return false;*/
}

bool	CopyImageToClipBrd(HWND hWnd, const RECT &rect)
{
	HDC hDC = GetDC(hWnd);
	bool ret = CopyImageToClipBrd(hDC, rect);
	ReleaseDC(hWnd, hDC);
	return ret;
}

bool	CopyImageToClipBrd(HDC hDC)
{
	RECT rect;
	GetClipBox(hDC, &rect);
	if(!RectValid(rect))GetClientRect(WindowFromDC(hDC), &rect);
	return CopyImageToClipBrd(hDC, rect);
/*	HBITMAP hBm = HBitmapFromDC(hDC);
	if(!hBm)return false;
	
	BITMAP bm;
	GetObject(hBm, sizeof(BITMAP), &bm);
	
	HANDLE hDib;
	hDib = DIBFromBitmap(hBm, 0, bm.bmBitsPixel, 0);
	if(!hDib)
	{
		DeleteObject(hBm);
		return false;
	}
	
	if(OpenClipboard(WindowFromDC(hDC)))
	{
		//BeginWaitCursor();
		EmptyClipboard();
		SetClipboardData (CF_DIB, hDib );
		CloseClipboard();
		//EndWaitCursor();
		
		DeleteObject(hBm);
		DeleteObject(hDib);
		return true;
	}
	DeleteObject(hBm);
	DeleteObject(hDib);
	return false;*/
}

bool	CopyImageToClipBrd(HDC hDC, const RECT &rect)
{
	HBITMAP hBm = HBitmapFromDC(hDC, rect);
	if(!hBm)return false;
	
	BITMAP bm;
	GetObject(hBm, sizeof(BITMAP), &bm);
	
	HANDLE hDib;
	hDib = DIBFromBitmap(hBm, 0, bm.bmBitsPixel, 0);
	if(!hDib)
	{
		DeleteObject(hBm);
		return false;
	}
	
	if(OpenClipboard(WindowFromDC(hDC)))
	{
		//BeginWaitCursor();
		EmptyClipboard();
		SetClipboardData (CF_DIB, hDib );
		CloseClipboard();
		//EndWaitCursor();
		
		DeleteObject(hBm);
		DeleteObject(hDib);
		return true;
	}
	DeleteObject(hBm);
	DeleteObject(hDib);
	return false;
}

bool	SaveImageToFile(HWND hWnd, tstring fileName, tstring fileext)
{
	HDC hDC = GetDC(hWnd);
	bool ret = SaveImageToFile(hDC, fileName, fileext);
	ReleaseDC(hWnd, hDC);
	return ret;
/*	Sleep(100);
	
	HBITMAP hBm = HBitmapFromWnd(hWnd);
	if(!hBm)return false;

	SaveHBitmapToFile(hBm, fileName, fileext);
	
	DeleteObject(hBm);
	
	return true;*/
}

bool	SaveImageToFile(HDC hDC, tstring fileName, tstring fileext)
{
	Sleep(100);
	
	HBITMAP hBm = HBitmapFromDC(hDC);
	if(!hBm)return false;
	
	SaveHBitmapToFile(hBm, fileName, fileext);
	
	DeleteObject(hBm);
	
	return true;
}

bool	SaveHBitmapToFile(HBITMAP hBm, tstring fileName, tstring fileext)
{
	if(!hBm)return false;
	
	BITMAP bm;
	GetObject(hBm, sizeof(BITMAP), &bm);
	
	HANDLE hDib;
	hDib = DIBFromBitmap(hBm, 0, bm.bmBitsPixel, 0);
	if(!hDib)
	{
		DeleteObject(hBm);
		return false;
	}

	// The saving action is replaced by GDI+ now
	string_toupper(fileext);
	if (fileext == _TEXT("JPG"))fileext = _TEXT("JPEG");
	else if (fileext == _TEXT("TIF"))fileext = _TEXT("TIFF");
	
	CLSID clsid;
	if (GetEncoderClassID(fileext.c_str(), &clsid))// function declared myself
	{
		HPALETTE hPal = CreateDIBPalette(hDib);
		Bitmap *bitmap = Bitmap::FromHBITMAP(hBm, hPal);

#if defined(_UNICODE) || defined(UNICODE)
		bitmap->Save(fileName.c_str(), &clsid, NULL);
#else
		wstring name;
		if(!mymbs2wcs(fileName, name)){ delete bitmap; DeleteObject(hPal); return false; }	/* [FIX G-32] release hPal on early return */
		bitmap->Save(name.c_str(), &clsid, NULL);
#endif

		if (bitmap->GetLastStatus() != Ok) 
			MessageBox(NULL, _TEXT("Error occur when saving image!"), _TEXT("Error"), MB_OK);
		delete bitmap;
		DeleteObject(hPal);	/* [FIX G-32] GDI+ does not own the palette */
	}
	else
	{
		MessageBox(NULL, _TEXT("Decoder not found!"), _TEXT("Error"), MB_OK);
	}

/*
	// The following is the old GDI code, now commented
	string name;
#if defined(_UNICODE) || defined(UNICODE)
	name = mywcs2mbs(fileName);
#else
	name = fileName;
#endif
	if(!WriteDIB(name.c_str(), hDib))
	{
		DeleteObject(hBm);
		DeleteObject(hDib);
		return false;
	}
*/

	DeleteObject(hDib);

	return true;
}

BOOL			MyClientToScreen(HWND hWnd, LPRECT lpRect)
{
	if(!ClientToScreen(hWnd, (LPPOINT)lpRect))return FALSE;
	if(!ClientToScreen(hWnd, (LPPOINT)lpRect+1))return FALSE;
	return TRUE;
}
BOOL			MyScreenToClient(HWND hWnd, LPRECT lpRect)
{
	if(!ScreenToClient(hWnd, (LPPOINT)lpRect))return FALSE;
	if(!ScreenToClient(hWnd, (LPPOINT)lpRect+1))return FALSE;
	return TRUE;
}

bool	RectValid(const RECT &rect)
{
	return rect.left<rect.right && rect.top<rect.bottom;
}

bool	RectEqual(const RECT &rect1, const RECT &rect2)
{
	return memcmp(&rect1, &rect2, sizeof(RECT))==0;
}

long	Width(const RECT &rect)
{
	return abs(rect.right - rect.left);
}

long	Height(const RECT &rect)
{
	return abs(rect.bottom - rect.top);
}

float	GetCenterX(const RECT &rect)
{
	return (rect.left + rect.right)/2.0f;
}

float	GetCenterY(const RECT &rect)
{
	return (rect.top + rect.bottom)/2.0f;
}

bool	SquareRect(RECT &rect)
{
	if( abs( rect.right - rect.left ) > abs( rect.bottom - rect.top ) )
	{
		rect.right = rect.left + abs( rect.bottom - rect.top );
	}
	else
	{
		rect.bottom = rect.top + abs( rect.right - rect.left );
	}
	return true;
}

bool	ScaleRect(RECT &rect, double xlow, double xhigh, double ylow, double yhigh)
{
	if(fabs(xlow - xhigh)<fMinVal || fabs(ylow-yhigh)<fMinVal)return false;

	double dataRatio = fabs(yhigh - ylow)/fabs(xhigh - xlow);
	double rectRatio = Height(rect)/(double)Width(rect);

	if(dataRatio > rectRatio)
	{
		rect.right = long(rect.left + Height(rect) / dataRatio);
	}
	else
	{
		rect.bottom = long(rect.top + Width(rect) * dataRatio);
	}
	return true;
}

void	NormalizeRect(RECT &rect)
{
	if(rect.left > rect.right) std::swap(rect.left, rect.right);
	if(rect.top > rect.bottom) std::swap(rect.top, rect.bottom);
}

void	ConfineRect(RECT &rect, RECT edgeRect)
{
	if(rect.left<edgeRect.left)
	{
		OffsetRect(&rect, edgeRect.left - rect.left, 0);
	}
	if(rect.right>edgeRect.right)
	{
		OffsetRect(&rect, edgeRect.right - rect.right, 0);
	}
	if(rect.bottom>edgeRect.bottom)
	{
		OffsetRect(&rect, 0, edgeRect.bottom - rect.bottom);
	}
	if(rect.top<edgeRect.top)
	{
		OffsetRect(&rect, 0, edgeRect.top - rect.top);
	}
}

long	GetPlotCord(double val, const RECT &plotRect, const double *range, bool bOpposite, bool bX, double fScale)
{
	if(MyRange(range) < DBL_EPSILON) return bX ? (!bOpposite? plotRect.left : plotRect.right) : (!bOpposite? plotRect.bottom : plotRect.top); // [FIX GH-F1] degenerate axis: no div-by-zero
	if(fScale<=0)
	{
		fScale = (bX?Width(plotRect):Height(plotRect))/MyRange(range);
	}
	long gap = (long)( (val-range[0])*fScale + 0.5 );
	return bX ? (!bOpposite?(plotRect.left+gap):(plotRect.right-gap)) : (!bOpposite?(plotRect.bottom-gap):(plotRect.top+gap));
}

double	GetPlotValue(int cord, const RECT &plotRect, const double *range, bool bOpposite, bool bX, double fScale)
{
	if(MyRange(range) < DBL_EPSILON) return range[0]; // [FIX GH-F1]
	if(fScale<=0)
	{
		fScale = (bX?Width(plotRect):Height(plotRect))/MyRange(range);
	}
	double gap;
	gap = bX ? (!bOpposite?(cord-plotRect.left):(plotRect.right-cord)) : (!bOpposite?(plotRect.bottom-cord):(cord-plotRect.top)); 
	return range[0] + gap/fScale;
}

long			GetGapCord(double fGapVal, const RECT &plotRect, const double *range, bool bX, double fScale)
{
	if(MyRange(range) < DBL_EPSILON) return 0; // [FIX GH-F1]
	if(fScale<=0)
	{
		fScale = (bX?Width(plotRect):Height(plotRect))/MyRange(range);
	}
	return long(fGapVal*fScale);
}

double			GetGapValue(long nGapCord, const RECT &plotRect, const double *range, bool bX, double fScale)
{
	if(MyRange(range) < DBL_EPSILON) return 0; // [FIX GH-F1]
	if(fScale<=0)
	{
		fScale = (bX?Width(plotRect):Height(plotRect))/MyRange(range);
	}
	return nGapCord/fScale;
}

double			GetPlotScale(const RECT &plotRect, const double *range, bool bX)
{
	if(MyRange(range)<DBL_EPSILON)return 0.0;
	return (bX?Width(plotRect):Height(plotRect))/MyRange(range);
}

bool	PtNearLine(POINT point, POINT point1, POINT point2)
{
	double dltM = 2.0;
	
	if(point1.x == point2.x && point1.y == point2.y) return false;
	
	if(point1.x == point2.x)
	{
		if(fabs(double(point.x - point1.x)) <= dltM && (point.y - point2.y)*(point.y - point1.y)<=0.0 )
			return true;
		else
			return false;
	}
	else
	{
		double y = point1.y + (point2.y - point1.y)*(point.x - point1.x)/double(point2.x - point1.x);
		if(fabs(double(y - point.y)) <= dltM && (point.y - point2.y)*(point.y - point1.y)<=0.0)
			return true;
		else
			return false;
	}
}


Declare_Namespace_End