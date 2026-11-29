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
#include "PlotDataInterConnect.h"

Declare_Namespace_CChart

template<class DataSetT>
class CPlotDataInterConnectImpl : public CPlotDataInterConnect
{
public:
	CPlotDataInterConnectImpl();
	virtual ~CPlotDataInterConnectImpl();

public:
	void	DrawInterConnection( HDC hDC, const RECT &plotRect, const double **ppfRange );
};

template<class DataSetT>
CPlotDataInterConnectImpl<DataSetT>::CPlotDataInterConnectImpl()
{

}

template<class DataSetT>
CPlotDataInterConnectImpl<DataSetT>::~CPlotDataInterConnectImpl()
{
	
}

void	MyDrawInterConnect(HDC hDC, int alpha, COLORREF lineColor, int lineSize, int lineStyle, POINT *pPoints1, POINT *pPoints2, int nDatas);

template<class DataSetT>
void	CPlotDataInterConnectImpl<DataSetT>::DrawInterConnection( HDC hDC, const RECT &plotRect, const double **ppfRange )
{
	DataSetT* pT = static_cast<DataSetT*>(this);

	
	if(pT->GetPlotDataCount() <= 1)
	{
		
		return;
	}
	int count=0;

	CPlotData<DataPoint2D>	*plotData1;
	CPlotData<DataPoint2D>	*plotData2;
	
	POINT *pPoints1, *pPoints2;
	
	int i, nDatas;

	HPEN hPen, hOldPen;
	hPen = CreatePen(this->m_nInterConnectLineStyle, this->m_nInterConnectLineSize, this->m_crInterConnectLineColor);
	hOldPen = (HPEN)SelectObject(hDC, hPen);

	while(true)
	{
		if(count+1 >= pT->GetPlotDataCount())break;

		plotData1 = pT->GetAbsPlotData(count);
		plotData2 = pT->GetAbsPlotData(count+1);

		nDatas = min(plotData1->GetDataCount(), plotData2->GetDataCount());

		count += 2;
		if(nDatas<1)
		{
			continue;
		}

		pPoints1 = plotData1->m_lnSeg.m_pPoints;
		pPoints2 = plotData2->m_lnSeg.m_pPoints;
		if(!pPoints1 || !pPoints2)continue; /* [FIX PD-B-10] guard missing screen points */
		if(nDatas > plotData1->m_lnSeg.m_nPts || nDatas > plotData2->m_lnSeg.m_nPts)continue; /* [FIX PD-B-10] clamp to allocated points */
		
		if( this->m_nInterConnectAlpha == 255 || (this->m_nInterConnectLineSize == 1 || this->m_nInterConnectLineStyle == PS_SOLID) )
		{
			for(i=0; i<nDatas; ++i)
			{
				MoveToEx(hDC, pPoints1[i].x, pPoints1[i].y, NULL);
				LineTo(hDC, pPoints2[i].x, pPoints2[i].y);
			}
		}
		else
		{
			MyDrawInterConnect(hDC, this->m_nInterConnectAlpha, this->m_crInterConnectLineColor, this->m_nInterConnectLineSize, this->m_nInterConnectLineStyle, pPoints1, pPoints2, nDatas);
		}
	}

	SelectObject(hDC, hOldPen);
	DeleteObject(hPen);
	
}

Declare_Namespace_End
