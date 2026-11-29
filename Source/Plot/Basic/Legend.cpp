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

#include "Legend.h"
#include "Global.h"
#include "../Resources/PlotResources.h"

using namespace NsCChart;

CLegend::CLegend() : m_hLegendBkgndPattern(0)
{
	SetDefaults();
	if(CGlobal::m_bLoadDefPatterns)
	{
		HBITMAP hb = (HBITMAP)LoadImage(CGlobal::MyGetModuleHandle(), MAKEINTRESOURCE(IDB_LEGEND_PATTERN), IMAGE_BITMAP, 0, 0, LR_DEFAULTCOLOR);
		if(hb)
		{
			SetLegendBkgndPattern(hb);
			DeleteObject(hb);
		}
	}
	
#ifdef _DEBUG
	_TRACE(_T("The legend is initilized.\n"));
#endif
}

CLegend::~CLegend()
{
	DeleteUsedHandles();
#ifdef _DEBUG
	_TRACE(_T("The legend is finalized.\n"));
#endif
}

void	CLegend::SetDefaults()
{
	m_bLegendShow = true;
	m_nLegendLevel = 0;//2;
	m_nMaxNumOfLegends = 20;
	m_nHorizontalNumOfLegend = 1;
	m_nMaxVerticalNumOfLegend = 15;
	m_nLegendPosition = kLegendArbitrary;
	m_sizeLegendOffset.cx = m_sizeLegendOffset.cy = 0;
#ifndef	DEFAULT_WHITE_BACKGROUND
	// Default is black background
	m_crLegendBorderColor = RGB(255,255,255);
	m_crLegendBkgndColor = RGB(0,0,0);
#else
	m_crLegendBorderColor = RGB(0,0,0);
	m_crLegendBkgndColor = RGB(255,255,255);
#endif
	m_nLegendBorderLineSize = 2;
	m_nLegendBorderLineStyle  = PS_SOLID;
	m_bLegendBorderShow  = false;
	m_bLegendShadow = false;
	m_crLegendShadowColor = RGB(168, 168, 168);
	m_sizeLegendShadowOffset.cx = 4;
	m_sizeLegendShadowOffset.cy = 4;
	m_bLegendLineShow	= true;
	m_bLegendMarkerShow	= false;
	m_nLegendLineLength = 16;
	m_bLegendTransparent = true;
	m_nLegendMarginSizeXOuter = 2;
	m_nLegendMarginSizeYOuter = 1;
	m_nLegendMarginSizeXInner = 4;
	m_nLegendMarginSizeYInner = 2;
	m_bLegendDragMarginShow = true;
	m_nLegendDragMarginSize = 5;
	
	m_bLegendConfined = true;
	
	m_bLegendColorRect = false;
	m_nLegendColorRectShrink = 2;
	
	m_bLegendLighted = false;
	
	m_nLegendBkgndBrushType = kBrushSolid;
	m_nLegendBkgndHatchStyle = HS_CROSS;
	m_crLegendBkgndHatchColor = RGB(128, 128, 128);
	if(m_hLegendBkgndPattern)
	{
		DeleteObject(m_hLegendBkgndPattern);
		m_hLegendBkgndPattern = 0;
	}
	
	HFONT		hFont;
	hFont = CreateFont(16, 0, 0, 0, FW_NORMAL, TRUE, FALSE, 0,
		ANSI_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
		PROOF_QUALITY, DEFAULT_PITCH | FF_SWISS, _TEXT("Arial") );
	GetObject(hFont,sizeof(LOGFONT),&m_lfLegendFont);
	DeleteObject(hFont);
	
	m_bLegendDragMode = false;
	
	m_nLegendGap = 5;
	
	m_bLegendRound = false;
	m_nLegendRoundRadius = 5;
	m_nRightMarginAdded = 5;

	m_bReactLegend = true;

	m_bLegendFlag = false;

	m_bLegendCheckBox = false;

	SetRectEmpty(&m_rctLastLegendRect);

	m_bForceUpdateLegend = true;
}

void		CLegend::DeleteUsedHandles()
{
	if(m_hLegendBkgndPattern)
	{
		DeleteObject(m_hLegendBkgndPattern);
		m_hLegendBkgndPattern = 0;
	}
}

