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
#pragma warning(disable:4786)

#include "Handler.h"
#include "TitleHandler.h"
#include "AxesHandler.h"
#include "DataHandler.h"
#include "LegendHandler.h"
#include "PreferHandler.h"
#include "DefaultHandler.h"
#include "More/CommentsHandler.h"
#include "More/RangeManageHandler.h"
#include "More/OscilloScopeHandler.h"
#include "More/TooltipHandler.h"

#include "Handlers/Dialogs/DefPlotSettingDialogs.h"
#include "Handlers/Dialogs/DefAxisSettingDialogs.h"
#include "Handlers/Dialogs/DefDataSettingDialogs.h"
#include "Handlers/ContextMenu/DefContextMenu.h"

Declare_Namespace_CChart

template<class PlotImplT>
class	CXYHandler :	public CHandler,
						public CHandlerInteractive<PlotImplT>,
						public CTitleHandler<CXYHandler<PlotImplT> >,
						public CAxesHandler<CXYHandler<PlotImplT> >,
						public CDataHandler<CXYHandler<PlotImplT> >,
						public CLegendHandler<CXYHandler<PlotImplT> >,
						public CCommentsHandler<CXYHandler<PlotImplT> >,
						public CRangeManageHandler<CXYHandler<PlotImplT> >,
						public CDefaultHandler<CXYHandler<PlotImplT> >,
						public COscilloScopeHandler<CXYHandler<PlotImplT> >,
						public CTooltipHandler<CXYHandler<PlotImplT> >
{
public:
	DECLARE_CLASS_BASIC(CXYHandler<PlotImplT>);

	PlotImplT	*GetPlot();

	DECLARE_FIELD_BOOL_V(bool, SkipTitleHandler, b);
	DECLARE_FIELD_BOOL_V(bool, SkipAxesHandler, b);
	DECLARE_FIELD_BOOL_V(bool, SkipDataHandler, b);
	DECLARE_FIELD_BOOL_V(bool, SkipLegendHandler, b);
	DECLARE_FIELD_BOOL_V(bool, SkipCommentsHandler, b);
	DECLARE_FIELD_BOOL_V(bool, SkipRangeManagerHandler, b);
	DECLARE_FIELD_BOOL_V(bool, SkipDefaultHandler, b);
	DECLARE_FIELD_BOOL_V(bool, SkipOscilloHandler, b);
	DECLARE_FIELD_BOOL_V(bool, SkipTooltipHandler, b);
	DECLARE_FIELD_BOOL_V(bool, MouseMoveDZOnly, b);

public:
	virtual bool		OnLButtonDown( HDC hDC, POINT point, UINT ctrlKey );
	virtual bool		OnLButtonUp( HDC hDC, POINT point, UINT ctrlKey );
	virtual bool		OnLButtonDblClk( HDC hDC, POINT point, UINT ctrlKey );
	virtual bool		OnMouseMove( HDC hDC, POINT point, UINT ctrlKey );
	virtual bool		OnMouseLeave( HDC hDC, POINT point, UINT ctrlKey );
	virtual bool		OnMouseWheel( HDC hDC, POINT point, UINT ctrlKey );
	virtual bool		OnContextMenu( HMENU hMenu, HDC hDC, POINT point );
	virtual bool		OnKeyDown( HDC hDC, UINT key );
};

template<class PlotImplT>
CXYHandler<PlotImplT>::CXYHandler()
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);

	this->m_nOldRegionLBD = -1;
	this->m_nOldRegionMM = -1;

	this->m_bSkipTitleHandler = false;
	this->m_bSkipAxesHandler = false;
	this->m_bSkipDataHandler = false;
	this->m_bSkipLegendHandler = false;
	this->m_bSkipCommentsHandler = false;
	this->m_bSkipRangeManagerHandler = false;
	this->m_bSkipDefaultHandler = false;
	this->m_bSkipOscilloHandler = false;
	this->m_bSkipTooltipHandler = false;

	// [FIX] m_bMouseMoveDZOnly is declared on CXYHandler (added in the CPlotBasicImpl
	// back-reference refactor) and hides the inherited CRangeManageHandler flag. The
	// DECLARE_FIELD_BOOL_V macro does NOT initialize the member, so without this it
	// holds garbage and the OnMouseMove sub-handler gate (if(!IsMouseMoveDZOnly() && ...))
	// silently skips the Title/Axes/Data handlers -> no element highlights on hover.
	this->m_bMouseMoveDZOnly = false;
}

