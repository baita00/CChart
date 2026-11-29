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

#include "PlotDataBar.h"
#include "../Plot.h"

Declare_Namespace_CChart

typedef bool	(FcnUserBarDivide)(void *pPara, int nDataID, int nWhichPoint);

template<class PlotDataT>
class	CPlotDataBarImpl : public CPlotDataBar
{
public:
	CPlotDataBarImpl();
	virtual	~CPlotDataBarImpl();

	Declare_Plot_Func(FcnUserBarDivide, BarDivide);
public:
	void		DrawDataBars( HDC hDC, const RECT &plotRect, const double **ppfRange );
	POINT		*CreateBarData( const RECT &plotRect, const double **ppfRange );
	double		GetBarSize(const RECT &plotRect);
	bool		BarsDivide(int i);//true表示分，false表示不分
};

template<class PlotDataT>
CPlotDataBarImpl<PlotDataT>::CPlotDataBarImpl()
{
	PlotDataT* pT = static_cast<PlotDataT*>(this);

	this->m_fcnBarDivide = 0;
	this->m_pParaBarDivide = 0;
}

template<class PlotDataT>
CPlotDataBarImpl<PlotDataT>::~CPlotDataBarImpl()
{
	PlotDataT* pT = static_cast<PlotDataT*>(this);
}

void	MyDrawErrorBar(HDC hDC, POINT *pPoints, CPlotDataBar *pPlot, double barSize, void *pvData, COLORREF crData, int nDatas);

template<class PlotDataT>
void	CPlotDataBarImpl<PlotDataT>::DrawDataBars( HDC hDC, const RECT &plotRect, const double **ppfRange)
{
	PlotDataT* pT = static_cast<PlotDataT*>(this);

	if(pT->GetDataCount()<=0)return;
	if(!pT->IsVisible())return;
	if(!this->m_bDataBarShow)return;
	
	POINT *pPoints = CreateBarData(plotRect, ppfRange);
	if(!pPoints)return;

	double	barSize = GetBarSize(plotRect);
	
	int		nDatas = pT->GetDataCount();

	if( this->m_nDataBarAlpha == 255 && !this->m_bDataBarRectangle && ( this->m_nDataBarLineSize == 1 || this->m_nDataBarLineStyle == PS_SOLID ) )
	{
		HPEN hPen, hOldPen;
		//hPen = CreatePen(m_nDataBarLineStyle, m_nDataBarLineSize, m_bDataBarSameColor?pT->GetPlotColor():m_crDataBarLineColor);
		LOGBRUSH lb;
		lb.lbStyle = BS_SOLID; 
		lb.lbColor = this->m_bDataBarSameColor?pT->GetPlotColor():this->m_crDataBarLineColor; 
		lb.lbHatch = 0; 
		hPen = ExtCreatePen(PS_GEOMETRIC | this->m_nDataBarLineStyle | PS_ENDCAP_FLAT, barSize, &lb, 0, NULL);
		hOldPen = (HPEN)SelectObject(hDC, hPen);

		DWORD *nPt = new DWORD[nDatas];
		for(int j=0; j<nDatas; ++j)
		{
			nPt[j]=2;
		}
		if( (this->m_nDataBarBase == kDataBarBaseHBaseline || this->m_nDataBarBase == kDataBarBaseVBaseline) && this->m_bDataBarBiColor )
		{
			POINT *pPoints1 = new POINT[2*nDatas];
			POINT *pPoints2 = new POINT[2*nDatas];

			int i, cnt1, cnt2;
			cnt1 = cnt2 = 0;
			for(i=0; i<nDatas; ++i)
			{
				//if( ( (m_nDataBarBase == kDataBarBaseHZero)?pT->GetData()[i].val[1]:pT->GetData()[i].val[0] ) >= 0.0  )
				if(BarsDivide(i))
				{
					pPoints1[2*cnt1] = pPoints[2*i];
					pPoints1[2*cnt1+1] = pPoints[2*i+1];
					cnt1++;
				}
				else
				{
					pPoints2[2*cnt2] = pPoints[2*i];
					pPoints2[2*cnt2+1] = pPoints[2*i+1];
					cnt2++;
				}
			}

			PolyPolyline(hDC, pPoints1, nPt, cnt1);

			HPEN hPen2;
			if(!this->m_bDataBarSameColor)
			{
				lb.lbColor = this->m_bDataBarSameColor?pT->GetPlotColor():this->m_crDataBarLineColor2; 
				hPen2 = ExtCreatePen(PS_GEOMETRIC | this->m_nDataBarLineStyle | PS_ENDCAP_FLAT, barSize, &lb, 0, NULL);
				SelectObject(hDC, hPen2);
			}
			
			PolyPolyline(hDC, pPoints2, nPt, cnt2);

			if(!this->m_bDataBarSameColor)
			{
				SelectObject(hDC, hPen);
				DeleteObject(hPen2);
			}
			
			delete []pPoints1;
			delete []pPoints2;
		}
		else
		{
			PolyPolyline(hDC, pPoints, nPt, nDatas);
		}
		delete []nPt;

		SelectObject(hDC, hOldPen);
		DeleteObject(hPen);
	}
	else
	{
		MyDrawErrorBar(hDC, pPoints, this, barSize, pT->GetPData(), pT->GetPlotColor(), nDatas);
	}

	delete []pPoints;
	
}

