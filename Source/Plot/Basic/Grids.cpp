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

#include "Grids.h"

using namespace NsCChart;

CGrids::CGrids()
{
	SetDefaults();
}

CGrids::~CGrids()
{

}

void	CGrids::SetDefaults()
{
	m_bMajorHGrids = false;
	m_bMajorVGrids = false;
	m_bMinorHGrids = false;
	m_bMinorVGrids = false;

	m_crMajorGridColor = RGB( 165, 165, 165 );
	m_crMinorGridColor = RGB( 235, 235, 235 );
	
	m_nMajorGridLineSize = 1;
	m_nMinorGridLineSize = 1;
	
	m_nMajorGridLineStyle = PS_DASH;
	m_nMinorGridLineStyle = PS_DASH;
}

void	CGrids::CopySettings(const CGrids *src)
{
	DECLARE_MEMBER_SET(MajorHGrids, b);
	DECLARE_MEMBER_SET(MajorVGrids, b);
	DECLARE_MEMBER_SET(MinorHGrids, b);
	DECLARE_MEMBER_SET(MinorVGrids, b);
	DECLARE_MEMBER_SET(MajorGridColor, cr);
	DECLARE_MEMBER_SET(MinorGridColor, cr);
	DECLARE_MEMBER_SET(MajorGridLineSize, n);
	DECLARE_MEMBER_SET(MinorGridLineSize, n);
	DECLARE_MEMBER_SET(MajorGridLineStyle, n);
	DECLARE_MEMBER_SET(MinorGridLineStyle, n);
}

void	CGrids::CopyAll(const CGrids *src)
{
	CopySettings(src);
}

void	CGrids::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForGrids);

	DECLARE_SERIAL_MEMBER(MajorHGrids, b);
	DECLARE_SERIAL_MEMBER(MajorVGrids, b);
	DECLARE_SERIAL_MEMBER(MinorHGrids, b);
	DECLARE_SERIAL_MEMBER(MinorVGrids, b);
	DECLARE_SERIAL_MEMBER(MajorGridColor, cr);
	DECLARE_SERIAL_MEMBER(MinorGridColor, cr);
	DECLARE_SERIAL_MEMBER(MajorGridLineSize, n);
	DECLARE_SERIAL_MEMBER(MinorGridLineSize, n);
	DECLARE_SERIAL_MEMBER(MajorGridLineStyle, n);
	DECLARE_SERIAL_MEMBER(MinorGridLineStyle, n);
}