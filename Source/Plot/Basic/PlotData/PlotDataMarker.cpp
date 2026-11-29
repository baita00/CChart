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

#include "PlotDataMarker.h"

#include "../Global.h"
#include "../../Resources/PlotResources.h"

using namespace NsCChart;

CPlotDataMarker::CPlotDataMarker() : m_hMarkerImage(0)
{
	SetDefaults();

	HBITMAP hb = (HBITMAP)LoadImage(CGlobal::MyGetModuleHandle(), MAKEINTRESOURCE(IDB_MARKER_IMAGE), IMAGE_BITMAP, 0, 0, LR_DEFAULTCOLOR);
	if(hb)
	{
		SetMarkerImage(hb);
		DeleteObject(hb);
	}
}

CPlotDataMarker::~CPlotDataMarker()
{
	DeleteUsedHandles();
}

void	CPlotDataMarker::SetDefaults()
{
	m_nMarkerType = kXYMarkerSquareUpright;
	m_bMarkerShow = false;
	m_nMarkerSize = 6;
	m_nMarkerEdgeSize = 3;
	m_bMarkerFill = true;
	if(m_hMarkerImage)
	{
		DeleteObject(m_hMarkerImage);
		m_hMarkerImage = 0;
	}
	
	m_bMarkerImageRound = true;
	m_nMarkerFrequency = -5;
	m_nMarkerStartIndex = 0;
	m_nMarkerFillAlpha = 255;
	m_bMarkerBarVertical = true;
	m_nMarkerBarHWidth = 2;
	m_nMarkerBarHHeight = 4;
	m_nMarkerBarExtLen = 4;
	m_bMarkerFillOtherColor = false;
	m_bMarkerFillOptimalColor = false;
	m_bMarkerFillBkgndColor = true;
	m_crMarkerFillColor = RGB(128, 128, 128);

	m_bMarkFirstPoint = false;
	m_bMarkLastPoint = false;
	m_bMarkSinglePoint	= false;
	m_nMarkPointIndex	= -1;
}

void	CPlotDataMarker::DeleteUsedHandles()
{
	if(m_hMarkerImage)
	{
		DeleteObject(m_hMarkerImage);
		m_hMarkerImage = 0;
	}	
}

void	CPlotDataMarker::CopySettings(const CPlotDataMarker *src)
{
	DECLARE_MEMBER_SET(MarkerFillBkgndColor, b);
	
	DECLARE_MEMBER_SET(MarkerShow, b);
	DECLARE_MEMBER_SET(MarkerType, n);
	DECLARE_MEMBER_SET(MarkerSize, n);
	DECLARE_MEMBER_SET(MarkerEdgeSize, n);
	DECLARE_MEMBER_SET(MarkerFrequency, n);
	DECLARE_MEMBER_SET(MarkerStartIndex, n);
	DECLARE_MEMBER_SET_HBITMAP(MarkerImage, h);
	DECLARE_MEMBER_SET(MarkerImageRound, b);
	DECLARE_MEMBER_SET(MarkerFill, b);
	DECLARE_MEMBER_SET(MarkerFillAlpha, n);
	DECLARE_MEMBER_SET(MarkerBarVertical, b);
	DECLARE_MEMBER_SET(MarkerBarHHeight, n);
	DECLARE_MEMBER_SET(MarkerBarHWidth, n);
	DECLARE_MEMBER_SET(MarkerBarExtLen, n);
	DECLARE_MEMBER_SET(MarkerFillOtherColor, b);
	DECLARE_MEMBER_SET(MarkerFillOptimalColor, b);
	DECLARE_MEMBER_SET(MarkerFillColor, cr);
	
	DECLARE_MEMBER_SET(MarkFirstPoint, b);
	DECLARE_MEMBER_SET(MarkLastPoint, b);
	DECLARE_MEMBER_SET(MarkSinglePoint, b);
	DECLARE_MEMBER_SET(MarkPointIndex, n);
}

void	CPlotDataMarker::CopyAll(const CPlotDataMarker *src)
{
	CopySettings(src);
}

void	CPlotDataMarker::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForPlotDataMarker);

	DECLARE_SERIAL_MEMBER(MarkerFillBkgndColor, b);
	
	DECLARE_SERIAL_MEMBER(MarkerShow, b);
	DECLARE_SERIAL_MEMBER(MarkerType, n);
	DECLARE_SERIAL_MEMBER(MarkerSize, n);
	DECLARE_SERIAL_MEMBER(MarkerEdgeSize, n);
	DECLARE_SERIAL_MEMBER(MarkerFrequency, n);
	DECLARE_SERIAL_MEMBER(MarkerStartIndex, n);
	ar.SetCurName(_TEXT("PlotDataMarker_Image_1.bmp"));
	DECLARE_SERIAL_MEMBER(MarkerImage, h);
	DECLARE_SERIAL_MEMBER(MarkerImageRound, b);
	DECLARE_SERIAL_MEMBER(MarkerFill, b);
	DECLARE_SERIAL_MEMBER(MarkerFillAlpha, n);
	DECLARE_SERIAL_MEMBER(MarkerBarVertical, b);
	DECLARE_SERIAL_MEMBER(MarkerBarHHeight, n);
	DECLARE_SERIAL_MEMBER(MarkerBarHWidth, n);
	DECLARE_SERIAL_MEMBER(MarkerBarExtLen, n);
	DECLARE_SERIAL_MEMBER(MarkerFillOtherColor, b);
	DECLARE_SERIAL_MEMBER(MarkerFillOptimalColor, b);
	DECLARE_SERIAL_MEMBER(MarkerFillColor, cr);
	
	DECLARE_SERIAL_MEMBER(MarkFirstPoint, b);
	DECLARE_SERIAL_MEMBER(MarkLastPoint, b);
	DECLARE_SERIAL_MEMBER(MarkSinglePoint, b);
	DECLARE_SERIAL_MEMBER(MarkPointIndex, n);
}
