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

#include "AxisImpl.h"
#include "Renderring/RenderActions.h"	/* [DX-P6A-text] */
#include "Global.h"
#include "PlotImpl.h"
#include "Ranges.h"
#include "../Resources/PlotResources.h"
#include <time.h>
#include "XYPlotImpl.h"

extern int kMaxAxes;

using namespace NsCChart;

CAxisImpl::CAxisImpl(CPlotImpl *plot) : m_pPlot(plot)
{
	m_nRealTitleHeight = m_lfTitleFont.lfHeight;
	m_nRealTickLabelHeight = m_lfLabelFont.lfHeight;
	
	if(CGlobal::m_bLoadDefPatterns)
	{
		HBITMAP hb = (HBITMAP)LoadImage(CGlobal::MyGetModuleHandle(), MAKEINTRESOURCE(IDB_BACKGROUND_IMAGE), IMAGE_BITMAP, 0, 0, LR_DEFAULTCOLOR);
		if(hb)
		{
			SetPattern(hb);
			DeleteObject(hb);
		}
	}

	m_bIndependent = false;
	m_pPlotDep = (CPlotImpl*)plot;
	bool bD = CGlobal::m_bAddDefAxes;
	CGlobal::m_bAddDefAxes = false;
	m_pPlotIndep = new CXYPlotImpl;//如果在CPlotImpl类的构造函数中new axis, 会引起无限循环
	CGlobal::m_bAddDefAxes = bD;
}


CAxisImpl::~CAxisImpl()
{
//	if(m_pPlotIndep)
//	{
//		delete m_pPlotIndep;
//		m_pPlot = 0;
//	}
	delete m_pPlotIndep;
	m_pPlotIndep = 0;
}

void	CAxisImpl::CopySettings(const CAxisImpl *src)
{
	CAxis::CopySettings(src);
	DECLARE_MEMBER_SET(Independent, b);
}

void	CAxisImpl::CopyAll(const CAxisImpl *src)
{
	CAxis::CopyAll(src);
	DECLARE_MEMBER_SET(Independent, b);
}

void	CAxisImpl::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForAxisImpl);

	DECLARE_SERIAL_MEMBER(Independent, b);
	CAxis::Serialize(ar);
}

bool	CAxisImpl::IsIndependent()
{
	return m_bIndependent;
}

void	CAxisImpl::SetIndependent(bool indep)
{
	m_bIndependent = indep;

	if(indep) m_pPlot = m_pPlotIndep;
	else m_pPlot = m_pPlotDep;
}


RECT	CAxisImpl::GetPlotRect( HDC hDC , const RECT &clientRect, const RECT &chartRect )
{
	//RECT chartRect = GetPlot()->GetLastPlotRect();
	RECT plotRect;
	SIZE axisDims, paddingDims;
	plotRect = chartRect;
	axisDims = GetMinDisplaySize( hDC );

	bool bX = IsXAxis() ;
	bool bFloat = (bX?(m_pPlot)->IsXFloatTicks():(m_pPlot)->IsYFloatTicks());
	
	if(!bFloat)
		paddingDims = GetPaddingSize( hDC, plotRect );
	else
		paddingDims = GetPaddingSizeForFloatTicks(hDC, plotRect);
	
	switch( GetLocation() )
	{
	case kLocationBottom:
		plotRect.top=chartRect.bottom + m_nAxisGap;
		plotRect.bottom=plotRect.top+axisDims.cy;
		break;
	case kLocationTop:
		plotRect.bottom=chartRect.top - m_nAxisGap;
		plotRect.top=plotRect.bottom-axisDims.cy;
		break;
	case kLocationLeft:
		plotRect.right=chartRect.left - m_nAxisGap;
		plotRect.left=plotRect.right-axisDims.cx;
		break;
	case kLocationRight:
		plotRect.left=chartRect.right + m_nAxisGap;
		plotRect.right=plotRect.left+axisDims.cx;
		break;
	case kLocationCenterVL:
		plotRect.right = (chartRect.left + chartRect.right)/2;
		plotRect.left = plotRect.right - axisDims.cx;
		break;
	case kLocationCenterVR:
		plotRect.left = (chartRect.left + chartRect.right)/2;
		plotRect.right = plotRect.left + axisDims.cx;
		break;
	case kLocationCenterHB:
		plotRect.top = (chartRect.top + chartRect.bottom)/2;
		plotRect.bottom = plotRect.top + axisDims.cy;
		break;
	case kLocationCenterHT:
		plotRect.bottom = (chartRect.top + chartRect.bottom)/2;
		plotRect.top = plotRect.bottom + axisDims.cy;
		break;
	case kLocationVZero:
		int X0;
		X0 = GetPlotCord(0.0, chartRect, m_pPlot->GetXRange(), m_pPlot->IsXOpposite(), true, -1.0);
		if(fabs((double)X0-chartRect.left)>fabs(chartRect.right-(double)X0))
		{
			plotRect.right = X0;
			plotRect.left = plotRect.right - axisDims.cx;
		}
		else
		{
			plotRect.left = X0;
			plotRect.right = plotRect.left + axisDims.cx;
		}
		break;
	case kLocationHZero:
		int Y0;
		Y0 = GetPlotCord(0.0, chartRect, m_pPlot->GetYRange(), m_pPlot->IsYOpposite(), false, -1.0);
		if(fabs((double)Y0-chartRect.bottom)>fabs(chartRect.top-(double)Y0))
		{
			plotRect.top = Y0;
			plotRect.bottom = plotRect.top + axisDims.cy;
		}
		else
		{
			plotRect.bottom = Y0;
			plotRect.top = plotRect.bottom - axisDims.cy;
		}
		break;
	default:
		break;
	}

	if(bX)
	{
		if(!m_pPlot->IsXOpposite())
		{
			if(!m_bDespiteLow)plotRect.left-=paddingDims.cx;
			if(!m_bDespiteHigh)plotRect.right+=paddingDims.cy;
		}
		else
		{
			if(!m_bDespiteHigh)plotRect.left-=paddingDims.cy;
			if(!m_bDespiteLow)plotRect.right+=paddingDims.cx;
		}
	}
	else
	{
		if(!m_pPlot->IsYOpposite())
		{
			if(!m_bDespiteLow)plotRect.bottom+=paddingDims.cx;
			if(!m_bDespiteHigh)plotRect.top-=paddingDims.cy;
		}
		else
		{
			if(!m_bDespiteHigh)plotRect.bottom+=paddingDims.cy;
			if(!m_bDespiteLow)plotRect.top-=paddingDims.cx;
		}
	}
	return plotRect;
}

RECT	CAxisImpl::GetPlotRectCache( HDC hDC , const RECT &clientRect, const RECT &chartRect )
{
	// [FIX R3] removed function-local static cache (re-entrancy hazard); compute directly.
	return GetPlotRect(hDC, clientRect, chartRect);
}


RECT	CAxisImpl::GetPlotRectWithoutBar( HDC hDC, const RECT &clientRect, const RECT &chartRect )
{
	RECT axisRect = GetPlotRectCache(hDC, clientRect, chartRect);
	if(m_bColorBar)
	{
		switch(GetLocation())
		{
		case kLocationBottom:
		case kLocationCenterHB:
			axisRect.top += m_nColorBarWidth;
			break;
		case kLocationTop:
		case kLocationCenterHT:
			axisRect.bottom -= m_nColorBarWidth;
			break;
		case kLocationLeft:
		case kLocationCenterVL:
			axisRect.right -= m_nColorBarWidth;
			break;
		case kLocationRight:
		case kLocationCenterVR:
			axisRect.left += m_nColorBarWidth;
			break;
		case kLocationHZero:
			if(IsAxisLower())
			{
				axisRect.top += m_nColorBarWidth;
			}
			else
			{
				axisRect.bottom -= m_nColorBarWidth;
			}
			break;
		case kLocationVZero:
			if(IsAxisLower())
			{
				axisRect.right -= m_nColorBarWidth;
			}
			else
			{
				axisRect.left += m_nColorBarWidth;
			}
			break;
		}
	}
	return axisRect;
}


RECT	CAxisImpl::GetBarRect( HDC hDC, const RECT &clientRect, const RECT &chartRect )
{
//	RECT chartRect = GetPlot()->GetLastPlotRect();
	RECT barRect = chartRect;
	
	int margino = m_nColorBarMarginOuter;
	if(margino > m_nColorBarWidth/3) margino = m_nColorBarWidth/3;
	int margini = m_nColorBarMarginInner;
	if(margini > m_nColorBarWidth/3) margini = m_nColorBarWidth/3;

	switch(GetLocation())
	{
	case kLocationBottom:
		barRect.top = chartRect.bottom;
		barRect.bottom = barRect.top + m_nColorBarWidth;
		barRect.top += margino;
		barRect.bottom -= margini;
		break;
	case kLocationCenterHB:
		barRect.top = (chartRect.top + chartRect.bottom)/2;
		barRect.bottom = barRect.top + m_nColorBarWidth;
		barRect.top += margino;
		barRect.bottom -= margini;
		break;
	case kLocationTop:
		barRect.bottom = chartRect.top;
		barRect.top = barRect.bottom - m_nColorBarWidth;
		barRect.top += margini;
		barRect.bottom -= margino;
		break;
	case kLocationCenterHT:
		barRect.bottom = (chartRect.top + chartRect.bottom)/2;
		barRect.top = barRect.bottom - m_nColorBarWidth;
		barRect.top += margini;
		barRect.bottom -= margino;
		break;
	case kLocationLeft:
		barRect.right = chartRect.left;
		barRect.left = barRect.right - m_nColorBarWidth;
		barRect.left += margini;
		barRect.right -= margino;
		break;
	case kLocationCenterVL:
		barRect.right = (chartRect.left + chartRect.right)/2;
		barRect.left = barRect.right - m_nColorBarWidth;
		barRect.left += margini;
		barRect.right -= margino;
		break;
	case kLocationRight:
		barRect.left = chartRect.right;
		barRect.right = barRect.left + m_nColorBarWidth;
		barRect.left += margino;
		barRect.right -= margini;
		break;
	case kLocationCenterVR:
		barRect.left = (chartRect.left + chartRect.right)/2;
		barRect.right = barRect.left + m_nColorBarWidth;
		barRect.left += margino;
		barRect.right -= margini;
		break;
	case kLocationHZero:
		if(IsAxisLower())
		{
			barRect.top = GetPlotCord(0.0, chartRect, m_pPlot->GetYRange(), m_pPlot->IsYOpposite(), false, -1);
			barRect.bottom = barRect.top + m_nColorBarWidth;
			barRect.top += margino;
			barRect.bottom -= margini;
		}
		else
		{
			barRect.bottom = GetPlotCord(0.0, chartRect, m_pPlot->GetYRange(), m_pPlot->IsYOpposite(), false, -1);
			barRect.top = barRect.bottom - m_nColorBarWidth;
			barRect.top += margini;
			barRect.bottom -= margino;
		}
		break;
	case kLocationVZero:
		if(IsAxisLower())
		{
			barRect.right = GetPlotCord(0.0, chartRect, m_pPlot->GetXRange(), m_pPlot->IsXOpposite(), true, -1);
			barRect.left = barRect.right - m_nColorBarWidth;
			barRect.left += margini;
			barRect.right -= margino;
		}
		else
		{
			barRect.left = GetPlotCord(0.0, chartRect, m_pPlot->GetXRange(), m_pPlot->IsXOpposite(), true, -1);
			barRect.right = barRect.left + m_nColorBarWidth;
			barRect.left += margino;
			barRect.right -= margini;
		}
		break;
	}
	return barRect;
}

RECT	CAxisImpl::GetPlotRectQuick( HDC hDC, const RECT &clientRect, const RECT &chartRect )
{
	// [FIX R3] removed function-local static cache (re-entrancy hazard); compute directly.
	return GetPlotRect(hDC, clientRect, chartRect);
}

RECT	CAxisImpl::GetPlotRectWithoutBarQuick( HDC hDC, const RECT &clientRect, const RECT &chartRect )
{
	// [FIX R3] removed function-local static cache (re-entrancy hazard); compute directly.
	return GetPlotRectWithoutBar(hDC, clientRect, chartRect);
}


float	CAxisImpl::GetMaxTickLength()
{
	float mtlen=0;
	if(m_bShowMajorTicks)
	{
		// Addint the major tick
		switch(m_nTickPosition)
		{
		case kTickPositionInner:
			if(m_fTickLength>mtlen)mtlen=m_fTickLength;
			break;
		case kTickPositionBoth:
			if(m_fTickLength/2>mtlen)mtlen=m_fTickLength/2;
			break;
		default:
			break;
		}
	}
	
	if(m_bShowMinorTicks)
	{
		// Addin the minor tick
		switch(m_nMinorTickPosition)
		{
		case kTickPositionInner:
			if(m_fMinorTickLength>mtlen)mtlen=m_fMinorTickLength;
			break;
		case kTickPositionBoth:
			if(m_fMinorTickLength/2>mtlen)mtlen=m_fMinorTickLength/2;
			break;
		default:
			break;
		}
	}
	return mtlen;
}


