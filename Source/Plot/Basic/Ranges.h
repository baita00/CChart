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
#include "CChartNameSpace.h"
#include "RangeImpl.h"

#define m_X0(A) GetClsRange(0)->A()
#define m_X1(A, B) GetClsRange(0)->A(B)
#define m_X2(A, B, C) GetClsRange(0)->A(B, C)
#define m_Y0(A) GetClsRange(1)->A()
#define m_Y1(A, B) GetClsRange(1)->A(B)
#define m_Y2(A, B, C) GetClsRange(1)->A(B, C)

#define Declare_Range_Func_BOOL(FunName)\
	inline	bool	Is##X##FunName(){return m_X0(Is##FunName);}\
	inline	void	Set##X##FunName(bool bV){m_X1(Set##FunName, bV);}\
	inline	bool	Is##Y##FunName(){return m_Y0(Is##FunName);}\
	inline	void	Set##Y##FunName(bool bV){m_Y1(Set##FunName, bV);}\
	inline	void	Set##FunName(bool bV){Set##X##FunName(bV);Set##Y##FunName(bV);}\

#define Declare_Range_Func_GENE(FunType, FunName)\
	inline	FunType	Get##X##FunName(){return m_X0(Get##FunName);}\
	inline	void	Set##X##FunName(FunType val){m_X1(Set##FunName, val);}\
	inline	FunType	Get##Y##FunName(){return m_Y0(Get##FunName);}\
	inline	void	Set##Y##FunName(FunType val){m_Y1(Set##FunName, val);}\

Declare_Namespace_CChart

template<int nDims>
class CRanges
{
public:
	CRanges();
	virtual ~CRanges();

protected:
	void	SetDefaults();

	DECLARE_SETTING_FUNCS(CRanges);
	DECLARE_MYSERIAL(CRanges);

protected:
	std::vector<CRangeImpl *>	m_vpRanges;
	
	DECLARE_FIELD_BOOL_V(bool, EqualXYRange, b);

public:
	CRangeImpl*				GetClsRange(int nIndex);
	CRangeImpl*				GetClsRangeConst(int nIndex)const;
	CRangeImpl*				GetXClsRange();
	CRangeImpl*				GetYClsRange();
	CRangeImpl*				GetZClsRange();
	
public:
	inline	bool			IsXAutoRange(){return m_X0(IsAutoRange);}
	inline	void			SetXAutoRange(bool bAuto){m_X1(SetAutoRange, bAuto); if(bAuto)m_X1(SetRangeSet, false);}
	inline	bool			IsYAutoRange(){return m_Y0(IsAutoRange);}
	inline	void			SetYAutoRange(bool bAuto){m_Y1(SetAutoRange, bAuto); if(bAuto)m_Y1(SetRangeSet, false);}

	Declare_Range_Func_BOOL(ExactRange);
	Declare_Range_Func_BOOL(OptimalExactRange);
	Declare_Range_Func_BOOL(OptimalZeroRepair);
	Declare_Range_Func_BOOL(OptimalSymetryRepair);
	Declare_Range_Func_BOOL(OptimalLExtend);
	Declare_Range_Func_BOOL(OptimalUExtend);
	Declare_Range_Func_BOOL(StaticRange);
	Declare_Range_Func_BOOL(AutoMajorTick);
	Declare_Range_Func_BOOL(AutoMinorTick);
	Declare_Range_Func_BOOL(DenseTicks);
	Declare_Range_Func_BOOL(FloatTicks);
	Declare_Range_Func_BOOL(FloatTicksOld);
	Declare_Range_Func_BOOL(GapDetermined);
	Declare_Range_Func_BOOL(DefExpandWhileGapDet);
	Declare_Range_Func_BOOL(RangeByInterval);
	Declare_Range_Func_BOOL(Logarithm);
	Declare_Range_Func_BOOL(RangeSet);
	// [FIX CM9] Plot-level forwarders for the UNGATED preference getter.
	inline	bool			IsXFloatTicksPref(){return m_X0(IsFloatTicksPref);}
	inline	bool			IsYFloatTicksPref(){return m_Y0(IsFloatTicksPref);}
	Declare_Range_Func_GENE(int, TickCount);
	Declare_Range_Func_GENE(int, MinorTickCount);
	Declare_Range_Func_GENE(double, TickMin);
	Declare_Range_Func_GENE(double, TickMax);
	Declare_Range_Func_GENE(double, Atom);
	Declare_Range_Func_GENE(double, AtomZero);
	Declare_Range_Func_GENE(int, SegsPrefer);
	Declare_Range_Func_GENE(double, TickGap);
	Declare_Range_Func_GENE(double, TicksInterval);

