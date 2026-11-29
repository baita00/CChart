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
#include "../PlotUtility.h"

Declare_Namespace_CChart

// how to fill the curve
enum
{
	kDataFillClosed = 0,
	kDataFillFromBottomAxis = 1,
	kDataFillFromTopAxis = 2,
	kDataFillFromLeftAxis = 3,
	kDataFillFromRightAxis = 4,

	kDataFillBellowXBaseline = 5,
	kDataFillAboveXBaseline = 6,
	kDataFillBellowYBaseline = 7,
	kDataFillAboveYBaseline = 8,
	
	kDataFillModeCount
};

class	CPlotDataFill
{
public:
	CPlotDataFill();
	virtual ~CPlotDataFill();

protected:
	void	SetDefaults();
	void	DeleteUsedHandles();

	DECLARE_SETTING_FUNCS(CPlotDataFill);
	DECLARE_MYSERIAL(CPlotDataFill);

protected:
	DECLARE_FIELD_PATTERN(DataFillPattern);

	DECLARE_FIELD_GENE(int, DataFillMode, n);
	DECLARE_FIELD_BOOL_V(bool, DataFill, b);
	DECLARE_FIELD_GENE(int, DataFillBrushType, n);
	DECLARE_FIELD_GENE(COLORREF, DataFillColor, cr);
	DECLARE_FIELD_GENE(COLORREF, DataFillColor0, cr);
	DECLARE_FIELD_GENE(int, DataFillHatchStyle, n);
	DECLARE_FIELD_GENE(int, DataFillAlpha, n);

	DECLARE_FIELD_BOOL_V(bool, DataFillGradient, b);
	DECLARE_FIELD_BOOL_V(bool, DataFillCoverBaseline, b);
};

Declare_Namespace_End
