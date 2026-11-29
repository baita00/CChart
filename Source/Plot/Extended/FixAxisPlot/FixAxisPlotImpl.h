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

#include "FixAxisPlot.h"
#include "../../Basic/MyArchive.h"
#include "../../Basic/XYPlotImpl.h"
#include "../../Basic/More/OscilloScopeImpl.h"
#include "../../Basic/More/TooltipImpl.h"

Declare_Namespace_CChart

typedef class CFixAxisProp : public CBaseProp
{
public:
	CFixAxisProp(){this->m_strPropName=_TEXT("FixAxisProp"); SetDefaults();}
	virtual ~CFixAxisProp(){}
	
	void	SetDefaults()
	{
		this->m_bFixAxisXRangeSet = false;
		this->m_bFixAxisYRangeSet = false;
		this->m_fRangeXL = -1.0;
		this->m_fRangeXH = 1.0;
		this->m_fRangeYL = -1.0;
		this->m_fRangeYH = 1.0;
	}
	void	CopySettings(const CFixAxisProp *src)
	{
		DECLARE_MEMBER_SET(FixAxisXRangeSet, b);
		DECLARE_MEMBER_SET(FixAxisYRangeSet, b);
		DECLARE_MEMBER_SET(RangeXL, f);
		DECLARE_MEMBER_SET(RangeXH, f);
		DECLARE_MEMBER_SET(RangeYL, f);
		DECLARE_MEMBER_SET(RangeYH, f);
	}
	void	CopyAll(const CFixAxisProp *src)
	{
		CopySettings(src);
	}
	void	Serialize(CMyArchive &ar)
	{
		DECLARE_SERIAL_HEADER(ForFixAxisProp);

		DECLARE_SERIAL_MEMBER(FixAxisXRangeSet, b);
		DECLARE_SERIAL_MEMBER(FixAxisYRangeSet, b);
		DECLARE_SERIAL_MEMBER(RangeXL, f);
		DECLARE_SERIAL_MEMBER(RangeXH, f);
		DECLARE_SERIAL_MEMBER(RangeYL, f);
		DECLARE_SERIAL_MEMBER(RangeYH, f);
	}
public:
	DECLARE_FIELD_BOOL_PUB(bool, FixAxisXRangeSet, b);
	DECLARE_FIELD_BOOL_PUB(bool, FixAxisYRangeSet, b);
	DECLARE_FIELD_GENE_PUB(double, RangeXL, f);
	DECLARE_FIELD_GENE_PUB(double, RangeXH, f);
	DECLARE_FIELD_GENE_PUB(double, RangeYL, f);
	DECLARE_FIELD_GENE_PUB(double, RangeYH, f);
}FixAxisProp, *pFixAxisProp;

class	CFixAxisPlotImpl :	public CFixAxisPlot,
							public CXYPlotImpl,
							public COscilloScopeImpl<CFixAxisPlotImpl>
{
public:
	CFixAxisPlotImpl();
	virtual ~CFixAxisPlotImpl();

	DECLARE_SETTING_FUNCS_FULL(CFixAxisPlotImpl);
	DECLARE_MYSERIAL(CFixAxisPlotImpl);
	DECLARE_CHILD_CREATING_NOREACT(CFixAxisPlotImpl);

public:
	virtual	void		FinalDraw( HDC hDC, const RECT &destRect );

public:
	TCHAR*				GetTypeName(){return _TEXT("FixAxisPlot");}
	virtual	void		GetPlotRange( double *xRange, double *yRange );
	void				GetPlotRange( double *xRange, double *yRange, int dataID);

	virtual	int			GetNearestPlotData( HDC hDC, POINT point );
	virtual	int			GetNeareastDataPoint( int dataID, HDC hDC, POINT point, double data[2]);

	CFixAxisProp		*GetAbsFixAxisProp(int which);

protected:
	virtual	void		DrawPlotDataEach( HDC hDC, const double **ppfRange );

public:
	virtual const	tstring		&GetAbsDataTitle( int which );
	virtual const	tstring		&GetAbsDataAppendix( int which );

	void				DataToLP( double *data, LPPOINT point, int nWhich );
	void				LPToData( LPPOINT point, double *data, int nWhich );

	virtual	void		DataToLP( double *data, LPPOINT point );
	virtual	void		LPToData( LPPOINT point, double *data );

private:
	void				InitAxes();

	void				GetMyCeil(double val, double &ceilVal);
	void				GetMyFloor(double val, double &floorVal);

	int		AddData( MyVData2D &vData );

	// for oscilloscope
public:
	void				SetCurrentCurve(int nIndex);

public:
	//virtual	tstring		GetDescriptionByMousePos(HDC hDC, POINT point);

	virtual	void				GetLastPlotRange(double xRange[2], double yRange[2]);
	virtual	void				GetLastXRange(double xRange[2]);
	virtual	void				GetLastYRange(double yRange[2]);
};

class	CFixAxisPlotImplI :	public CFixAxisPlotImpl,
							public CTooltipImpl<CFixAxisPlotImplI>,
							public CXYHandler<CFixAxisPlotImplI>,
							public CXYReactStatus<CFixAxisPlotImplI>,
							public CRangeManageImpl<CFixAxisPlotImplI>
{
public:
	CFixAxisPlotImplI();
	virtual ~CFixAxisPlotImplI();

	DECLARE_SETTING_FUNCS_FULL(CFixAxisPlotImplI);
	DECLARE_MYSERIAL(CFixAxisPlotImplI);
	DECLARE_CHILD_CREATING(CFixAxisPlotImplI);

public:
	tstring				GetDescriptionByMousePos(HDC hDC, POINT point);
	//bool				ShowDlgBySelection(HDC hDC);
};

Declare_Namespace_End
