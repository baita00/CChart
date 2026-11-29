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

#include "../../Basic/Handler.h"
#include "../../Basic/TitleHandler.h"
#include "../../Basic/AxesHandler.h"
#include "../../Basic/DefaultHandler.h"
#include "CloudLegendHandler.h"

#include "../../Basic/Handlers/Dialogs/DefPlotSettingDialogs.h"
#include "../../Basic/Handlers/Dialogs/DefAxisSettingDialogs.h"
#include "../../Basic/Handlers/ContextMenu/DefContextMenu.h"

Declare_Namespace_CChart

template<typename PlotImplT>
class CCloudHandler :	public CHandler,
						public CHandlerInteractive<PlotImplT>,
						public CTitleHandler<CCloudHandler<PlotImplT> >,
						public CAxesHandler<CCloudHandler<PlotImplT> >,
						public CCloudLegendHandler<CCloudHandler<PlotImplT> >,
						public CDefaultHandler<CCloudHandler<PlotImplT> >
{
public:
	PlotImplT			*GetPlot();
public:
	bool		OnLButtonDown( HDC hDC, POINT point, UINT ctrlKey );
	bool		OnLButtonUp( HDC hDC, POINT point, UINT ctrlKey );
	bool		OnLButtonDblClk( HDC hDC, POINT point, UINT ctrlKey );
	bool		OnMouseMove( HDC hDC, POINT point, UINT ctrlKey );
	bool		OnMouseLeave( HDC hDC, POINT point, UINT ctrlKey );
	bool		OnMouseWheel( HDC hDC, POINT point, UINT ctrlKey );
	bool		OnContextMenu( HMENU hMenu, HDC hDC, POINT point );
	bool		OnKeyDown(HDC hDC, UINT key);
	
public:
	CCloudHandler();
	virtual	~CCloudHandler();
};

///////////////////////////////////////////////////////////////////////////////////
//

template<typename PlotImplT>
CCloudHandler<PlotImplT>::CCloudHandler()
{
}

template<typename PlotImplT>
CCloudHandler<PlotImplT>::~CCloudHandler()
{
}

template<typename PlotImplT>
PlotImplT *CCloudHandler<PlotImplT>::GetPlot()
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
	return pT;
}

template<typename PlotImplT>
bool	CCloudHandler<PlotImplT>::OnLButtonDown( HDC hDC, POINT point, UINT ctrlKey )
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
	if(!this->m_bReact)return false;
	if(!this->m_bReactLButtonDown)return false;

	if(pT->IsVirtualMode())point = pT->ScaleVirtualPoint(point);
	
	if(pT->IsEmpty()) return false;
	if(!PtInRect(&pT->GetLastClientRect(), point))return false;
	
	SetMsgHandled(false);
	
	HWND hWnd = WindowFromDC(hDC);
	
	if(hWnd)
	{
		SetMyCapture(hWnd);
	}
	
	bool needUpdate = false;
	
	DPtoLP( hDC, &point, 1);
	
	bool bContinue = true;
	if(this->m_fcnPreLButtonDown)
	{
		needUpdate = (*this->m_fcnPreLButtonDown)(pT, hDC, point, ctrlKey, this->m_pParaPreLButtonDown, bContinue) || needUpdate;
		//if(bContinue)SetMsgHandled(false);
		if(!bContinue)return needUpdate;
	}
	needUpdate = pT->CTitleHandler<CCloudHandler>::LButtonDown(hDC, point, ctrlKey) || needUpdate;
	needUpdate = pT->CCloudLegendHandler<CCloudHandler>::LButtonDown(hDC, point, ctrlKey) || needUpdate;
	needUpdate = pT->CAxesHandler<CCloudHandler>::LButtonDown(hDC, point, ctrlKey) || needUpdate;
	needUpdate = pT->CDefaultHandler<CCloudHandler>::LButtonDown(hDC, point, ctrlKey) || needUpdate;
	if(this->m_fcnPostLButtonDown)
	{
		needUpdate = (*this->m_fcnPostLButtonDown)(pT, hDC, point, ctrlKey, this->m_pParaPostLButtonDown, bContinue) || needUpdate;
		if(bContinue)SetMsgHandled(false);
	}
	
	return needUpdate;
}

