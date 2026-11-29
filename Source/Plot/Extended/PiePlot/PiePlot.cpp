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

//#include "StdAfx.h"
#include "PiePlot.h"
#include <tchar.h>

using namespace NsCChart;

CPiePlot::CPiePlot()
{
	SetDefaults();
}

CPiePlot::~CPiePlot()
{

}

void	CPiePlot::SetDefaults()
{
	m_nMaxPies = 10;
	m_fScale = 0.9;
	m_nLineSize = 1;
	m_nLineStyle = PS_SOLID;
	m_crLineColor = RGB(128,168,128);
	m_bCircleMode = false;

	m_bPieTitleShow = true;
	m_bPieInfoShow = true;
	m_nPieInfoType = kPieInfoRatio;
	m_nPieTitleRatioPrecision = 3;
	m_fStartAngle = 90.0;
	m_bClockWise = false;

	m_bShadowing = false;
	m_n3DHalfLength = 2;
	m_f3DAngle = 90.0;
	m_crShadowColor = RGB(128,128,128);
	m_b3DStyle = false;
	m_bSplit = false;

	SIZE offset={0,0};
	m_sizeOffset = offset;
	m_bDragMode = false;

	HFONT	hFont=CreateFont(24, 0, 0, 0, FW_BOLD, FALSE, FALSE, 0,
		ANSI_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, DEFAULT_PITCH | FF_ROMAN, _TEXT("Arial") );
	GetObject(hFont,sizeof(LOGFONT),&m_lfPieTitleFont);
	DeleteObject(hFont);
}

void	CPiePlot::CopySettings(const CPiePlot *src)
{
	DECLARE_MEMBER_SET(MaxPies, n);
	DECLARE_MEMBER_SET(Scale, f);
	DECLARE_MEMBER_SET(LineSize, n);
	DECLARE_MEMBER_SET(LineStyle, n);
	DECLARE_MEMBER_SET(LineColor, cr);
	DECLARE_MEMBER_SET(CircleMode, b);
	DECLARE_MEMBER_SET(Offset, size);
	DECLARE_MEMBER_SET(DragMode, b);
	
	DECLARE_MEMBER_SET(PieTitleFont, lf);
	DECLARE_MEMBER_SET(PieTitleShow, b);
	DECLARE_MEMBER_SET(PieInfoShow, b);
	DECLARE_MEMBER_SET(PieInfoType, n);
	DECLARE_MEMBER_SET(PieTitleRatioPrecision, n);
	DECLARE_MEMBER_SET(StartAngle, f);
	DECLARE_MEMBER_SET(ClockWise, b);
	
	DECLARE_MEMBER_SET(Shadowing, b);
	DECLARE_MEMBER_SET(3DHalfLength, n);
	DECLARE_MEMBER_SET(3DAngle, f);
	DECLARE_MEMBER_SET(ShadowColor, cr);
	DECLARE_MEMBER_SET(3DStyle, b);
	DECLARE_MEMBER_SET(Split, b);
}

void	CPiePlot::CopyAll(const CPiePlot *src)
{
	CopySettings(src);
}

void	CPiePlot::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForPiePlot);
	
	DECLARE_SERIAL_MEMBER(MaxPies, n);
	DECLARE_SERIAL_MEMBER(Scale, f);
	DECLARE_SERIAL_MEMBER(LineSize, n);
	DECLARE_SERIAL_MEMBER(LineStyle, n);
	DECLARE_SERIAL_MEMBER(LineColor, cr);
	DECLARE_SERIAL_MEMBER(CircleMode, b);
	DECLARE_SERIAL_MEMBER(Offset, size);
	DECLARE_SERIAL_MEMBER(DragMode, b);
	
	DECLARE_SERIAL_MEMBER(PieTitleFont, lf);
	DECLARE_SERIAL_MEMBER(PieTitleShow, b);
	DECLARE_SERIAL_MEMBER(PieInfoShow, b);
	DECLARE_SERIAL_MEMBER(PieInfoType, n);
	DECLARE_SERIAL_MEMBER(PieTitleRatioPrecision, n);
	DECLARE_SERIAL_MEMBER(StartAngle, f);
	DECLARE_SERIAL_MEMBER(ClockWise, b);
	
	DECLARE_SERIAL_MEMBER(Shadowing, b);
	DECLARE_SERIAL_MEMBER(3DHalfLength, n);
	DECLARE_SERIAL_MEMBER(3DAngle, f);
	DECLARE_SERIAL_MEMBER(ShadowColor, cr);
	DECLARE_SERIAL_MEMBER(3DStyle, b);
	DECLARE_SERIAL_MEMBER(Split, b);
}