SIZE CAxisImpl::GetRealTickLabelDimension(HDC hDC, const RECT &chartRect)
{
//	RECT chartRect = GetPlot()->GetLastPlotRect();

	bool			keepGoing = true;
//	HFONT			hFont,hOldFont;
	LOGFONT			logFont;

	int				nMaxLabelWidth;
	int				i;
	tstring			tickLabel;
	int				tickHeight=0;
	SIZE			labelExtent={0,0};

	logFont = m_lfLabelFont;

	bool bX = IsXAxis();
	int	nTicks = (bX?m_pPlot->GetXTickCount():m_pPlot->GetYTickCount());//GetTickCount();
	// Set up font and make sure that the font size will fit
	// the width or height of our chart
	while( keepGoing == true )
	{
		nMaxLabelWidth=0;
		for(i=0; i<nTicks+2; ++i)
		{
			tickLabel=GetMajorTickLabel(i);
			//GetTextExtentPoint(hDC, tickLabel.c_str(),tickLabel.length(),&labelExtent );
			MyGetTextExtentPoint(hDC, &logFont, tickLabel, 0, &labelExtent );
			if(labelExtent.cx>nMaxLabelWidth)nMaxLabelWidth=labelExtent.cx;
		}
		if(IsXAxis())
		{
			if(!m_bXLabelRotate)
			{
				if( nMaxLabelWidth > (m_bTwoStoreyX?2:1)*abs(chartRect.right - chartRect.left) / (nTicks<0?(nTicks+2):(nTicks+1)) && logFont.lfHeight > 4 )
					logFont.lfHeight--;
				else
					keepGoing = false;
			}
			else
			{
				keepGoing = false;
			}
		}
		else
		{
			if( labelExtent.cy > abs(chartRect.bottom - chartRect.top) / (nTicks<0?(nTicks+2):(nTicks+1)) && logFont.lfHeight > 4  )
				logFont.lfHeight--;
			else
				keepGoing = false;
		}
	}

	m_nRealTickLabelHeight = logFont.lfHeight;
	labelExtent.cx = nMaxLabelWidth;
	return labelExtent;
}

SIZE	CAxisImpl::GetRealTickLabelDimensionCache(HDC hDC, const RECT &chartRect)
{
	// [FIX R3] removed function-local static cache (re-entrancy hazard); compute directly.
	return GetRealTickLabelDimension(hDC, chartRect);
}

int	CAxisImpl::GetRealTitleHeight(HDC hDC, const RECT &clientRect, const RECT &chartRect)
{
//	RECT chartRect = GetPlot()->GetLastPlotRect();

	bool keepGoing;
	LOGFONT logFont;
	SIZE tmSize;

	keepGoing = true;
	logFont=m_lfTitleFont;
	if( m_nTitlePosition == 0 )
	{
		while( keepGoing == true )
		{
			MyGetTextExtentPoint(hDC,&logFont,m_strTitle,0,&tmSize);

			if(IsXAxis())
			{
				if( tmSize.cx > abs(chartRect.right - chartRect.left) )
					logFont.lfHeight--;
				else
					keepGoing = false;
			}
			else
			{
				if( tmSize.cx > abs(chartRect.bottom - chartRect.top) )
					logFont.lfHeight--;
				else
					keepGoing = false;
			}

			if( logFont.lfHeight <= 4 ) keepGoing = false;
		}
	}
	m_nRealTitleHeight = logFont.lfHeight;
	return logFont.lfHeight;
}

int	CAxisImpl::GetRealTitleHeightCache(HDC hDC, const RECT &clientRect, const RECT &chartRect)
{
	// [FIX R3] removed function-local static cache (re-entrancy hazard); compute directly.
	return GetRealTitleHeight(hDC, clientRect, chartRect);
}

RECT CAxisImpl::GetTitleRect(HDC hDC, const RECT &clientRect, const RECT &chartRect)
{
	//RECT chartRect = GetPlot()->GetLastPlotRect();
	RECT textRect= clientRect;//GetPlot()->GetLastClientRect();;

	LOGFONT			logFont;
	SIZE			tmSize;

	long			width,height;
	SIZE			paddingSize;//=GetPaddingSize(hDC);
	tstring			tickLabel;
	SIZE			MaxLabelExtent={0,0};

	bool bX = IsXAxis() ;
	bool bFloat = (bX?m_pPlot->IsXFloatTicks():m_pPlot->IsYFloatTicks());
	if(!bFloat)
		paddingSize = GetPaddingSize( hDC, chartRect );
	else
		paddingSize = GetPaddingSizeForFloatTicks(hDC, chartRect);

	//calc the size of tick labels
	if(m_bTickLabelShow)
	{
		MaxLabelExtent = GetRealTickLabelDimensionCache(hDC, chartRect);
		if(IsXAxis() && IsTwoStoreyX())MaxLabelExtent.cy *= 2;
	}

	logFont=m_lfTitleFont;
	logFont.lfHeight = GetRealTitleHeightCache(hDC, clientRect, chartRect);

	if(!IsXAxis() && m_bYTitleVertical)
	{
		HFONT hFont, hOldFont;
		logFont.lfEscapement = 900;
		logFont.lfOrientation = 900;
		hFont = CreateFontIndirect(&logFont);
		hOldFont = (HFONT)SelectObject(hDC, hFont);
		GetTextExtentPoint32(hDC, m_strTitle.c_str(), (int)m_strTitle.length(), &tmSize);
		SelectObject(hDC, hOldFont);
		DeleteObject(hFont);
	}
	else
	{
		MyGetTextExtentPoint(hDC,&logFont,m_strTitle, 0,&tmSize);
	}

	RECT plotRect = GetPlotRectCache(hDC, clientRect, chartRect);
	// Find the rectangle that encloses our axis title
	switch( GetLocation() )
	{
	case kLocationLeft:
	case kLocationCenterVL:
al:
		textRect = chartRect;
		if(GetLocation()==kLocationLeft)
			textRect.right = chartRect.left - m_nTitleGap - MaxLabelExtent.cx - GetMaxTickLength() - m_nLabelGap - m_nAxisGap;
		else if(GetLocation()==kLocationCenterVL)
			textRect.right = (chartRect.left + chartRect.right)/2  - m_nTitleGap - MaxLabelExtent.cx - GetMaxTickLength() - m_nLabelGap;
		else
			textRect.right = GetPlotCord(0.0, chartRect, m_pPlot->GetXRange(), m_pPlot->IsXOpposite(), true, -1)  - m_nTitleGap - MaxLabelExtent.cx - GetMaxTickLength() - m_nLabelGap;
		textRect.left = textRect.right - (m_bYTitleVertical?tmSize.cy:tmSize.cx);

		//ugly repair
		if(textRect.left < plotRect.left)OffsetRect(&textRect, plotRect.left-textRect.left, 0);

		height = chartRect.bottom - chartRect.top;
		
		// Adjust position for font orientation and size
		if(m_nTitlePosition == 0)
		{
			textRect.top = chartRect.top + height/2 - (m_bYTitleVertical?tmSize.cx:tmSize.cy)/2;
			textRect.bottom = textRect.top + (m_bYTitleVertical?tmSize.cx:tmSize.cy);
		}
		else if(m_nTitlePosition<0)
		{
			textRect.bottom = chartRect.bottom;
			textRect.top = textRect.bottom - (m_bYTitleVertical?tmSize.cx:tmSize.cy);
		}
		else
		{
			textRect.top = chartRect.top;
			textRect.bottom = textRect.top + (m_bYTitleVertical?tmSize.cx:tmSize.cy);
		}
		if(IsShowColorBar())
		{
			OffsetRect(&textRect, -m_nColorBarWidth, 0);
		}
		break;
	case kLocationRight:
	case kLocationCenterVR:
ar:
		textRect = chartRect;
		if(GetLocation()==kLocationRight)
			textRect.left = chartRect.right + m_nTitleGap + MaxLabelExtent.cx + GetMaxTickLength() + m_nLabelGap + m_nAxisGap;
		else if(GetLocation()==kLocationCenterVR)
			textRect.left = (chartRect.left + chartRect.right)/2  + m_nTitleGap + MaxLabelExtent.cx + GetMaxTickLength() + m_nLabelGap;
		else
			textRect.left = GetPlotCord(0.0, chartRect, m_pPlot->GetXRange(), m_pPlot->IsXOpposite(), true, -1)  + m_nTitleGap + MaxLabelExtent.cx + GetMaxTickLength() + m_nLabelGap;
		textRect.right = textRect.left + (m_bYTitleVertical?tmSize.cy:tmSize.cx);

		// ugly repair
		if(textRect.right > plotRect.right)OffsetRect(&textRect, plotRect.right-textRect.right, 0);

		height = chartRect.bottom-chartRect.top;

		if(m_nTitlePosition == 0)
		{
			textRect.top = chartRect.top + height/2 - (m_bYTitleVertical?tmSize.cx:tmSize.cy)/2;
			textRect.bottom = textRect.top + (m_bYTitleVertical?tmSize.cx:tmSize.cy);
		}
		else if(m_nTitlePosition<0)
		{
			textRect.bottom = chartRect.bottom;
			textRect.top = textRect.bottom - (m_bYTitleVertical?tmSize.cx:tmSize.cy);
		}
		else
		{
			textRect.top = chartRect.top;
			textRect.bottom = textRect.top + (m_bYTitleVertical?tmSize.cx:tmSize.cy);
		}
		if(IsShowColorBar())
		{
			OffsetRect(&textRect, m_nColorBarWidth, 0);
		}
		break;
	case kLocationTop:
	case kLocationCenterHT:
at:
		textRect = chartRect;
		if(GetLocation()==kLocationTop)
			textRect.bottom = chartRect.top - m_nTitleGap - MaxLabelExtent.cy - GetMaxTickLength() -m_nLabelGap - m_nAxisGap;
		else if(GetLocation()==kLocationCenterHT)
			textRect.bottom = (chartRect.top + chartRect.bottom)/2 - m_nTitleGap - MaxLabelExtent.cy - GetMaxTickLength() - m_nLabelGap;
		else
			textRect.bottom = GetPlotCord(0.0, chartRect, m_pPlot->GetYRange(), m_pPlot->IsYOpposite(), false, -1) - m_nTitleGap - MaxLabelExtent.cy - GetMaxTickLength() - m_nLabelGap;
		textRect.top = textRect.bottom - tmSize.cy;

		width = chartRect.right - chartRect.left; 

		if(m_nTitlePosition == 0)
		{
			textRect.left = chartRect.left + width/2 - tmSize.cx/2;
			textRect.right = textRect.left + tmSize.cx;
		}
		else if(m_nTitlePosition < 0)
		{
			textRect.left = chartRect.left;
			textRect.right = textRect.left + tmSize.cx;
		}
		else
		{
			textRect.right = chartRect.right;
			textRect.left = textRect.right - tmSize.cx;
		}
		

		logFont.lfEscapement = 0;
		logFont.lfOrientation = 0;

		if(IsShowColorBar())
		{
			OffsetRect(&textRect, 0, -m_nColorBarWidth);
		}
		break;
	case kLocationBottom:
	case kLocationCenterHB:
ab:
		textRect = chartRect;
		if(GetLocation()==kLocationBottom)
			textRect.top = chartRect.bottom + m_nTitleGap + MaxLabelExtent.cy + GetMaxTickLength() + m_nLabelGap + m_nAxisGap;
		else if(GetLocation()==kLocationCenterHB)
			textRect.top = (chartRect.top + chartRect.bottom)/2 + m_nTitleGap + MaxLabelExtent.cy + GetMaxTickLength() + m_nLabelGap;
		else
			textRect.top = GetPlotCord(0.0, chartRect, m_pPlot->GetYRange(), m_pPlot->IsYOpposite(), false, -1) + m_nTitleGap + MaxLabelExtent.cy + GetMaxTickLength() + m_nLabelGap;
		textRect.bottom = textRect.top + tmSize.cy;

		width = chartRect.right - chartRect.left; 
		if(m_nTitlePosition == 0)
		{
			textRect.left = chartRect.left + width/2 - tmSize.cx/2;
			textRect.right = textRect.left + tmSize.cx;
		}
		else if(m_nTitlePosition < 0)
		{
			textRect.left = chartRect.left;
			textRect.right = textRect.left + tmSize.cx;
		}
		else
		{
			textRect.right = chartRect.right;
			textRect.left = textRect.right - tmSize.cx;
		}

		logFont.lfEscapement = 0;
		logFont.lfOrientation = 0;

		if(IsShowColorBar())
		{
			OffsetRect(&textRect, 0, m_nColorBarWidth);
		}
		break;
	case kLocationVZero:
		if(IsAxisLower())
		{
			goto al;
		}
		else
		{
			goto ar;
		}
		break;
	case kLocationHZero:
		if(IsAxisLower())
		{
			goto ab;
		}
		else
		{
			goto at;
		}
		break;
	}

	if(m_bSciNotation && GetPowerMag() != 0 && m_bTickLabelShow)
	{
		if(!IsXAxis())
		{
			SIZE sizeSn = GetSizeSN(hDC);
			if(m_nLocation == kLocationLeft || m_nLocation == kLocationCenterVL)
			{
				OffsetRect(&textRect, -sizeSn.cx, 0);
			}
			else
			{
				OffsetRect(&textRect, sizeSn.cx, 0);
			}
		}
	}
	return textRect;
}


