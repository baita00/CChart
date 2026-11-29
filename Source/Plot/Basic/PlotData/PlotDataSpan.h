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

#include <vector>
#include <algorithm>

#include <windows.h>

Declare_Namespace_CChart

class	CPlotDataSpan
{
public:
	CPlotDataSpan();
	virtual	~CPlotDataSpan();

protected:
	void	SetDefaults();

	DECLARE_SETTING_FUNCS(CPlotDataSpan);
	DECLARE_MYSERIAL(CPlotDataSpan);

protected:
	double		m_fSpan[2];
	COLORREF	m_crSpan[2];
	DECLARE_FIELD_BOOL_V(bool, SpanMode, b);
	DECLARE_FIELD_BOOL_V(bool, SpanHorizontal, b);
	DECLARE_FIELD_BOOL_V(bool, SpanBkgnd, b);

public:

	inline	double*		GetSpan(){return this->m_fSpan;}
	inline	void		SetSpan(double val){this->m_fSpan[0] = this->m_fSpan[1] = val; }

	inline	double		GetSpanLower(){return this->m_fSpan[0];}
	inline	void		SetSpanLower(double val){this->m_fSpan[0] = val;}
	inline	double		GetSpanUpper(){return this->m_fSpan[1];}
	inline	void		SetSpanUpper(double val){this->m_fSpan[1] = val;}

	inline	void		SetSpanColor(COLORREF cr){this->m_crSpan[0] = this->m_crSpan[1] = cr;}
	inline	COLORREF	GetSpanColorLower(){return this->m_crSpan[0];}
	inline	void		SetSpanColorLower(COLORREF cr){this->m_crSpan[0] = cr;}
	inline	COLORREF	GetSpanColorUpper(){return this->m_crSpan[1];}
	inline	void		SetSpanColorUpper(COLORREF cr){this->m_crSpan[1] = cr;}
};

Declare_Namespace_End
