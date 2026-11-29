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

#include "../MyGdiPlus.h"
#include "../Renderring/RenderActions.h"	/* [DX-P6B-include] */
using NsCChart::LineToGuarded;	/* [DX-P6B-include] */
using NsCChart::PolylineGuarded;	/* [DX-P6B-include] */
using NsCChart::PieGuarded;	/* [DX-P6B-include] */
#include "../Global.h"
#include "PlotDataImpl.h"
#include "../PlotImpl.h"
#include "../DataSetImpl.h"

#include <xmmintrin.h>
#include <mmintrin.h>
#include <emmintrin.h>

#if defined(_MSC_VER) && (_MSC_VER>=1900)
#include<immintrin.h>
#endif

using namespace NsCChart;

Declare_Namespace_CChart

COLORREF GetColorPtByPt(int index, const std::vector<COLORREF> &vColor, COLORREF crDef)
{
	if(index<0 || index >= (int)vColor.size())return crDef;
	else return vColor[index];
}

void	MyDrawLineCrPtByPt(HDC hDC, int plottype, const std::vector<COLORREF> &vColor, COLORREF crDef,int lineSize, int lineStyle, int capStart, int capEnd, int joint, POINT *mypoints, int nPts)
{
	Graphics graph(hDC);
	graph.SetSmoothingMode(SmoothingModeHighQuality);
	
	int i;
	/* [FIX PP-F5b] the two points and the two colours are allocated once for
	   the whole line instead of once for every segment of the line */
	Point *points = new Point[2];
	Color *colors = new Color[2];
	
	for(i=0; i<nPts-1; ++i)
	{
		if(mypoints[i].x == mypoints[i+1].x && mypoints[i].y == mypoints[i+1].y)continue;
		
		points[0].X = mypoints[i].x;
		points[0].Y = mypoints[i].y;
		points[1].X = mypoints[i+1].x;
		points[1].Y = mypoints[i+1].y;

		COLORREF cr1, cr2;
		switch(plottype)
		{
		case kXYPlotStepHV:
		case kXYPlotStepVH:
			cr1 = GetColorPtByPt(i/2, vColor, crDef);
			cr2 = GetColorPtByPt((i+1)/2, vColor, crDef);
			break;
		case kXYPlotStepHVH:
		case kXYPlotStepVHV:
			cr1 = GetColorPtByPt((i+1)/3, vColor, crDef);
			cr2 = GetColorPtByPt((i+2)/3, vColor, crDef);
			break;
		case kXYPlotConnect:
		default:
			cr1 = GetColorPtByPt(i, vColor, crDef);
			cr2 = GetColorPtByPt(i+1, vColor, crDef);
		}

		colors[0].SetFromCOLORREF(cr1);
		colors[1].SetFromCOLORREF(cr2);
		
		LinearGradientBrush lgBrush(points[0], points[1], colors[0], colors[1]);
		
		Pen Mypen(&lgBrush,lineSize);
		Mypen.SetDashStyle((enum Gdiplus::DashStyle)lineStyle);
		Mypen.SetStartCap((enum Gdiplus::LineCap)capStart);
		Mypen.SetEndCap((enum Gdiplus::LineCap)capEnd);
		Mypen.SetLineJoin((enum Gdiplus::LineJoin)joint);
		graph.DrawLine(&Mypen, points[0], points[1]);
	}
	delete []colors;
	delete []points;
}

/* [FIX PP-F5c] The colour of one point of a multi colour line.
   The result is the same as the one the old inline code produced, but the
   colour of a point is computed only once for the two segments that share
   it, and the segment colours are searched with a binary search instead of
   a linear scan. */
static void MyCalcSegPointColor(int nIndex, int nPts, int nMultiColorInputType,
	CPlotBasicImpl *pPlot, const RECT &plotRect, int xScale, int yScale,
	const double **ppfRange, const SegmentColor *pSeg, int nSeg,
	const POINT *mypoints, Color &color)
{
	double val = 0.0, rt1 = 0.0, rt2 = 0.0;
	byte r1, g1, b1, r2, g2, b2;
	int j, lo, hi;

	switch(nMultiColorInputType)
	{
	case kInputColorByPointRatio:
		val = nIndex/(nPts-1.0);
		break;
	case kInputColorByXVal:
		val = GetPlotValue(mypoints[nIndex].x, plotRect, ppfRange[0], pPlot->IsXOpposite(), true, xScale);
		break;
	case kInputColorByYVal:
		val = GetPlotValue(mypoints[nIndex].y, plotRect, ppfRange[1], pPlot->IsYOpposite(), false, yScale);
		break;
	default: /* [FIX PP-F5c] the value is initialized */
		break;
	}
	if(!pSeg || nSeg<1)return;

	if(val<=pSeg[0].val)
	{
		color.SetFromCOLORREF(pSeg[0].color);
		return;
	}
	if(val>=pSeg[nSeg-1].val)
	{
		color.SetFromCOLORREF(pSeg[nSeg-1].color);
		return;
	}

	/* the first j with pSeg[j].val <= val < pSeg[j+1].val */
	lo = 0; hi = nSeg;
	while(lo<hi)
	{
		int mid = (lo+hi)/2;
		if(pSeg[mid].val<=val)lo = mid+1;
		else hi = mid;
	}
	j = lo-1;
	if(j<0 || j+1>=nSeg)return;

	rt1 = pSeg[j].val;
	rt2 = pSeg[j+1].val;
	r1 = GetRValue(pSeg[j].color);
	r2 = GetRValue(pSeg[j+1].color);
	g1 = GetGValue(pSeg[j].color);
	g2 = GetGValue(pSeg[j+1].color);
	b1 = GetBValue(pSeg[j].color);
	b2 = GetBValue(pSeg[j+1].color);
	color.SetFromCOLORREF( RGB(
		((rt2-val)*r1+(val-rt1)*r2)/(rt2-rt1),
		((rt2-val)*g1+(val-rt1)*g2)/(rt2-rt1),
		((rt2-val)*b1+(val-rt1)*b2)/(rt2-rt1) ) );
}

void	MyDrawLineCrMulti(HDC hDC, CPlotBasicImpl *pPlot, const RECT &plotRect, int xScale, int yScale, const double **ppfRange, const std::vector<SegmentColor> &vSegColor, int nSegFirst, int nSegCount, int nMultiColorInputType, int lineSize, int lineStyle, int capStart, int capEnd, int joint, POINT *mypoints, int nPts)
{
	Graphics graph(hDC);
	graph.SetSmoothingMode(SmoothingModeHighQuality);
	
	Point *points = new Point[2];
	Color *colors = new Color[2];
	
	/* [FIX PP-F5c] the sub range of the segment colours that is inside the
	   data range.  The colours outside the range are not erased any more,
	   they are only left out of the drawing. */
	const SegmentColor *pSeg = NULL;
	if(nSegCount>0 && nSegFirst>=0 && nSegFirst+nSegCount <= (int)vSegColor.size())
	{
		pSeg = &vSegColor[nSegFirst];
	}
	int nSeg = pSeg ? nSegCount : 0;
	
	/* [FIX PP-F5c] the colour of a point is computed once and used by the two
	   segments that share it */
	Color colA, colB;
	if(nPts>=2)
	{
		MyCalcSegPointColor(0, nPts, nMultiColorInputType, pPlot, plotRect, xScale, yScale, ppfRange, pSeg, nSeg, mypoints, colA);
	}
	
	int i;
	for(i=0; i<nPts-1; ++i)
	{
		MyCalcSegPointColor(i+1, nPts, nMultiColorInputType, pPlot, plotRect, xScale, yScale, ppfRange, pSeg, nSeg, mypoints, colB);
		
		if(mypoints[i].x == mypoints[i+1].x && mypoints[i].y == mypoints[i+1].y)
		{
			colA = colB;
			continue;
		}
		
		points[0].X = mypoints[i].x;
		points[0].Y = mypoints[i].y;
		points[1].X = mypoints[i+1].x;
		points[1].Y = mypoints[i+1].y;
		colors[0] = colA;
		colors[1] = colB;
		
		LinearGradientBrush lgBrush(points[0], points[1], colors[0], colors[1]);
		
		Pen Mypen(&lgBrush,lineSize);
		Mypen.SetDashStyle((enum Gdiplus::DashStyle)lineStyle);
		Mypen.SetStartCap((enum Gdiplus::LineCap)capStart);
		Mypen.SetEndCap((enum Gdiplus::LineCap)capEnd);
		Mypen.SetLineJoin((enum Gdiplus::LineJoin)joint);
		graph.DrawLine(&Mypen, points[0], points[1]);
		
		colA = colB;
	}
	delete []colors;
	delete []points;
}

