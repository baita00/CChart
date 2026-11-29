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

#include "PlotDataFill.h"
#include "../Plot.h"

using namespace NsCChart;

CPlotDataFill::CPlotDataFill() : m_hDataFillPattern(NULL)
{
	SetDefaults();
}

CPlotDataFill::~CPlotDataFill()
{
	DeleteUsedHandles();
}

void	CPlotDataFill::SetDefaults()
{
	m_nDataFillMode = kDataFillFromBottomAxis;
	m_bDataFill = false;
	m_nDataFillBrushType = kBrushSolid;
	m_crDataFillColor = RGB(240,240,168);
	m_crDataFillColor0 = RGB(228, 228, 228);
	m_nDataFillHatchStyle = HS_CROSS;
	if(m_hDataFillPattern)
	{
		DeleteObject(m_hDataFillPattern);
		m_hDataFillPattern = NULL;
	}
	
	m_nDataFillAlpha = 255;

	m_bDataFillGradient = false;

	m_bDataFillCoverBaseline = false;
}

void	CPlotDataFill::DeleteUsedHandles()
{
	if(m_hDataFillPattern)
	{
		DeleteObject(m_hDataFillPattern);
	}
	m_hDataFillPattern = 0;
}

void	CPlotDataFill::CopySettings(const CPlotDataFill *src)
{
	DECLARE_MEMBER_SET_HBITMAP(DataFillPattern, h);
	
	DECLARE_MEMBER_SET(DataFillMode, n);
	DECLARE_MEMBER_SET(DataFill, b);
	DECLARE_MEMBER_SET(DataFillBrushType, n);
	DECLARE_MEMBER_SET(DataFillColor, cr);
	DECLARE_MEMBER_SET(DataFillColor0, cr);
	DECLARE_MEMBER_SET(DataFillHatchStyle, n);
	DECLARE_MEMBER_SET(DataFillAlpha, n);

	DECLARE_MEMBER_SET(DataFillGradient, b);
	DECLARE_MEMBER_SET(DataFillCoverBaseline, b); /* [FIX PD-C-01] */
}

void	CPlotDataFill::CopyAll(const CPlotDataFill *src)
{
	CopySettings(src);
}

void	CPlotDataFill::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForPlotDataFill);

	ar.SetCurName(_TEXT("PlotDataFill_Pattern_1.bmp"));
	DECLARE_SERIAL_MEMBER(DataFillPattern, h);
	
	DECLARE_SERIAL_MEMBER(DataFillMode, n);
	DECLARE_SERIAL_MEMBER(DataFill, b);
	DECLARE_SERIAL_MEMBER(DataFillBrushType, n);
	DECLARE_SERIAL_MEMBER(DataFillColor, cr);
	DECLARE_SERIAL_MEMBER(DataFillColor0, cr);
	DECLARE_SERIAL_MEMBER(DataFillHatchStyle, n);
	DECLARE_SERIAL_MEMBER(DataFillAlpha, n);

	DECLARE_SERIAL_MEMBER(DataFillGradient, b);
}
