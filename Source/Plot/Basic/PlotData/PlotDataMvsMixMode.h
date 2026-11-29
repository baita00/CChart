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

// Mixing points
enum
{
	kMVSSelManual,
	kMVSSelByScreen,
	kMVSSelByClient,
	kMVSSelXSuperposition,
		
	kMVSSelCount
};

// Multi value selection method
enum
{
	kMVSMixMean = 0,
	kMVSMixMedian,
	kMVSMixMiddle,
	kMVSMixMax,
	kMVSMixMin,
	kMVSMixAbsMax,
	kMVSMixAbsMin,
	kMVSMixOptimal,
	kMVSMixAlternate,
	kMVSMixBegin,
	kMVSMixEnd,
		
	kMVSMixCount
};

template<class DataT>
class CPlotDataMvsMixMode
{
public:
	CPlotDataMvsMixMode();
	virtual ~CPlotDataMvsMixMode();

	void	SetDefaults();
	DECLARE_SETTING_FUNCS(CPlotDataMvsMixMode<DataT>);
	DECLARE_MYSERIAL(CPlotDataMvsMixMode<DataT>);
protected:
	// for multi value selection
	int			m_pnMvsMixMethod[sizeof(DataT)/sizeof(double)];
	DECLARE_FIELD_GENE(int, MvsSelMethod, n);
	DECLARE_FIELD_GENE(int, MvsSelLength, n);
	DECLARE_FIELD_GENE_REFER(int, MvsLastSelLen, n);

public:
	inline	int			*GetMvsMixMethod(){ return this->m_pnMvsMixMethod; }
	inline	int			GetMvsMixMethod(int whichDim){ return this->m_pnMvsMixMethod[whichDim]; }
	inline	int			GetMvsMixMethodX(){ return this->m_pnMvsMixMethod[0]; }
	inline	void		SetMvsMixMethodX(int sel){ this->m_pnMvsMixMethod[0] = sel; }
	inline	int			GetMvsMixMethodY(){ return this->m_pnMvsMixMethod[1]; }
	inline	void		SetMvsMixMethodY(int sel){ this->m_pnMvsMixMethod[1] = sel; }
	inline	int			GetMvsMixMethodZ(){ return this->m_pnMvsMixMethod[2]; }
	inline	void		SetMvsMixMethodZ(int sel){ this->m_pnMvsMixMethod[2] = sel; }
};

template<class DataT>
CPlotDataMvsMixMode<DataT>::CPlotDataMvsMixMode()
{
	SetDefaults();
}

template<class DataT>
CPlotDataMvsMixMode<DataT>::~CPlotDataMvsMixMode()
{
	
}

template<class DataT>
void	CPlotDataMvsMixMode<DataT>::SetDefaults()
{
	for(int i=0; i<sizeof(DataT)/sizeof(double); ++i)
	{
		if(i==0)this->m_pnMvsMixMethod[i] = kMVSMixBegin;
		else this->m_pnMvsMixMethod[i] = kMVSMixAbsMax;
	}
	this->m_nMvsSelMethod = kMVSSelByClient;
	this->m_nMvsSelLength = 1;
	this->m_nMvsLastSelLen = 0;
}

template<class DataT>
void	CPlotDataMvsMixMode<DataT>::CopySettings(const CPlotDataMvsMixMode *src)
{
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
	memcpy_s(this->m_pnMvsMixMethod, sizeof(DataT)/sizeof(double)*sizeof(int), src->m_pnMvsMixMethod, sizeof(DataT)/sizeof(double)*sizeof(int));
#else
	memcpy(this->m_pnMvsMixMethod, src->m_pnMvsMixMethod, sizeof(DataT)/sizeof(double)*sizeof(int));
#endif
	DECLARE_MEMBER_SET(MvsSelMethod, n);
	DECLARE_MEMBER_SET(MvsSelLength, n);
	DECLARE_MEMBER_SET(MvsLastSelLen, n);
}

template<class DataT>
void	CPlotDataMvsMixMode<DataT>::CopyAll(const CPlotDataMvsMixMode *src)
{
	CopySettings(src);
}

template<class DataT>
void	CPlotDataMvsMixMode<DataT>::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForPlotDataMvsMixMode);
	//memcpy(m_pnMvsMixMethod, src->m_pnMvsMixMethod, sizeof(DataT)/sizeof(double)*sizeof(int));
	for(int i=0; i<sizeof(DataT)/sizeof(double); ++i)
	{
		DECLARE_SERIAL_MEMBER(MvsMixMethod[i], pn);
	}
	DECLARE_SERIAL_MEMBER(MvsSelMethod, n);
	DECLARE_SERIAL_MEMBER(MvsSelLength, n);
	DECLARE_SERIAL_MEMBER(MvsLastSelLen, n);
}

Declare_Namespace_End