void	MyDrawLineCrBi(HDC hDC, CPlotBasicImpl *pPlot, const RECT &plotRect, int xScale, int yScale, const double **ppfRange, double *xDataRange, double *yDataRange, COLORREF crDataColor1, COLORREF crDataColor2, int nMultiColorInputType, int lineSize, int lineStyle, int capStart, int capEnd, int joint, POINT *mypoints, int nPts)
{
	Graphics graph(hDC);
	graph.SetSmoothingMode(SmoothingModeHighQuality);
	
	COLORREF cr1, cr2;
	double val, rt1, rt2;
	int k;
	byte r1, g1, b1, r2, g2, b2;
	
	cr1 = crDataColor1;
	cr2 = crDataColor2;
	
	Point *points = new Point[2];
	Color *colors = new Color[2];
	
	int i;//, j;
	for(i=0; i<nPts-1; ++i)
	{
		if(mypoints[i].x == mypoints[i+1].x && mypoints[i].y == mypoints[i+1].y)continue;
		
		for(k=0; k<2; ++k)
		{
			points[k].X = mypoints[i+k].x;
			points[k].Y = mypoints[i+k].y;
			switch(nMultiColorInputType)
			{
			case kInputColorByPointRatio:
				rt1 = 0.0;
				rt2 = 1.0;
				val = (i+k)/(nPts-1.0);
				break;
			case kInputColorByXVal:
				rt1 = xDataRange[0];
				rt2 = xDataRange[1];
/*				if(!pPlot->IsXOpposite())
					val = (mypoints[(i+k)].x - plotRect.left)/xScale + xRange[0];
				else
					val = (plotRect.right - mypoints[(i+k)].x)/xScale + xRange[0];*/
				val = GetPlotCord(mypoints[i+k].x, plotRect, ppfRange[0], pPlot->IsXOpposite(), true, xScale);
				break;
			case kInputColorByYVal:
				rt1 = yDataRange[0];
				rt2 = yDataRange[1];
/*				if(!pPlot->IsYOpposite())
					val = (plotRect.bottom - mypoints[(i+k)].y)/yScale + yRange[0] ;
				else
					val = (mypoints[(i+k)].y - plotRect.top)/yScale + yRange[0] ;*/
				val = GetPlotCord(mypoints[i+k].y, plotRect, ppfRange[1], pPlot->IsYOpposite(), false, yScale);
				break;
			}
			r1 = GetRValue(cr1);
			r2 = GetRValue(cr2);
			g1 = GetGValue(cr1);
			g2 = GetGValue(cr2);
			b1 = GetBValue(cr1);
			b2 = GetBValue(cr2);
			colors[k].SetFromCOLORREF( RGB(
				((rt2-val)*r1+(val-rt1)*r2)/(rt2-rt1),
				((rt2-val)*g1+(val-rt1)*g2)/(rt2-rt1),
				((rt2-val)*b1+(val-rt1)*b2)/(rt2-rt1) ) );
		}
		
		LinearGradientBrush lgBrush(points[0], points[1], colors[0], colors[1]);
		
		Pen Mypen(&lgBrush,lineSize);
		Mypen.SetDashStyle((enum Gdiplus::DashStyle)lineStyle);
		Mypen.SetStartCap((enum Gdiplus::LineCap)capStart);
		Mypen.SetEndCap((enum Gdiplus::LineCap)capEnd);
		Mypen.SetLineJoin((enum Gdiplus::LineJoin)joint);
		graph.DrawLine(&Mypen, points[0], points[1]);
	}
	delete []colors;
	delete []points;
}

void	MyDrawPolyline(HDC hDC, COLORREF color, int lineSize, int lineStyle, int capStart, int capEnd, int joint, Point *mypoints, int nPts, bool autoSmooth, bool bSpline)
{
	Graphics graph(hDC);
	if(autoSmooth)graph.SetSmoothingMode(SmoothingModeHighQuality);
	
	Color cr(GetRValue(color), GetGValue(color), GetBValue(color));
	Pen pen(cr, (Gdiplus::REAL)lineSize);
	pen.SetDashStyle((enum Gdiplus::DashStyle)lineStyle);
	pen.SetStartCap((enum Gdiplus::LineCap)capStart);
	pen.SetEndCap((enum Gdiplus::LineCap)capEnd);
	pen.SetLineJoin((enum Gdiplus::LineJoin)joint);
#ifdef _DEBUG
	TCHAR str[64];
#	if defined(_MSC_VER) && (_MSC_VER>=1300)
	_stprintf_s(str, 64, _TEXT("Now the gdi+ intialized count is %d\n"), CGlobal::GetGdiPlusInitCount());
#	else
	_stprintf(str, _TEXT("Now the gdi+ intialized count is %d\n"), CGlobal::GetGdiPlusInitCount());
#	endif
	_TRACE(str);
#endif
	
	if(bSpline)
	{
		graph.DrawCurve(&pen, mypoints, nPts);
	}
	else
	{
		graph.DrawLines(&pen, mypoints, nPts);
	}
	
//	delete []points;
}

/* [FIX PP-F4a] Chunked GDI Polyline.  A wide-pen Polyline() on a large point
   array is super-linear on this machine (measured 22x slower than 1000-point
   chunks, on both DDB and DIB).  Chunks SHARE the boundary point so the
   rendered pixels are identical (verified for DIB/DDB x width 1/2).
   Dashed styles are excluded: a chunk boundary would reset the dash phase.
   Width 1 is excluded: measurement shows only call overhead there (0.8x). */
static void PolylinePerf(HDC hDC, const POINT *pts, int nPts,
                         int nLineStyle, int nLineSize)
{
	const int kChunk = 1000;
	if(nPts <= kChunk || nLineStyle != PS_SOLID || nLineSize <= 1)
	{
		if(nPts > 1)if(!PolylineGuarded(hDC, pts, nPts)) Polyline(hDC, pts, nPts) /* [DX-P6B-line] */;
		return;
	}
	int i = 0;
	while(i < nPts - 1)
	{
		int n = (kChunk < nPts - i) ? kChunk : (nPts - i);
		if(!PolylineGuarded(hDC, pts + i, n)) Polyline(hDC, pts + i, n) /* [DX-P6B-line] */;
		i += n - 1;   /* share the boundary point */
	}
}

void	MyDrawBeziers(HDC hDC, COLORREF color, int lineSize, int lineStyle, int capStart, int capEnd, int joint, Point *mypoints, int nPts)
{
	Graphics graph(hDC);
	graph.SetSmoothingMode(SmoothingModeHighQuality);
	
	Color cr(GetRValue(color), GetGValue(color), GetBValue(color));
	Pen pen(cr, (Gdiplus::REAL)lineSize);
	pen.SetDashStyle((enum Gdiplus::DashStyle)lineStyle);
	pen.SetStartCap((enum Gdiplus::LineCap)capStart);
	pen.SetEndCap((enum Gdiplus::LineCap)capEnd);
	pen.SetLineJoin((enum Gdiplus::LineJoin)joint);
	
	graph.DrawBeziers(&pen, mypoints, nPts);
}

/* [FIX PP-F2b1] Median of a buffer that the caller owns: the buffer is
   reordered.  The value is exactly the one NsCChart::GetMedian() returns
   (same nth_element algorithm), but without the copy that GetMedian() needs
   to leave its input untouched. */
static double GetMedianInPlace(double *array, int len)
{
	if(!array || len<=0)return 0;
	if(len%2==0)
	{
		nth_element(array, array+len/2, array+len);
		double lo = *max_element(array, array+len/2);
		return (lo + array[len/2])/2;
	}
	else
	{
		nth_element(array, array+len/2, array+len);
		return array[len/2];
	}
}

