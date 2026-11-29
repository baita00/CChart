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

// Contour.cpp: implementation of the CContour class.
//
//////////////////////////////////////////////////////////////////////

//#include "stdafx.h"
#include "stdlib.h"
#include "math.h"
#include "Contour.h"
#include "../../Accessary/Numerical/Powell/Powell.h"
#include "../../Basic/PlotUtility.h"

 //[FIX Q5] omp.h removed together with the trivial parallel pragmas below

using namespace NsCChart;
namespace NsCChart{
extern double TestFunction(double x, double y, void *pPara);
}
thread_local CContour *CContour::m_pThisContour = 0;

void CContour::f4min(int *n, double x[2], double *y)
{
	if(m_pThisContour)*y = m_pThisContour->m_pFieldFcn(x[0], x[1], m_pThisContour->m_pFieldPara);
	else *y = 0.0;
}

void CContour::f4max(int *n, double x[2], double *y)
{
	if(m_pThisContour)*y = -m_pThisContour->m_pFieldFcn(x[0], x[1], m_pThisContour->m_pFieldPara);
	else *y = 0.0;
}

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CContour::CContour()
{
	//
	m_pThisContour = this;
	//
	m_iColFir = m_iRowFir = 32;
	m_iColSec = m_iRowSec = 256;
	m_dDx = m_dDy = 0;

	m_pLimits[0] = m_pLimits[2] = -5.;
	m_pLimits[1] = m_pLimits[3] = 5.;
	m_ppFnData = NULL;
	//[FIX C2] reset per-plane exact-crossing registries (Q1)
	m_vCrossPts.clear();
	m_vCrossPts.resize(m_vPlanes.size());
	m_bGridPrecomputed = false; //[FIX H8d]
	m_pGridCache = NULL; //[FIX H8d]

	// temporary stuff
	m_pFieldFcn = TestFunction;
	m_pFieldPara = 0;
}

CContour::~CContour()
{
	if(m_pGridCache) //[FIX H8d]
	{
		delete[] m_pGridCache;
		m_pGridCache = NULL;
	}
	CleanMemory();
}

void	CContour::CopySettings(const CContour *src)
{
	CContourPlanes<CContour>::CopySettings(src);
	CleanMemory(); //[FIX M1] grid dims are about to change: free old m_ppFnData first

#if	defined(_MSC_VER) && (_MSC_VER>=1300)
	memcpy_s(m_pLimits, 4*sizeof(double), src->m_pLimits, 4*sizeof(double));
#else
	memcpy(m_pLimits, src->m_pLimits, 4*sizeof(double));
#endif
	DECLARE_MEMBER_SET(ColFir, i);
	DECLARE_MEMBER_SET(RowFir, i);
	DECLARE_MEMBER_SET(ColSec, i);
	DECLARE_MEMBER_SET(RowSec, i);
	DECLARE_MEMBER_SET(FieldFcn, p); // pointer to F(x,y) function
	DECLARE_MEMBER_SET(FieldPara, p);
}

void	CContour::CopyAll(const CContour *src)
{
	CopySettings(src);
}

void	CContour::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForContour);

	CContourPlanes<CContour>::Serialize(ar);
	
	for(int i=0; i<4; ++i)
	{
		DECLARE_SERIAL_MEMBER(Limits[i], p);
	}
	DECLARE_SERIAL_MEMBER(ColFir, i);
	DECLARE_SERIAL_MEMBER(RowFir, i);
	DECLARE_SERIAL_MEMBER(ColSec, i);
	DECLARE_SERIAL_MEMBER(RowSec, i);
//	DECLARE_SERIAL_MEMBER(FieldFcn, p); // pointer to F(x,y) function
	DECLARE_SERIAL_MEMBER(FieldPara, p);
}

void CContour::InitMemory()
{
	CleanMemory();

	m_ppFnData = new CFnStr * [m_iColSec + 1];
 //[FIX Q5] OpenMP pragma removed: trivial pointer init/cleanup loops gain nothing from parallelization
	for (int i = 0; i < m_iColSec + 1; ++i)
	{
		m_ppFnData[i] = NULL;
	}
}