RECT CAxisImpl::GetPseudoChartRect( const RECT &chartRect )
{
//	RECT chartRect = GetPlot()->GetLastPlotRect();

	if(!m_bColorBar)
		return chartRect;

	RECT psRect = chartRect;
	switch(GetLocation())
	{
	case kLocationBottom:
		psRect.bottom += m_nColorBarWidth;
		break;
	case kLocationTop:
		psRect.top -= m_nColorBarWidth;
		break;
	case kLocationLeft:
		psRect.left -= m_nColorBarWidth;
		break;
	case kLocationRight:
		psRect.right += m_nColorBarWidth;
		break;
	default:
		break;
	}
	return psRect;
}

RECT CAxisImpl::GetTitleRectCache(HDC hDC, const RECT &clientRect, const RECT &chartRect)
{
	// [FIX R3] removed function-local static cache (re-entrancy hazard); compute directly.
	RECT rt = GetTitleRect(hDC, clientRect, chartRect);
	OffsetRect(&rt, m_sizeTitleOffset.cx, m_sizeTitleOffset.cy);
	return rt;
}

RECT	CAxisImpl::GetLabelRect(int whichTick, tstring &tickLabel, HDC hDC, const RECT &clientRect, const RECT &chartRect, LOGFONT &logFont, bool bX, bool bFloat, double *pfRange, int sign, double position, int tickMarkLength)
{
	double		range;
	
	RECT		textRect;
	double		scale;
	long		startPoint;
	POINT		tickPoint;
	SIZE		labelExtent={0,0};

	// [FIX FT3] float-tick positions are ABSOLUTE DATA VALUES: map with pfRange, not [TickMin,TickMax] (G3 reverted, plan A)
	range = pfRange[1] - pfRange[0];

	logFont.lfEscapement = 0;
	logFont.lfOrientation = 0;


	if(bX)
	{
		//startPoint = (GetLocation() == kLocationBottom || GetLocation() == kLocationCenterHB)?chartRect.bottom:chartRect.top;
		if(GetLocation() == kLocationBottom)
			startPoint = chartRect.bottom + m_nAxisGap;
		else if(GetLocation() == kLocationTop)
			startPoint = chartRect.top - m_nAxisGap;
		else if(GetLocation()==kLocationCenterHB || GetLocation()==kLocationCenterHT)
			startPoint = (chartRect.bottom + chartRect.top)/2;
		else
			startPoint = GetPlotCord(0.0, chartRect, m_pPlot->GetYRange(), m_pPlot->IsYOpposite(), false, -1);
		
		scale = (fabs(range)>fMinVal)? (double)abs(chartRect.right - chartRect.left)/range : 0.0; // [FIX GH-F1]
		
		// Tick labels
		tickPoint.x = GetPlotCord(position, chartRect, pfRange, m_pPlot->IsXOpposite(), true, scale);
		//tickPoint.y = startPoint - sign*tickMarkLength/2;
		tickPoint.y = startPoint - sign*(tickMarkLength + m_nLabelGap);
		
		//
		MyGetTextExtentPoint(hDC, &logFont, tickLabel, 0, &labelExtent);
		textRect.left = tickPoint.x - (m_bXLabelRotate?labelExtent.cy:labelExtent.cx)/2;
		textRect.right = tickPoint.x + (m_bXLabelRotate?labelExtent.cy:labelExtent.cx)/2;
		
		//if(GetLocation() == kLocationBottom || GetLocation() == kLocationCenterHB)
		if(IsAxisLower())
		{
			textRect.top = tickPoint.y;
			textRect.bottom = textRect.top + (m_bXLabelRotate?labelExtent.cx+m_nXLabelRotateModification:labelExtent.cy);
			
			if(IsTwoStoreyX() && whichTick%2==1)
				OffsetRect(&textRect, 0, (m_bXLabelRotate?labelExtent.cx+m_nXLabelRotateModification:labelExtent.cy));
		}
		else
		{
			textRect.bottom = tickPoint.y;
			textRect.top = textRect.bottom - (m_bXLabelRotate?labelExtent.cx+m_nXLabelRotateModification:labelExtent.cy);
			
			if(IsTwoStoreyX()  && whichTick%2==1)
				OffsetRect(&textRect, 0, -(m_bXLabelRotate?labelExtent.cx+m_nXLabelRotateModification:labelExtent.cy));
		}
		OffsetRect(&textRect, m_sizeLabelOffset.cx, m_sizeLabelOffset.cy);// Adding offset
	}
	else
	{
		// Major Tick marks
		//startPoint = ((GetLocation()==kLocationLeft || GetLocation()==kLocationCenterVL)?chartRect.left:chartRect.right);
		if(GetLocation() == kLocationLeft)
			startPoint = chartRect.left - m_nAxisGap;
		else if(GetLocation() == kLocationRight)
			startPoint = chartRect.right + m_nAxisGap;
		else if(GetLocation()==kLocationCenterVL || GetLocation()==kLocationCenterVR)
			startPoint = (chartRect.left + chartRect.right)/2;
		else
			startPoint = GetPlotCord(0.0, chartRect, m_pPlot->GetXRange(), m_pPlot->IsXOpposite(), true, -1);
		
		scale = (fabs(range)>fMinVal)? fabs(double(chartRect.bottom - chartRect.top))/range : 0.0; // [FIX GH-F1]
		
		// Tick labels
		tickPoint.y = GetPlotCord(position, chartRect, pfRange, m_pPlot->IsYOpposite(), false, scale);
		//tickPoint.x = startPoint - sign*tickMarkLength/2;
		tickPoint.x = startPoint - sign*(tickMarkLength + m_nLabelGap);
		//TEST
		TCHAR *str = (TCHAR *)tickLabel.c_str();
		//
		MyGetTextExtentPoint(hDC, &logFont, tickLabel, 0, &labelExtent);
		textRect.top = tickPoint.y - labelExtent.cy/2;
		textRect.bottom = tickPoint.y + labelExtent.cy/2;
		
		//if(GetLocation() == kLocationLeft || GetLocation() == kLocationCenterVL)
		if(IsAxisLower())
		{
			textRect.right = tickPoint.x;
			textRect.left = textRect.right - labelExtent.cx;
		}
		else
		{
			textRect.left = tickPoint.x;
			textRect.right = textRect.left + labelExtent.cx;
		}

		if(m_bSciNotation && GetPowerMag()!=0)
		{
			//if(m_nLocation == kLocationLeft || m_nLocation == kLocationCenterVL)
			if(IsAxisLower())
			{
				SIZE sizeSN = GetSizeSN(hDC);
				OffsetRect(&textRect, -sizeSN.cx, 0);
			}
			
		}
		OffsetRect(&textRect, m_sizeLabelOffset.cx, m_sizeLabelOffset.cy);// Adding offset
	}

	return textRect;
}

void CAxisImpl::OnDraw(HDC hDC, const RECT &clientRect, const RECT &chartRect)
{
	if(!m_bVisible)
	{
		CGlobal::SetLastError(_TEXT("The axis is invisible."));
		return;
	}

	if(m_bIndependent)
	{
		m_pPlotIndep->SetLastClientRect(m_pPlotDep->GetLastClientRect());
		m_pPlotIndep->SetLastPlotRect(m_pPlotDep->GetLastPlotRect());
	}
	
	DrawFrame(hDC, clientRect, chartRect);
	DrawColorBar(hDC, clientRect, chartRect);
	DrawTitle(hDC, clientRect, chartRect );
	DrawAxisLine(hDC,clientRect,chartRect);
	DrawAxisArrows(hDC, clientRect, chartRect);
	DrawMajorTicks(hDC,clientRect,chartRect);
	DrawMinorTicks(hDC,clientRect,chartRect);
	DrawTickLabels(hDC,clientRect,chartRect);
	DrawSNPower(hDC, clientRect, chartRect);
}


void	CAxisImpl::DrawFrame(HDC hDC, const RECT &clientRect, const RECT &chartRect)
{
	HPEN hPen, hOldPen;
	HBRUSH hBrush, hOldBrush;

	if(m_bSelected)
	{
		if(m_pPlot->GetLightLineSize()<=0)return;
		hPen = CreatePen(m_pPlot->GetSelectLineStyle(), m_pPlot->GetSelectLineSize(), m_pPlot->GetSelectColor());
	}
	else if(m_bLighted)
	{
		if(m_pPlot->GetLightLineSize()<=0)return;
		hPen = CreatePen(m_bBorderShow?m_pPlot->GetLightLineStyle():PS_DASHDOT, m_bBorderShow?m_nBorderSize+1:1, m_pPlot->GetLightColor());
	}
	else if(m_bBorderShow)
	{
		hPen = CreatePen(PS_SOLID, m_nBorderSize, m_crAxisColor);
	}
	else
	{
		hPen = (HPEN)GetStockObject(NULL_PEN);
	}

	switch(m_nBrushType)
	{
	case kBrushSolid:
		hBrush = CreateSolidBrush(m_crBgColor);
		break;
	case kBrushHatch:
		hBrush = CreateHatchBrush(m_nHatchStyle, m_crHatchColor);
		break;
	case kBrushPattern:
		hBrush = CreatePatternBrush(m_hPattern);
		break;
	default:
		hBrush = (HBRUSH)GetStockObject(NULL_BRUSH);
		break;
	}
	
	hOldPen = (HPEN)SelectObject(hDC, hPen);
	hOldBrush = (HBRUSH)SelectObject(hDC, hBrush);

	////////////////////////////////////////
	//optimize calculation of rect
// 	static RECT rtL[kMaxAxes], rtS[kMaxAxes], rt[kMaxAxes];
// 	if(!RectEqual(rtL[m_nLocation], clientRect) || !RectEqual(rtS[m_nLocation], chartRect) || m_pPlot->IsForceUpdateAxes())
// 	{
// 		rt[m_nLocation] = GetPlotRectWithoutBar(hDC, clientRect,chartRect);
// 		rtL[m_nLocation] = clientRect;
// 		rtS[m_nLocation] = chartRect;
// 	}
// 	RECT rect = rt[m_nLocation];

	RECT rect = GetPlotRectWithoutBarQuick(hDC, clientRect, chartRect);
	//original
//	RECT rect = GetPlotRectWithoutBar( hDC, clientRect, chartRect );

	//ugly repair
	RECT edgeRect = {rect.left, rect.top, rect.right+1, rect.bottom+1};
	if(!DrawRectEdgeGuarded(hDC, edgeRect))	/* [DX-FULLSWAP-P4K-plotcall] */
	{
		if(!DrawRectBrushGuarded(hDC, edgeRect))	/* [DX-P5A-bgcall] */
			if(!DrawRectFullGuarded(hDC,rect.left, rect.top, rect.right+1, rect.bottom+1)) Rectangle(hDC,rect.left, rect.top, rect.right+1, rect.bottom+1) /* [DX-P6D-rect] */;
	}

	SelectObject(hDC,hOldBrush);
	DeleteObject(hBrush);
	SelectObject(hDC,hOldPen);
	DeleteObject(hPen);
}


