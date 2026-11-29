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
#include "../CChartNameSpace.h"
#include "../MyArchive.h"
#include "../MyDeclares.h"
#include <windows.h>

using namespace std;

Declare_Namespace_CChart

class CLineSeg
{
public:
	CLineSeg() : m_pPoints(0)
	{
		this->m_nDatas = this->m_nPts = this->m_nPts4Fill = 0;
	}
	virtual ~CLineSeg()
	{
		Free();
	}

	void		CopySettings(const CLineSeg *src)
	{
		this->m_nDatas = src->m_nDatas;
		this->m_nPts = src->m_nPts;
		this->m_nPts4Fill = src->m_nPts4Fill;
	}
	void		CopyAll(const CLineSeg *src)
	{
		CopySettings(src);
		Malloc(this->m_nPts4Fill);
		if(this->m_pPoints && src->m_pPoints)
		{
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
			memcpy_s(this->m_pPoints, this->m_nPts4Fill*sizeof(POINT), src->m_pPoints, this->m_nPts4Fill*sizeof(POINT));
#else
			memcpy(this->m_pPoints, src->m_pPoints, this->m_nPts4Fill*sizeof(POINT));
#endif
		}
	}

	void		Serialize(CMyArchive &ar)
	{
		DECLARE_SERIAL_HEADER(ForLineSeg);

		DECLARE_SERIAL_MEMBER(Datas, n);
		DECLARE_SERIAL_MEMBER(Pts, n);
		DECLARE_SERIAL_MEMBER(Pts4Fill, n);

		if(this->m_nPts4Fill<=0)return;

		if(!ar.IsStoreing())
		{
			Malloc(this->m_nPts4Fill);
		}

		for(int i=0; i<this->m_nPts4Fill; ++i)
		{
			DECLARE_SERIAL_MEMBER(Points[i], p);
		}
	}
	
public:
	int		m_nDatas, m_nPts, m_nPts4Fill;
	POINT	*m_pPoints;
	
public:
	/* [FIX PP-F3a] The capacity of the POINT buffer is kept in a small header
	   that is allocated in front of the array.  When the new request fits into
	   the buffer that is already there, the buffer is reused instead of being
	   deleted and allocated again, which removes the heap churn of every
	   re-scale.

	   The header keeps the class layout, the vtable and the archive slots
	   completely untouched: no data member is added to CLineSeg and no
	   virtual function is added or removed.  m_pPoints still points to the
	   first POINT, so every existing user of the array is unaffected. */
	struct CLineSegBufHeader
	{
		int		nMagic;
		int		nCapacity;
		int		nHiddenSig;	/* [FIX PP-F7a1] */
	};
	enum { LINE_SEG_BUF_MAGIC = 0x4C534742 }; /* 'LSGB' */

	int GetBufferCapacity() const
	{
		if(!this->m_pPoints)return 0;
		const CLineSegBufHeader *pHdr = (const CLineSegBufHeader *)((const char *)this->m_pPoints - sizeof(CLineSegBufHeader));
		if(pHdr->nMagic != (int)LINE_SEG_BUF_MAGIC)return 0;
		return pHdr->nCapacity;
	}

	/* [FIX PP-F7a2] The signature of the hidden-segment set that produced the
	   current coordinates is kept in the buffer header.  The header belongs
	   to the instance that owns the buffer, so every plot-data series keeps
	   its own state.  No data member is added to CLineSeg and no virtual
	   function is added or removed: the class layout, the vtable and the
	   archive slots stay untouched. */
	enum { LINE_SEG_HIDSIG_UNKNOWN = -1 };

	int GetHiddenSig() const
	{
		if(!this->m_pPoints)return (int)LINE_SEG_HIDSIG_UNKNOWN;
		const CLineSegBufHeader *pHdr = (const CLineSegBufHeader *)((const char *)this->m_pPoints - sizeof(CLineSegBufHeader));
		if(pHdr->nMagic != (int)LINE_SEG_BUF_MAGIC)return (int)LINE_SEG_HIDSIG_UNKNOWN;
		return pHdr->nHiddenSig;
	}
	void SetHiddenSig(int sig)
	{
		if(!this->m_pPoints)return;
		CLineSegBufHeader *pHdr = (CLineSegBufHeader *)((char *)this->m_pPoints - sizeof(CLineSegBufHeader));
		if(pHdr->nMagic != (int)LINE_SEG_BUF_MAGIC)return;
		pHdr->nHiddenSig = sig;
	}

