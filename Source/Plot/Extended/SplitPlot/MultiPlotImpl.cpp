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

#include "MultiPlotImpl.h"

using namespace NsCChart;

CMultiPlotImpl::CMultiPlotImpl()
{
	m_bDragRowSpliter = false;
	m_bDragColSpliter = false;
	SetMargin(0, 0, 0, 0);
	SetMinMargin(2);
}

CMultiPlotImpl::~CMultiPlotImpl()
{

}

void	CMultiPlotImpl::CopySettings(const CMultiPlotImpl *src)
{
	CMultiPlot::CopySettings(src);
	CPlotImpl::CopySettings(src);
}

void	CMultiPlotImpl::CopyAll(const CMultiPlotImpl *src)
{
	CMultiPlot::CopyAll(src);
	CPlotImpl::CopyAll(src);
}

void	CMultiPlotImpl::Serialize(CMyArchive &ar)
{
	CMultiPlot::Serialize(ar);
	CPlotImpl::Serialize(ar);
}

void	CMultiPlotImpl::FinalDraw( HDC hDC, const RECT &destRect )
{
	if(!hDC)
	{
		CGlobal::SetLastError(_TEXT("Drawing HDC is null."));
		return;
	}

	Declare_MemDC(hDC, hdc);

	if(IsEmpty())
	{
		DrawDefScreen(hdc, destRect);
		CGlobal::SetLastError(_TEXT("There is nothing for drawing."));
		return;
	}

	RECT plotRect = GetPlotRectCache(hDC, destRect);
	if(!DrawSplitBasic(hdc, destRect, plotRect))return;
	
	int i, count = GetPlotCount(m_nSplitMode, m_nRows, m_nCols);
	for(i=0; i<count; i++)
	{
		RECT plotRect = GetSubPlotRect(destRect,i);
		if(m_vpPlots[i])
		{
			m_vpPlots[i]->FinalDraw(hdc, plotRect);
		}
		else
		{
			//[FIX S3] fill with the same DC used for drawing; the old code selected the
			//[FIX S3] brush into hDC but restored it from hdc, so with double buffering on
			//[FIX S3] DeleteObject failed while selected -> one brush leaked per empty slot per frame
			FillRct(hdc, plotRect, GetBkgndColor());
		}
	}
}

bool	CMultiPlotImpl::DrawSplitBasic(HDC hDC, RECT destRect, RECT plotRect)
{
	if(GetPlotCount()<=0)
	{
		DrawDefScreen(hDC, destRect);
		CGlobal::SetLastError(_TEXT("There is no sub-plots for drawing."));
		return false;
	}
	
	// Single Mode implementation
	if(m_bSingleMode && m_nTopIndex>=0 && m_nTopIndex<GetPlotCount())
	{
		GetSubPlot(m_nTopIndex)->FinalDraw(hDC, destRect);
		
		GetSubPlot(m_nTopIndex)->SetLastClientRect(destRect);
		SetLastClientRect(destRect);
		
		return false; //[FIX S2] single mode handled here; returning true let FinalDraw fall
		//[FIX S2] through to the grid loop and overdraw the single view
	}
		
	SetLastClientRect(destRect);
	SetLastPlotRect(plotRect);
	
	InitSpliters(plotRect);
	UseColOffsets();
	UseRowOffsets();
	
	FillRct(hDC, destRect, m_crBkgndColor);
	
	if(m_bTitleShow)
	{
		DrawTitle( hDC );
	}

	return true;
}

////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////

CMultiPlotImplI::CMultiPlotImplI()
{

}

CMultiPlotImplI::~CMultiPlotImplI()
{

}

void	CMultiPlotImplI::CopySettings(const CMultiPlotImplI *src)
{
	CMultiPlotImpl::CopySettings(src);
	CSplitHandler<CMultiPlotImplI>::CopySettings(src);
	CDragStatus<CMultiPlotImplI>::CopySettings(src);
}

void	CMultiPlotImplI::CopyAll(const CMultiPlotImplI *src)
{
	CMultiPlotImpl::CopyAll(src);
	CSplitHandler<CMultiPlotImplI>::CopyAll(src);
	CDragStatus<CMultiPlotImplI>::CopyAll(src);
}

void	CMultiPlotImplI::Serialize(CMyArchive &ar)
{
	CMultiPlotImpl::Serialize(ar);
	CDragStatus<CMultiPlotImplI>::Serialize(ar);
}

tstring	CMultiPlotImplI::GetDescriptionByMousePos(HDC hDC, POINT point)
{
	RECT titleRect = GetTitleRect(hDC);
	
	if(PtInRect(&titleRect, point))
	{
		switch(CGlobal::m_nLangurage)
		{
		case kLangEnglish:
			return _TEXT("Main title region");
		case kLangChinese:
			return _TEXT("总标题区域");
		}
	}
/*	else
	{
		int idx = GetPlotIndex( point );
		if( idx < 0 )
		{
			return _TEXT("");
		}
		else
		{
			return GetSubPlot(idx)->GetDescriptionByMousePos(hDC, point);
		}
	}*/
	return CGlobal::m_strNull.c_str();
}

/*
tstring	CMultiPlotImpl::GetDescriptionByMousePos(HDC hDC, POINT point)
{
	RECT titleRect = GetTitleRect(hDC);
	
	if(PtInRect(&titleRect, point))
	{
		switch(CGlobal::m_nLangurage)
		{
		case kLangEnglish:
			return _TEXT("Main title region");
		case kLangChinese:
			return _TEXT("总标题区域");
		}
	}
	else
	{
		int idx = GetPlotIndex( point );
		if( idx < 0 )
		{
			return _TEXT("");
		}
		else
		{
			return GetSubPlot(idx)->GetDescriptionByMousePos(hDC, point);
		}
	}
	return _TEXT("");
}

void	CMultiPlotImpl::SwitchSelection()
{
	if(!IsTitleRealyShow() && GetPlotsCount()<=0) return;
	if(IsSelectTitle())
	{
		if(GetPlotsCount()<=0)return;
		SetSelectTitle(false);
		if(!m_bSwitchReverse)
			GetPlot(0)->SetPlotSelected(true);
		else
			GetPlot(GetPlotsCount()-1)->SetPlotSelected(true);
	}
	else if(IsSubPlotSelected())
	{
		int i, index = GetIndexOfSelectedSubPlot();
		if(!m_bSwitchReverse)
			i = index+1;
		else
			i = index-1;
		
		GetPlot(index)->SetPlotSelected(false);
		if(i>=0 && i<GetPlotsCount())
		{
			GetPlot(i)->SetPlotSelected(true);
		}
		else
		{
			if(IsTitleRealyShow())
				SetSelectTitle(true);
		}
	}
	else
	{
		if(IsTitleRealyShow())
			SetSelectTitle(true);
	}
}

void	CMultiPlotImpl::UnlightAll()
{
	if(IsTitleRealyShow())
		SetLightTitle(false);
	for(int i=0; i<GetPlotsCount(); i++)
	{
		GetPlot(i)->SetPlotLighted(false);
	}
}

void	CMultiPlotImpl::UnselectAll()
{
	if(IsTitleRealyShow())
		SetSelectTitle(false);
	for(int i=0; i<GetPlotsCount(); i++)
	{
		GetPlot(i)->SetPlotSelected(false);
	}
}
*/