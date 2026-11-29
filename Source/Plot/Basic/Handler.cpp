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

#include "Handler.h"

#include <windowsx.h>
#include <commctrl.h>

using namespace NsCChart;

#define WM_MOUSEWHEEL 0x020A
#define WHEEL_DELTA                     120
#define GET_WHEEL_DELTA_WPARAM(wParam)  ((short)HIWORD(wParam))
#define GET_KEYSTATE_WPARAM(wParam)     (LOWORD(wParam))

/* [FIX HD5] The fine-grained ReactXxx setters were only honoured by
   derived handlers that happened to test them.  Gate each message
   once, here in the base dispatch, before any virtual call.  No line
   comment inside the macro body: a trailing backslash plus // would
   swallow the continuation. */
#define HD5_REACT_GATE(msg) \
	switch(msg) \
	{ \
	case WM_LBUTTONDOWN: if(!this->m_bReactLButtonDown)return false; break; \
	case WM_LBUTTONUP: if(!this->m_bReactLButtonUp)return false; break; \
	case WM_LBUTTONDBLCLK: if(!this->m_bReactLButtonDblClk)return false; break; \
	case WM_MOUSEMOVE: if(!this->m_bReactMouseMove)return false; break; \
	case WM_MOUSELEAVE: if(!this->m_bReactMouseLeave)return false; break; \
	case WM_MOUSEWHEEL: if(!this->m_bReactMouseWheel)return false; break; \
	case WM_CONTEXTMENU: if(!this->m_bReactContextMenu)return false; break; \
	case WM_KEYDOWN: if(!this->m_bReactKeyDown)return false; break; \
	default: break; \
	}

CHandler::CHandler()
{
	SetDefaults();
}

CHandler::~CHandler()
{

}

void	CHandler::SetDefaults()
{
	m_bMsgHandled = false;

	m_bReact = true;
	m_bReactLButtonDown = true;
	m_bReactLButtonUp = true;
	m_bReactLButtonDblClk = true;
	m_bReactMouseMove = true;
	m_bReactMouseLeave = true;   // [FIX Y6] was missing: uninit 0xCD serialized as 205, reader bool extraction fails
	m_bReactMouseWheel = true;
	m_bReactContextMenu = true;
	m_bReactKeyDown = true;

	m_bReactDirectDraw = false;

	m_bMouseTrack = true;

	m_nOldRegionLBD = -1;
	m_nOldRegionMM = -1;
	
	// User functions
	m_fcnPreMouseMove = 0;
	m_pParaPreMouseMove = 0;

	m_fcnPreMouseLeave = 0;
	m_pParaPreMouseLeave = 0;

	m_fcnPreMouseWheel = 0;
	m_pParaPreMouseWheel = 0;
	
	m_fcnPreLButtonDown = 0;
	m_pParaPreLButtonDown = 0;
	
	m_fcnPreLButtonUp = 0;
	m_pParaPreLButtonUp = 0;
	
	m_fcnPreLButtonDblClk = 0;
	m_pParaPreLButtonDblClk = 0;
	
	m_fcnPreKeyDown = 0;
	m_pParaPreKeyDown = 0;
	
	m_fcnPostMouseMove = 0;
	m_pParaPostMouseMove = 0;

	m_fcnPostMouseLeave = 0;
	m_pParaPostMouseLeave = 0;

	m_fcnPostMouseWheel = 0;
	m_pParaPostMouseWheel = 0;
	
	m_fcnPostLButtonDown = 0;
	m_pParaPostLButtonDown = 0;
	
	m_fcnPostLButtonUp = 0;
	m_pParaPostLButtonUp = 0;
	
	m_fcnPostLButtonDblClk = 0;
	m_pParaPostLButtonDblClk = 0;
	
	m_fcnPostKeyDown = 0;
	m_pParaPostKeyDown = 0;

	m_bPluginMenuOnly = false;
	m_fcnAddPluginMenu = 0;
	m_fcnInterpretPluginMenu = 0;
	m_pParaAddPluginMenu = 0;
	m_pParaInterpretPluginMenu = 0;

	m_bContextMenu = true;

}

