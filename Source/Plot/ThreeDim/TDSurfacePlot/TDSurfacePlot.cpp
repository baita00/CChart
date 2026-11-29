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

//#include "StdAfx.h"
#include <windows.h>
#include "TDSurfacePlot.h"
#include "../TDPlot/TDPlot.h"
#include "../../Basic/Global.h"

#if defined(_MSC_VER) && (_MSC_VER>=1400)
#	include <omp.h>
#endif

using namespace NsCChart;

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//

namespace NsCChart{
	extern double TestFunction(double x, double y, void *pPara);
	thread_local CTDSurfacePlot *CTDSurfacePlot::m_pThisTDSurface = 0;

	void	ReleaseGlobalTDSurface(CTDSurfacePlot *contour);
	void	UpdateGlobalCTDSurface(CTDSurfacePlot *dest, CTDSurfacePlot *src);
}

void CTDSurfacePlot::f4min(int *n, double x[2], double *y)
{
	*y = m_pThisTDSurface->m_fcnField(x[0], x[1], m_pThisTDSurface->m_pParaField);
}

void CTDSurfacePlot::f4max(int *n, double x[2], double *y)
{
	*y = -m_pThisTDSurface->m_fcnField(x[0], x[1], m_pThisTDSurface->m_pParaField);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
CTDSurfacePlot::CTDSurfacePlot()
{
	m_pThisTDSurface = this;
	SetDefaults();
}

CTDSurfacePlot::~CTDSurfacePlot()
{
}

void	CTDSurfacePlot::SetDefaults()
{
	m_pfColor1[0] = 0.0f;
	m_pfColor1[1] = 0.0f;
	m_pfColor1[2] = 1.0f;
	m_pfColor1[3] = 0.0f;
	m_pfColor2[0] = 1.0f;
	m_pfColor2[1] = 0.0f;
	m_pfColor2[2] = 0.0f;
	m_pfColor2[3] = 0.0f;

	m_fcnField = TestFunction;
	m_pParaField = 0;

	m_bMultiColor = false;
	m_vMultiColorPoint.clear();
	m_nXSteps = m_nYSteps = 125;

	m_bExponential = false;
	m_bLighting = true;

	m_bFill = true;

	m_bPlotChanged = true;

	m_bSurfaceShow = false;
	m_fCtrlPointsSize = 5.0f;
	m_bCtrlPointsShow = false;
	m_bCtrlPointsColorMono = false;
	memset(m_pfCtrlPointsMonoColor, 0, 4*sizeof(GLfloat));
	m_fSurfaceGridsLineWidth = 1.0f;
	m_bSurfaceGridsUShow = true;
	m_bSurfaceGridsVShow = true;
	m_bSurfaceGridsColorMono = false;
	memset(m_pfSurfaceGridsMonoColor, 0, 4*sizeof(GLfloat));
	m_bSurfaceGridsMapped = false;
}

void	CTDSurfacePlot::CopySettings(const CTDSurfacePlot *src)
{
	DECLARE_MEMBER_SET(Field, fcn);
	DECLARE_MEMBER_SET(ParaField, p);

#if	defined(_MSC_VER) && (_MSC_VER>=1300)
	memcpy_s(m_pfColor1, 4*sizeof(GLfloat), src->m_pfColor1, 4*sizeof(GLfloat));
	memcpy_s(m_pfColor2, 4*sizeof(GLfloat), src->m_pfColor2, 4*sizeof(GLfloat));
#else
	memcpy(m_pfColor1, src->m_pfColor1, 4*sizeof(GLfloat));
	memcpy(m_pfColor2, src->m_pfColor2, 4*sizeof(GLfloat));
#endif
	
	DECLARE_MEMBER_SET(MultiColor, b);
	DECLARE_MEMBER_SET(MultiColorPoint, v);

	DECLARE_MEMBER_SET(XSteps, n);
	DECLARE_MEMBER_SET(YSteps, n);
// 	DECLARE_MEMBER_SET(XMapSteps, n);
// 	DECLARE_MEMBER_SET(YMapSteps, n);
	
	DECLARE_MEMBER_SET(Exponential, b);
	DECLARE_MEMBER_SET(Lighting, b);
	DECLARE_MEMBER_SET(Fill, b);

	DECLARE_MEMBER_SET(PlotChanged, b);

	DECLARE_MEMBER_SET(SurfaceShow, b);
	DECLARE_MEMBER_SET(CtrlPointsSize, f);
	DECLARE_MEMBER_SET(CtrlPointsShow, b);
	DECLARE_MEMBER_SET(CtrlPointsColorMono, b);

#if	defined(_MSC_VER) && (_MSC_VER>=1300)
	memcpy_s(m_pfCtrlPointsMonoColor, 4*sizeof(GLfloat), src->m_pfCtrlPointsMonoColor, 4*sizeof(GLfloat));
	memcpy_s(m_pfSurfaceGridsMonoColor, 4*sizeof(GLfloat), src->m_pfSurfaceGridsMonoColor, 4*sizeof(GLfloat));
#else
	memcpy(m_pfCtrlPointsMonoColor, src->m_pfCtrlPointsMonoColor, 4*sizeof(GLfloat));
	memcpy(m_pfSurfaceGridsMonoColor, src->m_pfSurfaceGridsMonoColor, 4*sizeof(GLfloat));
#endif
	DECLARE_MEMBER_SET(SurfaceGridsLineWidth, f);
	DECLARE_MEMBER_SET(SurfaceGridsUShow, b);
	DECLARE_MEMBER_SET(SurfaceGridsVShow, b);
	DECLARE_MEMBER_SET(SurfaceGridsColorMono, b);
	
	DECLARE_MEMBER_SET(SurfaceGridsMapped, b);
}

void	CTDSurfacePlot::CopyAll(const CTDSurfacePlot *src)
{
	CopySettings(src);
}

void	CTDSurfacePlot::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForTDSurfacePlot);

