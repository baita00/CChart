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
#include "../PlotUtility.h"

Declare_Namespace_CChart

// Marker type
enum
{
	kXYMarkerNone = 0,
	kXYMarkerCircle = 1,
	kXYMarkerSquareUpright = 2,
	kXYMarkerSquareOblique = 3,
	kXYMarkerTriangleLeft = 4,
	kXYMarkerTriangleRight = 5,
	kXYMarkerTriangleUp = 6,
	kXYMarkerTriangleDown = 7,
	kXYMarkerX = 8,
	kXYMarkerCross = 9,
	kXYMarkerBar = 10,
	kXYMarkerDot = 11,
	kXYMarkerStar = 12,
	kXYMarkerImage = 13,
	
	kMarkerTypeCount
};

class CPlotDataMarker
{
public:
	CPlotDataMarker();
	virtual ~CPlotDataMarker();
protected:
	void		SetDefaults();
	void		DeleteUsedHandles();

	DECLARE_SETTING_FUNCS(CPlotDataMarker);
	DECLARE_MYSERIAL(CPlotDataMarker);

protected:
	DECLARE_FIELD_BOOL_V(bool, MarkerFillBkgndColor, b);

	DECLARE_FIELD_BOOL_V(bool, MarkerShow, b);
	DECLARE_FIELD_GENE(int, MarkerType, n);
	DECLARE_FIELD_GENE(int, MarkerSize, n);
	DECLARE_FIELD_GENE(int, MarkerEdgeSize, n);
	DECLARE_FIELD_GENE(int, MarkerFrequency, n);
	DECLARE_FIELD_GENE(int, MarkerStartIndex, n);
	HBITMAP		m_hMarkerImage;
	DECLARE_FIELD_BOOL_V(bool, MarkerImageRound, b);
	DECLARE_FIELD_BOOL_V(bool, MarkerFill, b);
	DECLARE_FIELD_GENE(int, MarkerFillAlpha, n);
	DECLARE_FIELD_BOOL_V(bool, MarkerBarVertical, b);
	DECLARE_FIELD_GENE(int, MarkerBarHHeight, n);
	DECLARE_FIELD_GENE(int, MarkerBarHWidth, n);
	DECLARE_FIELD_GENE(int, MarkerBarExtLen, n);
	DECLARE_FIELD_BOOL_V(bool, MarkerFillOtherColor, b);
	DECLARE_FIELD_BOOL_V(bool, MarkerFillOptimalColor, b);
	DECLARE_FIELD_GENE(COLORREF, MarkerFillColor, cr);

	DECLARE_FIELD_BOOL_V(bool, MarkFirstPoint, b);
	DECLARE_FIELD_BOOL_V(bool, MarkLastPoint, b);
	DECLARE_FIELD_BOOL_V(bool, MarkSinglePoint, b);
	DECLARE_FIELD_GENE(int, MarkPointIndex, n);

public:
	inline		HBITMAP		GetMarkerImage(){ return this->m_hMarkerImage; }
	inline		void		SetMarkerImage(HBITMAP hbi){ if(this->m_hMarkerImage)DeleteObject(this->m_hMarkerImage); this->m_hMarkerImage=CopyHBitmap(hbi); }
};

Declare_Namespace_End
