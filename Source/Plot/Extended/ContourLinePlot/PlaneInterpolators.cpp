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

#include "PlaneInterpolators.h"
#include <algorithm>
#include <math.h>
#include <float.h> //[FIX H8d] DBL_MAX
#include "../../Accessary/Numerical/nn-c/delaunay.h" //[FIX H8d] delaunay struct access (npoints/points)
#include <string>

#include "../../Basic/MyString.h"
#include "../../Basic/PlotUtility.h"
#include "../../Basic/MyConst.h"
#include "../../Accessary/Numerical/matclpro/include/cmatrix"
#include "../../Accessary/Numerical/Krig/Interpolater.h"
#include "../../Accessary/Numerical/Krig/Kriging.h"

using namespace NsCChart;

///////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////

typedef techsoft::matrix<double> Matrix;

//[FIX P4] the five interpolaters and InterpolateMethod are now per-plot instance members of
//[FIX P4] CMyInterpolaters (a base of CContourPointsInterpolate): no more cross-plot static pollution

CTrendSurface::CTrendSurface()
{
	m_nOrder = 4;

	m_bAutoTPX0 = true;
	m_bAutoTPY0 = true;

	m_fTPX0 = 0.0;
	m_fTPY0 = 0.0;
	m_fTPNorm[0] = 0.0; m_fTPNorm[1] = 1.0; //[FIX P3] defaults: no shift, unit scale
	m_fTPNorm[2] = 0.0; m_fTPNorm[3] = 1.0; //[FIX P3]
}

CTrendSurface::~CTrendSurface()
{
}

void	CTrendSurface::Reset()
{
	CContourPoints::Reset();
	m_vCoeff.clear();
}

bool	CTrendSurface::IsReady()
{
	return m_vCoeff.size() == (m_nOrder+1)*(m_nOrder+2)/2;
}

bool	CTrendSurface::ComputeCoeff()
{
	vector<CtrlPoint> *pvPoints = GetTempCtrlPoints();
	if(!pvPoints)return false;

	if(m_nOrder<=0 || pvPoints->size()==0)return false;
	
	size_t nCols, nRows;
	nCols = (m_nOrder+1)*(m_nOrder+2)/2;
	nRows = pvPoints->size();
	if((int)nRows < (int)nCols)return false; //[FIX P3] underdetermined system: X^T X singular by construction

	double x0=0.0, y0=0.0;
	if(!m_bAutoTPX0)x0=m_fTPX0;
	if(!m_bAutoTPY0)y0=m_fTPY0;
	
	//[FIX P3] normalize coordinates to [-1,1] before fitting: raw coordinates make X^T X severely
	//[FIX P3] ill-conditioned (an order-4 term of x~1000 reaches 1e12; normal equations square the condition number)
	size_t i, j, k, n0;
	double xmin=fMaxVal, xmax=-fMaxVal, ymin=fMaxVal, ymax=-fMaxVal;
	for(i=0; i<nRows; ++i)
	{
		if((*pvPoints)[i].def.x-x0<xmin)xmin=(*pvPoints)[i].def.x-x0;
		if((*pvPoints)[i].def.x-x0>xmax)xmax=(*pvPoints)[i].def.x-x0;
		if((*pvPoints)[i].def.y-y0<ymin)ymin=(*pvPoints)[i].def.y-y0;
		if((*pvPoints)[i].def.y-y0>ymax)ymax=(*pvPoints)[i].def.y-y0;
	}
	m_fTPNorm[0] = 0.5*(xmin+xmax);
	m_fTPNorm[1] = 0.5*(xmax-xmin); if(m_fTPNorm[1]<=0.0)m_fTPNorm[1]=1.0;
	m_fTPNorm[2] = 0.5*(ymin+ymax);
	m_fTPNorm[3] = 0.5*(ymax-ymin); if(m_fTPNorm[3]<=0.0)m_fTPNorm[3]=1.0;
	
	Matrix X(nRows, nCols);
	for(i=0; i<nRows; ++i)
	{
		double u = ((*pvPoints)[i].def.x-x0-m_fTPNorm[0])/m_fTPNorm[1];
		double v = ((*pvPoints)[i].def.y-y0-m_fTPNorm[2])/m_fTPNorm[3];
		for(j=0; j<=m_nOrder; ++j)
		{
			n0 = j*(j+1)/2;
			for(k=0; k<=j; ++k)
			{
				X[i][n0+k] = pow(u, (int)(j-k))*pow(v, (int)k);
			}
		}
	}
	Matrix Z(nRows, 1);
	for(i=0; i<nRows; ++i)
	{
		Z[i][0] = (*pvPoints)[i].def.z;
	}
	
	Matrix mtA, mtB, mtC;
	
	Matrix trs = ~X;
	mtA = trs*X;
	mtC = trs*Z;
	if(!mtA.inv()){m_vCoeff.clear();return false;} //[FIX H4] singular matrix: inv() failed, matrix left half-eliminated
	mtB = mtA*mtC;

	m_vCoeff.resize(nCols);
	for(i=0; i<nCols; ++i)
	{
		m_vCoeff[i] = mtB[i][0];
	}
	return true;
}