void CContour::CleanMemory()
{
	if (m_ppFnData)
	{
 //[FIX Q5] OpenMP pragma removed: trivial pointer init/cleanup loops gain nothing from parallelization
		for (int i = 0; i < m_iColSec + 1; ++i)
		{
			if (m_ppFnData[i])
			{
				delete[] (m_ppFnData[i]);
				m_ppFnData[i] = NULL;
			}
		}
		delete[] m_ppFnData;
		m_ppFnData = NULL;
	}
}

void CContour::Generate()
{
//	int i, j;
	int x3, x4, y3, y4, oldx3, xlow;
	const int cols = m_iColSec + 1;
	const int rows = m_iRowSec + 1;
	double xoff, yoff;

	// Initialize memroy if needed
	InitMemory();

	m_dDx = (m_pLimits[1] - m_pLimits[0]) / (double) (m_iColSec);
	xoff = m_pLimits[0];
	m_dDy = (m_pLimits[3] - m_pLimits[2]) / (double) (m_iRowSec);
	yoff = m_pLimits[2];

	//[FIX H8d] one-shot batch field precompute (NNI bridge): fill the whole secondary grid once;
	//Field() then serves cached values (survives column recycling, which only resets FnctData flags)
	m_bGridPrecomputed = false;
	if(m_pGridCache)
	{
		delete[] m_pGridCache;
		m_pGridCache = NULL;
	}
	if((double)(m_iColSec+1)*(double)(m_iRowSec+1) <= 1048576.0)
	{
		m_pGridCache = new double[(size_t)(m_iColSec+1)*(size_t)(m_iRowSec+1)];
		if(m_pGridCache)m_bGridPrecomputed = PrecomputeFieldGrid(m_pGridCache, m_iColSec+1, m_iRowSec+1);
	}

	xlow = 0;
	oldx3 = 0;
	//[FIX Q5] the primary-grid use was transposed w.r.t. the API names (inherited
	//from the Aramini 1980 / de Halleux C++ port): columns were subdivided by
	//m_iRowFir and rows by m_iColFir, so SetFirstGrid(iCol,iRow) actually controlled
	//the opposite axes. Now the member names, SetFirstGrid parameters and
	//GetColFir/GetRowFir all match the real grid geometry. Note: old serialized
	//files holding asymmetric ColFir/RowFir values change meaning; the symmetric
	//default (32x32) and every in-tree caller (2^n, 2^n) are unaffected.
	x3 = (cols - 1) / m_iColFir;
	x4 = (2 * (cols - 1)) / m_iColFir;
	for (int x = oldx3; x <= x4; x++)
	{
		/* allocate new columns needed
		*/
		if (x >= cols)
			break;
		if (m_ppFnData[x] == NULL)
			m_ppFnData[x] = new CFnStr[rows](); //[FIX Q2] value-initialize (m_dFnVal/edge lens were heap garbage until Field() runs)

		for (int y = 0; y < rows; y++)
			FnctData(x, y)->m_sTopLen = -1;
	}

	y4 = 0;
	for (int j = 0; j < m_iRowFir; ++j)
	{
		y3 = y4;
		y4 = ((j + 1) * (rows - 1)) / m_iRowFir;
		Cntr1(oldx3, x3, y3, y4);
	}

	for (int i = 1; i < m_iColFir; ++i)
	{
		y4 = 0;
		for (int j = 0; j < m_iRowFir; ++j)
		{
			y3 = y4;
			y4 = ((j + 1) * (rows - 1)) / m_iRowFir;
			Cntr1(x3, x4, y3, y4);
		}

		y4 = 0;
		for (int j = 0; j < m_iRowFir; ++j)
		{
			y3 = y4;
			y4 = ((j + 1) * (rows - 1)) / m_iRowFir;
			Pass2(oldx3, x3, y3, y4);
		}

		if (i < (m_iColFir - 1))
		{
			/* re-use columns no longer needed */
			oldx3 = x3;
			x3 = x4;
			x4 = ((i + 2) * (cols - 1)) / m_iColFir;
			for (int x = x3 + 1; x <= x4; x++)
			{
				if (xlow < oldx3)
				{
					if (m_ppFnData[x])
						delete[] m_ppFnData[x];
					m_ppFnData[x] = m_ppFnData[xlow];
					m_ppFnData[xlow++] = NULL;
				}
				else if (m_ppFnData[x] == NULL)
					m_ppFnData[x] = new CFnStr[rows](); //[FIX Q2] value-initialize (m_dFnVal/edge lens were heap garbage until Field() runs)

				for (int y = 0; y < rows; y++)
					FnctData(x, y)->m_sTopLen = -1;
			}
		}
	}

	y4 = 0;
	for (int j = 0; j < m_iRowFir; ++j)
	{
		y3 = y4;
		y4 = ((j + 1) * (rows - 1)) / m_iRowFir;
		Pass2(x3, x4, y3, y4);
	}
}

