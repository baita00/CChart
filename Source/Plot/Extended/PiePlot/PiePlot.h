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

#ifndef __PIEPLOT_H_122333444455555__
#define __PIEPLOT_H_122333444455555__

#include <windows.h>

#include "../../Basic/CChartNameSpace.h"
#include "../../Basic/MyArchive.h"

Declare_Namespace_CChart

enum
{
	kPieInfoNull,
	kPieInfoRatio,
	kPieInfoValue,
	kPieInfoValueAndRatio,
	kPieInfoCount
};

class	CPiePlot
{
public:
	CPiePlot();
	virtual ~CPiePlot();

	void		SetDefaults();

	DECLARE_SETTING_FUNCS(CPiePlot);
	DECLARE_MYSERIAL(CPiePlot);

public:
	DECLARE_FIELD_GENE(int, MaxPies, n);
	DECLARE_FIELD_GENE(double, Scale, f);
	DECLARE_FIELD_GENE(int, LineSize, n);
	DECLARE_FIELD_GENE(int, LineStyle, n);
	DECLARE_FIELD_GENE(COLORREF, LineColor, cr);
	DECLARE_FIELD_BOOL_V(bool, CircleMode, b);
	DECLARE_FIELD_GENE_REFER(SIZE, Offset, size);
	DECLARE_FIELD_BOOL_V(bool, DragMode, b);
	
	DECLARE_FIELD_GENE_REFER(LOGFONT, PieTitleFont, lf);
	DECLARE_FIELD_BOOL_V(bool, PieTitleShow, b);
	DECLARE_FIELD_BOOL_V(bool, PieInfoShow, b);
	DECLARE_FIELD_GENE(int, PieInfoType, n);
	DECLARE_FIELD_GENE(int, PieTitleRatioPrecision, n);
	DECLARE_FIELD_GENE(double, StartAngle, f);
	DECLARE_FIELD_BOOL_V(bool, ClockWise, b);

	DECLARE_FIELD_BOOL_V(bool, Shadowing, b);
	DECLARE_FIELD_GENE(int, 3DHalfLength, n);
	DECLARE_FIELD_GENE(double, 3DAngle, f);
	DECLARE_FIELD_GENE(COLORREF, ShadowColor, cr);
	DECLARE_FIELD_BOOL_V(bool, 3DStyle, b);
	DECLARE_FIELD_BOOL_V(bool, Split, b); // [FIX M6] Split IS used (m_bSplit in PiePlotImpl.cpp)
};

Declare_Namespace_End

#endif