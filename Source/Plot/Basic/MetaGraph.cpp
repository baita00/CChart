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

#include "MetaGraph.h"

using namespace NsCChart;

CMetaGraph::CMetaGraph()
{
	m_bMetaGraphShow = false;
}

CMetaGraph::~CMetaGraph()
{
	m_vGraphs.clear();
}

void	CMetaGraph::SetDefaults()
{
	
}

void	CMetaGraph::CopySettings(const CMetaGraph *src)
{
	DECLARE_MEMBER_SET(Graphs, v);
}

void	CMetaGraph::CopyAll(const CMetaGraph *src)
{
	CopySettings(src);
}

void	CMetaGraph::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_MEMBER(Graphs, v);
}

void	CMetaGraph::LightMetaGraph(int index, bool bLight)
{
	if(index >= 0 && index < (int)m_vGraphs.size())
	{
		m_vGraphs[index].bLighted = bLight;
	}
}

void	CMetaGraph::UnlightAllMetaGraphs()
{
	for(int i = 0; i < (int)m_vGraphs.size(); ++i)
	{
		m_vGraphs[i].bLighted = false;
	}
}

void	CMetaGraph::SelectMetaGraph(int index, bool bSelect)
{
	if(index >= 0 && index < (int)m_vGraphs.size())
	{
		m_vGraphs[index].bSelected = bSelect;
	}
}

void	CMetaGraph::UnselectAllMetaGraphs()
{
	for(int i = 0; i < (int)m_vGraphs.size(); ++i)
	{
		m_vGraphs[i].bSelected = false;
	}
}

int		CMetaGraph::GetGraphCount()
{
	return (int)m_vGraphs.size();
}

void	CMetaGraph::ClearGraphs()
{
	m_vGraphs.clear();
}

void	CMetaGraph::ClearGraph(int nIndex)
{
	int count = GetGraphCount();
	if(nIndex<0 || nIndex>=count)return;

	m_vGraphs.erase(m_vGraphs.begin()+nIndex);
}

vector<MetaGraph>	&CMetaGraph::GetGraph()
{
	return m_vGraphs;
}

bool	CMetaGraph::AddMetaLine(double x1, double y1, double x2, double y2, bool bInf, int endAxis, int nLineStyle, int nLineWidth, COLORREF crLineColor)
{
	MetaGraph graph;
	graph.nCode = kMetaLine;
	graph.mtLine.x1 = x1;
	graph.mtLine.y1 = y1;
	graph.mtLine.x2 = x2;
	graph.mtLine.y2 = y2;
	graph.mtLine.bInf = bInf;
	graph.mtLine.endAxis = endAxis;
	graph.nLineStyle = nLineStyle;
	graph.nLineWidth = nLineWidth;
	graph.crLineColor = graph.crFillColor = crLineColor;
	graph.bFill = false;
	graph.nFillAlpha = 255;
	graph.bVisible = true;
	graph.bLighted = false;
	graph.bSelected = false;
	m_vGraphs.push_back(graph);

	return true;
}

bool	CMetaGraph::AddMetaRect(double left, double top, double right, double bottom, int nLineStyle, int nLineWidth, COLORREF crLineColor, bool bFill, COLORREF crFillColor, int nFillAlpha)
{
	MetaGraph graph;
	graph.nCode = kMetaRect;
	graph.mtRect.left = left;
	graph.mtRect.top = top;
	graph.mtRect.right = right;
	graph.mtRect.bottom = bottom;
	graph.nLineStyle = nLineStyle;
	graph.nLineWidth = nLineWidth;
	graph.crLineColor = crLineColor;
	graph.bFill = bFill;
	graph.crFillColor = crFillColor;
	graph.nFillAlpha = nFillAlpha;
	graph.bVisible = true;
	graph.bLighted = false;
	graph.bSelected = false;
	m_vGraphs.push_back(graph);

	return true;
}

bool	CMetaGraph::AddMetaEllipse(double ctx, double cty, double a, double b, int nLineStyle, int nLineWidth, COLORREF crLineColor, bool bFill, COLORREF crFillColor, int nFillAlpha)
{
	MetaGraph graph;
	graph.nCode = kMetaEllipse;
	graph.mtEllipse.ctx = ctx;
	graph.mtEllipse.cty = cty;
	graph.mtEllipse.a = a;
	graph.mtEllipse.b = b;
	graph.nLineStyle = nLineStyle;
	graph.nLineWidth = nLineWidth;
	graph.crLineColor = crLineColor;
	graph.bFill = bFill;
	graph.crFillColor = crFillColor;
	graph.nFillAlpha = nFillAlpha;
	graph.bVisible = true;
	graph.bLighted = false;
	graph.bSelected = false;
	m_vGraphs.push_back(graph);

	return true;
}

bool	CMetaGraph::AddMetaCircle(double ctx, double cty, double radius, bool xdir, int nLineStyle, int nLineWidth, COLORREF crLineColor, bool bFill, COLORREF crFillColor, int nFillAlpha)
{
	MetaGraph graph;
	graph.nCode = kMetaCircle;
	graph.mtCircle.ctx = ctx;
	graph.mtCircle.cty = cty;
	graph.mtCircle.radius = radius;
	graph.mtCircle.xdir = xdir;
	graph.nLineStyle = nLineStyle;
	graph.nLineWidth = nLineWidth;
	graph.crLineColor = crLineColor;
	graph.bFill = bFill;
	graph.crFillColor = crFillColor;
	graph.nFillAlpha = nFillAlpha;
	graph.bVisible = true;
	graph.bLighted = false;
	graph.bSelected = false;
	m_vGraphs.push_back(graph);

	return true;
}