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
#include "../MyDeclares.h"

Declare_Namespace_CChart

class CRangeManage
{
public:
	CRangeManage();
	virtual ~CRangeManage();
protected:
	void	SetDefaults();

	DECLARE_SETTING_FUNCS(CRangeManage);
	DECLARE_MYSERIAL(CRangeManage);

	DECLARE_FIELD_BOOL_V(bool, RangeZoomming, b);
	DECLARE_FIELD_GENE(int, RangeZoomType, n);

	DECLARE_FIELD_BOOL_V(bool, RangeDragging, b);
	DECLARE_FIELD_GENE(int, RangeDragType, n);

	DECLARE_FIELD_BOOL_V(bool, UpdateDragImmediately, b);

	DECLARE_FIELD_BOOL_V(bool, ZoomScrollMode, b);
	DECLARE_FIELD_BOOL_V(bool, NoShrinkScroll, b);
	DECLARE_FIELD_GENE(int, XScrollCenterType, n);
	DECLARE_FIELD_GENE(int, YScrollCenterType, n);
	DECLARE_FIELD_GENE(double, XScrollRatio, f);
	DECLARE_FIELD_GENE(double, YScrollRatio, f);
	DECLARE_FIELD_GENE(double, XScrollCenterPos, f);
	DECLARE_FIELD_GENE(double, YScrollCenterPos, f);

public:
	double				m_fXRange[2], m_fYRange[2];	
};

Declare_Namespace_End