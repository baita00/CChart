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
#pragma warning(disable:4786)
#include "MyDeclares.h"
#include "XYPlot.h"

using namespace NsCChart;

CXYPlot::CXYPlot()
{
	SetDefaults();
}

CXYPlot::~CXYPlot()
{
	
}

void	CXYPlot::SetDefaults()
{	
	m_bAutoDataColorGeneral = true;
	m_nModeOfSetColors = kSetColorFromTable;
	m_crLineColor1		= RGB(0,0,255);
	m_crLineColor2		= RGB(255,0,0);
	m_bAutoLineStyleGeneral = true;
	m_nAutoColorStartIndex = 0;

	m_bKeepFormer = true;

	m_fHitPrecision = 128;

	m_bClipEllipse = false;

	m_bDrawBasicFirst = true;
}

void	CXYPlot::CopySettings(const CXYPlot *src)
{
	DECLARE_MEMBER_SET(AutoDataColorGeneral, b);
	DECLARE_MEMBER_SET(ModeOfSetColors, n);
	DECLARE_MEMBER_SET(LineColor1, cr);
	DECLARE_MEMBER_SET(LineColor2, cr);
	DECLARE_MEMBER_SET(AutoLineStyleGeneral, b);
	DECLARE_MEMBER_SET(AutoColorStartIndex, n);
	DECLARE_MEMBER_SET(KeepFormer, b);
	DECLARE_MEMBER_SET(ClipEllipse, b);
	DECLARE_MEMBER_SET(HitPrecision, f);
	DECLARE_MEMBER_SET(Special, n);
	DECLARE_MEMBER_SET(DrawBasicFirst, b);
}

void	CXYPlot::CopyAll(const CXYPlot *src)
{
	CopySettings(src);
}

void	CXYPlot::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForXYPlot);

	DECLARE_SERIAL_MEMBER(AutoDataColorGeneral, b);
	DECLARE_SERIAL_MEMBER(ModeOfSetColors, n);
	DECLARE_SERIAL_MEMBER(LineColor1, cr);
	DECLARE_SERIAL_MEMBER(LineColor2, cr);
	DECLARE_SERIAL_MEMBER(AutoLineStyleGeneral, b);
	DECLARE_SERIAL_MEMBER(AutoColorStartIndex, n);
	DECLARE_SERIAL_MEMBER(KeepFormer, b);
	DECLARE_SERIAL_MEMBER(ClipEllipse, b);
	DECLARE_SERIAL_MEMBER(HitPrecision, f);
	DECLARE_SERIAL_MEMBER(Special, n);
	DECLARE_SERIAL_MEMBER(DrawBasicFirst, b);
}
