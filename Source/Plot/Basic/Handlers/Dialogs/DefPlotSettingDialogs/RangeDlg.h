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

template<class PlotImplT>
void	SetupDataForRange(HWND hWnd, PlotImplT *plot)
{
	double xRange[2],yRange[2];
	tostringstream ostr;
	tstring str;
	tstring fmt = _TEXT("%Y-%m-%d %H:%M:%S");
	plot->GetLastPlotRange(xRange, yRange);

	if(plot->IsXTime())
	{
		MoveRange(xRange, -(double)plot->GetXStartTime());
	}
	if(plot->IsYTime())
	{
		MoveRange(yRange, -(double)plot->GetYStartTime());
	}
	
	ostr.str(_TEXT(""));
	if(!plot->IsXLogarithm())
	{
		if(!plot->IsXTime())ostr<<xRange[1];
		else ostr<<MyTime2Str((time_t)xRange[1], fmt);
	}
	else
		ostr<<pow(10.0, xRange[1]);
	str=ostr.str();
	SendDlgItemMessage(hWnd, IDC_PS_XRANGE_HIGH, WM_SETTEXT, 0, (LPARAM)str.c_str()); 
	
	ostr.str(_TEXT(""));
	if(!plot->IsXLogarithm())
	{
		if(!plot->IsXTime())ostr<<xRange[0];
		else ostr<<MyTime2Str((time_t)xRange[0], fmt);
	}
	else
		ostr<<pow(10.0, xRange[0]);
	str=ostr.str();
	SendDlgItemMessage(hWnd, IDC_PS_XRANGE_LOW, WM_SETTEXT, 0, (LPARAM)str.c_str()); 
	
	ostr.str(_TEXT(""));
	if(!plot->IsYLogarithm())
	{
		if(!plot->IsYTime())ostr<<yRange[1];
		else ostr<<MyTime2Str((time_t)yRange[1], fmt);
	}
	else
		ostr<<pow(10.0, yRange[1]);
	str=ostr.str();
	SendDlgItemMessage(hWnd, IDC_PS_YRANGE_HIGH, WM_SETTEXT, 0, (LPARAM)str.c_str()); 
	
	ostr.str(_TEXT(""));
	if(!plot->IsYLogarithm())
	{
		if(!plot->IsYTime())ostr<<yRange[0];
		else ostr<<MyTime2Str((time_t)yRange[0], fmt);
	}
	else
		ostr<<pow(10.0, yRange[0]);
	str=ostr.str();
	SendDlgItemMessage(hWnd, IDC_PS_YRANGE_LOW, WM_SETTEXT, 0, (LPARAM)str.c_str()); 
	SendDlgItemMessage(hWnd, IDC_PS_AUTO_XRANGE, BM_SETCHECK, plot->IsXAutoRange(), 0);
	SendDlgItemMessage(hWnd, IDC_PS_AUTO_YRANGE, BM_SETCHECK, plot->IsYAutoRange(), 0);

	SendDlgItemMessage(hWnd, IDC_PS_CHECK_XRANGEEXACT, BM_SETCHECK, plot->IsXExactRange(), 0);
	SendDlgItemMessage(hWnd, IDC_PS_CHECK_YRANGEEXACT, BM_SETCHECK, plot->IsYExactRange(), 0);

	SendDlgItemMessage(hWnd, IDC_PS_CHECK_XRANGEOPTEXACT, BM_SETCHECK, plot->IsXOptimalExactRange(), 0);
	SendDlgItemMessage(hWnd, IDC_PS_CHECK_YRANGEOPTEXACT, BM_SETCHECK, plot->IsYOptimalExactRange(), 0);

	SendDlgItemMessage(hWnd, IDC_PS_CHECK_XRANGEOPTZEROREPAIR, BM_SETCHECK, plot->IsXOptimalZeroRepair(), 0);
	SendDlgItemMessage(hWnd, IDC_PS_CHECK_YRANGEOPTZEROREPAIR, BM_SETCHECK, plot->IsYOptimalZeroRepair(), 0);

	SendDlgItemMessage(hWnd, IDC_PS_CHECK_XRANGEOPTSYMREPAIR, BM_SETCHECK, plot->IsXOptimalSymetryRepair(), 0);
	SendDlgItemMessage(hWnd, IDC_PS_CHECK_YRANGEOPTSYMREPAIR, BM_SETCHECK, plot->IsYOptimalSymetryRepair(), 0);

	SendDlgItemMessage(hWnd, IDC_PS_CHECK_XLRANGEOPTEXTEND, BM_SETCHECK, plot->IsXOptimalLExtend(), 0);
	SendDlgItemMessage(hWnd, IDC_PS_CHECK_YLRANGEOPTEXTEND, BM_SETCHECK, plot->IsYOptimalLExtend(), 0);
	SendDlgItemMessage(hWnd, IDC_PS_CHECK_XURANGEOPTEXTEND, BM_SETCHECK, plot->IsXOptimalUExtend(), 0);
	SendDlgItemMessage(hWnd, IDC_PS_CHECK_YURANGEOPTEXTEND, BM_SETCHECK, plot->IsYOptimalUExtend(), 0);
}

