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
#include "../PlotBasicImpl.h"
#include "PlotData.h"
#include "PlotDataBaseLineImpl.h"
#include "PlotDataFillImpl.h"
#include "PlotDataMarkerImpl.h"
#include "PlotDataBarImpl.h"
#include "PlotDataErrorBarImpl.h"
#include "PlotDataComplexColorImpl.h"
#include "PlotDataHistoImpl.h"
#include "PlotDataPointInfoImpl.h"
#include "PlotDataSpanImpl.h"
#include "PlotDataInfoImpl.h"
#include "PlotDataReadWriteImpl.h"

//#include "../DataSet.h"

Declare_Namespace_CChart

template<typename DataT>
class CDataSet;

template<typename DataT>
class	CPlotDataImpl : public CPlotData<DataT>,
						public CPlotDataBaselineImpl<CPlotDataImpl<DataT>, DataT>,
						public CPlotDataFillImpl<CPlotDataImpl<DataT> >,
						public CPlotDataMarkerImpl<CPlotDataImpl<DataT> >,
						public CPlotDataBarImpl<CPlotDataImpl<DataT> >,
						public CPlotDataErrorBarImpl<CPlotDataImpl<DataT> >,
						public CPlotDataComplexColorImpl<CPlotDataImpl<DataT> >,
						public CPlotDataHistoImpl<CPlotDataImpl<DataT> >,
						public CPlotDataPointInfoImpl<CPlotDataImpl<DataT> >,
						public CPlotDataSpanImpl<CPlotDataImpl<DataT> >,
						public CPlotDataInfoImpl<CPlotDataImpl<DataT> >,
						public CPlotDataReadWriteImpl<CPlotDataImpl<DataT>, DataT>
{
public:
	CPlotDataImpl(CPlotBasicImpl *pT);
	virtual ~CPlotDataImpl();

	DECLARE_SETTING_FUNCS(CPlotDataImpl);
	DECLARE_MYSERIAL(CPlotDataImpl);
protected:
	CPlotBasicImpl	*m_pPlot;
	CDataSet<DataT>	*m_pDataSet;

public:
	inline	CPlotBasicImpl	*GetPlot(){return this->m_pPlot;}
	inline	CPlotBasicImpl	*GetPlotConst()const{return this->m_pPlot;}
	inline	void		SetPlot(CPlotBasicImpl *plot){this->m_pPlot = plot;}
	inline	CDataSet<DataT>	*GetDataSet(){return this->m_pDataSet;}
	inline	CDataSet<DataT>	*GetDataSetConst()const{return this->m_pDataSet;}
	inline	void		SetDataSet(CDataSet<DataT> *pDataSet){this->m_pDataSet = pDataSet;}
	
	void	GetDataRange();
	void	GetDataRange(int whichDim);
	using CPlotDataRange<DataT>::GetDataRange; /* [FIX PD-D-07] expose base overload */

protected:
	bool	CreateClipData(int whichDim, const double *range);
	tstring	GetPlotName();

protected:
	int		CreateCompactData(const RECT &plotRect, const double **ppfRange);
	bool	IsDataScaleNeeded(const RECT &plotRect, const double **ppfRange);

	bool	ComputeScreenPointsInfo( CLineSeg &lSeg, const vector<DataT, AlignedAllocator<DataT> > &vData);
	bool	ComputeScreenPointsCord( const RECT &plotRect, const double **ppfRange, CLineSeg &lSeg, const vector<DataT, AlignedAllocator<DataT> > &vData );
	bool	CreateScreenPoints( const RECT &plotRect, const double **ppfRange, CLineSeg &lSeg);
	bool	CreateScreenLineSegs( const RECT &plotRect, const double **ppfRange);
	void	ClearScreenPoints();
	void	ClearLineSeg(CLineSeg &lSeg);

	bool	ComputeScreenPointsCordFast( const RECT &plotRect, const double **ppfRange, CLineSeg &lSeg, const vector<DataT, AlignedAllocator<DataT> > &vData );
	bool	CreateScreenPointsFast( const RECT &plotRect, const double **ppfRange, CLineSeg &lSeg);

	void	DrawCurveOnly( HDC hDC, const RECT &plotRect, const double **ppfRange );
	void	DrawAdditionalPre( HDC hDC, const RECT &plotRect, const double **ppfRange );
	void	DrawAdditionalPost( HDC hDC, const RECT &plotRect, const double **ppfRange );
public:
	void	DrawPlotData(HDC hDC, const RECT &plotRect, const double **ppfRange);
	bool	CreateScreenPointsFaster( const RECT &plotRect, const double **ppfRange );
	void	DrawPlotDataFast(HDC hDC, const RECT &plotRect, const double **ppfRange);
};