	Declare_Range_Func_BOOL(EdgeRangeEnable);
	void				GetEdgeRange( double *xEdgeRange, double *yEdgeRange ){GetXEdgeRange(xEdgeRange); GetYEdgeRange(yEdgeRange);}
	void				GetXEdgeRange( double *range ){m_X1(GetEdgeRange, range);}
	void				GetYEdgeRange( double *range ){m_Y1(GetEdgeRange, range);}
	double*				GetXEdgeRange(){return m_X0(GetEdgeRange);}
	double*				GetYEdgeRange(){return m_Y0(GetEdgeRange);}

	void				SetXEdgeRange( double *range ){m_X1(SetEdgeRange, range);}
	void				SetXEdgeRange( double low, double high ){double range[2]={low, high};SetXEdgeRange(range);}
	void				SetYEdgeRange( double *range ){m_Y1(SetEdgeRange, range);}
	void				SetYEdgeRange( double low, double high ){double range[2]={low, high};SetYEdgeRange(range);}
	
	inline	void			SetXOptimalExtend(bool extend) { SetXOptimalLExtend(extend); SetXOptimalUExtend(extend); }
	inline	void			SetYOptimalExtend(bool extend) { SetYOptimalLExtend(extend); SetYOptimalUExtend(extend); }
	inline	void			SetOptimalExtend(bool extend) { SetXOptimalExtend(extend); SetYOptimalExtend(extend); }
	
	void				GetRange( double *xRange, double *yRange ){GetXRange(xRange); GetYRange(yRange);}
	void				GetXRange( double *range ){m_X1(GetRange, range);}
	void				GetYRange( double *range ){m_Y1(GetRange, range);}
	double*				GetXRange(){return m_X0(GetRange);}
	double*				GetYRange(){return m_Y0(GetRange);}
	double				GetXLowerRange(){return GetXRange()[0];}
	double				GetXUpperRange(){return GetXRange()[1];}
	double				GetYLowerRange(){return GetYRange()[0];}
	double				GetYUpperRange(){return GetYRange()[1];}
	
	virtual	void		GetDataRange1D( int whichDim, double *range )=0;
	void				GetDataRanges(  ){double xRange[2]; double yRange[2]; GetDataRanges(xRange, yRange); }
	void				GetDataRanges( double *xRange, double *yRange){GetDataRange1D(0, xRange); GetDataRange1D(1, yRange);}
	void				GetDataRanges( double *xRange, double *yRange, double *zRange){GetDataRange1D(0, xRange); GetDataRange1D(1, yRange); GetDataRange1D(2, zRange);}
	void				GetXDataRange( double *range ){GetDataRange1D(0, range);}
	void				GetYDataRange( double *range ){GetDataRange1D(1, range);}

	void				GetLastPlotRange(double *xRange, double *yRange){GetLastXPlotRange(xRange); GetLastYPlotRange(yRange);}
	void				GetLastXPlotRange(double *range){m_X1(GetLastPlotRange, range);}
	void				GetLastYPlotRange(double *range){m_Y1(GetLastPlotRange, range);}
	void				SetLastPlotRange(double *xRange, double *yRange){SetLastXPlotRange(xRange); SetLastYPlotRange(yRange);}
	void				SetLastXPlotRange(double *range){m_X1(SetLastPlotRange, range);}
	void				SetLastXPlotRange(double low, double high){double range[2]; range[0]=low; range[1]=high; SetLastXPlotRange(range);}
	void				SetLastYPlotRange(double *range){m_Y1(SetLastPlotRange, range);}
	void				SetLastYPlotRange(double low, double high){double range[2]; range[0]=low; range[1]=high; SetLastYPlotRange(range);}

