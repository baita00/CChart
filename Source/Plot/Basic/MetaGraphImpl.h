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

#include "MetaGraph.h"

Declare_Namespace_CChart


void	MyDrawMetaGraph(HDC hDC, MetaGraph &meta, const RECT &plotRect, double *xRange, double *yRange, bool bXOppo, bool bYOppo);

template <class PlotImplT>
class CMetaGraphImpl : public CMetaGraph
{
public:
	CMetaGraphImpl();
	virtual ~CMetaGraphImpl();

public:
	void	DrawMetaGraphs( HDC hDC , const RECT &plotRect);

public:
	bool	PtNearGraph(HDC hDC, POINT point, MetaGraph graph);
};

template <class PlotImplT>
CMetaGraphImpl<PlotImplT>::CMetaGraphImpl()
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
}

template <class PlotImplT>
CMetaGraphImpl<PlotImplT>::~CMetaGraphImpl()
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
}

template <class PlotImplT>
void	CMetaGraphImpl<PlotImplT>::DrawMetaGraphs( HDC hDC, const RECT &plotRect )
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
	if(!this->m_bMetaGraphShow)return;
	if(GetGraphCount() == 0)return;

	double xRange[2], yRange[2];
	pT->GetXRange(xRange);
	pT->GetYRange(yRange);
	bool bXOppo = pT->IsXOpposite();
	bool bYOppo = pT->IsYOpposite();

	for(int i=0; i<GetGraphCount(); ++i)
	{
		if(!this->m_vGraphs[i].bVisible)continue;

		MyDrawMetaGraph(hDC, this->m_vGraphs[i], plotRect, xRange, yRange, bXOppo, bYOppo);
	}
}

template <class PlotImplT>
bool	CMetaGraphImpl<PlotImplT>::PtNearGraph(HDC hDC, POINT point, MetaGraph graph)
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);

	POINT point1, point2;

	double dltM = 2.0;
	POINT center;
	double Rx, Ry;
	double Radius;

	if(!graph.bVisible)return false;

	double xRange[2], yRange[2];
	pT->GetXRange(xRange);
	pT->GetYRange(yRange);
	bool bXOppo = pT->IsXOpposite();
	bool bYOppo = pT->IsYOpposite();
	RECT plotRect = pT->GetLastPlotRect();

	switch(graph.nCode)
	{
	case 0:
		point1.x = GetPlotCord(graph.mtLine.x1, plotRect, xRange, bXOppo, true, -1.0);
		point1.y = GetPlotCord(graph.mtLine.y1, plotRect, yRange, bYOppo, false, -1.0);
		point2.x = GetPlotCord(graph.mtLine.x2, plotRect, xRange, bXOppo, true, -1.0);
		point2.y = GetPlotCord(graph.mtLine.y2, plotRect, yRange, bYOppo, false, -1.0);
		return PtNearLine(point, point1, point2);
	case 1:
		point1.x = GetPlotCord(graph.mtRect.left, plotRect, xRange, bXOppo, true, -1.0);
		point1.y = GetPlotCord(graph.mtRect.top, plotRect, yRange, bYOppo, false, -1.0);
		point2.x = GetPlotCord(graph.mtRect.right, plotRect, xRange, bXOppo, true, -1.0);
		point2.y = GetPlotCord(graph.mtRect.bottom, plotRect, yRange, bYOppo, false, -1.0);
		
		if(graph.bFill)
		{
			RECT rect = {point1.x, point1.y, point2.x, point2.y};
			if(PtInRect(&rect, point))
				return true;
			else
				return false;
		}
		else
		{
			POINT pt1, pt2;
			
			pt1.x = point1.x;
			pt1.y = point1.y;
			pt2.x = point2.x;
			pt2.y = point1.y;
			if(PtNearLine(point, pt1, pt2))
				return true;
			pt1.x = point2.x;
			pt1.y = point1.y;
			pt2.x = point2.x;
			pt2.y = point2.y;
			if(PtNearLine(point, pt1, pt2))
				return true;
			pt1.x = point2.x;
			pt1.y = point2.y;
			pt2.x = point1.x;
			pt2.y = point2.y;
			if(PtNearLine(point, pt1, pt2))
				return true;
			pt1.x = point1.x;
			pt1.y = point2.y;
			pt2.x = point1.x;
			pt2.y = point1.y;
			if(PtNearLine(point, pt1, pt2))
				return true;			
			return false;
		}
	case 2:
		center.x = GetPlotCord(graph.mtEllipse.ctx, plotRect, xRange, bXOppo, true, -1.0);
		center.y = GetPlotCord(graph.mtEllipse.cty, plotRect, yRange, bYOppo, false, -1.0);
		Rx = GetGapCord(graph.mtEllipse.a, plotRect, xRange, true);
		Ry = GetGapCord(graph.mtEllipse.b, plotRect, yRange, false);
		if(graph.bFill)
		{
			HRGN hRgn;
			hRgn = CreateEllipticRgn(int(center.x - Rx), int(center.y - Ry), int(center.x + Rx), int(center.y + Ry));
			if(PtInRegion(hRgn, point.x, point.y))
			{
				DeleteObject(hRgn);
				return true;
			}
			else
			{
				DeleteObject(hRgn);
				return false;
			}
		}
		else
		{
			if( point.x < center.x - Rx || point.x > center.x + Rx || point.y < center.y - Ry || point.y > center.y + Ry)
				return false;
			
			double y1, y2;
			y1 = center.y + sqrt( 1.0 - (point.x - center.x)*(point.x - center.x)/(Rx * Rx) ) * Ry;
			y2 = center.y - sqrt( 1.0 - (point.x - center.x)*(point.x - center.x)/(Rx * Rx) ) * Ry;
			
			if( fabs(point.y - y1) <= dltM || fabs(point.y - y2) <= dltM)
				return true;
			else
				return false;
		}
	case 3:
		center.x = GetPlotCord(graph.mtCircle.ctx, plotRect, xRange, bXOppo, true, -1.0);
		center.y = GetPlotCord(graph.mtCircle.cty, plotRect, yRange, bYOppo, false, -1.0);
		Radius = GetGapCord(graph.mtCircle.radius, plotRect, xRange, graph.mtCircle.xdir);
		if(graph.bFill)
		{
			HRGN hRgn;
			hRgn = CreateEllipticRgn(int(center.x - Radius), int(center.y - Radius), int(center.x + Radius), int(center.y + Radius));
			if(PtInRegion(hRgn, point.x, point.y))
			{
				DeleteObject(hRgn);
				return true;
			}
			else
			{
				DeleteObject(hRgn);
				return false;
			}
		}
		else
		{
			if( point.x < center.x - Radius || point.x > center.x + Radius || point.y < center.y - Radius || point.y > center.y + Radius)
				return false;
			
			double y1, y2;
			y1 = center.y + sqrt( Radius * Radius - (point.x - center.x)*(point.x - center.x) );
			y2 = center.y - sqrt( Radius * Radius - (point.x - center.x)*(point.x - center.x) );
			
			if( fabs(point.y - y1) <= dltM || fabs(point.y - y2) <= dltM)
				return true;
			else
				return false;
		}
	default:
		return false;
	}
}

void	MetaGraphLineEndpoints(int endAxis, POINT &pt1, POINT &pt2, const RECT &plotRect); // [FIX FD1]

Declare_Namespace_End