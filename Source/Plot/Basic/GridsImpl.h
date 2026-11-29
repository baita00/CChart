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

#include "Grids.h"
#include <math.h>

Declare_Namespace_CChart

template <class PlotImplT>
class	CGridsImpl : public CGrids
{
public:
	CGridsImpl();
	virtual ~CGridsImpl();
public:
	virtual	void	DrawGrids( HDC hDC );
};

template <class PlotImplT>
CGridsImpl<PlotImplT>::CGridsImpl()
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
}

template <class PlotImplT>
CGridsImpl<PlotImplT>::~CGridsImpl()
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
}

template <class PlotImplT>
void	CGridsImpl<PlotImplT>::DrawGrids( HDC hDC )
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
	
	RECT plotRect = pT->GetLastPlotRect();

	double		scale, range, theRange[2];
	POINT		pt1, pt2;
	int			j, k;
	double		position;
	int			startIdx, endIdx;

	pT->GetYRange( theRange );
	range = theRange[1] - theRange[0];

	SetBkColor(hDC, pT->GetBkgndColor() );
	SetBkMode(hDC, TRANSPARENT);
	
	if(this->m_bMajorHGrids == true || this->m_bMinorHGrids == true )
	{
		scale = fabs(double(plotRect.bottom - plotRect.top)) / range;
		if( this->m_bMajorHGrids == true )
		{
			if(!pT->IsYFloatTicks())
			{
				startIdx = 1;
				endIdx = pT->GetYTickCount();
			}
			else
			{
				if(fabs(pT->GetYTickMin()-theRange[0])<fMinVal)
				{
					startIdx = 1;
				}
				else
				{
					startIdx = 0;
				}
				if(fabs(pT->GetYTickMax()-theRange[1])<fMinVal)
				{
					endIdx = pT->GetYTickCount();
				}
				else
				{
					endIdx = pT->GetYTickCount()+1;
				}
			}
			for( j = startIdx; j <= endIdx; ++j )
			{
				position = pT->GetMajorTickPosValue( 1, j );
				pt1.y = GetPlotCord(position, plotRect, theRange, pT->IsYOpposite(), false, scale);
				pt1.x = plotRect.left;

				pt2 = pt1;
				pt2.x = plotRect.right;
				DrawLine(hDC, pt1, pt2, this->m_nMajorGridLineStyle, this->m_nMajorGridLineSize, this->m_crMajorGridColor);
			}
		}
		if( this->m_bMinorHGrids == true )
		{
			if(!pT->IsYFloatTicks())
			{
				startIdx = 0;
				endIdx = pT->GetYTickCount();
			}
			else
			{
				
				if(fabs(pT->GetYTickMin()-theRange[0])<fMinVal)
				{
					startIdx = 0;
				}
				else
				{
					startIdx = -1;
				}
				if(fabs(pT->GetYTickMax()-theRange[1])<fMinVal)
				{
					endIdx = pT->GetYTickCount();
				}
				else
				{
					endIdx = pT->GetYTickCount()+1;
				}
			}
			for( j = startIdx; j <= endIdx; ++j )
			{				
				double *minorPos = new double[pT->GetYMinorTickCount()+1];
				pT->GetMinorTickPosValue(1, j, minorPos);
				
				for( k = 1; k < pT->GetYMinorTickCount(); ++k )
				{
					if(minorPos[k]<theRange[0] || minorPos[k]>theRange[1])continue;

					pt1.y = GetPlotCord(minorPos[k], plotRect, theRange, pT->IsYOpposite(), false, scale);
					pt1.x = plotRect.left;

					pt2 = pt1;
					pt2.x = plotRect.right;
					DrawLine(hDC, pt1, pt2, this->m_nMinorGridLineStyle, this->m_nMinorGridLineSize, this->m_crMinorGridColor);
				}
				
				delete []minorPos;
			}
		}
	}

	pT->GetXRange( theRange );
	range = theRange[1] - theRange[0];
	if( this->m_bMajorVGrids == true || this->m_bMinorVGrids == true )
	{
		scale = (double)(plotRect.right - plotRect.left) / range;
		if( this->m_bMajorVGrids == true )
		{
			if(!pT->IsXFloatTicks())
			{
				startIdx = 1;
				endIdx = pT->GetXTickCount();
			}
			else
			{
				if(fabs(pT->GetXTickMin()-theRange[0])<fMinVal)
				{
					startIdx = 1;
				}
				else
				{
					startIdx = 0;
				}
				if(fabs(pT->GetXTickMax()-theRange[1])<fMinVal)
				{
					endIdx = pT->GetXTickCount();
				}
				else
				{
					endIdx = pT->GetXTickCount()+1;
				}
			}
			for( j = startIdx; j <= endIdx; ++j )
			{
				position = pT->GetMajorTickPosValue( 0, j );

				pt1.x = GetPlotCord(position, plotRect, theRange, pT->IsXOpposite(), true, scale);
				pt1.y = plotRect.bottom;

				pt2 = pt1;
				pt2.y = plotRect.top;

				DrawLine(hDC, pt1, pt2, this->m_nMajorGridLineStyle, this->m_nMajorGridLineSize, this->m_crMajorGridColor);
			}
		}
		if( this->m_bMinorVGrids == true )
		{
			if(!pT->IsXFloatTicks())
			{
				startIdx = 0;
				endIdx = pT->GetXTickCount();
			}
			else
			{
				if(fabs(pT->GetXTickMin()-theRange[0])<fMinVal)
				{
					startIdx = 0;
				}
				else
				{
					startIdx = -1;
				}
				if(fabs(pT->GetXTickMax()-theRange[1])<fMinVal)
				{
					endIdx = pT->GetXTickCount();
				}
				else
				{
					endIdx = pT->GetXTickCount()+1;
				}
			}
			for( j = startIdx; j <= endIdx; ++j )
			{
				double *minorPos = new double[pT->GetXMinorTickCount()+1];
				pT->GetMinorTickPosValue(0, j, minorPos);
				
				for( k = 1; k < pT->GetXMinorTickCount(); ++k )
				{
					if(minorPos[k]<theRange[0] || minorPos[k]>theRange[1])continue;
					
					pt1.x = GetPlotCord(minorPos[k], plotRect, theRange, pT->IsXOpposite(), true, scale);
					pt1.y = plotRect.bottom;

					pt2 = pt1;
					pt2.y = plotRect.top;
					DrawLine(hDC, pt1, pt2, this->m_nMinorGridLineStyle, this->m_nMinorGridLineSize, this->m_crMinorGridColor);
				}
				
				delete []minorPos;
			}
		}
	}
	
}

Declare_Namespace_End