template<typename PlotImplT>
bool	CCloudHandler<PlotImplT>::OnLButtonUp( HDC hDC, POINT point, UINT ctrlKey )
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
	if(!this->m_bReact)return false;
	if(!this->m_bReactLButtonUp)return false;
	
	SetMsgHandled(false);
	
	DPtoLP(hDC, &point, 1);

	if(pT->IsVirtualMode())point = pT->ScaleVirtualPoint(point);
	
	bool	needUpdate = false;
	if(!PtInRect(&pT->GetLastClientRect(), point))
	{
		if(GetCapture())ReleaseCapture();
		ClipCursor(NULL);
		return false;
	}
	
	bool bContinue = true;
	if(this->m_fcnPreLButtonUp)
	{
		needUpdate = (*this->m_fcnPreLButtonUp)(pT, hDC, point, ctrlKey, this->m_pParaPreLButtonUp, bContinue) || needUpdate;
		//if(bContinue)SetMsgHandled(false);
		if(!bContinue)
		{
			if(GetCapture())ReleaseCapture();
			ClipCursor(NULL);
			return needUpdate;
		}
	}
	needUpdate = pT->CTitleHandler<CCloudHandler>::LButtonUp(hDC, point, ctrlKey) || needUpdate;
	needUpdate = pT->CCloudLegendHandler<CCloudHandler>::LButtonUp(hDC, point, ctrlKey) || needUpdate;
	needUpdate = pT->CAxesHandler<CCloudHandler>::LButtonUp(hDC, point, ctrlKey) || needUpdate;
	needUpdate = pT->CDefaultHandler<CCloudHandler>::LButtonUp(hDC, point, ctrlKey) || needUpdate;
	if(this->m_fcnPostLButtonUp)
	{
		needUpdate = (*this->m_fcnPostLButtonUp)(pT, hDC, point, ctrlKey, this->m_pParaPostLButtonUp, bContinue) || needUpdate;
		if(bContinue)SetMsgHandled(false);
	}
	
	if(GetCapture())ReleaseCapture();
	ClipCursor(NULL);
	return needUpdate;
}

template<typename PlotImplT>
bool	CCloudHandler<PlotImplT>::OnLButtonDblClk( HDC hDC, POINT point, UINT ctrlKey )
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
	if(!this->m_bReact)return false;
	if(!this->m_bReactLButtonDblClk)return false;
	
	SetMsgHandled(false);
	
	DPtoLP(hDC, &point, 1);

	if(pT->IsVirtualMode())point = pT->ScaleVirtualPoint(point);
	
	bool needUpdate = false;
	if(!PtInRect(&pT->GetLastClientRect(), point))
	{
		//ReleaseDC(hWnd, hDC);
		if(GetCapture())ReleaseCapture();
		ClipCursor(NULL);
		return false;
	}
	
	bool bContinue = true;;
	if(this->m_fcnPreLButtonDblClk)
	{
		needUpdate = (*this->m_fcnPreLButtonDblClk)(pT, hDC, point, ctrlKey, this->m_pParaPreLButtonDblClk, bContinue) || needUpdate;
		//if(bContinue)SetMsgHandled(false);
		if(!bContinue)
		{
			if(GetCapture())ReleaseCapture();
			ClipCursor(NULL);
			return needUpdate;
		}
	}
	needUpdate = pT->CTitleHandler<CCloudHandler>::LButtonDblClk(hDC, point, ctrlKey) || needUpdate;
	needUpdate = pT->CCloudLegendHandler<CCloudHandler>::LButtonDblClk(hDC, point, ctrlKey) || needUpdate;
	needUpdate = pT->CAxesHandler<CCloudHandler>::LButtonDblClk(hDC, point, ctrlKey) || needUpdate;
	needUpdate = pT->CDefaultHandler<CCloudHandler>::LButtonDblClk(hDC, point, ctrlKey) || needUpdate;
	if(false)needUpdate = DefPlotSettings(GetPlot(), hDC);
	if(this->m_fcnPostLButtonDblClk)
	{
		needUpdate = (*this->m_fcnPostLButtonDblClk)(pT, hDC, point, ctrlKey, this->m_pParaPostLButtonDblClk, bContinue) || needUpdate;
		if(bContinue)SetMsgHandled(false);
	}
	
	if(GetCapture())ReleaseCapture();
	ClipCursor(NULL);
	return needUpdate;
}