template<class PlotDataT>
POINT	*CPlotDataBarImpl<PlotDataT>::CreateBarData( const RECT &plotRect, const double **ppfRange )
{
	PlotDataT* pT = static_cast<PlotDataT*>(this);
	
	int nDatas = pT->GetDataCount();
	if(nDatas<=0)return 0;
	
	POINT *pPoints = new POINT[2*nDatas];

	double		XB, YB;
	XB = GetPlotCord(pT->GetXBaseline(), plotRect, ppfRange[0], pT->GetPlot()->IsXOpposite(), true, pT->m_xScale);
	YB = GetPlotCord(pT->GetYBaseline(), plotRect, ppfRange[1], pT->GetPlot()->IsYOpposite(), false, pT->m_yScale);
	
	int offset = this->m_nDataBarOffset;

	for(int j = 0; j < nDatas; ++j)
	{
		pPoints[2*j] = pT->m_lnSeg.m_pPoints[j];
		switch(this->m_nDataBarBase)
		{
		case kDataBarBaseBottom:
			pPoints[2*j].x += offset;
			pPoints[2*j+1].x = pPoints[2*j].x;
			pPoints[2*j+1].y = plotRect.bottom;
			break;
		case kDataBarBaseTop:
			pPoints[2*j].x += offset;
			pPoints[2*j+1].x = pPoints[2*j].x;
			pPoints[2*j+1].y = plotRect.top;
			break;
		case kDataBarBaseLeft:
			pPoints[2*j].y -= offset;
			pPoints[2*j+1].x = plotRect.left;
			pPoints[2*j+1].y = pPoints[2*j].y;
			break;
		case kDataBarBaseRight:
			pPoints[2*j].y -= offset;
			pPoints[2*j+1].x = plotRect.right;
			pPoints[2*j+1].y = pPoints[2*j].y;
			break;
		case kDataBarBaseHBaseline:
			pPoints[2*j].x += offset;
			pPoints[2*j+1].x = pPoints[2*j].x;
			pPoints[2*j+1].y = YB;
			break;
		case kDataBarBaseVBaseline:
			pPoints[2*j].y -= offset;
			pPoints[2*j+1].x = XB;
			pPoints[2*j+1].y = pPoints[2*j].y;
			break;
		default:
			delete []pPoints; /* [FIX PD-A-02] bail out immediately */
			return 0;
		}
	}
	return pPoints;
}

template<class PlotDataT>
double		CPlotDataBarImpl<PlotDataT>::GetBarSize(const RECT &plotRect)
{
	PlotDataT* pT = static_cast<PlotDataT*>(this);

	if(!this->m_bDataBarWidthFlexible)return this->m_nDataBarLineSize;

	double w0 = 1.0;

	int nDatas = pT->GetDataCount();
	switch(this->m_nDataBarBase)
	{
	case kDataBarBaseBottom:
	case kDataBarBaseTop:
	case kDataBarBaseHBaseline:
		w0 = (nDatas<=1)?Width(plotRect):fabs(double(pT->m_lnSeg.m_pPoints[1].x - pT->m_lnSeg.m_pPoints[0].x));
		break;
	case kDataBarBaseLeft:
	case kDataBarBaseRight:
	case kDataBarBaseVBaseline:
		w0 = (nDatas<=1)?Height(plotRect):fabs(double(pT->m_lnSeg.m_pPoints[1].y - pT->m_lnSeg.m_pPoints[0].y));
		break;
	}

	return w0*this->m_fDataBarWidthRatio;
}

template<class PlotDataT>
bool		CPlotDataBarImpl<PlotDataT>::BarsDivide(int i)
{
	PlotDataT* pT = static_cast<PlotDataT*>(this);
	//for extended using
	if(this->m_fcnBarDivide)
	{
		return (*this->m_fcnBarDivide)(this->m_pParaBarDivide, pT->GetDataID(), i);
	}
	
	
	bool bret = true;

	switch(this->m_nDataBarBase)
	{
	case kDataBarBaseHBaseline:
		if(pT->GetData()[i].val[1] >= pT->GetYBaseline())bret = true;
		else bret = false;
		break;
	case kDataBarBaseVBaseline:
		if(pT->GetData()[i].val[0] >= pT->GetXBaseline())bret = true;
		else bret = false;
		break;
	}
	return bret;
}

Declare_Namespace_End