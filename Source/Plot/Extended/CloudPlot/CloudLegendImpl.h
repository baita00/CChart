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

#ifndef __CLOUDLEGENDIMPL_H_122333444455555__
#define __CLOUDLEGENDIMPL_H_122333444455555__

#include "../../Basic/LegendImpl.h"
#include "CloudLegend.h"
//#include "CloudPlotImpl.h"
#include "../../Basic/MyString.h"
#include "../../Basic/PlotUtility.h"

Declare_Namespace_CChart

template<class PlotImplT>
class CCloudLegendImpl: public CCloudLegend,
						public CLegendBasicImpl<PlotImplT>
{
public:
	CCloudLegendImpl();
	virtual ~CCloudLegendImpl();

	void		DrawLegend( HDC hDC );
	int			LegendRegionIdentify(HDC hDC,POINT point);

	const	tstring		&GetLegendTitle(int index);

	void		CalcLegends();

//	RECT		GetInitialPlotRect(HDC hDC, RECT chartRect);
};

template<class PlotImplT>
CCloudLegendImpl<PlotImplT>::CCloudLegendImpl()
{
	this->m_nLegendLineLength = 30;
	this->m_nLegendDragMarginSize = 5;

	this->m_nLegends = 6;
	this->m_bLegendFlag = true;

	this->m_crLegendBkgndColor = RGB(128, 192, 128);

	if(CGlobal::m_bLoadDefPatterns)
	{
		HBITMAP hb = (HBITMAP)LoadImage(CGlobal::MyGetModuleHandle(), MAKEINTRESOURCE(IDB_LEGEND_PATTERN), IMAGE_BITMAP, 0, 0, LR_DEFAULTCOLOR);
		if(hb)
		{
			this->SetLegendBkgndPattern(hb);
			DeleteObject(hb);
		}
	}

	this->m_nLegendMarginSizeYInner = 0;
	this->m_nLegendMarginSizeXOuter = 0;
}

template<class PlotImplT>
CCloudLegendImpl<PlotImplT>::~CCloudLegendImpl()
{

}

template<class PlotImplT>
int		CCloudLegendImpl<PlotImplT>::LegendRegionIdentify(HDC hDC,POINT point)
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
	
	RECT legendRect = this->GetLegendRect(hDC, pT->GetLastPlotRect( ), pT->GetLastClientRect());
	
	if(!PtInRect(&legendRect,point) )
		return -1;
	else
		return 0;
}

template<class PlotImplT>
const	tstring	&CCloudLegendImpl<PlotImplT>::GetLegendTitle(int index)
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
	if(index<0 || index>this->m_nLegends)return CGlobal::m_strNull;
	
	double v1,v2,value;;
	//v1 = pT->GetMinValue();
	//v2 = pT->GetMaxValue();
	v1 = pT->GetMapRange()[0];
	v2 = pT->GetMapRange()[1];

	if( pT->IsMapRangeLog10() )
	{
		//[FIX M17] stored range is already log10 domain: label directly, no double log10
		value = pow(10.0, v1 + index*(v2 - v1)/(this->m_nLegends));
	}
	else if( pT->IsExponential() && v1>0 )
	{
		v1 = log10(v1);
		v2 = log10(v2);
		value = v1 + index*(v2 - v1)/(this->m_nLegends);
		value = pow(10.0, value);
	}
	else
	{
		value = v1 + index*(v2 - v1)/(this->m_nLegends);
	}
	value = Round(value,2);

	tostringstream ostr;
	ostr<<value;
	CGlobal::m_strAny = ostr.str();
	return CGlobal::m_strAny;
}

template<class PlotImplT>
void	CCloudLegendImpl<PlotImplT>::DrawLegend( HDC hDC )
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
	if(pT->IsEmpty())return;
	if(!this->m_bLegendShow)return;
	
	RECT legendRect = GetLegendRect(hDC, pT->GetLastPlotRect(), pT->GetLastClientRect());
	if(!this->m_bCanShow)
	{
		this->m_bCanShow = true;
		return;
	}
	
	int nLegend = this->m_nLegends+1;
	int i;
