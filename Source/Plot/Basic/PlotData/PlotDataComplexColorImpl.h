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

#include "PlotDataComplexColor.h"

Declare_Namespace_CChart

template<class PlotDataT>
class	CPlotDataComplexColorImpl : public CPlotDataComplexColor
{
public:
	CPlotDataComplexColorImpl();
	virtual	~CPlotDataComplexColorImpl();

public:
	bool			CheckSegColors();

	/* [FIX PP-F5a1] the number of the segment colours whose value is inside
	   the data range; nFirst receives the index of the first one.  The
	   colours outside the range are not removed from the list of the user
	   any more, they are only left out of the drawing. */
	int			GetSegColorRange(int &nFirst);

	void			InitPointColors(COLORREF crDef);
};

template<class PlotDataT>
CPlotDataComplexColorImpl<PlotDataT>::CPlotDataComplexColorImpl()
{
	PlotDataT* pT = static_cast<PlotDataT*>(this);
}

template<class PlotDataT>
CPlotDataComplexColorImpl<PlotDataT>::~CPlotDataComplexColorImpl()
{
	PlotDataT* pT = static_cast<PlotDataT*>(this);
}

template<class PlotDataT>
int	CPlotDataComplexColorImpl<PlotDataT>::GetSegColorRange(int &nFirst)
{
	PlotDataT* pT = static_cast<PlotDataT*>(this);

	/* [FIX PP-F5i1] */
	double xmin = 0.0, xmax = 1.0; /* [FIX PD-B-11] initialize */
	switch(this->m_nMultiColorInputType)
	{
	case kInputColorByPointRatio:
		xmin = 0.0;
		xmax = 1.0;
		break;
	case kInputColorByXVal:
		xmin = pT->GetXDataRange()[0];
		xmax = pT->GetXDataRange()[1];
		break;
	case kInputColorByYVal:
		xmin = pT->GetYDataRange()[0];
		xmax = pT->GetYDataRange()[1];
		break;
	default: /* [FIX PD-B-11] keep initialized defaults */
		break;
	}
	/* [FIX PP-F5i2] */

	/* [FIX PP-F5a1] the colours are sorted by value, so the ones that are
	   inside the data range are a continuous sub range of the list */
	const std::vector<SegmentColor> &vSeg = this->m_vSegColors;
	int nCount = (int)vSeg.size();
	int i0 = 0;
	while(i0 < nCount && vSeg[i0].val < xmin) ++i0;
	int i1 = nCount;
	while(i1 > i0 && vSeg[i1-1].val > xmax) --i1;

	nFirst = i0;
	return i1 - i0;
}

template<class PlotDataT>
bool	CPlotDataComplexColorImpl<PlotDataT>::CheckSegColors()
{
	/* [FIX PP-F5a2] The segment colours are only brought into the canonical
	   order: one entry per value and the entries sorted by value.  The
	   entries whose value is outside the data range are NOT erased any
	   more - the renderer uses the sub range that is inside the range
	   (GetSegColorRange).  Erasing them destroyed the colours of the user
	   for ever as soon as they left the range, and it was done again on
	   every single frame. */
	std::vector<SegmentColor> &vSeg = this->m_vSegColors;
	for(int j=1; j<(int)vSeg.size(); )
	{
		bool bDup = false;
		for(int k=0; k<j; ++k)
		{
			if(vSeg[k].val == vSeg[j].val){bDup = true; break;}
		}
		if(bDup)vSeg.erase(vSeg.begin()+j);
		else ++j;
	}

	bool bSorted = true;
	for(int j=1; j<(int)vSeg.size(); ++j)
	{
		if(segcolor_less(vSeg[j], vSeg[j-1])){bSorted = false; break;}
	}
	if(!bSorted)
	{
		std::sort(vSeg.begin(), vSeg.end(), segcolor_less);
	}

	int nFirst = 0;
	return GetSegColorRange(nFirst) >= 2;
}

template<class PlotDataT>
void	CPlotDataComplexColorImpl<PlotDataT>::InitPointColors(COLORREF crDef)
{
	PlotDataT* pT = static_cast<PlotDataT*>(this);
	int nCount = pT->GetDataCount();
	int nOldCnt = (int)this->m_vPointColors.size();
	this->m_vPointColors.resize(nCount);
	if(nCount>nOldCnt)
	{
		for(int i=nOldCnt; i<nCount; ++i)
		{
			this->m_vPointColors[i] = crDef;
		}
	}
}

Declare_Namespace_End