void	CHandler::CopySettings(const CHandler *src)
{
	/* [FIX HD7] Never copy per-event transient state. */
	m_bMsgHandled = false;
	
	DECLARE_MEMBER_SET(React, b);
	DECLARE_MEMBER_SET(ReactLButtonDown, b);
	DECLARE_MEMBER_SET(ReactLButtonUp, b);
	DECLARE_MEMBER_SET(ReactLButtonDblClk, b);
	DECLARE_MEMBER_SET(ReactMouseMove, b);
	DECLARE_MEMBER_SET(ReactMouseLeave, b);
	DECLARE_MEMBER_SET(ReactMouseWheel, b);
	DECLARE_MEMBER_SET(ReactContextMenu, b);
	DECLARE_MEMBER_SET(ReactKeyDown, b);
	
	DECLARE_MEMBER_SET(ReactDirectDraw, b);
	/* [FIX HD7] Reset hover regions on the copy. */
	m_nOldRegionLBD = -1;
	m_nOldRegionMM = -1;
	
	DECLARE_MEMBER_SET(MouseTrack, b);
	
	/* [FIX HD7] Everything below is a callback pointer + void* para.
	   They are shared with the SOURCE by reference (CChart cannot deep
	   copy a user context).  See DetachCallbacks() in Handler.h. */
	DECLARE_MEMBER_SET(PreLButtonDown, fcn);
	DECLARE_MEMBER_SET(PreLButtonDown, pPara);
	DECLARE_MEMBER_SET(PostLButtonDown, fcn);
	DECLARE_MEMBER_SET(PostLButtonDown, pPara);
	DECLARE_MEMBER_SET(PreLButtonUp, fcn);
	DECLARE_MEMBER_SET(PreLButtonUp, pPara);
	DECLARE_MEMBER_SET(PostLButtonUp, fcn);
	DECLARE_MEMBER_SET(PostLButtonUp, pPara);
	DECLARE_MEMBER_SET(PreLButtonDblClk, fcn);
	DECLARE_MEMBER_SET(PreLButtonDblClk, pPara);
	DECLARE_MEMBER_SET(PostLButtonDblClk, fcn);
	DECLARE_MEMBER_SET(PostLButtonDblClk, pPara);
	DECLARE_MEMBER_SET(PreMouseMove, fcn);
	DECLARE_MEMBER_SET(PreMouseMove, pPara);
	DECLARE_MEMBER_SET(PostMouseMove, fcn);
	DECLARE_MEMBER_SET(PostMouseMove, pPara);
	DECLARE_MEMBER_SET(PreMouseLeave, fcn);
	DECLARE_MEMBER_SET(PreMouseLeave, pPara);
	DECLARE_MEMBER_SET(PostMouseLeave, fcn);
	DECLARE_MEMBER_SET(PostMouseLeave, pPara);
	DECLARE_MEMBER_SET(PreMouseWheel, fcn);
	DECLARE_MEMBER_SET(PreMouseWheel, pPara);
	DECLARE_MEMBER_SET(PostMouseWheel, fcn);
	DECLARE_MEMBER_SET(PostMouseWheel, pPara);
	DECLARE_MEMBER_SET(PreKeyDown, fcn);
	DECLARE_MEMBER_SET(PreKeyDown, pPara);
	DECLARE_MEMBER_SET(PostKeyDown, fcn);
	DECLARE_MEMBER_SET(PostKeyDown, pPara);

	DECLARE_MEMBER_SET(PluginMenuOnly, b);
	DECLARE_MEMBER_SET(AddPluginMenu, fcn);
	DECLARE_MEMBER_SET(AddPluginMenu, pPara);
	DECLARE_MEMBER_SET(InterpretPluginMenu, fcn);
	DECLARE_MEMBER_SET(InterpretPluginMenu, pPara);
	
	DECLARE_MEMBER_SET(ContextMenu, b);
}

void	CHandler::CopyAll(const CHandler *src)
{
	CopySettings(src);
}