//[FIX C2] record the exact float crossing for a snapped node (Q1). The same
//physical edge is walked by both adjacent cells; entries with a different
//cell-edge span are kept (positions agree to within one chain step), and the
//direction matching in GetCrossPt resolves them. NaN crossings are dropped.
void CContour::RecordCross(int iPlane, int nNode, double x, double y, int nA, int nB)
{
	if (iPlane < 0 || iPlane >= (int) m_vCrossPts.size() || nNode < 0)
		return;
	if (!(x == x) || !(y == y))	/* NaN guard */
		return;
	std::vector<CCrossPt> &v = m_vCrossPts[iPlane][nNode];
	for (size_t k = 0; k < v.size(); ++k)
	{
		if (v[k].nA == nA && v[k].nB == nB)
			return;	/* same cell edge already recorded */
	}
	CCrossPt c;
	c.x = x; c.y = y; c.nA = nA; c.nB = nB;
	v.push_back(c);
}

//[FIX C2] refine a snapped strip vertex (Q1): pick the registered crossing whose
//edge direction is closest to perpendicular of the local strip direction
bool CContour::GetCrossPt(int iPlane, int nNode, double dDirX, double dDirY, double &x, double &y)
{
	if (iPlane < 0 || iPlane >= (int) m_vCrossPts.size() || nNode < 0)
		return false;
	std::map<int, std::vector<CCrossPt> >::iterator it = m_vCrossPts[iPlane].find(nNode);
	if (it == m_vCrossPts[iPlane].end() || it->second.empty())
		return false;
	const std::vector<CCrossPt> &v = it->second;
	const CCrossPt *pBest = &v[0];
	double dBest = -1.0;
	for (size_t k = 0; k < v.size(); ++k)
	{
		double dEX, dEY;	/* edge direction from its node span */
		if (v[k].nA % (m_iColSec + 1) == v[k].nB % (m_iColSec + 1))
		{
			dEX = 0.0; dEY = 1.0;	/* vertical edge */
		}
		else
		{
			dEX = 1.0; dEY = 0.0;	/* horizontal edge */
		}
		double dPerp = fabs(dEX * dDirY - dEY * dDirX);
		if (dPerp > dBest)
		{
			dBest = dPerp;
			pBest = &v[k];
		}
	}
	x = pBest->x;
	y = pBest->y;
	return true;
}

//[FIX C1] common cell-entry guard for Cntr1/Pass2 (was duplicated in both)
bool CContour::CellOK(int x1, int x2, int y1, int y2)
{
	if ((x1 == x2) || (y1 == y2))	/* if not a real cell, punt */
		return false;
	//[FIX Q2] defensive guard against unallocated/out-of-range columns
	if (!m_ppFnData || x1 < 0 || x1 > m_iColSec || x2 < 0 || x2 > m_iColSec ||
		y1 < 0 || y1 > m_iRowSec || y2 < 0 || y2 > m_iRowSec ||
		!m_ppFnData[x1] || !m_ppFnData[x2])
		return false;
	return true;
}

