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
#include "PlotDataFill.h"
#include "PlotData.h"

Declare_Namespace_CChart

template<class PlotDataT>
class CPlotDataFillImpl : public CPlotDataFill
{
public:
	CPlotDataFillImpl();
	virtual	~CPlotDataFillImpl();

protected:
	bool	AppendFillPoints( HDC hDC, const RECT &plotRect, const double **ppfRange );
	RECT	GetFillClipRect( HDC hDC, const RECT &plotRect, const double **ppfRange );
public:
	void	DrawFillArea( HDC hDC, const RECT &plotRect, const double **ppfRange );
	int		GetRealFillMode(const double **ppfRange);
	bool	IsFillNeeded(const double **ppfRange);
};

template<class PlotDataT>
CPlotDataFillImpl<PlotDataT>::CPlotDataFillImpl()
{
	PlotDataT* pT = static_cast<PlotDataT*>(this);
}

template<class PlotDataT>
CPlotDataFillImpl<PlotDataT>::~CPlotDataFillImpl()
{
	PlotDataT* pT = static_cast<PlotDataT*>(this);
}

template<class PlotDataT>
int		CPlotDataFillImpl<PlotDataT>::GetRealFillMode(const double **ppfRange)
{
	PlotDataT* pT = static_cast<PlotDataT*>(this);

	bool xopposite = pT->GetPlot()->IsXOpposite();
	bool yopposite = pT->GetPlot()->IsYOpposite();

	int fillmode = this->m_nDataFillMode;
	if(this->m_nDataFillMode == kDataFillBellowXBaseline)
	{
		if(pT->GetXBaseline()>=ppfRange[0][1])fillmode=xopposite?kDataFillFromLeftAxis:kDataFillFromRightAxis;
	}
	if(this->m_nDataFillMode == kDataFillAboveXBaseline)
	{
		if(pT->GetXBaseline()<=ppfRange[0][0])fillmode=xopposite?kDataFillFromRightAxis:kDataFillFromLeftAxis;
	}
	if(this->m_nDataFillMode == kDataFillBellowYBaseline)
	{
		if(pT->GetYBaseline()>=ppfRange[1][1])fillmode=yopposite?kDataFillFromBottomAxis:kDataFillFromTopAxis;
	}
	if(this->m_nDataFillMode == kDataFillAboveYBaseline)
	{
		if(pT->GetYBaseline()<=ppfRange[1][0])fillmode=yopposite?kDataFillFromTopAxis:kDataFillFromBottomAxis;
	}
	return fillmode;
}

template<class PlotDataT>
bool	CPlotDataFillImpl<PlotDataT>::IsFillNeeded(const double **ppfRange)
{
	PlotDataT* pT = static_cast<PlotDataT*>(this);
	
	if(pT->GetDataCount()<=0)return false;
	if(!pT->IsVisible())return false;
	if(!this->m_bDataFill)return false;

	long a = pT->m_lnSeg.m_nDatas, b = pT->m_lnSeg.m_nPts4Fill;
//	if(pT->m_lnSeg.m_nDatas <= 0 || pT->m_lnSeg.m_nPts4Fill - pT->m_lnSeg.m_nDatas != 2)return false;

	if(this->m_nDataFillMode <= kDataFillFromRightAxis)return true;

	/////////////////
	// exceed the range, nothing to do
	if(this->m_nDataFillMode == kDataFillBellowXBaseline)
	{
		if(pT->GetXBaseline()<ppfRange[0][0])return false;
	}
	if(this->m_nDataFillMode == kDataFillAboveXBaseline)
	{
		if(pT->GetXBaseline()>ppfRange[0][1])return false;
	}
	if(this->m_nDataFillMode == kDataFillBellowYBaseline)
	{
		if(pT->GetYBaseline()<ppfRange[1][0])return false;
	}
	if(this->m_nDataFillMode == kDataFillAboveYBaseline)
	{
		if(pT->GetYBaseline()>ppfRange[1][1])return false;
	}

	return true;
}