template<typename DataT>
CPlotDataImpl<DataT>::CPlotDataImpl(CPlotBasicImpl *pT): m_pPlot(pT), m_pDataSet(0)
{

}

template<typename DataT>
CPlotDataImpl<DataT>::~CPlotDataImpl()
{
	this->m_pPlot = 0;
	this->m_pDataSet = 0;
}

template<typename DataT>
void	CPlotDataImpl<DataT>::CopySettings(const CPlotDataImpl *src)
{
	SetPlot(src->GetPlotConst());
	SetDataSet(src->GetDataSetConst());
	CPlotData<DataT>::CopySettings(src);
	CPlotDataBaselineImpl<CPlotDataImpl<DataT>, DataT>::CopySettings(src); /* [FIX PD-D-01] */
	CPlotDataFillImpl<CPlotDataImpl<DataT> >::CopySettings(src);
	CPlotDataMarkerImpl<CPlotDataImpl<DataT> >::CopySettings(src);
	CPlotDataBarImpl<CPlotDataImpl<DataT> >::CopySettings(src);
	CPlotDataErrorBarImpl<CPlotDataImpl<DataT> >::CopySettings(src);
	CPlotDataComplexColorImpl<CPlotDataImpl<DataT> >::CopySettings(src);
	CPlotDataHistoImpl<CPlotDataImpl<DataT> >::CopySettings(src);
	CPlotDataPointInfoImpl<CPlotDataImpl<DataT> >::CopySettings(src);
	CPlotDataSpanImpl<CPlotDataImpl<DataT> >::CopySettings(src);
	CPlotDataInfoImpl<CPlotDataImpl<DataT> >::CopySettings(src);
	CPlotDataReadWriteImpl<CPlotDataImpl<DataT>, DataT>::CopySettings(src);
}

template<typename DataT>
void	CPlotDataImpl<DataT>::CopyAll(const CPlotDataImpl *src)
{
	SetPlot(src->GetPlotConst());
	SetDataSet(src->GetDataSetConst());
	CPlotData<DataT>::CopyAll(src);
	CPlotDataBaselineImpl<CPlotDataImpl<DataT>, DataT>::CopyAll(src); /* [FIX PD-D-01] */
	CPlotDataFillImpl<CPlotDataImpl<DataT> >::CopyAll(src);
	CPlotDataMarkerImpl<CPlotDataImpl<DataT> >::CopyAll(src);
	CPlotDataBarImpl<CPlotDataImpl<DataT> >::CopyAll(src);
	CPlotDataErrorBarImpl<CPlotDataImpl<DataT> >::CopyAll(src);
	CPlotDataComplexColorImpl<CPlotDataImpl<DataT> >::CopyAll(src);
	CPlotDataHistoImpl<CPlotDataImpl<DataT> >::CopyAll(src);
	CPlotDataPointInfoImpl<CPlotDataImpl<DataT> >::CopyAll(src);
	CPlotDataSpanImpl<CPlotDataImpl<DataT> >::CopyAll(src);
	CPlotDataInfoImpl<CPlotDataImpl<DataT> >::CopyAll(src);
	CPlotDataReadWriteImpl<CPlotDataImpl<DataT>, DataT>::CopyAll(src);
}

