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

#include "RangeImpl.h"
#include "PlotUtility.h"
#include <math.h>

using namespace NsCChart;

CRangeImpl::CRangeImpl()
{

}

CRangeImpl::~CRangeImpl()
{

}

void	CRangeImpl::SetOptimalRange( double low, double high )
{
	double range[2], optRange[2];
	range[0] = low; range[1] = high;
	int optMajorTicks=m_nMajorTicks, optMinorTicks=m_nMinorTicks;
	if(!m_bRangeByInterval)
	{
		GetOptimalRange( range, optRange, &optMajorTicks, &optMinorTicks, false, 
			m_bOptimalExactRange,
			m_bOptimalZeroRepair,
			m_bOptimalSymetryRepair,
			m_bOptimalLExtend,
			m_bOptimalUExtend);
	}
	else
	{
		GetOptimalRangeByInterval( range, optRange, m_fTicksInterval, &optMajorTicks, &optMinorTicks);
	}
	
#if	defined(_MSC_VER) && (_MSC_VER>=1300)	
	memcpy_s(m_pfPlotRange, 2*sizeof(double), optRange, 2*sizeof(double));
#else
	memcpy(m_pfPlotRange, optRange, 2*sizeof(double));
#endif
	m_nMajorTicks = optMajorTicks;
	m_nMinorTicks = optMinorTicks;
}

void	CRangeImpl::ConfineRange(double *range, const double *edgeRange)
{
	if(range[0]<edgeRange[0])range[0]=edgeRange[0];
	if(range[1]>edgeRange[1])range[1]=edgeRange[1];
}

void	CRangeImpl::SetRange( double low, double high, bool bRangeSet )
{
	// [FIX CM2] UI dialogs feed log10(0)/log10(-1) straight into this
	// setter. Reject NaN / INF / overflow instead of poisoning the range.
	if(!(low == low && high == high) || fabs(low) > 1.0e300 || fabs(high) > 1.0e300)return;
	// [FIX CM7] A zero-width axis collapses every point and tick onto
	// the frame edge; give it a finite span (0.5 decade for log axes).
	if(high <= low)
	{
		double mid = 0.5*(low+high);
		double half = IsLogarithm()?0.5:fmax(0.5, 0.05*fabs(mid));
		low = mid-half; high = mid+half;
	}
	m_pfPlotRange[0] = low;
	m_pfPlotRange[1] = high;
	SetRangeSet(bRangeSet);
	
	double outRange[2];

	// [FIX CM1][FIX CM6] Manual log ranges keep the decade grid: snap to
	// floor/ceil, derive (decades-1) major + 9 minor ticks, and NEVER let
	// the linear nice-number optimiser (or a float-tick frame) replace
	// them. Linear axes are completely untouched.
	if(IsLogarithm())
	{
		double lo = floor(low), hi = ceil(high);
		if(hi <= lo)hi = lo + 1.0;
		m_pfPlotRange[0] = lo;
		m_pfPlotRange[1] = hi;
		int decades = (int)(hi - lo);
		if(m_bAutoMajorTick)SetTickCount(decades-1);
		if(m_bAutoMinorTick)SetMinorTickCount(9);
		SetTickMin(lo);
		SetTickMax(hi);
	}
	else if(!IsFloatTicks())
	{
		double range[2];
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
		memcpy_s(range, 2*sizeof(double), m_pfPlotRange, 2*sizeof(double));
#else
		memcpy(range, m_pfPlotRange, 2*sizeof(double));
#endif
		if(fabs(GetAtom())!=0.0 && fabs(GetAtom())!=1.0)
		{
			range[0]=(range[0]-GetAtomZero())/(GetAtom());
			range[1]=(range[1]-GetAtomZero())/(GetAtom());
		}

		int nMajor, nMinor;
		GetOptimalRangeExact(range, outRange, &nMajor, &nMinor);
		if(m_bAutoMajorTick)m_nMajorTicks = nMajor;
		if(m_bAutoMinorTick)m_nMinorTicks = nMinor;

		if(fabs(GetAtom())!=0.0 && fabs(GetAtom())!=1.0)
		{
			outRange[0]=outRange[0]*(GetAtom())+(GetAtomZero());
			outRange[1]=outRange[1]*(GetAtom())+(GetAtomZero());
		}
	}
	else
	{
		double v1, v2, realGap;
		if(fabs(GetAtom())!=0.0 && fabs(GetAtom())!=1.0)
		{
			v1 = (m_pfPlotRange[0]-GetAtomZero())/GetAtom();
			v2 = (m_pfPlotRange[1]-GetAtomZero())/GetAtom();
			realGap = m_fTickGap / GetAtom();
		}

		if(!m_bGapDetermined) // [FIX FT9] mirror the Atom transform used by the gap branch
		{
			if(fabs(GetAtom())!=0.0 && fabs(GetAtom())!=1.0)
			{
				RegulateTicks(v1, v2, m_nMajorTicks, m_nMinorTicks, m_fTickMin, m_fTickMax);
				m_fTickMin = m_fTickMin*GetAtom() + GetAtomZero();
				m_fTickMax = m_fTickMax*GetAtom() + GetAtomZero();
			}
			else
			{
				RegulateTicks(m_pfPlotRange[0]-GetAtomZero(), m_pfPlotRange[1]-GetAtomZero(), m_nMajorTicks, m_nMinorTicks, m_fTickMin, m_fTickMax);
				m_fTickMin += GetAtomZero();
				m_fTickMax += GetAtomZero();
			}
		}
		else
		{
			if(fabs(GetAtom())!=0.0 && fabs(GetAtom())!=1.0)
			{
				ComputeTicksWithGap(v1, v2, realGap, m_nMajorTicks, m_nMinorTicks, m_fTickMin, m_fTickMax);
				m_fTickMin = m_fTickMin*GetAtom() + GetAtomZero();
				m_fTickMax = m_fTickMax*GetAtom() + GetAtomZero();
			}
			else
			{
				ComputeTicksWithGap(m_pfPlotRange[0]-GetAtomZero(), m_pfPlotRange[1]-GetAtomZero(), m_fTickGap, m_nMajorTicks, m_nMinorTicks, m_fTickMin, m_fTickMax);
				m_fTickMin += GetAtomZero();
				m_fTickMax += GetAtomZero();
			}
		}
	}
}

