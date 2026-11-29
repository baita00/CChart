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
#include "ContourPoints.h"
#include "../../Basic/MyDeclares.h"
#include "../../Accessary/Numerical/nn-c/nn.h"
#include "../../Accessary/Numerical/Krig/InverseDist.h"
#include "../../Accessary/Numerical/Krig/Kriging.h"
#include <tchar.h>
#include <limits>

Declare_Namespace_CChart

//[FIX P2] interpolation failure must not masquerade as a legal z=0 field value
inline double MyNaN(){ return std::numeric_limits<double>::quiet_NaN(); }

class CInterpBase
{
public:
	CInterpBase(){};
	virtual ~CInterpBase(){}

public:
	virtual	bool	IsReady()=0;
	
	virtual	double	GetValue(double x, double y)=0;
		virtual	void	PrepareComputing()=0;
	//[FIX H12] drop every cached structure so the next GetValue rebuilds from the temp points
	virtual	void	InvalidateData(){}
};

class CTrendSurface : public CContourPoints, public CInterpBase
{
public:
	CTrendSurface();
	virtual ~CTrendSurface();
protected:
	DECLARE_FIELD_GENE(size_t, Order, n);
	
	DECLARE_FIELD_GENE_REFER(vector<double>, Coeff, v);
	DECLARE_FIELD_BOOL_V(bool, AutoTPX0, b);
	DECLARE_FIELD_BOOL_V(bool, AutoTPY0, b);
	DECLARE_FIELD_GENE(double, TPX0, f);
	DECLARE_FIELD_GENE(double, TPY0, f)

	double	m_fTPNorm[4]; //[FIX P3] design-matrix normalization (cx, sx, cy, sy); set in ComputeCoeff, used by GetValue
	
	bool	ComputeCoeff();
	
public:	
	void	Reset();
	
	bool	IsReady();
	
	double	GetValue(double x, double y);
	void	PrepareComputing();

	virtual	void	InvalidateData(){m_vCoeff.clear();} //[FIX H12] forces ComputeCoeff on next GetValue
};

class CHarmonicTrendSurface : public CContourPoints, public CInterpBase
{
public:
	CHarmonicTrendSurface();
	virtual ~CHarmonicTrendSurface();
protected:
	DECLARE_FIELD_GENE(size_t, XOrder, n);
	DECLARE_FIELD_GENE(size_t, YOrder, n);
	
	DECLARE_FIELD_GENE_REFER(vector<double>, Coeff, v);

	DECLARE_FIELD_BOOL_V(bool, AutoHarmonicXWidth, b);
	DECLARE_FIELD_BOOL_V(bool, AutoHarmonicYWidth, b);
	DECLARE_FIELD_GENE(double, HarmonicXWidth, f);
	DECLARE_FIELD_GENE(double, HarmonicYWidth, f);
	DECLARE_FIELD_BOOL_V(bool, AutoHarmonicX0, b);
	DECLARE_FIELD_BOOL_V(bool, AutoHarmonicY0, b);
	DECLARE_FIELD_GENE(double, HarmonicX0, f);
	DECLARE_FIELD_GENE(double, HarmonicY0, f);

	double m_fXRange[2], m_fYRange[2];
	
	bool	ComputeCoeff();
	void	ComputePara(double &lx, double &ly, double &xi, double &yi);
	
public:	
	void	Reset();
	
	bool	IsReady();
	
	double	GetValue(double x, double y);
		void	PrepareComputing();

	virtual	void	InvalidateData(){m_vCoeff.clear();} //[FIX H12]
};

class CNNI : public CContourPoints, public CInterpBase
{
public:
	CNNI();
	virtual ~CNNI();
protected:
	point	*m_Points;
	delaunay *m_Delaunay;
	nnpi *m_Nnpi;
	lpi *m_Lpi;
	nnhpi *m_Nnhpi;
	nnai *m_Nnai;
	double *m_pZ;

	//[FIX H8d] cached nnai array interpolator over the last query grid (see InterpolateGrid)
	nnai *m_NnaiGrid;
	int m_nGridCols, m_nGridRows;
	double m_dGridX0, m_dGridY0, m_dGridDx, m_dGridDy;
	int m_nGridNpts;

	void	FreeBuf();
	bool	InitBuf();

	DECLARE_FIELD_GENE(int, NNIMethod, n);

public:
//	bool	ReadPoints(const TCHAR* fname);

	bool	IsReady();

	double	GetValue(double x, double y);