//	DECLARE_SERIAL_MEMBER(Field, fcn);
	DECLARE_SERIAL_MEMBER(ParaField, p);

	for(int i=0; i<4; ++i)
	{
		DECLARE_SERIAL_MEMBER(Color1[i], pf);
		DECLARE_SERIAL_MEMBER(Color2[i], pf);
	}
	
	DECLARE_SERIAL_MEMBER(MultiColor, b);
	DECLARE_SERIAL_MEMBER(MultiColorPoint, v);
	
	DECLARE_SERIAL_MEMBER(XSteps, n);
	DECLARE_SERIAL_MEMBER(YSteps, n);
	
	DECLARE_SERIAL_MEMBER(Exponential, b);
	DECLARE_SERIAL_MEMBER(Lighting, b);
	DECLARE_SERIAL_MEMBER(Fill, b);

	DECLARE_SERIAL_MEMBER(PlotChanged, b);

	DECLARE_SERIAL_MEMBER(SurfaceShow, b);
	DECLARE_SERIAL_MEMBER(CtrlPointsSize, f);
	DECLARE_SERIAL_MEMBER(CtrlPointsShow, b);
	DECLARE_SERIAL_MEMBER(CtrlPointsColorMono, b);
	//memcpy(m_pfCtrlPointsColorMono, src->m_pfCtrlPointsColorMono, 4*sizeof(GLfloat));
	DECLARE_SERIAL_MEMBER(SurfaceGridsLineWidth, f);
	DECLARE_SERIAL_MEMBER(SurfaceGridsUShow, b);
	DECLARE_SERIAL_MEMBER(SurfaceGridsVShow, b);
	DECLARE_SERIAL_MEMBER(SurfaceGridsColorMono, b);
	//memcpy(m_pfSurfaceGridsColorMono, src->m_pfSurfaceGridsColorMono, 4*sizeof(GLfloat));
	for(int i=0; i<4; ++i)
	{
		DECLARE_SERIAL_MEMBER(CtrlPointsMonoColor[i], pf);
		DECLARE_SERIAL_MEMBER(SurfaceGridsMonoColor[i], pf);
	}
	DECLARE_SERIAL_MEMBER(SurfaceGridsMapped, b);
}

