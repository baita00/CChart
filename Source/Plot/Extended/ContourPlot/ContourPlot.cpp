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

#include "ContourPlot.h"

using namespace NsCChart;

CContourPlot::CContourPlot()
{
	SetDefaults();
}

CContourPlot::~CContourPlot()
{

}

void	CContourPlot::SetDefaults()
{
	m_bContourLineShow = true;
	m_bCloudShow = true;
}

void	CContourPlot::CopySettings(const CContourPlot *src)
{
	DECLARE_MEMBER_SET(ContourLineShow, b);
	DECLARE_MEMBER_SET(CloudShow, b);
}

void	CContourPlot::CopyAll(const CContourPlot *src)
{
	CopySettings(src);
}

void	CContourPlot::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForContourPlot);

	DECLARE_SERIAL_MEMBER(ContourLineShow, b);
	DECLARE_SERIAL_MEMBER(CloudShow, b);
}