double	MyGetMultiValueSelection(const MyVData2D &vIn, int i1, int i2, int *pnMVSMethod, bool bX, bool &altflag)
{
	double val = 0.0;
	int i, method;
	vector<double> vct;
	/* [FIX PP-F2b2] The scratch buffer comes from the stack for the usual
	   (small) selection ranges: the compact decimation calls this function
	   once per screen column, so a fresh vector per call was one of the
	   biggest sources of heap traffic.  Only ranges that exceed the stack
	   buffer still allocate. */
	const int kStackLen = 512;
	double aStackBuf[kStackLen];
	method = bX?pnMVSMethod[0]:pnMVSMethod[1];
	if(i2<=i1)return 0.0; /* [FIX PD-C-03] empty selection */
	int nLen = i2 - i1;
	if(nLen > kStackLen)vct.resize(nLen);
	double *pBuf = (nLen > kStackLen)?&vct[0]:aStackBuf;
	switch(method)
	{
	case kMVSMixMean:
		for(i=i1; i<i2; ++i)
		{
			val += bX?vIn[i].def.x:vIn[i].def.y;
		}
		val /= (double)(i2-i1);
		break;
	case kMVSMixMedian:
	case kMVSMixMiddle:		
	case kMVSMixMax:
	case kMVSMixMin:
	case kMVSMixAbsMax:
	case kMVSMixAbsMin:
	case kMVSMixAlternate:
	case kMVSMixOptimal:
		for(i=i1; i<i2; ++i)
		{
			/* [FIX PP-F2b3] the scratch buffer is filled instead of the vector */
			pBuf[i-i1] = bX?vIn[i].def.x:vIn[i].def.y;
		}
		if(nLen<=0)return 0.0; /* [FIX PD-C-03b] empty vector guard */
		/* [FIX PP-F2b4] the scratch buffer is used instead of the vector */
		if(method==kMVSMixMedian) /* [FIX PD-C-03b] */
			val = GetMedianInPlace(pBuf, nLen);
		else if(method==kMVSMixMiddle)
			val = GetMiddle<double>(pBuf, nLen);
		else if(method==kMVSMixMax)
			val = GetMax<double>(pBuf, nLen);
		else if(method==kMVSMixMin)
			val = GetMin<double>(pBuf, nLen);
		else if(method==kMVSMixAbsMax)
			val = GetAbsMax<double>(pBuf, nLen);
		else if(method==kMVSMixAbsMin)
			val = GetAbsMin<double>(pBuf, nLen);
		else if(method==kMVSMixAlternate)
		{
//			static bool altflag;
			if(altflag)
				val = GetMax<double>(pBuf, nLen);
			else
				val = GetMin<double>(pBuf, nLen);

			altflag = !altflag;
		}
		else
		{
			if(IsAlternate(pBuf, nLen))
				val = GetMedianInPlace(pBuf, nLen);
			else
				val = GetAbsMax<double>(pBuf, nLen);
		}
		break;
	case kMVSMixBegin:
		val = bX?vIn[i1].def.x:vIn[i1].def.y;
		break;
	case kMVSMixEnd:
		val = bX?vIn[i2-1].def.x:vIn[i2-1].def.y;
		break;
	}
	
	return val;
}

int		MyCreateCompactData(MyVData2D &vOut, const MyVData2D &vIn, int nIdx1, int nIdx2, const RECT &plotRect, const double **ppfRange, bool bXOpposite, int nMvsSelMethod, int &nMvsSelLength, int &nMvsLastSelLen, int *pnMvsMixMethod, bool &altflagx, bool &altflagy, bool bEnvelope = false, int nScreenWidth = 0)
{
	if(vIn.size()<=0)return -1;
	if(nIdx1<0 || nIdx1>=(int)vIn.size())return -1;
	if(nIdx2<0 || nIdx2>=(int)vIn.size())return -1; 
	if(nIdx1>nIdx2)return -1;

	DataPoint2D dp;	
	long X0, X1;

	int	cxScn;
	if(nMvsSelMethod == kMVSSelByScreen || nMvsSelMethod == kMVSSelByClient)
	{
		// ByScreen uses the chart's managed screen width (set via SetVirtualWidth; it is
		// defaulted to GetSystemMetrics(SM_CXSCREEN) at init, so existing callers that never
		// override it keep the original behavior). Only the raw primary-monitor query is used
		// as a fallback when no width was supplied. ByClient uses the actual plot-rect width.
		if(nMvsSelMethod == kMVSSelByScreen)
			cxScn = (nScreenWidth > 0) ? nScreenWidth : GetSystemMetrics(SM_CXSCREEN);
		else
			cxScn = Width(plotRect);
		nMvsSelLength = (nIdx2-nIdx1+1)/cxScn;
		if(nMvsSelLength <= 0)nMvsSelLength = 1; /* [FIX PD-C-03] no dead loop */
	}
	
	vOut.clear();

	int i1, i2;
	
	int curPos = nIdx1;
	while(curPos<=nIdx2)
	{
		if(nMvsSelMethod != kMVSSelXSuperposition)
		{
			i1 = curPos;
			i2 = curPos + nMvsSelLength;

			if(i2>nIdx2)i2 = nIdx2+1;
		}
		else
		{
			i1 = i2 = curPos;
			X0 = GetPlotCord(vIn[curPos].def.x, plotRect, ppfRange[0], bXOpposite, true, -1);
			
			while(true)
			{
				i2++;
				if(i2 > nIdx2)
				{
					break;
				}
				X1 = GetPlotCord(vIn[i2].def.x, plotRect, ppfRange[0], bXOpposite, true, -1);
				if(X1 != X0)
				{
					X0 = X1;
					break;
				}
			}
		}

		dp.def.x = MyGetMultiValueSelection(vIn, i1, i2, pnMvsMixMethod, true, altflagx);

		if(bEnvelope)
		{
			// Min-max envelope: emit a vertical (ymin,ymax) segment per bin so that
			// peaks/troughs inside the bin are never flattened by line interpolation.
			double yMin = vIn[i1].def.y, yMax = vIn[i1].def.y;
			for(int kk = i1+1; kk < i2; ++kk)
			{
				double yy = vIn[kk].def.y;
				if(yy < yMin) yMin = yy;
				if(yy > yMax) yMax = yy;
			}
			dp.def.y = yMin; vOut.push_back(dp);
			dp.def.y = yMax; vOut.push_back(dp);
		}
		else
		{
			dp.def.y = MyGetMultiValueSelection(vIn, i1, i2, pnMvsMixMethod, false, altflagy);
			vOut.push_back(dp);
		}
		curPos = i2;
	}
	nMvsLastSelLen = i2 - i1;
	return (int)vOut.size();
}

template<> int	CPlotDataImpl<DataPoint2D>::CreateCompactData(const RECT &plotRect, const double **ppfRange)
{
	if(GetDataCount()<=0 || !m_bVisible)return 0;
	
	int			cnt;
	
	if(m_bCompactDraw)
	{
		cnt = MyCreateCompactData(m_vDrawData, GetData(), 0, (int)GetData().size()-1, plotRect, ppfRange, m_pPlot->IsXOpposite(), m_nMvsSelMethod, m_nMvsSelLength, m_nMvsLastSelLen, m_pnMvsMixMethod, m_pbAltFlags[0], m_pbAltFlags[1], false, GetPlot()->GetVirtualWidth());
	}
	
	return cnt;
}

/* [FIX PP-F7b] Signature of the hidden-segment set of one data series.

   The old code watched the hidden set with a function-static counter that
   was shared by EVERY plot-data instance of the process:
     - two series with a different number of hidden segments masked each
       other, so both of them were re-scaled on every frame;
     - a change of the hidden set that kept the number of segments (the
       segments themselves were moved) was never detected at all, so the
       picture stayed stale.
   The signature is a 31 bit FNV-1a hash of the whole set, so it belongs to
   the instance that owns it and it detects a content change as well. */
static int CalcSegHideSig(const std::vector<int> &vHide)
{
	unsigned int h = 2166136261u;
	for(size_t i=0; i<vHide.size(); ++i)
	{
		h ^= (unsigned int)vHide[i];
		h *= 16777619u;
	}
	h ^= (unsigned int)vHide.size();
	h *= 16777619u;
	return (int)(h & 0x7FFFFFFFu);
}

