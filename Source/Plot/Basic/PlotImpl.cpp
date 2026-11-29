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

#include "PlotImpl.h"
#include "Global.h"
#include "MyMemDC.h"
#include "MyString.h"
#include "../Resources/PlotResources.h"

#include "XYPlotImpl.h"
#include "../Extended/ContourLinePlot/ContourLinePlotImpl.h"
#include "../Extended/CloudPlot/CloudPlotImpl.h"
#include "../Extended/ContourPlot/ContourPlotImpl.h"
#include "../Extended/HeatPlot/HeatPlotImpl.h"
#include "../Extended/FixAxisPlot/FixAxisPlotImpl.h"
#include "../Extended/PiePlot/PiePlotImpl.h"
#include "../Extended/PiePlot/RingPlotImpl.h"
#include "../Extended/StemPlot/StemPlotImpl.h"
#include "../Extended/XY3DPlot/XY3DPlotImpl.h"
#include "../Extended/SplitPlot/SplitPlotImpl.h"
#include "../Extended/LayeredPlot/LayeredPlotImpl.h"
#include "../Extended/LayeredPlot/ShareXPlotImpl.h"
// #include "../ThreeDim/TDLinePlot/TDLinePlotImpl.h"
// #include "../ThreeDim/TDSurfacePlot/TDSurfacePlotImpl.h"

using namespace NsCChart;

const	tstring strPlotTypes[]=
{
	_TEXT("XYPlot"),
	_TEXT("ContourLinePlot"), 
	_TEXT("CloudPlot")
	_TEXT("ContourPlot"),
	_TEXT("HeatPlot"),
	_TEXT("FixAxisPlot"),
	_TEXT("PiePlot"),
	_TEXT("RingPlot"),
	_TEXT("StemPlot"),
	_TEXT("XY3DPlot"),
	_TEXT("SplitPlot"),
	_TEXT("LayeredPlot"),
	_TEXT("ShareXPlot"),
};

CPlotImpl::CPlotImpl() : m_pFramePlot(0), m_dRectCache()
{
	if(CGlobal::m_bLoadDefPatterns)
	{
		HBITMAP hb = (HBITMAP)LoadImage(CGlobal::MyGetModuleHandle(), MAKEINTRESOURCE(IDB_BACKGROUND_IMAGE), IMAGE_BITMAP, 0, 0, LR_DEFAULTCOLOR);
		if(hb)
		{
			SetBkgndImage(hb);
			SetBkgndPattern(hb);
			SetDataRegionPattern(hb);
			SetTitlePattern(hb);
			DeleteObject(hb);
		}
	}
	//SetBLAxis();
	if(CGlobal::m_bAddDefAxes)
	{
		AddBLAxis();
	}

#ifdef _DEBUG
	_TRACE(_T("The CPlotImpl object is initilized.\n"));
#endif
}

CPlotImpl::~CPlotImpl()
{
}

void	CPlotImpl::CopySettings(const CPlotImpl *src)
{
	CPlot::CopySettings(src);
	CPlotBasicImpl::CopySettings(src);
	CRangesImpl<CPlotImpl>::CopySettings(src);
	CTitleImpl<CPlotImpl>::CopySettings(src);
//	CSubtitleImpl<CPlotImpl>::CopySettings(src);
	CCanvasImpl<CPlotImpl>::CopySettings(src);
	CAxesImpl<CPlotImpl>::CopySettings(src);
	CMetaGraphImpl<CPlotImpl>::CopySettings(src);
	CGridsImpl<CPlotImpl>::CopySettings(src);
//	CDataConvert<CPlotImpl>::CopySettings(src);
	CPageNoteImpl<CPlotImpl>::CopySettings(src);
	CCommentsImpl<CPlotImpl>::CopySettings(src);
}