template<class PlotDataT>
bool	CPlotDataFillImpl<PlotDataT>::AppendFillPoints( HDC hDC, const RECT &plotRect, const double **ppfRange )
{
	PlotDataT* pT = static_cast<PlotDataT*>(this);

	if(!IsFillNeeded(ppfRange))return false;

	POINT pt1, pt2;
	pt1 = pT->m_lnSeg.m_pPoints[0];
	pt2 = pT->m_lnSeg.m_pPoints[pT->m_lnSeg.m_nDatas-1];

	int bordersize = pT->GetPlot()->IsLightDataRegion()?pT->GetPlot()->GetLightLineSize():pT->GetPlot()->GetBorderSize();

	// simplify some baseline cases
	int fillmode = GetRealFillMode(ppfRange);

	POINT		point;	
	switch(fillmode)
	{
	case kDataFillClosed:
		break;
	case kDataFillFromBottomAxis:
	case kDataFillFromTopAxis:
	case kDataFillBellowYBaseline:
	case kDataFillAboveYBaseline:
		if(fillmode == kDataFillFromBottomAxis)
			point.y = plotRect.bottom-bordersize/2.0;
		else if(fillmode == kDataFillFromTopAxis)
			point.y = plotRect.top+bordersize/2.0;
		else
			point.y = GetPlotCord(pT->GetYBaseline(), plotRect, ppfRange[1], pT->GetPlot()->IsYOpposite(), false, -1);

		point.x = pt2.x;
		pT->m_lnSeg.m_pPoints[pT->m_lnSeg.m_nPts4Fill - 2] = point;
		point.x = pt1.x;
		pT->m_lnSeg.m_pPoints[pT->m_lnSeg.m_nPts4Fill - 1] = point;

		break;
	case kDataFillFromLeftAxis:
	case kDataFillFromRightAxis:
	case kDataFillBellowXBaseline:
	case kDataFillAboveXBaseline:
		if(fillmode == kDataFillFromLeftAxis)
			point.x = plotRect.left+bordersize/2.0;
		else if(fillmode == kDataFillFromRightAxis)
			point.x = plotRect.right-bordersize/2.0;
		else
			point.x = GetPlotCord(pT->GetXBaseline(), plotRect, ppfRange[0], pT->GetPlot()->IsXOpposite(), true, -1);

		point.y = pt2.y;
		pT->m_lnSeg.m_pPoints[pT->m_lnSeg.m_nPts4Fill - 2] = point;
		point.y = pt1.y;
		pT->m_lnSeg.m_pPoints[pT->m_lnSeg.m_nPts4Fill - 1] = point;
		break;
	default:
		return false;
	}
	return true;
}

template<class PlotDataT>
RECT	CPlotDataFillImpl<PlotDataT>::GetFillClipRect( HDC hDC, const RECT &plotRect, const double **ppfRange )
{
	PlotDataT* pT = static_cast<PlotDataT*>(this);

	RECT clipRect = plotRect;
	if(this->m_nDataFillMode <= kDataFillFromRightAxis)return clipRect;

	int bordersize = pT->GetPlot()->IsLightDataRegion()?pT->GetPlot()->GetLightLineSize():pT->GetPlot()->GetBorderSize();

	bool xopposite = pT->GetPlot()->IsXOpposite();
	bool yopposite = pT->GetPlot()->IsYOpposite();

	long xbase = GetPlotCord(pT->GetXBaseline(), plotRect, ppfRange[0], xopposite, true, -1);
	long ybase = GetPlotCord(pT->GetYBaseline(), plotRect, ppfRange[1], yopposite, false, -1);

	switch(this->m_nDataFillMode)
	{
	case kDataFillBellowXBaseline:
		(xopposite?clipRect.left:clipRect.right) = xbase;
		if(this->m_bDataFillCoverBaseline)
		{
			if(xopposite) xbase -= bordersize;
			else xbase += bordersize;
		}
		break;
	case kDataFillAboveXBaseline:
		(xopposite?clipRect.right:clipRect.left) = xbase;
		if(this->m_bDataFillCoverBaseline)
		{
			if(xopposite) xbase += bordersize;
			else xbase -= bordersize;
		}
		break;
	case kDataFillBellowYBaseline:
		(yopposite?clipRect.bottom:clipRect.top) = ybase;
		if(this->m_bDataFillCoverBaseline)
		{
			if(yopposite) ybase += bordersize;
			else ybase -= bordersize;
		}
		break;
	case kDataFillAboveYBaseline:
		(yopposite?clipRect.top:clipRect.bottom) = ybase;
		if(this->m_bDataFillCoverBaseline)
		{
			if(yopposite) ybase -= bordersize;
			else ybase += bordersize;
		}
		break;
	}

	return clipRect;
}

void	MyDrawFill(HDC hDC, HRGN hFillRgn, COLORREF color, int alpha);
void	MyDrawFill(HDC hDC, COLORREF color, int alpha);
void	MyDrawFillGradient(HDC hDC, const RECT &plotRect, HRGN hFillRgn, int nFillType, COLORREF color0, COLORREF color, int alpha);
void	MyDrawFillGradient(HDC hDC, const RECT &plotRect, int nFillType, COLORREF color0, COLORREF color, int alpha);

