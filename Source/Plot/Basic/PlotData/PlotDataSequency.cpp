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

#include "PlotDataSequency.h"

using namespace NsCChart;

CPlotDataSequency::CPlotDataSequency()
{
	SetDefaults();
}

CPlotDataSequency::~CPlotDataSequency()
{

}

void	CPlotDataSequency::SetDefaults()
{
	m_bSequencyConnect = false;
	m_nSequencyLineSize = 1;
	m_nSequencyLineStyle = PS_SOLID;
	m_crSequencyLineColor = RGB(128, 128, 128);
	m_nSequencyAlpha = 255;
	m_bSequencyGradient = true;
}

void	CPlotDataSequency::CopySettings(const CPlotDataSequency *src)
{
	DECLARE_MEMBER_SET(SequencyConnect, b);
	DECLARE_MEMBER_SET(SequencyLineSize, n);
	DECLARE_MEMBER_SET(SequencyLineStyle, n);
	DECLARE_MEMBER_SET(SequencyLineColor, cr);
	DECLARE_MEMBER_SET(SequencyAlpha, n);
	DECLARE_MEMBER_SET(SequencyGradient, b);
}

void	CPlotDataSequency::CopyAll(const CPlotDataSequency *src)
{
	CopySettings(src);
}

void	CPlotDataSequency::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForPlotDataSequency);

	DECLARE_SERIAL_MEMBER(SequencyConnect, b);
	DECLARE_SERIAL_MEMBER(SequencyLineSize, n);
	DECLARE_SERIAL_MEMBER(SequencyLineStyle, n);
	DECLARE_SERIAL_MEMBER(SequencyLineColor, cr);
	DECLARE_SERIAL_MEMBER(SequencyAlpha, n);
	DECLARE_SERIAL_MEMBER(SequencyGradient, b);
}
