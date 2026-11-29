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

class CPlotDataDrag
{
public:
	CPlotDataDrag();
	virtual ~CPlotDataDrag();

	void	SetDefaults();

	DECLARE_SETTING_FUNCS(CPlotDataDrag);
	DECLARE_MYSERIAL(CPlotDataDrag);

public:
	// for drag and offset
	//double		m_fOffsetX, m_fOffsetY;
	DECLARE_FIELD_GENE_PUB(double, OffsetX, f);
	DECLARE_FIELD_GENE_PUB(double, OffsetY, f);
	DECLARE_FIELD_BOOL_PUB(bool, DragMode, b);
	// for oscilloscope
	DECLARE_FIELD_BOOL_PUB(bool, DragMoved, b);
};

Declare_Namespace_End