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

#include "PlotDataDrag.h"

using namespace NsCChart;

CPlotDataDrag::CPlotDataDrag()
{
	SetDefaults();
}

CPlotDataDrag::~CPlotDataDrag()
{

}

void	CPlotDataDrag::SetDefaults()
{
	m_bDragMode = false;
	m_fOffsetX = 0.0;
	m_fOffsetY = 0.0;

	// for oscilloscope
	m_bDragMoved = false;
}

void	CPlotDataDrag::CopySettings(const CPlotDataDrag *src)
{
	DECLARE_MEMBER_SET(OffsetX, f);
	DECLARE_MEMBER_SET(OffsetY, f);
	DECLARE_MEMBER_SET(DragMode, b);
	DECLARE_MEMBER_SET(DragMoved, b);
}

void	CPlotDataDrag::CopyAll(const CPlotDataDrag *src)
{
	CopySettings(src);
}

void	CPlotDataDrag::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForPlotDataDrag);

	DECLARE_SERIAL_MEMBER(OffsetX, f);
	DECLARE_SERIAL_MEMBER(OffsetY, f);
	DECLARE_SERIAL_MEMBER(DragMode, b);
	DECLARE_SERIAL_MEMBER(DragMoved, b);
}
