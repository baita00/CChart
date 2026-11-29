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

#pragma once

#include "../CChartNameSpace.h"
#include "../MyArchive.h"

Declare_Namespace_CChart

// how the histogram draw start
enum
{
	kHistoFromBottom,
	kHistoFromTop,
	kHistoFromLeft,
	kHistoFromRight,
	
	kHistoModeCount
};

class CPlotDataHisto
{
public:
	CPlotDataHisto();
	virtual	~CPlotDataHisto();
	void		SetDefaults();

	DECLARE_SETTING_FUNCS(CPlotDataHisto);
	DECLARE_MYSERIAL(CPlotDataHisto);
protected:
	DECLARE_FIELD_BOOL_V(bool, Histo, b);
	DECLARE_FIELD_GENE(int, HistoMode, n);
};

Declare_Namespace_End