//[FIX C1] common midpoint-subdivision test for Cntr1/Pass2 (was duplicated in both).
//bLazyField=true: Cntr1 semantics (evaluate/cache the midpoint via Field());
//bLazyField=false: Pass2 semantics (read the cached value directly).
bool CContour::SubdivTest(int x1, int x2, int y1, int y2,
	double f11, double f12, double f21, double f22,
	int &x3, int &y3, bool bLazyField)
{
	double f33;
	int i, j;
	if ((x2 > x1 + 1) || (y2 > y1 + 1)) /* is cell divisible? */
	{
		x3 = (x1 + x2) / 2;
		y3 = (y1 + y2) / 2;
		f33 = bLazyField ? Field(x3, y3) : FnctData(x3, y3)->m_dFnVal;
		i = j = 0;
		if (f33 < f11)
			++i;
		else if (f33 > f11)
			++j;
		if (f33 < f12)
			++i;
		else if (f33 > f12)
			++j;
		if (f33 < f21)
			++i;
		else if (f33 > f21)
			++j;
		if (f33 < f22)
			++i;
		else if (f33 > f22)
			++j;
		if ((i > 2) || (j > 2)) /* should we divide cell? */
			return true;
	}
	return false;
}

void CContour::Cntr1(int x1, int x2, int y1, int y2)
{
	double f11, f12, f21, f22;
	int x3, y3;

	if (!CellOK(x1, x2, y1, y2))
		return;
	f11 = Field(x1, y1);
	f12 = Field(x1, y2);
	f21 = Field(x2, y1);
	f22 = Field(x2, y2);
	if (SubdivTest(x1, x2, y1, y2, f11, f12, f21, f22, x3, y3, true))
	{
		/* subdivide cell */
		Cntr1(x1, x3, y1, y3);
		Cntr1(x3, x2, y1, y3);
		Cntr1(x1, x3, y3, y2);
		Cntr1(x3, x2, y3, y2);
		return;
	}
	/* install cell in array */
	FnctData(x1, y2)->m_sBotLen = FnctData(x1, y1)->m_sTopLen = x2 - x1;
	FnctData(x2, y1)->m_sLeftLen = FnctData(x1, y1)->m_sRightLen = y2 - y1;
}