template<typename DataT>
void	CPlotDataImpl<DataT>::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForPlotDataImpl);

	CPlotData<DataT>::Serialize(ar);
	CPlotDataFillImpl<CPlotDataImpl<DataT> >::Serialize(ar);
	CPlotDataMarkerImpl<CPlotDataImpl<DataT> >::Serialize(ar);
	CPlotDataBarImpl<CPlotDataImpl<DataT> >::Serialize(ar);
	CPlotDataErrorBarImpl<CPlotDataImpl<DataT> >::Serialize(ar);
	CPlotDataComplexColorImpl<CPlotDataImpl<DataT> >::Serialize(ar);
	CPlotDataHistoImpl<CPlotDataImpl<DataT> >::Serialize(ar);
	CPlotDataPointInfoImpl<CPlotDataImpl<DataT> >::Serialize(ar);
	CPlotDataSpanImpl<CPlotDataImpl<DataT> >::Serialize(ar);
	CPlotDataInfoImpl<CPlotDataImpl<DataT> >::Serialize(ar);
	CPlotDataReadWriteImpl<CPlotDataImpl<DataT>, DataT>::Serialize(ar);

	/* [FIX PD-ARCH-EXT] backward-compatible tail extension. */
	{
		const tstring magic = _T("PD_EXT_V1");
		if(ar.IsStoreing())
		{
			ar << magic;
			CPlotDataBaselineImpl<CPlotDataImpl<DataT>, DataT>::Serialize(ar); /* PD-D-01 */
			int v = this->IsDataFillCoverBaseline()?1:0; ar << v;             /* PD-C-01 */
			v = this->IsAutoRemoveFirstPointSafeButSlow()?1:0; ar << v;       /* PD-D-03 */
		}
		else
		{
			std::fstream::pos_type saved = ar.TellPos();
			tstring probe; ar >> probe;
			if(probe == magic)
			{
				CPlotDataBaselineImpl<CPlotDataImpl<DataT>, DataT>::Serialize(ar); /* PD-D-01 */
				int v = 0; ar >> v; this->SetDataFillCoverBaseline(v!=0);          /* PD-C-01 */
				v = 0; ar >> v; this->SetAutoRemoveFirstPointSafeButSlow(v!=0);    /* PD-D-03 */
			}
			else
			{
				ar.SeekPos(saved); /* old archive: no extension, rewind */
			}
		}
	}
}

template<typename DataT>
void	CPlotDataImpl<DataT>::GetDataRange(  )
{
	int nDataDim = sizeof(DataT)/sizeof(double);

	if(this->m_bDataRangeSet == false)
	{
		this->m_bDataRangeSet = true;
		
		int i;
		for(i=0; i<nDataDim; ++i)
		{
			GetDataRange(i);
		}
	}
}

template<typename DataT>
void	CPlotDataImpl<DataT>::GetDataRange(int whichDim)
{
	int nDataDim = sizeof(DataT)/sizeof(double);
	if(whichDim<0 || whichDim>=nDataDim)return;

	if(this->m_bSortedIndeed && whichDim == this->m_nWhichDimSorted)
	{
		if(this->m_pvData->size()<=0)
		{
			this->m_ppfDataRange[whichDim][0] = fMaxVal;
			this->m_ppfDataRange[whichDim][1] = -fMaxVal;
		}
		else
		{
			if(!this->m_bVirtual)
			{
				this->m_ppfDataRange[whichDim][0] = min(this->m_pvData->front().val[whichDim], this->m_pvData->back().val[whichDim]);
				this->m_ppfDataRange[whichDim][1] = max(this->m_pvData->front().val[whichDim], this->m_pvData->back().val[whichDim]);
			}
			else
			{
				this->GetRangeDB(this->m_ppfDataRange[whichDim], whichDim);
			}
		}
	}
	else
	{
		if(!this->m_bVirtual)
		{
			ComputeDataRange(*this->m_pvData, whichDim, this->m_ppfDataRange[whichDim]);
		}
		else
		{
			this->GetRangeDB(this->m_ppfDataRange[whichDim], whichDim);
		}

		if(IsErrorBarMode())
		{
			vector<double> vVal;
			for(int j = 0; j < GetDataCount(); ++j)
			{
				vVal.push_back((*this->m_pvData)[j].val[whichDim]);
			}
			this->MyAdjustDataErrorBar(whichDim, vVal, this->m_ppfDataRange[whichDim]);//调整误差棒数据后压入数据范围
		}
	}
}

