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

#include "../../Basic/MyGdiPlus.h"
#include "ContourPlotImpl.h"
#include "../../Basic/MyMemDC.h"

using namespace NsCChart;

CContourPlotImpl::CContourPlotImpl()
{
	SetLegendShadow(false);
	SetLegendBorderShow(false);
}

CContourPlotImpl::~CContourPlotImpl()
{
	
}

void	CContourPlotImpl::CopySettings(const CContourPlotImpl *src)
{
	CContourPlot::CopySettings(src);
	CContourLinePlotImpl::CopySettings(src);
	CCloudPlot::CopySettings(src);
	CCloudLegendImpl<CContourPlotImpl>::CopySettings(src);
}

void	CContourPlotImpl::CopyAll(const CContourPlotImpl *src)
{
	CopySettings(src);
}

void	CContourPlotImpl::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForContourPlotImpl);

	CContourPlot::Serialize(ar);
	CContourLinePlotImpl::Serialize(ar);
	CCloudPlot::Serialize(ar);
	CCloudLegendImpl<CContourPlotImpl>::Serialize(ar);
}

RECT	CContourPlotImpl::GetCloudRect( RECT plotRect )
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

void	CContourPlotImpl::FinalDraw( HDC hDC, const RECT &destRect )
{
	if(!hDC)
	{
		CGlobal::SetLastError(_TEXT("Drawing HDC is null."));
		return;
	}

	if(IsCreating())
	{
		DrawDefScreen(hDC, destRect);
		CGlobal::SetLastError(_TEXT("The contour data is creating when drawing action occur."));
		return;
	}

	CGlobal::MyLock();
	int nOldMapmode = SetMapMode(hDC, MM_TEXT); //[FIX M13] normalize mapping mode

	m_pThisContour = this;
	if(GetFieldFcn() == GetContourHeight)
	{
		InitContourRangeByPoints();
	}
	
	if(!InitContour(hDC, destRect))
	{
		DrawDefScreen(hDC, destRect);
		SetMapMode(hDC, nOldMapmode); //[FIX M13]
		CGlobal::MyUnlock();
		CGlobal::SetLastError(_TEXT("The contour data is not initialized for drawing."));
		return;
	}
	
	if(!m_bContourLineShow && (!IsXRangeSet() || !IsYRangeSet()))
	{
		double limit[4];
		GetLimits(limit);
		CContourLinePlotImpl::SetRange(limit[0], limit[1], limit[2], limit[3]);

		SetAutoDataColorGeneral(true);
	}

	SetAllAxesLegend();
	CalcLegends();

	double ppfRange[2][2];
	GetPlotRange(ppfRange[0], ppfRange[1]);

	RECT plotRect  = GetPlotRectCache(hDC, destRect);
	m_rctLastClientRect = destRect;
	m_rctLastPlotRect = plotRect;

	Declare_MemDC(hDC, hdc);

	DrawBkgnd(hdc);
	
	// Draw basics
	//SetEraseReservePlotRect(true);
	CPlotImpl::FinalDraw(hdc, destRect);

	if(m_bCloudShow)
	{
		RECT contourRect = GetCloudRect(plotRect);
		DrawCloud(hdc, contourRect, m_bXOpposite, m_bYOpposite);
	}

	if(m_bContourLineShow || m_bDataInfoShow)
	{
		SetPlotLineStyles();
		SetPlotLineSizes();
		if(m_bDataInfoShow)SetDataInfoShow(true);//??DataInfoShow???????????????
		RealizeContourLineShow(m_bContourLineShow);
		
		double *myRng[2];
		myRng[0] = ppfRange[0];
		myRng[1] = ppfRange[1];
		DrawDataSet(hdc, (const double **)myRng);
	}
	
	CCloudLegendImpl<CContourPlotImpl>::DrawLegend(hdc);
	
	SetMapMode(hDC, nOldMapmode); //[FIX M13]
	CGlobal::MyUnlock();
}

RECT	CContourPlotImpl::AddtionalPlotRectAdjust(HDC hDC, const RECT &plotRect)
{
	return CCloudLegendImpl<CContourPlotImpl>::AdjustByLegend(hDC, plotRect);
}

