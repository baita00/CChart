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

class CPlotDataReadWrite
{
public:
	CPlotDataReadWrite();
	virtual ~CPlotDataReadWrite();

protected:
	void	SetDefaults();
	
	DECLARE_SETTING_FUNCS(CPlotDataReadWrite);
	DECLARE_MYSERIAL(CPlotDataReadWrite);

	DECLARE_FIELD_BOOL_V(bool, SaveTimeFormat, b);
};


Declare_Namespace_End