double	CTrendSurface::GetValue(double x, double y)
{
	if(!IsReady())
	{
		ComputeCoeff();
		if(!IsReady())return MyNaN(); //[FIX P2]
	}

	double x0=0.0, y0=0.0;
	if(!m_bAutoTPX0)x0=m_fTPX0;
	if(!m_bAutoTPY0)y0=m_fTPY0;
	
	//[FIX P3] evaluate on the same normalized coordinates used for fitting (see ComputeCoeff)
	double u = (x-x0-m_fTPNorm[0])/m_fTPNorm[1];
	double v = (y-y0-m_fTPNorm[2])/m_fTPNorm[3];
	
	size_t j, k, n0;
	double sum = 0.0;
	for(j=0; j<=m_nOrder; ++j)
	{
		n0 = j*(j+1)/2;
		for(k=0; k<=j; ++k)
		{
			sum += m_vCoeff[n0+k]*pow(u, (int)(j-k))*pow(v, (int)k);
		}
	}
	return sum;
}

void	CTrendSurface::PrepareComputing()
{
	GetTempCtrlPoints()->clear();
}

///////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////

CHarmonicTrendSurface::CHarmonicTrendSurface()
{
	m_nXOrder = 2;
	m_nYOrder = 2;

	m_bAutoHarmonicXWidth = true;
	m_bAutoHarmonicYWidth = true;
	m_fHarmonicXWidth = 1.0;
	m_fHarmonicYWidth = 1.0;
	m_bAutoHarmonicX0 = true;
	m_bAutoHarmonicY0 = true;
	m_fHarmonicX0 = 0.0;
	m_fHarmonicY0 = 0.0;
}

CHarmonicTrendSurface::~CHarmonicTrendSurface()
{

}

void	CHarmonicTrendSurface::Reset()
{
	CContourPoints::Reset();
	m_vCoeff.clear();
}

bool	CHarmonicTrendSurface::IsReady()
{
	return m_vCoeff.size() == 4*(m_nXOrder+1)*(m_nYOrder+1)-(m_nXOrder+1)-(m_nYOrder+1)-(m_nXOrder+m_nYOrder+1);
}

bool	CHarmonicTrendSurface::ComputeCoeff()
{
	vector<CtrlPoint> *pvPoints = GetTempCtrlPoints();
	if(!pvPoints)return false;
	
	if(m_nXOrder+m_nYOrder<=0 || pvPoints->size()==0)return false;
	//cc, (nx+1)*(ny+1) 
	//cs, (nx+1)*ny
	//sc, nx*(ny+1)
	//ss, nx*ny
	
	size_t nCols, nRows;
	nCols = 4*(m_nXOrder+1)*(m_nYOrder+1)-(m_nXOrder+1)-(m_nYOrder+1)-(m_nXOrder+m_nYOrder+1);
	nRows = pvPoints->size();

	double Lx, Ly, x0, y0;
	GetTempCtrlPointsRange(m_fXRange, 0);
	GetTempCtrlPointsRange(m_fYRange, 1);
	ComputePara(Lx, Ly, x0, y0);

	
	Matrix X(nRows, nCols);
	size_t i, j, k, n0;
	double x, y;
	for(i=0; i<nRows; ++i)
	{
		n0 = 0;
		x = (*pvPoints)[i].def.x - x0;
		y = (*pvPoints)[i].def.y - y0;
		//首先计算cc,矩阵还是先排X再排Y
		for(k=0; k<=m_nYOrder; ++k)
		{
			for(j=0; j<=m_nXOrder; ++j)
			{
				X[i][n0] = cos(2.0*myPi*j*x/Lx)*cos(2.0*myPi*k*y/Ly);
				n0++;
			}
		}
		//计算cs
		for(k=1; k<=m_nYOrder; ++k)
		{
			for(j=0; j<=m_nXOrder; ++j)
			{
				X[i][n0] = cos(2.0*myPi*j*x/Lx)*sin(2.0*myPi*k*y/Ly);
				n0++;
			}
		}
		//计算sc
		for(k=0; k<=m_nYOrder; ++k)
		{
			for(j=1; j<=m_nXOrder; ++j)
			{
				X[i][n0] = sin(2.0*myPi*j*x/Lx)*cos(2.0*myPi*k*y/Ly);
				n0++;
			}
		}
		//计算ss
		for(k=1; k<=m_nYOrder; ++k)
		{
			for(j=1; j<=m_nXOrder; ++j)
			{
				X[i][n0] = sin(2.0*myPi*j*x/Lx)*sin(2.0*myPi*k*y/Ly);
				n0++;
			}
		}
#ifdef _DEBUG
		TCHAR str[32];
#	if defined(_MSC_VER) && (_MSC_VER>=1300)
		_stprintf_s(str, 32, _T("count=%d"), n0);
#	else
		_stprintf(str, _T("count=%d"), n0);
#	endif
		_TRACE(str);
#endif
	}
	Matrix Z(nRows, 1);
	for(i=0; i<nRows; ++i)
	{
		Z[i][0] = (*pvPoints)[i].def.z;
	}
	
	Matrix mtA, mtB, mtC;
	
	Matrix trs = ~X;
	mtA = trs*X;
	mtC = trs*Z;
	if(!mtA.inv()){m_vCoeff.clear();return false;} //[FIX H4] singular matrix: inv() failed, matrix left half-eliminated
	mtB = mtA*mtC;
	
	m_vCoeff.resize(nCols);
	for(i=0; i<nCols; ++i)
	{
		m_vCoeff[i] = mtB[i][0];
	}
	return true;
}