void CAxisImpl::DrawTitle(HDC hDC, const RECT &clientRect, const RECT &chartRect)
{
	if( m_strTitle == _TEXT("") || !m_bShowTitle )return;

	//unsigned int	textMode;
	RECT	textRect;
	HFONT	hFont,hOldFont;
	LOGFONT logFont;
	COLORREF titlecolor;

	textRect = GetTitleRectCache(hDC, clientRect,chartRect);// also set height of title font and ticklabel font
// 	// Adding offset
// 	OffsetRect(&textRect, m_sizeTitleOffset.cx, m_sizeTitleOffset.cy);
	
	logFont=m_lfTitleFont;
	logFont.lfHeight = m_nRealTitleHeight;

	if(m_bSameColor)
		titlecolor = m_crAxisColor;
	else
		titlecolor = m_crTitleColor;
	
	SetBkMode( hDC,TRANSPARENT );
	SetTextColor( hDC,titlecolor );
	//Rectangle(hDC,textRect.left,textRect.top,textRect.right,textRect.bottom);

	// Find the rectangle that encloses our axis title
	int x0,y0;
	
	x0 = textRect.left;
	y0 = textRect.top;

	if(!IsXAxis() && m_bYTitleVertical)
	{
		switch( GetLocation() )
		{
		case kLocationLeft:
		case kLocationCenterVL:
bl:
			logFont.lfEscapement = 900;
			logFont.lfOrientation = 900;
			x0 = textRect.left;
			y0 = textRect.bottom;
			break;
		case kLocationRight:
		case kLocationCenterVR:
br:
			logFont.lfEscapement = 2700;
			logFont.lfOrientation = 2700;
			x0 = textRect.right;
			y0 = textRect.top;
			break;
		case kLocationVZero:
			if(IsAxisLower())
			{
				goto bl;
			}
			else
			{
				goto br;
			}
			break;
		default:
			break;
		}
	}
	
	
	hFont = CreateFontIndirect(&logFont);
	hOldFont = (HFONT)SelectObject(hDC,hFont);
	
	//if(GetLocation() == kLocationBottom || GetLocation() == kLocationTop
	//	|| GetLocation() == kLocationCenterHB || GetLocation() == kLocationCenterHT)
	if(IsXAxis() || !m_bYTitleVertical)
	{
		RECT rect;
		rect.left = rect.right = x0;
		rect.bottom = rect.top = y0;
		if(!DrawTextGuarded(hDC, m_strTitle.c_str(), (int)m_strTitle.length(), &rect, DT_CALCRECT)) DrawText(hDC, m_strTitle.c_str(), (int)m_strTitle.length(), &rect, DT_CALCRECT) /* [DX-P6A-text] */;
		if(!DrawTextGuarded(hDC, m_strTitle.c_str(), (int)m_strTitle.length(), &rect, DT_CENTER)) DrawText(hDC, m_strTitle.c_str(), (int)m_strTitle.length(), &rect, DT_CENTER) /* [DX-P6A-text] */;
	}
	else
	{
		if(!TextOutGuarded(hDC, x0, y0, m_strTitle.c_str(), (int)m_strTitle.length())) TextOut(hDC, x0, y0, m_strTitle.c_str(), (int)m_strTitle.length()) /* [DX-P6A-text] */;
	}

	SelectObject(hDC, hOldFont );
	DeleteObject(hFont);

	if(m_bShowTitleRect)
	{
		HPEN hPen, hOldPen;
		hPen = CreatePen(m_nTitleRectLineStyle, m_nTitleRectLineSize, m_crTitleColor);
		hOldPen = (HPEN)SelectObject(hDC, hPen);
		HBRUSH hBrush, hOldBrush;
		hBrush = (HBRUSH)GetStockObject(NULL_BRUSH);
		hOldBrush = (HBRUSH)SelectObject(hDC, hBrush);

		//FrameRect(hDC, &textRect, (HBRUSH)GetStockObject(BLACK_BRUSH));
		RECT titleEdgeRect = {textRect.left, textRect.top, textRect.right, textRect.bottom};
		if(!DrawRectEdgeGuarded(hDC, titleEdgeRect))	/* [DX-FULLSWAP-P4K-titlecall] */
			if(!DrawRectFullGuarded(hDC, textRect.left, textRect.top, textRect.right, textRect.bottom)) Rectangle(hDC, textRect.left, textRect.top, textRect.right, textRect.bottom) /* [DX-P6D-rect] */;
		
		SelectObject(hDC, hOldBrush);
		SelectObject(hDC, hOldPen);
		DeleteObject(hPen);
	}
}


void CAxisImpl::DrawAxisLine(HDC hDC, const RECT &clientRect, const RECT &chartRect)
{
	if(!m_bShowAxisLine)return;
	
//	RECT chartRect = GetPlot()->GetLastPlotRect();
	//POINT tmpPoint;
	bool bX = IsXAxis() ;
	double pfRange[2];
	if(bX) m_pPlot->GetXRange(pfRange);
	else m_pPlot->GetYRange(pfRange);
	if( fabs( pfRange[1] - pfRange[0] ) <= fMinVal )return;

	RECT chartRct = chartRect;

	if(m_bColorBar)
		chartRct = GetPseudoChartRect(chartRct);

	HPEN		hPen,hOldPen;

	hPen = CreatePen( m_nLineStyle, m_nLineSize, m_crAxisColor );
	hOldPen = (HPEN)SelectObject(hDC,hPen);
	//firstly, draw the axis line
	switch( GetLocation() )
	{
	case kLocationLeft:
		MoveToEx(hDC,chartRct.left - m_nAxisGap, chartRct.bottom,NULL);
		if(!LineToGuarded(hDC,chartRct.left - m_nAxisGap, chartRct.top)) LineTo(hDC,chartRct.left - m_nAxisGap, chartRct.top) /* [DX-P6B-line] */;
		break;
	case kLocationRight:
		MoveToEx(hDC,chartRct.right + m_nAxisGap, chartRct.bottom,NULL);
		if(!LineToGuarded(hDC,chartRct.right + m_nAxisGap, chartRct.top)) LineTo(hDC,chartRct.right + m_nAxisGap, chartRct.top) /* [DX-P6B-line] */;
		break;
	case kLocationBottom:
		MoveToEx(hDC,chartRct.left, chartRct.bottom + m_nAxisGap,NULL);
		if(!LineToGuarded(hDC,chartRct.right, chartRct.bottom + m_nAxisGap)) LineTo(hDC,chartRct.right, chartRct.bottom + m_nAxisGap) /* [DX-P6B-line] */;
		break;
	case kLocationTop:
		MoveToEx(hDC,chartRct.left, chartRct.top - m_nAxisGap, NULL);
		if(!LineToGuarded(hDC,chartRct.right, chartRct.top - m_nAxisGap )) LineTo(hDC,chartRct.right, chartRct.top - m_nAxisGap ) /* [DX-P6B-line] */;
		break;
	case kLocationCenterVL:
	case kLocationCenterVR:
		MoveToEx(hDC,(chartRct.left+chartRct.right)/2,chartRct.bottom,NULL);
		if(!LineToGuarded(hDC,(chartRct.left+chartRct.right)/2,chartRct.top)) LineTo(hDC,(chartRct.left+chartRct.right)/2,chartRct.top) /* [DX-P6B-line] */;
		break;	// [FA1] S2: center-vertical (VL/VR) axis fell through into horizontal (HB/HT) case, drawing an extra cross line
	case kLocationCenterHB:
	case kLocationCenterHT:
		MoveToEx(hDC,chartRct.left,(chartRct.top+chartRct.bottom)/2,NULL);
		if(!LineToGuarded(hDC,chartRct.right,(chartRct.top+chartRct.bottom)/2)) LineTo(hDC,chartRct.right,(chartRct.top+chartRct.bottom)/2) /* [DX-P6B-line] */;
		break;
	case kLocationVZero:
		long X0;
		X0 = GetPlotCord(0.0, chartRct, m_pPlot->GetXRange(), m_pPlot->IsXOpposite(), true, -1.0);
		MoveToEx(hDC,X0,chartRct.bottom,NULL);
		if(!LineToGuarded(hDC,X0,chartRct.top)) LineTo(hDC,X0,chartRct.top) /* [DX-P6B-line] */;
		break;
	case kLocationHZero:
		long Y0;
		Y0 = GetPlotCord(0.0, chartRct, m_pPlot->GetYRange(), m_pPlot->IsYOpposite(), false, -1.0);
		MoveToEx(hDC,chartRct.left,Y0,NULL);
		if(!LineToGuarded(hDC,chartRct.right,Y0)) LineTo(hDC,chartRct.right,Y0) /* [DX-P6B-line] */;
		break;
	}
	SelectObject(hDC,hOldPen);
	DeleteObject(hPen);
}


void CAxisImpl::DrawAxisArrows(HDC hDC, const RECT &clientRect, const RECT &chartRect)
{
//	RECT chartRect = GetPlot()->GetLastPlotRect();

	bool bX = IsXAxis() ;
	double pfRange[2];
	if(bX) m_pPlot->GetXRange(pfRange);
	else m_pPlot->GetYRange(pfRange);
	if( fabs( pfRange[1] - pfRange[0] ) <= fMinVal )return;

	RECT chartRct = chartRect;
	if(m_bColorBar)
		chartRct = GetPseudoChartRect(chartRct);
	
	HPEN		hPen,hOldPen;
	HBRUSH		hBrush, hOldBrush;
	
	hPen = CreatePen( m_nLineStyle, m_nLineSize, m_crAxisColor );
	hOldPen = (HPEN)SelectObject(hDC, hPen);
	hBrush = CreateSolidBrush( m_crAxisColor );
	hOldBrush = (HBRUSH)SelectObject(hDC, hBrush);

	POINT point;
	if(m_bArrowStart)
	{
		switch( GetLocation() )
		{
		case kLocationLeft:
			if(!m_bArrowReverse)
			{
				point.x = chartRct.left - m_nAxisGap;
				point.y = chartRct.bottom - m_nArrowRatio*m_nArrowSize;
			}
			else
			{
				point.x = chartRct.left - m_nAxisGap;
				point.y = chartRct.bottom;
			}
			goto yStart;
		case kLocationRight:
			if(!m_bArrowReverse)
			{
				point.x = chartRct.right + m_nAxisGap;
				point.y = chartRct.bottom - m_nArrowRatio*m_nArrowSize;
			}
			else
			{
				point.x = chartRct.right + m_nAxisGap;
				point.y = chartRct.bottom;
			}
			goto yStart;
		case kLocationCenterVL:
		case kLocationCenterVR:
			if(!m_bArrowReverse)
			{
				point.x = (chartRct.left + chartRct.right)/2;
				point.y = chartRct.bottom - m_nArrowRatio*m_nArrowSize;
			}
			else
			{
				point.x = (chartRct.left + chartRct.right)/2;
				point.y = chartRct.bottom;
			}
yStart:
			DrawArrow(hDC, point, false, hPen, hBrush, false);
			break;
		case kLocationBottom:
			if(!m_bArrowReverse)
			{
				point.x = chartRct.left + m_nArrowRatio*m_nArrowSize;
				point.y = chartRct.bottom + m_nAxisGap;
			}
			else
			{
				point.x = chartRct.left;
				point.y = chartRct.bottom + m_nAxisGap;
			}
			goto xStart;
		case kLocationTop:
			if(!m_bArrowReverse)
			{
				point.x = chartRct.left + m_nArrowRatio*m_nArrowSize;
				point.y = chartRct.top - m_nAxisGap;
			}
			else
			{
				point.x = chartRct.left;
				point.y = chartRct.top - m_nAxisGap;
			}
			goto xStart;
		case kLocationCenterHB:
		case kLocationCenterHT:
			if(!m_bArrowReverse)
			{
				point.x = chartRct.left + m_nArrowRatio*m_nArrowSize;
				point.y = (chartRct.bottom + chartRct.top)/2;
			}
			else
			{
				point.x = chartRct.left;
				point.y = (chartRct.bottom + chartRct.top)/2;
			}
xStart:
			DrawArrow(hDC, point, true, hPen, hBrush, false);
			break;
		default:
			break;
		}
	}

	if(m_bArrowEnd)
	{
		switch( GetLocation() )
		{
		case kLocationLeft:
			if(!m_bArrowReverse)
			{
				point.x = chartRct.left - m_nAxisGap;
				point.y = chartRct.top;
			}
			else
			{
				point.x = chartRct.left - m_nAxisGap;
				point.y = chartRct.top + m_nArrowRatio*m_nArrowSize;
			}
			goto yEnd;
		case kLocationRight:
			if(!m_bArrowReverse)
			{
				point.x = chartRct.right + m_nAxisGap;
				point.y = chartRct.top;
			}
			else
			{
				point.x = chartRct.right + m_nAxisGap;
				point.y = chartRct.top + m_nArrowRatio*m_nArrowSize;
			}
			goto yEnd;
		case kLocationCenterVL:
		case kLocationCenterVR:
			if(!m_bArrowReverse)
			{
				point.x = (chartRct.left + chartRct.right)/2;
				point.y = chartRct.top;
			}
			else
			{
				point.x = (chartRct.left + chartRct.right)/2;
				point.y = chartRct.top + m_nArrowRatio*m_nArrowSize;
			}
			
yEnd:
			DrawArrow(hDC, point, false, hPen, hBrush, true);
			break;
		case kLocationBottom:
			if(!m_bArrowReverse)
			{
				point.x = chartRct.right;
				point.y = chartRct.bottom + m_nAxisGap;
			}
			else
			{
				point.x = chartRct.right - m_nArrowRatio*m_nArrowSize;
				point.y = chartRct.bottom + m_nAxisGap;
			}
			goto xEnd;
		case kLocationTop:
			if(!m_bArrowReverse)
			{
				point.x = chartRct.right;
				point.y = chartRct.top - m_nAxisGap;
			}
			else
			{
				point.x = chartRct.right - m_nArrowRatio*m_nArrowSize;
				point.y = chartRct.top - m_nAxisGap;
			}
			goto xEnd;
		case kLocationCenterHB:
		case kLocationCenterHT:
			if(!m_bArrowReverse)
			{
				point.x = chartRct.right;
				point.y = (chartRct.bottom + chartRct.top)/2;
			}
			else
			{
				point.x = chartRct.right - m_nArrowRatio*m_nArrowSize;
				point.y = (chartRct.bottom + chartRct.top)/2;
			}
xEnd:
			DrawArrow(hDC, point, true, hPen, hBrush, true);
			break;
		default:
			break;
		}
	}

	SelectObject(hDC, hOldBrush);
	DeleteObject(hBrush);
	SelectObject(hDC,hOldPen);
	DeleteObject(hPen);
}


