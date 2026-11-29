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
#include "PlotDataInfo.h"
#include <windows.h>

Declare_Namespace_CChart

template<class PlotDataT>
class CPlotDataInfoImpl : public CPlotDataInfo
{
public:
	CPlotDataInfoImpl();
	virtual	~CPlotDataInfoImpl();

protected:
	void	DrawPlotDataInfo(HDC hDC, const RECT &plotRect, const double **ppfRange );
	void	DrawPlotDataTitle(HDC hDC, const RECT &plotRect, const double **ppfRange );	
};

template<class PlotDataT>
CPlotDataInfoImpl<PlotDataT>::CPlotDataInfoImpl()
{

}

template<class PlotDataT>
CPlotDataInfoImpl<PlotDataT>::~CPlotDataInfoImpl()
{
	
}

template<class PlotDataT>
void	CPlotDataInfoImpl<PlotDataT>::DrawPlotDataInfo(HDC hDC, const RECT &plotRect, const double **ppfRange )
{
	PlotDataT *pT = static_cast<PlotDataT *>(this);

	if(!pT->GetDataSet())return;
	if(!IsInfoShow())return;
	if(pT->GetDataCount()<=0)return;
	if(!ppfRange)return;
	if(ppfRange[0][1] == ppfRange[0][0] || ppfRange[1][1] == ppfRange[1][0])return;
	
	HFONT		hOldFont, hFont;
	LOGFONT		logFont;
	SIZE		tmSize;
	
	POINT		ptInfo;
	int			idxPtInfo=0;//this curve draw the info at this point
	int			theIdx;//data set index, some times get from data level(when draw contour)
	
	//	double		xScale = m_vpXYDataInfo[which]->xScale;
	//	double		yScale = m_vpXYDataInfo[which]->yScale;
	
	//MyVData vData = dataSet->GetData();
	bool		bDrawThis=false;
	if(GetInfo() != _TEXT("") )
	{
		theIdx=pT->GetDataLevel()>=0?pT->GetDataLevel():pT->GetDataSet()->GetIndex(pT->GetDataID());
		switch(pT->GetDataSet()->GetShowPlotDataInfoMode())
		{
		case kShowPlotDataInfoNot:
			bDrawThis=false;
			break;
		case kShowPlotDataInfoEveryN:
			if(pT->GetDataSet()->GetShowPlotDataInfoNum()>0 && theIdx%pT->GetDataSet()->GetShowPlotDataInfoNum()==0 )bDrawThis=true; /* [FIX PD-B-02] */
			break;
		case kShowPlotDataInfoTotalN:
			{
				int _n = pT->GetDataSet()->GetShowPlotDataInfoNum(); /* [FIX PD-B-02] */
				int _step = (_n>0)?(int)ceil(pT->GetDataSet()->GetPlotDataLevels()/(double)_n):0;
				if(_step>0 && theIdx%_step==0)bDrawThis=true;
			}
			break;
		default:
			break;
		}
	}
	if(!bDrawThis)return;
	
	double		myX, myY;
	
	logFont = pT->GetPlot()->GetTitleFont();
	logFont.lfHeight=GetInfoFontsize();
	hFont = CreateFontIndirect(&logFont);
	hOldFont = (HFONT)SelectObject( hDC, hFont );

	tstring info = GetInfo();
	
	//GetTextExtentPoint(hDC,dataSet->GetInfo().c_str(),dataSet->GetInfo().length(),&tmSize);
	MyGetTextExtentPoint(hDC, &logFont, info, DT_LEFT, &tmSize);
	
	if(idxPtInfo>=pT->GetDataCount())idxPtInfo%=pT->GetDataCount();
	
	myX = pT->GetData()[idxPtInfo].val[0];
	if(pT->IsEnableXBaseline())myX += pT->GetXBaseline();
	if(pT->GetPlot()->IsXLogarithm())myX = log10(myX);
	myY = pT->GetData()[idxPtInfo].val[1];
	if(pT->IsEnableYBaseline())myY += pT->GetYBaseline();
	if(pT->GetPlot()->IsYLogarithm())myY = log10(myY);
	
	ptInfo.x = GetPlotCord(myX, plotRect, ppfRange[0], pT->GetPlot()->IsXOpposite(), true, pT->m_xScale);
	ptInfo.y = GetPlotCord(myY, plotRect, ppfRange[1], pT->GetPlot()->IsYOpposite(), false, pT->m_yScale) + tmSize.cy/2;
	ptInfo.x += this->m_sizeInfoOffset.cx;
	ptInfo.y += this->m_sizeInfoOffset.cy;
	if(ptInfo.x+tmSize.cx>plotRect.right)ptInfo.x=plotRect.right-tmSize.cx;
	if(ptInfo.y+tmSize.cy>plotRect.bottom)ptInfo.y=plotRect.bottom-tmSize.cy;
	
	if( info != _TEXT("") )
	{
//		SetBkMode(hDC,TRANSPARENT);
//		SetTextColor(hDC, pT->GetPlotColor());
//		TextOut(hDC,ptInfo.x,ptInfo.y,GetInfo().c_str(),(int)GetInfo().length());
		RECT textRect = {ptInfo.x, ptInfo.y, ptInfo.x+tmSize.cx, ptInfo.y+tmSize.cy};
		DrawTextInRect(hDC, textRect, info, &logFont, TRANSPARENT, pT->GetPlotColor(), this->m_nInfoAlignment);
	}
	idxPtInfo+=pT->GetDataSet()->GetShowPlotDataInfoDataPointStep();
	
	SelectObject(hDC, hOldFont );
	DeleteObject(hFont);
}

