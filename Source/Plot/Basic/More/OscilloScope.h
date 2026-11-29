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

#pragma once
#include <windows.h>
#include "../CChartNameSpace.h"
#include "../MyArchive.h"

Declare_Namespace_CChart

class COscilloScope
{
public:
	COscilloScope();
	virtual ~COscilloScope();
protected:
	void	SetDefaults();

	DECLARE_SETTING_FUNCS(COscilloScope);
	DECLARE_MYSERIAL(COscilloScope);

public:
	int					m_nDraggingID;
	int					m_nSteppingID;
	int					m_nSteppingZoneEdgeIdx;
	int					m_nSteppingPrecisionLow;
	int					m_nSteppingPrecisionHigh;
	bool				m_bSteppingHighPrecision;

	DECLARE_FIELD_BOOL_V(bool, CursorByMouse, b);

	DECLARE_FIELD_BOOL_V(bool, ShowHCursor, b);
	DECLARE_FIELD_BOOL_V(bool, ShowVCursor, b);

	DECLARE_FIELD_GENE(double, CursorX, f);
	DECLARE_FIELD_GENE(double, CursorY, f);

	DECLARE_FIELD_BOOL_V(bool, HoldCursorToCurve, b);
	DECLARE_FIELD_GENE_PUB(int, IndexToHoldCursor, n);

	DECLARE_FIELD_GENE(int, CursorSize, n);
	DECLARE_FIELD_GENE(int, CursorStyle, n);
	DECLARE_FIELD_GENE(COLORREF, CursorColor, cr);

	DECLARE_FIELD_BOOL_V(bool, EnableXZone, b);
	DECLARE_FIELD_BOOL_V(bool, EnableYZone, b);
	DECLARE_FIELD_GENE_PUB(double, XZoneLower, f);
	DECLARE_FIELD_GENE_PUB(double, XZoneUpper, f);
	DECLARE_FIELD_GENE_PUB(double, YZoneLower, f);
	DECLARE_FIELD_GENE_PUB(double, YZoneUpper, f);

	DECLARE_FIELD_GENE(COLORREF, ZoneColor, cr);
	DECLARE_FIELD_GENE(int, ZoneAlpha, n);
	DECLARE_FIELD_GENE(int, ZoneEdgeWidth, n);
	DECLARE_FIELD_GENE_PUB(int, CurZoneEdge, n);
	
	DECLARE_FIELD_BOOL_PUB(bool, EnableZoneDrag, b);
	DECLARE_FIELD_BOOL_V(bool, EnableDataDrag, b);
	DECLARE_FIELD_BOOL_V(bool, StartOscilloScope, b);
	DECLARE_FIELD_BOOL_V(bool, OscilloScopeMode, b);

	DECLARE_FIELD_GENE(double, TrigLevel, f);
	DECLARE_FIELD_BOOL_V(bool, ShowZeroArrow, b);
	DECLARE_FIELD_BOOL_V(bool, ShowTrigArrow, b);
	DECLARE_FIELD_GENE(COLORREF, TrigArrowColor, cr);

	DECLARE_FIELD_BOOL_V(bool, LayerOscilloScopeMode, b);

public:
	inline void			SetShowCursor( bool show ) { this->m_bShowHCursor=show; this->m_bShowVCursor=show; }
	inline void			GetCursor( double *val ) { val[0]=this->m_fCursorX; val[1]=this->m_fCursorY; }
	inline void			SetCursor( double *val ) { this->m_fCursorX=val[0]; this->m_fCursorY=val[1]; }

	inline void			MoveXZoneLower(double dx) { this->m_fXZoneLower += dx; }
	inline void			MoveXZoneUpper(double dx) { this->m_fXZoneUpper += dx; }
	inline void			MoveYZoneLower(double dy) { this->m_fYZoneLower += dy; }
	inline void			MoveYZoneUpper(double dy) { this->m_fYZoneUpper += dy; }
	inline double		GetXZoneGap() { return this->m_fXZoneUpper - this->m_fXZoneLower; }
	inline double		GetYZoneGap() { return this->m_fYZoneUpper - this->m_fYZoneLower; }
};

Declare_Namespace_End