void	CHarmonicTrendSurface::ComputePara(double &lx, double &ly, double &xi, double &yi)
{
	if(m_bAutoHarmonicXWidth)
	{	
		//[FIX P3] expand the auto period 20% beyond the data range: with lx == range the two data
		//[FIX P3] edges map to identical basis phases (degenerate columns) and edge sin terms vanish
		lx=MyRange(m_fXRange)*1.2;
	}
	else
	{
		lx = m_fHarmonicXWidth;
	}
	if(lx<=0.0)lx=1.0; //[FIX P3] guard degenerate/zero period
	if(m_bAutoHarmonicYWidth)
	{
		
		//[FIX P3] expand the auto period 20% beyond the data range: with ly == range the two data
		//[FIX P3] edges map to identical basis phases (degenerate columns) and edge sin terms vanish
		ly=MyRange(m_fYRange)*1.2;
	}
	else
	{
		ly = m_fHarmonicYWidth;
	}
	if(ly<=0.0)ly=1.0; //[FIX P3] guard degenerate/zero period
	if(m_bAutoHarmonicX0)
	{
		xi = m_fXRange[0];
	}
	else
	{
		xi = m_fHarmonicX0;
	}
	if(m_bAutoHarmonicY0)
	{
		yi = m_fYRange[0];
	}
	else
	{
		yi = m_fHarmonicY0;
	}
}

double	CHarmonicTrendSurface::GetValue(double x, double y)
{
	if(!IsReady())
	{
		ComputeCoeff();
		if(!IsReady())return MyNaN(); //[FIX P2]
	}
	
	double Lx, Ly, x0, y0, xt, yt;

	ComputePara(Lx, Ly, x0, y0);

	xt = x-x0;
	yt = y-y0;

	size_t j, k, n0;
	double sum = 0.0;

	n0 = 0;
	// cc
	for(k=0; k<=m_nYOrder; ++k)
	{	
		for(j=0; j<=m_nXOrder; ++j)
		{
			sum += m_vCoeff[n0]*cos(2.0*myPi*j*xt/Lx)*cos(2.0*myPi*k*yt/Ly);
			n0++;
		}
	}
	// cs
	for(k=1; k<=m_nYOrder; ++k)
	{	
		for(j=0; j<=m_nXOrder; ++j)
		{
			sum += m_vCoeff[n0]*cos(2.0*myPi*j*xt/Lx)*sin(2.0*myPi*k*yt/Ly);
			n0++;
		}
	}
	// sc
	for(k=0; k<=m_nYOrder; ++k)
	{	
		for(j=1; j<=m_nXOrder; ++j)
		{
			sum += m_vCoeff[n0]*sin(2.0*myPi*j*xt/Lx)*cos(2.0*myPi*k*yt/Ly);
			n0++;
		}
	}
	// ss
	for(k=1; k<=m_nYOrder; ++k)
	{	
		for(j=1; j<=m_nXOrder; ++j)
		{
			sum += m_vCoeff[n0]*sin(2.0*myPi*j*xt/Lx)*sin(2.0*myPi*k*yt/Ly);
			n0++;
		}
	}
	return sum;
}

void	CHarmonicTrendSurface::PrepareComputing()
{
	GetTempCtrlPoints()->clear();
}

///////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////

CNNI::CNNI()
{
	m_Points = 0;
	m_Delaunay = 0;
	m_Nnpi = 0;
	m_Lpi = 0;
	m_Nnhpi = 0;
	m_Nnai = 0;
	m_NnaiGrid = 0; //[FIX H8d]
	m_nGridCols = m_nGridRows = m_nGridNpts = 0; //[FIX H8d]
	m_dGridX0 = m_dGridY0 = m_dGridDx = m_dGridDy = 0.0; //[FIX H8d]

	m_pZ = 0;

	m_nNNIMethod = kNniMethodNnpi;
}

