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

#include "../../Basic/CChartNameSpace.h"
#include "../../Basic/MyArchive.h"

Declare_Namespace_CChart

class	CXY3DPlot
{
public:
	CXY3DPlot();
	virtual ~CXY3DPlot();

	void		SetDefaults( );

	DECLARE_SETTING_FUNCS(CXY3DPlot);
	DECLARE_MYSERIAL(CXY3DPlot);

protected:
	DECLARE_FIELD_GENE(double, LenZAxis, f);
	DECLARE_FIELD_GENE(double, AngleZAxis, f);

	DECLARE_FIELD_BOOL_V(bool, YZMajorHGrids, b);
	DECLARE_FIELD_BOOL_V(bool, YZMajorVGrids, b);
	DECLARE_FIELD_BOOL_V(bool, YZMinorHGrids, b);
	DECLARE_FIELD_BOOL_V(bool, YZMinorVGrids, b);

	DECLARE_FIELD_BOOL_V(bool, ZXMajorHGrids, b);
	DECLARE_FIELD_BOOL_V(bool, ZXMajorVGrids, b);
	DECLARE_FIELD_BOOL_V(bool, ZXMinorHGrids, b);
	DECLARE_FIELD_BOOL_V(bool, ZXMinorVGrids, b);

public:

};

Declare_Namespace_End