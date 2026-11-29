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

#include "WaterfallPlot.h"

using namespace NsCChart;

CWaterfallPlot::CWaterfallPlot()
{
	SetDefaults();
}

CWaterfallPlot::~CWaterfallPlot()
{
	
}

void		CWaterfallPlot::SetDefaults( )
{
}

void		CWaterfallPlot::CopySettings( const CWaterfallPlot *src )
{
}

void		CWaterfallPlot::CopyAll( const CWaterfallPlot *src )
{
}

void		CWaterfallPlot::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForWaterfallPlot);
}
