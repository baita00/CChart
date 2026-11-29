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

#include "PlotDataInterConnect.h"

using namespace NsCChart;

CPlotDataInterConnect::CPlotDataInterConnect()
{
	SetDefaults();
}

CPlotDataInterConnect::~CPlotDataInterConnect()
{

}

void	CPlotDataInterConnect::SetDefaults()
{
	m_bInterConnect = false;
	m_nInterConnectLineSize = 1;
	m_nInterConnectLineStyle = PS_DASH;
	m_crInterConnectLineColor = RGB(128, 128, 128);
	m_nInterConnectAlpha = 255;
}

void	CPlotDataInterConnect::CopySettings(const CPlotDataInterConnect *src)
{
	DECLARE_MEMBER_SET(InterConnect, b);
	DECLARE_MEMBER_SET(InterConnectLineSize, n);
	DECLARE_MEMBER_SET(InterConnectLineStyle, n);
	DECLARE_MEMBER_SET(InterConnectLineColor, cr);
	DECLARE_MEMBER_SET(InterConnectAlpha, n);
}

void	CPlotDataInterConnect::CopyAll(const CPlotDataInterConnect *src)
{
	CopySettings(src);
}

void	CPlotDataInterConnect::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForPlotDataInterConnect);

	DECLARE_SERIAL_MEMBER(InterConnect, b);
	DECLARE_SERIAL_MEMBER(InterConnectLineSize, n);
	DECLARE_SERIAL_MEMBER(InterConnectLineStyle, n);
	DECLARE_SERIAL_MEMBER(InterConnectLineColor, cr);
	DECLARE_SERIAL_MEMBER(InterConnectAlpha, n);
}
