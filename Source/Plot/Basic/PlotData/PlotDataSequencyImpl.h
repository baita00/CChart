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
#include "PlotDataSequency.h"

Declare_Namespace_CChart

template<class DataSetT>
class CPlotDataSequencyImpl : public CPlotDataSequency
{
public:
	CPlotDataSequencyImpl();
	virtual ~CPlotDataSequencyImpl();

public:
	void	DrawSequency( HDC hDC, const RECT &plotRect, const double **ppfRange );
};

template<class DataSetT>
CPlotDataSequencyImpl<DataSetT>::CPlotDataSequencyImpl()
{

}

template<class DataSetT>
CPlotDataSequencyImpl<DataSetT>::~CPlotDataSequencyImpl()
{
	
}

//void	MyDrawSequency(HDC hDC, int alpha, COLORREF lineColor, int lineSize, int lineStyle, POINT *pPoints1, POINT *pPoints2, int nDatas);

template<class DataSetT>
void	CPlotDataSequencyImpl<DataSetT>::DrawSequency( HDC hDC, const RECT &plotRect, const double **ppfRange )
{
	DataSetT* pT = static_cast<DataSetT*>(this);

	int nPlotDatas = pT->GetPlotDataCount();
	if(nPlotDatas<=0)return; /* [FIX PD-B-01] guard empty plot-data list */

	int i1, i2;
	DataPoint2D dp1, dp2;
	POINT pt1, pt2;
	COLORREF cr1, cr2;

	i1 = 0;
	while(pT->GetAbsPlotData(i1)->GetDataCount()==0)
	{
		i1++;
		if(i1>=nPlotDatas-1)return;
	}

	bool flag = false;
	while(true)
	{
		flag = false;
		i2=i1+1;

		while(pT->GetAbsPlotData(i2)->GetDataCount()==0)
		{
			i2++;
			if(i2>=nPlotDatas)
			{
				flag = true;
				break;
			}
		}
		if(flag)break;

		dp1 = pT->GetAbsData(i1).back();
		dp2 = pT->GetAbsData(i2).front();
		pt1.x = GetPlotCord(dp1.def.x, plotRect, ppfRange[0], pT->GetPlotByData()->IsXOpposite(), true, -1);
		pt1.y = GetPlotCord(dp1.def.y, plotRect, ppfRange[1], pT->GetPlotByData()->IsYOpposite(), false, -1);
		pt2.x = GetPlotCord(dp2.def.x, plotRect, ppfRange[0], pT->GetPlotByData()->IsXOpposite(), true, -1);
		pt2.y = GetPlotCord(dp2.def.y, plotRect, ppfRange[1], pT->GetPlotByData()->IsYOpposite(), false, -1);
		if(!this->m_bSequencyGradient)
		{
			DrawLine(hDC, pt1, pt2, this->m_nSequencyLineStyle, this->m_nSequencyLineSize, this->m_crSequencyLineColor);
		}
		else
		{
			cr1 = pT->GetAbsPlotData(i1)->GetPlotColor();
			cr2 = pT->GetAbsPlotData(i2)->GetPlotColor();
			GradientLine(hDC, pt1, pt2, this->m_nSequencyLineStyle, this->m_nSequencyLineSize, cr1, cr2);
		}

		i1=i2;
		if(i1>=nPlotDatas-1)break;
	}
}

Declare_Namespace_End