void CAxisImpl::DrawMajorTicks(HDC hDC, const RECT &clientRect, const RECT &chartRect)
{
//	RECT chartRect = GetPlot()->GetLastPlotRect();

	if(!m_bShowMajorTicks)return;

	bool bX = IsXAxis() ;

	RECT chartRct = chartRect;
	if(m_bColorBar)
		chartRct = GetPseudoChartRect(chartRct);

	double position, range;

	HPEN		hPen,hOldPen;
	double		scale, interval, tickScale;
	int			i;
	long		startPoint;
	int			tickMarkLength;
	POINT		tickPoint;

	COLORREF	tickcolor;
	if(m_bSameColor)
	{
		tickcolor = m_crAxisColor;
	}
	else
	{
		tickcolor = m_crTickColor;
	}

	hPen = CreatePen( PS_SOLID, m_nTickSize, tickcolor );
	hOldPen = (HPEN)SelectObject(hDC,hPen);

	double pfRange[2];
	if(bX) m_pPlot->GetXRange(pfRange);
	else m_pPlot->GetYRange(pfRange);
	bool bFloat = (bX?m_pPlot->IsXFloatTicks():m_pPlot->IsYFloatTicks());
	double fTickMax = (bX?m_pPlot->GetXTickMax():m_pPlot->GetYTickMax());
	double fTickMin = (bX?m_pPlot->GetXTickMin():m_pPlot->GetYTickMin());

	if(!bFloat)
	{
		range = pfRange[1] - pfRange[0];
	}
	else
	{
		range = fTickMax - fTickMin;
	}
	
	// [FIX FT3] float-tick positions are ABSOLUTE DATA VALUES: map with pfRange, not [TickMin,TickMax] (G3 reverted, plan A)
	tickMarkLength = m_fTickLength;

	int nTicks, nMinorTicks;
	if(bX)
	{
		nTicks = m_pPlot->GetXTickCount();
		nMinorTicks = m_pPlot->GetXMinorTickCount();
	}
	else
	{
		nTicks = m_pPlot->GetYTickCount();
		nMinorTicks = m_pPlot->GetYMinorTickCount();
	}
	
	interval = (nTicks+1!=0)? range/(nTicks+1) : 0.0; // [FIX GH-F3] guard nTicks==-1
	tickScale = (nMinorTicks!=0)? interval /nMinorTicks : 0.0; // [FIX GH-F3] guard nMinorTicks==0

	//then draw ticks and marks
	for( i = 0; i <= nTicks+1; ++i )
	{
		position = m_pPlot->GetMajorTickPosValue( bX?0:1, i );

		if(IsXAxis())
		{
			//startPoint = GetLocation() == kLocationBottom?chartRct.bottom:chartRct.top;
			if(GetLocation()==kLocationBottom)
				startPoint = chartRct.bottom + m_nAxisGap;
			else if(GetLocation()==kLocationTop)
				startPoint = chartRct.top - m_nAxisGap;
			else if(GetLocation()==kLocationCenterHB || GetLocation()==kLocationCenterHT)
				startPoint = (chartRct.bottom + chartRct.top)/2;
			else
				startPoint = GetPlotCord(0.0, chartRct, m_pPlot->GetYRange(), m_pPlot->IsYOpposite(), false, -1);
			scale = (fabs(pfRange[1]-pfRange[0])>fMinVal)? (double)abs(chartRct.right - chartRct.left)/(pfRange[1]-pfRange[0]) : 0.0; // [FIX GH-F1]
			// Major Tick marks
			switch(m_nTickPosition)
			{
			case kTickPositionNone:
				goto NoMajorTick;
			case kTickPositionOuter:

				if(IsAxisLower())
				{
					tickPoint.y = startPoint - tickMarkLength;
				}
				else
				{
					tickPoint.y = startPoint;
				}
				break;
			case kTickPositionInner:

				if(IsAxisLower())
				{
					tickPoint.y = startPoint;
				}
				else
				{
					tickPoint.y = startPoint - tickMarkLength;
				}
				break;
			default:
				tickPoint.y = startPoint - tickMarkLength/2;
			}
			tickPoint.x = GetPlotCord(position, chartRct, pfRange, m_pPlot->IsXOpposite(), true, scale);
			MoveToEx(hDC, tickPoint.x, tickPoint.y, NULL );
			tickPoint.y += tickMarkLength;
			if(!LineToGuarded(hDC, tickPoint.x, tickPoint.y )) LineTo(hDC, tickPoint.x, tickPoint.y ) /* [DX-P6B-line] */;
		}
		else
		{
			// Major Tick marks
			//startPoint = (GetLocation()==kLocationLeft?chartRct.left:chartRct.right);
			if(GetLocation()==kLocationLeft)
				startPoint = chartRct.left - m_nAxisGap;
			else if(GetLocation()==kLocationRight)
				startPoint = chartRct.right + m_nAxisGap;
			else if(GetLocation()==kLocationCenterVL || GetLocation()==kLocationCenterVR)
				startPoint = (chartRct.left + chartRct.right)/2;
			else
				startPoint = GetPlotCord(0.0, chartRct, m_pPlot->GetXRange(), m_pPlot->IsXOpposite(), true, -1);
			
			scale = (fabs(pfRange[1]-pfRange[0])>fMinVal)? fabs(double(chartRct.bottom - chartRct.top))/(pfRange[1]-pfRange[0]) : 0.0; // [FIX GH-F1]
			tickPoint.y = GetPlotCord(position, chartRct, pfRange, m_pPlot->IsYOpposite(), false, scale);
			switch( m_nTickPosition )
			{
			case kTickPositionNone:
				goto NoMajorTick;
			case kTickPositionOuter:
				if(IsAxisLower())
				{
					tickPoint.x = startPoint;
				}
				else
				{
					tickPoint.x = startPoint - tickMarkLength;
				}
				break;
			case kTickPositionInner:
				if(IsAxisLower())
				{
					tickPoint.x = startPoint - tickMarkLength;
				}
				else
				{
					tickPoint.x = startPoint;
				}
				break;
			default:
				tickPoint.x = startPoint - tickMarkLength/2;
			}
			MoveToEx(hDC, tickPoint.x, tickPoint.y, NULL );
			tickPoint.x += tickMarkLength;
			if(!LineToGuarded( hDC, tickPoint.x, tickPoint.y )) LineTo( hDC, tickPoint.x, tickPoint.y ) /* [DX-P6B-line] */;
		}

	}
	
NoMajorTick:		
	SelectObject(hDC,hOldPen);
	DeleteObject(hPen);
}


void CAxisImpl::DrawMinorTicks(HDC hDC, const RECT &clientRect, const RECT &chartRect)
{
//	RECT chartRect = GetPlot()->GetLastPlotRect();

	if(!m_bShowMinorTicks)return;

	RECT chartRct = chartRect;
	if(m_bColorBar)
		chartRct = GetPseudoChartRect(chartRct);

	double position, range;
	
	HPEN		hPen,hOldPen;
	double		scale, interval,tickScale;
	int			i,j;
	long		startPoint;
	int			minorTickMarkLength;
	POINT		tickPoint;
	double		 *minorPos;
	
	COLORREF	minortickcolor;
	if(m_bSameColor)
	{
		minortickcolor = m_crAxisColor;
	}
	else
	{
		minortickcolor = m_crTickColor;
	}
	
	hPen = CreatePen( PS_SOLID, m_nMinorTickSize, minortickcolor );
	hOldPen = (HPEN)SelectObject(hDC,hPen);

	bool bX = IsXAxis() ;
	bool bFloat = (bX?m_pPlot->IsXFloatTicks():m_pPlot->IsYFloatTicks());

	double pfRange[2];
	if(bX) m_pPlot->GetXRange(pfRange);
	else m_pPlot->GetYRange(pfRange);
	double fTickMax = (bX?m_pPlot->GetXTickMax():m_pPlot->GetYTickMax());
	double fTickMin = (bX?m_pPlot->GetXTickMin():m_pPlot->GetYTickMin());
	int nTicks, nMinorTicks;
	if(bX)
	{
		nTicks = m_pPlot->GetXTickCount();
		nMinorTicks = m_pPlot->GetXMinorTickCount();
	}
	else
	{
		nTicks = m_pPlot->GetYTickCount();
		nMinorTicks = m_pPlot->GetYMinorTickCount();
	}
	
	if(!bFloat)
	{
		range = pfRange[1] - pfRange[0];
	}
	else
	{
		range =fTickMax - fTickMin;
	}
	// [FIX FT3] float-tick positions are ABSOLUTE DATA VALUES: map with pfRange, not [TickMin,TickMax] (G3 reverted, plan A)
	minorTickMarkLength = m_fMinorTickLength;

	interval = range/(nTicks+1);;
	tickScale = interval / nMinorTicks;

	int startIdx,endIdx;
	if(!bFloat)
	{
		startIdx = 0;
		endIdx = nTicks + 1;
	}
	else
	{
		if(fabs(fTickMin-pfRange[0])<fMinVal)
		{
			startIdx = 0;
		}
		else
		{
			startIdx = -1;
		}
		if(fabs(fTickMax-pfRange[1])<fMinVal)
		{
			endIdx = nTicks + 1;
		}
		else
		{
			endIdx = nTicks + 2;
		}
	}
	
	minorPos = new double[nMinorTicks+1];
	//then draw ticks and marks
	for( i = startIdx; i <= endIdx; ++i )
	{
		position = m_pPlot->GetMajorTickPosValue( bX?0:1, i );

		if(IsXAxis())
		{
			if(GetLocation()==kLocationBottom)
				startPoint = chartRct.bottom + m_nAxisGap;
			else if(GetLocation()==kLocationTop)
				startPoint = chartRct.top - m_nAxisGap;
			else if(GetLocation()==kLocationCenterHB || GetLocation()==kLocationCenterHT)
				startPoint = (chartRct.bottom + chartRct.top)/2;
			else
				startPoint = GetPlotCord(0.0, chartRct, m_pPlot->GetYRange(), m_pPlot->IsYOpposite(), false, -1);
			//startPoint = GetLocation() == kLocationBottom?chartRct.bottom:chartRct.top;
			scale = (fabs(pfRange[1]-pfRange[0])>fMinVal)? (double)abs(chartRct.right - chartRct.left)/(pfRange[1]-pfRange[0]) : 0.0; // [FIX GH-F1]
			
			// Minor tick marks
			//minorPos = new double[nMinorTicks+1];
			m_pPlot->GetMinorTickPosValue(bX?0:1, i, minorPos);
			
			for( j = 1; j < nMinorTicks; ++j )
			{
				if(minorPos[j] < pfRange[0] || minorPos[j] > pfRange[1])continue;
				tickPoint.x = GetPlotCord(minorPos[j], chartRct, pfRange, m_pPlot->IsXOpposite(), true, scale);
				switch( m_nMinorTickPosition )
				{
				case kTickPositionNone:
					goto NoMinorTick;
				case kTickPositionOuter:
					if(IsAxisLower())
					{
						tickPoint.y = startPoint - minorTickMarkLength;
					}
					else
					{
						tickPoint.y = startPoint;
					}
					break;
				case kTickPositionInner:
					if(IsAxisLower())
					{
						tickPoint.y = startPoint;
					}
					else
					{
						tickPoint.y = startPoint - minorTickMarkLength;
					}
					break;
				default:
					tickPoint.y = startPoint - minorTickMarkLength/2;
				}
				MoveToEx(hDC, tickPoint.x, tickPoint.y, NULL );
				tickPoint.y += minorTickMarkLength;
				if(!LineToGuarded(hDC, tickPoint.x, tickPoint.y )) LineTo(hDC, tickPoint.x, tickPoint.y ) /* [DX-P6B-line] */;
			}
			//delete []minorPos;
		}
		else
		{
			// Major Tick marks
			//startPoint = (GetLocation()==kLocationLeft?chartRct.left:chartRct.right);
			if(GetLocation()==kLocationLeft)
				startPoint = chartRct.left - m_nAxisGap;
			else if(GetLocation()==kLocationRight)
				startPoint = chartRct.right + m_nAxisGap;
			else if(GetLocation()==kLocationCenterVL || GetLocation()==kLocationCenterVR)
				startPoint = (chartRct.left + chartRct.right)/2;
			else
				startPoint = GetPlotCord(0.0, chartRct, m_pPlot->GetXRange(), m_pPlot->IsXOpposite(), true, -1);
			
			scale = (fabs(pfRange[1]-pfRange[0])>fMinVal)? fabs(double(chartRct.bottom - chartRct.top))/(pfRange[1]-pfRange[0]) : 0.0; // [FIX GH-F1]
			// Minor tick marks
			//minorPos = new double[nMinorTicks+1];
			m_pPlot->GetMinorTickPosValue(bX?0:1, i, minorPos);
			
			for( j = 1; j < nMinorTicks; ++j )
			{
				if(minorPos[j] < pfRange[0] || minorPos[j] > pfRange[1])continue;
				tickPoint.y = GetPlotCord(minorPos[j], chartRct, pfRange, m_pPlot->IsYOpposite(), false, scale);
				switch( m_nMinorTickPosition )
				{
				case kTickPositionNone:
					goto NoMinorTick;
				case kTickPositionOuter:
					if(IsAxisLower())
					{
						tickPoint.x = startPoint;
					}
					else
					{
						tickPoint.x = startPoint - minorTickMarkLength;
					}
					break;
				case kTickPositionInner:
					if(IsAxisLower())
					{
						tickPoint.x = startPoint - minorTickMarkLength;
					}
					else
					{
						tickPoint.x = startPoint;
					}
					break;
				default:
					tickPoint.x = startPoint - minorTickMarkLength/2;
				}
				MoveToEx(hDC, tickPoint.x, tickPoint.y, NULL );
				tickPoint.x += minorTickMarkLength;
				if(!LineToGuarded(hDC, tickPoint.x, tickPoint.y )) LineTo(hDC, tickPoint.x, tickPoint.y ) /* [DX-P6B-line] */;
			}
			//delete []minorPos;
		}
	}
	
NoMinorTick:
	delete []minorPos;
	SelectObject(hDC,hOldPen);
	DeleteObject(hPen);
}