//template<typename DataT>
//bool	CPlotDataImpl<DataT>::IsDataScaleNeeded(const RECT &plotRect, double *xRange, double *yRange)
template<> bool	CPlotDataImpl<DataPoint2D>::IsDataScaleNeeded(const RECT &plotRect, const double **ppfRange)
{
	/* [FIX PP-F7b] */
	if(!EqualRect(&plotRect, &m_rctOldPlot))return true;
	if(m_nPlotType != m_nOldType)return true;
	if(!IsClipData())
	{
		if(m_lnSeg.m_nDatas != GetDataCount())return true;
	}
	else
	{
		if(m_lnSeg.m_nDatas != m_vDrawData.size())return true;
	}

	if(memcmp(ppfRange[0], m_pfOldRange[0], 2*sizeof(double)) != 0)return true;
	if(memcmp(ppfRange[1], m_pfOldRange[1], 2*sizeof(double)) != 0)return true;

	if(IsBaselineChanged())return true;

	if(!m_lnSeg.m_pPoints)return true;
	if(m_bDragMoved)return true;

	/* [FIX PP-F7c] The hidden-segment set is compared with the signature that
	   was stored together with the coordinates of the last computation.  The
	   old code kept the NUMBER of hidden segments in a function-static
	   variable that was shared by all plot-data instances of the process:
	   the change of one series could be masked by another one and a change
	   that kept the number of segments was never noticed, so the picture
	   stayed stale.  The signature belongs to the instance that owns the
	   coordinates, so the series are independent now. */
	{
		int nSig = CalcSegHideSig(this->m_vSegHide);
		int nOldSig = this->m_lnSeg.GetHiddenSig();
		if(nOldSig == (int)CLineSeg::LINE_SEG_HIDSIG_UNKNOWN || nOldSig != nSig)return true;
	}

	if(m_bForceUpdate)
	{
		m_bForceUpdate = false;
		return true;
	}
	return false;
}

template<> bool	CPlotDataImpl<DataPoint2D>::ComputeScreenPointsInfo(CLineSeg &lSeg, const MyVData2D &vData)
{	
	lSeg.m_nPts = lSeg.m_nDatas = (int)vData.size();

	int plottype = GetRealPlotType();
	switch( plottype )
	{
	case kXYPlotBezier:
		if(lSeg.m_nDatas % 3 == 0)lSeg.m_nPts += 1;
		else if( lSeg.m_nDatas % 3 == 2 )	lSeg.m_nPts += 2;
		break;
	case kXYPlotStepHV:
	case kXYPlotStepVH:
		lSeg.m_nPts = 2 * lSeg.m_nDatas - 1;
		break;
	case kXYPlotStepHVH:
	case kXYPlotStepVHV:
		lSeg.m_nPts = 3 * lSeg.m_nDatas - 2;
	}
	
	//Data fill
	lSeg.m_nPts4Fill = lSeg.m_nPts;
	
// 	int fillmode = m_nDataFillMode;
// 	if( fillmode == kDataFillFromBottomAxis || fillmode == kDataFillFromTopAxis
// 		|| fillmode == kDataFillFromLeftAxis || fillmode == kDataFillFromRightAxis)
	if( m_nDataFillMode > 0)
 	{
 		lSeg.m_nPts4Fill += 2;
 	}
	return true;
}

