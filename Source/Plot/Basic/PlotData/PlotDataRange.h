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

#include "../PlotUtility.h"

Declare_Namespace_CChart

template<typename DataT>
class CPlotDataRange
{
public:
	CPlotDataRange()
	{
		SetDefaults();
	};
	virtual ~CPlotDataRange(){};

	void	SetDefaults()
	{
		for(int i=0; i<sizeof(DataT)/sizeof(double); ++i)
		{
			this->m_ppfDataRange[i][0]=fMaxVal;
			this->m_ppfDataRange[i][1]=-fMaxVal;
		}
	}

	void	CopySettings(const CPlotDataRange *src)
	{
		for(int i=0; i<sizeof(DataT)/sizeof(double); ++i)
		{
			this->m_ppfDataRange[i][0] = src->m_ppfDataRange[i][0];
			this->m_ppfDataRange[i][1] = src->m_ppfDataRange[i][1];
		}
		DECLARE_MEMBER_SET(DataRangeSet, b);
	}
	void	CopyAll(const CPlotDataRange *src)
	{
		CopySettings(src);
	}

	void	Serialize(CMyArchive &ar)
	{
		DECLARE_SERIAL_HEADER(ForPlotDataRange);

		for(int i=0; i<sizeof(DataT)/sizeof(double); ++i)
		{
			DECLARE_SERIAL_MEMBER(DataRange[i][0], ppf);
			DECLARE_SERIAL_MEMBER(DataRange[i][1], ppf);
		}
		DECLARE_SERIAL_MEMBER(DataRangeSet, b);
	}

protected:
	// for data range
	double		m_ppfDataRange[sizeof(DataT)/sizeof(double)][2];
	DECLARE_FIELD_BOOL_V(bool, DataRangeSet, b);

public:
	inline	double		*GetDataRange1D(int whichDim){ return this->m_ppfDataRange[whichDim]; }
	inline	double		*GetXDataRange(){ return this->m_ppfDataRange[0]; }
	inline	double		*GetYDataRange(){ return this->m_ppfDataRange[1]; }
	inline	double		*GetZDataRange(){ return this->m_ppfDataRange[2]; }
	inline	void		GetXDataRange(double *range)
	{
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
		memcpy_s(range, 2*sizeof(double), this->m_ppfDataRange[0], 2*sizeof(double));
#else
		memcpy(range, this->m_ppfDataRange[0], 2*sizeof(double));
#endif
	}
	inline	void		GetYDataRange(double *range)
	{
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
		memcpy_s(range, 2*sizeof(double), this->m_ppfDataRange[1], 2*sizeof(double));
#else
		memcpy(range, this->m_ppfDataRange[1], 2*sizeof(double));
#endif
	}
	inline	void		GetZDataRange(double *range)
	{
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
		memcpy_s(range, 2*sizeof(double), this->m_ppfDataRange[2], 2*sizeof(double));
#else
		memcpy(range, this->m_ppfDataRange[2], 2*sizeof(double));
#endif
	}
	inline	void		GetDataRange(double *xRange, double *yRange)
	{
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
		memcpy_s(xRange, 2*sizeof(double), this->m_ppfDataRange[0], 2*sizeof(double));
		memcpy_s(yRange, 2*sizeof(double), this->m_ppfDataRange[1], 2*sizeof(double));
#else
		memcpy(xRange, this->m_ppfDataRange[0], 2*sizeof(double));
		memcpy(yRange, this->m_ppfDataRange[1], 2*sizeof(double));
#endif
	}
	inline	double		GetXDataRangeLow(){return this->m_ppfDataRange[0][0];}
	inline	double		GetXDataRangeHigh(){return this->m_ppfDataRange[0][1];}
	inline	double		GetYDataRangeLow(){return this->m_ppfDataRange[1][0];}
	inline	double		GetYDataRangeHigh(){return this->m_ppfDataRange[1][1];}
	inline	double		GetZDataRangeLow(){return this->m_ppfDataRange[2][0];}
	inline	double		GetZDataRangeHigh(){return this->m_ppfDataRange[2][1];}
	inline	void		SetXDataRange(double low, double high) { this->m_ppfDataRange[0][0] = low; this->m_ppfDataRange[0][1] = high; }
	inline	void		SetYDataRange(double low, double high) { this->m_ppfDataRange[1][0] = low; this->m_ppfDataRange[1][1] = high; }
	inline	void		SetZDataRange(double low, double high) { this->m_ppfDataRange[2][0] = low; this->m_ppfDataRange[2][1] = high; }
	inline	void		SetXDataRange(double *range)
	{
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
		memcpy_s(this->m_ppfDataRange[0], 2*sizeof(double), range, 2*sizeof(double));
#else
		memcpy(this->m_ppfDataRange[0], range, 2*sizeof(double));
#endif
	}
	inline	void		SetYDataRange(double *range)
	{
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
		memcpy_s(this->m_ppfDataRange[1], 2*sizeof(double), range, 2*sizeof(double));
#else
		memcpy(this->m_ppfDataRange[1], range, 2*sizeof(double));
#endif
	}
	inline	void		SetZDataRange(double *range)
	{
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
		memcpy_s(this->m_ppfDataRange[2], 2*sizeof(double), range, 2*sizeof(double));
#else
		memcpy(this->m_ppfDataRange[2], range, 2*sizeof(double));
#endif
	}
	inline	void		SetDataRange(double *xRange, double *yRange) {SetXDataRange(xRange); SetYDataRange(yRange); }

public:
	void				UpdateRange(const DataT &data);
	void				UpdateRange(double val, int nWhichDim);
	bool				IsRangeUpdateNeeded();
};

template<typename DataT>
void	CPlotDataRange<DataT>::UpdateRange(const DataT &data)
{
	int i;
	for(i=0; i<sizeof(DataT)/sizeof(double); ++i)
	{
		if(data.val[i]<this->m_ppfDataRange[i][0])this->m_ppfDataRange[i][0]=data.val[i];
		if(data.val[i]>this->m_ppfDataRange[i][1])this->m_ppfDataRange[i][1]=data.val[i];
	}
}

template<typename DataT>
void	CPlotDataRange<DataT>::UpdateRange(double val, int nWhichDim)
{
	if(nWhichDim<0 || nWhichDim>=sizeof(DataT)/sizeof(double))return;
	
	if(val<this->m_ppfDataRange[nWhichDim][0])this->m_ppfDataRange[nWhichDim][0]=val;
	if(val>this->m_ppfDataRange[nWhichDim][1])this->m_ppfDataRange[nWhichDim][1]=val;
}

template<typename DataT>
bool	CPlotDataRange<DataT>::IsRangeUpdateNeeded()
{
	//if(vDataAdd.size()>0 || vDataRmv.size()>0)return true;
	int i;
	for(i=0; i<sizeof(DataT)/sizeof(double); ++i)
	{
		if(this->m_ppfDataRange[i][0]>this->m_ppfDataRange[i][1])return true;
	}
	
	return false;
}

Declare_Namespace_End