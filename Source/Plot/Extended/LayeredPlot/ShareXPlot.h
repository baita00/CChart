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

#pragma warning(disable:4786)

#include <windows.h>
#include <vector>
using namespace std;

#include "../../Basic/CChartNameSpace.h"

Declare_Namespace_CChart


class CShareXPlot
{
public:
	CShareXPlot();
	virtual ~CShareXPlot();

	void	SetDefaults();

	void		CopySettings(const CShareXPlot *src);
	void		CopyAll(const CShareXPlot *src);
protected:

	DECLARE_FIELD_BOOL_V(bool, ShareExact, b);
	DECLARE_FIELD_BOOL_V(bool, OriginRange, b);
	DECLARE_FIELD_BOOL_V(bool, AddupMode, b);

};

Declare_Namespace_End