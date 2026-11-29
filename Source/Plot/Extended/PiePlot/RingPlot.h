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

#ifndef __RINGPLOT_H_122333444455555__
#define __RINGPLOT_H_122333444455555__

#include "../../Basic/CChartNameSpace.h"
#include "../../Basic/MyArchive.h"

Declare_Namespace_CChart

class	CRingPlot
{
public:
	CRingPlot();
	virtual ~CRingPlot();

	void		SetDefaults();
	DECLARE_SETTING_FUNCS(CRingPlot);
	DECLARE_MYSERIAL(CRingPlot);

	DECLARE_FIELD_GENE(double, InnerRatio, f);
};

Declare_Namespace_End

#endif