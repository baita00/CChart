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
#pragma warning(disable:4786)
#include "XY3DPlot.h"
#include "../../Basic/XYPlotImpl.h"
#include "../../Basic/More/TooltipImpl.h"
#include "../../Basic/MyArchive.h"

Declare_Namespace_CChart

typedef class CXY3DProp : public CBaseProp
{
public:
	CXY3DProp(){this->m_strPropName=_TEXT("XY3DProp"); SetDefaults();}
	virtual ~CXY3DProp(){}
	void	SetDefaults(){this->m_vfZData.clear(); this->m_pfZDataRange[0]=0.0; this->m_pfZDataRange[1]=1.0;}

public:
	void		CopySettings(const CXY3DProp *src)
	{
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
		memcpy_s(this->m_pfZDataRange, 2*sizeof(double), src->m_pfZDataRange, 2*sizeof(double));
#else
		memcpy(this->m_pfZDataRange, src->m_pfZDataRange, 2*sizeof(double));
#endif
		this->m_vfZData = src->m_vfZData;
	}
	void		CopyAll(const CXY3DProp *src)
	{
		CopySettings(src);
	}

	void		Serialize(CMyArchive &ar)
	{
		DECLARE_SERIAL_HEADER(ForXY3DProp);

		DECLARE_SERIAL_MEMBER(ZDataRange[0], pf);
		DECLARE_SERIAL_MEMBER(ZDataRange[1], pf);
		int m_nCount = (int)this->m_vfZData.size();
		DECLARE_SERIAL_MEMBER(Count, n);
		if(m_nCount<=0)return;

		if(!ar.IsStoreing())
		{
			this->m_vfZData.resize(m_nCount);
		}
		for(int i=0; i<m_nCount; ++i)
		{
			DECLARE_SERIAL_MEMBER(ZData[i], vf);
		}
	}

public:
	double			m_pfZDataRange[2];

	vector<double>	m_vfZData;
}XY3DProp, *pXY3DProp;

class	CXY3DPlotImpl : public CXY3DPlot, public CXYPlotImpl
{
public:
	CXY3DPlotImpl();
	virtual ~CXY3DPlotImpl();

	DECLARE_SETTING_FUNCS_FULL(CXY3DPlotImpl);
	DECLARE_MYSERIAL(CXY3DPlotImpl);
	DECLARE_CHILD_CREATING_NOREACT(CXY3DPlotImpl);

	virtual	TCHAR*		GetTypeName(){return _TEXT("XY3DPlot");}

public:
	inline	void	SetShowXYMajorGrid( bool show){SetMajorGrids(show);}
	inline	void	SetShowXYMinorGrid( bool show){SetMinorGrids(show);}
	inline	void	SetShowYZMajorGrid( bool show){SetYZMajorHGrids(show);SetYZMajorVGrids(show);}
	inline	void	SetShowYZMinorGrid( bool show){SetYZMinorHGrids(show);SetYZMinorVGrids(show);}
	inline	void	SetShowZXMajorGrid( bool show){SetZXMajorHGrids(show);SetZXMajorVGrids(show);}
	inline	void	SetShowZXMinorGrid( bool show){SetZXMinorHGrids(show);SetZXMinorVGrids(show);}

public:
	int				AddCurve( double *pX, double *pY, double *pZ, int nLen );
	virtual	int		AddPoint( double x, double y, double z, int nWhich);

public:
	CAxisImpl			*m_pAxisZ;

	double			m_pfZRange[2];
	bool			m_bZRangeSet;
	int				m_nMajorTicksZ, m_nMinorTicksZ;

public:
	int					GetZTickCount();
	void				SetZTickCount(int count);
	int					GetZMinorTickCount();
	void				SetZMinorTickCount(int count);

protected:
	virtual	void	DrawFrame( HDC hDC );//, RECT plotRect );
	virtual	void	DrawGrids( HDC hDC );//, RECT plotRect );
	void			DrawZAxis( HDC hDC, const RECT &plotRect );