/*	double mapRange[2];
	memcpy(mapRange, pT->GetMapRange(), 2*sizeof(double));
	double optRange[2];
	int nTicks, nMinorTicks;
	GetOptimalRangeExact(mapRange, optRange, &nTicks, &nMinorTicks);
	nLegend = nTicks+2;*/
	
	HFONT	hOldFont, hFont;
	LOGFONT logFont;
	SIZE	tmSize;
	tstring	strName;
	
	SetBkMode( hDC,TRANSPARENT );
	logFont = this->m_lfLegendFont;
	logFont.lfHeight = this->m_nRealFontHeight;
	hFont = CreateFontIndirect(&logFont);
	hOldFont = (HFONT)SelectObject(hDC,hFont);

	//Draw the color rect
	MyGetTextExtentPoint(hDC,&logFont, CGlobal::GetStrUntitle(), DT_LEFT,&tmSize);
	legendRect.bottom += tmSize.cy;//一个修正，因少算了一行

	RECT	colorRect = legendRect;
	colorRect.left = legendRect.left+this->m_nLegendMarginSizeXOuter+this->m_nLegendDragMarginSize;
	colorRect.top = legendRect.top + this->m_nLegendMarginSizeYOuter + tmSize.cy/2;
	colorRect.right	= colorRect.left + this->m_nRealLineLength;
	colorRect.bottom = legendRect.bottom - this->m_nLegendMarginSizeYOuter - tmSize.cy/2;

	EraseLegendBkgnd(hDC, legendRect);
	if(!pT->IsMultiColor() || pT->GetMultiColorPoint().size()==0)
	{
		GradientRect(hDC, colorRect, kGradientT2B, pT->GetColor2(), pT->GetColor1());
	}
	else
	{
		double range[2];
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
		memcpy_s(range, 2*sizeof(double), pT->GetMapRange(), 2*sizeof(double));
#else
		memcpy(range, pT->GetMapRange(), 2*sizeof(double));
#endif
		RECT rt;
		
		rt = colorRect;
		rt.top = Ipl_1D_Lin(pT->GetMultiColorPoint().front().val, range[0], range[1], colorRect.bottom, colorRect.top);
		GradientRect(hDC, rt, kGradientT2B, pT->GetMultiColorPoint().front().color, pT->GetColor1());

		rt = colorRect;
		rt.bottom = Ipl_1D_Lin(pT->GetMultiColorPoint().back().val, range[0], range[1], colorRect.bottom, colorRect.top);
		GradientRect(hDC, rt, kGradientT2B, pT->GetColor2(), pT->GetMultiColorPoint().back().color);

		for(int i=0; i<(int)pT->GetMultiColorPoint().size()-1; ++i)
		{
			rt.bottom = Ipl_1D_Lin(pT->GetMultiColorPoint()[i].val, range[0], range[1], colorRect.bottom, colorRect.top);
			rt.top = Ipl_1D_Lin(pT->GetMultiColorPoint()[i+1].val, range[0], range[1], colorRect.bottom, colorRect.top);
			GradientRect(hDC, rt, kGradientT2B, pT->GetMultiColorPoint()[i+1].color, pT->GetMultiColorPoint()[i].color);
		}
	}

	// Draw title
	SetTextColor( hDC,RGB(0,0,0) );
	for(i = 0;i<nLegend;++i)
	{
		strName = GetLegendTitle(nLegend -1 - i);
		if(strName.empty())strName = CGlobal::GetStrUntitle();
		//GetTextExtentPoint(hDC,strName.c_str(),strName.length(),&tmSize);
		MyGetTextExtentPoint(hDC,&logFont,strName, DT_LEFT,&tmSize);

		//Draw Title
		int x0 = legendRect.left+this->m_nLegendMarginSizeXOuter+this->m_nLegendDragMarginSize+this->m_nRealLineLength;
		int y0 = legendRect.top+i*tmSize.cy+this->m_nLegendMarginSizeYOuter;
		TextOut(hDC, x0, y0, strName.c_str(), (int)strName.length());
		
	}
	SelectObject( hDC,hOldFont );
	//SelectObject( hDC,hOldPen );
	DeleteObject(hFont);
	//DeleteObject(hBorderPen);
}

template<class PlotImplT>
void	CCloudLegendImpl<PlotImplT>::CalcLegends( )
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
	double mapRange[2];
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
	memcpy_s(mapRange, 2*sizeof(double), pT->GetMapRange(), 2*sizeof(double));
#else
	memcpy(mapRange, pT->GetMapRange(), 2*sizeof(double));
#endif
	double optRange[2];
	int nTicks, nMinorTicks;
	GetOptimalRangeExact(mapRange, optRange, &nTicks, &nMinorTicks);
	this->m_nLegends = nTicks+1;
	if(this->m_nLegends<3)this->m_nLegends=3;
}

Declare_Namespace_End

#endif