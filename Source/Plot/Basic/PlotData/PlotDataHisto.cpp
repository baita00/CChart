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

#include "PlotDataHisto.h"

using namespace NsCChart;

CPlotDataHisto::CPlotDataHisto()
{
	SetDefaults();
}

CPlotDataHisto::~CPlotDataHisto()
{

}

void	CPlotDataHisto::SetDefaults()
{
	m_bHisto = false;
	m_nHistoMode = kHistoFromBottom;
}

void	CPlotDataHisto::CopySettings(const CPlotDataHisto *src)
{
	DECLARE_MEMBER_SET(Histo, b);
	DECLARE_MEMBER_SET(HistoMode, n);
}

void	CPlotDataHisto::CopyAll(const CPlotDataHisto *src)
{
	CopySettings(src);
}

void	CPlotDataHisto::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForPlotDataHisto);

	DECLARE_SERIAL_MEMBER(Histo, b);
	DECLARE_SERIAL_MEMBER(HistoMode, n);
}
