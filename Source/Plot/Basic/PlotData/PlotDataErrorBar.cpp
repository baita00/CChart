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

#include "PlotDataErrorBar.h"
using namespace NsCChart;

/* [FIX PD-D-06] error-bar bounds are now per-instance; static definitions removed */

CPlotDataErrorBar::CPlotDataErrorBar()
{
	SetDefaults();
}

CPlotDataErrorBar::~CPlotDataErrorBar()
{

}

void	CPlotDataErrorBar::SetDefaults()
{
	m_bErrorBarMode = false;
	m_nErrorBarLineSize = 1;
	m_nErrorBarLineStyle = PS_DASH;
	m_bErrorBarSameColor = true;
	m_crErrorBarLineColor = RGB(128, 128, 128);
	m_nErrorBarHeadHalfLen = 6;

	m_vfLBound.clear();
	m_vfUBound.clear();
}

void	CPlotDataErrorBar::CopySettings(const CPlotDataErrorBar *src)
{
	DECLARE_MEMBER_SET(ErrorBarMode, b);
	DECLARE_MEMBER_SET(UBound, vf);
	DECLARE_MEMBER_SET(LBound, vf);
	DECLARE_MEMBER_SET(ErrorBarLineSize, n);
	DECLARE_MEMBER_SET(ErrorBarLineStyle, n);
	DECLARE_MEMBER_SET(ErrorBarSameColor, b);
	DECLARE_MEMBER_SET(ErrorBarLineColor, cr);
	DECLARE_MEMBER_SET(ErrorBarHeadHalfLen, n);
}

void	CPlotDataErrorBar::CopyAll(const CPlotDataErrorBar *src)
{
	CopySettings(src);
}

void	CPlotDataErrorBar::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForPlotDataErrorBar);

	DECLARE_SERIAL_MEMBER(ErrorBarMode, b);
	DECLARE_SERIAL_MEMBER(UBound, vf);
	DECLARE_SERIAL_MEMBER(LBound, vf);
	DECLARE_SERIAL_MEMBER(ErrorBarLineSize, n);
	DECLARE_SERIAL_MEMBER(ErrorBarLineStyle, n);
	DECLARE_SERIAL_MEMBER(ErrorBarSameColor, b);
	DECLARE_SERIAL_MEMBER(ErrorBarLineColor, cr);
	DECLARE_SERIAL_MEMBER(ErrorBarHeadHalfLen, n);
}