CNNI::~CNNI()
{
	FreeBuf();
}
/*
bool	CNNI::ReadPoints(const TCHAR* fname)
{
	vector<CtrlPoint> *pvPoints = GetTempCtrlPoints();
	if(!pvPoints)return false;

	point *buf;
	int count;
	string filename;
#if defined(_UNICODE) || defined(UNICODE)
	filename = mywcs2mbs(fname);
#else
	filename = fname;
#endif
	points_read((char *)filename.c_str(), 3, &count, &buf);

	if(count<=0)return false;
	pvPoints->resize(count);
	for(int i=0; i<count; ++i)
	{
		(*pvPoints)[i].def.x = buf[i].x;
		(*pvPoints)[i].def.y = buf[i].y;
		(*pvPoints)[i].def.z = buf[i].z;
	}
	free(buf);
	return true;
}
*/
void	CNNI::FreeBuf()
{
	if(m_Points)
	{
		free(m_Points);
		m_Points = 0;
	}
	if(m_Delaunay)
	{
		delaunay_destroy(m_Delaunay);
		m_Delaunay = 0;
	}
	if(m_Nnpi)
	{
		nnpi_destroy(m_Nnpi);
		m_Nnpi = 0;
	}
	if(m_Lpi)
	{
		lpi_destroy(m_Lpi);
		m_Lpi = 0;
	}
	if(m_Nnhpi)
	{
		nnhpi_destroy(m_Nnhpi);
		m_Nnhpi = 0;
	}
	if(m_Nnai)
	{
		nnai_destroy(m_Nnai);
		m_Nnai = 0;
	}
	if(m_NnaiGrid) //[FIX H8d] cached grid interpolator holds a delaunay pointer: must die with it
	{
		nnai_destroy(m_NnaiGrid);
		m_NnaiGrid = 0;
	}
	if(m_pZ)
	{
		free(m_pZ);
		m_pZ = 0;
	}
}

bool	CNNI::InitBuf()
{
	vector<CtrlPoint> *pvPoints = GetTempCtrlPoints();
	if(!pvPoints)return false;

	if(pvPoints->size()==0)return false;

	FreeBuf();

	int i, count = (int)pvPoints->size();

	m_Points = (point *)malloc(count*sizeof(point));
	for(i=0; i<count; ++i)
	{
		m_Points[i].x = (*pvPoints)[i].def.x;
		m_Points[i].y = (*pvPoints)[i].def.y;
		m_Points[i].z = (*pvPoints)[i].def.z;
	}

	m_Delaunay = delaunay_build(count, m_Points, 0, NULL, 0, NULL);
	if(!m_Delaunay)
	{
		FreeBuf();
		return false;
	}
	
	m_Nnpi = nnpi_create(m_Delaunay);
	if(!m_Nnpi)
	{
		FreeBuf();
		return false;
	}

	m_Lpi = lpi_build(m_Delaunay);
	if(!m_Lpi)
	{
		FreeBuf();
		return false;
	}

	m_Nnhpi = nnhpi_create(m_Delaunay, count);
	if(!m_Nnhpi)
	{
		FreeBuf();
		return false;
	}

	m_pZ = (double *)malloc(count*sizeof(double));
	for(i=0; i<count; ++i)
	{
		m_pZ[i] = m_Points[i].z;
	}

	return true;
}

bool	CNNI::IsReady()
{
	return m_Delaunay != 0;
}

double CNNI::GetValue(double x, double y)
{
	if(!m_Delaunay)
	{
		if(!InitBuf())return MyNaN(); //[FIX P2]
		if(!m_Delaunay)return MyNaN(); //[FIX P2]
	}

	point mypt = {x, y, 0};

	switch(m_nNNIMethod)
	{
	case kNniMethodNnpi:
		if(!m_Nnpi)return MyNaN(); //[FIX P2]
		nnpi_interpolate_point(m_Nnpi, &mypt);
		return mypt.z;
	case kNniMethodLpi:
		if(!m_Lpi)return MyNaN(); //[FIX P2]
		lpi_interpolate_point(m_Lpi, &mypt);
		return mypt.z;
	case kNniMethodNnhpi:
		if(!m_Nnhpi)return MyNaN(); //[FIX P2]
		nnhpi_interpolate(m_Nnhpi, &mypt);
		return mypt.z;
	case kNniMethodNnai:
	default:
		//[FIX H8c] per-point nnai misuse removed. nnai is an ARRAY interpolator (weights
		//precomputed for a fixed output set), while the contour engine queries points
		//lazily/adaptively, so nnai cannot be prebuilt for this use. nnai_build(d,1,&x,&y)
		//internally does nnpi_create + nnpi_calculate_weights + nnpi_destroy (plus 4 heap
		//alloc/free) per query point - strictly worse than reusing the prebuilt nnpi below,
		//for identical math. Also nnai_build never initializes nn->wmin, so nnai_interpolate's
		//weight<wmin NaN test consumed heap garbage (undefined behaviour: nondeterministic
		//NaN holes). Enum value kept for API compatibility; behaviour now equals the nnpi
		//default-wmin (-DBL_MAX, all weights accepted) of the nnpi/nnhpi branches.
		if(!m_Nnpi)return MyNaN(); //[FIX P2]
		nnpi_interpolate_point(m_Nnpi, &mypt);
		return mypt.z;
	}
}

