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

#include "CChartNameSpace.h"
#include "MyArchive.h"

Declare_Namespace_CChart

class	CGrids
{
public:
	CGrids();
	virtual ~CGrids();

protected:
	void	SetDefaults();

	DECLARE_SETTING_FUNCS(CGrids);
	DECLARE_MYSERIAL(CGrids);
protected:

	DECLARE_FIELD_BOOL_V(bool, MajorHGrids, b);
	DECLARE_FIELD_BOOL_V(bool, MajorVGrids, b);
	DECLARE_FIELD_BOOL_V(bool, MinorHGrids, b);
	DECLARE_FIELD_BOOL_V(bool, MinorVGrids, b);
	DECLARE_FIELD_GENE(COLORREF, MajorGridColor, cr);
	DECLARE_FIELD_GENE(COLORREF, MinorGridColor, cr);
	DECLARE_FIELD_GENE(int, MajorGridLineSize, n);
	DECLARE_FIELD_GENE(int, MinorGridLineSize, n);
	DECLARE_FIELD_GENE(int, MajorGridLineStyle, n);
	DECLARE_FIELD_GENE(int, MinorGridLineStyle, n);

public:
	inline	void			SetMajorGrids(bool bUse){this->m_bMajorHGrids=bUse;this->m_bMajorVGrids=bUse;}
	inline	void			SetMinorGrids(bool bUse){this->m_bMinorHGrids=bUse;this->m_bMinorVGrids=bUse;}
};

Declare_Namespace_End