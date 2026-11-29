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

//#include "StdAfx.h"
#include "StemPlot.h"
#include "../../Basic/PlotUtility.h"

using namespace NsCChart;

CStemPlot::CStemPlot()
{
	SetDefaults();
}

CStemPlot::~CStemPlot()
{

}

void	CStemPlot::SetDefaults()
{
	m_nStemBase = kStemBaseBottom;

	m_nMaxSeries = 10;
	m_nMaxSeriesLen = 100;
	m_fRatioOccupy = 0.4;
	m_bAddUpMode = false;

	m_b3DStem = false;
	m_f3DStemThick = 15;
	m_f3DStemAngle = 45;

	m_bForceYZeroStart = true;
	m_crStemEdgeColor = RGB(100, 100, 100);

	m_vstrLabels.resize(m_nMaxSeriesLen);

// 	m_bShowValOnTop = false;
// 	m_bValOutOfBar = true;
// 	HFONT hfont=(HFONT)GetStockObject(DEFAULT_GUI_FONT);
// 	if (hfont!=NULL)
// 	{
// 		::GetObject(hfont, sizeof(LOGFONT), &m_lfLogFontValOnTop);
// 		::DeleteObject(hfont);
// 	}

	m_bDeltaMode = false;
	m_bDeltaModeLastBack = true;
}

void	CStemPlot::CopySettings(const CStemPlot *src)
{
	DECLARE_MEMBER_SET(StemBase, n);
	DECLARE_MEMBER_SET(MaxSeries, n);
	DECLARE_MEMBER_SET(MaxSeriesLen, n);
	DECLARE_MEMBER_SET(RatioOccupy, f);
	DECLARE_MEMBER_SET(AddUpMode, b);
	DECLARE_MEMBER_SET(3DStem, b);
	DECLARE_MEMBER_SET(3DStemThick, f);
	DECLARE_MEMBER_SET(3DStemAngle, f);
	DECLARE_MEMBER_SET(ForceYZeroStart, b);
	DECLARE_MEMBER_SET(StemEdgeColor, cr);
	DECLARE_MEMBER_SET(Labels, vstr);
// 	DECLARE_MEMBER_SET(ShowValOnTop, b);
// 	DECLARE_MEMBER_SET(ValOutOfBar, b);
// 	DECLARE_MEMBER_SET(LogFontValOnTop, lf);
	
	DECLARE_MEMBER_SET(DeltaMode, b);
	DECLARE_MEMBER_SET(DeltaModeLastBack, b);
}

void	CStemPlot::CopyAll(const CStemPlot *src)
{
	CopySettings(src);
}

void	CStemPlot::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForStemPlot);

	DECLARE_SERIAL_MEMBER(StemBase, n);
	DECLARE_SERIAL_MEMBER(MaxSeries, n);
	DECLARE_SERIAL_MEMBER(MaxSeriesLen, n);
	DECLARE_SERIAL_MEMBER(RatioOccupy, f);
	DECLARE_SERIAL_MEMBER(AddUpMode, b);
	DECLARE_SERIAL_MEMBER(3DStem, b);
	DECLARE_SERIAL_MEMBER(3DStemThick, f);
	DECLARE_SERIAL_MEMBER(3DStemAngle, f);
	DECLARE_SERIAL_MEMBER(ForceYZeroStart, b);
	DECLARE_SERIAL_MEMBER(StemEdgeColor, cr);
	DECLARE_SERIAL_MEMBER(Labels, vstr);
	// 	DECLARE_SERIAL_MEMBER(ShowValOnTop, b);
	// 	DECLARE_SERIAL_MEMBER(ValOutOfBar, b);
	// 	DECLARE_SERIAL_MEMBER(LogFontValOnTop, lf);
}
