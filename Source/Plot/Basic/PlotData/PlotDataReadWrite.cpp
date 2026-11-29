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

#include "PlotDataReadWrite.h"
using namespace NsCChart;

CPlotDataReadWrite::CPlotDataReadWrite()
{
	SetDefaults();
}

CPlotDataReadWrite::~CPlotDataReadWrite()
{

}

void	CPlotDataReadWrite::SetDefaults()
{
	m_bSaveTimeFormat = false;
}

void	CPlotDataReadWrite::CopySettings(const CPlotDataReadWrite *src)
{
	DECLARE_MEMBER_SET(SaveTimeFormat, b);
}

void	CPlotDataReadWrite::CopyAll(const CPlotDataReadWrite *src)
{
	CopySettings(src);
}

void	CPlotDataReadWrite::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_MEMBER(SaveTimeFormat, b);
}

