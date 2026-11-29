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

#ifndef __MULTIPLOT_H_122333444455555__
#define __MULTIPLOT_H_122333444455555__

#include "../../Basic/CChartNameSpace.h"
#include "../../Basic/PlotImpl.h"
#include "SplitPlot.h"

Declare_Namespace_CChart

class CMultiPlot : public CSplitPlotBase, public CSplitCommon<CMultiPlot>
{
public:
	CMultiPlot();
	virtual ~CMultiPlot();

	void	SetDefaults();

	DECLARE_SETTING_FUNCS(CMultiPlot);
	DECLARE_MYSERIAL(CMultiPlot);
	
public:
	vector<CPlotImpl *>	m_vpPlots;

public:
	void			InitPlots(int nCount);

public:
	CPlotImpl		*GetSubPlot(int nIndex);	
	bool			SetSubPlot(CPlotImpl *pSubPlot, int nIndex);
};

Declare_Namespace_End

#endif
