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

#include "PlotDataComplexColor.h"

Declare_Namespace_CChart

bool segcolor_less(const SegmentColor &s1, const SegmentColor &s2)
{
	return s1.val < s2.val;
}
bool segcolor_great(const SegmentColor &s1, const SegmentColor &s2)
{
	return s1.val > s2.val;
}

CPlotDataComplexColor::CPlotDataComplexColor()
{
	SetDefaults();
}

CPlotDataComplexColor::~CPlotDataComplexColor()
{

}

void	CPlotDataComplexColor::SetDefaults()
{
#ifdef DEFAULT_WHITE_BACKGROUND
	m_crDataColor2 = RGB(0,0,0);
#else
	m_crDataColor2 = RGB(255,255,255);
#endif
	m_bBiColorMode = false;
	m_bMultiColorMode = false;
	m_nMultiColorInputType = kInputColorByPointRatio;
	m_vSegColors.clear();
	m_bColorPtByPt = false;
}

void	CPlotDataComplexColor::CopySettings(const CPlotDataComplexColor *src)
{
	DECLARE_MEMBER_SET(DataColor2, cr);
	DECLARE_MEMBER_SET(BiColorMode, b);
	DECLARE_MEMBER_SET(MultiColorMode, b);
	DECLARE_MEMBER_SET(MultiColorInputType, n);
	DECLARE_MEMBER_SET(ColorPtByPt, b);
	DECLARE_MEMBER_SET(SegColors, v);
	DECLARE_MEMBER_SET(PointColors, v);
}

void	CPlotDataComplexColor::CopyAll(const CPlotDataComplexColor *src)
{
	CopySettings(src);
}

void	CPlotDataComplexColor::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForPlotDataComplexColor);

	DECLARE_SERIAL_MEMBER(DataColor2, cr);
	DECLARE_SERIAL_MEMBER(BiColorMode, b);
	DECLARE_SERIAL_MEMBER(MultiColorMode, b);
	DECLARE_SERIAL_MEMBER(MultiColorInputType, n);
	DECLARE_SERIAL_MEMBER(ColorPtByPt, b);
	DECLARE_SERIAL_MEMBER(SegColors, v);
	DECLARE_SERIAL_MEMBER(PointColors, v);
}

Declare_Namespace_End