template<class PlotImplT>
CXYHandler<PlotImplT>::~CXYHandler()
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
}

template<class PlotImplT>
PlotImplT	*CXYHandler<PlotImplT>::GetPlot()
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
	return pT;
}

template<class PlotImplT>
void	CXYHandler<PlotImplT>::CopySettings(const CXYHandler *src)
{
	CHandler::CopySettings(src);
	this->m_vAS = src->m_vAS;
	DECLARE_MEMBER_SET(MouseMoveDZOnly, b);
	
	DECLARE_MEMBER_SET(SkipTitleHandler, b);
	DECLARE_MEMBER_SET(SkipAxesHandler, b);
	DECLARE_MEMBER_SET(SkipDataHandler, b);
	DECLARE_MEMBER_SET(SkipLegendHandler, b);
	DECLARE_MEMBER_SET(SkipCommentsHandler, b);
	DECLARE_MEMBER_SET(SkipRangeManagerHandler, b);
	DECLARE_MEMBER_SET(SkipDefaultHandler, b);
	DECLARE_MEMBER_SET(SkipOscilloHandler, b);
	DECLARE_MEMBER_SET(SkipTooltipHandler, b);
}

template<class PlotImplT>
void	CXYHandler<PlotImplT>::CopyAll(const CXYHandler *src)
{
	CopySettings(src);
}

template<class PlotImplT>
void	CXYHandler<PlotImplT>::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForXYHandler);
	CHandler::Serialize(ar);

	DECLARE_SERIAL_MEMBER(MouseMoveDZOnly, b);
	
	DECLARE_SERIAL_MEMBER(SkipTitleHandler, b);
	DECLARE_SERIAL_MEMBER(SkipAxesHandler, b);
	DECLARE_SERIAL_MEMBER(SkipDataHandler, b);
	DECLARE_SERIAL_MEMBER(SkipLegendHandler, b);
	DECLARE_SERIAL_MEMBER(SkipCommentsHandler, b);
	DECLARE_SERIAL_MEMBER(SkipRangeManagerHandler, b);
	DECLARE_SERIAL_MEMBER(SkipDefaultHandler, b);
	DECLARE_SERIAL_MEMBER(SkipOscilloHandler, b);
	DECLARE_SERIAL_MEMBER(SkipTooltipHandler, b);
}

template<class PlotImplT>
bool	CXYHandler<PlotImplT>::OnLButtonDown( HDC hDC, POINT point, UINT ctrlKey )
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
	if(!this->m_bReact)return false;
	if(!this->m_bReactLButtonDown)return false;

	if(pT->IsEmpty()) return false;
	if(pT->IsVirtualMode())point = pT->ScaleVirtualPoint(point);
	if(!PtInRect(&pT->GetLastClientRect(), point))return false;

	HWND hWnd = WindowFromDC(hDC);
	//if(!hWnd)return false;

	SetMsgHandled(false);
	
	if(hWnd)SetMyCapture(hWnd);
	
	bool needUpdate = false;
	
	DPtoLP( hDC, &point, 1);

	pT->EnterDZMode();

	bool bContinue = true;
	if(this->m_fcnPreLButtonDown)
	{
		needUpdate = (*this->m_fcnPreLButtonDown)(pT, hDC, point, ctrlKey, this->m_pParaPreLButtonDown, bContinue) || needUpdate ;
		//if(bContinue)SetMsgHandled(false);
		if(!bContinue)return needUpdate;
	}
	
	if(!this->m_bSkipRangeManagerHandler)needUpdate = pT->CRangeManageHandler<CXYHandler>::LButtonDown(hDC, point, ctrlKey) || needUpdate;
	if(!this->m_bSkipOscilloHandler)needUpdate = pT->COscilloScopeHandler<CXYHandler>::LButtonDown(hDC, point, ctrlKey) || needUpdate;
	if(!this->m_bSkipTitleHandler)needUpdate = pT->CTitleHandler<CXYHandler>::LButtonDown(hDC, point, ctrlKey) || needUpdate;
	if(!this->m_bSkipLegendHandler)needUpdate = pT->CLegendHandler<CXYHandler>::LButtonDown(hDC, point, ctrlKey) || needUpdate;
	if(!this->m_bSkipCommentsHandler)needUpdate = pT->CCommentsHandler<CXYHandler>::LButtonDown(hDC, point, ctrlKey) || needUpdate;
	if(!this->m_bSkipAxesHandler)needUpdate = pT->CAxesHandler<CXYHandler>::LButtonDown(hDC, point, ctrlKey) || needUpdate;
	if(!this->m_bSkipDataHandler)needUpdate = pT->CDataHandler<CXYHandler>::LButtonDown(hDC, point, ctrlKey) || needUpdate;
	if(!this->m_bSkipTooltipHandler)needUpdate = pT->CTooltipHandler<CXYHandler>::LButtonDown(hDC, point, ctrlKey) || needUpdate;
	if(!this->m_bSkipDefaultHandler)needUpdate = pT->CDefaultHandler<CXYHandler>::LButtonDown(hDC, point, ctrlKey) || needUpdate;
	if(this->m_fcnPostLButtonDown)
	{
		needUpdate = (*this->m_fcnPostLButtonDown)(pT, hDC, point, ctrlKey, this->m_pParaPostLButtonDown, bContinue) || needUpdate;
		if(bContinue)SetMsgHandled(false);
	}

	return needUpdate;
}

