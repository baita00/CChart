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

#include "../CChartNameSpace.h"
#include "../MyArchive.h"
#include "../MyString.h"
#include <vector>

Declare_Namespace_CChart


template<class DataT>
class CPlotDataUnits
{
public:
	CPlotDataUnits();
	virtual ~CPlotDataUnits();

	void	SetDefaults();

	DECLARE_SETTING_FUNCS(CPlotDataUnits<DataT>);
	DECLARE_MYSERIAL(CPlotDataUnits<DataT>);
protected:
	tstring				m_pStrPara[sizeof(DataT)/sizeof(double)], m_pStrUnit[sizeof(DataT)/sizeof(double)];

public:
	inline tstring		GetXPara(){return this->m_pStrPara[0];}
	inline void			SetXPara(tstring para){this->m_pStrPara[0]=para;}
	inline tstring		GetYPara(){return this->m_pStrPara[1];}
	inline void			SetYPara(tstring para){this->m_pStrPara[1]=para;}
	inline tstring		GetZPara(){return this->m_pStrPara[2];}
	inline void			SetZPara(tstring para){this->m_pStrPara[2]=para;}
	inline tstring		GetXUnit(){return this->m_pStrUnit[0];}
	inline void			SetXUnit(tstring unit){this->m_pStrUnit[0]=unit;}
	inline tstring		GetYUnit(){return this->m_pStrUnit[1];}
	inline void			SetYUnit(tstring unit){this->m_pStrUnit[1]=unit;}
	inline tstring		GetZUnit(){return this->m_pStrUnit[2];}
	inline void			SetZUnit(tstring unit){this->m_pStrUnit[2]=unit;}
};

template<class DataT>
CPlotDataUnits<DataT>::CPlotDataUnits()
{
	SetDefaults();
}

template<class DataT>
CPlotDataUnits<DataT>::~CPlotDataUnits()
{
	
}

template<class DataT>
void	CPlotDataUnits<DataT>::SetDefaults()
{
// 	m_pStrPara[0] = _TEXT("Time");
// 	m_pStrPara[1] = _TEXT("Voltage");
// 	m_pStrPara[2] = _TEXT("Voltage");
// 	m_pStrUnit[0] = _TEXT("");
// 	m_pStrUnit[1] = _TEXT("");
// 	m_pStrUnit[2] = _TEXT("");
	for(int i=0; i<sizeof(DataT)/sizeof(double); ++i)
	{
		this->m_pStrPara[i] = _TEXT("");
		this->m_pStrUnit[i] = _TEXT("");
	}
}

template<class DataT>
void	CPlotDataUnits<DataT>::CopySettings(const CPlotDataUnits<DataT> *src)
{
	for(int i=0; i<sizeof(DataT)/sizeof(double); ++i)
	{
		this->m_pStrPara[i] = src->m_pStrPara[i];
		this->m_pStrUnit[i] = src->m_pStrUnit[i];
	}
}

template<class DataT>
void	CPlotDataUnits<DataT>::CopyAll(const CPlotDataUnits<DataT> *src)
{
	CopySettings(src);
}

template<class DataT>
void	CPlotDataUnits<DataT>::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForPlotDataUnits);

	for(int i=0; i<sizeof(DataT)/sizeof(double); ++i)
	{
		DECLARE_SERIAL_MEMBER(StrPara[i], p);
		DECLARE_SERIAL_MEMBER(StrUnit[i], p);
	}
}


Declare_Namespace_End