void		CLegend::CopySettings(const CLegend *src)
{
	DECLARE_MEMBER_SET(LegendShow, b);
	DECLARE_MEMBER_SET(LegendLevel, n);// 0: show all, 1: hide invisible, 2: hide invisible and empty
	DECLARE_MEMBER_SET(LegendPosition, n);
	DECLARE_MEMBER_SET(LegendOffset, size);
	DECLARE_MEMBER_SET(MaxNumOfLegends, n);
	DECLARE_MEMBER_SET(HorizontalNumOfLegend, n);
	DECLARE_MEMBER_SET(MaxVerticalNumOfLegend, n);
	DECLARE_MEMBER_SET(LegendBorderColor, cr);
	DECLARE_MEMBER_SET(LegendBorderLineSize, n);
	DECLARE_MEMBER_SET(LegendBorderLineStyle, n);
	DECLARE_MEMBER_SET(LegendBorderShow, b);
	DECLARE_MEMBER_SET(LegendShadow, b);
	DECLARE_MEMBER_SET(LegendShadowColor, cr);
	DECLARE_MEMBER_SET(LegendShadowOffset, size);
	
	DECLARE_MEMBER_SET(LegendLineShow, b);
	DECLARE_MEMBER_SET(LegendMarkerShow, b);
	DECLARE_MEMBER_SET(LegendLineLength, n);
	DECLARE_MEMBER_SET(LegendTransparent, b);
	DECLARE_MEMBER_SET(LegendMarginSizeXOuter, n);
	DECLARE_MEMBER_SET(LegendMarginSizeYOuter, n);
	DECLARE_MEMBER_SET(LegendMarginSizeXInner, n);
	DECLARE_MEMBER_SET(LegendMarginSizeYInner, n);
	DECLARE_MEMBER_SET(LegendDragMarginShow, b);
	DECLARE_MEMBER_SET(LegendDragMarginSize, n);
	
	DECLARE_MEMBER_SET(LegendConfined, b);
	DECLARE_MEMBER_SET(LegendLighted, b);
	
	DECLARE_MEMBER_SET(LegendFont, lf);
	
	DECLARE_MEMBER_SET(LegendBkgndColor, cr);
	DECLARE_MEMBER_SET(LegendBkgndBrushType, n);
	DECLARE_MEMBER_SET(LegendBkgndHatchStyle, n);
	DECLARE_MEMBER_SET(LegendBkgndHatchColor, cr);
	DECLARE_MEMBER_SET_HBITMAP(LegendBkgndPattern, h);
	
	DECLARE_MEMBER_SET(LegendDragMode, b);
	
	DECLARE_MEMBER_SET(LegendColorRect, b);
	DECLARE_MEMBER_SET(LegendColorRectShrink, n);
	DECLARE_MEMBER_SET(LegendGap, n);
	DECLARE_MEMBER_SET(LegendRound, b);
	DECLARE_MEMBER_SET(LegendRoundRadius, n);
	
	DECLARE_MEMBER_SET(RightMarginAdded, n);
	
	DECLARE_MEMBER_SET(Legends, n);
	DECLARE_MEMBER_SET(ReactLegend, b);
	DECLARE_MEMBER_SET(LegendFlag, b);
	
	DECLARE_MEMBER_SET(LegendCheckBox, b);
	DECLARE_MEMBER_SET(LastLegendRect, rct);

	DECLARE_MEMBER_SET(ForceUpdateLegend, b);
}

void		CLegend::CopyAll(const CLegend *src)
{
	CopySettings(src);
}

void		CLegend::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForLegend);

	DECLARE_SERIAL_MEMBER(LegendShow, b);
	DECLARE_SERIAL_MEMBER(LegendLevel, n);// 0: show all, 1: hide invisible, 2: hide invisible and empty
	DECLARE_SERIAL_MEMBER(LegendPosition, n);
	DECLARE_SERIAL_MEMBER(LegendOffset, size);
	DECLARE_SERIAL_MEMBER(MaxNumOfLegends, n);
	DECLARE_SERIAL_MEMBER(HorizontalNumOfLegend, n);
	DECLARE_SERIAL_MEMBER(MaxVerticalNumOfLegend, n);
	DECLARE_SERIAL_MEMBER(LegendBorderColor, cr);
	DECLARE_SERIAL_MEMBER(LegendBorderLineSize, n);
	DECLARE_SERIAL_MEMBER(LegendBorderLineStyle, n);
	DECLARE_SERIAL_MEMBER(LegendBorderShow, b);
	DECLARE_SERIAL_MEMBER(LegendShadow, b);
	DECLARE_SERIAL_MEMBER(LegendShadowColor, cr);
	DECLARE_SERIAL_MEMBER(LegendShadowOffset, size);
	
	DECLARE_SERIAL_MEMBER(LegendLineShow, b);
	DECLARE_SERIAL_MEMBER(LegendMarkerShow, b);
	DECLARE_SERIAL_MEMBER(LegendLineLength, n);
	DECLARE_SERIAL_MEMBER(LegendTransparent, b);
	DECLARE_SERIAL_MEMBER(LegendMarginSizeXOuter, n);
	DECLARE_SERIAL_MEMBER(LegendMarginSizeYOuter, n);
	DECLARE_SERIAL_MEMBER(LegendMarginSizeXInner, n);
	DECLARE_SERIAL_MEMBER(LegendMarginSizeYInner, n);
	DECLARE_SERIAL_MEMBER(LegendDragMarginShow, b);
	DECLARE_SERIAL_MEMBER(LegendDragMarginSize, n);
	
	DECLARE_SERIAL_MEMBER(LegendConfined, b);
	DECLARE_SERIAL_MEMBER(LegendLighted, b);
	
	DECLARE_SERIAL_MEMBER(LegendFont, lf);
	
	DECLARE_SERIAL_MEMBER(LegendBkgndColor, cr);
	DECLARE_SERIAL_MEMBER(LegendBkgndBrushType, n);
	DECLARE_SERIAL_MEMBER(LegendBkgndHatchStyle, n);
	DECLARE_SERIAL_MEMBER(LegendBkgndHatchColor, cr);
	ar.SetCurName(_TEXT("Legend_BkgndPattern_1.bmp"));
	DECLARE_SERIAL_MEMBER(LegendBkgndPattern, h);
	
	DECLARE_SERIAL_MEMBER(LegendDragMode, b);
	
	DECLARE_SERIAL_MEMBER(LegendColorRect, b);
	DECLARE_SERIAL_MEMBER(LegendColorRectShrink, n);
	DECLARE_SERIAL_MEMBER(LegendGap, n);
	DECLARE_SERIAL_MEMBER(LegendRound, b);
	DECLARE_SERIAL_MEMBER(LegendRoundRadius, n);
	
	DECLARE_SERIAL_MEMBER(RightMarginAdded, n);
	
	DECLARE_SERIAL_MEMBER(Legends, n);
	DECLARE_SERIAL_MEMBER(ReactLegend, b);
	DECLARE_SERIAL_MEMBER(LegendFlag, b);
	
	DECLARE_SERIAL_MEMBER(LegendCheckBox, b);
	DECLARE_SERIAL_MEMBER(LastLegendRect, rct);

	DECLARE_SERIAL_MEMBER(ForceUpdateLegend, b);
}
