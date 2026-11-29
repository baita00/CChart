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
#include <time.h>

#include "CChartNameSpace.h"
#include "MyDeclares.h"
#include "MyArchive.h"

Declare_Namespace_CChart

/* [FIX NT-6] runtime tick mode forward declaration (defined in PlotUtility.cpp) */
int GetTickCalcMode(void);

class CRange
{
public:
	CRange();
	virtual ~CRange();

protected:
	void		SetDefaults();

	DECLARE_SETTING_FUNCS(CRange);
	DECLARE_MYSERIAL(CRange);

protected:
	DECLARE_FIELD_BOOL_V(bool, StaticRange, b);
	bool		m_bAutoRange;
	DECLARE_FIELD_BOOL_V(bool, ExactRange, b);
	DECLARE_FIELD_BOOL_V(bool, OptimalExactRange, b);
	DECLARE_FIELD_BOOL_V(bool, OptimalZeroRepair, b);
	DECLARE_FIELD_BOOL_V(bool, OptimalSymetryRepair, b);
	DECLARE_FIELD_BOOL_V(bool, OptimalLExtend, b);
	DECLARE_FIELD_BOOL_V(bool, OptimalUExtend, b);
	
	double		m_pfPlotRange[2];
	double		m_pfLastPlotRange[2];
	DECLARE_FIELD_BOOL_V(bool, RangeSet, b);
	DECLARE_FIELD_BOOL_V(bool, EdgeRangeEnable, b);
	double		m_pfEdgeRange[2];
	
	DECLARE_FIELD_BOOL_V(bool, AutoMajorTick, b);
	DECLARE_FIELD_BOOL_V(bool, AutoMinorTick, b);
	
	DECLARE_FIELD_BOOL_V(bool, DenseTicks, b);
	DECLARE_FIELD_BOOL_V(bool, FloatTicksOld, b);
	bool		m_bFloatTicks;	
	int			m_nMajorTicks, m_nMinorTicks;
	DECLARE_FIELD_GENE(double, TickMin, f);
	DECLARE_FIELD_GENE(double, TickMax, f);
	DECLARE_FIELD_GENE(double, Atom, f);
	DECLARE_FIELD_GENE(double, AtomZero, f);
	DECLARE_FIELD_GENE(int, SegsPrefer, n);
	DECLARE_FIELD_BOOL_V(bool, GapDetermined, b);
	DECLARE_FIELD_GENE(double, TickGap, f);
	DECLARE_FIELD_BOOL_V(bool, DefExpandWhileGapDet, b);

	DECLARE_FIELD_BOOL_V(bool, RangeByInterval, b);
	DECLARE_FIELD_GENE(double, TicksInterval, f);
	DECLARE_FIELD_BOOL_V(bool, Logarithm, b);
	DECLARE_FIELD_GENE(int, ZoomCenter, n);
	DECLARE_FIELD_GENE(time_t, StartTime, tmt);
	
public:
	inline	bool			IsAutoRange(){return this->m_bAutoRange;}
	inline	void			SetAutoRange(bool bAuto){this->m_bAutoRange = bAuto; if(bAuto)this->m_bRangeSet = false;}
		
	double*				GetRange(){return this->m_pfPlotRange;}
	void				GetRange( double *range )
	{
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
		memcpy_s(range, 2*sizeof(double), this->m_pfPlotRange, 2*sizeof(double));
#else
		memcpy(range, this->m_pfPlotRange, 2*sizeof(double));
#endif
	}
	double				GetLowerRange(){return this->m_pfPlotRange[0];}
	double				GetUpperRange(){return this->m_pfPlotRange[1];}

	double*				GetEdgeRange(){return this->m_pfEdgeRange;}
	void				GetEdgeRange( double *range )
	{
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
		memcpy_s(range, 2*sizeof(double), this->m_pfEdgeRange, 2*sizeof(double));
#else
		memcpy(range, this->m_pfEdgeRange, 2*sizeof(double));
#endif
	}
	void				SetEdgeRange(double *range)
	{
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
		memcpy_s(this->m_pfEdgeRange, 2*sizeof(double), range, 2*sizeof(double));
#else
		memcpy(this->m_pfEdgeRange, range, 2*sizeof(double));
#endif
	}
	
	double*				GetLastPlotRange(){return this->m_pfLastPlotRange;};
	void				GetLastPlotRange(double *range)
	{
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
		memcpy_s(range, 2*sizeof(double), this->m_pfLastPlotRange, 2*sizeof(double));
#else
		memcpy(range, this->m_pfLastPlotRange, 2*sizeof(double));
#endif
	}
	void				SetLastPlotRange(double *range)
	{
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
		memcpy_s(this->m_pfLastPlotRange, 2*sizeof(double), range, 2*sizeof(double));
#else
		memcpy(this->m_pfLastPlotRange, range, 2*sizeof(double));
#endif
	}
	
	// [FIX CM6] A logarithmic axis is DEFINED by its decade grid; a private
	// float-tick frame has no meaning there. Keep the user's flag stored
	// (disabling log restores it) but present the mode-correct value to
	// every consumer: CalcRange, AxisImpl, GridsImpl, Ranges3DImpl and the
	// plot-level IsX/YFloatTicks() forwarders all funnel through here.
	/* [FIX NT-7] log axis keeps its decade grid; mode 1=float/2=nice force the regulator path */
	inline	bool			IsFloatTicks( void )
	{
		if(this->IsLogarithm())return false;
		int m = GetTickCalcMode();
		if(m == 1 || m == 2)return true;
		return this->m_bFloatTicks;
	}
	// [FIX CM9] Raw STORED preference, without the log-mode gate. Status
	// snapshots, popup toggles and settings dialogs must round-trip THIS
	// value; reading the gated getter and writing it back would turn a
	// transient log-axis decision into a permanent loss of the choice
	// that should be restored when log mode is switched off again.
	inline	bool			IsFloatTicksPref( void ) { return this->m_bFloatTicks; }
	inline	void			SetFloatTicks( bool flt ) { this->m_bFloatTicks = flt; this->m_bRangeSet = false; }
	inline	int				GetTickCount(){ return this->m_nMajorTicks; }
	inline	void			SetTickCount(int count){ if(count<0)return; this->m_nMajorTicks = count; }
	inline	int				GetMinorTickCount(){ return this->m_nMinorTicks; }
	inline	void			SetMinorTickCount(int count){ if(count<=0)return; this->m_nMinorTicks = count; }
};

Declare_Namespace_End