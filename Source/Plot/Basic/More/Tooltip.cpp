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

#include "Tooltip.h"
using namespace NsCChart;

CTooltip::CTooltip()
{
	SetDefaults();
}

CTooltip::~CTooltip()
{

}

void	CTooltip::SetDefaults()
{
	m_bShowTooltip = false;

	LOGFONT lf = { 0 };
	m_lfTooltipFont = lf;
	::GetObject(::GetStockObject(DEFAULT_GUI_FONT), sizeof(LOGFONT), &m_lfTooltipFont);
	m_lfTooltipFont.lfHeight = 16;

	m_crTooltip = RGB(35, 35, 35);

	m_bTooltipRectShow = false;
	m_crTooltipRect = RGB(200, 50, 50);
	m_nTooltipRectLineSize = 2;
	m_nTooltipRectLineStyle = PS_SOLID;

	m_strTooltipTimeFmt = _T("%Y-%m-%d %H:%M:%S");
}

void	CTooltip::CopySettings(const CTooltip *src)
{
	DECLARE_MEMBER_SET(ShowTooltip, b);
	DECLARE_MEMBER_SET(Tooltip, point);
	DECLARE_MEMBER_SET(Tooltip, str);
	
	DECLARE_MEMBER_SET(TooltipFont, lf);
	DECLARE_MEMBER_SET(Tooltip, cr);
	DECLARE_MEMBER_SET(TooltipRectShow, b);
	DECLARE_MEMBER_SET(TooltipRect, cr);
	DECLARE_MEMBER_SET(TooltipRectLineSize, n);
	DECLARE_MEMBER_SET(TooltipRectLineStyle, n);
	DECLARE_MEMBER_SET(TooltipTimeFmt, str);
}

void	CTooltip::CopyAll(const CTooltip *src)
{
	CopySettings(src);
}

void	CTooltip::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForTooltip);

	DECLARE_SERIAL_MEMBER(ShowTooltip, b);
	DECLARE_SERIAL_MEMBER(Tooltip, point);
	DECLARE_SERIAL_MEMBER(Tooltip, str);
	
	DECLARE_SERIAL_MEMBER(TooltipFont, lf);
	DECLARE_SERIAL_MEMBER(Tooltip, cr);
	DECLARE_SERIAL_MEMBER(TooltipRectShow, b);
	DECLARE_SERIAL_MEMBER(TooltipRect, cr);
	DECLARE_SERIAL_MEMBER(TooltipRectLineSize, n);
	DECLARE_SERIAL_MEMBER(TooltipRectLineStyle, n);
	DECLARE_SERIAL_MEMBER(TooltipTimeFmt, str);
}