template<class PlotDataT>
void	CPlotDataFillImpl<PlotDataT>::DrawFillArea( HDC hDC, const RECT &plotRect, const double **ppfRange )
{
	PlotDataT* pT = static_cast<PlotDataT*>(this);

	if(!IsFillNeeded(ppfRange))return;

	int bordersize = pT->GetPlot()->IsLightDataRegion()?pT->GetPlot()->GetLightLineSize():pT->GetPlot()->GetBorderSize();

	HBRUSH		hBrush, hOldBrush;
	bool bStockBrush = false; /* [FIX PD-A-07] track stock brush */
		
	switch(this->m_nDataFillBrushType)
	{
	case kBrushSolid:
		hBrush = CreateSolidBrush( this->m_crDataFillColor );
		break;
	case kBrushHatch:
		hBrush = CreateHatchBrush(this->m_nDataFillHatchStyle,this->m_crDataFillColor);
		break;
	case kBrushPattern:
		if(this->m_hDataFillPattern)
			hBrush = CreatePatternBrush(this->m_hDataFillPattern);
		else
			hBrush = CreateSolidBrush( this->m_crDataFillColor );
		break;
	default:
		hBrush = (HBRUSH)GetStockObject(NULL_BRUSH);
		bStockBrush = true; /* [FIX PD-A-07] stock object: never delete */
		break;
	}
	hOldBrush = (HBRUSH)SelectObject( hDC,hBrush );

	RECT clientRect = pT->GetPlot()->GetLastClientRect();
	long dx = clientRect.left+1;
	long dy = clientRect.top+1;

	POINT *pP = new POINT[pT->m_lnSeg.m_nPts4Fill];
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
	memcpy_s(pP, pT->m_lnSeg.m_nPts4Fill*sizeof(POINT), pT->m_lnSeg.m_pPoints, pT->m_lnSeg.m_nPts4Fill*sizeof(POINT));
#else
	memcpy(pP, pT->m_lnSeg.m_pPoints, pT->m_lnSeg.m_nPts4Fill*sizeof(POINT));
#endif
	OffsetPoints(pP, pT->m_lnSeg.m_nPts4Fill, dx, dy);

	
	BeginPath(hDC);
	switch(pT->GetPlotType())
	{
	case kXYPlotConnect:
	case kXYPlotStepHV:
	case kXYPlotStepVH:
	case kXYPlotStepHVH:
	case kXYPlotStepVHV:
		//Polyline(hDC, pT->m_lnSeg.m_pPoints, pT->m_lnSeg.m_nPts4Fill);
		Polyline(hDC, pP, pT->m_lnSeg.m_nPts4Fill);
		break;
	case kXYPlotBezier:
		//PolyBezier(hDC, pT->m_lnSeg.m_pPoints, pT->m_lnSeg.m_nPts4Fill );
		PolyBezier(hDC, pP, pT->m_lnSeg.m_nPts4Fill );
		break;
	}			
	EndPath( hDC );

	delete []pP;
	
	int fillmode = GetRealFillMode(ppfRange);
	if(fillmode > kDataFillFromRightAxis)
	{
		RECT clipRect = GetFillClipRect(hDC, plotRect, ppfRange);
		
		RECT clientRect = pT->GetPlot()->GetLastClientRect();
		HDC hMemDC = CreateCompatibleDC(hDC);
		HBITMAP hMemBm = CreateCompatibleBitmap(hDC, Width(clientRect), Height(clientRect));
		HBITMAP hOldBm = (HBITMAP)SelectObject(hMemDC, hMemBm);
		BitBlt(hMemDC, 0, 0, Width(clientRect), Height(clientRect), hDC, clientRect.left, clientRect.top, SRCCOPY);
		
		HRGN hRgn = PathToRegion(hDC);
		MyDrawFill(hMemDC, hRgn, this->m_crDataFillColor, this->m_nDataFillAlpha);
		DeleteObject(hRgn);
		
		BitBlt(hDC, clipRect.left, clipRect.top, Width(clipRect), Height(clipRect), hMemDC, clipRect.left-clientRect.left, clipRect.top-clientRect.top, SRCCOPY);

		SelectObject(hMemDC, hOldBm);
		DeleteDC(hMemDC); /* [FIX PD-A-01] HDC must be released with DeleteDC */
		DeleteObject(hMemBm);
	}
	else
	{
		if(!this->m_bDataFillGradient)
		{
			MyDrawFill(hDC, this->m_crDataFillColor, this->m_nDataFillAlpha);
		}
		else
		{
			MyDrawFillGradient(hDC, plotRect, fillmode, this->m_crDataFillColor0, this->m_crDataFillColor, this->m_nDataFillAlpha);
		}
	}
	
	//Sucessful code
// 	HRGN hFillRgn  = PathToRegion(hDC);
// 	MyDrawFill(hDC, hFillRgn, m_crDataFillColor, m_nDataFillAlpha);
// 	DeleteObject(hFillRgn);

	// original codes
	// use GDI+
	//MyDrawFill(hDC, m_crDataFillColor, m_nDataFillAlpha);
	// GDI+ not needed
	//StrokeAndFillPath(hDC);

	SelectObject(hDC,hOldBrush);
	if(!bStockBrush)DeleteObject(hBrush); /* [FIX PD-A-07] */
}

Declare_Namespace_End