void	CHandler::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForHandler);

	/* [FIX HD6] MsgHandled is a per-event transient flag.  Keep its
	   archive slot (layout compatibility) but never restore it. */
	if(ar.IsStoreing()) ar << m_bMsgHandled;
	else { bool dummy = false; ar >> dummy; m_bMsgHandled = false; }
	
	DECLARE_SERIAL_MEMBER(React, b);
	DECLARE_SERIAL_MEMBER(ReactLButtonDown, b);
	DECLARE_SERIAL_MEMBER(ReactLButtonUp, b);
	DECLARE_SERIAL_MEMBER(ReactLButtonDblClk, b);
	DECLARE_SERIAL_MEMBER(ReactMouseMove, b);
	DECLARE_SERIAL_MEMBER(ReactMouseLeave, b);
	DECLARE_SERIAL_MEMBER(ReactMouseWheel, b);
	DECLARE_SERIAL_MEMBER(ReactContextMenu, b);
	DECLARE_SERIAL_MEMBER(ReactKeyDown, b);
	
	DECLARE_SERIAL_MEMBER(ReactDirectDraw, b);
	/* [FIX HD6] Mouse-hover region ids are transient too. */
	if(ar.IsStoreing()) { ar << m_nOldRegionLBD; ar << m_nOldRegionMM; }
	else { int dummy = 0; ar >> dummy; ar >> dummy;
	       m_nOldRegionLBD = -1; m_nOldRegionMM = -1; }
	
	DECLARE_SERIAL_MEMBER(MouseTrack, b);

	DECLARE_SERIAL_MEMBER(PluginMenuOnly, b);
	DECLARE_SERIAL_MEMBER(ContextMenu, b);
}

bool	CHandler::OnLButtonDown( HWND hWnd, POINT point, UINT ctrlKey )
{
	if(!m_bReact)return false;

	HDC hDC = GetDC(hWnd); 
	/* [FIX HD9] GetDC() may return NULL on a destroyed/locked window. */
	if(!hDC)return false;
	bool ret = OnLButtonDown(hDC, point, ctrlKey); 
	ReleaseDC(hWnd, hDC); 
	return ret;
}
bool	CHandler::OnLButtonUp( HWND hWnd, POINT point, UINT ctrlKey )
{
	if(!m_bReact)return false;

	HDC hDC = GetDC(hWnd);
	/* [FIX HD9] GetDC() may return NULL on a destroyed/locked window. */
	if(!hDC)return false;
	bool ret = OnLButtonUp(hDC, point, ctrlKey);
	ReleaseDC(hWnd, hDC);
	return ret;
}
bool	CHandler::OnLButtonDblClk( HWND hWnd, POINT point, UINT ctrlKey )
{
	if(!m_bReact)return false;

	HDC hDC = GetDC(hWnd);
	/* [FIX HD9] GetDC() may return NULL on a destroyed/locked window. */
	if(!hDC)return false;
	bool ret = OnLButtonDblClk(hDC, point, ctrlKey);
	ReleaseDC(hWnd, hDC);
	return ret;
}
bool	CHandler::OnMouseMove( HWND hWnd, POINT point, UINT ctrlKey )
{
	if(!m_bReact)return false;

	HDC hDC = GetDC(hWnd);
	/* [FIX HD9] GetDC() may return NULL on a destroyed/locked window. */
	if(!hDC)return false;
	bool ret = OnMouseMove(hDC, point, ctrlKey);
	ReleaseDC(hWnd, hDC);
	return ret;
}
bool	CHandler::OnMouseLeave( HWND hWnd, POINT point, UINT ctrlKey )
{
	if(!m_bReact)return false;

	HDC hDC = GetDC(hWnd);
	/* [FIX HD9] GetDC() may return NULL on a destroyed/locked window. */
	if(!hDC)return false;
	bool ret = OnMouseLeave(hDC, point, ctrlKey);
	ReleaseDC(hWnd, hDC);
	return ret;
}
bool	CHandler::OnMouseWheel( HWND hWnd, POINT point, UINT ctrlKey )
{
	if(!m_bReact)return false;
	
	HDC hDC = GetDC(hWnd);
	/* [FIX HD9] GetDC() may return NULL on a destroyed/locked window. */
	if(!hDC)return false;
	bool ret = OnMouseWheel(hDC, point, ctrlKey);
	ReleaseDC(hWnd, hDC);
	return ret;
}
bool	CHandler::OnContextMenu( HMENU hMenu, HWND hWnd, POINT point )
{
	if(!m_bReact)return false;

	HDC hDC = GetDC(hWnd);
	/* [FIX HD9] GetDC() may return NULL on a destroyed/locked window. */
	if(!hDC)return false;
	bool ret = OnContextMenu(hMenu, hDC, point);
	ReleaseDC(hWnd, hDC);
	return ret;
}
bool	CHandler::OnKeyDown( HWND hWnd, UINT key )
{
	if(!m_bReact)return false;

	HDC hDC = GetDC(hWnd);
	/* [FIX HD9] GetDC() may return NULL on a destroyed/locked window. */
	if(!hDC)return false;
	bool ret = OnKeyDown(hDC, key);
	ReleaseDC(hWnd, hDC);
	return ret;
}

