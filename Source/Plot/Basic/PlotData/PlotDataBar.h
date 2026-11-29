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

class	CPlotDataBar
{
public:
	CPlotDataBar();
	virtual ~CPlotDataBar();

protected:
	void	SetDefaults();

	DECLARE_SETTING_FUNCS(CPlotDataBar);
	DECLARE_MYSERIAL(CPlotDataBar);

	DECLARE_FIELD_BOOL_V(bool, DataBarShow, b);
	DECLARE_FIELD_GENE(int, DataBarBase, n);
	DECLARE_FIELD_GENE(int, DataBarLineSize, n);
	DECLARE_FIELD_GENE(int, DataBarLineStyle, n);
	DECLARE_FIELD_BOOL_V(bool, DataBarSameColor, b);
	DECLARE_FIELD_GENE(int, DataBarOffset, n);
	DECLARE_FIELD_GENE(COLORREF, DataBarLineColor, cr);
	DECLARE_FIELD_GENE(int, DataBarAlpha, n);
	DECLARE_FIELD_BOOL_V(bool, DataBarBiColor, b);
	DECLARE_FIELD_GENE(COLORREF, DataBarLineColor2, cr);
	DECLARE_FIELD_GENE(int, DataBarAlpha2, n);
	DECLARE_FIELD_BOOL_V(bool, DataBarRectangle, b);
	DECLARE_FIELD_BOOL_V(bool, DataBarWidthFlexible, b);
	DECLARE_FIELD_GENE(double, DataBarWidthRatio, f);
public:
	virtual	bool		BarsDivide(int i) = 0;
};

Declare_Namespace_End