template<typename DataT>
bool	CPlotDataImpl<DataT>::CreateClipData(int whichDim, const double *range)
{
//	int nDataDim = sizeof(DataT)/sizeof(double);
	if(whichDim<0 || whichDim>=sizeof(DataT)/sizeof(double))return false;

	if(!this->m_bSorted)
	{
		switch(whichDim)
		{
		case 0:
			this->m_nSortType = kSortXInc;
			break;
		case 1:
			this->m_nSortType = kSortYInc;
			break;
		case 2:
			this->m_nSortType = kSortZInc;
			break;
		default:
			this->m_nSortType = kSortXInc;
		}
		SortData();
		this->m_bSorted = true;
	}
	int i, i1, i2;
	i1 = (int)this->m_pvData->size();
	i2 = -1;
	for(i=0; i<(int)this->m_pvData->size(); ++i)
	{
		if((*this->m_pvData)[i].val[whichDim]>=range[0])
		{
			i1 = i;
			break;
		}
	}
	for(i=(int)this->m_pvData->size()-1; i>=0; i--)
	{
		if((*this->m_pvData)[i].val[whichDim]<=range[1])
		{
			i2 = i;
			break;
		}
	}
	if(i1 == this->m_pvData->size() || i2 == -1 )
	{
		i1 = i2 = -1;
	}
	else
	{
		if(i1>0)i1--;
		if(i2<(int)this->m_pvData->size()-1)i2++;
	}

	if(i1==i2)return false;

	this->m_pnClipRange[0] = i1;
	this->m_pnClipRange[1] = i2;

	this->m_bCompactDraw = true;
	this->m_vDrawData.clear();
	for(i=i1; i<=i2; ++i)
	{
		this->m_vDrawData.push_back((*this->m_pvData)[i]);
	}
	return true;
}

template<typename DataT>
tstring	CPlotDataImpl<DataT>::GetPlotName()
{
	return GetPlot()->GetPlotName();
}

template<typename DataT>
void	CPlotDataImpl<DataT>::ClearScreenPoints()
{
	while(this->m_vpLineSegs.size()>0)
	{
		delete this->m_vpLineSegs.back();
		this->m_vpLineSegs.pop_back();
	}
	this->m_lnSeg.Free();
}

template<typename DataT>
void	CPlotDataImpl<DataT>::ClearLineSeg(CLineSeg &lSeg)
{
	lSeg.Free();
}

template<>
int	CPlotDataImpl<DataPoint2D>::CreateCompactData(const RECT &plotRect, const double **ppfRange);
template<>
bool	CPlotDataImpl<DataPoint2D>::IsDataScaleNeeded( const RECT &plotRect, const double **ppfRange );
template<>
bool	CPlotDataImpl<DataPoint2D>::CreateScreenPoints( const RECT &plotRect, const double **ppfRange, CLineSeg &lSeg);//, int &MPts, int &nPts4Fill );
template<>
bool	CPlotDataImpl<DataPoint2D>::CreateScreenLineSegs( const RECT &plotRect, const double **ppfRange);
template<>
void	CPlotDataImpl<DataPoint2D>::DrawCurveOnly( HDC hDC, const RECT &plotRect, const double **ppfRange );
template<>
void	CPlotDataImpl<DataPoint2D>::DrawAdditionalPre( HDC hDC, const RECT &plotRect, const double **ppfRange );
template<>
void	CPlotDataImpl<DataPoint2D>::DrawAdditionalPost( HDC hDC, const RECT &plotRect, const double **ppfRange );
template<>
void	CPlotDataImpl<DataPoint2D>::DrawPlotData(HDC hDC, const RECT &plotRect, const double **ppfRange);
Declare_Namespace_End
