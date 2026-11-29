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

#include <vector>
#include <windows.h>

#include "../CChartNameSpace.h"
#include "../MyArchive.h"

Declare_Namespace_CChart

class CPlotDataErrorBar
{
public:
	CPlotDataErrorBar();
	virtual	~CPlotDataErrorBar();

	void	SetDefaults();
	DECLARE_SETTING_FUNCS(CPlotDataErrorBar);
	DECLARE_MYSERIAL(CPlotDataErrorBar);

protected:
	// for error bar
	DECLARE_FIELD_BOOL_V(bool, ErrorBarMode, b); /* [FIX PD-D-06] per-instance */
	std::vector<double>	m_vfUBound; /* [FIX PD-D-06] */
	std::vector<double>	m_vfLBound; /* [FIX PD-D-06] */
	DECLARE_FIELD_GENE(int, ErrorBarLineSize, n);
	DECLARE_FIELD_GENE(int, ErrorBarLineStyle, n);
	DECLARE_FIELD_BOOL_V(bool, ErrorBarSameColor, b);
	DECLARE_FIELD_GENE(COLORREF, ErrorBarLineColor, cr);
	DECLARE_FIELD_GENE(int, ErrorBarHeadHalfLen, n);
public:
	inline	std::vector<double>	&GetUBound(){return this->m_vfUBound;}
	inline	void	SetUBound(std::vector<double> vub){this->m_vfUBound.clear(); this->m_vfUBound = vub;}
	inline	std::vector<double>	&GetLBound(){return this->m_vfLBound;}
	inline	void	SetLBound(std::vector<double> vlb){this->m_vfLBound.clear(); this->m_vfLBound = vlb;}

};

Declare_Namespace_End