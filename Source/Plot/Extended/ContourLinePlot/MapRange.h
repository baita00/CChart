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

#include <vector>
using namespace std;

#include "../../Basic/CChartNameSpace.h"
#include "../../Basic/MyArchive.h"

Declare_Namespace_CChart

class CMapRange
{
public:
	CMapRange();
	virtual ~CMapRange();
	
protected:
	void	SetDefaults();

	DECLARE_SETTING_FUNCS(CMapRange);
	DECLARE_MYSERIAL(CMapRange);

	double	m_pfMapRange[4];//低两位：优化后范围。高两位：原始范围
	DECLARE_FIELD_BOOL_V(bool, AutoMapRange, b);
	DECLARE_FIELD_BOOL_V(bool, MapRangeSet, b);

public:
	inline	double	*GetMapRange(){if(!this->m_bMapRangeSet)CalcMapRange(); return this->m_pfMapRange;}
	inline	void	GetMapRange(double *rng, int nCnt)
	{
		if(nCnt!=1 && nCnt!=2)return;
		if(!this->m_bMapRangeSet)CalcMapRange();
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
		memcpy_s(rng, 2*sizeof(double)*nCnt, this->m_pfMapRange, 2*sizeof(double)*nCnt);
#else
		memcpy(rng, this->m_pfMapRange, 2*sizeof(double)*nCnt);
#endif
	}
	inline	void	SetMapRange(double *range, int nCnt)
	{
		if(nCnt!=1 && nCnt!=2)return;
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
		memcpy_s(this->m_pfMapRange, 2*sizeof(double)*nCnt, range, 2*sizeof(double)*nCnt);
#else
		memcpy(this->m_pfMapRange, range, 2*sizeof(double)*nCnt);
#endif
		if(nCnt==1){this->m_pfMapRange[2]=this->m_pfMapRange[0]; this->m_pfMapRange[3]=this->m_pfMapRange[1];} //[FIX H6] keep original range in sync
		this->m_bMapRangeSet=true;
	}
	inline	void	SetMapRange(double low, double high){this->m_pfMapRange[0]=this->m_pfMapRange[2]=low; this->m_pfMapRange[1]=this->m_pfMapRange[3]=high; this->m_bMapRangeSet=true;}

public:
	virtual	void	CalcMapRange() = 0;
};

Declare_Namespace_End