	int Malloc(int length)
	{
		if(length<=0)return 0;

		/* [FIX PP-F3a] the buffer is already big enough -> reuse it */
		if(this->m_pPoints && GetBufferCapacity() >= length)
		{
			this->m_nPts4Fill = length;
			return length;
		}

		this->m_nPts4Fill = length;

		Free();

		char *pRaw = new char[sizeof(CLineSegBufHeader) + length*sizeof(POINT)];
		CLineSegBufHeader *pHdr = (CLineSegBufHeader *)pRaw;
		pHdr->nMagic = (int)LINE_SEG_BUF_MAGIC;
		pHdr->nCapacity = length;
		pHdr->nHiddenSig = (int)LINE_SEG_HIDSIG_UNKNOWN; /* [FIX PP-F7a3] */
		this->m_pPoints = (POINT *)(pRaw + sizeof(CLineSegBufHeader));
		if(this->m_pPoints)
		{
			return length;
		}
		else
		{
			return 0;
		}
	}
	void Free()
	{
		if(this->m_pPoints)
		{
			/* [FIX PP-F3a] the buffer carries its header in front of the array */
			char *pRaw = (char *)this->m_pPoints - sizeof(CLineSegBufHeader);
			CLineSegBufHeader *pHdr = (CLineSegBufHeader *)pRaw;
			if(pHdr->nMagic == (int)LINE_SEG_BUF_MAGIC)
			{
				pHdr->nMagic = 0;
				delete [] pRaw;
			}
			this->m_pPoints = 0;
		}
//		m_nDatas = m_nPts = m_nPts4Fill = 0;
	}
};

template<typename DataT>
class CPlotDataDraw
{
public:
	CPlotDataDraw()
	{
		SetDefaults();
	}
	virtual ~CPlotDataDraw(){}

	void	SetDefaults()
	{
		this->m_xScale = 1.0;
		this->m_yScale = 1.0;
		this->m_nOldType = kXYPlotConnect;

		for(int i=0; i<sizeof(DataT)/sizeof(double); ++i)
		{
			memset(this->m_pfOldRange[i], 0, 2*sizeof(double));
		}
		
		SetRectEmpty(&this->m_rctOldPlot);
		this->m_vDrawData.clear();
		this->m_bDrawDataChanged = true;
		this->m_nDrawDataOldSize = 0;
	
		this->m_bForceUpdate = true;
		this->m_bOptimizeUpdate = false;

		this->m_bCompactDraw = false;
	}

	void	CopySettings(const CPlotDataDraw *src)
	{
		this->m_xScale = src->m_xScale;
		this->m_yScale = src->m_yScale;
		for(int i=0; i<sizeof(DataT)/sizeof(double); ++i)
		{
			this->m_pfOldRange[i][0] = src->m_pfOldRange[i][0];
			this->m_pfOldRange[i][1] = src->m_pfOldRange[i][1];
		}
		DECLARE_MEMBER_SET(OldType, n);
		DECLARE_MEMBER_SET(OldPlot, rct);
		DECLARE_MEMBER_SET(DrawData, v);
		DECLARE_MEMBER_SET(DrawDataOldSize, n);
		DECLARE_MEMBER_SET(ForceUpdate, b);
		DECLARE_MEMBER_SET(OptimizeUpdate, b);
		DECLARE_MEMBER_SET(CompactDraw, b);
		DECLARE_MEMBER_SET(DrawDataChanged, b);
	}

	void	CopyAll(const CPlotDataDraw *src)
	{
		CopySettings(src);
		this->m_lnSeg.CopyAll(&src->m_lnSeg);
		ClearLineSegs();
		this->m_vpLineSegs.resize(src->m_vpLineSegs.size());
		for(size_t i=0; i<this->m_vpLineSegs.size(); ++i)
		{
			this->m_vpLineSegs[i] = new CLineSeg;
			this->m_vpLineSegs[i]->CopyAll(src->m_vpLineSegs[i]);
		}
	}