void	CRangeImpl::SetRange( double low, double high, int nTicks, int nMinorTicks, bool bRangeSet/* =true */ )
{
	SetRange(low, high, bRangeSet);
	// [FIX CM1] In log mode the 3-argument setter already chose decade
	// tick counts; never overwrite them with linear optimiser output.
	if(!IsLogarithm())
	{
		SetTickCount(nTicks);
		SetMinorTickCount(nMinorTicks);
	}
}

void	CRangeImpl::SetRange( double low, double high, int nTicks, int nMinorTicks, double fTickMin, double fTickMax, bool bRangeSet)
{
	m_pfPlotRange[0] = low;
	m_pfPlotRange[1] = high;
	SetTickCount(nTicks);
	SetMinorTickCount(nMinorTicks);
	SetTickMin(fTickMin);
	SetTickMax(fTickMax);
	SetRangeSet(bRangeSet);
	//m_bXAutoRange = false;
}

bool	CRangeImpl::IsRangeChanged()
{
	//if(!IsRangeSet())return true;
	if(memcmp(m_pfPlotRange, m_pfLastPlotRange, 2*sizeof(double)) != 0)return true;
	return false;
}

void	CRangeImpl::CalcRange(double range[2], double dataRange[2], bool bNewDataComming)
{
	//double *pRange = (bX?m_pfXPlotRange:m_pfYPlotRange);
	double pRange[2];
	GetRange(pRange);

	int nMajorT=m_nMajorTicks, nMinorT=m_nMinorTicks;
	double realGap = m_fTickGap; // [FIX CM4] Atom transform skipped on log axes; keep initialised

#if	defined(_MSC_VER) && (_MSC_VER>=1300)
	memcpy_s(range, 2*sizeof(double), pRange, 2*sizeof(double));
#else
	memcpy(range, pRange, 2*sizeof(double));
#endif
	
	double optRange[2];
	if(IsExactRange())
	{
		if(!IsRangeSet())
		{

#if	defined(_MSC_VER) && (_MSC_VER>=1300)
			memcpy_s(range, 2*sizeof(double), dataRange, 2*sizeof(double));
#else
			memcpy(range, dataRange, 2*sizeof(double));
#endif
		}

		// [FIX CM1][FIX CM6] Log axes are decade based even when the user
		// selected an exact range: snap to floor/ceil and use decade ticks.
		if(IsLogarithm())
		{
			range[0] = floor(range[0]);
			range[1] = ceil(range[1]);
			if(range[1] <= range[0])range[1] = range[0] + 1.0;
			int decades = (int)(range[1] - range[0]);
			if(IsAutoMajorTick())SetTickCount(decades-1);
			if(IsAutoMinorTick())SetMinorTickCount(9);
			SetTickMin(range[0]);
			SetTickMax(range[1]);
			SetRange(range);
			SetRangeSet(true);
			return;
		}

		if(fabs(GetAtom())!=0.0 && fabs(GetAtom())!=1.0)
		{
			range[0]=(range[0]-GetAtomZero())/(GetAtom());
			range[1]=(range[1]-GetAtomZero())/(GetAtom());
			realGap = m_fTickGap/GetAtom();
		}
		
		if(IsFloatTicks())
		{
			if(!m_bGapDetermined)RegulateTicks(range[0], range[1], m_nMajorTicks, m_nMinorTicks, m_fTickMin, m_fTickMax);
			else
			{
				if(fabs(GetAtom())!=0.0 && fabs(GetAtom())!=1.0)
				{
					ComputeTicksWithGap(range[0], range[1], realGap, m_nMajorTicks, m_nMinorTicks, m_fTickMin, m_fTickMax);
				}
				else
				{
					ComputeTicksWithGap(range[0]-GetAtomZero(), range[1]-GetAtomZero(), m_fTickGap, m_nMajorTicks, m_nMinorTicks, m_fTickMin, m_fTickMax);
					m_fTickMin += GetAtomZero();
					m_fTickMax += GetAtomZero();

					m_pfPlotRange[0] = m_fTickMin - m_fTickGap/2.0;
					m_pfPlotRange[1] = m_fTickMax + m_fTickGap/2.0;
				}
			}
		}
		else
		{
			GetOptimalRangeExact( range, optRange, &nMajorT, &nMinorT, GetSegsPrefer() ); 
			if(IsAutoMajorTick())(SetTickCount(nMajorT));
			if(IsAutoMinorTick())(SetMinorTickCount(nMinorT));
		}
		if(fabs(GetAtom())!=0.0 && fabs(GetAtom())!=1.0)
		{
			range[0]=range[0]*(GetAtom())+(GetAtomZero());
			range[1]=range[1]*(GetAtom())+(GetAtomZero());
		}

		//memcpy(bX?m_pfXPlotRange:m_pfYPlotRange, range, 2*sizeof(double));
		SetRange(range);
		SetRangeSet(true);
		return;
	}
	
	if(bNewDataComming)
	{
		if(IsAutoRange())SetRangeSet(false);
		//SetRangeSet(false);
	}
	if(IsAutoRange()) (SetRangeSet(false));
	double Range[2];
	if(!IsRangeSet())
	{
		//GetDataRange(Range);
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
		memcpy_s(Range, 2*sizeof(double), dataRange, 2*sizeof(double));
#else
		memcpy(Range, dataRange, 2*sizeof(double));
#endif
		
		// divide
		realGap = m_fTickGap;
		// [FIX CM4] Atom/AtomZero is a linear scale on DATA values; on
		// log10 values it would rescale whole decades. Skip it for log axes.
		if(!IsLogarithm() && fabs(GetAtom())!=0.0 && fabs(GetAtom())!=1.0)
		{
			Range[0]=(Range[0]-(GetAtomZero()))/(GetAtom());
			Range[1]=(Range[1]-(GetAtomZero()))/(GetAtom());
			realGap /= GetAtom();
		}
		
		if(IsFloatTicks())
		{
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
			memcpy_s(range, 2*sizeof(double), Range, 2*sizeof(double));
#else
			memcpy(range, Range, 2*sizeof(double));
#endif

			if(!m_bGapDetermined)RegulateTicks(Range[0], Range[1], m_nMajorTicks, m_nMinorTicks, m_fTickMin, m_fTickMax);
			else
			{
				if(fabs(GetAtom())!=0.0 && fabs(GetAtom())!=1.0)
				{
					ComputeTicksWithGap(Range[0], Range[1], realGap, m_nMajorTicks, m_nMinorTicks, m_fTickMin, m_fTickMax);
				}
				else
				{
					ComputeTicksWithGap(Range[0]-GetAtomZero(), Range[1]-GetAtomZero(), m_fTickGap, m_nMajorTicks, m_nMinorTicks, m_fTickMin, m_fTickMax);
					m_fTickMin += GetAtomZero();
					m_fTickMax += GetAtomZero();
				}
				
			}
		}
		else
		{
			if(!(IsLogarithm()))
			{
				if(!m_bRangeByInterval)
				{
					GetOptimalRange( Range, range, &nMajorT, &nMinorT, true,
						IsOptimalExactRange(),
						IsOptimalZeroRepair(),
						IsOptimalSymetryRepair(),
						IsOptimalLExtend(),
						IsOptimalUExtend() );
				}
				else
				{
					GetOptimalRangeByInterval( Range, range, m_fTicksInterval, &nMajorT, &nMinorT);
					//TCHAR str[128];
					//_stprintf(str, _T("%g, %g, %g, %d, %d"), range[0], range[1], m_fTicksTnterval, nMajorT, nMinorT);
					//MessageBox(NULL, str, _T("info"), MB_OK);
				}
				
				if(IsAutoMajorTick())(SetTickCount(nMajorT));
				if(IsAutoMinorTick())(SetMinorTickCount(nMinorT));
			}
			else
			{
				range[0] = floor(Range[0]);
				range[1] = ceil(Range[1]);
				//GetOptimalRangeExact( Range, range, bX?&m_nMajorTicksX:&m_nMajorTicksY, bX?&m_nMinorTicksX:&m_nMinorTicksY );
				if(IsAutoMajorTick())(SetTickCount(int(range[1] - range[0] - 1)));
				if(IsAutoMinorTick())(SetMinorTickCount(9));
				
				(SetTickMin(range[0]));
				(SetTickMax(range[1]));
			}
			// [FIX CM6] Dense ticks would fold the 9 log minor ticks into
			// non-decade major labels; ignore the switch on log axes.
			if(m_bDenseTicks && !IsLogarithm())
			{
				SetTickCount( (GetTickCount()+1)*GetMinorTickCount()-1 );
				SetMinorTickCount(1);
			}
		}
		SetRangeSet(true);
		// reverse
		// [FIX CM4] no linear Atom scaling on log values
		if(!IsLogarithm() && fabs(GetAtom())!=0.0 && fabs(GetAtom())!=1.0)
		{
			//Range[0] = floor(range[0]);
			//Range[1] = ceil(range[1]);
			range[0]=range[0]*fabs(GetAtom())+(GetAtomZero());
			range[1]=range[1]*fabs(GetAtom())+(GetAtomZero());
			
			//GetOptimalRangeExact( Range, range, &nMajorT, &nMinorT, bX?m_nSegsPreferX:m_nSegsPreferY );
			//if(bX?m_bAutoMajorTickX:m_bAutoMajorTickY)(bX?m_nMajorTicksX:m_nMajorTicksY)=nMajorT;
			//if(bX?m_bAutoMinorTickX:m_bAutoMinorTickY)(bX?m_nMinorTicksX:m_nMinorTicksY)=nMinorT;
		}

		
/*		if(m_bGapDetermined && m_bDefExpandWhileGapDet)
		{
			range[0] = min(m_pfPlotRange[0], m_fTickMin - m_fTickGap/2.0);
			range[1] = max(m_pfPlotRange[1], m_fTickMax + m_fTickGap/2.0);
		}
*/
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
		memcpy_s(pRange, 2*sizeof(double), range, 2*sizeof(double));
#else
		memcpy(pRange, range, 2*sizeof(double));
#endif
		if(m_bEdgeRangeEnable)
		{
			ConfineRange(pRange, m_pfEdgeRange);
			double outRange[2];
			int nTicks, nMinor;
			// [FIX CM1] The edge-range bypass used to call the linear nice
			// number optimiser and destroy the decade grid. Keep decades.
			if(IsLogarithm())
			{
				outRange[0] = floor(pRange[0]);
				outRange[1] = ceil(pRange[1]);
				if(outRange[1] <= outRange[0])outRange[1] = outRange[0] + 1.0;
				nTicks = (int)(outRange[1] - outRange[0]) - 1;
				nMinor = 9;
			}
			else
			{
				GetOptimalRangeExact(pRange, outRange, &nTicks, &nMinor);
			}
			SetRange(outRange[0], outRange[1], nTicks, nMinor);
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
			memcpy_s(range, 2*sizeof(double), outRange, 2*sizeof(double));
#else
			memcpy(range, outRange, 2*sizeof(double));
#endif
		}
		else
		{
			SetRange(pRange);
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
			memcpy_s(range, 2*sizeof(double), pRange, 2*sizeof(double));
#else
			memcpy(range, pRange, 2*sizeof(double));
#endif
		}
		
	}
	else
	{
		GetRange(range);
	}
}