	void				SetRange( double *xRange, double *yRange ){m_X2(SetRange, xRange[0], xRange[1]); m_Y2(SetRange, yRange[0], yRange[1]);}
	void				SetRange( double xl, double xu, double yl, double yu ){m_X2(SetRange, xl, xu); m_Y2(SetRange, yl, yu);}

	virtual	void		SetXRange( double *range ){m_X1(SetRange, range);}
	void				SetXRange( double low, double high, bool bRangeSet){m_X2(SetRange,low, high); m_X1(SetRangeSet, bRangeSet);}
	virtual	void		SetXRange( double low, double high ){SetXRange(low, high, true);}
	void				SetXRange( double low, double high, int nTicks, int nMinorTicks, double fTickMin, double fTickMax){GetClsRange(0)->SetRange(low, high, nTicks, nMinorTicks, fTickMin, fTickMax, true);}
	virtual	void		SetYRange( double *range ){m_Y1(SetRange, range);}
	void				SetYRange( double low, double high, bool bRangeSet){m_Y2(SetRange, low, high); m_Y1(SetRangeSet, bRangeSet);}
	virtual	void		SetYRange( double low, double high ){SetYRange(low, high, true);}
	void				SetYRange( double low, double high, int nTicks, int nMinorTicks, double fTickMin, double fTickMax){GetClsRange(1)->SetRange(low, high, nTicks, nMinorTicks, fTickMin, fTickMax, true);}

	void				SetOptimalXRange( double low, double high ){m_X2(SetOptimalRange, low, high);}
	void				SetOptimalYRange( double low, double high ){m_Y2(SetOptimalRange, low, high);}

	inline	void			IsRangeSet( bool &xRangeSet, bool &yRangeSet ) { xRangeSet = m_X0(IsRangeSet); yRangeSet = m_Y0(IsRangeSet); }
	inline	void			SetRangeSet(bool xRangeSet, bool yRangeSet){ m_X1(SetRangeSet, xRangeSet); m_Y1(SetRangeSet, yRangeSet); }
	inline	void			ResetXRange(){SetXRangeSet(false);}
	inline	void			ResetYRange(){SetYRangeSet(false);}
	inline	void			ResetRanges(){SetXRangeSet(false); SetYRangeSet(false);}
	

	inline	void			ExpandXL(){int tick=GetXTickCount(); double range[2]; GetXRange(range); double len=MyRange(range); range[0]-=len/(tick+1); ++tick; SetXRange(range); SetXTickCount(tick);}
	inline	void			ExpandXH(){int tick=GetXTickCount(); double range[2]; GetXRange(range); double len=MyRange(range); range[1]+=len/(tick+1); ++tick; SetXRange(range); SetXTickCount(tick);}
	inline	void			ExpandXLH(){ExpandXL(); ExpandXH();}
	inline	void			ExpandYL(){int tick=GetYTickCount(); double range[2]; GetYRange(range); double len=MyRange(range); range[0]-=len/(tick+1); ++tick; SetYRange(range); SetYTickCount(tick);}
	inline	void			ExpandYH(){int tick=GetYTickCount(); double range[2]; GetYRange(range); double len=MyRange(range); range[1]+=len/(tick+1); ++tick; SetYRange(range); SetYTickCount(tick);}
	inline	void			ExpandYLH(){ExpandYL(); ExpandYH();}
	inline	void			ShrinkXL(){int tick=GetXTickCount(); if(tick==0)return; double range[2]; GetXRange(range); double len=MyRange(range); range[0]+=len/(tick+1); --tick; SetXRange(range); SetXTickCount(tick);}
	inline	void			ShrinkXH(){int tick=GetXTickCount(); if(tick==0)return; double range[2]; GetXRange(range); double len=MyRange(range); range[1]-=len/(tick+1); --tick; SetXRange(range); SetXTickCount(tick);}
	inline	void			ShrinkXLH(){ExpandXL(); ExpandXH();}
	inline	void			ShrinkYL(){int tick=GetYTickCount(); if(tick==0)return; double range[2]; GetYRange(range); double len=MyRange(range); range[0]+=len/(tick+1); --tick; SetYRange(range); SetYTickCount(tick);}
	inline	void			ShrinkYH(){int tick=GetYTickCount(); if(tick==0)return; double range[2]; GetYRange(range); double len=MyRange(range); range[1]-=len/(tick+1); --tick; SetYRange(range); SetYTickCount(tick);}
	inline	void			ShrinkYLH(){ExpandYL(); ExpandYH();}

