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

//#include "StdAfx.h"
#include "CloudPlotImpl.h"
#include "CloudLegendImpl.h"
#include "../../Basic/PlotUtility.h"
#include "../../Basic/MyMemDC.h"

using namespace NsCChart;

CCloudPlotImpl::CCloudPlotImpl()
{
	//m_bDrawLegendInChild = false;
	SetLegendShadow(false);
	SetLegendBorderShow(false);
}

CCloudPlotImpl::~CCloudPlotImpl()
{

}

void	CCloudPlotImpl::CopySettings(const CCloudPlotImpl *src)
{
	CCloudPlot::CopySettings(src);
	CPlotImpl::CopySettings(src);
	CCloudLegendImpl<CCloudPlotImpl>::CopySettings(src);
}

void	CCloudPlotImpl::CopyAll(const CCloudPlotImpl *src)
{
	CCloudPlot::CopyAll(src);
	CPlotImpl::CopyAll(src);
	CCloudLegendImpl<CCloudPlotImpl>::CopyAll(src);
}

void	CCloudPlotImpl::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForCloudPlotImpl);

	CCloudPlot::Serialize(ar);
	CPlotImpl::Serialize(ar);
	CCloudLegendImpl<CCloudPlotImpl>::Serialize(ar);
}

RECT	CCloudPlotImpl::AddtionalPlotRectAdjust(HDC hDC, const RECT &plotRect)
{
	return CCloudLegendImpl<CCloudPlotImpl>::AdjustByLegend(hDC, plotRect);
}

void	CCloudPlotImpl::GetDataRange1D( int whichDim, double *range )
{
	double xRange[2], yRange[2];
	GetContourRange(xRange, yRange);

#if	defined(_MSC_VER) && (_MSC_VER>=1300)
	if(whichDim == 0)memcpy_s(range, 2*sizeof(double), xRange, 2*sizeof(double));
	else memcpy_s(range, 2*sizeof(double), yRange, 2*sizeof(double));
#else
	if(whichDim == 0)memcpy(range, xRange, 2*sizeof(double));
	else memcpy(range, yRange, 2*sizeof(double));
#endif
}

int		CCloudPlotImpl::RegionIdentifyEx(HDC hDC, POINT point, bool &legendRegion, int &centerAxisRegion)
{
	int region = RegionIdentify(hDC, point);
	
	int which = LegendRegionIdentify(hDC,point);
	if(which>=0)
	{
		legendRegion = true;
	}
	else
	{
		legendRegion = false;
	}
	
	if(region == kXYRegionData )
	{
		RECT theRect;
		CAxis *axis;
		centerAxisRegion = -1; //[FIX H10] init once: the old loop kept overwriting the result with the LAST axis's test
		for(int i=0; i<GetAxesCount(); i++)
		{
			axis=GetAxis(i);
			theRect=((CAxisImpl*)axis)->GetPlotRectCache(hDC, GetLastClientRect(), GetLastPlotRect());
			//if( (theRect.right-point.x)*(point.x-theRect.left)>=0 && (theRect.top-point.y)*(point.y-theRect.bottom)>=0 )
			if( PtInRect(&theRect,point) )
			{
				if(axis->GetLocation()==kLocationCenterHB)centerAxisRegion = kLocationCenterHB;
				else if(axis->GetLocation()==kLocationCenterHT)centerAxisRegion = kLocationCenterHT;
				else if(axis->GetLocation()==kLocationCenterVL)centerAxisRegion = kLocationCenterVL;
				else if(axis->GetLocation()==kLocationCenterVR)centerAxisRegion = kLocationCenterVR;
			}
		}
	}
	else
	{
		centerAxisRegion = -1;
	}
	
	return region;
}

void	CCloudPlotImpl::SetAxisLegend(int location, bool set)
{
	CAxisImpl *axis = GetAxisByLocation(location);
	if(!axis)return;
	if(set)
	{
		axis->SetIndependent(true);
		axis->SetShowColorBar(true);
		axis->SetBarColor1(GetColor1());
		axis->SetBarColor2(GetColor2());
		//axis->GetPlotIndep()->SetYRange(GetMinValue(), GetMaxValue());
		double range[2];
		GetMapRange(range, 1);
		axis->GetPlotIndep()->SetYRange(range);
		axis->SetColorBarMarginInner(0);
		axis->SetAxisGap(axis->GetLineSize());

		double optRange[2];
		int nTicks, nMinorTicks;
		GetOptimalRangeExact(range, optRange, &nTicks, &nMinorTicks);
		if(axis->IsXAxis())axis->GetPlotIndep()->SetXTickCount(nTicks);
		else axis->GetPlotIndep()->SetYTickCount(nTicks);
		
		axis->SetColorBarUserDrawing(true);
		axis->SetFcnUserBarDraw(MyBarDraw, this);
	}
	else
	{
		axis->SetIndependent(false);
	}
}

