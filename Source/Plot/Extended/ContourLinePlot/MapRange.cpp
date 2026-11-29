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

#include "MapRange.h"
using namespace NsCChart;

CMapRange::CMapRange()
{
	SetDefaults();
}

CMapRange::~CMapRange()
{

}

void	CMapRange::SetDefaults()
{
	m_pfMapRange[0] = 0.0;
	m_pfMapRange[1] = 1.0;
	m_pfMapRange[2] = 0.0; //[FIX H6] original range slots were left uninitialized
	m_pfMapRange[3] = 1.0;
	m_bAutoMapRange = true;
	m_bMapRangeSet = false;
}

void	CMapRange::CopySettings(const CMapRange *src)
{
	memcpy(m_pfMapRange, src->m_pfMapRange, 4*sizeof(double)); //[FIX H6] copy all 4 slots
	DECLARE_MEMBER_SET(AutoMapRange, b);
	DECLARE_MEMBER_SET(MapRangeSet, b);
}

void	CMapRange::CopyAll(const CMapRange *src)
{
	CopySettings(src);
}

void	CMapRange::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForMapRange);

	DECLARE_SERIAL_MEMBER(MapRange[0], pf);
	DECLARE_SERIAL_MEMBER(MapRange[1], pf);
	DECLARE_SERIAL_MEMBER(AutoMapRange, b);
	DECLARE_SERIAL_MEMBER(MapRangeSet, b);
}