	inline	void			MoveXL(){ExpandXL(); ShrinkXH();}
	inline	void			MoveXH(){ExpandXH(); ShrinkXL();}
	inline	void			MoveYL(){ExpandYL(); ShrinkYH();}
	inline	void			MoveYH(){ExpandYH(); ShrinkYL();}

	inline	time_t			GetXStartTime(){return m_X0(GetStartTime);}
	inline	void			SetXStartTime(time_t tmt){m_X1(SetStartTime, tmt);}
	inline	time_t			GetYStartTime(){return m_Y0(GetStartTime);}
	inline	void			SetYStartTime(time_t tmt){m_Y1(SetStartTime, tmt);}

	//virtual	double				GetMajorTickPosValue( bool bX, int whichTick ){return 0.0;};
	//virtual bool				GetMinorTickPosValue( bool bX, int whichMajor, double *fPos ){return 0.0;};
};

template<int nDims>
CRanges<nDims>::CRanges()
{
	this->m_vpRanges.resize(nDims);
	CRangeImpl *pRI;
	for(int i=0; i<nDims; ++i)
	{
		pRI = new CRangeImpl;
		this->m_vpRanges[i] = pRI;
	}
	SetDefaults();
}

template<int nDims>
CRanges<nDims>::~CRanges()
{
	while(this->m_vpRanges.size()>0)
	{
		if(this->m_vpRanges.back())delete this->m_vpRanges.back();
		this->m_vpRanges.pop_back();
	}
}

template<int nDims>
void	CRanges<nDims>::SetDefaults()
{
	this->m_bEqualXYRange = false;
}

template<int nDims>
void	CRanges<nDims>::CopySettings(const CRanges *src)
{
	DECLARE_MEMBER_SET(EqualXYRange, b);
	for(size_t i=0; i<nDims; ++i)
	{
		this->m_vpRanges[i]->CopySettings(src->GetClsRangeConst((int)i));
	}
}

template<int nDims>
void	CRanges<nDims>::CopyAll(const CRanges *src)
{
	CopySettings(src);
}

template<int nDims>
void	CRanges<nDims>::Serialize(CMyArchive &ar)
{
	if(ar.IsStoreing())
	{
		ar<<_TEXT("ForRanges");
	}
	else
	{
		tstring buf;
		ar>>buf;
	}
	DECLARE_SERIAL_MEMBER(EqualXYRange, b);
	for(size_t i=0; i<nDims; ++i)
	{
		this->m_vpRanges[i]->Serialize(ar);
	}
}

template<int nDims>
CRangeImpl*		CRanges<nDims>::GetClsRange(int nIndex)
{
	if(nIndex<0 || nIndex>(int)this->m_vpRanges.size())
		return 0;
	else
		return this->m_vpRanges[nIndex];
}

template<int nDims>
CRangeImpl*		CRanges<nDims>::GetClsRangeConst(int nIndex)const
{
	if(nIndex<0 || nIndex>(int)this->m_vpRanges.size())
		return 0;
	else
		return this->m_vpRanges[nIndex];
}

template<int nDims>
CRangeImpl*		CRanges<nDims>::GetXClsRange()
{
	return GetClsRange(0);
}

template<int nDims>
CRangeImpl*		CRanges<nDims>::GetYClsRange()
{
	return GetClsRange(1);
}

template<int nDims>
CRangeImpl*		CRanges<nDims>::GetZClsRange()
{
	return GetClsRange(2);
}

Declare_Namespace_End