void		CRangeImpl::ZoomRange( double fFact )
{
	if(fFact<=0)return;

	double ct;
	switch(m_nZoomCenter)
	{
	case kRangeZoomCenterL:
		ct = m_pfPlotRange[0];
		break;
	case kRangeZoomCenterH:
		ct = m_pfPlotRange[1];
		break;
	case kRangeZoomCenterM:
		ct = (m_pfPlotRange[0] + m_pfPlotRange[1])/2.0;
		break;
	default:
		return;
	}

	m_pfPlotRange[0] = ct + fFact*(m_pfPlotRange[0] - ct);
	m_pfPlotRange[1] = ct + fFact*(m_pfPlotRange[1] - ct);
}

/*
double		CRangeImpl::GetMajorTickPosValue( int whichTick )
{
	double		range,pos,epsl=1.0e-12;
	
	
	int nTicks = (GetTickCount());
	
	// Assume user has checked the tick values first
	if(!(IsFloatTicks()))
	{
		range = m_pfPlotRange[1]-m_pfPlotRange[0];
	}
	else
	{
		range = (GetTickMax()) - (GetTickMin());
	}
	
	double startVal;
	if(!(IsFloatTicks()))
	{
		startVal = m_pfPlotRange[0];
	}
	else
	{
		startVal = (GetTickMin());
	}
	
	if( nTicks >= 0 )
	{
		// User has specified number of ticks
		pos = startVal + (double)whichTick * range/((double)nTicks+1.0);
		if(range!=0.0)
		{
			if(fabs(pos/range)<epsl)pos=0.0;
		}
	}
	else
	{
		// For now, just use four regions
		pos = startVal + range * (double)whichTick/((double)5.0);
		if(range!=0.0)
		{
			if(fabs(pos/range)<epsl)pos=0.0;
		}
	}
	
	return pos;
}

bool		CRangeImpl::GetMinorTickPosValue( int whichMajor, double *fPos )
{	
	// Assume user has checked the tick values first
	if( (GetMinorTickCount()) <=0 )
		return false;
	
	double pos1, pos2;
	pos1 = GetMajorTickPosValue(whichMajor);
	pos2 = GetMajorTickPosValue(whichMajor+1);
	
	int i;
	if(!(IsLogarithm()))
	{
		for(i=0; i<=(GetMinorTickCount()); ++i)
		{
			fPos[i] = pos1 + i * (pos2 - pos1)/(GetMinorTickCount());
		}
	}
	else
	{
		for(i=0; i<=(GetMinorTickCount()); ++i)
		{
			fPos[i] = log10( pow(10, pos1) + i * ( pow(10, pos2)-pow(10, pos1) )/(GetMinorTickCount() ) );
		}
	}
	
	return true;
}
*/