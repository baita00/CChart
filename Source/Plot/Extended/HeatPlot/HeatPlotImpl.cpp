#include "HeatPlotImpl.h"
#include "../../Basic/MyMemDC.h"

#if defined(_MSC_VER) && (_MSC_VER>=1400)
#	include <omp.h>
#endif

using namespace NsCChart;

namespace NsCChart{
	extern void	MyDefScreen( void *plot, HDC hDC, const RECT &plotRect, void *pPara );
}

CHeatPlotImpl::CHeatPlotImpl()
{
	m_fcnDefScreen = MyDefScreen;

	SetLegendShow(false);
	SetLegendShadow(false);

	//AddAxis(kLocationLeft);
	//AddAxis(kLocationBottom);
}

CHeatPlotImpl::~CHeatPlotImpl()
{

}

void	CHeatPlotImpl::CopySettings(const CHeatPlotImpl *src)
{
	CHeatPlot::CopySettings(src);
	CPlotImpl::CopySettings(src);
	CCloudLegendImpl<CHeatPlotImpl>::CopySettings(src);
}

void	CHeatPlotImpl::CopyAll(const CHeatPlotImpl *src)
{
	CHeatPlot::CopyAll(src);
	CPlotImpl::CopyAll(src);
	CCloudLegendImpl<CHeatPlotImpl>::CopyAll(src);
}

void	CHeatPlotImpl::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForHeatPlotImpl); //[FIX H19] sync with XYPlotImpl/CloudPlotImpl

	CHeatPlot::Serialize(ar);
	CPlotImpl::Serialize(ar);
	CCloudLegendImpl<CHeatPlotImpl>::Serialize(ar);
}

int		CHeatPlotImpl::RegionIdentifyEx(HDC hDC, POINT point, bool &legendRegion, int &centerAxisRegion)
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
		centerAxisRegion = -1; //[FIX H14] init once: the old loop kept overwriting the result
		//[FIX H14] with the LAST axis test (sync with CloudPlot [FIX H10])
		for(int i=0; i<GetAxesCount(); ++i)
		{
			axis=GetAxis(i);
			theRect=((CAxisImpl*)axis)->GetPlotRectCache(hDC, GetLastClientRect(), GetLastPlotRect( ));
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

void	CHeatPlotImpl::GetDataRange1D( int whichDim, double *range )
{
	if(whichDim == 0)GetXRange(range);
	else if(whichDim == 1)GetYRange(range);
}

void	CHeatPlotImpl::DrawHeatMap( HDC hDC, RECT plotRect )
{
	if(m_nHeatWidth<1 || m_nHeatHeight<1)return;

	double wid = Width(plotRect)/(double)m_nHeatWidth;
	double hei = Height(plotRect)/(double)m_nHeatHeight;

	RECT rt;
	COLORREF cr;
	int i, j;

	if(m_bMultiColor)
	{
		//[FIX H15] filter a local copy: the old code erased out-of-range anchors from
		//[FIX H15] m_vMultiColorPoint for good every frame, and dropped anchors that sit
		//[FIX H15] exactly on the range boundary (closed interval kept here)
		vector<MultiColorPoint> vMcp;
		vMcp.reserve(m_vMultiColorPoint.size());
		for(size_t k=0; k<m_vMultiColorPoint.size(); ++k)
		{
			if(m_vMultiColorPoint[k].val>=GetMapRange()[0] && m_vMultiColorPoint[k].val<=GetMapRange()[1])vMcp.push_back(m_vMultiColorPoint[k]);
		}
		m_vMultiColorPoint.swap(vMcp);
		sort(m_vMultiColorPoint.begin(), m_vMultiColorPoint.end(), multiColorLess);
	}

	for(j=0; j<m_nHeatHeight; ++j)
	{
		for(i=0; i<m_nHeatWidth; ++i)
		{
			if(!m_bXOpposite)
			{
				rt.left = plotRect.left + i*wid;
				rt.right = plotRect.left + (i+1)*wid;
			}
			else
			{
				rt.right = plotRect.right - i*wid;
				rt.left = plotRect.right - (i+1)*wid;
			}
			
			if(!m_bYOpposite)
			{
				rt.bottom = plotRect.bottom - j*hei;
				rt.top = plotRect.bottom - (j+1)*hei;
			}
			else
			{
				rt.top = plotRect.top + j*hei;
				rt.bottom = plotRect.top + (j+1)*hei;
			}
			
			cr = GetMapColor(m_pHeatData[j*m_nHeatWidth+i]);
			FillRct(hDC, rt, cr);
		}
	}
}

void	CHeatPlotImpl::FinalDraw( HDC hDC, const RECT &destRect )
{
	if(!hDC)
	{
		CGlobal::SetLastError(_TEXT("Drawing HDC is null."));
		return;
	}

	if(IsEmpty())
	{
		if(m_fcnDefScreen)(*m_fcnDefScreen)((CPlotImpl *)this, hDC, destRect, m_pParaDefScreen);
		return;
	}

	Declare_MemDC(hDC, hdc);

	if(!m_bMapRangeSet && m_bAutoMapRange)
	{
		CalcMapRange();
		m_bMapRangeSet = true;
	}

	CalcLegends();
	SetAllAxesLegend();
	

	RECT plotRect = GetPlotRectCache(hDC, destRect);

	CPlotImpl::FinalDraw(hdc, destRect);

	DrawHeatMap(hdc, plotRect);

	DrawLegend(hdc);
}

void	CHeatPlotImpl::SetAxisLegend(int location, bool set)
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
		if(!axis->IsXAxis())
		{
			axis->GetPlotIndep()->SetYRange(m_pfMapRange);
			axis->GetPlotIndep()->SetYTickCount(m_nLegends-1);
		}
		else
		{
			axis->GetPlotIndep()->SetXRange(m_pfMapRange);
			axis->GetPlotIndep()->SetXTickCount(m_nLegends-1);
		}
		axis->SetColorBarMarginInner(0);
		axis->SetAxisGap(axis->GetLineSize());

		axis->SetColorBarUserDrawing(true);
		axis->SetFcnUserBarDraw(MyBarDraw, this);
	}
	else
	{
		axis->SetIndependent(false);
	}
}

void	CHeatPlotImpl::SetAllAxesLegend()
{
	if(m_bLeftAxisAsLegend)SetAxisLegend(kLocationLeft, true);
	if(m_bRightAxisAsLegend)SetAxisLegend(kLocationRight, true);
	if(m_bTopAxisAsLegend)SetAxisLegend(kLocationTop, true);
	if(m_bBottomAxisAsLegend)SetAxisLegend(kLocationBottom, true);
}

void	CHeatPlotImpl::MyBarDraw(HDC hDC, const RECT &barRect, bool bX, void *pData)
{
	CHeatPlotImpl *pThis = (CHeatPlotImpl*)pData;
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

////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////

CHeatPlotImplI::CHeatPlotImplI()
{

}

CHeatPlotImplI::~CHeatPlotImplI()
{

}

void	CHeatPlotImplI::CopySettings(const CHeatPlotImplI *src)
{
	CHeatPlotImpl::CopySettings(src);
	CCloudHandler<CHeatPlotImplI>::CopySettings(src);
}

void	CHeatPlotImplI::CopyAll(const CHeatPlotImplI *src)
{
	CHeatPlotImpl::CopyAll(src);
	CCloudHandler<CHeatPlotImplI>::CopyAll(src);
}

void	CHeatPlotImplI::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForHeatPlotImplI);

	CHeatPlotImpl::Serialize(ar);
	CCloudHandler<CHeatPlotImplI>::Serialize(ar);
}