void	CPlotImpl::CopyAll(const CPlotImpl *src)
{
	CPlot::CopyAll(src);
	CPlotBasicImpl::CopyAll(src);
	CRangesImpl<CPlotImpl>::CopyAll(src);
	CTitleImpl<CPlotImpl>::CopyAll(src);
	//	CSubtitleImpl<CPlotImpl>::CopyAll(src);
	CCanvasImpl<CPlotImpl>::CopyAll(src);
	CAxesImpl<CPlotImpl>::CopyAll(src);
	CMetaGraphImpl<CPlotImpl>::CopyAll(src);
	CGridsImpl<CPlotImpl>::CopyAll(src);
	//	CDataConvert<CPlotImpl>::CopyAll(src);
	CPageNoteImpl<CPlotImpl>::CopyAll(src);
	CCommentsImpl<CPlotImpl>::CopyAll(src);
}

void	CPlotImpl::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForPlotImpl);

	CPlot::Serialize(ar);
	CPlotBasicImpl::Serialize(ar);
	CRangesImpl<CPlotImpl>::Serialize(ar);
	CTitleImpl<CPlotImpl>::Serialize(ar);
	CCanvasImpl<CPlotImpl>::Serialize(ar);
	CAxesImpl<CPlotImpl>::Serialize(ar);
	CMetaGraphImpl<CPlotImpl>::Serialize(ar);
	CGridsImpl<CPlotImpl>::Serialize(ar);
	CPageNoteImpl<CPlotImpl>::Serialize(ar);
	CCommentsImpl<CPlotImpl>::Serialize(ar);
}


RECT	CPlotImpl::GetPlotRect( HDC hDC, const RECT &clientRect )
{
	RECT plotRect = clientRect;

	if(m_bNothingElse)
	{
		if(m_bEqualXYAxis)
		{
			SquareRect(plotRect);
		}
		else if(m_bEqualXYScale )
		{
			double xRange[2], yRange[2];
			GetRange(xRange, yRange);
			ScaleRect(plotRect, xRange[0], xRange[1], yRange[0], yRange[1]);
		}
		return plotRect;
	}

	if(IsAxesVisible())
	{
		plotRect.left += m_nMarginLeft;
		plotRect.right -= m_nMarginRight;
		plotRect.top += m_nMarginTop;
		plotRect.bottom -= m_nMarginBottom;
	}
	else
	{
		plotRect.left += max(m_nMarginLeft, m_nMinMargin);
		plotRect.right -= max(m_nMarginRight, m_nMinMargin);
		plotRect.top += max(m_nMarginTop, m_nMinMargin);
		plotRect.bottom -= max(m_nMarginBottom, m_nMinMargin);
	}
	
	plotRect = AdjustByTitle(hDC, plotRect);
	plotRect = AdjustByAxes(hDC, clientRect, plotRect);
	plotRect = AdjustByReservedMargin(hDC, clientRect, plotRect);
	plotRect = AdjustPlotSizeForHeadernote(hDC, plotRect);
	plotRect = AdjustPlotSizeForFootnote(hDC, plotRect);
	plotRect = AddtionalPlotRectAdjust(hDC, plotRect);

	// Equal XY Axis
	if( m_bEqualXYAxis )
	{
		SquareRect(plotRect);
	}
	else if(m_bEqualXYScale)
	{
		double xRange[2], yRange[2];
		GetRange(xRange, yRange);
		ScaleRect(plotRect, xRange[0], xRange[1], yRange[0], yRange[1]);
	}

	if(m_bLeftFixed)plotRect.left = m_nFixLeft;
	if(m_bRightFixed)plotRect.right = m_nFixRight;
	if(m_bBottomFixed)plotRect.bottom = m_nFixBottom;
	if(m_bTopFixed)plotRect.top = m_nFixTop;

	NormalizeRect(plotRect);

	return plotRect;
}

RECT	CPlotImpl::GetPlotRectCache( HDC hDC, const RECT &clientRect )
{
	// [FIX R1] removed function-local static cache (cross-instance / re-entrant hazard);
	// GetPlotRect is cheap and deterministic, so compute directly.
	return GetPlotRect(hDC, clientRect);
}