template<> bool	CPlotDataImpl<DataPoint2D>::ComputeScreenPointsCord( const RECT &plotRect, const double **ppfRange, CLineSeg &lSeg, const MyVData2D &vData )
{
	// We now have a rect and an xRange and a yRange, just some
	// simple transformations should get us our plot
	
	if(vData.size()<=0)return false;
	
	int			j;
	POINT		point;
	double		x1,x2, y1, y2;
	double		myX, myY;
	bool		bXLog, bYLog;

	int plottype = GetRealPlotType();

	lSeg.Malloc(lSeg.m_nPts4Fill);
	
	bXLog = m_pPlot->IsXLogarithm();
	bYLog = m_pPlot->IsYLogarithm();
	/* [FIX PP-F9a] the axis direction flags are read once before the
	   point loop instead of once per point: IsXOpposite() and
	   IsYOpposite() are virtual calls and cost 1.82 ns per point,
	   which is 15% of the whole mapping cost. */
	bool		bXOpposite, bYOpposite;
	bXOpposite = m_pPlot->IsXOpposite();
	bYOpposite = m_pPlot->IsYOpposite();
	
	switch( plottype )
	{
	case kXYPlotScatter:
	case kXYPlotConnect:
	case kXYPlotBezier:
	case kXYPlotBar:
#if defined(_MSC_VER) && (_MSC_VER>=1400) && defined(_OPENMP)
#	pragma omp parallel for private(myX, myY, point)
#endif
		for( j = 0; j < lSeg.m_nDatas; ++j )
		{
			myX = vData[j].val[0];
			myY = vData[j].val[1];
			if(bXLog)myX = log10(myX);
			if(bYLog)myY = log10(myY);

			point.x = GetPlotCord(myX, plotRect, ppfRange[0], bXOpposite, true, m_xScale);
			point.y = GetPlotCord(myY, plotRect, ppfRange[1], bYOpposite, false, m_yScale);
			lSeg.m_pPoints[j] = point;
		}
		if( plottype == kXYPlotBezier )
		{
			for( j = lSeg.m_nDatas; j < lSeg.m_nPts; ++j )
			{
				lSeg.m_pPoints[j] = lSeg.m_pPoints[lSeg.m_nDatas-1];
			}
		}
		break;
	case kXYPlotStepHV:
	case kXYPlotStepVH:
#if defined(_MSC_VER) && (_MSC_VER>=1400) && defined(_OPENMP)
#	pragma omp parallel for  private(myX, myY, point)
#endif
		for( j = 0; j < lSeg.m_nDatas-1; ++j )
		{
			myX = vData[j].val[0];
			myY = vData[j].val[1];
			if(bXLog)myX = log10(myX);
			if(bYLog)myY = log10(myY);

			point.x = GetPlotCord(myX, plotRect, ppfRange[0], bXOpposite, true, m_xScale);
			point.y = GetPlotCord(myY, plotRect, ppfRange[1], bYOpposite, false, m_yScale);
			lSeg.m_pPoints[2*j] = point;

			myX = vData[j+1].val[0];
			myY = vData[j+1].val[1];
			if(bXLog)myX = log10(myX);
			if(bYLog)myY = log10(myY);
			if( plottype == kXYPlotStepHV )
			{
				point.x = GetPlotCord(myX, plotRect, ppfRange[0], bXOpposite, true, m_xScale);
			}
			else if( plottype == kXYPlotStepVH )
			{
				point.y = GetPlotCord(myY, plotRect, ppfRange[1], bYOpposite, false, m_yScale);
			}
			lSeg.m_pPoints[2*j+1] = point;
		}
		myX = vData[lSeg.m_nDatas-1].val[0];
		myY = vData[lSeg.m_nDatas-1].val[1];
		if(bXLog)myX = log10(myX);
		if(bYLog)myY = log10(myY);
		point.x = GetPlotCord(myX, plotRect, ppfRange[0], bXOpposite, true, m_xScale);
		point.y = GetPlotCord(myY, plotRect, ppfRange[1], bYOpposite, false, m_yScale);
		lSeg.m_pPoints[2*lSeg.m_nDatas-2] = point;
		break;
	case kXYPlotStepHVH:
	case kXYPlotStepVHV:
#if defined(_MSC_VER) && (_MSC_VER>=1400) && defined(_OPENMP)
#	pragma omp parallel for  private(myX, myY, point)
#endif
		for( j = 0; j < lSeg.m_nDatas-1; ++j )
		{
			myX = vData[j].val[0];
			myY = vData[j].val[1];
			if(bXLog)myX = log10(myX);
			if(bYLog)myY = log10(myY);

			point.x = GetPlotCord(myX, plotRect, ppfRange[0], bXOpposite, true, m_xScale);
			point.y = GetPlotCord(myY, plotRect, ppfRange[1], bYOpposite, false, m_yScale);
			lSeg.m_pPoints[3*j] = point;

			myX = vData[j+1].val[0];
			myY = vData[j+1].val[1];
			if(bXLog)myX = log10(myX);
			if(bYLog)myY = log10(myY);
			if( plottype == kXYPlotStepHVH )
			{			
				x1 = point.x;
				x2 = GetPlotCord(myX, plotRect, ppfRange[0], bXOpposite, true, m_xScale);
				point.x = long( (x1 + x2) / 2);
				lSeg.m_pPoints[3*j+1] = point;

				y2 = GetPlotCord(myY, plotRect, ppfRange[1], bYOpposite, false, m_yScale);
				point.y = long( y2 );
				lSeg.m_pPoints[3*j+2] = point;
			}
			else if( plottype == kXYPlotStepVHV )
			{
				y1 = point.y;
				y2 = GetPlotCord(myY, plotRect, ppfRange[1], bYOpposite, false, m_yScale);
				point.y = long( (y1 + y2) / 2  );
				lSeg.m_pPoints[3*j+1] = point;

				x2 = GetPlotCord(myX, plotRect, ppfRange[0], bXOpposite, true, m_xScale);
				point.x = long( x2  );
				lSeg.m_pPoints[3*j+2] = point;
			}
		}
		myX = vData[lSeg.m_nDatas-1].val[0];
		myY = vData[lSeg.m_nDatas-1].val[1];
		if(bXLog)myX = log10(myX);
		if(bYLog)myY = log10(myY);
		point.x = GetPlotCord(myX, plotRect, ppfRange[0], bXOpposite, true, m_xScale);
		point.y = GetPlotCord(myY, plotRect, ppfRange[1], bYOpposite, false, m_yScale);
		lSeg.m_pPoints[3*lSeg.m_nDatas-3] = point;
		break;
	default:
		return false;
	}

	//apply base line
	double fScale;
	int sign;
	if(m_pbEnableBaseline[0])
	{
		fScale = Width(plotRect)/MyRange(ppfRange[0]);
		sign = bXOpposite?-1:1;

		for( j = 0; j < lSeg.m_nPts4Fill; ++j )
		{
			lSeg.m_pPoints[j].x += m_pfBaseline[0]*fScale*sign;
		}
	}
	if(m_pbEnableBaseline[1])
	{
		fScale = Height(plotRect)/MyRange(ppfRange[1]);
		sign = bYOpposite?-1:1;
		
		for( j = 0; j < lSeg.m_nPts4Fill; ++j )
		{
			lSeg.m_pPoints[j].y -= m_pfBaseline[1]*fScale*sign;
		}
	}

	//apply offset
	if(m_sizePlotOffset.cx !=0 || m_sizePlotOffset.cy !=0)
	{
#if defined(_MSC_VER) && (_MSC_VER>=1400) && defined(_OPENMP)
#	pragma omp parallel for
#endif
		for( j = 0; j < lSeg.m_nPts4Fill; ++j )
		{
			lSeg.m_pPoints[j].x += m_sizePlotOffset.cx;
			lSeg.m_pPoints[j].y += m_sizePlotOffset.cy;
		}
	}
	
	m_bDragMoved = false;
	return true;
}
/*
template<> bool	CPlotDataImpl<DataPoint2D>::ComputeScreenPointsCordFast( const RECT &plotRect, const double **ppfRange, CLineSeg &lSeg, const MyVData2D &vData )
{
	if(vData.size()<=0)return false;

	//速度方面，这些点已经预先计算好
	//直接调用CreateScreenPointsFast函数即可
// 	if( (GetRealPlotType() != kXYPlotConnect) ||
// 		m_bCompactDraw || 
// 		m_pPlot->IsXLogarithm() ||
// 		m_pPlot->IsYLogarithm() ||
// 		m_pPlot->IsXOpposite() ||
// 		m_pPlot->IsYOpposite() ||
// 		m_bSegHideMode ||
// 		m_pbClipData[0] ||
// 		m_pbClipData[1] )
// 	{
// 		return ComputeScreenPointsCord(plotRect, ppfRange, lSeg, vData);
// 	}

	register int			j;

	lSeg.Malloc(lSeg.m_nPts4Fill);

#if defined(_MSC_VER) && (_MSC_VER>=1400) && defined(_OPENMP)
#	pragma omp parallel for
#endif
	for( j = 0; j < lSeg.m_nDatas; ++j )
	{		
		lSeg.m_pPoints[j].x = plotRect.left + long( (vData[j].val[0] - ppfRange[0][0])*m_xScale + 0.5 );
		lSeg.m_pPoints[j].y = plotRect.bottom - long( (vData[j].val[1] - ppfRange[1][0])*m_yScale + 0.5);
	}

	// utilize duff's device
// 	register int n = (lSeg.m_nDatas + 7) / 8; 
// 	j=0;
// 	switch (lSeg.m_nDatas % 8)
// 	{
// 		case 0: do { 
// 			lSeg.m_pPoints[j].x = plotRect.left + long( (vData[j].val[0] - ppfRange[0][0])*m_xScale + 0.5 );
// 			lSeg.m_pPoints[j].y = plotRect.bottom - long( (vData[j].val[1] - ppfRange[1][0])*m_yScale + 0.5);
// 			j++;
// 		case 7:
// 			lSeg.m_pPoints[j].x = plotRect.left + long( (vData[j].val[0] - ppfRange[0][0])*m_xScale + 0.5 );
// 			lSeg.m_pPoints[j].y = plotRect.bottom - long( (vData[j].val[1] - ppfRange[1][0])*m_yScale + 0.5);
// 			j++;
// 		case 6:
// 			lSeg.m_pPoints[j].x = plotRect.left + long( (vData[j].val[0] - ppfRange[0][0])*m_xScale + 0.5 );
// 			lSeg.m_pPoints[j].y = plotRect.bottom - long( (vData[j].val[1] - ppfRange[1][0])*m_yScale + 0.5);
// 			j++;
// 		case 5:
// 			lSeg.m_pPoints[j].x = plotRect.left + long( (vData[j].val[0] - ppfRange[0][0])*m_xScale + 0.5 );
// 			lSeg.m_pPoints[j].y = plotRect.bottom - long( (vData[j].val[1] - ppfRange[1][0])*m_yScale + 0.5);
// 			j++;
// 		case 4:
// 			lSeg.m_pPoints[j].x = plotRect.left + long( (vData[j].val[0] - ppfRange[0][0])*m_xScale + 0.5 );
// 			lSeg.m_pPoints[j].y = plotRect.bottom - long( (vData[j].val[1] - ppfRange[1][0])*m_yScale + 0.5);
// 			j++;
// 		case 3:
// 			lSeg.m_pPoints[j].x = plotRect.left + long( (vData[j].val[0] - ppfRange[0][0])*m_xScale + 0.5 );
// 			lSeg.m_pPoints[j].y = plotRect.bottom - long( (vData[j].val[1] - ppfRange[1][0])*m_yScale + 0.5);
// 			j++;
// 		case 2:
// 			lSeg.m_pPoints[j].x = plotRect.left + long( (vData[j].val[0] - ppfRange[0][0])*m_xScale + 0.5 );
// 			lSeg.m_pPoints[j].y = plotRect.bottom - long( (vData[j].val[1] - ppfRange[1][0])*m_yScale + 0.5);
// 			j++;
// 		case 1:
// 			lSeg.m_pPoints[j].x = plotRect.left + long( (vData[j].val[0] - ppfRange[0][0])*m_xScale + 0.5 );
// 			lSeg.m_pPoints[j].y = plotRect.bottom - long( (vData[j].val[1] - ppfRange[1][0])*m_yScale + 0.5);
// 			j++;
// 		} while (--n > 0);
// 	}
	return true;
}
*/

