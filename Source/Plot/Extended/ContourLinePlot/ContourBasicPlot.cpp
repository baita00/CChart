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

//#include "stdafx.h"

#pragma warning(disable:4786)

#include "../../Basic/PlotUtility.h"
#include "../../Basic/Global.h"
#include "../../Accessary/Numerical/Powell/Powell.h"
#include "ContourBasicPlot.h"
#include "ListContour.h"
#include <math.h>
#include <algorithm>

using namespace NsCChart;

Declare_Namespace_CChart

#ifndef _WIN64
	extern double FieldFcnStdCall(double, double, void *);
	extern double FieldFcnStdCallSimple(double, double, void *);
#endif
	extern double FieldFcnSimple(double, double, void *);

	void	ReleaseGlobalContour(CContourBasicPlot *contour);
	void	UpdateGlobalContour(CContourBasicPlot *dest, CContourBasicPlot *src);
Declare_Namespace_End

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

CContourBasicPlot::CContourBasicPlot()
{
	SetDefaults();

	m_hWndContour = 0;
	m_hThreadContour = 0;
	m_nAsyncEpoch = 0; //[FIX H8b]
	m_bMapRangeLog10 = false; //[FIX M17]
}

CContourBasicPlot::~CContourBasicPlot()
{
	//[FIX H8] worker threads dereference this: join them (and retired ones) before dying
	if(m_hThreadContour)
	{
		WaitForSingleObject(m_hThreadContour, INFINITE);
		CloseHandle(m_hThreadContour);
		m_hThreadContour = 0;
	}
	{
		std::vector<HANDLE>::iterator itRet;
		for(itRet=m_vRetiredThread.begin(); itRet!=m_vRetiredThread.end(); ++itRet)
		{
			WaitForSingleObject(*itRet, INFINITE);
			CloseHandle(*itRet);
		}
		m_vRetiredThread.clear();
	}

	ReleaseGlobalContour(this);
}

void	CContourBasicPlot::SetDefaults()
{
	m_bContourChanged = false;
	m_bSameRange = true;
	m_bContourXRangeSet = false;
	m_bContourYRangeSet = false;
	m_bInitContourAsync = true;

	m_fcnUserInitAction = 0;
	m_pParaUserInitAction = 0;
	m_fcnPreInitAction = 0;
	m_pParaPreInitAction = 0;
	m_fcnUserFinalAction = 0;
	m_pParaUserFinalAction = 0;
	m_fcnPostFinalAction = 0;
	m_pParaPostFinalAction = 0;

	m_bIsCreating = false;

	m_bMultiColor = false;

	m_nXSteps = m_nYSteps = 128;
}

void	CContourBasicPlot::CopySettings(const CContourBasicPlot *src)
{

	CListContour::CopySettings(src);
	CMapColor<CContourBasicPlot>::CopySettings(src);
	m_bMapRangeLog10 = src->m_bMapRangeLog10; //[FIX M17]
	CMapRange::CopySettings(src);
	CContourPointsInterpolate::CopySettings(src);

	DECLARE_MEMBER_SET(ContourChanged, b);
	DECLARE_MEMBER_SET(SameRange, b);
	DECLARE_MEMBER_SET(ContourXRangeSet, b);
	DECLARE_MEMBER_SET(ContourYRangeSet, b);
	DECLARE_MEMBER_SET(InitContourAsync, b);
	
	DECLARE_MEMBER_SET(UserInitAction, fcn);
	DECLARE_MEMBER_SET(PreInitAction, fcn);
	DECLARE_MEMBER_SET(UserFinalAction, fcn);
	DECLARE_MEMBER_SET(PostFinalAction, fcn);
	
	DECLARE_MEMBER_SET(IsCreating, b);

	UpdateGlobalContour(this, (CContourBasicPlot*)src);

	DECLARE_MEMBER_SET(XSteps, n);
	DECLARE_MEMBER_SET(YSteps, n);
}

void	CContourBasicPlot::CopyAll(const CContourBasicPlot *src)
{
	CopySettings(src);
}