//[FIX H8d] one-shot regular-grid fill through the nn-c array interpolator (nnai)
bool	CNNI::InterpolateGrid(double x0, double y0, double dx, double dy, int cols, int rows, double *gz, double ox, double oy)
{
	if(!gz || cols < 2 || rows < 2 || !(dx > 0.0) || !(dy > 0.0))return false;
	if((double)cols * (double)rows > 1048576.0)return false; //nnai stores per-node weights: bound the memory
	if(m_nNNIMethod != kNniMethodNnpi && m_nNNIMethod != kNniMethodNnai)return false; //lpi/nnhpi have no array form
	if(!m_Delaunay)
	{
		if(!InitBuf())return false;
		if(!m_Delaunay)return false;
	}
	int npoints = m_Delaunay->npoints;
	if(npoints < 3)return false;

	//plot-layer callers are serialized by CGlobal::MyLock(); direct API users: keep single-threaded
	bool bRebuild = (!m_NnaiGrid || m_nGridCols != cols || m_nGridRows != rows
		|| m_dGridX0 != x0 || m_dGridY0 != y0 || m_dGridDx != dx || m_dGridDy != dy
		|| m_nGridNpts != npoints);
	if(bRebuild)
	{
		if(m_NnaiGrid)
		{
			nnai_destroy(m_NnaiGrid);
			m_NnaiGrid = 0;
		}
		int n = cols * rows;
		double *gx = (double*)malloc(n*sizeof(double));
		double *gy = (double*)malloc(n*sizeof(double));
		if(!gx || !gy)
		{
			free(gx);free(gy);
			return false;
		}
		for(int i=0; i<rows; ++i)
		{
			for(int j=0; j<cols; ++j)
			{
				gx[i*cols+j] = x0 + ((double)j+ox)*dx;
				gy[i*cols+j] = y0 + ((double)i+oy)*dy;
			}
		}
		m_NnaiGrid = nnai_build(m_Delaunay, n, gx, gy);
		free(gx);free(gy);
		if(!m_NnaiGrid)return false;
		//[FIX H8d] nnai_build leaves wmin uninitialized (UB); -DBL_MAX == nnpi default:
		//accept all weights, NaN outside the convex hull (nnai.c now matches this too)
		nnai_setwmin(m_NnaiGrid, -DBL_MAX);
		m_nGridCols = cols;m_nGridRows = rows;
		m_dGridX0 = x0;m_dGridY0 = y0;
		m_dGridDx = dx;m_dGridDy = dy;
		m_nGridNpts = npoints;
	}
	//zin from the delaunay points themselves: bit-consistent with the per-point nnpi path
	//regardless of temp-point staleness (z edits with unchanged count never rebuild the delaunay)
	double *zin = (double*)malloc(npoints*sizeof(double));
	if(!zin)return false;
	for(int i=0; i<npoints; ++i)zin[i] = m_Delaunay->points[i].z;
	nnai_interpolate(m_NnaiGrid, zin, gz);
	free(zin);
	return true;
}

void	CNNI::PrepareComputing()
{
	GetTempCtrlPoints()->clear();
	FreeBuf();
}

///////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////

CIDW::CIDW()
{
	m_fExpon = 2.0; //[FIX P5] default 4.0 contradicted the "0.5-3.0" doc; a lower exponent reduces bullseye spikes in contours
	m_bAutoIDWRadius = true;
	m_fIDWRadius = 1000.0;
	m_pIDW = 0;
	m_fLastExpon = 0.0;
	m_fLastRadius = 0.0;
}

CIDW::~CIDW()
{
	FreeBuf();
}

bool	CIDW::IsReady()
{
	vector<CtrlPoint> *pvPoints = GetTempCtrlPoints();
	if(!pvPoints)return false;

	return pvPoints->size()>0;
}

