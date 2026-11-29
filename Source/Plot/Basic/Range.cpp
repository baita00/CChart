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

#include "Range.h"
#include "MyArchive.h"

using namespace NsCChart;

CRange::CRange()
{
	SetDefaults();
}

CRange::~CRange()
{

}

void	CRange::SetDefaults()
{
	m_pfPlotRange[0] = -1.0;
	m_pfPlotRange[1] = 1.0;
	m_pfLastPlotRange[0] = -2.0;
	m_pfLastPlotRange[1] = 2.0;
	m_bRangeSet = false;
	m_bEdgeRangeEnable = false;
	m_pfEdgeRange[0] = -1.0;
	m_pfEdgeRange[1] = 1.0;
		
	m_bAutoRange = true;
	m_bStaticRange = false;

	m_bExactRange = false;
	m_bOptimalExactRange = true;
	m_bOptimalZeroRepair = true;
	m_bOptimalSymetryRepair = true;
	m_bOptimalLExtend	= false;
	m_bOptimalUExtend	= false;

	m_bAutoMajorTick = true;
	m_bAutoMinorTick = true;

	m_nMajorTicks = 4;
	m_nMinorTicks = 5;

	m_fTickMin = -1;
	m_fTickMax = 1;

	m_fAtom = 1.0;
	m_fAtomZero = 0.0;

	m_bRangeByInterval = false;
	m_fTicksInterval = 1.0;
	
	m_bLogarithm = false;

	m_bDenseTicks = false;

	m_bFloatTicks = false;

	m_bFloatTicksOld = false;

	m_bGapDetermined = false;
	m_fTickGap = 1.0;
	m_bDefExpandWhileGapDet = false;

	m_nZoomCenter = kRangeZoomCenterM;

	m_tmtStartTime = 0;
}

void	CRange::CopySettings(const CRange *src)
{
	DECLARE_MEMBER_SET(StaticRange, b);
	DECLARE_MEMBER_SET(AutoRange, b);
	DECLARE_MEMBER_SET(ExactRange, b);
	DECLARE_MEMBER_SET(OptimalExactRange, b);
	DECLARE_MEMBER_SET(OptimalZeroRepair, b);
	DECLARE_MEMBER_SET(OptimalSymetryRepair, b);
	DECLARE_MEMBER_SET(OptimalLExtend, b);
	DECLARE_MEMBER_SET(OptimalUExtend, b);

#if	defined(_MSC_VER) && (_MSC_VER>=1300)
	memcpy_s(m_pfPlotRange, 2*sizeof(double), src->m_pfPlotRange, 2*sizeof(double));
	memcpy_s(m_pfLastPlotRange, 2*sizeof(double), src->m_pfLastPlotRange, 2*sizeof(double));
#else
	memcpy(m_pfPlotRange, src->m_pfPlotRange, 2*sizeof(double));
	memcpy(m_pfLastPlotRange, src->m_pfLastPlotRange, 2*sizeof(double));
#endif
	DECLARE_MEMBER_SET(RangeSet, b);
	
	DECLARE_MEMBER_SET(AutoMajorTick, b);
	DECLARE_MEMBER_SET(AutoMinorTick, b);
	
	DECLARE_MEMBER_SET(DenseTicks, b);
	DECLARE_MEMBER_SET(FloatTicksOld, b);
	DECLARE_MEMBER_SET(FloatTicks, b);	
	DECLARE_MEMBER_SET(MajorTicks, n);
	DECLARE_MEMBER_SET(MinorTicks, n);
	DECLARE_MEMBER_SET(TickMin, f);
	DECLARE_MEMBER_SET(TickMax, f);
	DECLARE_MEMBER_SET(Atom, f);
	DECLARE_MEMBER_SET(AtomZero, f);
	DECLARE_MEMBER_SET(SegsPrefer, n);
	DECLARE_MEMBER_SET(GapDetermined, b);
	DECLARE_MEMBER_SET(TickGap, f);
	DECLARE_MEMBER_SET(DefExpandWhileGapDet, b);
	
	DECLARE_MEMBER_SET(RangeByInterval, b);
	DECLARE_MEMBER_SET(TicksInterval, f);
	DECLARE_MEMBER_SET(Logarithm, b);
	DECLARE_MEMBER_SET(ZoomCenter, n);
	DECLARE_MEMBER_SET(StartTime, tmt);
}

void	CRange::CopyAll(const CRange *src)
{
	CopySettings(src);
}

void	CRange::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForRange);
	
	DECLARE_SERIAL_MEMBER(StaticRange, b);
	DECLARE_SERIAL_MEMBER(AutoRange, b);
	DECLARE_SERIAL_MEMBER(ExactRange, b);
	DECLARE_SERIAL_MEMBER(OptimalExactRange, b);
	DECLARE_SERIAL_MEMBER(OptimalZeroRepair, b);
	DECLARE_SERIAL_MEMBER(OptimalSymetryRepair, b);
	DECLARE_SERIAL_MEMBER(OptimalLExtend, b);
	DECLARE_SERIAL_MEMBER(OptimalUExtend, b);
	
//	memcpy(m_pfPlotRange, src->m_pfPlotRange, 2*sizeof(double));
//	memcpy(m_pfLastPlotRange, src->m_pfLastPlotRange, 2*sizeof(double));
	DECLARE_SERIAL_MEMBER(PlotRange[0], pf);
	DECLARE_SERIAL_MEMBER(PlotRange[1], pf);
	DECLARE_SERIAL_MEMBER(LastPlotRange[0], pf);
	DECLARE_SERIAL_MEMBER(LastPlotRange[1], pf);
	DECLARE_SERIAL_MEMBER(RangeSet, b);
	
	DECLARE_SERIAL_MEMBER(AutoMajorTick, b);
	DECLARE_SERIAL_MEMBER(AutoMinorTick, b);
	
	DECLARE_SERIAL_MEMBER(DenseTicks, b);
	DECLARE_SERIAL_MEMBER(FloatTicksOld, b);
	DECLARE_SERIAL_MEMBER(FloatTicks, b);	
	DECLARE_SERIAL_MEMBER(MajorTicks, n);
	DECLARE_SERIAL_MEMBER(MinorTicks, n);
	DECLARE_SERIAL_MEMBER(TickMin, f);
	DECLARE_SERIAL_MEMBER(TickMax, f);
	DECLARE_SERIAL_MEMBER(Atom, f);
	DECLARE_SERIAL_MEMBER(AtomZero, f);
	DECLARE_SERIAL_MEMBER(SegsPrefer, n);
	DECLARE_SERIAL_MEMBER(GapDetermined, b);
	DECLARE_SERIAL_MEMBER(TickGap, f);
	DECLARE_SERIAL_MEMBER(DefExpandWhileGapDet, b);
	
	DECLARE_SERIAL_MEMBER(RangeByInterval, b);
	DECLARE_SERIAL_MEMBER(TicksInterval, f);
	DECLARE_SERIAL_MEMBER(Logarithm, b);
	DECLARE_SERIAL_MEMBER(ZoomCenter, n);
	DECLARE_SERIAL_MEMBER(StartTime, tmt);
}

