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

#include "../../../../Resources/PlotResources.h"
#include "../ColorControl.h"

Declare_Namespace_CChart
template<class PlotImplT> struct DataSettingParam;

template<class PlotImplT>
void SetupDataForBaseline(HWND hWnd, PlotImplT *plot, int whichDataSet)
{
	CPlotData<DataPoint2D> *data = plot->GetAbsPlotData(whichDataSet);
	
	// Deal with the fill enclosed curve
	SendDlgItemMessage(hWnd, IDC_DS_BASELINE_SHOW, BM_SETCHECK, plot->GetAbsPlotData(whichDataSet)->IsBaselineShow(), 0);
	SendDlgItemMessage(hWnd, IDC_DS_XBASELINE_ENABLE, BM_SETCHECK, plot->GetAbsPlotData(whichDataSet)->IsEnableXBaseline(), 0);
	SendDlgItemMessage(hWnd, IDC_DS_YBASELINE_ENABLE, BM_SETCHECK, plot->GetAbsPlotData(whichDataSet)->IsEnableYBaseline(), 0);

	tostringstream ostr;
	tstring str;
	ostr<<plot->GetAbsPlotData(whichDataSet)->GetXBaseline();
	str=ostr.str();
	SendDlgItemMessage(hWnd, IDC_DS_BASELINE_X, WM_SETTEXT, 0, (LPARAM)str.c_str());
	ostr.str(_T(""));
	ostr<<plot->GetAbsPlotData(whichDataSet)->GetYBaseline();
	str=ostr.str();
	SendDlgItemMessage(hWnd, IDC_DS_BASELINE_Y, WM_SETTEXT, 0, (LPARAM)str.c_str());
}

template<class PlotImplT>
void SaveDataForBaseline(HWND hWnd, PlotImplT *plot, int whichDataSet)
{
	CPlotData<DataPoint2D> *data = plot->GetAbsPlotData(whichDataSet);
#ifndef _WIN64
	int			check;
#else
	LRESULT		check;
#endif
	TCHAR	strtmp[nMaxString];
	
	// Deal with the fill enclosed curve
	check = SendDlgItemMessage(hWnd, IDC_DS_BASELINE_SHOW, BM_GETCHECK, 0, 0);
	plot->GetAbsPlotData(whichDataSet)->SetBaselineShow(check==BST_CHECKED);
	check = SendDlgItemMessage(hWnd, IDC_DS_XBASELINE_ENABLE, BM_GETCHECK, 0, 0);
	plot->GetAbsPlotData(whichDataSet)->SetEnableXBaseline(check==BST_CHECKED);
	check = SendDlgItemMessage(hWnd, IDC_DS_YBASELINE_ENABLE, BM_GETCHECK, 0, 0);
	plot->GetAbsPlotData(whichDataSet)->SetEnableYBaseline(check==BST_CHECKED);
	
	GetWindowText(GetDlgItem(hWnd, IDC_DS_BASELINE_X), strtmp, nMaxString);
	plot->GetAbsPlotData(whichDataSet)->SetXBaseline(_tcstod(strtmp, 0));
	GetWindowText(GetDlgItem(hWnd, IDC_DS_BASELINE_Y), strtmp, nMaxString);
	plot->GetAbsPlotData(whichDataSet)->SetYBaseline(_tcstod(strtmp, 0));
}


template<class PlotImplT>
class ClassForDataBaselineDlg
{
public:
#ifndef _WIN64
	static	BOOL CALLBACK DataBaselineSettingsFunc(HWND hWnd, UINT message, WPARAM wparam, LPARAM lparam)
#else
	static	LRESULT CALLBACK DataBaselineSettingsFunc(HWND hWnd, UINT message, WPARAM wparam, LPARAM lparam)
#endif
	{
		static DataSettingParam<PlotImplT> *para;
		static PlotImplT	*plot;
		static int whichDataSet;
		
		switch(message)
		{
		case WM_INITDIALOG:
			para = (DataSettingParam<PlotImplT> *)lparam;
			plot = para->plot;
			whichDataSet = para->whichDataSet;
			
			// Deal with the title
			SetupDataForBaseline(hWnd, plot, whichDataSet);
			return TRUE;
		case WM_COMMAND:
			
			switch(LOWORD(wparam))
			{
			case IDOK:
				if(IsWindowVisible(hWnd))
					SaveDataForBaseline(hWnd, plot, whichDataSet);
				return TRUE;
			}
			break;
		}
		
		return FALSE;
	}
};

Declare_Namespace_End