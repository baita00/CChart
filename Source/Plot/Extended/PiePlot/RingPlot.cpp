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

#include "RingPlot.h"

using namespace NsCChart;

CRingPlot::CRingPlot()
{
	SetDefaults();
}

CRingPlot::~CRingPlot()
{

}

void		CRingPlot::SetDefaults()
{
	m_fInnerRatio = 0.6;
}

void		CRingPlot::CopySettings(const CRingPlot *src)
{
	DECLARE_MEMBER_SET(InnerRatio, f);
}

void		CRingPlot::CopyAll(const CRingPlot *src)
{
	DECLARE_MEMBER_SET(InnerRatio, f);
}

void		CRingPlot::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForRingPlot);

	DECLARE_SERIAL_MEMBER(InnerRatio, f);
}