double	CIDW::GetValue(double x, double y)
{
	vector<CtrlPoint> *pvPoints = GetTempCtrlPoints();
	if(!pvPoints)return MyNaN(); //[FIX P2]
	
	size_t count = pvPoints->size();
	if(count<=0)return MyNaN(); //[FIX P2]
	if(count==1)return (*pvPoints)[0].def.z;

	if(m_vPtInput.size() != pvPoints->size())
	{
		FreeBuf();
		InitBuf();
	}

	//double radius = min(MyRange(m_pfXRng)/2.0, MyRange(m_pfYRng)/2.0);
	double radius;
	if(m_bAutoIDWRadius)
	{
		radius = __min(MyRange(m_pfXRng), MyRange(m_pfYRng));
	}
	else
	{
		radius = m_fIDWRadius;
	}

	//[FIX P1] build the interpolator once per parameter set and reuse it across all grid nodes
	if(!m_pIDW || m_fExpon != m_fLastExpon || radius != m_fLastRadius)
	{
		delete m_pIDW;
		m_pIDW = new InverseDist(radius, m_fExpon);
		m_fLastExpon = m_fExpon;
		m_fLastRadius = radius;
	}

	return m_pIDW->GetInterpolatedZ(x, y, &m_vPtInput.front(), &m_vPtInput.front() + m_vPtInput.size() /*[FIX H2] last is exclusive*/);
}

void	CIDW::PrepareComputing()
{
	GetTempCtrlPoints()->clear();
	FreeBuf(); //[FIX P1] drop cache together with data
}

bool	CIDW::InitBuf()
{
	if(m_vTempCtrlPoints.size()==0)return false;

	GetTempCtrlPointsRange(m_pfXRng, 0);
	GetTempCtrlPointsRange(m_pfYRng, 1);

	m_vPtInput.clear();
	Point3D p3d;

	for(size_t i=0; i<m_vTempCtrlPoints.size(); ++i)
	{
		//[FIX P5] explicit field copy: removes the memory-layout assumption of memcpy on CtrlPoint
		p3d.x = m_vTempCtrlPoints[i].def.x;
		p3d.y = m_vTempCtrlPoints[i].def.y;
		p3d.z = m_vTempCtrlPoints[i].def.z;
		m_vPtInput.push_back(p3d);
	}
	return true;
}

void	CIDW::FreeBuf()
{
	if(m_pIDW){delete m_pIDW;m_pIDW=0;}
	m_vPtInput.clear();
}

//[FIX P5-long] ---- variogram helpers for auto-fit --------------------------------
static double KrigGammaOf(int nModel, double h, double fNug, double fSill, double fRng, double fSlope)
{
	if(h <= 0)return 0;
	switch(nModel)
	{
	case kKrigVarSpherical:
		{
			if(fRng <= 0)return fNug + fSill;
			if(h >= fRng)return fNug + fSill;
			double r = h / fRng;
			return fNug + fSill * (1.5 * r - 0.5 * r * r * r);
		}
	case kKrigVarExponential:
		if(fRng <= 0)return fNug + fSill;
		return fNug + fSill * (1.0 - exp(-3.0 * h / fRng));
	case kKrigVarGaussian:
		if(fRng <= 0)return fNug + fSill;
		return fNug + fSill * (1.0 - exp(-3.0 * h * h / (fRng * fRng)));
	default://linear
		return fNug + fSlope * h;
	}
}

static double KrigFitSSE(int nModel, const vector<double> &vh, const vector<double> &vg, const vector<double> &vw,
						 double fNug, double fSill, double fRng, double fSlope)
{
	double sse = 0;
	for(size_t k=0; k<vh.size(); ++k)
	{
		double d = KrigGammaOf(nModel, vh[k], fNug, fSill, fRng, fSlope) - vg[k];
		sse += vw[k] * d * d;
	}
	return sse;
}