template<> bool	CPlotDataImpl<DataPoint2D>::ComputeScreenPointsCordFast( const RECT &plotRect, const double **ppfRange, CLineSeg &lSeg, const MyVData2D &vData )
{
	if(vData.size()<=0)return false;
	
	lSeg.Malloc(lSeg.m_nPts4Fill);
	
	size_t	j;

#if defined(_MSC_VER) && (_MSC_VER>=1400)
	size_t blocks = lSeg.m_nDatas/2;
	size_t remain = lSeg.m_nDatas%2;

	__m256d	lb, mn, sc, p5, sn, rst;
	lb = _mm256_set_pd(plotRect.bottom, plotRect.left, plotRect.bottom, plotRect.left);
	mn = _mm256_set_pd(ppfRange[1][0], ppfRange[0][0], ppfRange[1][0], ppfRange[0][0]);
	sc = _mm256_set_pd(m_yScale, m_xScale, m_yScale, m_xScale);
	p5 = _mm256_set1_pd(0.5);
	sn = _mm256_set_pd(-1.0, 1.0, -1.0, 1.0);
	const double *src = (double *)&vData[0];
	
	for( j = 0; j < blocks; ++j )
	{
		rst = _mm256_add_pd(_mm256_mul_pd(_mm256_add_pd(_mm256_mul_pd(_mm256_sub_pd(_mm256_load_pd(src), mn), sc), p5), sn), lb);
		
		lSeg.m_pPoints[2*j+0].x = ((const double *)&rst)[0];
		lSeg.m_pPoints[2*j+0].y = ((const double *)&rst)[1];
		lSeg.m_pPoints[2*j+1].x = ((const double *)&rst)[2];
		lSeg.m_pPoints[2*j+1].y = ((const double *)&rst)[3];
		
		src+=4;
	}
	if(remain==1)
	{
		lSeg.m_pPoints[lSeg.m_nDatas-1].x = plotRect.left + long( (vData[lSeg.m_nDatas-1].val[0] - ppfRange[0][0])*m_xScale + 0.5 );
		lSeg.m_pPoints[lSeg.m_nDatas-1].y = plotRect.bottom - long( (vData[lSeg.m_nDatas-1].val[1] - ppfRange[1][0])*m_yScale + 0.5);
	}
#else
	__m128d	lb, mn, sc, p5, sn, rst;
	lb = _mm_set_pd(plotRect.bottom, plotRect.left);
	mn = _mm_set_pd(ppfRange[1][0], ppfRange[0][0]);
	sc = _mm_set_pd(m_yScale, m_xScale);
	p5 = _mm_set1_pd(0.5);
	sn = _mm_set_pd(-1.0, 1.0);
	const double *src = (double *)&vData[0];
	
	for( j = 0; j < (size_t)lSeg.m_nDatas; ++j )
	{
		rst = _mm_add_pd(_mm_mul_pd(_mm_add_pd(_mm_mul_pd(_mm_sub_pd(_mm_load_pd(src), mn), sc), p5), sn), lb);
		
		lSeg.m_pPoints[j].x = ((const double *)&rst)[0];
		lSeg.m_pPoints[j].y = ((const double *)&rst)[1];
		
		src+=2;
	}
#endif
	
	/* [FIX PP-F8a] the slow path applies the baseline and the offset after
	   the mapping; the SIMD path used to skip them, so turning the fast path
	   on silently changed the picture.  Same operations, same order. */
	{
		double fScale;
		int sign;
		if(m_pbEnableBaseline[0])
		{
			fScale = Width(plotRect)/MyRange(ppfRange[0]);
			sign = m_pPlot->IsXOpposite()?-1:1;
			for(j = 0; j < (size_t)lSeg.m_nPts4Fill; ++j)
			{
				lSeg.m_pPoints[j].x += m_pfBaseline[0]*fScale*sign;
			}
		}
		if(m_pbEnableBaseline[1])
		{
			fScale = Height(plotRect)/MyRange(ppfRange[1]);
			sign = m_pPlot->IsYOpposite()?-1:1;
			for(j = 0; j < (size_t)lSeg.m_nPts4Fill; ++j)
			{
				lSeg.m_pPoints[j].y -= m_pfBaseline[1]*fScale*sign;
			}
		}
		if(m_sizePlotOffset.cx !=0 || m_sizePlotOffset.cy !=0)
		{
			for(j = 0; j < (size_t)lSeg.m_nPts4Fill; ++j)
			{
				lSeg.m_pPoints[j].x += m_sizePlotOffset.cx;
				lSeg.m_pPoints[j].y += m_sizePlotOffset.cy;
			}
		}
	}
	m_bDragMoved = false;

	return true;
}

template<> bool	CPlotDataImpl<DataPoint2D>::CreateScreenPoints( const RECT &plotRect, const double **ppfRange, CLineSeg &lSeg)
{
	if(GetDataCount()<=0 || !m_bVisible)
	{
		lSeg.Free();
		return false;
	}

	CGlobal::MyLock();

	m_nOldType = m_nPlotType;
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
	memcpy_s(m_pfOldRange[0], 2*sizeof(double), ppfRange[0], 2*sizeof(double));
	memcpy_s(m_pfOldRange[1], 2*sizeof(double), ppfRange[1], 2*sizeof(double));
#else
	memcpy(m_pfOldRange[0], ppfRange[0], 2*sizeof(double));
	memcpy(m_pfOldRange[1], ppfRange[1], 2*sizeof(double));
#endif
	m_rctOldPlot = plotRect;

	if(m_pbClipData[0])
	{
		if(!CreateClipData(0, ppfRange[0]))goto failret;
	}
	else if(m_pbClipData[1])
	{
		if(!CreateClipData(1, ppfRange[1]))goto failret;
	}
	
	if(!ComputeScreenPointsInfo(lSeg, m_bCompactDraw?m_vDrawData:GetData()))goto failret;
	if(!ComputeScreenPointsCord(plotRect, ppfRange, lSeg, m_bCompactDraw?m_vDrawData:GetData()))goto failret;

	if(m_bSegHideMode)
	{
		if(!CreateScreenLineSegs(plotRect, ppfRange))goto failret;
	}

	/* [FIX PP-F7d] the signature of the hidden-segment set is stored with the
	   coordinates that were just computed, so the next frame can tell
	   whether the hidden set changed */
	lSeg.SetHiddenSig(CalcSegHideSig(this->m_vSegHide));

	CGlobal::MyUnlock();
	return true;
failret:
	CGlobal::MyUnlock();
	return false;
}

template<> bool	CPlotDataImpl<DataPoint2D>::CreateScreenPointsFast( const RECT &plotRect, const double **ppfRange, CLineSeg &lSeg)
{
	if(GetDataCount()<=0 || !m_bVisible)
	{
		lSeg.Free();
		return false;
	}

	/* [FIX PP-F8b] Scatter and Connect share the same mapping case in
	   ComputeScreenPointsCord(), so Scatter can use the SIMD path too. */
	if( ((GetRealPlotType() != kXYPlotConnect) &&
	     (GetRealPlotType() != kXYPlotScatter)) ||
		m_bCompactDraw || 
		m_pPlot->IsXLogarithm() ||
		m_pPlot->IsYLogarithm() ||
		m_pPlot->IsXOpposite() ||
		m_pPlot->IsYOpposite() ||
		m_bSegHideMode ||
		m_pbClipData[0] ||
		m_pbClipData[1] )
	{
		return CreateScreenPoints(plotRect, ppfRange, lSeg);
	}
	
	CGlobal::MyLock();

#if	defined(_MSC_VER) && (_MSC_VER>=1300)
	memcpy_s(m_pfOldRange[0], 2*sizeof(double), ppfRange[0], 2*sizeof(double));
	memcpy_s(m_pfOldRange[1], 2*sizeof(double), ppfRange[1], 2*sizeof(double));
#else
	memcpy(m_pfOldRange[0], ppfRange[0], 2*sizeof(double));
	memcpy(m_pfOldRange[1], ppfRange[1], 2*sizeof(double));
#endif
	m_rctOldPlot = plotRect;
	
	lSeg.m_nPts4Fill = lSeg.m_nPts = lSeg.m_nDatas = (int)GetData().size();
	if(!ComputeScreenPointsCordFast(plotRect, ppfRange, lSeg, GetData()))
	{
		CGlobal::MyUnlock();
		return false;
	}	
	/* [FIX PP-F7e] the same signature as in the normal path, otherwise the
	   fast path would leave the coordinates without a signature and every
	   frame would rebuild them */
	lSeg.SetHiddenSig(CalcSegHideSig(this->m_vSegHide));
	CGlobal::MyUnlock();
	return true;
}

template<> bool	CPlotDataImpl<DataPoint2D>::CreateScreenPointsFaster( const RECT &plotRect, const double **ppfRange)
{
	CGlobal::MyLock();
#if	defined(_MSC_VER) && (_MSC_VER>=1300)	
	memcpy_s(m_pfOldRange[0], 2*sizeof(double), ppfRange[0], 2*sizeof(double));
	memcpy_s(m_pfOldRange[1], 2*sizeof(double), ppfRange[1], 2*sizeof(double));
#else
	memcpy(m_pfOldRange[0], ppfRange[0], 2*sizeof(double));
	memcpy(m_pfOldRange[1], ppfRange[1], 2*sizeof(double));
#endif
	m_rctOldPlot = plotRect;
	
	m_lnSeg.m_nPts4Fill = m_lnSeg.m_nPts = m_lnSeg.m_nDatas = (int)GetData().size();
	if(!ComputeScreenPointsCordFast(plotRect, ppfRange, m_lnSeg, GetData()))
	{
		CGlobal::MyUnlock();
		return false;
	}	
	CGlobal::MyUnlock();
	return true;
}

