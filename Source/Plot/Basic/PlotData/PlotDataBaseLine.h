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

#include <vector>
using namespace std;

#include "../CChartNameSpace.h"
#include "../MyArchive.h"

Declare_Namespace_CChart

template<typename DataT>
class CPlotDataBaseline
{
public:
	CPlotDataBaseline()
	{
		SetDefaults();
	}
	virtual ~CPlotDataBaseline()
	{
		
	}
	
	void		SetDefaults()
	{
		for(int i=0; i<sizeof(DataT)/sizeof(double); ++i)
		{
			this->m_pbEnableBaseline[i] = false;
			this->m_pfBaseline[i] = 0.0;
			this->m_pfLastBaseline[i] = 0.0;
		}
		this->m_bBaselineShow = false;
		this->m_crBaselineColor = RGB(128, 128, 128);
		this->m_nBaselineSize = 1;
		this->m_nBaselineStyle = PS_DASHDOT;
	}
	
	void		CopySettings(const CPlotDataBaseline *src)
	{
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
		memcpy_s(this->m_pbEnableBaseline, sizeof(DataT)/sizeof(double)*sizeof(bool), src->m_pbEnableBaseline, sizeof(DataT)/sizeof(double)*sizeof(bool));
		memcpy_s(this->m_pfBaseline, sizeof(DataT)/sizeof(double)*sizeof(double), src->m_pfBaseline, sizeof(DataT)/sizeof(double)*sizeof(double));
		memcpy_s(this->m_pfLastBaseline, sizeof(DataT)/sizeof(double)*sizeof(double), src->m_pfLastBaseline, sizeof(DataT)/sizeof(double)*sizeof(double));
#else
		memcpy(this->m_pbEnableBaseline, src->m_pbEnableBaseline, sizeof(DataT)/sizeof(double)*sizeof(bool));
		memcpy(this->m_pfBaseline, src->m_pfBaseline, sizeof(DataT)/sizeof(double)*sizeof(double));
		memcpy(this->m_pfLastBaseline, src->m_pfLastBaseline, sizeof(DataT)/sizeof(double)*sizeof(double));
#endif

		DECLARE_MEMBER_SET(BaselineShow, b);
		DECLARE_MEMBER_SET(BaselineColor, cr);
		DECLARE_MEMBER_SET(BaselineSize, n);
		DECLARE_MEMBER_SET(BaselineStyle, n);
	}
	void		CopyAll(const CPlotDataBaseline *src)
	{
		CopySettings(src);
	}
	
	void		Serialize(CMyArchive &ar)
	{
		DECLARE_SERIAL_HEADER(CPlotDataBaseline);
		
		for(int i=0; i<sizeof(DataT)/sizeof(double); ++i)
		{
			DECLARE_SERIAL_MEMBER(EnableBaseline[i], pb);
			DECLARE_SERIAL_MEMBER(Baseline[i], pf);
			DECLARE_SERIAL_MEMBER(LastBaseline[i], pf);
		}

		DECLARE_SERIAL_MEMBER(BaselineShow, b);
		DECLARE_SERIAL_MEMBER(BaselineColor, cr);
		DECLARE_SERIAL_MEMBER(BaselineSize, n);
		DECLARE_SERIAL_MEMBER(BaselineStyle, n);
	}
	
protected:
	bool		m_pbEnableBaseline[sizeof(DataT)/sizeof(double)];
	double		m_pfBaseline[sizeof(DataT)/sizeof(double)];
	double		m_pfLastBaseline[sizeof(DataT)/sizeof(double)];

	DECLARE_FIELD_BOOL_V(bool, BaselineShow, b);
	DECLARE_FIELD_GENE(COLORREF, BaselineColor, cr);
	DECLARE_FIELD_GENE(int, BaselineSize, n);
	DECLARE_FIELD_GENE(int, BaselineStyle, n);
	
public:
	inline	bool		*GetEnableBaseline(){ return this->m_pbEnableBaseline; }
	inline	bool		IsEnableXBaseline(){ return this->m_pbEnableBaseline[0]; }
	inline	void		SetEnableXBaseline(bool enable){ this->m_pbEnableBaseline[0] = enable; }
	inline	bool		IsEnableYBaseline(){ return this->m_pbEnableBaseline[1]; }
	inline	void		SetEnableYBaseline(bool enable){ this->m_pbEnableBaseline[1] = enable; }
	inline	bool		IsEnableZBaseline(){ return this->m_pbEnableBaseline[2]; }
	inline	void		SetEnableZBaseline(bool enable){ this->m_pbEnableBaseline[2] = enable; }

	inline	double		*GetBaseline(){ return this->m_pfBaseline; }
	inline	double		GetXBaseline(){ return this->m_pfBaseline[0]; }
	inline	void		SetXBaseline(double bl){ this->m_pfBaseline[0] = bl; }
	inline	double		GetYBaseline(){ return this->m_pfBaseline[1]; }
	inline	void		SetYBaseline(double bl){ this->m_pfBaseline[1] = bl; }
	inline	double		GetZBaseline(){ return this->m_pfBaseline[2]; }
	inline	void		SetZBaseline(double bl){ this->m_pfBaseline[2] = bl; }

	inline	bool		IsBaselineChanged(){return memcmp(this->m_pfBaseline, this->m_pfLastBaseline, sizeof(DataT)/sizeof(double)*sizeof(double))!=0;}
};

Declare_Namespace_End