template<class PlotImplT>
bool	CXYHandler<PlotImplT>::OnLButtonUp( HDC hDC, POINT point, UINT ctrlKey )
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
	if(!this->m_bReact)return false;
	if(!this->m_bReactLButtonUp)return false;

	HWND hWnd = WindowFromDC(hDC);
	//if(!hWnd)return false;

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
	if(!this->m_bSkipRangeManagerHandler)needUpdate = pT->CRangeManageHandler<CXYHandler>::LButtonUp(hDC, point, ctrlKey) || needUpdate;
	if(!this->m_bSkipOscilloHandler)needUpdate = pT->COscilloScopeHandler<CXYHandler>::LButtonUp(hDC, point, ctrlKey) || needUpdate;
	if(!this->m_bSkipTitleHandler)needUpdate = pT->CTitleHandler<CXYHandler>::LButtonUp(hDC, point, ctrlKey) || needUpdate;
	if(!this->m_bSkipLegendHandler)needUpdate = pT->CLegendHandler<CXYHandler>::LButtonUp(hDC, point, ctrlKey) || needUpdate;
	if(!this->m_bSkipCommentsHandler)needUpdate = pT->CCommentsHandler<CXYHandler>::LButtonUp(hDC, point, ctrlKey) || needUpdate;
	if(!this->m_bSkipAxesHandler)needUpdate = pT->CAxesHandler<CXYHandler>::LButtonUp(hDC, point, ctrlKey) || needUpdate;
	if(!this->m_bSkipDataHandler)needUpdate = pT->CDataHandler<CXYHandler>::LButtonUp(hDC, point, ctrlKey) || needUpdate;
	if(!this->m_bSkipTooltipHandler)needUpdate = pT->CTooltipHandler<CXYHandler>::LButtonUp(hDC, point, ctrlKey) || needUpdate;
	if(!this->m_bSkipDefaultHandler)needUpdate = pT->CDefaultHandler<CXYHandler>::LButtonUp(hDC, point, ctrlKey) || needUpdate;
	if(this->m_fcnPostLButtonUp)
	{
		needUpdate = (*this->m_fcnPostLButtonUp)(pT, hDC, point, ctrlKey, this->m_pParaPostLButtonUp, bContinue) || needUpdate;
		if(bContinue)SetMsgHandled(false);
	}

	if(GetCapture())ReleaseCapture();
	ClipCursor(NULL);
	return needUpdate;
}

