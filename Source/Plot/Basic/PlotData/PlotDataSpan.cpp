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

#include "PlotDataSpan.h"

Declare_Namespace_CChart


CPlotDataSpan::CPlotDataSpan()
{
	SetDefaults();
}

CPlotDataSpan::~CPlotDataSpan()
{

}

void	CPlotDataSpan::SetDefaults()
{
	m_bSpanMode = false;
	m_bSpanHorizontal = false;
	m_fSpan[0] = m_fSpan[1] = 0.0;
	m_crSpan[0] = m_crSpan[1] = RGB(128, 128, 128);
	m_bSpanBkgnd = true;
}

void	CPlotDataSpan::CopySettings(const CPlotDataSpan *src)
{
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
	memcpy_s(m_fSpan, 2*sizeof(double), src->m_fSpan, 2*sizeof(double));
	memcpy_s(m_crSpan, 2*sizeof(COLORREF), src->m_crSpan, 2*sizeof(COLORREF));
#else
	memcpy(m_fSpan, src->m_fSpan, 2*sizeof(double));
	memcpy(m_crSpan, src->m_crSpan, 2*sizeof(COLORREF));
#endif
	DECLARE_MEMBER_SET(SpanMode, b);
	DECLARE_MEMBER_SET(SpanHorizontal, b);
	DECLARE_MEMBER_SET(SpanBkgnd, b);
}

void	CPlotDataSpan::CopyAll(const CPlotDataSpan *src)
{
	CopySettings(src);
}

void	CPlotDataSpan::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForPlotDataSpan);

	DECLARE_SERIAL_MEMBER(Span[0], f);
	DECLARE_SERIAL_MEMBER(Span[1], f);
	DECLARE_SERIAL_MEMBER(Span[0], cr);
	DECLARE_SERIAL_MEMBER(Span[1], cr);

	DECLARE_SERIAL_MEMBER(SpanMode, b);
	DECLARE_SERIAL_MEMBER(SpanHorizontal, b);
	DECLARE_SERIAL_MEMBER(SpanBkgnd, b);
}

Declare_Namespace_End