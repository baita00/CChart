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

class CPlotDataInterConnect
{
public:
	CPlotDataInterConnect();
	virtual	~CPlotDataInterConnect();

	void	SetDefaults();

	DECLARE_SETTING_FUNCS(CPlotDataInterConnect);
	DECLARE_MYSERIAL(CPlotDataInterConnect);

	DECLARE_FIELD_BOOL_V(bool, InterConnect, b);
	DECLARE_FIELD_GENE(int, InterConnectLineSize, n);
	DECLARE_FIELD_GENE(int, InterConnectLineStyle, n);
	DECLARE_FIELD_GENE(COLORREF, InterConnectLineColor, cr);
	DECLARE_FIELD_GENE(int, InterConnectAlpha, n);
};

Declare_Namespace_End
