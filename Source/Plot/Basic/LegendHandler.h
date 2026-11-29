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

#include "CChartNameSpace.h"

Declare_Namespace_CChart

template<class HandlerT>
class	CLegendHandler
{
public:
	CLegendHandler();
	virtual	~CLegendHandler();

public:
	bool		LButtonDown( HDC hDC, POINT point, UINT ctrlKey );
	bool		LButtonUp( HDC hDC, POINT point, UINT ctrlKey );
	bool		LButtonDblClk( HDC hDC, POINT point, UINT ctrlKey );
	bool		MouseMove( HDC hDC, POINT point, UINT ctrlKey );
	bool		MouseLeave( HDC hDC, POINT point, UINT ctrlKey );
	bool		ContextMenu( HMENU hMenu, HDC hDC, POINT point );
	bool		KeyDown( HDC hDC, UINT key );
};

template<class HandlerT>
CLegendHandler<HandlerT>::CLegendHandler()
{
	HandlerT* pT = static_cast<HandlerT*>(this);
}

template<class HandlerT>
CLegendHandler<HandlerT>::~CLegendHandler()
{
	HandlerT* pT = static_cast<HandlerT*>(this);
}

template<class HandlerT>
bool	CLegendHandler<HandlerT>::LButtonDown( HDC hDC, POINT point, UINT ctrlKey )
{
	HandlerT* pT = static_cast<HandlerT*>(this);

	if(pT->IsMsgHandled())return false;
	if(!pT->GetPlot()->IsReactLegend())return false;

	bool needUpdate = false;
	
	int region = pT->GetPlot()->LegendRegionIdentify(hDC, point);
	if(region>=0)
	{
		if(pT->GetPlot()->IsCheckBoxShow() && pT->GetPlot()->GetAbsPlotData(region))
		{
			RECT boxRect = pT->GetPlot()->GetBoxRect(hDC, pT->GetPlot()->GetLastPlotRect(), pT->GetPlot()->GetLastClientRect(), region);
			if( PtInRect(&boxRect, point) )
			{
				pT->GetPlot()->GetAbsPlotData(region)->SetVisible(!pT->GetPlot()->GetAbsPlotData(region)->IsVisible());
				pT->SetMsgHandled(true);
				return true;
			}
		}
		int plotcount = pT->GetPlot()->GetPlotDataCountByLevel(pT->GetPlot()->GetLegendLevel());
		//if(region<pT->GetPlot()->GetShownPlotDataCount())
		if(region<plotcount)
		{
			int old_id = pT->GetPlot()->GetSelectedID();
			
			pT->GetPlot()->UnselectAll(true, true, false);
			if(region != pT->GetPlot()->GetIndex(old_id))needUpdate = true;
			
			bool bReact = pT->GetPlot()->GetAbsPlotDataByLevel(region, pT->GetPlot()->GetLegendLevel())->IsReact();
			if(bReact)
			{
				bool bCur = pT->GetPlot()->GetAbsPlotDataByLevel(region, pT->GetPlot()->GetLegendLevel())->IsSelected();
				pT->GetPlot()->SelectAllPlotData(false);
				pT->GetPlot()->GetAbsPlotDataByLevel(region, pT->GetPlot()->GetLegendLevel())->SetSelected(!bCur);
			}
		}
		if(pT->GetPlot()->IsLegendConfined())
		{
			RECT plotRect = pT->GetPlot()->GetLastPlotRect();
			if(pT->GetPlot()->GetFramePlot() && pT->GetPlot()->GetFramePlot()->IsVirtualMode())
			{
				plotRect=pT->GetPlot()->GetFramePlot()->ScaleVirtualRect(plotRect);
			}

			if(pT->GetPlot()->IsDuiRepair())
			{
				SIZE offset = pT->GetPlot()->GetAdditionalCanvasOffset();
				OffsetRect(&plotRect, offset.cx, offset.cy);
			}
			
			ClientToScreen(WindowFromDC(hDC), (LPPOINT)&plotRect);
			ClientToScreen(WindowFromDC(hDC), (LPPOINT)&plotRect+1);
			if(pT->GetPlot()->GetLegendPosition()<kLegendPositionDraggable)ClipCursor(&plotRect);
		}
		pT->GetPlot()->SetLegendDragMode(true);
		pT->GetPlot()->BeginDragging(point, pT->GetPlot()->GetLegendOffset());
		pT->SetMsgHandled(true);
		needUpdate = true;
	}
	return needUpdate;
}

template<class HandlerT>
bool	CLegendHandler<HandlerT>::LButtonUp( HDC hDC, POINT point, UINT ctrlKey )
{
	HandlerT* pT = static_cast<HandlerT*>(this);

	if(pT->IsMsgHandled())return false;
	if(!pT->GetPlot()->IsReactLegend())return false;
	
	bool needUpdate = false;
	
	if(pT->GetPlot()->IsLegendDragMode())
	{
		pT->GetPlot()->SetLegendDragMode(false);
		pT->SetMsgHandled(true);
		needUpdate = true;
		ClipCursor(NULL);

		if(abs(pT->GetPlot()->m_ptCurr.x-pT->GetPlot()->m_ptOrigin.x)>=2 || abs(pT->GetPlot()->m_ptCurr.y-pT->GetPlot()->m_ptOrigin.y)>=2)
		{
			int region = pT->GetPlot()->LegendRegionIdentify(hDC, point);
			if(region>=0 && region<pT->GetPlot()->GetPlotDataCountByLevel(pT->GetPlot()->GetLegendLevel()))
			{
				pT->GetPlot()->GetAbsPlotDataByLevel(region, pT->GetPlot()->GetLegendLevel())->SetSelected(!pT->GetPlot()->GetAbsPlotDataByLevel(region, pT->GetPlot()->GetLegendLevel())->IsSelected());
			}
		}
	}

	return needUpdate;
}

