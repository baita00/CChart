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

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Three Dimension plot use the OpenGL API to draw on the screen

#pragma once

#include "gl/gl.h"
#include "../../Basic/CChartNameSpace.h"
#include "../../Basic/MyArchive.h"
#include "../../Extended/ContourLinePlot/ContourPointsInterpolate.h"

Declare_Namespace_CChart

// glMap2f函数,opengl的实现中uorder和vorder的限制，超过这个数函数即无效
const int nMaxOpenGLUOrder = 32;
const int nMaxOpenGLVOrder = 32;

class CTDSurfacePlot : public CContourPointsInterpolate
{
public:
	CTDSurfacePlot();
	~CTDSurfacePlot();

	void		SetDefaults();

	DECLARE_SETTING_FUNCS(CTDSurfacePlot);
	DECLARE_MYSERIAL(CTDSurfacePlot);

public:
	static	void f4min(int *n, double x[2], double *y);
	static	void f4max(int *n, double x[2], double *y);

	inline	void		SetFieldFcn(double (*_pFieldFcn) (double, double, void *), void *pPara){this->m_fcnField = _pFieldFcn; if(pPara)this->m_pParaField=pPara; this->m_bPlotChanged=true;}
	inline	void		SetFieldPara(void *pPara){this->m_pParaField = pPara; this->m_bPlotChanged = true;}
	inline	double		(*GetFieldFcn( ))( double, double, void * ) { return this->m_fcnField; }

	void		SetFieldFcn(double (*_pFieldFcn) (double, double));
#ifndef _WIN64
	void		SetFieldFcn(double (_stdcall *_pFieldFcn) (double, double, void *), void *pPara);
	void		SetFieldFcn(double (_stdcall *_pFieldFcn) (double, double));
#endif

public:
	void	SetSurfaceByArbPoints(){SetFieldFcn(GetContourHeight, (CContourPointsInterpolate *)this);} //[FIX P4] pass the owning plot instance so each plot evaluates with its own interpolaters
	
protected:
	double		(*m_fcnField)(double x, double y, void *pPara);
	void		*m_pParaField;

	DECLARE_FIELD_GENE_ARRAY(GLfloat, 4, Color1, pf);
	DECLARE_FIELD_GENE_ARRAY(GLfloat, 4, Color2, pf);

	DECLARE_FIELD_BOOL_V(bool, MultiColor, b);
	//颜色数据点每5个数一组。
	//第一个数为高度值,归一化到[0, 1],后面四个数对应glColor4f
	DECLARE_FIELD_GENE_CONSTREFER(vector<GLfloat>, MultiColorPoint, v);

	// 曲面网格控制点数量
	DECLARE_FIELD_GENE(int, XSteps, n);//最好是31k+1的数，如32，63，94,125等
	DECLARE_FIELD_GENE(int, YSteps, n);//最好是31k+1的数，如32，63，94,125等

	DECLARE_FIELD_BOOL_V(bool, Exponential, b);
	DECLARE_FIELD_BOOL_V(bool, Lighting, b);
	DECLARE_FIELD_BOOL_V(bool, Fill, b);

	vector<GLfloat>		m_vSurfaceCtrlPoints;
	vector<GLfloat>		m_vSurfaceCtrlColors;

	bool	m_bPlotChanged;

public:
	DECLARE_FIELD_BOOL_V(bool, SurfaceShow, b);
	DECLARE_FIELD_GENE(GLfloat, CtrlPointsSize, f);
	DECLARE_FIELD_BOOL_V(bool, CtrlPointsShow, b);
	DECLARE_FIELD_BOOL_V(bool, CtrlPointsColorMono, b);
	DECLARE_FIELD_GENE_ARRAY(GLfloat, 4, CtrlPointsMonoColor, pf);
	DECLARE_FIELD_GENE(GLfloat, SurfaceGridsLineWidth, f);
	DECLARE_FIELD_BOOL_V(bool, SurfaceGridsUShow, b);
	DECLARE_FIELD_BOOL_V(bool, SurfaceGridsVShow, b);
	DECLARE_FIELD_BOOL_V(bool, SurfaceGridsColorMono, b);
	DECLARE_FIELD_GENE_ARRAY(GLfloat, 4, SurfaceGridsMonoColor, pf);
	DECLARE_FIELD_BOOL_V(bool, SurfaceGridsMapped, b);
public:
	inline	void	SetSurfaceGridsShow(bool bShow){SetSurfaceGridsUShow(bShow); SetSurfaceGridsVShow(bShow);}
public:
	static	thread_local CTDSurfacePlot	*m_pThisTDSurface;
	void	SetThis();
	void	InitThis();

public:
	inline	int		GetMultiColorCount(){return (int)this->m_vMultiColorPoint.size()/5;}
	inline	void	ResetMultiColorPoint(){this->m_vMultiColorPoint.clear();}
	inline	void	AddMultiColorPoint(float val, GLfloat cr[4]){this->m_vMultiColorPoint.push_back(val);for(int i=0; i<4; ++i)this->m_vMultiColorPoint.push_back(cr[i]);SortMultiColorPoint();}
	inline	void	AddMultiColorPoint(float val, GLfloat r, GLfloat g, GLfloat b, GLfloat a){GLfloat cr[4]={r, g, b, a}; AddMultiColorPoint(val, cr);}
	inline	void	AddMultiColorPoint(float val, COLORREF cr){AddMultiColorPoint(val, GetRValue(cr)/255.0f, GetGValue(cr)/255.0f, GetBValue(cr)/255.0f, 0.0f);}

	GLfloat	*GetMapColor(double height, double *zRange);
	void	SortMultiColorPoint();

public:
	inline	void	SetColor1(GLfloat r, GLfloat g, GLfloat b, GLfloat a){GLfloat cr[4]={r, g, b, a}; SetColor1(cr);};
	inline	void	SetColor2(GLfloat r, GLfloat g, GLfloat b, GLfloat a){GLfloat cr[4]={r, g, b, a}; SetColor2(cr);};
	inline	void	SetColor1(COLORREF cr){SetColor1(GetRValue(cr)/255.0f, GetGValue(cr)/255.0f, GetBValue(cr)/255.0f, 0.0f);}
	inline	void	SetColor2(COLORREF cr){SetColor2(GetRValue(cr)/255.0f, GetGValue(cr)/255.0f, GetBValue(cr)/255.0f, 0.0f);}

protected:
	void	CreateMesh(double *xRange, double *yRange, double *zRange, GLfloat *pfLen);
};

Declare_Namespace_End