void	CContourPlotImpl::SetAxisLegend(int location, bool set)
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

void	CContourPlotImpl::SetAllAxesLegend()
{
	if(m_bLeftAxisAsLegend)SetAxisLegend(kLocationLeft, true);
	if(m_bRightAxisAsLegend)SetAxisLegend(kLocationRight, true);
	if(m_bTopAxisAsLegend)SetAxisLegend(kLocationTop, true);
	if(m_bBottomAxisAsLegend)SetAxisLegend(kLocationBottom, true);
}

void	CContourPlotImpl::MyBarDraw(HDC hDC, const RECT &barRect, bool bX, void *pData)
{
	CContourPlotImpl *pThis = (CContourPlotImpl*)pData;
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
		GradientRect(hDC, barRect, kGradientT2B, pThis->m_crColor2, pThis->m_crColor1);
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

const	tstring	&CContourPlotImpl::GetAbsDataTitle( int which )
{
	return GetLegendTitle(which);
}

const	tstring	&CContourPlotImpl::GetAbsDataAppendix( int which )
{
	return CGlobal::m_strNull;
}

int	CContourPlotImpl::GetPlotDataCount( void )
{
	return GetLegends();
}

bool	CContourPlotImpl::InitContour( HDC hDC, RECT destRect )
{
	// Update contour planes
	if( GetNContour()!=GetNPlanes() || !m_bPlanesReady )
	{
		SetPlanes(GetNContour());
	}

	// Create Bitmap
	if(!m_hMemImageDC)
	{
		CreateMemDC(WindowFromDC(hDC));
	}
	if(m_bContourChanged)
	{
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
		ResetLines();
	}

	// Create contour lines
	if( (!IsContourCreated() || m_bContourChanged) && (m_bContourLineShow || m_bColorLayering))
	{
		m_hWndContour = WindowFromDC(hDC);
		if(!m_hWndContour)m_hWndContour = m_hWnd;
		if(m_bInitContourAsync)
		{
			if(!CreateContourAsync())return false;
		}
		else
		{
			if(!CreateContour())return false;
		}
		AddContourPointsDisplayOptimal();
	}

	m_bContourChanged = false;
	return true;
}

void	CContourPlotImpl::RealizeContourLineShow(bool bShow)
{
	for(int i=0; i<CContourLinePlotImpl::GetPlotDataCount(); ++i)
	{
		CContourLinePlotImpl::GetAbsPlotData(i)->SetDataLineShow(bShow);
	}
}

////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////

CContourPlotImplI::CContourPlotImplI()
{

}

CContourPlotImplI::~CContourPlotImplI()
{

}

void	CContourPlotImplI::CopySettings(const CContourPlotImplI *src)
{
	CContourPlotImpl::CopySettings(src);
	CCloudHandler<CContourPlotImplI>::CopySettings(src);
}

void	CContourPlotImplI::CopyAll(const CContourPlotImplI *src)
{
	CContourPlotImpl::CopyAll(src);
	CCloudHandler<CContourPlotImplI>::CopyAll(src);
}

void	CContourPlotImplI::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForContourPlotImplI);

	CContourPlotImpl::Serialize(ar);
	CCloudHandler<CContourPlotImplI>::Serialize(ar);
}

bool	CContourPlotImplI::OnLButtonDown( HDC hDC, POINT point, UINT ctrlKey )
{
	bool needUpdate = false;
	if(IsMouseAddContour() && LegendRegionIdentify(hDC, point)<0 && !IsCreating()
		&& PtInRect(&GetLastClientRect(), point)) //[FIX M9] guard creating state and client area
	{
		double data[2];
		POINT ptData = point;
		DPtoLP(hDC, &ptData, 1); //[FIX M8] convert to logical coords before LPToData
		LPToData(&ptData, data);
		AddPlane( (GetFieldFcn())(data[0], data[1], m_pFieldPara) );
		if(!CreateContour())needUpdate = false;
		else needUpdate = true;
	}
	return CCloudHandler<CContourPlotImplI>::OnLButtonDown(hDC, point, ctrlKey) || needUpdate;
}