template<> bool	CPlotDataImpl<DataPoint2D>::CreateScreenLineSegs( const RECT &plotRect, const double **ppfRange )
{
	if(GetDataCount()<=0 || !m_bVisible)
	{
		ClearScreenPoints();
		return false;
	}

	if(!m_bSegHideMode || m_vSegHide.size()<=0 )return false;

	/* [FIX PP-F3b1] the segment objects are reused instead of being deleted
	   and re-created on every re-scale; only the objects that the current
	   run does not use are released, at the end of the function. */
	size_t nUsed = 0;

	int n1, n2;
	bool	b1, b2;
	int i, j;
	n1 = n2 = 0;
	b1 = b2 = false;
	for(i=0; i<m_lnSeg.m_nDatas; ++i)
	{
		if(!b1)
		{
			if(ValInVector(i, m_vSegHide))continue;
			n1 = i;
			b1 = true;
		}
		if(b1 && !b2)
		{
			if(!ValInVector(i, m_vSegHide) && i<m_lnSeg.m_nDatas-1)continue;
			n2 = i;
			b2 = true;
		}
		if(b1 && b2)
		{
			CLineSeg *pLseg;
			MyVData2D vD;
		
			vD.clear();
			for(j=n1; j<=n2; ++j)
			{
				vD.push_back(GetData()[j]);
			}

			/* [FIX PP-F3b2] reuse the segment object of the previous run */
			if(nUsed < m_vpLineSegs.size())
			{
				pLseg = m_vpLineSegs[nUsed];
			}
			else
			{
				pLseg = new CLineSeg;
				m_vpLineSegs.push_back(pLseg);
			}
			if(!ComputeScreenPointsInfo(*pLseg, vD))
			{
				while(m_vpLineSegs.size()>nUsed)
				{
					delete m_vpLineSegs.back();
					m_vpLineSegs.pop_back();
				}
				return false;
			}
			if(!ComputeScreenPointsCord(plotRect, ppfRange, *pLseg, vD))
			{
				while(m_vpLineSegs.size()>nUsed)
				{
					delete m_vpLineSegs.back();
					m_vpLineSegs.pop_back();
				}
				return false;
			}

			++nUsed;

			n1 = n2 = i;
			b1 = b2 = false;
		}
	}

	/* [FIX PP-F3b3] release the segment objects that the current run does
	   not use any more */
	while(m_vpLineSegs.size()>nUsed)
	{
		delete m_vpLineSegs.back();
		m_vpLineSegs.pop_back();
	}

	return true;
}

//template<typename DataT>
//void	CPlotDataImpl<DataT>::DrawCurveOnly( HDC hDC, const RECT &plotRect, double *xRange, double *yRange )
template<> void	CPlotDataImpl<DataPoint2D>::DrawCurveOnly( HDC hDC, const RECT &plotRect, const double **ppfRange )
{
	if(GetDataCount()<=0 || !m_bVisible)return;

	int	i;//, j;
	int plottype = GetRealPlotType();

	HPEN		hPen, hOldPen;

	if(plottype != kXYPlotBar)
	{
		hPen = CreatePen( m_nPlotLineStyle, m_nPlotLineSize, m_crPlotColor );
	}
	else
	{
		LOGBRUSH lb;
		lb.lbStyle = BS_SOLID;
		lb.lbColor = m_crPlotColor;
		lb.lbHatch = 0;
		hPen = ExtCreatePen(PS_GEOMETRIC | m_nPlotLineStyle | PS_ENDCAP_FLAT, m_nPlotLineSize, &lb, 0, NULL);
	}
	hOldPen = (HPEN)SelectObject(hDC, hPen );

	// Draw the dataset

	switch( plottype )
	{
	case kXYPlotScatter:
		//Only need draw markers, have already done
		SelectObject(hDC,(HBRUSH)GetStockObject(NULL_BRUSH)); /* [FIX PD-A-08] no owned brush; DoDraw restores via saved DC state below */
		break;
	case kXYPlotConnect:
	case kXYPlotStepHV:
	case kXYPlotStepVH:
	case kXYPlotStepHVH:
	case kXYPlotStepVHV:
		if(!m_bCompactDraw && m_bColorPtByPt && m_vPointColors.size() == GetData().size())
		{
			MyDrawLineCrPtByPt(hDC, plottype, m_vPointColors, m_crPlotColor, m_nPlotLineSize, m_nPlotLineStyle, m_nLineCapStart, m_nLineCapEnd, m_nLineJoint, m_lnSeg.m_pPoints, m_lnSeg.m_nPts);
		}
		else if(!m_bCompactDraw && (m_bMultiColorMode && CheckSegColors()) )
		{
			/* [FIX PP-F5d] the renderer uses the sub range of the segment
			   colours that is inside the data range; the colours outside are
			   not erased from the list of the user any more. */
			int nSegFirst = 0;
			int nSegCount = GetSegColorRange(nSegFirst);
			MyDrawLineCrMulti(hDC, m_pPlot, plotRect, m_xScale, m_yScale, ppfRange, m_vSegColors, nSegFirst, nSegCount, m_nMultiColorInputType, m_nPlotLineSize, m_nPlotLineStyle, m_nLineCapStart, m_nLineCapEnd, m_nLineJoint, m_lnSeg.m_pPoints, m_lnSeg.m_nPts);
		}
		else if(!m_bCompactDraw && m_bBiColorMode )
		{
			MyDrawLineCrBi(hDC, m_pPlot, plotRect, m_xScale, m_yScale, ppfRange, m_ppfDataRange[0], m_ppfDataRange[1], m_crDataColor, m_crDataColor2, m_nMultiColorInputType, m_nPlotLineSize, m_nPlotLineStyle, m_nLineCapStart, m_nLineCapEnd, m_nLineJoint, m_lnSeg.m_pPoints, m_lnSeg.m_nPts);
		}
		//else if( !(m_bForceGdiPlus && CGlobal::IsGdiPlusInitialized()) && (m_nPlotLineSize == 1 || m_nPlotLineStyle == (int)PS_SOLID) ) 
		else if( !m_bForceGdiPlus && (m_nPlotLineSize == 1 || m_nPlotLineStyle == (int)PS_SOLID) ) 
		{
			if(!m_bSegHideMode)
			{
				if(m_lnSeg.m_nPts>1)PolylinePerf(hDC, m_lnSeg.m_pPoints, m_lnSeg.m_nPts, m_nPlotLineStyle, m_nPlotLineSize); /* [FIX PP-F4b] */
			}
			else
			{
				for(i=0; i<(int)m_vpLineSegs.size(); ++i)
				{
					PolylinePerf(hDC, m_vpLineSegs[i]->m_pPoints, m_vpLineSegs[i]->m_nPts, m_nPlotLineStyle, m_nPlotLineSize); /* [FIX PP-F4c] */
				}
			}
		}
		else
		{
			if(!m_bSegHideMode)
			{
				MyDrawPolyline(hDC, m_crPlotColor, m_nPlotLineSize, m_nPlotLineStyle, m_nLineCapStart, m_nLineCapEnd, m_nLineJoint, (Point *)m_lnSeg.m_pPoints, m_lnSeg.m_nPts, m_bAutoSmooth, m_bBSpline);
			}
			else
			{
				for(i=0; i<(int)m_vpLineSegs.size(); ++i)
				{
					MyDrawPolyline(hDC, m_crPlotColor, m_nPlotLineSize, m_nPlotLineStyle, m_nLineCapStart, m_nLineCapEnd, m_nLineJoint, (Point *)m_vpLineSegs[i]->m_pPoints, m_vpLineSegs[i]->m_nPts, m_bAutoSmooth, m_bBSpline);
				}
			}
		}
		
		break;
	case kXYPlotBezier:
		if( !m_bForceGdiPlus && (m_nPlotLineSize == 1 || m_nPlotLineStyle == (int)PS_SOLID) )
		{
			PolyBezier(hDC, m_lnSeg.m_pPoints, m_lnSeg.m_nPts);
		}
		else
		{
			MyDrawBeziers(hDC, m_crPlotColor, m_nPlotLineSize, m_nPlotLineStyle, m_nLineCapStart, m_nLineCapEnd, m_nLineJoint, (Point *)m_lnSeg.m_pPoints, m_lnSeg.m_nPts);
		}
		
		break;
	case kXYPlotBar:
		POINT *pts;
		DWORD *npts;
		pts = new POINT[2*m_lnSeg.m_nPts];
		npts = new DWORD[m_lnSeg.m_nPts];
		//ExtCreatePen在GDI+下创建扩展画笔
#if defined(_MSC_VER) && (_MSC_VER>=1400) && defined(_OPENMP)
#	pragma omp parallel for
#endif
		for(i=0; i<m_lnSeg.m_nPts; ++i)
		{
			npts[i] = 2;
			switch(m_nBarMode)
			{
			case kBarFromBottom:
				pts[2*i].x = m_lnSeg.m_pPoints[i].x;
				pts[2*i].y = plotRect.bottom;
				break;
			case kBarFromTop:
				pts[2*i].x = m_lnSeg.m_pPoints[i].x;
				pts[2*i].y = plotRect.top;
				break;
			case kBarFromLeft:
				pts[2*i].x = plotRect.left;
				pts[2*i].y = m_lnSeg.m_pPoints[i].y;
				break;
			case kBarFromRight:
				pts[2*i].x = plotRect.right;
				pts[2*i].y = m_lnSeg.m_pPoints[i].y;
				break;
			}
			pts[2*i+1].x = m_lnSeg.m_pPoints[i].x;
			pts[2*i+1].y = m_lnSeg.m_pPoints[i].y;
		}
		PolyPolyline(hDC, pts, npts, m_lnSeg.m_nPts);
		
		delete []npts;
		delete []pts;
	
		break;
	default:
		break;
	}
	
	SelectObject( hDC,hOldPen );
	DeleteObject(hPen);
}