GLfloat	*CTDSurfacePlot::GetMapColor(double height, double *zRange)
{
	static	GLfloat cr[4];

	CGlobal::MyLock();
	int nCrCnt = GetMultiColorCount();

	GLfloat ht = GLfloat((height-zRange[0])/(zRange[1]-zRange[0]));

	if(!m_bMultiColor || nCrCnt<1)
	{
		for(int i=0; i<4; ++i)
		{
			cr[i] = (GLfloat)Ipl_1D_Lin(ht, 0.0, 1.0, m_pfColor1[i], m_pfColor2[i]);
		}
	}
	else
	{
		if(ht<0.0)
		{
			for(int i=0; i<4; ++i)
			{
				cr[i] = m_pfColor1[i];
			}
		}
		else if(ht<=m_vMultiColorPoint[0])
		{
			for(int i=0; i<4; ++i)
			{
				cr[i] = (GLfloat)Ipl_1D_Lin(ht, 0.0, m_vMultiColorPoint[0], m_pfColor1[i], m_vMultiColorPoint[1+i]);
			}
		}
		else if(ht>1.0)
		{
			for(int i=0; i<4; ++i)
			{
				cr[i] = m_pfColor2[i];
			}
		}
		else if(ht>=m_vMultiColorPoint[5*(nCrCnt-1)])
		{
			for(int i=0; i<4; ++i)
			{
				cr[i] = (GLfloat)Ipl_1D_Lin(ht, m_vMultiColorPoint[5*(nCrCnt-1)], 1.0, m_vMultiColorPoint[5*(nCrCnt-1)+1+i], m_pfColor2[i]);
			}
		}
		else
		{
			for(int j=0; j<nCrCnt; ++j)
			{
				if(ht>=m_vMultiColorPoint[5*j] && ht<m_vMultiColorPoint[5*(j+1)])
				{
					//cr = Ipl_Color(height, m_vMultiColorPoint[i].val, m_vMultiColorPoint[i+1].val, m_vMultiColorPoint[i].color, m_vMultiColorPoint[i+1].color);
					for(int i=0; i<4; ++i)
					{
						cr[i] = (GLfloat)Ipl_1D_Lin(ht, m_vMultiColorPoint[5*j], m_vMultiColorPoint[5*(j+1)], m_vMultiColorPoint[5*j+1+i], m_vMultiColorPoint[5*(j+1)+1+i]);
					}
					break;
				}
			}
		}
	}
	CGlobal::MyUnlock();
	return cr;
}

void	CTDSurfacePlot::SortMultiColorPoint()
{
	int nCrCnt = GetMultiColorCount();
	int i, j, k;

	//冒泡排序
	for(i=nCrCnt-2; i>=0; --i)
	{
		for(j=0; j<=i; ++j)
		{
			if(m_vMultiColorPoint[5*j]>m_vMultiColorPoint[5*(j+1)])
			{
				for(k=0; k<5; ++k)
				{
					swap(m_vMultiColorPoint[5*j+k], m_vMultiColorPoint[5*(j+1)+k]);
				}
			}
		}
	}
}