	void	Serialize(CMyArchive &ar)
	{
		DECLARE_SERIAL_HEADER(ForPlotDataDraw);
		
		DECLARE_SERIAL_MEMBER(Scale, x);
		DECLARE_SERIAL_MEMBER(Scale, y);
		for(int i=0; i<sizeof(DataT)/sizeof(double); ++i)
		{
			DECLARE_SERIAL_MEMBER(OldRange[i][0], pf);
			DECLARE_SERIAL_MEMBER(OldRange[i][1], pf);
		}

		DECLARE_SERIAL_MEMBER(OldType, n);
		DECLARE_SERIAL_MEMBER(OldPlot, rct);
		DECLARE_SERIAL_MEMBER(DrawData, v);
		DECLARE_SERIAL_MEMBER(DrawDataOldSize, n);
		DECLARE_SERIAL_MEMBER(ForceUpdate, b);
		DECLARE_SERIAL_MEMBER(OptimizeUpdate, b);
		DECLARE_SERIAL_MEMBER(CompactDraw, b);
		DECLARE_SERIAL_MEMBER(DrawDataChanged, b);

		this->m_lnSeg.Serialize(ar);
		
		int m_nCount = (int)this->m_vpLineSegs.size();
		DECLARE_SERIAL_MEMBER(Count, n);
		if(m_nCount<=0)return;
		if(!ar.IsStoreing())
		{
			ClearLineSegs();
			this->m_vpLineSegs.resize(m_nCount);

			for(size_t i=0; i<this->m_vpLineSegs.size(); ++i)
			{
				this->m_vpLineSegs[i] = new CLineSeg;
			}
		}
		for(size_t i=0; i<this->m_vpLineSegs.size(); ++i)
		{
			this->m_vpLineSegs[i]->Serialize(ar);
		}
	}

public:
	// for redraw
	CLineSeg	m_lnSeg;
	vector<CLineSeg*>	m_vpLineSegs;
	double		m_xScale, m_yScale;
	double		m_pfOldRange[sizeof(DataT)/sizeof(double)][2];
	
	DECLARE_FIELD_BOOL_PUB(int, OldType, n);
	DECLARE_FIELD_GENE_PUB(RECT, OldPlot, rct);
	DECLARE_FIELD_GENE_PUB(MyVData2D, DrawData, v);
	DECLARE_FIELD_GENE_PUB(int, DrawDataOldSize, n);
	DECLARE_FIELD_BOOL_PUB(bool, ForceUpdate, b);
	DECLARE_FIELD_BOOL_PUB(bool, OptimizeUpdate, b);
	DECLARE_FIELD_BOOL_PUB(bool, CompactDraw, b);
	DECLARE_FIELD_BOOL_PUB(bool, DrawDataChanged, b);
protected:
	void		ClearLineSegs()
	{
		while(this->m_vpLineSegs.size()>0)
		{
			delete this->m_vpLineSegs.back();
			this->m_vpLineSegs.pop_back();
		}
	}
};

/* [FIX PP-F6a] Reuse the screen coordinates that the main curve has already
   computed.  This is permitted only when the overlay mapping would be
   bit-for-bit the same: linear axes, no baseline, no compact/clipped/dragged
   data, no plot offset and a known data-index -> screen-index translation.
   Otherwise the caller falls back to its original mapping code.  No class
   layout, virtual function or archive slot is changed. */
template<typename PlotDataT>
static bool F6GetCachedScreenPoint(PlotDataT *pT, int nIdx, POINT &pt)
{
	if(!pT || !pT->IsVisible())return false;
	if(pT->IsEnableXBaseline() || pT->IsEnableYBaseline())return false;
	if(pT->GetPlot()->IsXLogarithm() || pT->GetPlot()->IsYLogarithm())return false;
	if(pT->IsCompactDraw() || pT->IsClipData() || pT->IsDragMoved())return false;
	SIZE off = pT->GetPlotOffset();
	if(off.cx != 0 || off.cy != 0)return false;

	const CLineSeg &seg = pT->m_lnSeg;
	if(!seg.m_pPoints || nIdx < 0 || nIdx >= seg.m_nDatas ||
	   seg.m_nDatas != pT->GetDataCount())return false;

	int k = -1;
	switch(pT->GetRealPlotType())
	{
	case kXYPlotScatter:
	case kXYPlotConnect:
	case kXYPlotBezier:
	case kXYPlotBar:
		k = nIdx;
		break;
	case kXYPlotStepHV:
	case kXYPlotStepVH:
		k = 2*nIdx;
		break;
	case kXYPlotStepHVH:
	case kXYPlotStepVHV:
		k = 3*nIdx;
		break;
	default:
		return false;
	}
	if(k < 0 || k >= seg.m_nPts)return false;
	pt = seg.m_pPoints[k];
	return true;
}

Declare_Namespace_End