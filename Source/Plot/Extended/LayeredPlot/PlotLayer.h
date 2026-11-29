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

#ifndef __PLOTLAYER_H_122333444455555__
#define __PLOTLAYER_H_122333444455555__

#include <windows.h>
#include "../../Basic/CChartNameSpace.h"

Declare_Namespace_CChart

class CLayeredPlotImpl;

class CPlotLayer
{
public:
	CPlotLayer(CLayeredPlotImpl *pParent);
	virtual ~CPlotLayer();

	void		SetDefaults();

protected:
	//CLayeredPlotImpl	*m_pParent;
	DECLARE_FIELD_GENE_POINTOR(CLayeredPlotImpl, Parent, p);
};

Declare_Namespace_End

#endif