void CContour::Pass2(int x1, int x2, int y1, int y2)
{
	int left, right, top, bot, old, iNew, i, j, x3, y3;
	double yy0, yy1, xx0, xx1, xx3, yy3;
	double v, f11, f12, f21, f22, fold, fnew, f;
	double dDen; //[FIX Q5] saddle denominator
	double xoff = m_pLimits[0];
	double yoff = m_pLimits[2];

	if (!CellOK(x1, x2, y1, y2))
		return;
	f11 = FnctData(x1, y1)->m_dFnVal;
	f12 = FnctData(x1, y2)->m_dFnVal;
	f21 = FnctData(x2, y1)->m_dFnVal;
	f22 = FnctData(x2, y2)->m_dFnVal;
	if (SubdivTest(x1, x2, y1, y2, f11, f12, f21, f22, x3, y3, false))
	{
		/* subdivide cell */
		Pass2(x1, x3, y1, y3);
		Pass2(x3, x2, y1, y3);
		Pass2(x1, x3, y3, y2);
		Pass2(x3, x2, y3, y2);
		return;
	}

	for (i = 0; i < (int) m_vPlanes.size(); ++i)
	{
		v = m_vPlanes[i];
		j = 0;
		if (f21 > v)
			++j;
		if (f11 > v)
			j |= 2;
		if (f22 > v)
			j |= 4;
		if (f12 > v)
			j |= 010;
		if ((f11 > v) ^ (f12 > v))
		{
			if ((FnctData(x1, y1)->m_sLeftLen != 0) &&
				(FnctData(x1, y1)->m_sLeftLen < FnctData(x1, y1)->m_sRightLen))
			{
				old = y1;
				fold = f11;
				int nGuard = y2 - y1 + 2; //[FIX Q2] chain-walk step guard
				bool bWalkOK = true;
				while (1)
				{
					iNew = old + FnctData(x1, old)->m_sLeftLen;
					//[FIX Q2] bail out of a corrupted/stale chain; fall back to linear interpolation
					if (iNew <= old || iNew > y2 || iNew > m_iRowSec || --nGuard <= 0)
					{
						bWalkOK = false;
						break;
					}
					fnew = FnctData(x1, iNew)->m_dFnVal;
					if ((fnew > v) ^ (fold > v))
						break;
					old = iNew;
					fold = fnew;
				}
				if (bWalkOK)
					yy0 = ((old - y1) + (iNew - old) * (v - fold) / (fnew - fold)) /
						(y2 - y1);
				else
					yy0 = (v - f11) / (f12 - f11); //[FIX Q2] linear fallback for a broken chain
			}
			else
				yy0 = (v - f11) / (f12 - f11);

			//[FIX Q2] keep the crossing parameter inside the cell (NaN/garbage guard)
			if(!(yy0 >= 0.0 && yy0 <= 1.0))yy0 = 0.5;
			left = (int) (y1 + (y2 - y1) * yy0 + 0.5);
			//[FIX C2] record the exact crossing (Q1)
			RecordCross(i, left * (m_iColSec + 1) + x1,
				xoff + x1 * m_dDx,
				yoff + (y1 + (y2 - y1) * yy0) * m_dDy,
				y1 * (m_iColSec + 1) + x1, y2 * (m_iColSec + 1) + x1);
		}
		if ((f21 > v) ^ (f22 > v))
		{
			if ((FnctData(x2, y1)->m_sRightLen != 0) &&
				(FnctData(x2, y1)->m_sRightLen < FnctData(x2, y1)->m_sLeftLen))
			{
				old = y1;
				fold = f21;
				int nGuard = y2 - y1 + 2; //[FIX Q2] chain-walk step guard
				bool bWalkOK = true;
				while (1)
				{
					iNew = old + FnctData(x2, old)->m_sRightLen;
					//[FIX Q2] bail out of a corrupted/stale chain; fall back to linear interpolation
					if (iNew <= old || iNew > y2 || iNew > m_iRowSec || --nGuard <= 0)
					{
						bWalkOK = false;
						break;
					}
					fnew = FnctData(x2, iNew)->m_dFnVal;
					if ((fnew > v) ^ (fold > v))
						break;
					old = iNew;
					fold = fnew;
				}
				if (bWalkOK)
					yy1 = ((old - y1) + (iNew - old) * (v - fold) / (fnew - fold)) /
						(y2 - y1);
				else
					yy1 = (v - f21) / (f22 - f21); //[FIX Q2] linear fallback for a broken chain
			}
			else
				yy1 = (v - f21) / (f22 - f21);

			//[FIX Q2] keep the crossing parameter inside the cell (NaN/garbage guard)
			if(!(yy1 >= 0.0 && yy1 <= 1.0))yy1 = 0.5;
			right = (int) (y1 + (y2 - y1) * yy1 + 0.5);
			//[FIX C2] record the exact crossing (Q1)
			RecordCross(i, right * (m_iColSec + 1) + x2,
				xoff + x2 * m_dDx,
				yoff + (y1 + (y2 - y1) * yy1) * m_dDy,
				y1 * (m_iColSec + 1) + x2, y2 * (m_iColSec + 1) + x2);
		}
		if ((f21 > v) ^ (f11 > v))
		{
			if ((FnctData(x1, y1)->m_sBotLen != 0) &&
				(FnctData(x1, y1)->m_sBotLen < FnctData(x1, y1)->m_sTopLen))
			{
				old = x1;
				fold = f11;
				int nGuard = x2 - x1 + 2; //[FIX Q2] chain-walk step guard
				bool bWalkOK = true;
				while (1)
				{
					iNew = old + FnctData(old, y1)->m_sBotLen;
					//[FIX Q2] bail out of a corrupted/stale chain; fall back to linear interpolation
					if (iNew <= old || iNew > x2 || iNew > m_iColSec || --nGuard <= 0)
					{
						bWalkOK = false;
						break;
					}
					fnew = FnctData(iNew, y1)->m_dFnVal;
					if ((fnew > v) ^ (fold > v))
						break;
					old = iNew;
					fold = fnew;
				}
				if (bWalkOK)
					xx0 = ((old - x1) + (iNew - old) * (v - fold) / (fnew - fold)) /
						(x2 - x1);
				else
					xx0 = (v - f11) / (f21 - f11); //[FIX Q2] linear fallback for a broken chain
			}
			else
				xx0 = (v - f11) / (f21 - f11);

			//[FIX Q2] keep the crossing parameter inside the cell (NaN/garbage guard)
			if(!(xx0 >= 0.0 && xx0 <= 1.0))xx0 = 0.5;
			bot = (int) (x1 + (x2 - x1) * xx0 + 0.5);
			//[FIX C2] record the exact crossing (Q1)
			RecordCross(i, y1 * (m_iColSec + 1) + bot,
				xoff + (x1 + (x2 - x1) * xx0) * m_dDx,
				yoff + y1 * m_dDy,
				y1 * (m_iColSec + 1) + x1, y1 * (m_iColSec + 1) + x2);
		}
		if ((f22 > v) ^ (f12 > v))
		{
			if ((FnctData(x1, y2)->m_sTopLen != 0) &&
				(FnctData(x1, y2)->m_sTopLen < FnctData(x1, y2)->m_sBotLen))
			{
				old = x1;
				fold = f12;
				int nGuard = x2 - x1 + 2; //[FIX Q2] chain-walk step guard
				bool bWalkOK = true;
				while (1)
				{
					iNew = old + FnctData(old, y2)->m_sTopLen;
					//[FIX Q2] bail out of a corrupted/stale chain; fall back to linear interpolation
					if (iNew <= old || iNew > x2 || iNew > m_iColSec || --nGuard <= 0)
					{
						bWalkOK = false;
						break;
					}
					fnew = FnctData(iNew, y2)->m_dFnVal;
					if ((fnew > v) ^ (fold > v))
						break;
					old = iNew;
					fold = fnew;
				}
				if (bWalkOK)
					xx1 = ((old - x1) + (iNew - old) * (v - fold) / (fnew - fold)) /
						(x2 - x1);
				else
					xx1 = (v - f12) / (f22 - f12); //[FIX Q2] linear fallback for a broken chain
			}
			else
				xx1 = (v - f12) / (f22 - f12);

			//[FIX Q2] keep the crossing parameter inside the cell (NaN/garbage guard)
			if(!(xx1 >= 0.0 && xx1 <= 1.0))xx1 = 0.5;
			top = (int) (x1 + (x2 - x1) * xx1 + 0.5);
			//[FIX C2] record the exact crossing (Q1)
			RecordCross(i, y2 * (m_iColSec + 1) + top,
				xoff + (x1 + (x2 - x1) * xx1) * m_dDx,
				yoff + y2 * m_dDy,
				y2 * (m_iColSec + 1) + x1, y2 * (m_iColSec + 1) + x2);
		}

		switch (j)
		{
		case 7:
		case 010:
			ExportLine(i, x1, left, top, y2);
			break;
		case 5:
		case 012:
			ExportLine(i, bot, y1, top, y2);
			break;
		case 2:
		case 015:
			ExportLine(i, x1, left, bot, y1);
			break;
		case 4:
		case 013:
			ExportLine(i, top, y2, x2, right);
			break;
		case 3:
		case 014:
			ExportLine(i, x1, left, x2, right);
			break;
		case 1:
		case 016:
			ExportLine(i, bot, y1, x2, right);
			break;
		case 0:
		case 017:
			break;
		case 6:
		case 011:
			dDen = (1.0 - (xx1 - xx0) * (yy1 - yy0)); //[FIX Q5] guard the near-zero saddle denominator (was a bare division)
			if (fabs(dDen) < 1e-12)
				dDen = (dDen < 0.0) ? -1e-12 : 1e-12;
			yy3 = (xx0 * (yy1 - yy0) + yy0) /
				dDen;
			xx3 = yy3 * (xx1 - xx0) + xx0;
			xx3 = x1 + xx3 * (x2 - x1);
			yy3 = y1 + yy3 * (y2 - y1);
			xx3 = xoff + xx3 * m_dDx;
			yy3 = yoff + yy3 * m_dDy;
			f = (*m_pFieldFcn) (xx3, yy3, m_pFieldPara);
			//[FIX Q5] exact float equality (f == v) removed: dead code in practice; exact ties
			//now classify deterministically with the f22 comparison below
			if (((f > v) && (f22 > v)) || ((f < v) && (f22 < v)))
			{
				ExportLine(i, x1, left, top, y2);
				ExportLine(i, bot, y1, x2, right);
			}
			else
			{
				ExportLine(i, x1, left, bot, y1);
				ExportLine(i, top, y2, x2, right);
			}
		}
	}
}

