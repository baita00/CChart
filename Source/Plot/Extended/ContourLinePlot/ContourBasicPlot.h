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

#include "../../Basic/CChartNameSpace.h"
#include "../../Basic/Plot.h"

#include "MapColor.h"
#include "MapRange.h"
#include "ListContour.h"
#include "ContourPointsInterpolate.h"

Declare_Namespace_CChart

typedef double	(FcnField)(double x, double y, void *);

class CContourBasicPlot :	public CListContour,
							public CMapColor<CContourBasicPlot>,
							public CMapRange,
							public CContourPointsInterpolate
{
public:
	CContourBasicPlot();
	virtual ~CContourBasicPlot();

	void	SetDefaults();

	DECLARE_SETTING_FUNCS(CContourBasicPlot);
	DECLARE_MYSERIAL(CContourBasicPlot);

protected:
	DECLARE_FIELD_BOOL_V(bool, ContourChanged, b);
	DECLARE_FIELD_BOOL_V(bool, SameRange, b);
	DECLARE_FIELD_BOOL_V(bool, ContourXRangeSet, b);
	DECLARE_FIELD_BOOL_V(bool, ContourYRangeSet, b);
	DECLARE_FIELD_BOOL_V(bool, InitContourAsync, b);

	Declare_Plot_Func(FcnUserAction, UserInitAction);
	Declare_Plot_Func(FcnUserAction, PreInitAction);
	Declare_Plot_Func(FcnUserAction, UserFinalAction);
	Declare_Plot_Func(FcnUserAction, PostFinalAction);

	bool			m_bIsCreating;
	bool			m_bMapRangeLog10; //[FIX M17] true when stored map range is already log10 domain (auto+exponential)

	DECLARE_FIELD_GENE(int, XSteps, n);
	DECLARE_FIELD_GENE(int, YSteps, n);
public:
	HWND	m_hWndContour;
	HANDLE	m_hThreadContour;
	std::vector<HANDLE>	m_vRetiredThread; //[FIX H8] retired async worker handles, joined in destructor
	LONG	m_nAsyncEpoch; //[FIX H8b] async generation counter: superseded jobs abort in their thread proc

//	static CContourBasicPlot *m_pThis;

public:
	inline	double	*GetMapRange(){return CMapRange::GetMapRange();}
	inline	void	GetMapRange(double *rng, int nCnt){CMapRange::GetMapRange(rng, nCnt);}
	inline	bool	IsAutoMapRange(){return CMapRange::IsAutoMapRange();}
	inline	void	SetAutoMapRange(bool bAuto){CMapRange::SetAutoMapRange(bAuto);}
	inline	bool	IsMapRangeSet(){return CMapRange::IsMapRangeSet();}
	inline	void	SetMapRangeSet(bool bSet){CMapRange::SetMapRangeSet(bSet);}
public:
	CListContour*	GetContour(){return this;	}

	virtual	void	SetFieldFcn(double (*_pFieldFcn) (double, double, void *), void *pPara);
	void	SetFieldFcn(double (*_pFieldFcn) (double, double));

	double			(*GetFieldFcn( ))( double, double, void * );
#ifndef _WIN64
	void			SetFieldFcn(double (_stdcall *_pFieldFcn) (double, double, void *), void *pPara);
	void			SetFieldFcn(double (_stdcall *_pFieldFcn) (double, double));
#endif
	void	SetThis();
	void	InitThis();
	double	SafeCallFieldFcn(double x, double y, void *pPara);

	inline	bool	IsCreating(){return this->m_bIsCreating;}
	inline	bool	IsMapRangeLog10(){return m_bMapRangeLog10;}

	void	SetContourRange(double pRange[4]);
	void	SetContourRange(double xRange[2], double yRange[2]);
	void	SetContourRange(double xl, double xh, double yl, double yh);
	void	GetContourRange(double pRange[4]);
	void	GetContourRange(double xRange[2], double yRange[2]);
	void	SetContourXRange(double low, double high);
	void	SetContourYRange(double low, double high);

	// the following is for points contour
	void	SetContourByArbPoints(){SetFieldFcn(GetContourHeight, (CContourPointsInterpolate *)this);} //[FIX P4] pass the owning plot instance so each plot evaluates with its own interpolaters
	virtual bool PrecomputeFieldGrid(double *pCache, int cols, int rows); //[FIX H8d] batch NNI grid fill via nnai

	void	GetPtsRng(int which, double &lower, double &upper);
	void	GetFcnRng(int which, double &lower, double &upper);
	void	InitContourRangeByPoints();

// 	bool	ReadPoints(const TCHAR *fname);

	void	CalcMapRange(double &minv, double &maxv, double &mino, double &max);
	void	CalcMapRange();
};

Declare_Namespace_End
