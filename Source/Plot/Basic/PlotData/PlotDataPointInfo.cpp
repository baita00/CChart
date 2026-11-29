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

#include "PlotDataPointInfo.h"

using namespace NsCChart;

CPlotDataPointInfo::CPlotDataPointInfo()
{
	SetDefaults();
}

CPlotDataPointInfo::~CPlotDataPointInfo()
{

}

void	CPlotDataPointInfo::SetDefaults()
{
	m_bDataPointInfoShow = false;
	m_nDataPointInfoType = kShowDataPointInfoY;
	m_nDataPointInfoFrequency = 1;
	m_nDataPointInfoStartIndex = 0;
	m_mapDataPointInfomation.clear();
}

void	CPlotDataPointInfo::CopySettings(const CPlotDataPointInfo *src)
{
	DECLARE_MEMBER_SET(DataPointInfoShow, b);
	DECLARE_MEMBER_SET(DataPointInfoType, n);
	DECLARE_MEMBER_SET(DataPointInfoFrequency, n);
	DECLARE_MEMBER_SET(DataPointInfoStartIndex, n);
	m_mapDataPointInfomation = src->m_mapDataPointInfomation;
}

void	CPlotDataPointInfo::CopyAll(const CPlotDataPointInfo *src)
{
	CopySettings(src);
}

void	CPlotDataPointInfo::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_MEMBER(DataPointInfoShow, b);
	DECLARE_SERIAL_MEMBER(DataPointInfoType, n);
	DECLARE_SERIAL_MEMBER(DataPointInfoFrequency, n);
	DECLARE_SERIAL_MEMBER(DataPointInfoStartIndex, n);

	int m_ptCnt;
	m_ptCnt = (int)m_mapDataPointInfomation.size();
	DECLARE_SERIAL_MEMBER(Cnt, pt);
	if(m_ptCnt<=0)return;

	if(ar.IsStoreing())
	{
		std::map<int, tstring>::iterator it;
		for(it=m_mapDataPointInfomation.begin(); it!=m_mapDataPointInfomation.end(); ++it)
		{
			ar<<it->first;
			ar<<it->second;
		}
	}
	else
	{
		int nPointIndex;
		tstring info;
		for(int i=0; i<m_ptCnt; ++i)
		{
			ar>>nPointIndex;
			ar>>info;
			m_mapDataPointInfomation.insert(pair<int, tstring>(nPointIndex, info));
		}
	}
/*	if(!ar.IsStoreing())
	{
		m_mapDataPointInfomation.resize(m_ptCnt);
	}
	for(size_t i=0; i<m_mapDataPointInfomation.size(); ++i)
	{
		if(ar.IsStoreing())
		{
			ar<<m_vXGrids[i];
		}
		else
		{
			ar>>m_vXGrids[i];
		}
	}*/
}

void	CPlotDataPointInfo::AddDataPointInfomation(int nPointIndex, const tstring &comment)
{
	m_mapDataPointInfomation.erase(nPointIndex);
	m_mapDataPointInfomation.insert(pair<int, tstring>(nPointIndex, comment));
	//m_mapDataPointComment.insert(std::map<int, tstring>::value_type(nPointIndex, comment));
}

void	CPlotDataPointInfo::EraseDataPointInfomation(int nPointIndex)
{
	m_mapDataPointInfomation.erase(nPointIndex);
}

bool	CPlotDataPointInfo::GetDataPointInfomation(int nPointIndex, tstring &comment)
{
	std::map<int, tstring>::iterator it = m_mapDataPointInfomation.find(nPointIndex);
	if(it == m_mapDataPointInfomation.end())
	{
		return false;
	}
	else
	{
		comment = it->second;
		return true;
	}
}