double CContour::Field(int x, int y)	 /* evaluate funct if we must,	*/
{
	double x1, y1;

	//[FIX Q2] defensive guard: never dereference an unallocated column or an out-of-range node
	if (!m_ppFnData || x < 0 || x > m_iColSec || y < 0 || y > m_iRowSec || !m_ppFnData[x])
		return 0.0;

	if (FnctData(x, y)->m_sTopLen != -1)  /* is it already in the array */
		return(FnctData(x, y)->m_dFnVal);

	/* not in the array, create new array element */
	x1 = m_pLimits[0] + m_dDx * x;
	y1 = m_pLimits[2] + m_dDy * y;
	FnctData(x, y)->m_sTopLen = 0;
	FnctData(x, y)->m_sBotLen = 0;
	FnctData(x, y)->m_sRightLen = 0;
	FnctData(x, y)->m_sLeftLen = 0;
	//[FIX H8d] serve batch-precomputed grid values instead of per-point field calls
	double dVal;
	if(m_bGridPrecomputed && m_pGridCache && x >= 0 && x <= m_iColSec && y >= 0 && y <= m_iRowSec)
		dVal = m_pGridCache[(size_t)y * (m_iColSec + 1) + x];
	else
		dVal = (*m_pFieldFcn) (x1, y1, m_pFieldPara);
	return (FnctData(x, y)->m_dFnVal = dVal);
}

