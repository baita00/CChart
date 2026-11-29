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
#include "PlotDataErrorBar.h"
#include <windows.h>
#include <vector>
using namespace std;

Declare_Namespace_CChart

template<class PlotDataT>
class	CPlotDataErrorBarImpl : public CPlotDataErrorBar
{
public:
	CPlotDataErrorBarImpl();
	virtual	~CPlotDataErrorBarImpl();

public:
	void	MyAdjustDataErrorBar(int whichDim, vector<double> &vValue, double *range); /* [FIX PD-D-06b] instance method */

public:
	void	DrawErrorBars(HDC hDC, RECT plotRect, const double **ppfRange);
};

template<class PlotDataT>
CPlotDataErrorBarImpl<PlotDataT>::CPlotDataErrorBarImpl()
{
	PlotDataT* pT = static_cast<PlotDataT*>(this);
	//pT->GetFcnAdjustDataRange().push_back(pFunc);
}

template<class PlotDataT>
CPlotDataErrorBarImpl<PlotDataT>::~CPlotDataErrorBarImpl()
{
	PlotDataT* pT = static_cast<PlotDataT*>(this);
}

template<class PlotDataT>
void	CPlotDataErrorBarImpl<PlotDataT>::MyAdjustDataErrorBar(int whichDim, vector<double> &vValue, double *range)
{
	if(whichDim != 1)return;//y data need adjust
	
	int			j;
	double		minV, maxV;
	double		lb = 0.0, ub = 0.0;
	
	minV = range[0];
	maxV = range[1];
	
	for( j = 0; j < (int)vValue.size(); ++j)
	{
		if(m_bErrorBarMode)
		{
			lb = (m_vfLBound.size() == vValue.size())?m_vfLBound[j]:0.0;
			ub = (m_vfUBound.size() == vValue.size())?m_vfUBound[j]:0.0;
			if( vValue[j] - lb < minV ) minV = vValue[j] - lb;
			if( vValue[j] + ub > maxV ) maxV = vValue[j] + ub;
		}
	}
	range[0] = minV;
	range[1] = maxV;
}

template<class PlotDataT>
void	CPlotDataErrorBarImpl<PlotDataT>::DrawErrorBars( HDC hDC, RECT plotRect, const double **ppfRange)
{
	PlotDataT* pT = static_cast<PlotDataT*>(this);

	if(!pT->IsVisible())return;
	if(!this->m_bErrorBarMode)return;
	
	double xScale, yScale;
	xScale = pT->m_xScale;
	yScale = pT->m_yScale;
	
	int			j, nDatas;
	double		myX, myY;
	bool		bXLog, bYLog;
	
	nDatas = pT->GetDataCount();
	
	bXLog = pT->GetPlot()->IsXLogarithm();
	bYLog = pT->GetPlot()->IsYLogarithm();
	
	HPEN hBarPen, hOldBarPen;
	hBarPen = CreatePen(this->m_nErrorBarLineStyle, this->m_nErrorBarLineSize, this->m_bErrorBarSameColor?pT->GetPlotColor():this->m_crErrorBarLineColor);
	hOldBarPen = (HPEN)SelectObject(hDC, hBarPen);
	
	POINT pt1, pt2;
	double lb, ub;
	int	hl = this->m_nErrorBarHeadHalfLen;
	for( j = 0; j < nDatas; ++j )
	{
		if((int)this->m_vfLBound.size()<=j || (int)this->m_vfUBound.size()<=j)
			continue;
		
		lb = this->m_vfLBound[j];
		ub = this->m_vfUBound[j];
		
		/* [FIX PP-F6f] the error-bar x coordinate is the point x */
		POINT cachedPt;
		bool bCachedX = F6GetCachedScreenPoint(pT, j, cachedPt);
		if(bCachedX)
		{
			pt1.x = pt2.x = cachedPt.x;
		}
		else
		{
		myX = pT->GetData()[j].val[0];
		if(pT->IsEnableXBaseline())myX += pT->GetXBaseline();
		if(bXLog)myX = log10(myX);
		}
		myY = pT->GetData()[j].val[1] - lb;
		if(pT->IsEnableYBaseline())myY += pT->GetYBaseline();
		if(bYLog)myY = log10(myY);
		/* [FIX PP-F6g] x from the cache when safe; y always mapped here */
		if(!bCachedX)pt1.x = GetPlotCord(myX, plotRect, ppfRange[0], pT->GetPlot()->IsXOpposite(), true, xScale);
		pt1.y = GetPlotCord(myY, plotRect, ppfRange[1], pT->GetPlot()->IsYOpposite(), false, yScale); /* [FIX PD-B-08] */

		myY = pT->GetData()[j].val[1] + ub;
		if(pT->IsEnableYBaseline())myY += pT->GetYBaseline();
		if(bYLog)myY = log10(myY);
		/* [FIX PP-F6h] same cached x for both ends of the bar */
		if(!bCachedX)pt2.x = GetPlotCord(myX, plotRect, ppfRange[0], pT->GetPlot()->IsXOpposite(), true, xScale);
		pt2.y = GetPlotCord(myY, plotRect, ppfRange[1], pT->GetPlot()->IsYOpposite(), false, yScale); /* [FIX PD-B-08] */
		MoveToEx(hDC, pt1.x, pt1.y, NULL);
		LineTo(hDC, pt2.x, pt2.y);
		
		MoveToEx(hDC, pt1.x - hl, pt1.y, NULL);
		LineTo(hDC, pt1.x + hl, pt1.y);
		
		MoveToEx(hDC, pt2.x - hl, pt2.y, NULL);
		LineTo(hDC, pt2.x + hl, pt2.y);
	}
	SelectObject(hDC, hOldBarPen);
	DeleteObject(hBarPen);
}

Declare_Namespace_End