void	CTDSurfacePlot::CreateMesh(double *xRange, double *yRange, double *zRange, GLfloat *pfLen)
{
	double xScale, yScale, zScale;
	double x, y, z;
	xScale = pfLen[0]/(xRange[1] - xRange[0]);
	yScale = pfLen[1]/(yRange[1] - yRange[0]);
	zScale = pfLen[2]/(zRange[1] - zRange[0]);

	if(m_nXSteps<2)m_nXSteps = 2;
	if(m_nYSteps<2)m_nYSteps = 2;
	m_vSurfaceCtrlPoints.resize(m_nXSteps*m_nYSteps*3);
	m_vSurfaceCtrlColors.resize(m_nXSteps*m_nYSteps*4);

	vector<double> vTemp;
	vTemp.reserve(m_nYSteps*m_nXSteps);

#if defined(_MSC_VER) && (_MSC_VER>=1400) && defined(_OPENMP)
	int ncore = omp_get_num_procs();
	if(GetFieldFcn() == GetContourHeight)ncore = 1;//引用的库不支持openmp
	omp_set_num_threads(ncore);
#endif

#if defined(_MSC_VER) && (_MSC_VER>=1400) && defined(_OPENMP)
#	pragma omp parallel for
#endif
	for(int j=0; j<m_nYSteps; ++j)
	{
		for(int i=0; i<m_nXSteps; ++i)
		{
			x = xRange[0] + i*(xRange[1] - xRange[0])/(m_nXSteps-1);
			y = yRange[0] + j*(yRange[1] - yRange[0])/(m_nYSteps-1);
			z = m_fcnField(x, y, m_pParaField);
			/* [FIX G-15] removed racy push_back; vTemp is dead (only cleared) */
			
			m_vSurfaceCtrlPoints[3*(m_nXSteps*j+i)+0] = i*pfLen[0]/(m_nXSteps-1);
			m_vSurfaceCtrlPoints[3*(m_nXSteps*j+i)+1] = j*pfLen[1]/(m_nYSteps-1);
			m_vSurfaceCtrlPoints[3*(m_nXSteps*j+i)+2] = (GLfloat)(zScale*(z - zRange[0]));

			GLfloat *cr = GetMapColor(z, zRange);
			
			for(int k=0; k<4; ++k)
			{
				m_vSurfaceCtrlColors[4*(m_nXSteps*j+i)+k] = cr[k];
			}
		}
	}
	vTemp.clear();
// 	m_vSurfaceCtrlColors.resize(m_nXSteps*m_nYSteps*4);
// 	for(int j=0; j<m_nYSteps; ++j)
// 	{
// 		for(int i=0; i<m_nXSteps; ++i)
// 		{
// 			z = m_vSurfaceCtrlPoints[3*(m_nXSteps*j+i)+2];
// 			z = z/zScale + zRange[0];
// 			
// 			GLfloat *cr = GetMapColor(z, zRange);
// 			
// 			for(int k=0; k<4; ++k)
// 			{
// 				m_vSurfaceCtrlColors[4*(m_nXSteps*j+i)+k] = cr[k];
// 			}
// 		}
// 	}
}

typedef struct stSimpleTDFuncStruct
{
	double (*__pTDFieldFcnSimple) (double, double);
	CTDSurfacePlot *pPlot;
}SimpleTDFuncStruct, *pSimpleTDFuncStruct;

vector<SimpleTDFuncStruct> vSimpleTDFuncStruct;

double	TDFieldFcnSimple(double x, double y, void *pPara)
{
	for(size_t i=0; i<vSimpleTDFuncStruct.size(); ++i)
	{
		if(CTDSurfacePlot::m_pThisTDSurface == vSimpleTDFuncStruct[i].pPlot)
		{
			return vSimpleTDFuncStruct[i].__pTDFieldFcnSimple(x, y);
		}
	}
	return 0;
	//return __pFieldFcnStdCall(x, y, pPara);
}

void	CTDSurfacePlot::SetFieldFcn(double (*_pFieldFcn) (double, double))
{
	//__pFieldFcnStdCall = _pFieldFcn;
	size_t i = 0;
	for(i=0; i<vSimpleTDFuncStruct.size(); ++i)
	{
		if(this == vSimpleTDFuncStruct[i].pPlot)
		{
			vSimpleTDFuncStruct[i].__pTDFieldFcnSimple = _pFieldFcn;
			break;
		}
	}
	if(i>=vSimpleTDFuncStruct.size())
	{
		SimpleTDFuncStruct cf;
		cf.__pTDFieldFcnSimple = _pFieldFcn;
		cf.pPlot = this;
		vSimpleTDFuncStruct.push_back(cf);
	}
	
	
	SetFieldFcn(&TDFieldFcnSimple, 0);
//	m_bContourChanged = true;
}