template<class PlotDataT>
void	CPlotDataInfoImpl<PlotDataT>::DrawPlotDataTitle(HDC hDC, const RECT &plotRect, const double **ppfRange )
{
	PlotDataT *pT = static_cast<PlotDataT *>(this);

	if(!pT->GetDataSet())return;
	if(!IsTitleShow())return;
	if(pT->GetDataCount()<=0)return;
	if(pT->GetTitle().length()<=0)return;
	if(!ppfRange)return;
	if(ppfRange[0][1] == ppfRange[0][0] || ppfRange[1][1] == ppfRange[1][0])return;
	
	LOGFONT		logFont;
	SIZE		tmSize;
	
	POINT		ptTitle;
	
	
	double		myX, myY;
	
	logFont = pT->GetPlot()->GetTitleFont();
	logFont.lfHeight=GetTitleFontsize();
	
	//GetTextExtentPoint(hDC,dataSet->GetInfo().c_str(),dataSet->GetInfo().length(),&tmSize);
	MyGetTextExtentPoint(hDC, &logFont, pT->GetTitle(), DT_LEFT, &tmSize);
	
	myX = pT->GetData()[0].val[0];
	if(pT->GetPlot()->IsXLogarithm())myX = log10(myX);
	myY = pT->GetData()[0].val[1];
	if(pT->GetPlot()->IsYLogarithm())myY = log10(myY);
	
	ptTitle.x = GetPlotCord(myX, plotRect, ppfRange[0], pT->GetPlot()->IsXOpposite(), true, pT->m_xScale);
	ptTitle.y = GetPlotCord(myY, plotRect, ppfRange[1], pT->GetPlot()->IsYOpposite(), false, pT->m_yScale) - tmSize.cy/2;
	ptTitle.x += this->m_sizeTitleOffset.cx;
	ptTitle.y += this->m_sizeTitleOffset.cy;
	if(ptTitle.x+tmSize.cx>plotRect.right)ptTitle.x=plotRect.right-tmSize.cx;
	if(ptTitle.y<plotRect.top)ptTitle.y=plotRect.top;
	if(ptTitle.y+tmSize.cy>plotRect.bottom)ptTitle.y=plotRect.bottom-tmSize.cy;
	
	RECT textRect = {ptTitle.x, ptTitle.y, ptTitle.x+tmSize.cx, ptTitle.y+tmSize.cy};
	DrawTextInRect(hDC, textRect, pT->GetTitle(), &logFont, TRANSPARENT, pT->GetPlotColor(), this->m_nTitleAlignment);
}

Declare_Namespace_End