template<class PlotImplT>
void	SaveDataForRange(HWND hWnd, PlotImplT *plot)
{
	double xRange[2], yRange[2];
	TCHAR strtmp[nMaxString];
	tstring fmt = _TEXT("%Y-%m-%d %H:%M:%S");
#ifndef _WIN64
	int			check;
#else
	LRESULT		check;
#endif
	
	GetWindowText(GetDlgItem(hWnd, IDC_PS_XRANGE_LOW), strtmp, nMaxString);
	if(!plot->IsXTime())xRange[0]=_tcstod(strtmp, 0);
	else xRange[0]=(double)MyStr2Time(strtmp, fmt);
	GetWindowText(GetDlgItem(hWnd, IDC_PS_XRANGE_HIGH), strtmp, nMaxString);
	if(!plot->IsXTime())xRange[1]=_tcstod(strtmp, 0);
	else xRange[1]=(double)MyStr2Time(strtmp, fmt);
	if(plot->IsXTime())MoveRange(xRange, (double)plot->GetXStartTime());
	
	check = SendDlgItemMessage(hWnd, IDC_PS_AUTO_XRANGE, BM_GETCHECK, 0, 0);
	if(check==BST_CHECKED)
	{
		plot->SetXAutoRange(true);
		
	}
	else if(check==BST_UNCHECKED)
	{
		// [FIX CM2] log10(0)/log10(-x) used to become -INF/NaN in the plot range.
		if(!plot->IsXLogarithm())
			plot->SetXRange(xRange[0], xRange[1]);
		else if(xRange[0] > 0.0 && xRange[1] > 0.0 && xRange[0] <= xRange[1]
			&& xRange[0] < 1.0e300 && xRange[1] < 1.0e300)
			plot->SetXRange(log10(xRange[0]), log10(xRange[1]));

		plot->SetXAutoRange(false);
//		plot->GetXMainAxis()->SetRangeSet(false);
	}
	
	GetWindowText(GetDlgItem(hWnd, IDC_PS_YRANGE_LOW), strtmp, nMaxString);
	if(!plot->IsYTime())yRange[0]=_tcstod(strtmp, 0);
	else yRange[0]=(double)MyStr2Time(strtmp, fmt);
	GetWindowText(GetDlgItem(hWnd, IDC_PS_YRANGE_HIGH), strtmp, nMaxString);
	if(!plot->IsYTime())yRange[1]=_tcstod(strtmp, 0);
	else yRange[1]=(double)MyStr2Time(strtmp, fmt);
	if(plot->IsYTime())MoveRange(yRange, (double)plot->GetYStartTime());

	check = SendDlgItemMessage(hWnd, IDC_PS_AUTO_YRANGE, BM_GETCHECK, 0, 0);
	if(check==BST_CHECKED)
	{
		plot->SetYAutoRange(true);
		
	}
	else if(check==BST_UNCHECKED)
	{
		// [FIX CM2] log10(0)/log10(-x) used to become -INF/NaN in the plot range.
		if(!plot->IsYLogarithm())
			plot->SetYRange(yRange[0], yRange[1]);
		else if(yRange[0] > 0.0 && yRange[1] > 0.0 && yRange[0] <= yRange[1]
			&& yRange[0] < 1.0e300 && yRange[1] < 1.0e300)
			plot->SetYRange(log10(yRange[0]), log10(yRange[1]));

		plot->SetYAutoRange(false);
//		plot->GetYMainAxis()->SetRangeSet(false);
	}

	check = SendDlgItemMessage(hWnd, IDC_PS_CHECK_XRANGEEXACT, BM_GETCHECK, 0, 0);
	plot->SetXExactRange(check==BST_CHECKED);
	check = SendDlgItemMessage(hWnd, IDC_PS_CHECK_YRANGEEXACT, BM_GETCHECK, 0, 0);
	plot->SetYExactRange(check==BST_CHECKED);
	check = SendDlgItemMessage(hWnd, IDC_PS_CHECK_XRANGEOPTEXACT, BM_GETCHECK, 0, 0);
	plot->SetXOptimalExactRange(check==BST_CHECKED);
	check = SendDlgItemMessage(hWnd, IDC_PS_CHECK_YRANGEOPTEXACT, BM_GETCHECK, 0, 0);
	plot->SetYOptimalExactRange(check==BST_CHECKED);

	check = SendDlgItemMessage(hWnd, IDC_PS_CHECK_XRANGEOPTZEROREPAIR, BM_GETCHECK, 0, 0);
	plot->SetXOptimalZeroRepair(check==BST_CHECKED);
	check = SendDlgItemMessage(hWnd, IDC_PS_CHECK_YRANGEOPTZEROREPAIR, BM_GETCHECK, 0, 0);
	plot->SetYOptimalZeroRepair(check==BST_CHECKED);

	check = SendDlgItemMessage(hWnd, IDC_PS_CHECK_XRANGEOPTSYMREPAIR, BM_GETCHECK, 0, 0);
	plot->SetXOptimalSymetryRepair(check==BST_CHECKED);
	check = SendDlgItemMessage(hWnd, IDC_PS_CHECK_YRANGEOPTSYMREPAIR, BM_GETCHECK, 0, 0);
	plot->SetYOptimalSymetryRepair(check==BST_CHECKED);

	check = SendDlgItemMessage(hWnd, IDC_PS_CHECK_XLRANGEOPTEXTEND, BM_GETCHECK, 0, 0);
	plot->SetXOptimalLExtend(check==BST_CHECKED);
	check = SendDlgItemMessage(hWnd, IDC_PS_CHECK_YLRANGEOPTEXTEND, BM_GETCHECK, 0, 0);
	plot->SetYOptimalLExtend(check==BST_CHECKED);
	check = SendDlgItemMessage(hWnd, IDC_PS_CHECK_XURANGEOPTEXTEND, BM_GETCHECK, 0, 0);
	plot->SetXOptimalUExtend(check==BST_CHECKED);
	check = SendDlgItemMessage(hWnd, IDC_PS_CHECK_YURANGEOPTEXTEND, BM_GETCHECK, 0, 0);
	plot->SetYOptimalUExtend(check==BST_CHECKED);
}

