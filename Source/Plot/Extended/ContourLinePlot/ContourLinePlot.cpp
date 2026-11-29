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

//#include "stdafx.h"

#include "ContourLinePlot.h"
#include "ListContour.h"
#include <math.h>

using namespace NsCChart;

CContourLinePlot::CContourLinePlot()
{
	SetDefaults();
}

CContourLinePlot::~CContourLinePlot()
{
}

void	CContourLinePlot::SetDefaults()
{
	m_bColorContour = true;
	m_bShowContourPoints = false;
	m_strTitleOfContourPoints = _TEXT("Data Points");

	m_bMouseAddContour = false;

	m_nContourInfoPrecision = 3;
}

void	CContourLinePlot::CopySettings(const CContourLinePlot *src)
{
	CContourBasicPlot::CopySettings(src);

	DECLARE_MEMBER_SET(ColorContour, b);
	DECLARE_MEMBER_SET(ShowContourPoints, b);
	DECLARE_MEMBER_SET(TitleOfContourPoints, str);
	
	DECLARE_MEMBER_SET(MouseAddContour, b);
		
	DECLARE_MEMBER_SET(ContourInfoPrecision, n);
}

void	CContourLinePlot::CopyAll(const CContourLinePlot *src)
{
	CopySettings(src);
}

void	CContourLinePlot::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForContourLinePlot);

	CContourBasicPlot::Serialize(ar);
	
	DECLARE_SERIAL_MEMBER(ColorContour, b);
	DECLARE_SERIAL_MEMBER(ShowContourPoints, b);
	DECLARE_SERIAL_MEMBER(TitleOfContourPoints, str);
	
	DECLARE_SERIAL_MEMBER(MouseAddContour, b);
	
	DECLARE_SERIAL_MEMBER(ContourInfoPrecision, n);
}

int CContourLinePlot::GetNContour()
{
	return CListContour::GetNContour();
}

void CContourLinePlot::SetNContour(int nContour)
{
	if(nContour<=0)return;
	
	CListContour::SetNContour(nContour);
}


void CContourLinePlot::SetContourPrecision(int n)
{
	if( n<=5 )
		return;
	SetFirstGrid((int)pow(2.0, n), (int)pow(2.0,n));
	SetSecondaryGrid((int)pow(2.0, n+3), (int)pow(2.0,n+3));
}