void CContour::SetFieldFcn(double (*_pFieldFcn) (double, double, void *), void *pPara)
{
	m_pFieldFcn = _pFieldFcn;
	if(pPara)m_pFieldPara = pPara;
	SetMapRangeSet(false);
}

void CContour::SetFieldPara(void *pPara)
{
	m_pFieldPara = pPara;
}

double		(*CContour::GetFieldFcn( ))( double, double, void * )
{
	return m_pFieldFcn;
}

void	*CContour::GetFieldPara()
{
	return m_pFieldPara;
}

void CContour::SetFirstGrid(int iCol, int iRow)
{
	m_iColFir = max(iCol, 2);
	m_iRowFir = max(iRow, 2);
}

void CContour::SetSecondaryGrid(int iCol, int iRow)
{
	// cleaning work matrices if allocated
	CleanMemory();

	//[FIX Q2] clamp the secondary grid: CFnStr edge lengths are short; a span >32767
	//overflows the boundary chain walk in Pass2
	const int nMaxSec = 32767;
	m_iColSec = max(iCol, 2);
	if(m_iColSec > nMaxSec)m_iColSec = nMaxSec;
	m_iRowSec = max(iRow, 2);
	if(m_iRowSec > nMaxSec)m_iRowSec = nMaxSec;
}

void CContour::SetLimits(double pLimits[])
{
	//ASSERT(pLimits[0] < pLimits[1]);
	//ASSERT(pLimits[2] < pLimits[3]);
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
	memcpy_s(m_pLimits, 4*sizeof(double), pLimits, 4*sizeof(double));
#else
	memcpy(m_pLimits, pLimits, 4*sizeof(double));
#endif
	SetMapRangeSet(false);
}

void CContour::GetLimits(double pLimits[])
{
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
	memcpy_s(pLimits, 4*sizeof(double), m_pLimits, 4*sizeof(double));
#else
	memcpy(pLimits, m_pLimits, 4*sizeof(double));
#endif
}

void	CContour::OptimalMapRange(double minv, double maxv, double *range, bool &bExp)
{
	// the find the range
	double inRange[2]={minv, maxv};
	int nTicks, nMinor;
	if(IsAutoMapRange())
	{
		GetOptimalRange(inRange, range, &nTicks, &nMinor, true, false, true, false, false, false);
		//		memcpy(m_pfMapRange, range, 2*sizeof(double));
	}
	else
	{
		range[0] = minv;
		range[1] = maxv;
	}
	
	bExp = m_bExponential;
	if(range[0] <= 0.0)bExp = false;
	
	if(bExp)
	{
		range[1] = log10(range[1]);
		range[0] = log10(range[0]);
	}
}