void	CContourBasicPlot::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForContourBasicPlot);

	CListContour::Serialize(ar);
	CMapColor<CContourBasicPlot>::Serialize(ar);
	CMapRange::Serialize(ar);
	CContourPointsInterpolate::Serialize(ar);

	DECLARE_SERIAL_MEMBER(ContourChanged, b);
	DECLARE_SERIAL_MEMBER(SameRange, b);
	DECLARE_SERIAL_MEMBER(ContourXRangeSet, b);
	DECLARE_SERIAL_MEMBER(ContourYRangeSet, b);
	DECLARE_SERIAL_MEMBER(InitContourAsync, b);
	
// 	DECLARE_SERIAL_MEMBER(UserInitAction, fcn);
// 	DECLARE_SERIAL_MEMBER(PreInitAction, fcn);
// 	DECLARE_SERIAL_MEMBER(UserFinalAction, fcn);
// 	DECLARE_SERIAL_MEMBER(PostFinalAction, fcn);
	
	DECLARE_SERIAL_MEMBER(IsCreating, b);

	DECLARE_SERIAL_MEMBER(XSteps, n);
	DECLARE_SERIAL_MEMBER(YSteps, n);
}

void	CContourBasicPlot::SetFieldFcn(double (*_pFieldFcn)(double, double, void *), void *pPara)
{
	CListContour::SetFieldFcn(_pFieldFcn, pPara);
	m_bContourChanged = true;
}

//[FIX H8d] batch-fill the whole contour secondary grid through the per-plot CNNI (nnai array interpolator);
//node values stay bit-identical to the per-point path (same delaunay, same weight code, same z source)
bool	CContourBasicPlot::PrecomputeFieldGrid(double *pCache, int cols, int rows)
{
	if(GetFieldFcn() != GetContourHeight)return false; //only the arb-points bridge path
	if(m_nInterpolateMethod != kInterpNNI)return false; //trend/harmonic/IDW/Kriging have no array form
	if(IsGrided())return false; //grid mode evaluates via Map2D, no delaunay involved
	if(!pCache)return false;
	vector<CtrlPoint> *pvPoints = GetCtrlPoints(this);
	if(!pvPoints || (int)pvPoints->size() < 3)return false;	//[FIX H12] version-based sync (same-count edits must reach the interpolaters);
	//SyncCtrlPointsIfNeeded covers all five interpolaters, not just the NNI batch path
	if(!SyncCtrlPointsIfNeeded())return false;
	return m_cNNI.InterpolateGrid(m_pLimits[0], m_pLimits[2], m_dDx, m_dDy, cols, rows, pCache);
}

Declare_Namespace_CChart

//	CContourBasicPlot *CContourBasicPlot::m_pThis=0;

#ifndef _WIN64
////////////////////////////////////////////////////////////////////////
	// stdcall
	typedef struct stStdCallFuncStruct
	{
		double (_stdcall *__pFieldFcnStdCall) (double, double, void *);
		//CContourBasicPlot *pPlot;
		CContour *pPlot;
	}StdCallFuncStruct, *pStdCallFuncStruct;

	vector<StdCallFuncStruct> vStdCallFuncStruct;


	//double (_stdcall *__pFieldFcnStdCall) (double, double, void *);

	double	FieldFcnStdCall(double x, double y, void *pPara)
	{
		for(size_t i=0; i<vStdCallFuncStruct.size(); ++i)
		{
			if(CContourBasicPlot::m_pThisContour == vStdCallFuncStruct[i].pPlot)
			{
				return vStdCallFuncStruct[i].__pFieldFcnStdCall(x, y, pPara);
			}
		}
		return 0;
		//return __pFieldFcnStdCall(x, y, pPara);
	}

	void	CContourBasicPlot::SetFieldFcn(double (_stdcall *_pFieldFcn) (double, double, void *), void *pPara)
	{
		//__pFieldFcnStdCall = _pFieldFcn;
		size_t i = 0;
		for(i=0; i<vStdCallFuncStruct.size(); ++i)
		{
			if(this == vStdCallFuncStruct[i].pPlot)
			{
				vStdCallFuncStruct[i].__pFieldFcnStdCall = _pFieldFcn;
				break;
			}
		}
		if(i>=vStdCallFuncStruct.size())
		{
			StdCallFuncStruct cf;
			cf.__pFieldFcnStdCall = _pFieldFcn;
			cf.pPlot = this;
			vStdCallFuncStruct.push_back(cf);
		}


		CListContour::SetFieldFcn(&FieldFcnStdCall, pPara);
		m_bContourChanged = true;
	}