	//[FIX H8d] batch-fill a regular query grid in one shot via nnai (array interpolator).
	//Weights are cached and reused while the delaunay triangulation and grid geometry stay
	//unchanged; z-only changes are re-applied in O(nodes*natural neighbours) by nnai_interpolate.
	//gz[i*cols+j] receives F(x0+(j+ox)*dx, y0+(i+oy)*dy). Returns false (caller falls back to
	//per-point GetValue) when not applicable, input is degenerate or nodes exceed the memory cap.
	bool	InterpolateGrid(double x0, double y0, double dx, double dy, int cols, int rows, double *gz, double ox=0.0, double oy=0.0);
	void	PrepareComputing();

	virtual	void	InvalidateData(){FreeBuf();} //[FIX H12] frees delaunay/nnpi/lpi/nnhpi and the nnai grid cache
};

class CIDW : public CContourPoints, public CInterpBase
{
public:
	CIDW();
	virtual ~CIDW();

	DECLARE_FIELD_GENE(double, Expon, f);//0.5-3.0
	DECLARE_FIELD_BOOL_V(bool, AutoIDWRadius, b);
	DECLARE_FIELD_GENE(double, IDWRadius, f);
	
public:
	bool	IsReady();
	
	double	GetValue(double x, double y);
	
	void	PrepareComputing();

protected:
	double  m_pfXRng[2], m_pfYRng[2];
	vector<Point3D> m_vPtInput;
	InverseDist *m_pIDW; //[FIX P1] cached interpolator, rebuilt only when data or parameters change
	double	m_fLastExpon, m_fLastRadius;
	void	FreeBuf();
	bool	InitBuf();

public:
	virtual	void	InvalidateData(){FreeBuf();} //[FIX H12] drops the cached InverseDist
};

class CKriging : public CContourPoints, public CInterpBase
{
public:
	CKriging();
	virtual ~CKriging();

	DECLARE_FIELD_GENE(double, SemiVariance, f);
	//[FIX P5-long] variogram model: 0=linear 1=spherical 2=exponential 3=gaussian -1=auto-select
	DECLARE_FIELD_GENE(int, VariogramModel, n);
	DECLARE_FIELD_BOOL_V(bool, AutoVariogram, b);
	DECLARE_FIELD_GENE(double, Nugget, f);
	DECLARE_FIELD_GENE(double, Sill, f);
	DECLARE_FIELD_GENE(double, Range, f);
		
public:
	bool	IsReady();
	
	double	GetValue(double x, double y);
	
	void	PrepareComputing();
	
protected:
	vector<Point3D> m_vPtInput;
	Kriging	*m_pKriging; //[FIX P1] cached interpolator with precomputed LU decomposition
	double	m_fLastSemiVariance;
	//[FIX P5-long] last-used parameter snapshot for cache invalidation
	int		m_nLastModel;
	bool	m_bLastAuto;
	double	m_fLastNugget, m_fLastSill, m_fLastRange;
		void	FreeBuf();
	bool	InitBuf();

public:
	virtual	void	InvalidateData(){FreeBuf();} //[FIX H12] drops the cached Kriging LU decomposition
};

class CMyInterpolaters
{
public:
	CMyInterpolaters(){m_nInterpolateMethod = kInterpNNI;} //[FIX P4] per-plot default (the old static was initialized to kInterpNNI)
	virtual ~CMyInterpolaters(){}

	void		CopySettings(const CMyInterpolaters *src)
	{
		DECLARE_MEMBER_SET(InterpolateMethod, n);
	}
	void		CopyAll(const CMyInterpolaters *src)
	{
		CopySettings(src);
	}
	void		Serialize(CMyArchive &ar)
	{
		DECLARE_SERIAL_HEADER(ForMyInterpolator);
		DECLARE_SERIAL_MEMBER(InterpolateMethod, n);
	}
public:
	//[FIX P4] per-plot interpolater instances (were process-wide statics shared by every plot)
	CTrendSurface	m_cTrendPlane;
	CHarmonicTrendSurface	m_cHarmonicTrendPlane;
	CNNI				m_cNNI;
	CIDW				m_cIDW;
	CKriging			m_cKriging;
	
	DECLARE_FIELD_GENE(int, InterpolateMethod, n); //[FIX P4] was a static member: per-plot instance now
	
public:
	void	PrepareComputing()
	{
		this->m_cNNI.PrepareComputing();
		this->m_cTrendPlane.PrepareComputing();
		this->m_cHarmonicTrendPlane.PrepareComputing();
		this->m_cIDW.PrepareComputing();		this->m_cKriging.PrepareComputing();
	}