template<class PlotImplT>
bool	CXYHandler<PlotImplT>::OnLButtonDblClk( HDC hDC, POINT point, UINT ctrlKey )
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
	if(!this->m_bReact)return false;
	if(!this->m_bReactLButtonDblClk)return false;

	HWND hWnd = WindowFromDC(hDC);
	//if(!hWnd)return false;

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
	if(!this->m_bSkipRangeManagerHandler)needUpdate = pT->CRangeManageHandler<CXYHandler>::LButtonDblClk(hDC, point, ctrlKey) || needUpdate;
	if(!this->m_bSkipOscilloHandler)needUpdate = pT->COscilloScopeHandler<CXYHandler>::LButtonDblClk(hDC, point, ctrlKey) || needUpdate;
	if(!this->m_bSkipTitleHandler)needUpdate = pT->CTitleHandler<CXYHandler>::LButtonDblClk(hDC, point, ctrlKey) || needUpdate;
	if(!this->m_bSkipLegendHandler)needUpdate = pT->CLegendHandler<CXYHandler>::LButtonDblClk(hDC, point, ctrlKey) || needUpdate;
	if(!this->m_bSkipCommentsHandler)needUpdate = pT->CCommentsHandler<CXYHandler>::LButtonDblClk(hDC, point, ctrlKey) || needUpdate;
	if(!this->m_bSkipAxesHandler)needUpdate = pT->CAxesHandler<CXYHandler>::LButtonDblClk(hDC, point, ctrlKey) || needUpdate;
	if(!this->m_bSkipDataHandler)needUpdate = pT->CDataHandler<CXYHandler>::LButtonDblClk(hDC, point, ctrlKey) || needUpdate;
	if(!this->m_bSkipTooltipHandler)needUpdate = pT->CTooltipHandler<CXYHandler>::LButtonDblClk(hDC, point, ctrlKey) || needUpdate;
	if(!this->m_bSkipDefaultHandler)needUpdate = pT->CDefaultHandler<CXYHandler>::LButtonDblClk(hDC, point, ctrlKey) || needUpdate;
	if(this->m_fcnPostLButtonDblClk)
	{
		needUpdate = (*this->m_fcnPostLButtonDblClk)(pT, hDC, point, ctrlKey, this->m_pParaPostLButtonDblClk, bContinue) || needUpdate;
		if(bContinue)SetMsgHandled(false);
	}

	if(GetCapture())ReleaseCapture();
	ClipCursor(NULL);
	return needUpdate;
}

template<class PlotImplT>
bool	CXYHandler<PlotImplT>::OnMouseMove( HDC hDC, POINT point, UINT ctrlKey )
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
	if(!this->m_bReact)return false;
	if(!this->m_bReactMouseMove)return false;

	HWND hWnd = WindowFromDC(hDC);
	//if(!hWnd)return false;

	SetMsgHandled(false);

	DPtoLP( hDC, &point,1);

	if(pT->IsVirtualMode())point = pT->ScaleVirtualPoint(point);
	
	if(!PtInRect(&pT->GetLastClientRect(), point) || pT->IsEmpty())
	{
		return false;
	}

	if (this->m_bMouseTrack)     // 若允许 追踪，则。
	{
		TRACKMOUSEEVENT csTME;
		csTME.cbSize = sizeof (csTME);
		csTME.dwFlags = TME_LEAVE|TME_HOVER;
		csTME.hwndTrack = hWnd ;// 指定要 追踪 的窗口 
		csTME.dwHoverTime = 10;  // 鼠标在按钮上停留超过 10ms ，才认为状态为 HOVER
		::_TrackMouseEvent (&csTME); // 开启 Windows 的 WM_MOUSELEAVE ， WM_MOUSEHOVER 事件支持
		
		
		this->m_bMouseTrack=FALSE ;   // 若已经 追踪 ，则停止 追踪 
	}

	bool needUpdate = false;

	bool bContinue = true;
	
	if(this->m_fcnPreMouseMove)
	{
		needUpdate = (*this->m_fcnPreMouseMove)(pT, hDC, point, ctrlKey, this->m_pParaPreMouseMove, bContinue) || needUpdate;
		//if(bContinue)SetMsgHandled(false);
		if(!bContinue)return needUpdate;
	}
	if(!IsMouseMoveDZOnly() && !pT->IsRangeZoomming() && !pT->IsRangeZoomMode())
	{
		if(!this->m_bSkipRangeManagerHandler)needUpdate = pT->CRangeManageHandler<CXYHandler>::MouseMove(hDC, point, ctrlKey) || needUpdate;
		if(!this->m_bSkipOscilloHandler)needUpdate = pT->COscilloScopeHandler<CXYHandler>::MouseMove(hDC, point, ctrlKey) || needUpdate;
		if(!this->m_bSkipTitleHandler)needUpdate = pT->CTitleHandler<CXYHandler>::MouseMove(hDC, point, ctrlKey) || needUpdate;
		if(!this->m_bSkipLegendHandler)needUpdate = pT->CLegendHandler<CXYHandler>::MouseMove(hDC, point, ctrlKey) || needUpdate;
		if(!this->m_bSkipCommentsHandler)needUpdate = pT->CCommentsHandler<CXYHandler>::MouseMove(hDC, point, ctrlKey) || needUpdate;
		if(!this->m_bSkipAxesHandler)needUpdate = pT->CAxesHandler<CXYHandler>::MouseMove(hDC, point, ctrlKey) || needUpdate;
		if(!this->m_bSkipDataHandler)needUpdate = pT->CDataHandler<CXYHandler>::MouseMove(hDC, point, ctrlKey) || needUpdate;
		if(!this->m_bSkipTooltipHandler)needUpdate = pT->CTooltipHandler<CXYHandler>::MouseMove(hDC, point, ctrlKey) || needUpdate;
		if(!this->m_bSkipDefaultHandler)needUpdate = pT->CDefaultHandler<CXYHandler>::MouseMove(hDC, point, ctrlKey) || needUpdate;
	}
	else
	{
		needUpdate = pT->CRangeManageHandler<CXYHandler>::MouseMove(hDC, point, ctrlKey) || needUpdate;
	}

	if(this->m_fcnPostMouseMove)
	{
		needUpdate = (*this->m_fcnPostMouseMove)(pT, hDC, point, ctrlKey, this->m_pParaPostMouseMove, bContinue) || needUpdate;
		if(bContinue)SetMsgHandled(false);
	}

	return needUpdate;
}

