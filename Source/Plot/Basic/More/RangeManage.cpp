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

#include "RangeManage.h"

using namespace NsCChart;

CRangeManage::CRangeManage()
{
	SetDefaults();
}

CRangeManage::~CRangeManage()
{

}

void	CRangeManage::SetDefaults()
{
	m_bRangeZoomming = false;
	m_nRangeZoomType = kRangeManageXY;

	m_bRangeDragging = false;
	m_nRangeDragType = kRangeManageXY;

	m_bUpdateDragImmediately = true;

	m_bZoomScrollMode = true;
	m_bNoShrinkScroll = true;
	m_nXScrollCenterType = kZoomCenterMouse;
	m_nYScrollCenterType = kZoomCenterMouse;
	m_fXScrollRatio = 1.024;
	m_fYScrollRatio = 1.024;
	m_fXScrollCenterPos = 0.0;
	m_fYScrollCenterPos = 0.0;

	m_fXRange[0] = m_fYRange[0] = 0.0;
	m_fXRange[1] = m_fYRange[1] = 1.0;

}

void	CRangeManage::CopySettings(const CRangeManage *src)
{
	DECLARE_MEMBER_SET(RangeZoomming, b);
	DECLARE_MEMBER_SET(RangeZoomType, n);
	
	DECLARE_MEMBER_SET(RangeDragging, b);
	DECLARE_MEMBER_SET(RangeDragType, n);
	
	DECLARE_MEMBER_SET(UpdateDragImmediately, b);

	DECLARE_MEMBER_SET(ZoomScrollMode, b);
	DECLARE_MEMBER_SET(NoShrinkScroll, b);
	DECLARE_MEMBER_SET(XScrollCenterType, n);
	DECLARE_MEMBER_SET(YScrollCenterType, n);
	DECLARE_MEMBER_SET(XScrollRatio, f);
	DECLARE_MEMBER_SET(YScrollRatio, f);
	DECLARE_MEMBER_SET(XScrollCenterPos, f);
	DECLARE_MEMBER_SET(YScrollCenterPos, f);

#if	defined(_MSC_VER) && (_MSC_VER>=1300)	
	memcpy_s(m_fXRange, 2*sizeof(double), src->m_fXRange, 2*sizeof(double));
	memcpy_s(m_fYRange, 2*sizeof(double), src->m_fYRange, 2*sizeof(double));
#else
	memcpy(m_fXRange, src->m_fXRange, 2*sizeof(double));
	memcpy(m_fYRange, src->m_fYRange, 2*sizeof(double));
#endif
}

void	CRangeManage::CopyAll(const CRangeManage *src)
{
	CopySettings(src);
}

void	CRangeManage::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForRangeManage)

	DECLARE_SERIAL_MEMBER(RangeZoomming, b);
	DECLARE_SERIAL_MEMBER(RangeZoomType, n);
	
	DECLARE_SERIAL_MEMBER(RangeDragging, b);
	DECLARE_SERIAL_MEMBER(RangeDragType, n);
	
	DECLARE_SERIAL_MEMBER(UpdateDragImmediately, b);

	DECLARE_SERIAL_MEMBER(ZoomScrollMode, b);
	DECLARE_SERIAL_MEMBER(NoShrinkScroll, b);
	DECLARE_SERIAL_MEMBER(XScrollCenterType, n);
	DECLARE_SERIAL_MEMBER(YScrollCenterType, n);
	DECLARE_SERIAL_MEMBER(XScrollRatio, f);
	DECLARE_SERIAL_MEMBER(YScrollRatio, f);
	DECLARE_SERIAL_MEMBER(XScrollCenterPos, f);
	DECLARE_SERIAL_MEMBER(YScrollCenterPos, f);
	
	DECLARE_SERIAL_MEMBER(XRange[0], f);
	DECLARE_SERIAL_MEMBER(XRange[1], f);
	DECLARE_SERIAL_MEMBER(YRange[0], f);
	DECLARE_SERIAL_MEMBER(YRange[1], f);
}