////////////////////////////////////////////////////////////////////////
	// stdcall simple
	typedef struct stStdCallSimpleFuncStruct
	{
		double (_stdcall *__pFieldFcnStdCallSimple) (double, double);
		CContour *pPlot;
	}StdCallSimpleFuncStruct, *pStdCallSimpleFuncStruct;
	
	vector<StdCallSimpleFuncStruct> vStdCallSimpleFuncStruct;
	
	
	//double (_stdcall *__pFieldFcnStdCall) (double, double, void *);
	
	double	FieldFcnStdCallSimple(double x, double y, void *pPara)
	{
		for(size_t i=0; i<vStdCallSimpleFuncStruct.size(); ++i)
		{
			if(CContourBasicPlot::m_pThisContour == vStdCallSimpleFuncStruct[i].pPlot)
			{
				return vStdCallSimpleFuncStruct[i].__pFieldFcnStdCallSimple(x, y);
			}
		}
		return 0;
		//return __pFieldFcnStdCall(x, y, pPara);
	}
	
	void	CContourBasicPlot::SetFieldFcn(double (_stdcall *_pFieldFcn) (double, double))
	{
		//__pFieldFcnStdCall = _pFieldFcn;
		size_t i = 0;
		for(i=0; i<vStdCallSimpleFuncStruct.size(); ++i)
		{
			if(this == vStdCallSimpleFuncStruct[i].pPlot)
			{
				vStdCallSimpleFuncStruct[i].__pFieldFcnStdCallSimple = _pFieldFcn;
				break;
			}
		}
		if(i>=vStdCallSimpleFuncStruct.size())
		{
			StdCallSimpleFuncStruct cf;
			cf.__pFieldFcnStdCallSimple = _pFieldFcn;
			cf.pPlot = this;
			vStdCallSimpleFuncStruct.push_back(cf);
		}
		
		
		CListContour::SetFieldFcn(&FieldFcnStdCallSimple, 0);
		m_bContourChanged = true;
	}