template<class PlotImplT>
bool	CXYHandler<PlotImplT>::OnMouseLeave( HDC hDC, POINT point, UINT ctrlKey )
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
	if(!this->m_bReact)return false;
	if(!this->m_bReactMouseLeave)return false;

	HWND hWnd = WindowFromDC(hDC);
	//if(!hWnd)return false;

	bool needUpdate = false;

	bool bContinue = true;

	if(pT->IsVirtualMode())point = pT->ScaleVirtualPoint(point);

	if(this->m_fcnPreMouseLeave)
	{
		needUpdate = (*this->m_fcnPreMouseLeave)(pT, hDC, point, ctrlKey, this->m_pParaPreMouseLeave, bContinue) || needUpdate;
		//if(bContinue)SetMsgHandled(false);
		if(!bContinue)return needUpdate;
	}

	if(!this->m_bSkipTooltipHandler)needUpdate = pT->CTooltipHandler<CXYHandler>::MouseLeave(hDC, point, ctrlKey) || needUpdate;

	if(this->m_fcnPostMouseLeave)
	{
		needUpdate = (*this->m_fcnPostMouseLeave)(pT, hDC, point, ctrlKey, this->m_pParaPostMouseLeave, bContinue) || needUpdate;
		if(bContinue)SetMsgHandled(false);
	}

	this->m_bMouseTrack = true;

	return needUpdate;
}

template<class PlotImplT>
bool	CXYHandler<PlotImplT>::OnMouseWheel( HDC hDC, POINT point, UINT ctrlKey )
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
	if(!this->m_bReact)return false;
	if(!this->m_bReactMouseWheel)return false;
	
	if(pT->IsEmpty()) return false;
	if(pT->IsVirtualMode())point = pT->ScaleVirtualPoint(point);
	if(!PtInRect(&pT->GetLastClientRect(), point))return false;
	
	HWND hWnd = WindowFromDC(hDC);
	//if(!hWnd)return false;
	
	SetMsgHandled(false);
	
	bool needUpdate = false;
	
	DPtoLP( hDC, &point, 1);
	
	pT->EnterDZMode();
	
	bool bContinue = true;

	if(this->m_fcnPreMouseWheel)
	{
		needUpdate = (*this->m_fcnPreMouseWheel)(pT, hDC, point, ctrlKey, this->m_pParaPreMouseWheel, bContinue) || needUpdate;
		//if(bContinue)SetMsgHandled(false);
		if(!bContinue)return needUpdate;
	}
	
	if(!this->m_bSkipRangeManagerHandler)needUpdate = pT->CRangeManageHandler<CXYHandler>::MouseWheel(hDC, point, ctrlKey) || needUpdate;

	if(this->m_fcnPostMouseWheel)
	{
		needUpdate = (*this->m_fcnPostMouseWheel)(pT, hDC, point, ctrlKey, this->m_pParaPostMouseWheel, bContinue) || needUpdate;
		if(bContinue)SetMsgHandled(false);
	}

	return needUpdate;
}

