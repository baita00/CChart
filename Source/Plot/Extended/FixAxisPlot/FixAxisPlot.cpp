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

#include "FixAxisPlot.h"

using namespace NsCChart;

CFixAxisPlot::CFixAxisPlot()
{
	SetDefaults();
}

CFixAxisPlot::~CFixAxisPlot()
{

}

void		CFixAxisPlot::SetDefaults( )
{
	m_bDualX	=	false;
	m_bDualY	=	false;

	m_nMajorDivsX	=	9;
	m_nMajorDivsY	=	9;
	m_nMinorDivsX	=	5;
	m_nMinorDivsY	=	5;

	m_bShowYScaleOnly	= false;
}

void		CFixAxisPlot::CopySettings(const CFixAxisPlot *src)
{
	DECLARE_MEMBER_SET(DualX, b);
	DECLARE_MEMBER_SET(DualY, b);
	DECLARE_MEMBER_SET(MajorDivsX, n);
	DECLARE_MEMBER_SET(MajorDivsY, n);
	DECLARE_MEMBER_SET(MinorDivsX, n);
	DECLARE_MEMBER_SET(MinorDivsY, n);
	DECLARE_MEMBER_SET(ShowYScaleOnly, b);
}

void		CFixAxisPlot::CopyAll(const CFixAxisPlot *src)
{
	CopySettings(src);
}

void		CFixAxisPlot::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForFixAxisPlot);

	DECLARE_SERIAL_MEMBER(DualX, b);
	DECLARE_SERIAL_MEMBER(DualY, b);
	DECLARE_SERIAL_MEMBER(MajorDivsX, n);
	DECLARE_SERIAL_MEMBER(MajorDivsY, n);
	DECLARE_SERIAL_MEMBER(MinorDivsX, n);
	DECLARE_SERIAL_MEMBER(MinorDivsY, n);
	DECLARE_SERIAL_MEMBER(ShowYScaleOnly, b);
}