	void			DrawPlotDataEach( HDC hDC, const double **ppfRange );
	void			DrawFillArea(  int which, HDC hDC, const RECT &plotRect, const double **ppfRange );
	void			DrawAxes( HDC hDC , const RECT &clientRect, const RECT &plotRect );

	void			DrawZAxisLine( HDC hDC, const RECT &plotRect );
	void			DrawZAxisMajorTicks( HDC hDC, const RECT &plotRect );
	void			DrawZAxisMinorTicks( HDC hDC, const RECT &plotRect );
	void			DrawZAxisTickLabels( HDC hDC, const RECT &plotRect );

	void			DrawXYGrids( HDC hDC, const RECT &plotRect );
	void			DrawYZGrids( HDC hDC, const RECT &plotRect );
	void			DrawZXGrids( HDC hDC, const RECT &plotRect );

protected:
	void			GetZAxisDist(double &dx, double &dy);
	RECT			AdjustPlotSizeForZAxis( HDC hDC, const RECT &plotRect );
	virtual	RECT	GetPlotRect( HDC hDC, const RECT &clientRect );
	RECT			GetPlotRectL( HDC hDC, const RECT &clientRect );
	RECT			GetPlotRectL( const RECT &plotRect );
	RECT			GetPlotRectU( HDC hDC, const RECT &clientRect );
	RECT			GetPlotRectU( const RECT &plotRect );

protected:
	void			GetZDataRange( int dataID );
	void			GetZDataRanges();
	void			GetZDataRanges(double zRange[2]);

	void			GetPlotRange( double *xRange, double *yRange );//, double *zRange );
	void			GetPlotZRange( double *zRange );

public:
	void			GetZRange(double *zRange){GetPlotZRange(zRange);}
	void			SetZRange(double zl, double zu){this->m_pfZRange[0]=zl, this->m_pfZRange[1]=zu;}
	void			SetZRange(double *zRange)
	{
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
		memcpy_s(this->m_pfZRange, 2*sizeof(double), zRange, 2*sizeof(double));
#else
		memcpy(this->m_pfZRange, zRange, 2*sizeof(double));
#endif
	}
	void			SetZRangeSet(bool bSet){this->m_bZRangeSet = bSet;}

protected:
	void			Get2DData( int which, MyVData2D &vData, const RECT plotRectL, const double *xRange, const double *yRange, const double *zRange );
	void			Reset2DData( int which, MyVData2D &vData );

public:
	//virtual	void	DataToLP( double *data, LPPOINT point );
	//virtual	void	LPToData( LPPOINT point, double *data );

public:
	virtual	int		GetNearestPlotData( HDC hDC, POINT point );
	virtual	int		GetNeareastDataPoint( int dataID, HDC hDC, POINT point, double data[2]);

public:
	virtual	bool	WriteToFile( tstring pathName );
	virtual	bool	WriteToFile( int which, tstring pathName );
	virtual	bool	ReadFromFile( tstring pathName );
	virtual	bool	ReadFromFile( int which, tstring pathName );
};

//typedef CXY3DPlotImpl CXY3DPlotImplI;
/*
class	CXY3DPlotImplI : public CXY3DPlotImpl, public CXYHandler<CXY3DPlotImplI>
{

};
*/

class	CXY3DPlotImplI :	public CXY3DPlotImpl,
							public CTooltipImpl<CXY3DPlotImplI>,
							public CXYHandler<CXY3DPlotImplI>,
							public CXYReactStatus<CXY3DPlotImplI>,						
							public CRangeManageImpl<CXY3DPlotImplI>,
							public COscilloScopeImpl<CXY3DPlotImplI>
{
public:
	CXY3DPlotImplI();
	virtual ~CXY3DPlotImplI();

	DECLARE_SETTING_FUNCS_FULL(CXY3DPlotImplI);
	DECLARE_MYSERIAL(CXY3DPlotImplI);
	DECLARE_CHILD_CREATING(CXY3DPlotImplI);

public:
	void				FinalDraw( HDC hDC, const RECT &destRect );
};
Declare_Namespace_End