RECT	CPlotImpl::AdjustTitleRect(HDC hDC, const RECT &titleRect)
{
	RECT titRect = titleRect;
	if(GetTitlePosition()==kPositionT)
	{
		if( m_strHeadernote != _TEXT("") && m_bHeadernoteShow )
		{
			SIZE		tmSize={0,0};
			MyGetTextExtentPoint(hDC, &m_lfHeadernoteFont, m_strHeadernote, DT_LEFT, &tmSize);
			titRect.bottom += tmSize.cy;
			titRect.top += tmSize.cy;
		}
	}
	if(GetTitlePosition()==kPositionB)
	{
		if( m_strFootnote != _TEXT("") && m_bFootnoteShow )
		{
			SIZE		tmSize={0,0};
			MyGetTextExtentPoint(hDC, &m_lfFootnoteFont, m_strFootnote, DT_LEFT, &tmSize);
			titRect.bottom -= tmSize.cy;
			titRect.top -= tmSize.cy;
		}
	}
	return titRect;
}

RECT	CPlotImpl::AdjustByReservedMargin(HDC hDC, const RECT &destRect, const RECT &plotRect)
{
	RECT pltRect = plotRect;

	int rL, rR, rT, rB;
	GetReservedMargin(rL, rR, rT, rB);
	if(pltRect.left-destRect.left<rL)pltRect.left = destRect.left+rL;
	if(destRect.right-pltRect.right<rR)pltRect.right = destRect.right-rR;
	if(pltRect.top-destRect.top<rT)pltRect.top = destRect.top+rT;
	if(destRect.bottom-pltRect.bottom<rB)pltRect.bottom = destRect.bottom-rB;

	return pltRect;
}

void	CPlotImpl::FinalDraw( HDC hDC, const RECT &destRect )
{
	if(!hDC)
	{
		CGlobal::SetLastError(_TEXT("Drawing HDC is null."));
		return;
	}

	if(m_bOptimalUpdateDataRegionOnly)
	{
		// [FIX R2] per-instance cache (was static local) for incremental redraw detection
		if(!m_bForceUpdateAllRegionOnce && RectEqual(m_dRectCache, destRect))
		{
			if(IsForceUpdateAxes() || IsForceUpdateXAxesOnce() || IsForceUpdateYAxesOnce())DrawAxes(hDC, destRect, m_rctLastPlotRect);
			if(IsForceUpdateTitle())DrawTitle(hDC);
			return;
		}
		m_bForceUpdateAllRegionOnce = false;
		m_dRectCache = destRect;
	}

	CGlobal::MyLock();
	
	SomeSet();

	// Save the used rectangles
	SetLastRects(hDC, destRect);
	//m_rctLastClientRect = destRect;
	//m_rctLastPlotRect = GetPlotRect(hDC, destRect);

	// For user action in CPlotBaseImpl, especially for CPlotWnd.
	// In fact, these line is useless internally.
	HWND theHWnd = WindowFromDC(RestoreFromMemDC(hDC));
	if(theHWnd && (!m_hWnd || !IsWindow(m_hWnd)))m_hWnd = theHWnd;
	m_rctConfined = destRect;

	if(m_bNothingElse)
	{
		m_rctLastPlotRect = destRect;
		CGlobal::MyUnlock();
		return;
	}
//	int nOldMapmode = SetMapMode(hDC, MM_TEXT);

	DrawCanvas(hDC);
	DrawTitle(hDC);
	DrawGrids(hDC);
	DrawAxes(hDC, destRect, m_rctLastPlotRect);
	DrawMetaGraphs(hDC, m_rctLastPlotRect);
	DrawPageNotes(hDC);
	DrawComments(hDC);

	// User drawing actions
	if(m_fcnUserDrawing)
	{
		(*m_fcnUserDrawing)(this, hDC, m_rctLastClientRect, m_rctLastPlotRect, m_pParaUserDrawing);
	}
	
	// User update actions
	if(m_fcnUserUpdate)
	{
		(*m_fcnUserUpdate)(this, m_pParaUserUpdate);
	}
	for(int i=0; i<(int)m_vFcnUserUpdate.size(); ++i)
	{
		if(m_vFcnUserUpdate[i].fcn)
		{
			(*m_vFcnUserUpdate[i].fcn)(this, m_vFcnUserUpdate[i].pPara);
		}
	}

	m_bFirstDraw = false;

	CGlobal::MyUnlock();

//	SetMapMode(hDC, nOldMapmode);
}

