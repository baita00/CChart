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

#include "PlotDataBaseline.h"

Declare_Namespace_CChart

template<class PlotDataT, class DataT>
class CPlotDataBaselineImpl : public CPlotDataBaseline<DataT>
{
public:
	CPlotDataBaselineImpl();
	virtual ~CPlotDataBaselineImpl();
public:
	void	DrawBaseline(HDC hDC, const RECT &plotRect, const double **ppfRange);
};

template<class PlotDataT, class DataT>
CPlotDataBaselineImpl<PlotDataT, DataT>::CPlotDataBaselineImpl()
{
	
}

template<class PlotDataT, class DataT>
CPlotDataBaselineImpl<PlotDataT, DataT>::~CPlotDataBaselineImpl()
{
	
}

template<class PlotDataT, class DataT>
void	CPlotDataBaselineImpl<PlotDataT, DataT>::DrawBaseline(HDC hDC, const RECT &plotRect, const double **ppfRange)
{
	PlotDataT* pT = static_cast<PlotDataT*>(this);

	if(this->m_pbEnableBaseline[0])
	{
		long X = GetPlotCord(this->m_pfBaseline[0], plotRect, ppfRange[0], pT->GetPlot()->IsXOpposite(), true, -1);
		DrawLine(hDC, X, plotRect.bottom, X, plotRect.top, this->m_nBaselineStyle, this->m_nBaselineSize, this->m_crBaselineColor);
	}

	if(this->m_pbEnableBaseline[1])
	{
		long Y = GetPlotCord(this->m_pfBaseline[1], plotRect, ppfRange[1], pT->GetPlot()->IsYOpposite(), false, -1);
		DrawLine(hDC, plotRect.left, Y, plotRect.right, Y, this->m_nBaselineStyle, this->m_nBaselineSize, this->m_crBaselineColor);
	}

	// save baseline
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
	memcpy_s(this->m_pfLastBaseline, sizeof(DataT)/sizeof(double)*sizeof(double), this->m_pfBaseline, sizeof(DataT)/sizeof(double)*sizeof(double));
#else
	memcpy(this->m_pfLastBaseline, this->m_pfBaseline, sizeof(DataT)/sizeof(double)*sizeof(double));
#endif
}

Declare_Namespace_End

