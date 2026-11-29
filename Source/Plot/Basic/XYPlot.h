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
#pragma warning(disable:4786)

#include "CChartNameSpace.h"
#include "MyArchive.h"

Declare_Namespace_CChart

class CXYPlot
{
public:
	CXYPlot();
	virtual	~CXYPlot();

protected:
	void	SetDefaults();

	DECLARE_SETTING_FUNCS(CXYPlot);
	DECLARE_MYSERIAL(CXYPlot);

protected:
	DECLARE_FIELD_BOOL_V(bool, AutoDataColorGeneral, b);
	DECLARE_FIELD_GENE(int, ModeOfSetColors, n);
	DECLARE_FIELD_GENE(COLORREF, LineColor1, cr);
	DECLARE_FIELD_GENE(COLORREF, LineColor2, cr);
	DECLARE_FIELD_BOOL_V(bool, AutoLineStyleGeneral, b);
	DECLARE_FIELD_GENE(int, AutoColorStartIndex, n);
	DECLARE_FIELD_BOOL_V(bool, KeepFormer, b);
	DECLARE_FIELD_BOOL_V(bool, ClipEllipse, b);
	DECLARE_FIELD_GENE(double, HitPrecision, f);
	DECLARE_FIELD_BOOL_V(bool, DrawBasicFirst, b);
public:
	int					m_nSpecial;// for special use, wawa
	void				*m_pSpecial; // for special use, wawa
};

Declare_Namespace_End