template<class PlotImplT>
bool	CXYHandler<PlotImplT>::OnContextMenu( HMENU hMenu, HDC hDC, POINT point )
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
	if(!this->m_bReact)return false;
	if(!this->m_bReactContextMenu)return false;

	HWND hWnd = WindowFromDC(hDC);
	if(!hWnd)return false;

	SetMsgHandled(false);
	
	//HWND hWnd = WindowFromDC(hDC);
	//if(hWnd)ScreenToClient(hWnd, &point);
	
	DPtoLP(hDC, &point, 1);
//	if(pT->IsVirtualMode())point = pT->ScaleVirtualPoint(point);
	
	POINT pt_screen=point;
	ScreenToClient(hWnd, &pt_screen);
	if(pT->GetFramePlot() && pT->GetFramePlot()->IsVirtualMode())pt_screen=pT->GetFramePlot()->ScaleVirtualPoint(pt_screen);
	if(!PtInRect(&pT->GetLastClientRect(), pt_screen))
	{
		return false;
	}
	
	bool needUpdate = false;
	if(!this->m_bSkipDefaultHandler)needUpdate = pT->CDefaultHandler<CXYHandler>::ContextMenu(hMenu, hDC, point) || needUpdate;

	return needUpdate;
}

template<class PlotImplT>
bool	CXYHandler<PlotImplT>::OnKeyDown( HDC hDC, UINT key )
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
	if(!this->m_bReact)return false;
	if(!this->m_bReactKeyDown)return false;

	HWND hWnd = WindowFromDC(hDC);
	//if(!hWnd)return false;

	SetMsgHandled(false);

	bool needUpdate = false;

	bool bContinue = true;;
	if(this->m_fcnPreKeyDown)
	{
		needUpdate = (*this->m_fcnPreKeyDown)(pT, hDC, key, this->m_pParaPreKeyDown, bContinue) || needUpdate;
		//if(bContinue)SetMsgHandled(false);
		if(!bContinue)return needUpdate;
	}

	if(!this->m_bSkipRangeManagerHandler)needUpdate = pT->CRangeManageHandler<CXYHandler>::KeyDown(hDC, key) || needUpdate;
	if(!this->m_bSkipTitleHandler)needUpdate = pT->CTitleHandler<CXYHandler>::KeyDown(hDC, key) || needUpdate;
	if(!this->m_bSkipLegendHandler)needUpdate = pT->CLegendHandler<CXYHandler>::KeyDown(hDC, key) || needUpdate;
	if(!this->m_bSkipCommentsHandler)needUpdate = pT->CCommentsHandler<CXYHandler>::KeyDown(hDC, key) || needUpdate;
	if(!this->m_bSkipAxesHandler)needUpdate = pT->CAxesHandler<CXYHandler>::KeyDown(hDC, key) || needUpdate;
	if(!this->m_bSkipDataHandler)needUpdate = pT->CDataHandler<CXYHandler>::KeyDown(hDC, key) || needUpdate;
	if(!this->m_bSkipTooltipHandler)needUpdate = pT->CTooltipHandler<CXYHandler>::KeyDown(hDC, key) || needUpdate;
	if(!this->m_bSkipDefaultHandler)needUpdate = pT->CDefaultHandler<CXYHandler>::KeyDown(hDC, key) || needUpdate;

	if(this->m_fcnPostKeyDown)
	{
		needUpdate = (*this->m_fcnPostKeyDown)(pT, hDC, key, this->m_pParaPostKeyDown, bContinue) || needUpdate;
		if(bContinue)SetMsgHandled(false);
	}
	
	return needUpdate;
}

Declare_Namespace_End