void	CCloudPlotImpl::SetAllAxesLegend()
{
	if(m_bLeftAxisAsLegend)SetAxisLegend(kLocationLeft, true);
	if(m_bRightAxisAsLegend)SetAxisLegend(kLocationRight, true);
	if(m_bTopAxisAsLegend)SetAxisLegend(kLocationTop, true);
	if(m_bBottomAxisAsLegend)SetAxisLegend(kLocationBottom, true);
}

RECT	CCloudPlotImpl::GetCloudRect( const RECT &plotRect )
{
	if(m_bSameRange)return plotRect;

	double xRange[2], yRange[2], xCRange[2], yCRange[2];

	GetXRange(xRange);
	GetYRange(yRange);
	GetContourRange(xCRange, yCRange);

	long l, t, r, b;

	l = GetPlotCord(xCRange[0], plotRect, xRange, m_bXOpposite, true, -1.0);
	r = GetPlotCord(xCRange[1], plotRect, xRange, m_bXOpposite, true, -1.0);
	b = GetPlotCord(yCRange[0], plotRect, yRange, m_bYOpposite, false, -1.0);
	t = GetPlotCord(yCRange[1], plotRect, yRange, m_bYOpposite, false, -1.0);

	RECT contourRect = {min(l, r), min(t, b), max(l, r), max(t, b)};
	return contourRect;
}

void	CCloudPlotImpl::DrawBasic( HDC hDC, const RECT &destRect )
{
	CPlotImpl::FinalDraw(hDC, destRect);
}

void	CCloudPlotImpl::FinalDraw( HDC hDC, const RECT &destRect )
{
	if(!hDC)
	{
		CGlobal::SetLastError(_TEXT("Drawing HDC is null."));
		return;
	}

	// Get ranges for plotting
	//double xRange[2], yRange[2];
	
	if(IsCreating())
	{
		DrawDefScreen(hDC, destRect);
		CGlobal::SetLastError(_TEXT("The cloud data is creating when drawing action occur."));
		return;
	}

	CGlobal::MyLock();

	m_pThisContour = this;
	if(GetFieldFcn() == GetContourHeight)
	{
		InitContourRangeByPoints();
	}

	if(!InitCloud(hDC, destRect))
	{
		DrawDefScreen(hDC, destRect);
		CGlobal::MyUnlock();
		CGlobal::SetLastError(_TEXT("The cloud data is not initialized for drawing."));
		return;
	}

	SetAllAxesLegend();
	CalcLegends();

	Declare_MemDC(hDC, hdc);

	RECT plotRect  = GetPlotRectCache(hDC, destRect);
	m_rctLastClientRect = destRect;
	m_rctLastPlotRect = plotRect;

	DrawBkgnd(hdc);
		
	// Draw basics
//	SetEraseReservePlotRect(true);
	DrawBasic(hdc, destRect);

	// Draw the map
	//UpdateImage(m_rctPlot);
	RECT contourRect = GetCloudRect(plotRect);
	DrawCloud(hdc, contourRect, m_bXOpposite, m_bYOpposite);
	
	DrawLegend(hdc);

	CGlobal::MyUnlock();
}

const	tstring	&CCloudPlotImpl::GetAbsDataTitle( int which )
{
	return GetLegendTitle(which);
}

const	tstring	&CCloudPlotImpl::GetAbsDataAppendix( int which )
{
	return CGlobal::m_strNull;;
}

int	CCloudPlotImpl::GetPlotDataCount( void )
{
	return GetLegends();
}

void	CCloudPlotImpl::GetPlotRange( double *xRange, double *yRange )
{
	if(!m_bSameRange)
	{
		GetXRange(xRange);
		GetYRange(yRange);
		return;
	}
	
	GetContourRange(xRange, yRange);
	SetXRange(xRange[0], xRange[1]);
	SetYRange(yRange[0], yRange[1]);

	SetLastPlotRange(xRange, yRange);

	SetXExactRange(true);
	SetYExactRange(true);

	SetXRangeSet(true);
	SetYRangeSet(true);

	double xdr[2], ydr[2];
	GetDataRanges(xdr, ydr);
	GetClsRange(0)->CalcRange(xRange, xdr, IsNewDataComming());
	GetClsRange(1)->CalcRange(yRange, ydr, IsNewDataComming());
}

