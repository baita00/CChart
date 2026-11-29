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
#include "ShareXLayerImpl.h"
#include "ShareXPlotImpl.h"

using namespace NsCChart;

CShareXLayerImpl::CShareXLayerImpl(CShareXPlotImpl *pParent):CShareXLayer(pParent)
{
/*	DeleteAxes();
//	AddAxis(kLocationLeft);

	SetEraseBkgnd(false);
	//m_bRangeZoomMode = true;*/
//	SetXAutoRange(false);
//	SetYAutoRange(true);
	SetMargin(6, 6, 6, 6);
}

CShareXLayerImpl::~CShareXLayerImpl()
{
	
}

void	CShareXLayerImpl::CopySettings(const CShareXLayerImpl *src)
{
	CPlotLayerBasicImpl::CopySettings(src);
}

void	CShareXLayerImpl::CopyAll(const CShareXLayerImpl *src)
{
	CPlotLayerBasicImpl::CopyAll(src);
}

void	CShareXLayerImpl::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForShareXLayerImplImpl);

	CPlotLayerBasicImpl::Serialize(ar);
}

void	CShareXLayerImpl::operator =(const CShareXLayerImpl &rhs)
{
	CopyAll(&rhs);
}

void	CShareXLayerImpl::SetXRange( double low, double high)
{
	bool bRangeSet;

	bRangeSet = m_pParent->IsXRangeSet();//GetXMainAxis()->IsRangeSet();
	((CShareXPlotImpl *)m_pParent)->SetXRange(low, high, bRangeSet);

	int i;
	CShareXLayerImpl *pLayerImpl;
	for(i=0; i<m_pParent->GetSubPlotCount(); ++i)
	{
		pLayerImpl = m_pParent->GetSubPlot(i);
		bRangeSet = pLayerImpl->IsXRangeSet();//GetXMainAxis()->IsRangeSet();
		((CRanges<2>*)pLayerImpl)->SetXRange(low, high, bRangeSet);
		
		if(!bRangeSet)m_pParent->SetXRangeSet(false);//GetXMainAxis()->SetRangeSet(false);
	}
}

bool	CShareXLayerImpl::IsToCalcXRange()
{
	return !IsXAutoRange() && IsXRangeSet();
}

void	CShareXLayerImplI::CopySettings(const CShareXLayerImplI *src)
{
	CShareXLayerImpl::CopySettings(src);
	CShareXLayerHandler<CShareXLayerImplI>::CopySettings(src);
}

void	CShareXLayerImplI::CopyAll(const CShareXLayerImplI *src)
{
	CShareXLayerImpl::CopyAll(src);
	CShareXLayerHandler<CShareXLayerImplI>::CopyAll(src);
}

void	CShareXLayerImplI::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForShareXLayerImplI);

	CShareXLayerImpl::Serialize(ar);
	CShareXLayerHandler<CShareXLayerImplI>::Serialize(ar);
}

void	CShareXLayerImplI::operator =(const CShareXLayerImplI &rhs)
{
	CopyAll(&rhs);
}

tstring	CShareXLayerImplI::GetDescriptionByMousePos(HDC hDC, POINT point)
{
	return _TEXT("");
}