template<typename PlotImplT>
bool	CCloudHandler<PlotImplT>::OnMouseMove( HDC hDC, POINT point, UINT ctrlKey )
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
	if(!this->m_bReact)return false;
	if(!this->m_bReactMouseMove)return false;
	
	SetMsgHandled(false);
	
	DPtoLP( hDC, &point,1);

	if(pT->IsVirtualMode())point = pT->ScaleVirtualPoint(point);
	
	if(!PtInRect(&pT->GetLastClientRect(), point) || pT->IsEmpty())
	{
		return false;
	}
	
	bool needUpdate = false;
	
	bool bContinue = true;;
	if(this->m_fcnPreMouseMove)
	{
		needUpdate = (*this->m_fcnPreMouseMove)(pT, hDC, point, ctrlKey, this->m_pParaPreMouseMove, bContinue) || needUpdate;
		//if(bContinue)SetMsgHandled(false);
		if(!bContinue)return needUpdate;
	}
	needUpdate = pT->CTitleHandler<CCloudHandler>::MouseMove(hDC, point, ctrlKey) || needUpdate;
	needUpdate = pT->CCloudLegendHandler<CCloudHandler>::MouseMove(hDC, point, ctrlKey) || needUpdate;
	needUpdate = pT->CAxesHandler<CCloudHandler>::MouseMove(hDC, point, ctrlKey) || needUpdate;
	needUpdate = pT->CDefaultHandler<CCloudHandler>::MouseMove(hDC, point, ctrlKey) || needUpdate;
	if(this->m_fcnPostMouseMove)
	{
		needUpdate = (*this->m_fcnPostMouseMove)(pT, hDC, point, ctrlKey, this->m_pParaPostMouseMove, bContinue) || needUpdate;
		if(bContinue)SetMsgHandled(false);
	}
	
	return needUpdate;
}

template<typename PlotImplT>
bool	CCloudHandler<PlotImplT>::OnMouseLeave( HDC hDC, POINT point, UINT ctrlKey )
{
	PlotImplT *pT=static_cast<PlotImplT*>(this);
	if(!this->m_bReact)return false;
	if(!this->m_bReactMouseLeave)return false;

	return false;
}

template<typename PlotImplT>
bool	CCloudHandler<PlotImplT>::OnMouseWheel( HDC hDC, POINT point, UINT ctrlKey )
{
	PlotImplT *pT=static_cast<PlotImplT*>(this);
	if(!this->m_bReact)return false;
	if(!this->m_bReactMouseWheel)return false;
	
	return false;
}

template<typename PlotImplT>
bool	CCloudHandler<PlotImplT>::OnContextMenu(HMENU hMenu, HDC hDC, POINT point  )
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
	if(!this->m_bReact)return false;
	if(!this->m_bReactContextMenu)return false;
	
	SetMsgHandled(false);
	
	HWND hWnd = WindowFromDC(hDC);
	//if(hWnd)ScreenToClient(hWnd, &point);
	
	DPtoLP(hDC, &point, 1);
	
// 	if(!PtInRect(&pT->GetLastClientRect(), point))
// 	{
// 		return false;
// 	}

	POINT pt_screen=point;
	ScreenToClient(hWnd, &pt_screen);
	if(pT->GetFramePlot() && pT->GetFramePlot()->IsVirtualMode())pt_screen=pT->GetFramePlot()->ScaleVirtualPoint(pt_screen);
	if(!PtInRect(&pT->GetLastClientRect(), pt_screen))
	{
		return false;
	}
	
	bool needUpdate = false;
	needUpdate = pT->CDefaultHandler<CCloudHandler>::ContextMenu(hMenu, hDC, point) || needUpdate;
	
	return needUpdate;
}

template<typename PlotImplT>
bool	CCloudHandler<PlotImplT>::OnKeyDown(HDC hDC, UINT key)
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
	if(!this->m_bReact)return false;
	if(!this->m_bReactKeyDown)return false;

	SetMsgHandled(false);

	bool needUpdate = false;

	bool bContinue = true;;
	if(this->m_fcnPreKeyDown)
	{
		needUpdate = (*this->m_fcnPreKeyDown)(pT, hDC, key, this->m_pParaPreKeyDown, bContinue) || needUpdate;
		//if(bContinue)SetMsgHandled(false);
		if(!bContinue)return needUpdate;
	}
	needUpdate = pT->CDefaultHandler<CCloudHandler>::KeyDown(hDC, key) || needUpdate;
	if(this->m_fcnPostKeyDown)
	{
		needUpdate = (*this->m_fcnPostKeyDown)(pT, hDC, key, this->m_pParaPostKeyDown, bContinue) || needUpdate;
		if(bContinue)SetMsgHandled(false);
	}
	
	return needUpdate;
}

Declare_Namespace_End
