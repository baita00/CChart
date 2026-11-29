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

#include "CChartNameSpace.h"
#include "MyArchive.h"
#include <windows.h>

Declare_Namespace_CChart

template<class PlotImplT>
class	CDragStatus
{
public:
	CDragStatus();
	virtual	~CDragStatus();

	DECLARE_SETTING_FUNCS(CDragStatus);
	DECLARE_MYSERIAL(CDragStatus);

public:
	POINT				m_ptOrigin,m_ptCurr;
	SIZE				m_sizeOffsetOrigin;
	double				m_fOffsetXOrigin, m_fOffsetYOrigin;
	int					m_nPositionOrigin;
	
public:
	void				BeginDragging(POINT pointStart, SIZE &offset);
	void				SetDraggingPoint(POINT point, SIZE &offset);
};

template<class PlotImplT>
CDragStatus<PlotImplT>::CDragStatus()
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
}

template<class PlotImplT>
CDragStatus<PlotImplT>::~CDragStatus()
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
}

template<class PlotImplT>
void	CDragStatus<PlotImplT>::CopySettings(const CDragStatus *src)
{
	DECLARE_MEMBER_SET(Origin, pt);
	DECLARE_MEMBER_SET(Curr, pt);
	DECLARE_MEMBER_SET(OffsetOrigin, size);
	DECLARE_MEMBER_SET(OffsetXOrigin, f);
	DECLARE_MEMBER_SET(OffsetYOrigin, f);
	DECLARE_MEMBER_SET(PositionOrigin, n);
}

template<class PlotImplT>
void	CDragStatus<PlotImplT>::CopyAll(const CDragStatus *src)
{
	CopySettings(src);
}

template<class PlotImplT>
void	CDragStatus<PlotImplT>::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_MEMBER(Origin, pt);
	DECLARE_SERIAL_MEMBER(Curr, pt);
	DECLARE_SERIAL_MEMBER(OffsetOrigin, size);
	DECLARE_SERIAL_MEMBER(OffsetXOrigin, f);
	DECLARE_SERIAL_MEMBER(OffsetYOrigin, f);
	DECLARE_SERIAL_MEMBER(PositionOrigin, n);
}

template<class PlotImplT>
void	CDragStatus<PlotImplT>::BeginDragging(POINT pointStart, SIZE &offset)
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
	this->m_ptOrigin= pointStart;
	this->m_ptCurr = pointStart;
	this->m_sizeOffsetOrigin = offset;
}

template<class PlotImplT>
void	CDragStatus<PlotImplT>::SetDraggingPoint(POINT point, SIZE &offset)
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
	
	pT->m_ptCurr = point;
	
	offset = pT->m_sizeOffsetOrigin;
	offset.cx+=(pT->m_ptCurr.x-pT->m_ptOrigin.x);///pT->GetVirtualScale();
	offset.cy+=(pT->m_ptCurr.y-pT->m_ptOrigin.y);///pT->GetVirtualScale();	
}

Declare_Namespace_End