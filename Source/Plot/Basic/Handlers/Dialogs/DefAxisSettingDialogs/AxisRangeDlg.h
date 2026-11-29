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
template<class PlotImplT> struct AxisSettingParam;

template<class PlotImplT>
void SetupDataForRange(HWND hWnd, PlotImplT *plot, int location)
{
	CAxisImpl *axis = plot->GetAxisByLocation(location);

	tstring fmt = _TEXT("%Y-%m-%d %H:%M:%S");
	tostringstream ostr;
	tstring str;

	double range[2];
	bool bX = axis->IsXAxis();

	if(bX)plot->GetXRange(range);
	else plot->GetYRange(range);

	if(axis->IsTime())
	{
		if(bX)MoveRange(range, -(double)plot->GetXStartTime());
		else MoveRange(range, -(double)plot->GetYStartTime());
	}
	// Deal with the range
	ostr.str(_TEXT(""));
	//	if(!axis->IsLogarithm())
	//		ostr<<axis->GetLowerRange();
	//	else
	//		ostr<<pow(10.0, axis->GetLowerRange());
	if(!(bX?plot->IsXLogarithm():plot->IsYLogarithm()))
	{
		if(!axis->IsTime())ostr<<range[0];
		else ostr<<MyTime2Str((time_t)range[0], fmt);
	}
	else
	{
		ostr<<pow(10.0, range[0]);
	}
	str=ostr.str();
	SendDlgItemMessage(hWnd, IDC_AS_XRANGE_LOW, WM_SETTEXT, 0, (LPARAM)str.c_str());
	
	ostr.str(_TEXT(""));
	//	if(!axis->IsLogarithm())
	//		ostr<<axis->GetUpperRange();
	//	else
	//		ostr<<pow(10.0, axis->GetUpperRange());
	if(!(bX?plot->IsXLogarithm():plot->IsYLogarithm()))
	{
		if(!axis->IsTime())ostr<<range[1];
		else ostr<<MyTime2Str((time_t)range[1], fmt);
	}
	else
	{
		ostr<<pow(10.0, range[1]);
	}
	str=ostr.str();
	SendDlgItemMessage(hWnd, IDC_AS_XRANGE_HIGH, WM_SETTEXT, 0, (LPARAM)str.c_str());
	
	bool btx = plot->IsXAutoRange();
	bool bty = plot->IsYAutoRange();
	SendDlgItemMessage(hWnd, IDC_AS_AUTO_XRANGE, BM_SETCHECK, bX?plot->IsXAutoRange():plot->IsYAutoRange(), 0);
}

template<class PlotImplT>
void SaveDataForRange(HWND hWnd, PlotImplT *plot, int location)
{
	// local varibles
	tstring fmt = _TEXT("%Y-%m-%d %H:%M:%S");
	TCHAR	strtmp[nMaxString];
	CAxisImpl	*axis = plot->GetAxisByLocation(location);
	
	bool	bX = axis->IsXAxis();
	
	double	range[2];
	
#ifndef _WIN64
	int check;
#else
	LRESULT check;
#endif
	
	// Deal with the range
	GetWindowText(GetDlgItem(hWnd, IDC_AS_XRANGE_LOW), strtmp, nMaxString);
	//xRange[0]=atof(strtmp);
	if(!axis->IsTime())range[0] = _tcstod(strtmp, 0);
	else range[0] = (double)MyStr2Time(strtmp, fmt);
	GetWindowText(GetDlgItem(hWnd, IDC_AS_XRANGE_HIGH), strtmp, nMaxString);
	if(!axis->IsTime())range[1] = _tcstod(strtmp, 0);
	else range[1] = (double)MyStr2Time(strtmp, fmt);
	check = SendDlgItemMessage(hWnd, IDC_AS_AUTO_XRANGE, BM_GETCHECK, 0, 0);

	if(axis->IsTime())
	{
		MoveRange(range, bX?(double)plot->GetXStartTime():(double)plot->GetYStartTime());
	}
	
	// [FIX CM2] A log axis needs strictly positive, finite, ordered bounds.
	// Typing 0 / a negative number / a reversed pair used to inject -INF
	// or NaN; keep the previous range in that case.
	bool bRangeValid = true;
	if(bX?plot->IsXLogarithm():plot->IsYLogarithm())
	{
		if(range[0] > 0.0 && range[1] > 0.0 && range[0] <= range[1]
			&& range[0] < 1.0e300 && range[1] < 1.0e300)
		{
			range[0] = log10(range[0]);
			range[1] = log10(range[1]);
		}
		else bRangeValid = false;
	}
	if(bX)
	{
		if(!(check == BST_CHECKED) && bRangeValid)plot->SetXRange(range[0], range[1]);
		//plot->SetLastXRange(range);
		plot->SetXAutoRange(check == BST_CHECKED);
	}
	else
	{
		if(!(check == BST_CHECKED) && bRangeValid)plot->SetYRange(range[0], range[1]);
		//plot->SetLastYRange(range);
		plot->SetYAutoRange(check == BST_CHECKED);
	}
	
	//if(bX)plot->SetXAutoRange(check == BST_CHECKED);
	//else plot->SetYAutoRange(check == BST_CHECKED);
	
	bool btx = plot->IsXAutoRange();
	bool bty = plot->IsYAutoRange();
}

template<class PlotImplT>
class ClassForAxisRangeDlg
{
public:
#ifndef _WIN64
	static	BOOL CALLBACK AxisRangeDlgFunc(HWND hWnd, UINT message, WPARAM wparam, LPARAM lparam)
#else
	static	LRESULT CALLBACK AxisRangeDlgFunc(HWND hWnd, UINT message, WPARAM wparam, LPARAM lparam)
#endif
	{
		static AxisSettingParam<PlotImplT> *para;
		static PlotImplT	*plot;
		static int location;
		
		
		switch(message)
		{
		case WM_INITDIALOG:
			para = (AxisSettingParam<PlotImplT> *)lparam;
			plot = para->plot;
			location = para->location;
			
			// Deal with the title
			SetupDataForRange(hWnd, plot, location);
			return TRUE;
		case WM_COMMAND:
			
			// font buttons are clicked
			if(HIWORD (wparam) == EN_CHANGE)
			{
				switch(LOWORD(wparam))
				{
				case IDC_AS_XRANGE_LOW:
				case IDC_AS_XRANGE_HIGH:
					//bAutoXRange = false;
					SendDlgItemMessage(hWnd, IDC_AS_AUTO_XRANGE, BM_SETCHECK, FALSE, 0);
					return TRUE;
				}
			}
			switch(LOWORD(wparam))
			{
			case IDOK:
				if(IsWindowVisible(hWnd))
					SaveDataForRange(hWnd, plot, location);
				return TRUE;
			}
			break;
		}
		
		return FALSE;
	}
};

Declare_Namespace_End