void CAxisImpl::DrawTickLabels(HDC hDC, const RECT &clientRect, const RECT &chartRect)
{
//	RECT chartRect = GetPlot()->GetLastPlotRect();

	if(!m_bTickLabelShow)return;

	RECT chartRct = chartRect;
	if(m_bColorBar)
		chartRct = GetPseudoChartRect(chartRct);

	double position;
	
	HFONT		hFont,hOldFont;
	LOGFONT		logFont;
	RECT			textRect;
	unsigned int	textMode;
	int			i,sign;
	int			tickMarkLength;
	tstring		tickLabel;
	
	COLORREF	ticklabelcolor;
	if(m_bSameColor)
	{
		ticklabelcolor = m_crAxisColor;
	}
	else
	{
		ticklabelcolor = m_crTickLabelColor;
	}

	// the following functin is called in GetTitleRect
	// when no title, the following function do not execute, we cannot get a good ticklabelheight
	if(m_strTitle==_TEXT(""))
		GetRealTickLabelDimensionCache(hDC, chartRct);
	
	// now ready
	logFont = m_lfLabelFont;
	logFont.lfHeight = m_nRealTickLabelHeight;
	int x0,y0;
	
	if(m_bXLabelRotate)
	{
		if(m_nXLabelRotateMethod == kLabelRotateL)
		{
			logFont.lfEscapement = 900;
			logFont.lfOrientation = 900;
		}
		else
		{
			logFont.lfEscapement = 2700;
			logFont.lfOrientation = 2700;
		}
	}

	hFont = CreateFontIndirect( &logFont );
	hOldFont = (HFONT)SelectObject(hDC,hFont);

	bool bX = IsXAxis() ;
	bool bFloat = (bX?m_pPlot->IsXFloatTicks():m_pPlot->IsYFloatTicks());
	
	double pfRange[2];
	if(bX) m_pPlot->GetXRange(pfRange);
	else m_pPlot->GetYRange(pfRange);

	int nTicks, nMinorTicks;
	if(bX)
	{
		nTicks = m_pPlot->GetXTickCount();
		nMinorTicks = m_pPlot->GetXMinorTickCount();
	}
	else
	{
		nTicks = m_pPlot->GetYTickCount();
		nMinorTicks = m_pPlot->GetYMinorTickCount();
	}
	
	tickMarkLength = GetMaxTickLength();//m_fTickLength;
	
	// Setup of ranges, pens
	int nOldBkMode = SetBkMode(hDC, TRANSPARENT );
	COLORREF crOldColor = SetTextColor(hDC, ticklabelcolor );

	if(IsXAxis())
	{
		textMode = DT_NOCLIP | DT_CENTER ;
		if(GetLocation() == kLocationBottom || GetLocation() == kLocationCenterHB)
			textMode |= DT_TOP;
		else
			textMode |= DT_BOTTOM;
	}
	else
	{
		textMode = DT_NOCLIP | DT_VCENTER;
		//if(GetLocation() == kLocationRight || GetLocation() == kLocationCenterVR)
		//	textMode |= DT_LEFT;
		//else
		//	textMode |= DT_RIGHT;
		textMode |= DT_CENTER;
		// Don't calculate tickHeight here because it is calculated later
	}
	
	// For moving our labels and titles, we need to be away
	// from the longest tick mark

	// Do we add or subtract distance to move labels?
	if( GetLocation() == kLocationBottom || GetLocation() == kLocationRight
		|| m_nLocation == kLocationCenterHB || m_nLocation == kLocationCenterVR)
		sign = -1;
	else sign = 1;
	if( GetLocation() == kLocationHZero || GetLocation() == kLocationVZero )
	{
		if(GetLocation() == kLocationHZero)
		{
			if(IsAxisLower())sign = -1;
			else sign = 1;
		}
		else
		{
			if(IsAxisLower())sign = 1;
			else sign = -1;
		}
	}

	//????????????????????
	RECT maxRect={0, 0, 0, 0};
	if(bX && m_bXLabelRotate)
	{
		position = m_pPlot->GetMajorTickPosValue( bX?0:1, 0 );		
		tickLabel = GetMajorTickLabel( 0 );
		maxRect = GetLabelRect(0, tickLabel, hDC, clientRect, chartRct, logFont, bX, bFloat, pfRange, sign, position, tickMarkLength);
		for(i=0; i<=nTicks+1; ++i)
		{
			position = m_pPlot->GetMajorTickPosValue( bX?0:1, i );		
			tickLabel = GetMajorTickLabel( i );
			textRect = GetLabelRect(i, tickLabel, hDC, clientRect, chartRct, logFont, bX, bFloat, pfRange, sign, position, tickMarkLength);
			if(textRect.bottom>maxRect.bottom)maxRect.bottom=textRect.bottom;
			if(textRect.top<maxRect.top)maxRect.top=textRect.top;
		}
	}
	
	//then draw ticks and marks
	for( i = 0; i <= nTicks+1; ++i )
	{
		if(m_bTickLabelSEOnly)
		{
			if( (i != 0) && (i != nTicks+1))continue;
		}
		
		position = m_pPlot->GetMajorTickPosValue( bX?0:1, i );

		// Hide this label
		if(CheckLabelHiden(position))continue;

		tickLabel = GetMajorTickLabel( i );

		textRect = GetLabelRect(i, tickLabel, hDC, clientRect, chartRct, logFont, bX, bFloat, pfRange, sign, position, tickMarkLength);

		if(m_bTickLabelWithdraw)
		{
			if(bX)
			{
				if( (!m_pPlot->IsXOpposite() && i==0) || (m_pPlot->IsXOpposite() && i==nTicks+1) )
				{
					OffsetRect(&textRect, Width(textRect)/2.0+m_nTickLabelWithdrawLength, 0);
				}
				if( (!m_pPlot->IsXOpposite() && i==nTicks+1) || (m_pPlot->IsXOpposite() && i==0) )
				{
					OffsetRect(&textRect, -Width(textRect)/2.0-m_nTickLabelWithdrawLength, 0);
				}
			}
			else
			{
				if( (!m_pPlot->IsYOpposite() && i==0) || (m_pPlot->IsYOpposite() && i==nTicks+1) )
				{
					OffsetRect(&textRect, 0, -Height(textRect)/2.0-m_nTickLabelWithdrawLength);
				}
				if( (!m_pPlot->IsYOpposite() && i==nTicks+1) || (m_pPlot->IsYOpposite() && i==0) )
				{
					OffsetRect(&textRect, 0, Height(textRect)/2.0+m_nTickLabelWithdrawLength);
				}
			}
		}

		x0 = textRect.left;
		y0 = textRect.top;
		if(m_bXLabelRotate)
		{
			if(m_nXLabelRotateMethod == kLabelRotateL)
			{
				x0 = textRect.left;
				y0 = maxRect.bottom;//????
			}
			else
			{
				x0 = textRect.right;
				y0 = textRect.top;
			}
		}

		//Set Manual Label Color
		if(m_bManualLabelColor && i<(int)m_vcrManualLabelColors.size())
		{
			SetTextColor(hDC, m_vcrManualLabelColors[i]);
		}
		//DrawText(hDC, tickLabel.c_str(), (int)tickLabel.length(), (LPRECT)&textRect, textMode );
		if(bX && m_bXLabelRotate)
		{
			if(!TextOutGuarded(hDC, x0, y0, tickLabel.c_str(), (int)tickLabel.length())) TextOut(hDC, x0, y0, tickLabel.c_str(), (int)tickLabel.length()) /* [DX-P6A-text] */;
		}
		else
		{
			RECT rect;
			rect.left = rect.right = x0;
			rect.bottom = rect.top = y0;
			if(!DrawTextGuarded(hDC, tickLabel.c_str(), (int)tickLabel.length(), &rect, DT_CALCRECT)) DrawText(hDC, tickLabel.c_str(), (int)tickLabel.length(), &rect, DT_CALCRECT) /* [DX-P6A-text] */;
			if(!DrawTextGuarded(hDC, tickLabel.c_str(), (int)tickLabel.length(), &rect, DT_CENTER)) DrawText(hDC, tickLabel.c_str(), (int)tickLabel.length(), &rect, DT_CENTER) /* [DX-P6A-text] */;
		}
		//Reset Label Color
		if(m_bManualLabelColor && i<(int)m_vcrManualLabelColors.size())
		{
			SetTextColor(hDC, ticklabelcolor);
		}
	}
	
	SetBkMode(hDC, nOldBkMode);
	SetTextColor(hDC, crOldColor);
	SelectObject( hDC, hOldFont);
	DeleteObject( hFont );
}


void	CAxisImpl::DrawColorBar(HDC hDC, const RECT &clientRect, const RECT &chartRect)
{
	if(!m_bColorBar)return;

	// [FIX R3] removed function-local static cache (re-entrancy hazard); compute directly.
	RECT barRect = GetBarRect(hDC, clientRect, chartRect);
	if(IsXAxis())
	{
		//barRect = GetBarRect(hDC, clientRect, chartRect);
		if(!m_bColorBarUserDrawing || m_fcnUserBarDraw==0)
		{
			GradientRect(hDC, barRect, kGradientL2R, m_crBarColor1, m_crBarColor2);
		}
		else
		{
			(*m_fcnUserBarDraw)(hDC, barRect, true, m_pUserBarDrawData);
		}
	}
	else
	{
		//barRect = GetBarRect(hDC, clientRect, chartRect);
		if(!m_bColorBarUserDrawing || m_fcnUserBarDraw==0)
		{
			GradientRect(hDC, barRect, kGradientT2B, m_crBarColor2, m_crBarColor1);
		}
		else
		{
			(*m_fcnUserBarDraw)(hDC, barRect, false, m_pUserBarDrawData);
		}
	}
}


void	CAxisImpl::DrawArrow(HDC hDC, POINT point, bool bHor, HPEN hPen, HBRUSH hBrush, bool bEnd)
{
	POINT	pPt[4];
	HRGN	hRgn;

	int		r = m_nArrowRatio;
	if(!bHor)
	{
		pPt[0].x = point.x;
		pPt[0].y = point.y;

		pPt[1].x = point.x - m_nArrowSize;
		if(!m_bArrowReverse)
			pPt[1].y = point.y + r*m_nArrowSize;
		else
			pPt[1].y = point.y - r*m_nArrowSize;
		
		pPt[2].x = point.x;
		if(m_bArrowFlatBottom)
		{
			if(!m_bArrowReverse)
				pPt[2].y = point.y + r*m_nArrowSize;
			else
				pPt[2].y = point.y - r*m_nArrowSize; 
		}
		else
		{
			if(!m_bArrowReverse)
				pPt[2].y = point.y + (r-1)*m_nArrowSize;
			else
				pPt[2].y = point.y - (r-1)*m_nArrowSize;
		}
		
		pPt[3].x = point.x + m_nArrowSize;
		if(!m_bArrowReverse)
			pPt[3].y = point.y + r*m_nArrowSize;
		else
			pPt[3].y = point.y - r*m_nArrowSize;
	}
	else
	{
		pPt[0].x = point.x;
		pPt[0].y = point.y;
		
		if(!m_bArrowReverse)
			pPt[1].x = point.x - r*m_nArrowSize;
		else
			pPt[1].x = point.x + r*m_nArrowSize;
		pPt[1].y = point.y - m_nArrowSize;
		
		if(m_bArrowFlatBottom)
		{
			if(!m_bArrowReverse)
				pPt[2].x = point.x - r*m_nArrowSize;
			else
				pPt[2].x = point.x + r*m_nArrowSize;
		}
		else
		{
			if(!m_bArrowReverse)
				pPt[2].x = point.x - (r-1)*m_nArrowSize;
			else
				pPt[2].x = point.x + (r-1)*m_nArrowSize;
		}
		pPt[2].y = point.y;
		
		if(!m_bArrowReverse)
			pPt[3].x = point.x - r*m_nArrowSize;
		else
			pPt[3].x = point.x + r*m_nArrowSize;
		pPt[3].y = point.y + m_nArrowSize;
	}
	hRgn = CreatePolygonRgn(pPt, 4, ALTERNATE);
	if(!FillPolygonBrush(hDC, hRgn, hBrush))	/* [DX-P5A-arrowcall] */
	{
		if(!FillPolygonSolid(hDC, pPt, 4, hBrush))	/* [DX-FULLSWAP-P4J-arrowcall] */
			FillRgn(hDC, hRgn, hBrush);
	}
	DeleteObject(hRgn);
}


