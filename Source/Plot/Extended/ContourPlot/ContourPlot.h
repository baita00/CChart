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

class CContourPlot
{
public:
	CContourPlot();
	virtual	~CContourPlot();
protected:
	void	SetDefaults();

	DECLARE_SETTING_FUNCS(CContourPlot);
	DECLARE_MYSERIAL(CContourPlot);

	DECLARE_FIELD_BOOL_V(bool, ContourLineShow, b);
	DECLARE_FIELD_BOOL_V(bool, CloudShow, b);
};

Declare_Namespace_End