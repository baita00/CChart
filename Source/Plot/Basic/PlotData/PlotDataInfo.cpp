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

#include "PlotDataInfo.h"

#include <windows.h>
using namespace NsCChart;

CPlotDataInfo::CPlotDataInfo()
{
	SetDefaults();
}

CPlotDataInfo::~CPlotDataInfo()
{

}

void	CPlotDataInfo::SetDefaults()
{
	m_strInfo = _TEXT("");
	m_bInfoShow = false;
	m_nInfoFontsize = 12;
	m_sizeInfoOffset.cx = m_sizeInfoOffset.cy = 0;
	m_bTitleShow = false;
	m_nTitleFontsize = 15;
	m_sizeTitleOffset.cx = m_sizeTitleOffset.cy = 0;

	m_nInfoAlignment = DT_CENTER|DT_BOTTOM;
	m_nTitleAlignment = DT_CENTER|DT_BOTTOM;
}

void	CPlotDataInfo::CopySettings(const CPlotDataInfo *src)
{
	DECLARE_MEMBER_SET(Info, str);//Draw at the first point
	DECLARE_MEMBER_SET(InfoShow, b);
	DECLARE_MEMBER_SET(InfoFontsize, n);
	DECLARE_MEMBER_SET(InfoOffset, size);
	DECLARE_MEMBER_SET(TitleShow, b);
	DECLARE_MEMBER_SET(TitleFontsize, n);
	DECLARE_MEMBER_SET(TitleOffset, size);
	DECLARE_MEMBER_SET(InfoAlignment, n);
	DECLARE_MEMBER_SET(TitleAlignment, n);
}

void	CPlotDataInfo::CopyAll(const CPlotDataInfo *src)
{
	CopySettings(src);
}

void	CPlotDataInfo::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForPlotDataInfo);

	DECLARE_SERIAL_MEMBER(Info, str);//Draw at the first point
	DECLARE_SERIAL_MEMBER(InfoShow, b);
	DECLARE_SERIAL_MEMBER(InfoFontsize, n);
	DECLARE_SERIAL_MEMBER(InfoOffset, size);
	DECLARE_SERIAL_MEMBER(TitleShow, b);
	DECLARE_SERIAL_MEMBER(TitleFontsize, n);
	DECLARE_SERIAL_MEMBER(TitleOffset, size);
	DECLARE_SERIAL_MEMBER(InfoAlignment, n);
	DECLARE_SERIAL_MEMBER(TitleAlignment, n);
}
