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
#include "ShareXPlot.h"

using namespace NsCChart;

CShareXPlot::CShareXPlot()
{
	SetDefaults();
}

CShareXPlot::~CShareXPlot()
{

}

void	CShareXPlot::SetDefaults()
{
	m_bShareExact = false;
	m_bOriginRange = true;

	m_bAddupMode = false;
}

void	CShareXPlot::CopySettings(const CShareXPlot *src)
{
	DECLARE_MEMBER_SET(ShareExact, b);
	DECLARE_MEMBER_SET(OriginRange, b);
	DECLARE_MEMBER_SET(AddupMode, b);
}

void	CShareXPlot::CopyAll(const CShareXPlot *src)
{
	CopySettings(src);
}
