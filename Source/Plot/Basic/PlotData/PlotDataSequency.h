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
#include <windows.h>
#include "../CChartNameSpace.h"
#include "../MyArchive.h"

Declare_Namespace_CChart

class CPlotDataSequency
{
public:
	CPlotDataSequency();
	virtual	~CPlotDataSequency();

	void	SetDefaults();

	DECLARE_SETTING_FUNCS(CPlotDataSequency);
	DECLARE_MYSERIAL(CPlotDataSequency);

	DECLARE_FIELD_BOOL_V(bool, SequencyConnect, b);
	DECLARE_FIELD_GENE(int, SequencyLineSize, n);
	DECLARE_FIELD_GENE(int, SequencyLineStyle, n);
	DECLARE_FIELD_GENE(COLORREF, SequencyLineColor, cr);
	DECLARE_FIELD_GENE(int, SequencyAlpha, n);
	DECLARE_FIELD_BOOL_V(bool, SequencyGradient, b);
};

Declare_Namespace_End
