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

#include <windows.h>
#include <commdlg.h>

//#include "./Dialogs/DefPlotSettingDialogs/CopyRightDlg.h"
//#include "./Dialogs/DefPlotSettingDialogs.h"
//#include "./Dialogs/DefAxisSettingDialogs.h"
//#include "./Dialogs/DefDataSettingDialogs.h"
//#include "./ContextMenu/DefContextMenu.h"

#include "../MyString.h"
#include "../CChartNameSpace.h"

using namespace std;

#pragma comment(lib,"comctl32.lib")

Declare_Namespace_CChart

tstring	GetFontDescription( LOGFONT *font );

UINT	GetPopupCheckedFlag( BOOL how );
bool	ShowFileDialog(HWND hWnd, bool open, tstring &filename, tstring &fileext, tstring &filepath,
					   LPCTSTR filter = _TEXT("Text Files(*.txt)\0*.TXT\0All Files(*.*)\0*.*\0\0"),
					   LPCTSTR defExt = _TEXT("txt"));
bool	ShowFontDialog(HWND hWnd, LOGFONT &logfont, COLORREF &color);
bool	ShowColorDialog(HWND hWnd, COLORREF &cr);
bool	ShowPrintDialog(HWND hWnd, bool stretch);
bool	ShowPrintDialog(HDC hDC, bool stretch);

void	MyPrint(DOCINFO &docInfo, PRINTDLG &pd, HBITMAP &hBitmap, bool stretch);

template<class PlotT>
bool	ShowPrintDialog(HWND hWnd, bool stretch, PlotT plot)
{
	HDC hDC = GetDC(hWnd);
	bool ret = ShowPrintDialog(hDC, stretch, plot);
	ReleaseDC(hWnd, hDC);
	return ret;
}

template<class PlotT>
bool	ShowPrintDialog(HWND hWnd, bool stretch, PlotT plot, const RECT &rect)
{
	HDC hDC = GetDC(hWnd);
	bool ret = ShowPrintDialog(hDC, stretch, plot, rect);
	ReleaseDC(hWnd, hDC);
	return ret;
}

template<class PlotT>
bool	ShowPrintDialog(HDC hDC, bool stretch, PlotT plot)
{
	RECT rect = plot->GetRealRect();
	return ShowPrintDialog(hDC, stretch, plot, rect);
}

template<class PlotT>
bool	ShowPrintDialog(HDC hDC, bool stretch, PlotT plot, const RECT &rect)
{
	DOCINFO docInfo;
	ZeroMemory(&docInfo, sizeof(docInfo));
	
	PRINTDLG pd;
	ZeroMemory(&pd, sizeof(PRINTDLG));
	pd.hwndOwner   = WindowFromDC(hDC);
	
	HDC hMemDC;
	HBITMAP hBm, hOldBm;
	hMemDC = CreateMemDC(hDC, hOldBm);
	plot->OnDraw(hMemDC, plot->GetRealRect());
	//hBm = (HBITMAP)GetCurrentObject(hMemDC,OBJ_BITMAP);
	hBm = HBitmapFromDC(hMemDC, rect);
	ReleaseMemDC(hMemDC, hOldBm);
	
	MyPrint(docInfo, pd, hBm, stretch);
	
	return true;
}

Declare_Namespace_End