void	CCloudPlotImpl::MyBarDraw(HDC hDC, const RECT &barRect, bool bX, void *pData)
{
	CCloudPlotImpl *pThis = (CCloudPlotImpl*)pData;
	if(!pThis)return;
	
	double range[2];
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
	memcpy_s(range, 2*sizeof(double), pThis->GetMapRange(), 2*sizeof(double));
#else
	memcpy(range, pThis->GetMapRange(), 2*sizeof(double));
#endif
	RECT rt;
	int i;

	if(!pThis->IsMultiColor() || pThis->GetMultiColorCount()<=0)
	{
		if(!bX)GradientRect(hDC, barRect, kGradientT2B, pThis->m_crColor2, pThis->m_crColor1);
		else GradientRect(hDC, barRect, kGradientL2R, pThis->m_crColor2, pThis->m_crColor1);

		return;
	}
	
	if(!bX)
	{
		rt = barRect;
		rt.top = Ipl_1D_Lin(pThis->GetMultiColorPoint().front().val, range[0], range[1], barRect.bottom, barRect.top);
		GradientRect(hDC, rt, kGradientT2B, pThis->GetMultiColorPoint().front().color, pThis->GetColor1());
		
		rt = barRect;
		rt.bottom = Ipl_1D_Lin(pThis->GetMultiColorPoint().back().val, range[0], range[1], barRect.bottom, barRect.top);
		GradientRect(hDC, rt, kGradientT2B, pThis->GetColor2(), pThis->GetMultiColorPoint().back().color);
		
		for(i=0; i<(int)pThis->GetMultiColorPoint().size()-1; ++i)
		{
			rt.bottom = Ipl_1D_Lin(pThis->GetMultiColorPoint()[i].val, range[0], range[1], barRect.bottom, barRect.top);
			rt.top = Ipl_1D_Lin(pThis->GetMultiColorPoint()[i+1].val, range[0], range[1], barRect.bottom, barRect.top);
			GradientRect(hDC, rt, kGradientT2B, pThis->GetMultiColorPoint()[i+1].color, pThis->GetMultiColorPoint()[i].color);
		}
	}
	else
	{
		rt = barRect;
		rt.right = Ipl_1D_Lin(pThis->GetMultiColorPoint().front().val, range[0], range[1], barRect.left, barRect.right);
		GradientRect(hDC, rt, kGradientL2R, pThis->GetColor1(), pThis->GetMultiColorPoint().front().color);
		
		rt = barRect;
		rt.left = Ipl_1D_Lin(pThis->GetMultiColorPoint().back().val, range[0], range[1], barRect.left, barRect.right);
		GradientRect(hDC, rt, kGradientL2R, pThis->GetMultiColorPoint().back().color, pThis->GetColor2());
		
		for(i=0; i<(int)pThis->GetMultiColorPoint().size()-1; ++i)
		{
			rt.left = Ipl_1D_Lin(pThis->GetMultiColorPoint()[i].val, range[0], range[1], barRect.left, barRect.right);
			rt.right = Ipl_1D_Lin(pThis->GetMultiColorPoint()[i+1].val, range[0], range[1], barRect.left, barRect.right);
			GradientRect(hDC, rt, kGradientL2R, pThis->GetMultiColorPoint()[i].color, pThis->GetMultiColorPoint()[i+1].color);
		}
	}
}

bool	CCloudPlotImpl::InitCloud( HDC hDC, const RECT &destRect )
{
	double xRange[2], yRange[2];
	if(!m_hMemImageDC)
	{
		CreateMemDC(WindowFromDC(hDC));
	}
	if( GetNContour()!=GetNPlanes() || !m_bPlanesReady )
	{
		SetPlanes(GetNContour());
	}
	if(m_bContourChanged)
	{
		GetPlotRange( xRange, yRange );
		m_hWndContour = WindowFromDC(hDC);
		if(!m_hWndContour)m_hWndContour = m_hWnd;
		if(m_bInitContourAsync)
		{
			if(!CreateImageAsync())return false;
		}
		else
		{
			if(!CreateImage())return false;
		}
	}
	m_bContourChanged = false;
	return true;
}

//////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////

CCloudPlotImplI::CCloudPlotImplI()
{

}

CCloudPlotImplI::~CCloudPlotImplI()
{

}

void	CCloudPlotImplI::CopySettings(const CCloudPlotImplI *src)
{
	CCloudPlotImpl::CopySettings(src);
	CCloudHandler<CCloudPlotImplI>::CopySettings(src);
}

void	CCloudPlotImplI::CopyAll(const CCloudPlotImplI *src)
{
	CCloudPlotImpl::CopyAll(src);
	CCloudHandler<CCloudPlotImplI>::CopyAll(src);
}

void	CCloudPlotImplI::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForCloudPlotImplI);

	CCloudPlotImpl::Serialize(ar);
	CCloudHandler<CCloudPlotImplI>::Serialize(ar);


}