#ifndef _WIN64
////////////////////////////////////////////////////////////////////////
	// stdcall
	typedef struct stStdCallTDFuncStruct
	{
		double (_stdcall *__pTDFieldFcnStdCall) (double, double, void *);
		CTDSurfacePlot *pPlot;
	}StdCallTDFuncStruct, *pStdCallTDFuncStruct;

	vector<StdCallTDFuncStruct> vStdCallTDFuncStruct;


	//double (_stdcall *__pFieldFcnStdCall) (double, double, void *);

	double	TDFieldFcnStdCall(double x, double y, void *pPara)
	{
		for(size_t i=0; i<vStdCallTDFuncStruct.size(); ++i)
		{
			if(CTDSurfacePlot::m_pThisTDSurface == vStdCallTDFuncStruct[i].pPlot)
			{
				return vStdCallTDFuncStruct[i].__pTDFieldFcnStdCall(x, y, pPara);
			}
		}
		return 0;
		//return __pFieldFcnStdCall(x, y, pPara);
	}

	void	CTDSurfacePlot::SetFieldFcn(double (_stdcall *_pFieldFcn) (double, double, void *), void *pPara)
	{
		//__pFieldFcnStdCall = _pFieldFcn;
		size_t i = 0;
		for(i=0; i<vStdCallTDFuncStruct.size(); ++i)
		{
			if(this == vStdCallTDFuncStruct[i].pPlot)
			{
				vStdCallTDFuncStruct[i].__pTDFieldFcnStdCall = _pFieldFcn;
				break;
			}
		}
		if(i>=vStdCallTDFuncStruct.size())
		{
			StdCallTDFuncStruct cf;
			cf.__pTDFieldFcnStdCall = _pFieldFcn;
			cf.pPlot = this;
			vStdCallTDFuncStruct.push_back(cf);
		}


		SetFieldFcn(&TDFieldFcnStdCall, pPara);
	}
////////////////////////////////////////////////////////////////////////
	// stdcall simple
	typedef struct stStdCallSimpleTDFuncStruct
	{
		double (_stdcall *__pTDFieldFcnStdCallSimple) (double, double);
		CTDSurfacePlot *pPlot;
	}StdCallSimpleTDFuncStruct, *pStdCallSimpleTDFuncStruct;
	
	vector<StdCallSimpleTDFuncStruct> vStdCallSimpleTDFuncStruct;
	
	
	//double (_stdcall *__pFieldFcnStdCall) (double, double, void *);
	
	double	TDFieldFcnStdCallSimple(double x, double y, void *pPara)
	{
		for(size_t i=0; i<vStdCallSimpleTDFuncStruct.size(); ++i)
		{
			if(CTDSurfacePlot::m_pThisTDSurface == vStdCallSimpleTDFuncStruct[i].pPlot)
			{
				return vStdCallSimpleTDFuncStruct[i].__pTDFieldFcnStdCallSimple(x, y);
			}
		}
		return 0;
		//return __pFieldFcnStdCall(x, y, pPara);
	}
	
	void	CTDSurfacePlot::SetFieldFcn(double (_stdcall *_pFieldFcn) (double, double))
	{
		//__pFieldFcnStdCall = _pFieldFcn;
		size_t i = 0;
		for(i=0; i<vStdCallSimpleTDFuncStruct.size(); ++i)
		{
			if(this == vStdCallSimpleTDFuncStruct[i].pPlot)
			{
				vStdCallSimpleTDFuncStruct[i].__pTDFieldFcnStdCallSimple = _pFieldFcn;
				break;
			}
		}
		if(i>=vStdCallSimpleTDFuncStruct.size())
		{
			StdCallSimpleTDFuncStruct cf;
			cf.__pTDFieldFcnStdCallSimple = _pFieldFcn;
			cf.pPlot = this;
			vStdCallSimpleTDFuncStruct.push_back(cf);
		}
		
		
		SetFieldFcn(&TDFieldFcnStdCallSimple, 0);
	}
#endif

void	CTDSurfacePlot::SetThis()
{
	CGlobal::MyLock();
	m_pThisTDSurface = this;
	CGlobal::MyUnlock();
}