#endif
	
	void	CContourBasicPlot::SetThis()
	{
		CGlobal::MyLock();
		//m_pThis = this;
		m_pThisContour = this;
		CGlobal::MyUnlock();
	}

	void	CContourBasicPlot::InitThis()
	{
#ifndef _WIN64
		if(GetFieldFcn() == FieldFcnStdCall)CContourBasicPlot::SetThis();
		if(GetFieldFcn() == FieldFcnStdCallSimple)CContourBasicPlot::SetThis();
#endif
		if(GetFieldFcn() == FieldFcnSimple)CContourBasicPlot::SetThis();
		if(GetFieldFcn() == GetContourHeight)
		{
			CContourPoints::SetThis();
			PrepareComputing();
		}
		CContourBasicPlot::SetThis();
	}

	typedef struct stSimpleFuncStruct
	{
		double (*__pFieldFcnSimple) (double, double);
		//CContourBasicPlot *pPlot;
		CContour *pPlot;
	}SimpleFuncStruct, *pSimpleFuncStruct;
	
	vector<SimpleFuncStruct> vSimpleFuncStruct;

	double	FieldFcnSimple(double x, double y, void *pPara)
	{
		for(size_t i=0; i<vSimpleFuncStruct.size(); ++i)
		{
			if(CContourBasicPlot::m_pThisContour == vSimpleFuncStruct[i].pPlot)
			{
				return vSimpleFuncStruct[i].__pFieldFcnSimple(x, y);
			}
		}
		return 0;
		//return __pFieldFcnStdCall(x, y, pPara);
	}

	double	CContourBasicPlot::SafeCallFieldFcn(double x, double y, void *pPara)
	{
		CGlobal::MyLock();
		m_pThisContour = this;
		CGlobal::MyUnlock();

		return m_pFieldFcn(x, y, pPara);
	}
	
	void	CContourBasicPlot::SetFieldFcn(double (*_pFieldFcn) (double, double))
	{
		//__pFieldFcnStdCall = _pFieldFcn;
		size_t i = 0;
		for(i=0; i<vSimpleFuncStruct.size(); ++i)
		{
			if(this == vSimpleFuncStruct[i].pPlot)
			{
				vSimpleFuncStruct[i].__pFieldFcnSimple = _pFieldFcn;
				break;
			}
		}
		if(i>=vSimpleFuncStruct.size())
		{
			SimpleFuncStruct cf;
			cf.__pFieldFcnSimple = _pFieldFcn;
			cf.pPlot = this;
			vSimpleFuncStruct.push_back(cf);
		}
		
		
		CListContour::SetFieldFcn(&FieldFcnSimple, 0);
		m_bContourChanged = true;
	}

	void	ReleaseGlobalContour(CContourBasicPlot *contour)
	{
#ifndef _WIN64
		for(int i=(int)vStdCallFuncStruct.size()-1; i>=0; --i)
		{
			if(vStdCallFuncStruct[i].pPlot == contour)
			{
				vStdCallFuncStruct.erase(vStdCallFuncStruct.begin()+i);
			}
		}

		for(int i=(int)vStdCallSimpleFuncStruct.size()-1; i>=0; --i)
		{
			if(vStdCallSimpleFuncStruct[i].pPlot == contour)
			{
				vStdCallSimpleFuncStruct.erase(vStdCallSimpleFuncStruct.begin()+i);
			}
		}
#endif
		for(int i=(int)vSimpleFuncStruct.size()-1; i>=0; --i)
		{
			if(vSimpleFuncStruct[i].pPlot == contour)
			{
				vSimpleFuncStruct.erase(vSimpleFuncStruct.begin()+i);
			}
		}
	}

	void	UpdateGlobalContour(CContourBasicPlot *dest, CContourBasicPlot *src)
	{
#ifndef _WIN64
		for(int i=(int)vStdCallFuncStruct.size()-1; i>=0; --i)
		{
			if(vStdCallFuncStruct[i].pPlot == dest)
			{
				vStdCallFuncStruct.erase(vStdCallFuncStruct.begin()+i);
			}
		}
		for(int i=0; i<(int)vStdCallFuncStruct.size(); ++i)
		{
			if(vStdCallFuncStruct[i].pPlot == src)
			{
				StdCallFuncStruct SFS;
				SFS.pPlot = dest;
				SFS.__pFieldFcnStdCall = vStdCallFuncStruct[i].__pFieldFcnStdCall;
				vStdCallFuncStruct.push_back(SFS);
				break;
			}	
		}


		for(int i=(int)vStdCallSimpleFuncStruct.size()-1; i>=0; --i)
		{
			if(vStdCallSimpleFuncStruct[i].pPlot == dest)
			{
				vStdCallSimpleFuncStruct.erase(vStdCallSimpleFuncStruct.begin()+i);
			}
		}
		for(int i=0; i<(int)vStdCallSimpleFuncStruct.size(); ++i)
		{
			if(vStdCallSimpleFuncStruct[i].pPlot == src)
			{
				StdCallSimpleFuncStruct SFS;
				SFS.pPlot = dest;
				SFS.__pFieldFcnStdCallSimple = vStdCallSimpleFuncStruct[i].__pFieldFcnStdCallSimple;
				vStdCallSimpleFuncStruct.push_back(SFS);
				break;
			}	
		}
#endif
		for(int i=(int)vSimpleFuncStruct.size()-1; i>=0; --i)
		{
			if(vSimpleFuncStruct[i].pPlot == dest)
			{
				vSimpleFuncStruct.erase(vSimpleFuncStruct.begin()+i);
			}
		}
		for(int i=0; i<(int)vSimpleFuncStruct.size(); ++i)
		{
			if(vSimpleFuncStruct[i].pPlot == src)
			{
				SimpleFuncStruct SFS;
				SFS.pPlot = dest;
				SFS.__pFieldFcnSimple = vSimpleFuncStruct[i].__pFieldFcnSimple;
				vSimpleFuncStruct.push_back(SFS);
				break;
			}	
		}
	}