//[FIX P5-long] fit nugget/sill/range from the experimental variogram of the data points.
//[FIX P5-long] nModel==-1 auto-selects the best of spherical/exponential/gaussian/linear.
//[FIX P5-long] for linear, the fitted slope is returned via fSlope. Returns false on degenerate data.
static bool KrigFitVariogram(const vector<Point3D> &vPts, int &nModel, double &fNugget, double &fSill, double &fRange, double &fSlope)
{
	if(vPts.size() < 8)return false;
	//subsample large datasets to keep the pair loops bounded
	vector<Point3D> vS;
	if(vPts.size() > 800)
	{
		size_t nStride = vPts.size() / 800 + 1;
		for(size_t i=0; i<vPts.size(); i+=nStride)vS.push_back(vPts[i]);
	}
	else vS = vPts;
	size_t n = vS.size();
	double fMean = 0;
	for(size_t i=0; i<n; ++i)fMean += vS[i].z;
	fMean /= (double)n;
	double fVar = 0;
	for(size_t i=0; i<n; ++i){double d = vS[i].z - fMean; fVar += d * d;}
	fVar /= (n > 1 ? (double)(n - 1) : 1.0);
	if(fVar <= 0)return false;//constant field: stationary models degenerate
	//experimental variogram: bin all pairs by lag
	double dMax = 0;
	for(size_t i=0; i<n; ++i)for(size_t j=i+1; j<n; ++j)
	{
		double dx = vS[i].x - vS[j].x, dy = vS[i].y - vS[j].y;
		double d = sqrt(dx * dx + dy * dy);
		if(d > dMax)dMax = d;
	}
	if(dMax <= 0)return false;
	const int nLag = 15;
	double lagMax = dMax * 0.5;
	vector<double> vSumG(nLag, 0), vSumL(nLag, 0);
	vector<int> vCnt(nLag, 0);
	for(size_t i=0; i<n; ++i)for(size_t j=i+1; j<n; ++j)
	{
		double dx = vS[i].x - vS[j].x, dy = vS[i].y - vS[j].y;
		double d = sqrt(dx * dx + dy * dy);
		if(d > lagMax)continue;
		int k = (int)(d / lagMax * nLag);
		if(k >= nLag)k = nLag - 1;
		double dz = vS[i].z - vS[j].z;
		vSumG[k] += 0.5 * dz * dz;
		vSumL[k] += d;
		vCnt[k]++;
	}
	vector<double> vh, vg, vw;
	for(int k=0; k<nLag; ++k)
	{
		if(vCnt[k] < 3)continue;
		vh.push_back(vSumL[k] / vCnt[k]);
		vg.push_back(vSumG[k] / vCnt[k]);
		vw.push_back((double)vCnt[k]);//pair-count weights
	}
	if(vh.size() < 4)return false;
	{
		//[FIX P5-long] degenerate guard: no measurable spatial structure -> refuse to fit
		double vgMax = 0;
		for(size_t k=0; k<vh.size(); ++k)if(vg[k] > vgMax)vgMax = vg[k];
		if(vgMax <= 1e-9 * fVar + 1e-300)return false;
	}
	//initial guesses
	double sill0 = fVar;
	double nug0 = vg[0];
	if(nug0 < 0)nug0 = 0;
	if(nug0 > sill0 * 0.5)nug0 = sill0 * 0.5;
	double rng0 = lagMax * 0.5;
	for(size_t k=0; k<vh.size(); ++k)
	{
		if(vg[k] >= 0.95 * sill0){rng0 = vh[k]; break;}
	}
	if(rng0 <= 0)rng0 = lagMax * 0.5;

	if(nModel == 0 || nModel == -1)
	{
		//linear: weighted regression gamma = nug + slope*h
		double sh = 0, sg = 0, shh = 0, shg = 0, sw = 0;
		for(size_t k=0; k<vh.size(); ++k)
		{
			sh += vw[k] * vh[k]; sg += vw[k] * vg[k];
			shh += vw[k] * vh[k] * vh[k]; shg += vw[k] * vh[k] * vg[k];
			sw += vw[k];
		}
		double denom = shh - sh * sh / sw;
		if(denom <= 0)return false;
		double slope = (shg - sh * sg / sw) / denom;
		if(slope < 0)slope = 0;
		double nug = (sg - slope * sh) / sw;
		if(nug < 0)nug = 0;
		if(nModel == 0){fNugget = nug; fSill = 0; fRange = 0; fSlope = slope; return true;}
		//auto-select: linear as one candidate, stationary models via grid search
		double bestSSE = KrigFitSSE(0, vh, vg, vw, nug, 0, 0, slope);
		int bestModel = 0;
		double bestNug = nug, bestSill = 0, bestRng = 0, bestSlope = slope;
		for(int m=1; m<=3; ++m)
		{
			double bNug = 0, bSill = 0, bRng = 0, bSSE = -1;
			for(int in2=0; in2<6; ++in2)
			{
				double nug = sill0 * 0.1 * in2;
				for(int is2=0; is2<9; ++is2)
				{
					double sill = sill0 * (0.5 + 0.125 * is2);
					for(int ir=0; ir<12; ++ir)
					{
						double rng = rng0 * (0.15 + 0.15 * ir);
						double sse = KrigFitSSE(m, vh, vg, vw, nug, sill, rng, 0);
						if(bSSE < 0 || sse < bSSE){bSSE = sse; bNug = nug; bSill = sill; bRng = rng;}
					}
				}
			}
			if(bSSE >= 0 && bSSE < bestSSE)
			{bestSSE = bSSE; bestModel = m; bestNug = bNug; bestSill = bSill; bestRng = bRng; bestSlope = 0;}
		}
		nModel = bestModel;
		fNugget = bestNug;
		fRange = bestRng;
		if(nModel == 0){fSlope = bestSlope; fSill = 0;}
		else fSill = bestSill;
		return true;
	}
	//user-selected stationary model: grid search over (nugget, sill, range)
	double bNug = 0, bSill = 0, bRng = 0, bSSE = -1;
	for(int in2=0; in2<6; ++in2)
	{
		double nug = sill0 * 0.1 * in2;
		for(int is2=0; is2<9; ++is2)
		{
			double sill = sill0 * (0.5 + 0.125 * is2);
			for(int ir=0; ir<12; ++ir)
			{
				double rng = rng0 * (0.15 + 0.15 * ir);
				double sse = KrigFitSSE(nModel, vh, vg, vw, nug, sill, rng, 0);
				if(bSSE < 0 || sse < bSSE){bSSE = sse; bNug = nug; bSill = sill; bRng = rng;}
			}
		}
	}
	if(bSSE < 0)return false;
	fNugget = bNug; fSill = bSill; fRange = bRng;
	return true;
}