template<class PlotImplT>
class ClassForPlotRangesDlg
{
public:
	
#ifndef _WIN64
	static	BOOL	CALLBACK PlotRangesDlgFunc(HWND hWnd, UINT message, WPARAM wparam, LPARAM lparam)
#else
	static	LRESULT	CALLBACK PlotRangesDlgFunc(HWND hWnd, UINT message, WPARAM wparam, LPARAM lparam)
#endif
	{
		static PlotImplT	*plot;
		
		// local varibles
		
		LPNMHDR pnmh;
		
		switch(message)
		{
		case WM_INITDIALOG:
			plot = (PlotImplT *)((LPPROPSHEETPAGE)lparam)->lParam;
			
			SetupDataForRange(hWnd, plot); 
			
			return TRUE;
		case WM_COMMAND:
			
			if(HIWORD (wparam) == EN_CHANGE)
			{
				switch(LOWORD(wparam))
				{
				case IDC_PS_XRANGE_HIGH:
				case IDC_PS_XRANGE_LOW:
					SendDlgItemMessage(hWnd, IDC_PS_AUTO_XRANGE, BM_SETCHECK, FALSE, 0);
					return TRUE;
				case IDC_PS_YRANGE_HIGH:
				case IDC_PS_YRANGE_LOW:
					SendDlgItemMessage(hWnd, IDC_PS_AUTO_YRANGE, BM_SETCHECK, FALSE, 0);
					return TRUE;
				}
			}
			break;
			
		case WM_NOTIFY:
			pnmh = (LPNMHDR) lparam;
			switch(pnmh->code)
			{
			case PSN_APPLY:
				// Apply Changes
				if(IsWindowVisible(hWnd))
					SaveDataForRange(hWnd, plot);
				return TRUE;
			}
			break;
		}
		return FALSE;
	}
};

Declare_Namespace_End
