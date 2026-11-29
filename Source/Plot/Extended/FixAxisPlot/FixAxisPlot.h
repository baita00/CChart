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
#include "../../Basic/CChartNameSpace.h"
#include "../../Basic/MyArchive.h"

Declare_Namespace_CChart

class	CFixAxisPlot
{
public:
	CFixAxisPlot();
	virtual ~CFixAxisPlot();

	void		SetDefaults( );

	DECLARE_SETTING_FUNCS(CFixAxisPlot);
	DECLARE_MYSERIAL(CFixAxisPlot);

protected:
	DECLARE_FIELD_BOOL_V(bool, DualX, b);
	DECLARE_FIELD_BOOL_V(bool, DualY, b);
	DECLARE_FIELD_GENE(int, MajorDivsX, n);
	DECLARE_FIELD_GENE(int, MajorDivsY, n);
	DECLARE_FIELD_GENE(int, MinorDivsX, n);
	DECLARE_FIELD_GENE(int, MinorDivsY, n);
	DECLARE_FIELD_BOOL_V(bool, ShowYScaleOnly, b);
};

Declare_Namespace_End
