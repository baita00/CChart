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

#include "ContourPlanes.h"
#include "../../Basic/PlotUtility.h"
#include <algorithm>
using namespace NsCChart;

CPlanes::CPlanes()
{
	SetDefaults();
}

CPlanes::~CPlanes()
{

}

void	CPlanes::SetDefaults()
{
	m_nContourLines = 31;

	m_bPlanesReady = false;
	m_bExponential = false;
}

void	CPlanes::CopySettings(const CPlanes *src)
{
	DECLARE_MEMBER_SET(Planes, v);			// value of contour planes
	DECLARE_MEMBER_SET(ContourLines, n);
	
	DECLARE_MEMBER_SET(Exponential, b);
	DECLARE_MEMBER_SET(PlanesReady, b);
}

void	CPlanes::CopyAll(const CPlanes *src)
{
	CopySettings(src);
}

void	CPlanes::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForPlanes);

	DECLARE_SERIAL_MEMBER(Planes, v);			// value of contour planes
	DECLARE_SERIAL_MEMBER(ContourLines, n);
	
	DECLARE_SERIAL_MEMBER(Exponential, b);
	DECLARE_SERIAL_MEMBER(PlanesReady, b);
}

void CPlanes::ClrPlanes()
{
	m_vPlanes.clear();
	m_nContourLines = 0;
}

void CPlanes::AddPlane(double height)
{
	if(ValInVector(height, m_vPlanes))return;
	m_vPlanes.push_back(height);
	sort(m_vPlanes.rbegin(), m_vPlanes.rend());
	m_nContourLines++;
}
