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

#ifndef __COUNTOURLINEPLOT_H_122333444455555__
#define __COUNTOURLINEPLOT_H_122333444455555__

#include <windows.h>
#include "../../Basic/CChartNameSpace.h"
#include "../../Basic/MyArchive.h"
#include "../../Basic/MyString.h"

#pragma warning(disable:4786)
#include "ContourBasicPlot.h"

Declare_Namespace_CChart
//
//class CListContour;

class CContourLinePlot : virtual public CContourBasicPlot
{
public:
	CContourLinePlot();
	virtual ~CContourLinePlot();

	void		SetDefaults();

	DECLARE_SETTING_FUNCS(CContourLinePlot);
	DECLARE_MYSERIAL(CContourLinePlot);

	DECLARE_FIELD_BOOL_V(bool, ColorContour, b)
	DECLARE_FIELD_BOOL_V(bool, ShowContourPoints, b)
	DECLARE_FIELD_GENE_CONSTREFER(tstring, TitleOfContourPoints, str)

	DECLARE_FIELD_BOOL_V(bool, MouseAddContour, b)

	DECLARE_FIELD_GENE(int, ContourInfoPrecision, n);

public:
	int		GetNContour();
	void	SetNContour(int nContour);

	void	SetContourPrecision(int n);

	inline	int		GetInitSteps(){return GetNContour();}
};

Declare_Namespace_End

#endif