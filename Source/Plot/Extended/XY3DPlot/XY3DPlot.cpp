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

#include "XY3DPlot.h"

using namespace NsCChart;

CXY3DPlot::CXY3DPlot()
{
	SetDefaults();
}

CXY3DPlot::~CXY3DPlot()
{
	
}

void		CXY3DPlot::SetDefaults( )
{
	m_fLenZAxis		=	150.0;
	m_fAngleZAxis	=	30.0;

	m_bYZMajorHGrids	=	true;
	m_bYZMajorVGrids	=	true;
	m_bYZMinorHGrids	=	false;
	m_bYZMinorVGrids	=	false;

	m_bZXMajorHGrids	=	true;
	m_bZXMajorVGrids	=	true;
	m_bZXMinorHGrids	=	false;
	m_bZXMinorVGrids	=	false;
}

void		CXY3DPlot::CopySettings(const CXY3DPlot *src)
{
	DECLARE_MEMBER_SET(LenZAxis, f);
	DECLARE_MEMBER_SET(AngleZAxis, f);
	
	DECLARE_MEMBER_SET(YZMajorHGrids, b);
	DECLARE_MEMBER_SET(YZMajorVGrids, b);
	DECLARE_MEMBER_SET(YZMinorHGrids, b);
	DECLARE_MEMBER_SET(YZMinorVGrids, b);
	
	DECLARE_MEMBER_SET(ZXMajorHGrids, b);
	DECLARE_MEMBER_SET(ZXMajorVGrids, b);
	DECLARE_MEMBER_SET(ZXMinorHGrids, b);
	DECLARE_MEMBER_SET(ZXMinorVGrids, b);
}

void		CXY3DPlot::CopyAll(const CXY3DPlot *src)
{
	CopySettings(src);
}

void		CXY3DPlot::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForXY3DPlot);

	DECLARE_SERIAL_MEMBER(LenZAxis, f);
	DECLARE_SERIAL_MEMBER(AngleZAxis, f);
	
	DECLARE_SERIAL_MEMBER(YZMajorHGrids, b);
	DECLARE_SERIAL_MEMBER(YZMajorVGrids, b);
	DECLARE_SERIAL_MEMBER(YZMinorHGrids, b);
	DECLARE_SERIAL_MEMBER(YZMinorVGrids, b);
	
	DECLARE_SERIAL_MEMBER(ZXMajorHGrids, b);
	DECLARE_SERIAL_MEMBER(ZXMajorVGrids, b);
	DECLARE_SERIAL_MEMBER(ZXMinorHGrids, b);
	DECLARE_SERIAL_MEMBER(ZXMinorVGrids, b);
}