void	CTDSurfacePlot::InitThis()
{
#ifndef _WIN64
	if(GetFieldFcn() == TDFieldFcnStdCall)CTDSurfacePlot::SetThis();
	if(GetFieldFcn() == TDFieldFcnStdCallSimple)CTDSurfacePlot::SetThis();
#endif
	if(GetFieldFcn() == TDFieldFcnSimple)CTDSurfacePlot::SetThis();
	// 	if(GetFieldFcn() == ContourHeight)
	// 	{
	// 		CTDSurfacePlot::SetThis();
	//		PrepareComputing();
	// 	}
}

Declare_Namespace_CChart

void	ReleaseGlobalTDSurface(CTDSurfacePlot *contour)
{
#ifndef _WIN64
	for(int i=(int)vStdCallTDFuncStruct.size()-1; i>=0; --i)
	{
		if(vStdCallTDFuncStruct[i].pPlot == contour)
		{
			vStdCallTDFuncStruct.erase(vStdCallTDFuncStruct.begin()+i);
		}
	}
	
	for(int i=(int)vStdCallSimpleTDFuncStruct.size()-1; i>=0; --i)
	{
		if(vStdCallSimpleTDFuncStruct[i].pPlot == contour)
		{
			vStdCallSimpleTDFuncStruct.erase(vStdCallSimpleTDFuncStruct.begin()+i);
		}
	}
#endif
	for(int i=(int)vSimpleTDFuncStruct.size()-1; i>=0; --i)
	{
		if(vSimpleTDFuncStruct[i].pPlot == contour)
		{
			vSimpleTDFuncStruct.erase(vSimpleTDFuncStruct.begin()+i);
		}
	}
}

void	UpdateGlobalTDSurface(CTDSurfacePlot *dest, CTDSurfacePlot *src)
{
#ifndef _WIN64
	for(int i=(int)vStdCallTDFuncStruct.size()-1; i>=0; --i)
	{
		if(vStdCallTDFuncStruct[i].pPlot == dest)
		{
			vStdCallTDFuncStruct.erase(vStdCallTDFuncStruct.begin()+i);
		}
	}
	for(int i=0; i<(int)vStdCallTDFuncStruct.size(); ++i)
	{
		if(vStdCallTDFuncStruct[i].pPlot == src)
		{
			StdCallTDFuncStruct SFS;
			SFS.pPlot = dest;
			SFS.__pTDFieldFcnStdCall = vStdCallTDFuncStruct[i].__pTDFieldFcnStdCall;
			vStdCallTDFuncStruct.push_back(SFS);
			break;
		}	
	}
	
	
	for(int i=(int)vStdCallSimpleTDFuncStruct.size()-1; i>=0; --i)
	{
		if(vStdCallSimpleTDFuncStruct[i].pPlot == dest)
		{
			vStdCallSimpleTDFuncStruct.erase(vStdCallSimpleTDFuncStruct.begin()+i);
		}
	}
	for(int i=0; i<(int)vStdCallSimpleTDFuncStruct.size(); ++i)
	{
		if(vStdCallSimpleTDFuncStruct[i].pPlot == src)
		{
			StdCallSimpleTDFuncStruct SFS;
			SFS.pPlot = dest;
			SFS.__pTDFieldFcnStdCallSimple = vStdCallSimpleTDFuncStruct[i].__pTDFieldFcnStdCallSimple;
			vStdCallSimpleTDFuncStruct.push_back(SFS);
			break;
		}	
	}
#endif
	for(int i=(int)vSimpleTDFuncStruct.size()-1; i>=0; --i)
	{
		if(vSimpleTDFuncStruct[i].pPlot == dest)
		{
			vSimpleTDFuncStruct.erase(vSimpleTDFuncStruct.begin()+i);
		}
	}
	for(int i=0; i<(int)vSimpleTDFuncStruct.size(); ++i)
	{
		if(vSimpleTDFuncStruct[i].pPlot == src)
		{
			SimpleTDFuncStruct SFS;
			SFS.pPlot = dest;
			SFS.__pTDFieldFcnSimple = vSimpleTDFuncStruct[i].__pTDFieldFcnSimple;
			vSimpleTDFuncStruct.push_back(SFS);
			break;
		}	
	}
}

Declare_Namespace_End