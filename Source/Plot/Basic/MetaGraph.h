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
#pragma warning(disable:4786)
#include <vector>
#include <map>
#include "PlotUtility.h"
#include "MyString.h"
#include "MyDeclares.h"
#include "MyArchive.h"
using namespace std;

Declare_Namespace_CChart
/*
typedef struct stMetaLine
{
	double x1, y1;
	double x2, y2;
	bool bInf;//设置后，从第一个点画到坐标轴
	int endAxis;//0123 4 5--左下右上 左到右 上到下
}MetaLine, *pMetaLine;

typedef struct stMetaRect
{
	double left, top;
	double right, bottom;
}MetaRect, *pMetaRect;

typedef struct stMetaEllipse
{
	double ctx, cty;
	double a, b;
}MetaEllipse, *pMetaEllipse;

typedef struct stMetaCircle
{
	double ctx, cty;
	double radius;
	bool xdir;
}MetaCircle, *pMetaCircle;

enum
{
	kMetaLine,							//0
	kMetaRect,							//1
	kMetaEllipse,						//2
	kMetaCircle,						//3
	kMetaGraphCount
};


typedef struct stMetaGraph
{
	int			nCode;// 1: Line; 2: Rectangle; 3: Ellipse; 4: Circle
	union
	{
		MetaLine mtLine;
		MetaRect mtRect;
		MetaEllipse mtEllipse;
		MetaCircle	mtCircle;
	};
	
	int			nLineStyle;
	int			nLineWidth;
	COLORREF	crLineColor;
	bool		bFill;
	COLORREF	crFillColor;
	int			nFillAlpha;

	bool		bVisible;
	bool		bLighted;
	bool		bSelected;
}MetaGraph, *pMetaGraph;
*/
class CMetaGraph
{
public:
	CMetaGraph();
	virtual ~CMetaGraph();

protected:
	void	SetDefaults();

	DECLARE_SETTING_FUNCS(CMetaGraph);
	DECLARE_MYSERIAL(CMetaGraph);

protected:
	//vector<MetaGraph>	m_vGraphs;
	DECLARE_FIELD_GENE_REFER(vector<MetaGraph>, Graphs, v);

public:
	DECLARE_FIELD_BOOL_PUB(bool, MetaGraphShow, b);

	void	LightMetaGraph(int index, bool bLight);
	void	UnlightAllMetaGraphs();
	void	SelectMetaGraph(int index, bool bSelect);
	void	UnselectAllMetaGraphs();

public:
	int		GetGraphCount();
	void	ClearGraphs();
	void	ClearGraph(int nIndex);

	vector<MetaGraph>	&GetGraph();

	bool	AddMetaLine(double x1, double y1, double x2, double y2, bool bInf = false, int endAxis = 0, int nLineStyle = PS_SOLID, int nLineWidth = 1, COLORREF crLineColor = RGB(240, 0, 0));
	bool	AddMetaRect(double left, double top, double right, double bottom, int nLineStyle = PS_SOLID, int nLineWidth = 1, COLORREF crLineColor = RGB(240, 0, 0), bool bFill = false, COLORREF crFillColor = RGB(228, 228, 0), int nFillAlpha = 255 );
	bool	AddMetaEllipse(double ctx, double cty, double a, double b, int nLineStyle = PS_SOLID, int nLineWidth = 1, COLORREF crLineColor = RGB(240, 0, 0), bool bFill = false, COLORREF crFillColor = RGB(228, 228, 0), int nFillAlpha = 255 );
	bool	AddMetaCircle(double ctx, double cty, double radius, bool xdir, int nLineStyle = PS_SOLID, int nLineWidth = 1, COLORREF crLineColor = RGB(240, 0, 0), bool bFill = false, COLORREF crFillColor = RGB(228, 228, 0), int nFillAlpha = 255 );

};

Declare_Namespace_End