template<class HandlerT>
bool	CLegendHandler<HandlerT>::LButtonDblClk( HDC hDC, POINT point, UINT ctrlKey )
{
	HandlerT* pT = static_cast<HandlerT*>(this);

	if(pT->IsMsgHandled())return false;
	if(!pT->GetPlot()->IsReactLegend())return false;
	
	bool needUpdate = false;
	
	int region = pT->GetPlot()->LegendRegionIdentify(hDC, point);
	int plotcount = pT->GetPlot()->GetPlotDataCountByLevel(pT->GetPlot()->GetLegendLevel());

	if(region >=0 && region < plotcount)
	{
		if(pT->GetPlot()->IsCheckBoxShow() && pT->GetPlot()->GetAbsPlotData(region))
		{
			RECT boxRect = pT->GetPlot()->GetBoxRect(hDC, pT->GetPlot()->GetLastPlotRect(), pT->GetPlot()->GetLastClientRect(), region);
			if( PtInRect(&boxRect, point) )
			{
				pT->SetMsgHandled(true);
				return false;
			}
		}
		needUpdate = DefDataSettings(pT->GetPlot(), hDC, region);
		pT->SetMsgHandled(true);
	}

	return false;
}

template<class HandlerT>
bool	CLegendHandler<HandlerT>::MouseMove( HDC hDC, POINT point, UINT ctrlKey )
{
	HandlerT* pT = static_cast<HandlerT*>(this);

	if(pT->IsMsgHandled())return false;
	if(!pT->GetPlot()->IsReactLegend())return false;

	bool needUpdate = false;
	
	if(pT->GetPlot()->IsLegendDragMode())
	{
		pT->GetPlot()->SetDraggingPoint(point, pT->GetPlot()->GetLegendOffset());
		needUpdate = true;
		pT->SetMsgHandled(true);
	}
	else
	{
		bool bLighed = pT->GetPlot()->IsLegendLighted();
		int region = pT->GetPlot()->LegendRegionIdentify(hDC, point);
		if(region>=0)
		{
			pT->GetPlot()->SetLegendLighted(true);
			if(!bLighed)needUpdate=true;

			int plotcount = pT->GetPlot()->GetPlotDataCountByLevel(pT->GetPlot()->GetLegendLevel());

			//if(region<pT->GetPlot()->GetShownPlotDataCount())
			if(region<plotcount)
			{
				int old_id = pT->GetPlot()->GetLightedID();

				bool bReact = pT->GetPlot()->GetAbsPlotDataByLevel(region, pT->GetPlot()->GetLegendLevel())->IsReact();
				int nIndex;
				if(pT->GetPlot()->GetLegendLevel()==0)
				{
					nIndex = region;
				}
				else if(pT->GetPlot()->GetLegendLevel()==1)
				{
					nIndex = pT->GetPlot()->GetIndexFromVisible(region);
				}
				else
				{
					nIndex = pT->GetPlot()->GetIndexFromShown(region);
				}
				//if(!pT->GetPlot()->GetAbsShownPlotData(region)->IsReact())
				if(!bReact)
				{
					needUpdate = false;
				}
				//else if(pT->GetPlot()->GetIndexFromShown(region)!=pT->GetPlot()->GetIndex(old_id))
				else if(nIndex!=pT->GetPlot()->GetIndex(old_id))
				{
					pT->GetPlot()->UnlightAllPlotData();
					//pT->GetPlot()->SetLighted(pT->GetPlot()->GetDataID(pT->GetPlot()->GetIndexFromShown(region)),true);
					pT->GetPlot()->SetLighted(pT->GetPlot()->GetDataID(nIndex),true);
					needUpdate = true;
					pT->SetMsgHandled(true);
				}
			}
		}
		else
		{
			pT->GetPlot()->SetLegendLighted(false);
			if(bLighed)needUpdate=true;
		}
	}

	return needUpdate;
}

template<class HandlerT>
bool	CLegendHandler<HandlerT>::MouseLeave( HDC hDC, POINT point, UINT ctrlKey )
{
	HandlerT* pT = static_cast<HandlerT*>(this);

	return false;
}

template<class HandlerT>
bool	CLegendHandler<HandlerT>::ContextMenu( HMENU hMenu, HDC hDC, POINT point )
{
	HandlerT* pT = static_cast<HandlerT*>(this);

	return false;
}

template<class HandlerT>
bool	CLegendHandler<HandlerT>::KeyDown( HDC hDC, UINT key )
{
	HandlerT* pT = static_cast<HandlerT*>(this);

	return false;
}

Declare_Namespace_End