template<> void	CPlotDataImpl<DataPoint2D>::DrawAdditionalPre( HDC hDC, const RECT &plotRect, const double **ppfRange )
{
// 	if(IsEnableXBaseline() || IsEnableYBaseline())
// 	{
// 		if(IsBaselineShow())DrawBaseline(hDC, plotRect, ppfRange);
// 	}
// 	
// 	if(m_bTitleShow)
// 	{
// 		DrawPlotDataTitle(hDC, plotRect, ppfRange);
// 	}
// 	
// 	if(GetInfo() != _TEXT("") )
// 	{
// 		DrawPlotDataInfo(hDC, plotRect, ppfRange);
// 	}
// 	
// 	
// 	if(m_bErrorBarMode) 
// 	{
// 		DrawErrorBars(hDC, plotRect, ppfRange);
// 	}
	if(m_bDataFill)
	{
		if(AppendFillPoints(hDC, plotRect, ppfRange))
		{
			DrawFillArea(hDC, plotRect, ppfRange);
		}
	}
// 	if(m_bDataBarShow)
// 	{
// 		DrawDataBars(hDC, plotRect, ppfRange);
// 	}
// 	
// 	if(m_bHisto)
// 	{
// 		DrawHisto(hDC, plotRect, ppfRange);
// 	}
// 	if(m_bMarkerShow || m_bMarkFirstPoint || m_bMarkLastPoint || m_bMarkSinglePoint)
// 	{
// 		DrawMarkers(hDC, plotRect, ppfRange);
// 	}
// 	if(GetDataSet()->IsPointSelectionMode())
// 	{
// 		DrawPointSelectionMode(hDC, plotRect, ppfRange);
// 	}
// 	if(m_bDataPointInfoShow)
// 	{
// 		DrawDataPointInfo(hDC, plotRect, ppfRange);
// 	}
// 	if(m_bSpanMode)
// 	{
// 		DrawDataSpan(hDC, plotRect, ppfRange);
// 	}
}

template<> void	CPlotDataImpl<DataPoint2D>::DrawAdditionalPost( HDC hDC, const RECT &plotRect, const double **ppfRange )
{
	if(IsEnableXBaseline() || IsEnableYBaseline())
	{
		if(IsBaselineShow())DrawBaseline(hDC, plotRect, ppfRange);
	}
	
	if(m_bTitleShow)
	{
		DrawPlotDataTitle(hDC, plotRect, ppfRange);
	}
	
	if(GetInfo() != _TEXT("") )
	{
		DrawPlotDataInfo(hDC, plotRect, ppfRange);
	}
	
	
	if(m_bErrorBarMode) 
	{
		DrawErrorBars(hDC, plotRect, ppfRange);
	}
// 	if(m_bDataFill)
// 	{
// 		if(AppendFillPoints(hDC, plotRect, ppfRange))
// 		{
// 			DrawFillArea(hDC, plotRect, ppfRange);
// 		}
// 	}
	if(m_bDataBarShow)
	{
		DrawDataBars(hDC, plotRect, ppfRange);
	}
	
	if(m_bHisto)
	{
		DrawHisto(hDC, plotRect, ppfRange);
	}
	if(m_bMarkerShow || m_bMarkFirstPoint || m_bMarkLastPoint || m_bMarkSinglePoint)
	{
		DrawMarkers(hDC, plotRect, ppfRange);
	}
	if(GetDataSet()->IsPointSelectionMode())
	{
		DrawPointSelectionMode(hDC, plotRect, ppfRange);
	}
	if(m_bDataPointInfoShow)
	{
		DrawDataPointInfo(hDC, plotRect, ppfRange);
	}
	if(m_bSpanMode)
	{
		DrawDataSpan(hDC, plotRect, ppfRange);
	}
}

//template<typename DataT>
//void	CPlotDataImpl<DataT>::DrawPlotData(HDC hDC, const RECT &plotRect, double *xRange, double *yRange)
template<> void	CPlotDataImpl<DataPoint2D>::DrawPlotData(HDC hDC, const RECT &plotRect, const double **ppfRange)
{
	if(GetDataCount()<=0 || !m_bVisible)return;
	
	CGlobal::MyLock();
	
	{
		double dx = ppfRange[0][1] - ppfRange[0][0]; /* [FIX PD-B-05] */
		double dy = ppfRange[1][1] - ppfRange[1][0];
		m_xScale = (fabs(dx)>DBL_EPSILON)?((double)Width(plotRect))/dx:0.0;
		m_yScale = (fabs(dy)>DBL_EPSILON)?((double)Height(plotRect))/dy:0.0;
	}
	
	if(m_bCompactDraw && !IsClipData())
	{
		if( m_vDrawData.size()<=0 ||
			m_vDrawData.size()!=m_nDrawDataOldSize ||
			m_lnSeg.m_nDatas != GetDataCount() ||
			m_bDrawDataChanged ||
			m_bDragMoved )
		{
			CreateCompactData(plotRect, ppfRange);
		}
	}
	
	if(IsDataScaleNeeded(plotRect, ppfRange))
	{
		if(m_pDataSet->IsOptimalCreateScreenPointsFast())
		{
			if(!CreateScreenPointsFast(plotRect, ppfRange, m_lnSeg))
			{
				CGlobal::MyUnlock();
				return;
			}
		}
		else
		{
			if(!CreateScreenPoints(plotRect, ppfRange, m_lnSeg))
			{
				CGlobal::MyUnlock();
				return;
			}
		}
		
	}
	
	DrawAdditionalPre(hDC, plotRect, ppfRange);
	
	if(m_bDataLineShow)
	{
		DrawCurveOnly(hDC, plotRect, ppfRange );
	}

	DrawAdditionalPost(hDC, plotRect, ppfRange);

	CGlobal::MyUnlock();
}

template<> void	CPlotDataImpl<DataPoint2D>::DrawPlotDataFast(HDC hDC, const RECT &plotRect, const double **ppfRange)
{
	CGlobal::MyLock();
	
	{
		double dx = ppfRange[0][1] - ppfRange[0][0]; /* [FIX PD-B-05] */
		double dy = ppfRange[1][1] - ppfRange[1][0];
		m_xScale = (fabs(dx)>DBL_EPSILON)?((double)Width(plotRect))/dx:0.0;
		m_yScale = (fabs(dy)>DBL_EPSILON)?((double)Height(plotRect))/dy:0.0;
	}
	
	CreateScreenPointsFaster(plotRect, ppfRange);
	
	HPEN		hPen, hOldPen;
	
	hPen = CreatePen( m_nPlotLineStyle, m_nPlotLineSize, m_crPlotColor );
	hOldPen = (HPEN)SelectObject(hDC, hPen );

	if(!PolylineGuarded(hDC, m_lnSeg.m_pPoints, m_lnSeg.m_nPts)) Polyline(hDC, m_lnSeg.m_pPoints, m_lnSeg.m_nPts) /* [DX-P6B-line] */;

	SelectObject( hDC,hOldPen );
	DeleteObject(hPen);
	
	CGlobal::MyUnlock();
}


Declare_Namespace_End