Declare_Namespace_End

double		(*CContourBasicPlot::GetFieldFcn( ))( double, double, void * )
{
	return CListContour::GetFieldFcn();
}

void	CContourBasicPlot::SetContourRange(double pRange[4])
{
	SetLimits(pRange);

	m_bContourChanged = true;

	m_bContourXRangeSet = true;
	m_bContourYRangeSet = true;
}

void	CContourBasicPlot::SetContourRange(double xRange[2], double yRange[2])
{
	double pLimits[4];
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
	memcpy_s(pLimits, 2*sizeof(double), xRange, 2*sizeof(double));
	memcpy_s(pLimits+2, 2*sizeof(double), yRange, 2*sizeof(double));
#else
	memcpy(pLimits, xRange, 2*sizeof(double));
	memcpy(pLimits+2, yRange, 2*sizeof(double));
#endif
	SetLimits(pLimits);

	m_bContourChanged = true;
	m_bContourXRangeSet = true;
	m_bContourYRangeSet = true;
}

void	CContourBasicPlot::SetContourRange(double xl, double xh, double yl, double yh)
{
	double pLimits[4] = {xl, xh, yl, yh};

	SetLimits(pLimits);

	m_bContourChanged = true;
	m_bContourXRangeSet = true;
	m_bContourYRangeSet = true;
}

void	CContourBasicPlot::GetContourRange(double pRange[4])
{
	GetLimits(pRange);
}

void	CContourBasicPlot::GetContourRange(double xRange[2], double yRange[2])
{
	double pLimits[4];
	GetLimits(pLimits);
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
	memcpy_s(xRange, 2*sizeof(double), pLimits, 2*sizeof(double));
	memcpy_s(yRange, 2*sizeof(double), pLimits+2, 2*sizeof(double));
#else
	memcpy(xRange, pLimits, 2*sizeof(double));
	memcpy(yRange, pLimits+2, 2*sizeof(double));
#endif
}

void	CContourBasicPlot::SetContourXRange(double low, double high)
{
	double pLimits[4];
	GetLimits(pLimits);
	pLimits[0] = low;
	pLimits[1] = high;
	SetLimits(pLimits);

	m_bContourChanged = true;
	m_bContourXRangeSet = true;
}

void	CContourBasicPlot::SetContourYRange(double low, double high)
{
	double pLimits[4];
	GetLimits(pLimits);
	pLimits[2] = low;
	pLimits[3] = high;
	SetLimits(pLimits);
	
	m_bContourChanged = true;
	m_bContourYRangeSet = true;
}

void	CContourBasicPlot::GetPtsRng(int which, double &lower, double &upper)
{
	if(which<0 || which>=3)return;

	if(!m_bGrided || !CheckGrids())
	{
		CContourPoints::SetThis();
		vector<CtrlPoint> *pvPoints = GetCtrlPoints(this);
		if(!pvPoints){lower = upper = 0.0;return;} //[FIX H11] fill outputs before early return
		
		if(pvPoints->size()==0)lower = upper = 0.0;
		else
		{
			lower = (*pvPoints)[0].c[which];
			upper = (*pvPoints)[0].c[which];
			
			for(int i=1; i<(int)pvPoints->size(); ++i)
			{
				if((*pvPoints)[i].c[which]<lower)lower=(*pvPoints)[i].c[which];
				if((*pvPoints)[i].c[which]>upper)upper=(*pvPoints)[i].c[which];
			}
		}
	}
	else
	{
		lower = upper = m_vHeights[0];
		for(int i=1;i<(int)m_vHeights.size(); ++i)
		{
			if(m_vHeights[i]<lower)lower=m_vHeights[i];
			if(m_vHeights[i]>upper)upper=m_vHeights[i];
		}
	}
}