void	CAxisImpl::DrawSNPower(HDC hDC, const RECT &clientRect, const RECT &chartRect)
{
	if(!m_bSciNotation || GetPowerMag()==0 || !m_bTickLabelShow)return;

	RECT		snRect, saRect, spRect;
	
	SIZE sizeSA = GetSizeAntilog(hDC);
	SIZE sizeSP = GetSizePower(hDC);

	snRect = GetSNRect(hDC, clientRect, chartRect);
	
	saRect = snRect;
	saRect.right -= sizeSP.cx;

	spRect = snRect;
	spRect.left += sizeSA.cx;
	spRect.bottom = spRect.top + sizeSP.cy;

	LOGFONT			logFont = m_lfLabelFont;
	//logFont.lfItalic = 1;
	logFont.lfWeight = FW_BOLD;
	logFont.lfHeight = m_nRealTickLabelHeight;


	int nOldBkMode = SetBkMode(hDC, TRANSPARENT );
	COLORREF cr = m_crTickLabelColor;
	COLORREF crOldColor = SetTextColor(hDC, RGB(GetRValue(cr), 255-GetGValue(cr), 255-GetBValue(cr) ));
	
	int textMode;
	if(IsXAxis())
	{
		textMode = DT_NOCLIP | DT_CENTER ;
		if(GetLocation() == kLocationBottom || GetLocation() == kLocationCenterHB)
			textMode |= DT_TOP;
		else
			textMode |= DT_BOTTOM;
	}
	else
	{
		textMode = DT_NOCLIP | DT_VCENTER | DT_SINGLELINE;
		if(GetLocation() == kLocationRight || GetLocation() == kLocationCenterVR)
			textMode |= DT_LEFT;
		else
			textMode |= DT_RIGHT;
		// Don't calculate tickHeight here because it is calculated later
	}

	HFONT hFont, hOldFont;
	hFont = CreateFontIndirect( &logFont );
	hOldFont = (HFONT)SelectObject(hDC,hFont);

	tstring strSA = _T("x10");
	if(!DrawTextGuarded(hDC, strSA.c_str(), (int)strSA.length(), (LPRECT)&saRect, textMode )) DrawText(hDC, strSA.c_str(), (int)strSA.length(), (LPRECT)&saRect, textMode ) /* [DX-P6A-text] */;

	SelectObject(hDC, hOldFont); // [FIX GH-H1] deselect font A before deleting (was still selected -> GDI violation)
	DeleteObject(hFont);
	logFont.lfHeight = long(logFont.lfHeight*m_fSnFontRatio);
	hFont = CreateFontIndirect( &logFont );
	SelectObject(hDC, hFont);

	tostringstream tostr;
	tstring strSP;
	tostr<<GetPowerMag();
	strSP = tostr.str();
	if(!DrawTextGuarded(hDC, strSP.c_str(), (int)strSP.length(), (LPRECT)&spRect, textMode )) DrawText(hDC, strSP.c_str(), (int)strSP.length(), (LPRECT)&spRect, textMode ) /* [DX-P6A-text] */;

	SelectObject(hDC, hOldFont);
	DeleteObject(hFont);

	
	SetBkMode(hDC, nOldBkMode );
	SetTextColor(hDC, crOldColor );

	//FrameRect(hDC, &saRect, (HBRUSH)GetStockObject(BLACK_BRUSH));
	//FrameRect(hDC, &spRect, (HBRUSH)GetStockObject(BLACK_BRUSH));
}

void	CAxisImpl::EraseAxis(HDC hDC, COLORREF cr, const RECT &clientRect, const RECT &chartRect )
{
	RECT rect = GetPlotRectWithoutBarQuick(hDC, clientRect, chartRect);

	//HBRUSH hBrush = CreateSolidBrush(cr);
	//FillRect(hDC, &rect, hBrush);
	//DeleteObject(hBrush);
	if(m_pPlot)m_pPlot->DrawBkgndInRectRgn(hDC, rect);
}

// Returns the rectangle, in the current coordinate space,
// that the axis will take up. Used to adjust the size
// of the main chart when an axis is near.

SIZE	CAxisImpl::GetMinDisplaySize( HDC hDC )
{
	SIZE		minSize={0,0};
	int			i;

	// We have to calculate the height (or width) of the tick marks,
	// the fonts (titles, if any) and the labels
	//if( m_strTitle != "" )
	if( m_bShowTitle && m_strTitle != _TEXT("") )//  && m_nTitlePosition==0)
	{
		MyGetTextExtentPoint(hDC, &m_lfTitleFont, m_strTitle, 0, &minSize);

		// for y and title not verticle
		if(!IsXAxis() && !m_bYTitleVertical)
			swap(minSize.cx, minSize.cy);

		// add gap of title and labels
		minSize.cy += m_nTitleGap;
	}
	
	bool bX = IsXAxis();
	int	nTicks = (bX?m_pPlot->GetXTickCount():m_pPlot->GetYTickCount());

	if(m_bTickLabelShow)
	{
		RECT chartRect = GetPlot()->GetLastPlotRect();
		LOGFONT logFont = m_lfLabelFont;
		if(Width(chartRect)>0 && Height(chartRect)>0)
		{
			tstring tickLabel;
			SIZE labelExtent;
			bool keepGoing = true;
			while( keepGoing == true )
			{
				int nMaxLabelWidth=0;
				int nLabelHeight=0;
				for(i=0; i<nTicks+2; ++i)
				{
					tickLabel=GetMajorTickLabel(i);
					//GetTextExtentPoint(hDC, tickLabel.c_str(),tickLabel.length(),&labelExtent );
					MyGetTextExtentPoint(hDC, &logFont, tickLabel, 0, &labelExtent );
					if(labelExtent.cx>nMaxLabelWidth)nMaxLabelWidth=labelExtent.cx;
				}
				nLabelHeight = labelExtent.cy;
				if(bX)
				{
					if(!m_bXLabelRotate)
					{
						if( nMaxLabelWidth > (m_bTwoStoreyX?2:1)*abs(chartRect.right - chartRect.left) / (nTicks<0?(nTicks+2):(nTicks+1)) && logFont.lfHeight > 4 )
							logFont.lfHeight--;
						else
							keepGoing = false;
					}
					else
					{
						if( nLabelHeight > abs(chartRect.right - chartRect.left) / (nTicks<0?(nTicks+2):(nTicks+1)) && logFont.lfHeight > 4 )
							logFont.lfHeight--;
						else
							keepGoing = false;
					}
				}
				else
				{
					if( labelExtent.cy > abs(chartRect.bottom - chartRect.top) / (nTicks<0?(nTicks+2):(nTicks+1)) && logFont.lfHeight > 4  )
						logFont.lfHeight--;
					else
						keepGoing = false;
				}
			}
		}
		
		//the aboves is adding

		SIZE		temp={0,0}, temp2={0,0};
		tstring strLabel;
		for( i = 0; i <= nTicks+1; ++i )
		{
			strLabel = GetMajorTickLabel(i);
			//MyGetTextExtentPoint(hDC, &m_lfLabelFont, strLabel, 0,&temp);
			MyGetTextExtentPoint(hDC, &logFont, strLabel, 0,&temp);

			if(bX && m_bXLabelRotate)
			{
				swap(temp.cx, temp.cy);
				temp.cy += m_nXLabelRotateModification;
			}
			
			if( temp.cx > temp2.cx ) temp2.cx = temp.cx;
			if( temp.cy > temp2.cy ) temp2.cy = temp.cy;
		}
		// Two Storey
		if(bX && IsTwoStoreyX())temp2.cy*=2;

		// Some approximate spacings
		if(!bX)
		{ minSize.cy += temp2.cx + m_nMarginVertical; minSize.cx += temp2.cy + m_nMarginVertical; }
		else
		{ minSize.cx += temp2.cx + m_nMarginHorizontal; minSize.cy += temp2.cy + m_nMarginHorizontal; }

		if(m_bSciNotation && GetPowerMag()!=0)
		{
			if(!bX)
			{
				SIZE sizeSN = GetSizeSN(hDC);
				minSize.cy += sizeSN.cx;
			}
		}
	}

	if(m_bColorBar)
	{
		minSize.cy += m_nColorBarWidth;
	}
	
	// Finally the tick marks
	//minSize.cy += max(m_fMinorTickLength, m_fTickLength)/2;//Infact, this line should be changed with the tick position
	minSize.cy += GetMaxTickLength();
	minSize.cy += m_nLabelGap;

	// If we're left or right, switch x and y
//	if( m_nLocation == kLocationLeft || m_nLocation == kLocationRight
//		|| m_nLocation == kLocationCenterVL || m_nLocation == kLocationCenterVR)
	if(!bX)
	{
		swap(minSize.cy,minSize.cx);
	}
	return minSize;
}

// These are always returned axis-specific
// so for bottom  = left, right,
// for right = bottom pad, top pad
// for top = left, right
// for left = bottom, top

// This function looks at the first and last tick mark of
// an axis to see how much it extends over the edge of the
// chart. It assumes that the first and last tick marks
// go on the end of the axis. This may change in the future.

SIZE	CAxisImpl::GetPaddingSize( HDC hDC, const RECT &chartRect )
{
	SIZE		temp1={0,0}, temp2={0,0};
	if(m_bTickLabelWithdraw)return temp2;

	int			i;
//	TEXTMETRIC	tm;
	bool bX = IsXAxis();
	int	nTicks = (bX?m_pPlot->GetXTickCount():m_pPlot->GetYTickCount());

	if( nTicks > 0 )
	{
//		GetTextMetrics(hDC,&tm);
		tstring strLabel;
		// Get info for first and last tick marks
		for( i = 0; i <= nTicks+1; i+= nTicks+1 )
		{
			strLabel = GetMajorTickLabel(i);
			//GetTextExtentPoint(hDC,strLabel.c_str(),strLabel.length(),&temp1);
			MyGetTextExtentPoint(hDC, &m_lfLabelFont, strLabel, 0,&temp1);
			if(IsXAxis())
			{
				if( i == 0 ) temp2.cx = (m_bXLabelRotate?temp1.cy:temp1.cx) / 2; else temp2.cy = (m_bXLabelRotate?temp1.cy:temp1.cx) / 2;
			}
			else
			{
				if( i == 0 ) temp2.cx = temp1.cy / 2; else temp2.cy = temp1.cy / 2;
			}
		}
	}

	if(m_bSciNotation && GetPowerMag() != 0 && m_bTickLabelShow)
	{
		SIZE sizeSA = GetSizeAntilog(hDC);
		SIZE sizeSP = GetSizePower(hDC);
		if(IsXAxis())
		{
			temp2.cy += (sizeSA.cx + sizeSP.cx);
		}
//		else
//		{
//			temp2.cy += sizeSA.cy;
//		}
	}

	return temp2;
}

SIZE	CAxisImpl::GetPaddingSize( HDC hDC )
{
	return GetPaddingSize( hDC, GetPlot()->GetLastPlotRect());
}

SIZE	CAxisImpl::GetPaddingSizeForFloatTicks( HDC hDC, const RECT &chartRect )
{
	//RECT chartRect = GetPlot()->GetLastPlotRect();
	//first time
	if(m_bTickLabelWithdraw)
	{
		SIZE zs = {0, 0};
		return zs;
	}

	RECT chtRect = chartRect;

	if(Width(chtRect)==0 || Height(chtRect)==0)
		chtRect = GetPlot()->GetLastClientRect();

	bool bX = IsXAxis() ;
	bool bFloat = (bX?m_pPlot->IsXFloatTicks():m_pPlot->IsYFloatTicks());
	
	double pfRange[2];
	if(bX) m_pPlot->GetXRange(pfRange);
	else m_pPlot->GetYRange(pfRange);
	double fTickMax = (bX?m_pPlot->GetXTickMax():m_pPlot->GetYTickMax());
	double fTickMin = (bX?m_pPlot->GetXTickMin():m_pPlot->GetYTickMin());

	SIZE paddingSize = GetPaddingSize(hDC, chtRect);
	if(!bFloat)return paddingSize;

	double scale;
	double leftLow, leftHigh;

	if(bX)
	{
		scale = (fabs(pfRange[1]-pfRange[0])>fMinVal)? (double)abs(chtRect.right - chtRect.left)/(pfRange[1]-pfRange[0]) : 0.0; // [FIX GH-F1]
	}
	else
	{
		scale = (fabs(pfRange[1]-pfRange[0])>fMinVal)? (double)abs(chtRect.bottom - chtRect.top)/(pfRange[1]-pfRange[0]) : 0.0; // [FIX GH-F1]
	}

	leftLow = (fTickMin - pfRange[0])*scale;
	leftHigh = (pfRange[1] - fTickMax)*scale;
	
	if(paddingSize.cx < leftLow)
		paddingSize.cx = 0;
	else
		paddingSize.cx -= (long)leftLow;
	
	if(paddingSize.cy < leftHigh)
		paddingSize.cy = 0;
	else
		paddingSize.cy -= (long)leftHigh;

	return paddingSize;
}


