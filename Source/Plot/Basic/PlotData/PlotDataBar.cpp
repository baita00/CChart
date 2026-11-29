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

#include "PlotDataBar.h"
#include "../MyDeclares.h"

using namespace NsCChart;

CPlotDataBar::CPlotDataBar()
{
	SetDefaults();
}

CPlotDataBar::~CPlotDataBar()
{

}

void	CPlotDataBar::SetDefaults()
{
	m_bDataBarShow = false;
	m_nDataBarBase = kDataBarBaseBottom;
	m_nDataBarLineSize = 1;
	m_nDataBarLineStyle = PS_SOLID;
	m_bDataBarSameColor = false;
	m_nDataBarOffset = 0;
	m_crDataBarLineColor = RGB(128, 128, 128);
	m_nDataBarAlpha = 255;
	m_bDataBarBiColor = false;
	m_crDataBarLineColor2 = RGB(128, 128, 128);
	m_nDataBarAlpha2 = 255;
	m_bDataBarRectangle = false;
	m_bDataBarWidthFlexible = false;
	m_fDataBarWidthRatio = 0.8;
}

void	CPlotDataBar::CopySettings(const CPlotDataBar *src)
{
	DECLARE_MEMBER_SET(DataBarShow, b);
	DECLARE_MEMBER_SET(DataBarBase, n);
	DECLARE_MEMBER_SET(DataBarLineSize, n);
	DECLARE_MEMBER_SET(DataBarLineStyle, n);
	DECLARE_MEMBER_SET(DataBarSameColor, b);
	DECLARE_MEMBER_SET(DataBarOffset, n);
	DECLARE_MEMBER_SET(DataBarLineColor, cr);
	DECLARE_MEMBER_SET(DataBarAlpha, n);
	DECLARE_MEMBER_SET(DataBarBiColor, b);
	DECLARE_MEMBER_SET(DataBarLineColor2, cr);
	DECLARE_MEMBER_SET(DataBarAlpha2, n);
	DECLARE_MEMBER_SET(DataBarRectangle, b);
	DECLARE_MEMBER_SET(DataBarWidthFlexible, b);
	DECLARE_MEMBER_SET(DataBarWidthRatio, f);
}

void	CPlotDataBar::CopyAll(const CPlotDataBar *src)
{
	CopySettings(src);
}

void	CPlotDataBar::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForPlotDataBar);

	DECLARE_SERIAL_MEMBER(DataBarShow, b);
	DECLARE_SERIAL_MEMBER(DataBarBase, n);
	DECLARE_SERIAL_MEMBER(DataBarLineSize, n);
	DECLARE_SERIAL_MEMBER(DataBarLineStyle, n);
	DECLARE_SERIAL_MEMBER(DataBarSameColor, b);
	DECLARE_SERIAL_MEMBER(DataBarOffset, n);
	DECLARE_SERIAL_MEMBER(DataBarLineColor, cr);
	DECLARE_SERIAL_MEMBER(DataBarAlpha, n);
	DECLARE_SERIAL_MEMBER(DataBarBiColor, b);
	DECLARE_SERIAL_MEMBER(DataBarLineColor2, cr);
	DECLARE_SERIAL_MEMBER(DataBarAlpha2, n);
	DECLARE_SERIAL_MEMBER(DataBarRectangle, b);
	DECLARE_SERIAL_MEMBER(DataBarWidthFlexible, b);
	DECLARE_SERIAL_MEMBER(DataBarWidthRatio, f);
}