void	CContourBasicPlot::GetFcnRng(int which, double &lower, double &upper)
{
	if(which<0 || which>=3)return;

	SetThis();

	if(which == 0)
	{
		lower = m_pLimits[0];
		upper = m_pLimits[1];
	}
	else if(which == 1)
	{
		lower = m_pLimits[2];
		upper = m_pLimits[3];
	}
	else
	{
		int iflag;
		double x[2],xlb[2],xub[2];
		xlb[0] = m_pLimits[0];
		xlb[1] = m_pLimits[2];
		//m_pFieldPara = this;
		m_pThisContour = this;
		xub[0] = m_pLimits[1];
		xub[1] = m_pLimits[3];
		//[FIX H7] init start point (BOBYQA needs in-bounds start) and check return value
		x[0] = (xlb[0]+xub[0])/2.0; x[1] = (xlb[1]+xub[1])/2.0;
		bool bOkMin = BoundedPowell(f4min,2,x,xlb,xub,1.0,1e-6,10000,iflag);
		double x2[2];
		x2[0] = (xlb[0]+xub[0])/2.0; x2[1] = (xlb[1]+xub[1])/2.0;
		bool bOkMax = BoundedPowell(f4max,2,x2,xlb,xub,1.0,1e-6,10000,iflag);
		if(bOkMin && bOkMax)
		{
			lower = SafeCallFieldFcn(x[0], x[1], m_pFieldPara);
			upper = SafeCallFieldFcn(x2[0], x2[1], m_pFieldPara);
		}
		else
		{
			lower = 0.0; upper = 0.0; // force FloatEqual -> grid-scan fallback below
		}

		if(FloatEqual(lower, upper))//Powell方法失败，采用网格搜索的方法计算
		{
			lower = fMaxVal;
			upper = -fMaxVal;

			double x, y, val;
			double xRange[2], yRange[2];
			GetContourRange(xRange, yRange);
			int nXs = m_nXSteps>0 ? m_nXSteps : 1; //[FIX M12] guard SetXSteps(0)
			int nYs = m_nYSteps>0 ? m_nYSteps : 1;
			for(int j=0; j<=nYs; ++j)
			{
				for(int i=0; i<=nXs; ++i)
				{
					x = xRange[0] + i*(xRange[1]-xRange[0])/nXs;
					y = yRange[0] + j*(yRange[1]-yRange[0])/nYs;
					val = SafeCallFieldFcn(x, y, m_pFieldPara);
					if(val<lower)lower=val;
					if(val>upper)upper=val;
				}
			}
		}
	}
}

void	CContourBasicPlot::InitContourRangeByPoints()
{
	double low, upp;
	if(!IsContourXRangeSet())
	{
		GetPtsRng(0, low, upp);
		SetContourXRange(low, upp);
		//SetXRangeSet(true);
	}
	if(!IsContourYRangeSet())
	{
		GetPtsRng(1, low, upp);
		SetContourYRange(low, upp);
		//SetYRangeSet(true);
	}
}

// bool	CContourBasicPlot::ReadPoints(const TCHAR *fname)
// {
// 	CContourPoints::SetThis();
// // 	vector<CtrlPoint> *pvPoints = GetCtrlPoints();
// // 	if(!pvPoints)return false;
// 
// // 	if(m_cNNI.ReadPoints(fname))
// // 	{
// // 		pvPoints->swap(*m_cNNI.GetTempCtrlPoints());
// // 		return true;
// // 	}
// 
// 	return CContourPoints::ReadPoints(fname);
// //	return false;
// }

void	CContourBasicPlot::CalcMapRange(double &minv, double &maxv, double &mino, double &maxo)
{
	// the find the range
	if(GetFieldFcn()==GetContourHeight)
	{
		GetPtsRng(2, minv, maxv);
	}
	else
	{
		GetFcnRng(2, minv, maxv);
	}
	mino = minv;
	maxo = maxv;

	double rng[2];
	OptimalMapRange(minv, maxv, rng, m_bExponential);
	minv = rng[0];
	maxv = rng[1];
}

void	CContourBasicPlot::CalcMapRange()
{
	CalcMapRange(m_pfMapRange[0], m_pfMapRange[1], m_pfMapRange[2], m_pfMapRange[3]);
	SetMapRangeSet(true);
}