	//[FIX H12] copy the current source points into every interpolater and drop all cached
	//structures (delaunay/nnpi, IDW tree, Kriging LU, trend coefficients); called by the
	//bridge when the registry data version changes (covers same-count edits)
	void	SyncCtrlPointsData(const vector<CtrlPoint> *pvPoints)
	{
		if(!pvPoints)return;
		(*m_cTrendPlane.GetTempCtrlPoints()) = *pvPoints;
		(*m_cHarmonicTrendPlane.GetTempCtrlPoints()) = *pvPoints;
		(*m_cNNI.GetTempCtrlPoints()) = *pvPoints;
		(*m_cIDW.GetTempCtrlPoints()) = *pvPoints;
		(*m_cKriging.GetTempCtrlPoints()) = *pvPoints;
		m_cTrendPlane.InvalidateData();
		m_cHarmonicTrendPlane.InvalidateData();
		m_cNNI.InvalidateData();
		m_cIDW.InvalidateData();
		m_cKriging.InvalidateData();
	}
	void	SetTPOrder(int nOrder){this->m_cTrendPlane.SetOrder(nOrder);}
	void	SetAutoTPX0(bool bAuto){this->m_cTrendPlane.SetAutoTPX0(bAuto);}
	void	SetAutoTPY0(bool bAuto){this->m_cTrendPlane.SetAutoTPY0(bAuto);}
	void	SetTPX0(double x0){this->m_cTrendPlane.SetAutoTPX0(false);this->m_cTrendPlane.SetTPX0(x0);}
	void	SetTPY0(double y0){this->m_cTrendPlane.SetAutoTPY0(false);this->m_cTrendPlane.SetTPY0(y0);}	//[FIX H1] was SetTPX0(y0): copy-paste bug wrote Y offset into X
	void	SetHTPXOrder(int nOrder){this->m_cHarmonicTrendPlane.SetXOrder(nOrder);}
	void	SetHTPYOrder(int nOrder){this->m_cHarmonicTrendPlane.SetYOrder(nOrder);}
	void	SetAutoHarmonicXWidth(bool bAuto){this->m_cHarmonicTrendPlane.SetAutoHarmonicXWidth(bAuto);}
	void	SetAutoHarmonicYWidth(bool bAuto){this->m_cHarmonicTrendPlane.SetAutoHarmonicYWidth(bAuto);}
	void	SetAutoHarmonicX0(bool bAuto){this->m_cHarmonicTrendPlane.SetAutoHarmonicX0(bAuto);}
	void	SetAutoHarmonicY0(bool bAuto){this->m_cHarmonicTrendPlane.SetAutoHarmonicY0(bAuto);}
	void	SetHarmonicXWidth(double width){this->m_cHarmonicTrendPlane.SetAutoHarmonicXWidth(false);this->m_cHarmonicTrendPlane.SetHarmonicXWidth(width);}
	void	SetHarmonicYWidth(double width){this->m_cHarmonicTrendPlane.SetAutoHarmonicYWidth(false);this->m_cHarmonicTrendPlane.SetHarmonicYWidth(width);}
	void	SetHarmonicX0(double x0){this->m_cHarmonicTrendPlane.SetAutoHarmonicX0(false);this->m_cHarmonicTrendPlane.SetHarmonicX0(x0);}
	void	SetHarmonicY0(double y0){this->m_cHarmonicTrendPlane.SetAutoHarmonicY0(false);this->m_cHarmonicTrendPlane.SetHarmonicY0(y0);}

	void	SetNNIMethod(int nMethod){this->m_cNNI.SetNNIMethod(nMethod);}
	void	SetIDWExponent(double fExp){this->m_cIDW.SetExpon(fExp);}
	void	SetAutoIDWRadius(bool bAuto){this->m_cIDW.SetAutoIDWRadius(bAuto);}
	void	SetIDWRadius(double radius){this->m_cIDW.SetAutoIDWRadius(false);this->m_cIDW.SetIDWRadius(radius);}
	void	SetKrigSemiVariance(double fSv){this->m_cKriging.SetSemiVariance(fSv);}
	//[FIX P5-long] variogram model / auto-fit / nugget-sill-range accessors
	void	SetKrigVariogramModel(int nModel){this->m_cKriging.SetVariogramModel(nModel);}
	int		GetKrigVariogramModel(){return this->m_cKriging.GetVariogramModel();}
	void	SetKrigAutoVariogram(bool bAuto){this->m_cKriging.SetAutoVariogram(bAuto);}
	bool	IsKrigAutoVariogram(){return this->m_cKriging.IsAutoVariogram();}
	void	SetKrigNugget(double fNug){this->m_cKriging.SetNugget(fNug);}
	double	GetKrigNugget(){return this->m_cKriging.GetNugget();}
	void	SetKrigSill(double fSill){this->m_cKriging.SetSill(fSill);}
	double	GetKrigSill(){return this->m_cKriging.GetSill();}
	void	SetKrigRange(double fRange){this->m_cKriging.SetRange(fRange);}
	double	GetKrigRange(){return this->m_cKriging.GetRange();}
};

Declare_Namespace_End;