bool	CHandler::OnEvent(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	if(!m_bReact)return false;
	HD5_REACT_GATE(message);

	POINT	point;
	//point.x = LOWORD(lParam);
	//point.y = HIWORD(lParam);
	point.x = GET_X_LPARAM(lParam);
	point.y = GET_Y_LPARAM(lParam);
	UINT	ctrlKey = (UINT)wParam;
	UINT	key = (UINT)wParam;
	
	switch(message)
	{
	case WM_LBUTTONDOWN:
		return OnLButtonDown(hWnd, point, ctrlKey);
	case WM_LBUTTONUP:
		return OnLButtonUp(hWnd, point, ctrlKey);
	case WM_LBUTTONDBLCLK:
		return OnLButtonDblClk(hWnd, point, ctrlKey);
	case WM_MOUSEMOVE:
		return OnMouseMove(hWnd, point, ctrlKey);
	case WM_MOUSELEAVE:
		return OnMouseLeave(hWnd, point, ctrlKey);
	case WM_MOUSEWHEEL:
		::ScreenToClient(hWnd, &point);
		return OnMouseWheel(hWnd, point, ctrlKey);
	case WM_CONTEXTMENU:
		return OnContextMenu(NULL, hWnd, point);
	case WM_KEYDOWN:
		return OnKeyDown(hWnd, key);
	case WM_SIZE:
		/* [FIX HD9] WndProc never forwards WM_SIZE and CChart::OnEvent
		   has no such case; return false in all three tables. */
		return false;
	default:
		return false;
	}
}

bool	CHandler::OnEvent(HDC hDC, UINT message, WPARAM wParam, LPARAM lParam)
{
	if(!m_bReact)return false;
	HD5_REACT_GATE(message);
	
	POINT	point;
	//point.x = LOWORD(lParam);
	//point.y = HIWORD(lParam);
	point.x = GET_X_LPARAM(lParam);
	point.y = GET_Y_LPARAM(lParam);
	UINT	ctrlKey = (UINT)wParam;
	UINT	key = (UINT)wParam;
	
	switch(message)
	{
	case WM_LBUTTONDOWN:
		return OnLButtonDown(hDC, point, ctrlKey);
	case WM_LBUTTONUP:
		return OnLButtonUp(hDC, point, ctrlKey);
	case WM_LBUTTONDBLCLK:
		return OnLButtonDblClk(hDC, point, ctrlKey);
	case WM_MOUSEMOVE:
		return OnMouseMove(hDC, point, ctrlKey);
	case WM_MOUSELEAVE:
		return OnMouseLeave(hDC, point, ctrlKey);
	case WM_MOUSEWHEEL:
	{
		/* [FIX HD3] WindowFromDC() is NULL for memory/printer DCs.
		   Braces are mandatory: a case label may not jump over the
		   initialisation of hWheelWnd (C2360/C2361). */
		HWND hWheelWnd = WindowFromDC(hDC);
		if(hWheelWnd)::ScreenToClient(hWheelWnd, &point);
		return OnMouseWheel(hDC, point, ctrlKey);
	}
	case WM_CONTEXTMENU:
		return OnContextMenu(NULL, hDC, point);
	case WM_KEYDOWN:
		return OnKeyDown(hDC, key);
	case WM_SIZE:
		/* [FIX HD9] WndProc never forwards WM_SIZE and CChart::OnEvent
		   has no such case; return false in all three tables. */
		return false;
	default:
		return false;
	}
}