void	CPlotImpl::DrawDefScreen(HDC hDC, const RECT &destRect)
{
	COLORREF bgcr;
	bgcr=CCanvas::m_crBkgndColor;
	
	FillRct(hDC, destRect, bgcr);
	if(m_bDrawBasicAnyway)
	{
		CPlotImpl::FinalDraw(hDC, destRect);
		if(m_fcnDefScreen)m_fcnDefScreen((CPlotImpl *)this, hDC, GetPlotRectCache(hDC, destRect), m_pParaDefScreen);
		if(m_bDefFrameShow)DrawFrame(hDC);
	}
	else
	{
		if(m_fcnDefScreen)m_fcnDefScreen((CPlotImpl *)this, hDC, destRect, m_pParaDefScreen);
	}
}

void	CPlotImpl::SetLastRects(HDC hDC, const RECT &destRect)
{
	m_rctLastClientRect = destRect;
	m_rctLastPlotRect = GetPlotRect(hDC, destRect);
}

void	CPlotImpl::SetLastAnotherRects(HDC hDC, const RECT &destRect)
{
	m_rctLastAnotherClientRect = destRect;
	m_rctLastAnotherPlotRect = GetPlotRect(hDC, destRect);
}

int		CPlotImpl::RegionIdentify( HDC hDC, POINT point )
{
	CAxis *pAxis=0;
	RECT theRect;
	
	theRect=GetLastPlotRect( );
	if( PtInRect(&theRect,point) )
		return kXYRegionData;
	theRect=GetTitleRect(hDC);
	if( PtInRect(&theRect,point) )
		return kXYRegionTitle;
	CAxisImpl *axis;
	for(int i=0;i<GetAxesCount();++i)
	{
		axis=GetAxis(i);
		theRect=axis->GetPlotRectCache(hDC, GetLastClientRect(), GetLastPlotRect( ));
		if( PtInRect(&theRect,point) )
		{
			if(axis->GetLocation()==kLocationLeft)return kXYRegionLeft;
			else if(axis->GetLocation()==kLocationRight)return kXYRegionRight;
			else if(axis->GetLocation()==kLocationBottom)return kXYRegionBottom;
			else if(axis->GetLocation()==kLocationTop)return kXYRegionTop;
		}
	}
	//outer axis region
	
	return kXYRegionOut;
}

void	CPlotImpl::SetApperanceMode(const int &mode)
{
	m_nApperanceMode = mode;

	int i;
	for(i=0; i<(int)GetAxes().size(); ++i)
	{
		GetAxes()[i]->SetApperanceMode(mode);
	}
	
	switch(mode)
	{
	case kExtraSmall:
		
		m_lfTitleFont.lfHeight = 12;
		m_lfTitleFont.lfWeight = FW_THIN;
	
		m_lfFootnoteFont.lfHeight = 8;
		m_lfHeadernoteFont.lfHeight = 8;
		m_lfFootnoteFont.lfWeight = FW_THIN;
		m_lfHeadernoteFont.lfWeight = FW_THIN;

		break;
	case kSmall:
		m_lfTitleFont.lfHeight = 18;
		m_lfTitleFont.lfWeight = FW_LIGHT;

		m_lfFootnoteFont.lfHeight = 12;
		m_lfHeadernoteFont.lfHeight = 12;
		m_lfFootnoteFont.lfWeight = FW_LIGHT;
		m_lfHeadernoteFont.lfWeight = FW_LIGHT;
		break;
	case kNormal:
		m_lfTitleFont.lfHeight = 24;
		m_lfTitleFont.lfWeight = FW_NORMAL;

		m_lfFootnoteFont.lfHeight = 16;
		m_lfHeadernoteFont.lfHeight = 16;
		m_lfFootnoteFont.lfWeight = FW_NORMAL;
		m_lfHeadernoteFont.lfWeight = FW_NORMAL;
		break;
	case kLarge:
		m_lfTitleFont.lfHeight = 36;
		m_lfTitleFont.lfWeight = FW_BOLD;

		m_lfFootnoteFont.lfHeight = 20;
		m_lfHeadernoteFont.lfHeight = 20;
		m_lfFootnoteFont.lfWeight = FW_BOLD;
		m_lfHeadernoteFont.lfWeight = FW_BOLD;
		break;
	case kExtraLarge:
		m_lfTitleFont.lfHeight = 48;
		m_lfTitleFont.lfWeight = FW_ULTRABOLD;

		m_lfFootnoteFont.lfHeight = 24;
		m_lfHeadernoteFont.lfHeight = 24;
		m_lfFootnoteFont.lfWeight = FW_ULTRABOLD;
		m_lfHeadernoteFont.lfWeight = FW_ULTRABOLD;
		break;
	default:
		break;
	}
}

