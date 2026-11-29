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

#include "OscilloScope.h"
#include "../PlotUtility.h"
#include "../CChartNameSpace.h"

using namespace NsCChart;

COscilloScope::COscilloScope()
{
	SetDefaults();
}

COscilloScope::~COscilloScope()
{

}

void	COscilloScope::SetDefaults()
{
	m_nDraggingID = -1;
	m_nSteppingID = -1;
	m_nSteppingZoneEdgeIdx = -1;
	m_nSteppingPrecisionLow = 100;
	m_nSteppingPrecisionHigh = 500;
	m_bSteppingHighPrecision = false;

	m_bCursorByMouse = true;
	m_bShowHCursor = false;
	m_bShowVCursor = false;
	m_fCursorX = -fMaxVal;
	m_fCursorY = -fMaxVal;
	m_bHoldCursorToCurve = false;
	m_nIndexToHoldCursor = 0;
	m_nCursorSize	= 1;
	m_nCursorStyle	= PS_SOLID;
	m_crCursorColor = RGB(128,0,0);
	
	m_bEnableXZone = false;
	m_bEnableYZone = false;
	m_fXZoneLower = -fMaxVal;
	m_fXZoneUpper = fMaxVal;
	m_fYZoneLower = -fMaxVal;
	m_fYZoneUpper = fMaxVal;
	m_crZoneColor = RGB(224,224,255);
	m_nZoneAlpha	= 64;
	m_nZoneEdgeWidth = 2;
	
	//memset(m_bDragZoneEdge, 0, 4*sizeof(bool));
	m_nCurZoneEdge = -1;
	
	m_bStartOscilloScope = false;
	m_bOscilloScopeMode = false;
	m_bEnableZoneDrag = true;
	m_bEnableDataDrag = true;
	
	m_fTrigLevel = 0.0;
	m_bShowTrigArrow = false;
	m_bShowZeroArrow = false;
	m_crTrigArrowColor = RGB(32, 255, 32);
	
	m_bLayerOscilloScopeMode = true;
}

void	COscilloScope::CopySettings(const COscilloScope *src)
{
	DECLARE_MEMBER_SET(DraggingID, n);
	DECLARE_MEMBER_SET(SteppingID, n);
	DECLARE_MEMBER_SET(SteppingZoneEdgeIdx, n);
	DECLARE_MEMBER_SET(SteppingPrecisionLow, n);
	DECLARE_MEMBER_SET(SteppingPrecisionHigh, n);
	DECLARE_MEMBER_SET(SteppingHighPrecision, b);
	
	DECLARE_MEMBER_SET(CursorByMouse, b);
	
	DECLARE_MEMBER_SET(ShowHCursor, b);
	DECLARE_MEMBER_SET(ShowVCursor, b);
	
	DECLARE_MEMBER_SET(CursorX, f);
	DECLARE_MEMBER_SET(CursorY, f);
	
	DECLARE_MEMBER_SET(HoldCursorToCurve, b);
	DECLARE_MEMBER_SET(IndexToHoldCursor, n);
	
	DECLARE_MEMBER_SET(CursorSize, n);
	DECLARE_MEMBER_SET(CursorStyle, n);
	DECLARE_MEMBER_SET(CursorColor, cr);
	
	DECLARE_MEMBER_SET(EnableXZone, b);
	DECLARE_MEMBER_SET(EnableYZone, b);
	DECLARE_MEMBER_SET(XZoneLower, f);
	DECLARE_MEMBER_SET(XZoneUpper, f);
	DECLARE_MEMBER_SET(YZoneLower, f);
	DECLARE_MEMBER_SET(YZoneUpper, f);
	
	DECLARE_MEMBER_SET(ZoneColor, cr);
	DECLARE_MEMBER_SET(ZoneAlpha, n);
	DECLARE_MEMBER_SET(ZoneEdgeWidth, n);
	DECLARE_MEMBER_SET(CurZoneEdge, n);
	
	DECLARE_MEMBER_SET(EnableZoneDrag, b);
	DECLARE_MEMBER_SET(EnableDataDrag, b);
	DECLARE_MEMBER_SET(StartOscilloScope, b);
	DECLARE_MEMBER_SET(OscilloScopeMode, b);
	
	DECLARE_MEMBER_SET(TrigLevel, f);
	DECLARE_MEMBER_SET(ShowZeroArrow, b);
	DECLARE_MEMBER_SET(ShowTrigArrow, b);
	DECLARE_MEMBER_SET(TrigArrowColor, cr);
	
	DECLARE_MEMBER_SET(LayerOscilloScopeMode, b);
}

void	COscilloScope::CopyAll(const COscilloScope *src)
{
	CopySettings(src);
}

void	COscilloScope::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForOscilloScope);

	DECLARE_SERIAL_MEMBER(DraggingID, n);
	DECLARE_SERIAL_MEMBER(SteppingID, n);
	DECLARE_SERIAL_MEMBER(SteppingZoneEdgeIdx, n);
	DECLARE_SERIAL_MEMBER(SteppingPrecisionLow, n);
	DECLARE_SERIAL_MEMBER(SteppingPrecisionHigh, n);
	DECLARE_SERIAL_MEMBER(SteppingHighPrecision, b);
	
	DECLARE_SERIAL_MEMBER(CursorByMouse, b);
	
	DECLARE_SERIAL_MEMBER(ShowHCursor, b);
	DECLARE_SERIAL_MEMBER(ShowVCursor, b);
	
	DECLARE_SERIAL_MEMBER(CursorX, f);
	DECLARE_SERIAL_MEMBER(CursorY, f);
	
	DECLARE_SERIAL_MEMBER(HoldCursorToCurve, b);
	DECLARE_SERIAL_MEMBER(IndexToHoldCursor, n);
	
	DECLARE_SERIAL_MEMBER(CursorSize, n);
	DECLARE_SERIAL_MEMBER(CursorStyle, n);
	DECLARE_SERIAL_MEMBER(CursorColor, cr);
	
	DECLARE_SERIAL_MEMBER(EnableXZone, b);
	DECLARE_SERIAL_MEMBER(EnableYZone, b);
	DECLARE_SERIAL_MEMBER(XZoneLower, f);
	DECLARE_SERIAL_MEMBER(XZoneUpper, f);
	DECLARE_SERIAL_MEMBER(YZoneLower, f);
	DECLARE_SERIAL_MEMBER(YZoneUpper, f);
	
	DECLARE_SERIAL_MEMBER(ZoneColor, cr);
	DECLARE_SERIAL_MEMBER(ZoneAlpha, n);
	DECLARE_SERIAL_MEMBER(ZoneEdgeWidth, n);
	DECLARE_SERIAL_MEMBER(CurZoneEdge, n);
	
	DECLARE_SERIAL_MEMBER(EnableZoneDrag, b);
	DECLARE_SERIAL_MEMBER(EnableDataDrag, b);
	DECLARE_SERIAL_MEMBER(StartOscilloScope, b);
	DECLARE_SERIAL_MEMBER(OscilloScopeMode, b);
	
	DECLARE_SERIAL_MEMBER(TrigLevel, f);
	DECLARE_SERIAL_MEMBER(ShowZeroArrow, b);
	DECLARE_SERIAL_MEMBER(ShowTrigArrow, b);
	DECLARE_SERIAL_MEMBER(TrigArrowColor, cr);
	
	DECLARE_SERIAL_MEMBER(LayerOscilloScopeMode, b);
}

