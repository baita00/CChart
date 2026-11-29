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

#include "PlotDataSegHide.h"
using namespace NsCChart;

CPlotDataSegHide::CPlotDataSegHide()
{
	SetDefaults();
}

CPlotDataSegHide::~CPlotDataSegHide()
{

}

void	CPlotDataSegHide::SetDefaults()
{
	m_bSegHideMode = false;
}

void	CPlotDataSegHide::CopySettings(const CPlotDataSegHide *src)
{
	DECLARE_MEMBER_SET(SegHide, v);
	DECLARE_MEMBER_SET(SegHideMode, b);
}

void	CPlotDataSegHide::CopyAll(const CPlotDataSegHide *src)
{
	CopySettings(src);
}

void	CPlotDataSegHide::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForPlotDataSegHide);

	DECLARE_SERIAL_MEMBER(SegHide, v);
	DECLARE_SERIAL_MEMBER(SegHideMode, b);
}