///////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////

CKriging::CKriging()
{
	m_fSemiVariance = 5.0;
	m_pKriging = 0;
	m_fLastSemiVariance = m_fSemiVariance;
	//[FIX P5-long] defaults preserve the historical behavior exactly: linear model, no auto-fit
	m_nVariogramModel = kKrigVarLinear;
	m_bAutoVariogram = false;
	m_fNugget = 0;
	m_fSill = 0;
	m_fRange = 0;
	m_nLastModel = kKrigVarLinear;
	m_bLastAuto = false;
	m_fLastNugget = 0;
	m_fLastSill = 0;
	m_fLastRange = 0;
}

CKriging::~CKriging()
{
	FreeBuf();
}

bool	CKriging::IsReady()
{
	vector<CtrlPoint> *pvPoints = GetTempCtrlPoints();
	if(!pvPoints)return false;
	
	return pvPoints->size()>0;
}

double	CKriging::GetValue(double x, double y)
{
	vector<CtrlPoint> *pvPoints = GetTempCtrlPoints();
	if(!pvPoints)return MyNaN(); //[FIX P2]
	
	size_t count = pvPoints->size();
	if(count<=0)return MyNaN(); //[FIX P2]
	if(count==1)return (*pvPoints)[0].def.z;
	
	if(m_vPtInput.size() != pvPoints->size())
	{
		FreeBuf();
		InitBuf();
	}
	//[FIX P1] precompute the Kriging LU decomposition ONCE per data/parameter change,
	//[FIX P1] instead of rebuilding an O(N^3) matrix factorization at every grid node
	//[FIX P5-long] rebuild also when any variogram parameter changes
	bool bParamChanged = (!m_pKriging || m_fSemiVariance != m_fLastSemiVariance
		|| m_nVariogramModel != m_nLastModel || m_bAutoVariogram != m_bLastAuto
		|| (!m_bAutoVariogram && (m_fNugget != m_fLastNugget || m_fSill != m_fLastSill || m_fRange != m_fLastRange)));
	if(bParamChanged)
	{
		if(m_vPtInput.empty())return MyNaN(); //[FIX P2]
		int nModel = m_nVariogramModel;
		double fNug = m_fNugget, fSill = m_fSill, fRng = m_fRange, fSlope = m_fSemiVariance;
		//[FIX P5-long] auto-fit on request; a manual stationary model with unset sill/range is fitted too
		if(m_bAutoVariogram || (nModel != kKrigVarLinear && (fSill <= 0 || fRng <= 0)))
		{
			if(KrigFitVariogram(m_vPtInput, nModel, fNug, fSill, fRng, fSlope))
			{
				if(nModel == kKrigVarLinear)m_fSemiVariance = fSlope;
				m_nVariogramModel = nModel;
				m_fNugget = fNug; m_fSill = fSill; m_fRange = fRng;
			}
			else { nModel = kKrigVarLinear; fNug = 0; fSill = 0; fRng = 0; }//degenerate data: plain linear fallback
		}
		delete m_pKriging;
		m_pKriging = new Kriging(&m_vPtInput.front(), &m_vPtInput.front() + m_vPtInput.size(), m_fSemiVariance, nModel, fNug, fSill, fRng);
		m_fLastSemiVariance = m_fSemiVariance;
		m_nLastModel = nModel; m_bLastAuto = m_bAutoVariogram;
		m_fLastNugget = m_fNugget; m_fLastSill = m_fSill; m_fLastRange = m_fRange;
	}

	return m_pKriging->GetInterpolatedZ(x, y, &m_vPtInput.front(), &m_vPtInput.front() + m_vPtInput.size() /*[FIX H2] last is exclusive*/);
}

void	CKriging::PrepareComputing()
{
	GetTempCtrlPoints()->clear();
	FreeBuf(); //[FIX P1] drop cache together with data
}

bool	CKriging::InitBuf()
{
	if(m_vTempCtrlPoints.size()==0)return false;
	
	m_vPtInput.clear();
	Point3D p3d;
	
	for(size_t i=0; i<m_vTempCtrlPoints.size(); ++i)
	{
		//[FIX P5] explicit field copy: removes the memory-layout assumption of memcpy on CtrlPoint
		p3d.x = m_vTempCtrlPoints[i].def.x;
		p3d.y = m_vTempCtrlPoints[i].def.y;
		p3d.z = m_vTempCtrlPoints[i].def.z;
		m_vPtInput.push_back(p3d);
	}
	return true;
}

void	CKriging::FreeBuf()
{
	if(m_pKriging){delete m_pKriging;m_pKriging=0;}
	m_vPtInput.clear();
}