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

#include "MultiPlot.h"

using namespace NsCChart;

CMultiPlot::CMultiPlot()
{
	m_nSplitMode = kSplitNot;
	m_nRows = 1;
	m_nCols = 1;
	
	ResizePlots( m_nSplitMode, m_nRows, m_nCols );
}

CMultiPlot::~CMultiPlot()
{
	DeleteAll();
}

void	CMultiPlot::SetDefaults()
{
	ResizePlots( kSplitNot, 1, 1 );
}

void	CMultiPlot::CopySettings(const CMultiPlot *src)
{
	CSplitPlotBase::CopySettings(src);
	ResizePlots(GetSplitMode(), GetRows(), GetCols());
	for(int i=0; i<GetPlotCount(); ++i)
	{
		if(!src->m_vpPlots[i])continue; //[FIX S4] keep unset slot instead of crashing
		m_vpPlots[i] = src->m_vpPlots[i]->ClonePlotImpl();
	}
}

void	CMultiPlot::CopyAll(const CMultiPlot *src)
{
	CSplitPlotBase::CopyAll(src);
	ResizePlots(GetSplitMode(), GetRows(), GetCols());
	for(int i=0; i<GetPlotCount(); ++i)
	{
		if(!src->m_vpPlots[i])continue; //[FIX S4] keep unset slot instead of crashing
		m_vpPlots[i] = src->m_vpPlots[i]->ClonePlotImpl();
	}
}

void	CMultiPlot::Serialize(CMyArchive &ar)
{
	CSplitPlotBase::Serialize(ar);
	if(!ar.IsStoreing())
	{
		ResizePlots(GetSplitMode(), GetRows(), GetCols());
	}

	int m_nCount = GetPlotCount();
	DECLARE_SERIAL_MEMBER(Count, n);
	if(m_nCount<=0)return;
	
	tstring m_strName;
	for(int i=0; i<m_nCount; ++i)
	{
		if(ar.IsStoreing())
		{
			m_strName = m_vpPlots[i] ? m_vpPlots[i]->GetTypeName() : _TEXT(""); //[FIX S4] unset slot stores an empty name
			ar<<m_strName;
		}
		else
		{
			ar>>m_strName;
			if(m_vpPlots[i])delete m_vpPlots[i];
			m_vpPlots[i] = m_strName.empty() ? 0 : CPlotImpl::CreatePlotImpl(m_strName); //[FIX S4] empty name -> keep slot unset
			if(!m_vpPlots[i])continue; //[FIX S4] unknown type name: skip instead of crashing
		}
		if(m_vpPlots[i])m_vpPlots[i]->Serialize(ar); //[FIX S4b] store path: unset slot wrote an empty name, skip its body
	}
}

CPlotImpl*	CMultiPlot::GetSubPlot(int nIndex)
{
	if(nIndex<0 || nIndex>=GetPlotCount())return NULL;
	return m_vpPlots[nIndex];
}

void	CMultiPlot::InitPlots(int nCount)
{
	m_vpPlots.resize(nCount);
	for(int i=0; i<nCount; ++i)
	{
		m_vpPlots[i] = 0;
	}
}

bool	CMultiPlot::SetSubPlot(CPlotImpl *pSubPlot, int nIndex)
{
	if(nIndex<0 || nIndex>=(int)m_vpPlots.size())
		return false;
	if(!pSubPlot)
		return false;

	m_vpPlots[nIndex] = pSubPlot;
	m_vpPlots[nIndex]->AddNormalAxis();
	m_vpPlots[nIndex]->SetMargin(4, 4, 4, 4);
	m_vpPlots[nIndex]->SetEdgeShow(true);
	m_vpPlots[nIndex]->SetDoubleBuffer(false);

	SetSplitFramePlot();

	return true;
}