SIZE	CAxisImpl::GetSize( HDC hDC )
{
	bool bX = IsXAxis() ;
	bool bFloat = (bX?m_pPlot->IsXFloatTicks():m_pPlot->IsYFloatTicks());
	
	double pfRange[2];
	if(bX) m_pPlot->GetXRange(pfRange);
	else m_pPlot->GetYRange(pfRange);
	double fTickMax = (bX?m_pPlot->GetXTickMax():m_pPlot->GetYTickMax());
	double fTickMin = (bX?m_pPlot->GetXTickMin():m_pPlot->GetYTickMin());

	SIZE theSize;
	SIZE axisDims, paddingDims;
	axisDims = GetMinDisplaySize( hDC );
	if(!bFloat)
		paddingDims = GetPaddingSize( hDC, m_pPlot->GetLastPlotRect());
	else
		paddingDims = GetPaddingSizeForFloatTicks(hDC, m_pPlot->GetLastPlotRect());

	if(bX)
	{
		theSize.cx = axisDims.cx + paddingDims.cx + paddingDims.cy;
		theSize.cy = axisDims.cy;
	}
	else
	{
		theSize.cx = axisDims.cx;
		theSize.cy = axisDims.cy + paddingDims.cx + paddingDims.cy;
	}

	return theSize;
}


bool		CAxisImpl::CheckLabelHiden(double val)
{
	for(int i=0; i<(int)m_vRanges4LabelHiden.size(); ++i)
	{
		if((val - m_vRanges4LabelHiden[i].val[0])*(m_vRanges4LabelHiden[i].val[1] - val)>=0)
		{
			return true;
		}
	}
	return false;
}

void		CAxisImpl::ApplyMapAlternated()
{
	if(!m_bMapAlternateMode)return;
	if(!m_bManualLabel)return;
	double gap;
	bool bX = IsXAxis();
	if(bX)
	{
		if(!GetPlot()->IsXFloatTicks())return;
		if(!GetPlot()->IsXGapDetermined())return;
		gap = GetPlot()->GetXTickGap();
	}
	else
	{
		if(!GetPlot()->IsYFloatTicks())return;
		if(!GetPlot()->IsYGapDetermined())return;
		gap = GetPlot()->GetYTickGap();
	}
	if(gap<=0)return;
	
	m_vstrAlternateLabels.clear();

	int i, n;
	double tickVal;
	tstring tickLabel;
	int tickCnt;
	tickCnt = bX?m_pPlot->GetXTickCount():m_pPlot->GetYTickCount();
	for(i=0; i<=tickCnt+1; ++i)
	{
		tickVal = m_pPlot->GetMajorTickPosValue(bX?0:1, i);
		n = (tickVal - m_fMapAlternateStartVal)/gap;
		tickLabel = GetAlternateMap(n);

		m_vstrAlternateLabels.push_back(tickLabel);
	}
}

// Gets the label string for the requested tick mark.
// Useful in future if want to add user-specified
// tick labels.

tstring		CAxisImpl::GetMajorTickLabel( int whichTick )
{
	bool bX = IsXAxis() ;
	bool bLog = (bX?m_pPlot->IsXLogarithm():m_pPlot->IsYLogarithm());

	if(whichTick == 0 && m_bReplaceFirstLabel)
	{
		return m_strAlternateFirstLabel;
	}
	int nTicks = bX?m_pPlot->GetXTickCount():m_pPlot->GetYTickCount();
	if(whichTick == nTicks+1 && m_bReplaceLastLabel )
	{
		return m_strAlternateLastLabel;
	}

	tstring			tickLabel;
	
	if(!m_bManualLabel)
	{
		double			value = m_pPlot->GetMajorTickPosValue( bX?0:1, whichTick ); // [FIX CM4] switch to DATA units
		// [FIX CM4] ScaleFactor / MinusTicks / time are LINEAR transforms of
		// the displayed data value. On a log axis they used to act on log10
		// units and were then exponentiated, turning 2*x into x^2 and -x
		// into 1/x. Convert first so both coordinate modes agree.
		if(bLog)value = pow(10.0, value);
		// ????任
		value = m_fScaleFactorA * value + m_fScaleFactorB;

		if(m_bMinusTicks)value*=-1.0;
		if(m_bSciNotation)
		{
			// [FIX CM4] Now a plain /10^mag on the label value in BOTH
			// modes; the old log-space subtraction only worked because
			// the antilog used to happen after the transform.
			value /= pow(10.0, GetPowerMag());
		}

		TCHAR tstr[64];
		if(!m_bTime || bLog) // [FIX CM4] time formatting is undefined on a log axis
		{
			
			if(!bLog)
			{
#if defined(_MSC_VER) && (_MSC_VER>=1300)
				_stprintf_s(tstr, 64, m_strLabelFormat.c_str(), value);
#else
				_stprintf(tstr, m_strLabelFormat.c_str(), value);
#endif
			}
			else
			{
#if defined(_MSC_VER) && (_MSC_VER>=1300)
				_stprintf_s(tstr, 64, m_strLabelFormat.c_str(), value); // [FIX CM4] already antilogged
#else
				_stprintf(tstr, m_strLabelFormat.c_str(), value); // [FIX CM4] already antilogged
#endif
			}
			tickLabel = tstr;
		}
		else
		{
			if(!m_bMixTime)
			{
				//for safety
				if(value<0.0)value=0.0;
				MyTime2Str((time_t)value, tickLabel, m_strTimeFormat);
			}
			else
			{
				int v1 = (int)floor(value);
				double v2 = value-v1;
				MyTime2Str(m_timeBase+v1, tickLabel, m_strTimeFormat);

				if(v2>DBL_EPSILON || !m_bOmitZeroDecimalTime)
				{
#if defined(_MSC_VER) && (_MSC_VER>=1300)
					_stprintf_s(tstr, 64, m_strDecimalTimeFormat.c_str(), v2);
#else
					_stprintf(tstr, m_strDecimalTimeFormat.c_str(), v2);
#endif
					tstring str = tstr;
					trimright(str, _TEXT("0"));
					tickLabel += str;
				}
				
			}
		}
	}
	else
	{
		if( whichTick < (int)m_vstrAlternateLabels.size() )
			tickLabel = m_vstrAlternateLabels[whichTick];
		else
			tickLabel = _TEXT("");
	}

	// add the label suffix
	if(tickLabel != _TEXT("") && m_strLabelPrefix != _TEXT(""))
		tickLabel = m_strLabelPrefix + tickLabel;
	if(tickLabel != _TEXT("") && m_strLabelSuffix != _TEXT(""))
		tickLabel += m_strLabelSuffix;

	if(bX && m_bTickLabelSEOnly && m_bTickLabelWithdraw)
	{
		if( (!m_pPlot->IsXOpposite() && whichTick==0) || (m_pPlot->IsXOpposite() && whichTick==m_pPlot->GetXTickCount()+1) )
		{
			tickLabel = __TEXT("[")+tickLabel;
		}
		if( (!m_pPlot->IsXOpposite() && whichTick==m_pPlot->GetXTickCount()+1) || (m_pPlot->IsXOpposite() && whichTick==0) )
		{
			tickLabel = tickLabel+__TEXT("]");
		}
	}

	return tickLabel;
}


SIZE		CAxisImpl::GetSizeAntilog(HDC hDC)
{
	LOGFONT			logFont = m_lfLabelFont;
	//logFont.lfItalic = 1;
	logFont.lfWeight = FW_BOLD;
	logFont.lfHeight = m_nRealTickLabelHeight;

	tstring			strAntilog;
	SIZE			sizeAntilog={0,0};

	strAntilog = _TEXT("x10");
	MyGetTextExtentPoint(hDC, &logFont, strAntilog, 0, &sizeAntilog );

	return sizeAntilog;
}


SIZE		CAxisImpl::GetSizePower(HDC hDC)
{
	LOGFONT			logFont = m_lfLabelFont;
	//logFont.lfItalic = 1;
	logFont.lfWeight = FW_BOLD;
	logFont.lfHeight = m_nRealTickLabelHeight;
	
	
	tostringstream	tostr;
	tstring			strPower;
	SIZE			sizePower={0,0};
	
	tostr<<GetPowerMag();
	strPower = tostr.str();
	logFont.lfHeight = long(logFont.lfHeight*m_fSnFontRatio);
	MyGetTextExtentPoint(hDC, &logFont, strPower, 0, &sizePower );
	
	return sizePower;
}


SIZE		CAxisImpl::GetSizeSN(HDC hDC)
{
	SIZE		snSize;
	
	SIZE sizeSA = GetSizeAntilog(hDC);
	SIZE sizeSP = GetSizePower(hDC);
	
	snSize.cx = sizeSA.cx + sizeSP.cx;
	snSize.cy = sizeSA.cy;

	return snSize;
}


RECT		CAxisImpl::GetSNRect(HDC hDC, const RECT &clientRect, const RECT &chartRect)
{
//	RECT clientRect = GetPlot()->GetLastClientRect();
//	RECT chartRect = GetPlot()->GetLastPlotRect();

	bool bX = IsXAxis();
	bool bFloat = (bX?m_pPlot->IsXFloatTicks():m_pPlot->IsYFloatTicks());
	int sign;
	if( GetLocation() == kLocationBottom || GetLocation() == kLocationRight
		|| m_nLocation == kLocationCenterHB || m_nLocation == kLocationCenterVR)
		sign = -1;
	else
		sign = 1;
	long		startPoint;
	POINT		tickPoint;

	float			tickMarkLength = GetMaxTickLength();

	SIZE		paddingSize;
	if(!bFloat)
		paddingSize = GetPaddingSize( hDC, chartRect );
	else
		paddingSize = GetPaddingSizeForFloatTicks(hDC, chartRect);

	RECT		snRect;
	SIZE		snSize;

	snSize = GetSizeSN(hDC);

	if(IsXAxis())
	{
		if(GetLocation() == kLocationBottom)
			startPoint = chartRect.bottom + m_nAxisGap;
		else if(GetLocation() == kLocationTop)
			startPoint = chartRect.top - m_nAxisGap;
		else
			startPoint = (chartRect.bottom + chartRect.top)/2;
		
		tickPoint.y = startPoint - sign*(tickMarkLength + m_nLabelGap);

		snRect.right = chartRect.right + paddingSize.cy;
		snRect.left = snRect.right - snSize.cx;

		if(GetLocation() == kLocationBottom || GetLocation() == kLocationCenterHB)
		{
			snRect.top = tickPoint.y;
			if(m_bColorBar)snRect.top += m_nColorBarWidth;
			snRect.bottom = snRect.top + snSize.cy;
			
		}
		else if(GetLocation() == kLocationTop || GetLocation() == kLocationCenterHT)
		{
			snRect.bottom = tickPoint.y;
			if(m_bColorBar)snRect.bottom -= m_nColorBarWidth;
			snRect.top = snRect.bottom - snSize.cy;
		}
	}
	else
	{
		if(GetLocation() == kLocationLeft)
			startPoint = chartRect.left - m_nAxisGap;
		else if(GetLocation() == kLocationRight)
			startPoint = chartRect.right + m_nAxisGap;
		else
			startPoint = (chartRect.left + chartRect.right)/2;
		
		//tickPoint.x = startPoint - sign*tickMarkLength/2;
		tickPoint.x = startPoint - sign*(tickMarkLength + m_nLabelGap);

		snRect.top = chartRect.top - paddingSize.cy;
		snRect.bottom = snRect.top + snSize.cy;
		
		if(GetLocation() == kLocationLeft || GetLocation() == kLocationCenterVL)
		{
			snRect.right = tickPoint.x;
			if(m_bColorBar)snRect.right -= m_nColorBarWidth;
			snRect.left = snRect.right - snSize.cx;
			if(snRect.left < clientRect.left)
				OffsetRect(&snRect, clientRect.left-snRect.left, 0);
		}
		else
		{
			snRect.left = tickPoint.x;
			SIZE tickLabelSize = GetRealTickLabelDimensionCache(hDC, chartRect);
			snRect.left += tickLabelSize.cx;
			if(m_bColorBar)snRect.left += m_nColorBarWidth;

			snRect.right = snRect.left + snSize.cx;
			if(snRect.right > clientRect.right)
				OffsetRect(&snRect, clientRect.right-snRect.right, 0);
		}
	}
	return snRect;
}


int		CAxisImpl::GetPowerMag()
{
	bool bX = IsXAxis();
	double pfRange[2];
	if(bX) m_pPlot->GetXRange(pfRange);
	else m_pPlot->GetYRange(pfRange);
	return GetMagnitude((pfRange[1]-pfRange[0])/9.0);
}

bool	CAxisImpl::IsAxisLower()
{
	RECT chartRect = m_pPlot->GetLastPlotRect();
	long Cord;
	if(m_nLocation == kLocationVZero)
	{
		Cord = GetPlotCord(0.0, chartRect, m_pPlot->GetXRange(), m_pPlot->IsXOpposite(), true, -1.0);
		if(fabs((double)Cord-chartRect.left)>fabs(chartRect.right-(double)Cord))
		{
			return true;
		}
		else
		{
			return false;
		}
	}
	else if(m_nLocation == kLocationHZero)
	{
		Cord = GetPlotCord(0.0, chartRect, m_pPlot->GetYRange(), m_pPlot->IsYOpposite(), false, -1.0);
		if(fabs((double)Cord-chartRect.bottom)>fabs(chartRect.top-(double)Cord))
		{
			return true;
		}
		else
		{
			return false;
		}
	}
	else if(m_nLocation == kLocationLeft || m_nLocation == kLocationCenterVL || m_nLocation == kLocationBottom || m_nLocation == kLocationCenterHB)
	{
		return true;
	}
	else
	{
		return false;
	}
}