void		CPlotImpl::ResetApperance()
{
	CPlot::SetApperanceMode(GetApperanceMode());
	for(int i=0; i<GetAxesCount(); ++i)
	{
		GetAxis(i)->SetApperanceMode(GetApperanceMode());
	}
}

void		CPlotImpl::SetBrisk()
{
	for(int i=0; i<GetAxesCount(); ++i)
	{
		GetAxis(i)->SetAxisGap(0);
		GetAxis(i)->SetTickPosition(kTickPositionOuter);
		GetAxis(i)->SetMinorTickPosition(kTickPositionOuter);
	}
	SetBorderShow(false);
}

vector<fcnCreatePlotImpl*>	CPlotImpl::m_vFcnCreatePlotImpl;

CPlotImpl	*CPlotImpl::CreatePlotImpl(tstring plotName)
{
	CPlotImpl *plot = 0;
	if(tstrcmp(_TEXT("XYPlot"), plotName, false) == 0)
	{
		plot = new CXYPlotImplI;
	}
	else if(tstrcmp(_TEXT("ContourLinePlot"), plotName, false) == 0)
	{
		plot = new CContourLinePlotImplI;
	}
	else if(tstrcmp(_TEXT("CloudPlot"), plotName, false) == 0)
	{
		plot = new CCloudPlotImplI;
	}
	else if(tstrcmp(_TEXT("ContourPlot"), plotName, false) == 0)
	{
		plot = new CContourPlotImplI;
	}
	else if(tstrcmp(_TEXT("HeatPlot"), plotName, false) == 0)
	{
		plot = new CHeatPlotImplI;
	}
	else if(tstrcmp(_TEXT("FixAxisPlot"), plotName, false) == 0)
	{
		plot = new CFixAxisPlotImplI;
	}
	else if(tstrcmp(_TEXT("PiePlot"), plotName, false) == 0)
	{
		plot = new CPiePlotImplI;
	}
	else if(tstrcmp(_TEXT("RingPlot"), plotName, false) == 0)
	{
		plot = new CRingPlotImplI;
	}
	else if(tstrcmp(_TEXT("StemPlot"), plotName, false) == 0)
	{
		plot = new CStemPlotImplI;
	}
	else if(tstrcmp(_TEXT("XY3DPlot"), plotName, false) == 0)
	{
		plot = new CXY3DPlotImplI;
	}
	else if(tstrcmp(_TEXT("SplitPlot"), plotName, false) == 0)
	{
		plot = new CSplitPlotImplI<CXYPlotImplI>;
	}
	else if(tstrcmp(_TEXT("LayeredPlot"), plotName, false) == 0)
	{
		plot = new CLayeredPlotImplI;
	}
	else if(tstrcmp(_TEXT("ShareXPlot"), plotName, false) == 0)
	{
		plot = new CShareXPlotImplI;
	}
// 	vector<tstring> vTypes(strPlotTypes, strPlotTypes+sizeof(strPlotTypes)/(sizeof(tstring)));
// 	if(ValInVector<tstring>(plotName, vTypes))
// 	{
// 		plot = CreatePlotByName(plotName.c_str());
// 	}
	else
	{
		for(size_t i=0; i<m_vFcnCreatePlotImpl.size(); ++i)
		{
			plot = m_vFcnCreatePlotImpl[i](plotName);
			if(plot)break;
		}
	}
	return plot;
}
