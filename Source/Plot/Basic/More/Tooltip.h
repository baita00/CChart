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
#include "../MyString.h"
#include <windows.h>

Declare_Namespace_CChart

class	CTooltip
{
public:
	CTooltip();
	virtual	~CTooltip();

	void	SetDefaults();

	DECLARE_SETTING_FUNCS(CTooltip);
	DECLARE_MYSERIAL(CTooltip);

public:
	bool				m_bShowTooltip;
	POINT				m_pointTooltip;
	tstring				m_strTooltip;

protected:
	DECLARE_FIELD_GENE_REFER(LOGFONT, TooltipFont, lf);
	DECLARE_FIELD_GENE(COLORREF, Tooltip, cr);
	DECLARE_FIELD_BOOL_V(bool, TooltipRectShow, b);
	DECLARE_FIELD_GENE(COLORREF, TooltipRect, cr);
	DECLARE_FIELD_GENE(int, TooltipRectLineSize, n);
	DECLARE_FIELD_GENE(int, TooltipRectLineStyle, n);
	DECLARE_FIELD_GENE_CONSTREFER(tstring, TooltipTimeFmt, str);

};

Declare_Namespace_End