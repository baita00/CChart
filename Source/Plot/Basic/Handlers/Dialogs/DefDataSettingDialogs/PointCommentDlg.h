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
#include <tchar.h>
//class CXYPlotImplI;

#include "../../../../Resources/PlotResources.h"
#include "../../../CChartNameSpace.h"
#include "../../../MyDeclares.h"

Declare_Namespace_CChart

template<class PlotImplT>
void	SetupDataForPointComment(HWND hWnd, PlotImplT *plot)
{
	int nWhichData = plot->GetDealIndex();
	int nIndex=-1;
	tostringstream ostr;
	tstring str;
	if(nWhichData>=0 && nWhichData<(int)plot->GetPlotDataCount() && (plot->GetAbsPlotData(nWhichData)->GetIdxPtLighted()>=0 || plot->GetAbsPlotData(nWhichData)->GetIdxPtSelected()>=0) )
	{
		if(plot->GetAbsPlotData(nWhichData)->GetIdxPtSelected()>=0)
		{
			nIndex = plot->GetAbsPlotData(nWhichData)->GetIdxPtSelected();
		}
		else if(plot->GetAbsPlotData(nWhichData)->GetIdxPtLighted()>=0)
		{
			nIndex = plot->GetAbsPlotData(nWhichData)->GetIdxPtLighted();
		}
	}
	ostr<<nIndex;
	str = ostr.str();
	SendDlgItemMessage(hWnd, IDC_POINTCOMMENT_INDEX, WM_SETTEXT, 0, (LPARAM)str.c_str());

	str = plot->GetAbsPlotData(nWhichData)->GetPointComment(nIndex);
	SendDlgItemMessage(hWnd, IDC_POINTCOMMENT_COMMENT, WM_SETTEXT, 0, (LPARAM)str.c_str());
}

template<class PlotImplT>
void	SaveDataForPointComment(HWND hWnd, PlotImplT *plot)
{	
	TCHAR	str[128];
	SendDlgItemMessage(hWnd, IDC_POINTCOMMENT_INDEX, WM_GETTEXT, 128, LPARAM(str));
	int nIndex = _ttoi(str);
	SendDlgItemMessage(hWnd, IDC_POINTCOMMENT_COMMENT, WM_GETTEXT, 128, LPARAM(str));

	int nWhichData = plot->GetDealIndex();
	if(nWhichData>=0 && nWhichData<(int)plot->GetPlotDataCount() && nIndex>=0 && nIndex<(int)plot->GetAbsData(nWhichData).size())
	{
		plot->GetAbsPlotData(nWhichData)->AddPointComment(nIndex, str);
	}
}

template<class PlotImplT>
class ClassForPointCommentDlg
{
public:
#ifndef _WIN64
	static	BOOL CALLBACK PointCommentDlgFunc(HWND hWnd, UINT message, WPARAM wparam, LPARAM lparam)
#else
	static	LRESULT CALLBACK PointCommentDlgFunc(HWND hWnd, UINT message, WPARAM wparam, LPARAM lparam)
#endif
	{
		static PlotImplT	*plot;
		
		// local varibles	
		switch(message)
		{
		case WM_INITDIALOG:
			plot = (PlotImplT *)lparam;
			SetupDataForPointComment(hWnd, plot);
			
			return TRUE;
		case WM_COMMAND:
			switch(LOWORD(wparam))
			{
			case IDOK:
				SaveDataForPointComment(hWnd, plot);
				EndDialog(hWnd, 1);
				return TRUE;
			case IDCANCEL:
				EndDialog(hWnd, 0);
				return FALSE;
			}
			break;
		}
		return FALSE;
	}
};


template<class PlotImplT>
bool	ShowPointComment( PlotImplT *plot, HWND hWnd)
{
	UINT dlgID;
	switch(CGlobal::m_nLangurage)
	{
	case kLangEnglish:
		dlgID = IDD_POINTCOMMENT;
		break;
	case kLangChinese:
		dlgID = IDD_POINTCOMMENT_C;
		break;
	default:
		return false;
	}
	if(DialogBoxParam(CGlobal::MyGetModuleHandle(),MAKEINTRESOURCE(dlgID), hWnd, (DLGPROC)ClassForPointCommentDlg<PlotImplT>::PointCommentDlgFunc, (LPARAM)plot))
	{
		return true;
	}
	else
	{
		return false;
	}
	
}

Declare_Namespace_End
