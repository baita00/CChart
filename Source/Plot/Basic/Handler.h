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

#include <windows.h>
#include <vector>
#include "MyString.h"
#include "CChartNameSpace.h"
#include "MyArchive.h"
/* [FIX HD1] CHandlerLockGuard calls CGlobal::MyLock/MyUnlock at class
   scope, so the complete CGlobal declaration must be visible here. */
#include "Global.h"

Declare_Namespace_CChart

/* [FIX HD1] CHandlerInteractive::Interactive() used a bare
   MyLock()/MyUnlock() pair.  A C++ exception thrown by any user
   callback (or by OptionalDraw) skipped MyUnlock() and permanently
   froze every other thread.  This scope guard makes the unlock
   unconditional, including during stack unwinding. */
class CHandlerLockGuard
{
public:
	CHandlerLockGuard(){ CGlobal::MyLock(); }
	~CHandlerLockGuard(){ CGlobal::MyUnlock(); }
private:
	CHandlerLockGuard(const CHandlerLockGuard &);
	CHandlerLockGuard &operator=(const CHandlerLockGuard &);
};


typedef bool	(FcnAddonMouseAction)(void *plot, HDC hDC, POINT point, UINT ctrlKey, void *para, bool &bContinue);
typedef bool	(FcnAddonKeyAction)(void *plot, HDC hDC, UINT key, void *para, bool &bContinue);

typedef void	(FcnAddPluginPopupMenu)(void *plot, HMENU addMenu, void *pPara );
typedef	int		(FcnInterpretPluginPopupMenu)(void *plot, HWND hWnd, int result, void *pPara );

#define Declare_Handler_Func(FunType, FunName)\
	protected:\
		FunType *m_fcnPre##FunName;\
		void	*m_pParaPre##FunName;\
		FunType *m_fcnPost##FunName;\
		void	*m_pParaPost##FunName;\
	public:\
		inline	FunType		*GetFcnPre##FunName() { return this->m_fcnPre##FunName; }\
		inline	void		SetFcnPre##FunName( FunType *action) {this->m_fcnPre##FunName = action;}\
		inline	void		SetFcnPre##FunName( FunType *action, void *para) {this->m_fcnPre##FunName = action; this->m_pParaPre##FunName = para;}\
		inline	void*		GetParaPre##FunName() { return this->m_pParaPre##FunName; }\
		inline	void		SetParaPre##FunName( void *para ){ this->m_pParaPre##FunName = para; }\
		\
		inline	FunType		*GetFcnPost##FunName() { return this->m_fcnPost##FunName; }\
		inline	void		SetFcnPost##FunName( FunType *action) {this->m_fcnPost##FunName = action;}\
		inline	void		SetFcnPost##FunName( FunType *action, void *para) {this->m_fcnPost##FunName = action; this->m_pParaPost##FunName = para;}\
		inline	void*		GetParaPost##FunName() { return this->m_pParaPost##FunName; }\
		inline	void		SetParaPost##FunName( void *para ){ this->m_pParaPost##FunName = para; }\


class	CHandler
{
public:
	DECLARE_CLASS_BASIC(CHandler);

protected:
	DECLARE_FIELD_BOOL_V(bool, MsgHandled, b);

	DECLARE_FIELD_BOOL_V(bool, React, b);
	DECLARE_FIELD_BOOL_V(bool, ReactLButtonDown, b);
	DECLARE_FIELD_BOOL_V(bool, ReactLButtonUp, b);
	DECLARE_FIELD_BOOL_V(bool, ReactLButtonDblClk, b);
	DECLARE_FIELD_BOOL_V(bool, ReactMouseMove, b);
	DECLARE_FIELD_BOOL_V(bool, ReactMouseLeave, b);
	DECLARE_FIELD_BOOL_V(bool, ReactMouseWheel, b);
	DECLARE_FIELD_BOOL_V(bool, ReactContextMenu, b);
	DECLARE_FIELD_BOOL_V(bool, ReactKeyDown, b);

	DECLARE_FIELD_BOOL_V(bool, ReactDirectDraw, b);
	/* [FIX HD9] Deprecated: no code reads this flag, but it occupies a
	   slot in the archive stream; keep it for archive compatibility. */
public:
	int		m_nOldRegionLBD, m_nOldRegionMM;

	bool	m_bMouseTrack;

	Declare_Handler_Func(FcnAddonMouseAction, LButtonDown);
	Declare_Handler_Func(FcnAddonMouseAction, LButtonUp);
	Declare_Handler_Func(FcnAddonMouseAction, LButtonDblClk);
	Declare_Handler_Func(FcnAddonMouseAction, MouseMove);
	Declare_Handler_Func(FcnAddonMouseAction, MouseLeave);
	Declare_Handler_Func(FcnAddonMouseAction, MouseWheel);
	Declare_Handler_Func(FcnAddonKeyAction, KeyDown);

public:
	// for the additional context menus
	bool							m_bPluginMenuOnly;
	FcnAddPluginPopupMenu			*m_fcnAddPluginMenu;
	FcnInterpretPluginPopupMenu		*m_fcnInterpretPluginMenu;
	void							*m_pParaAddPluginMenu;
	void							*m_pParaInterpretPluginMenu;

	bool							m_bContextMenu;

public:
	/* [FIX HD7] CopySettings/CopyAll copy the callback pointers AND
	   their void* para verbatim.  They are SHARED BY REFERENCE: CChart
	   does not own the context, so the caller must keep the source
	   context alive or call DetachCallbacks() on the copy before the
	   source is destroyed.  Inline => no new exported symbol. */
	inline	void	DetachCallbacks()
	{
		m_fcnPreLButtonDown = 0; m_pParaPreLButtonDown = 0;
		m_fcnPostLButtonDown = 0; m_pParaPostLButtonDown = 0;
		m_fcnPreLButtonUp = 0; m_pParaPreLButtonUp = 0;
		m_fcnPostLButtonUp = 0; m_pParaPostLButtonUp = 0;
		m_fcnPreLButtonDblClk = 0; m_pParaPreLButtonDblClk = 0;
		m_fcnPostLButtonDblClk = 0; m_pParaPostLButtonDblClk = 0;
		m_fcnPreMouseMove = 0; m_pParaPreMouseMove = 0;
		m_fcnPostMouseMove = 0; m_pParaPostMouseMove = 0;
		m_fcnPreMouseLeave = 0; m_pParaPreMouseLeave = 0;
		m_fcnPostMouseLeave = 0; m_pParaPostMouseLeave = 0;
		m_fcnPreMouseWheel = 0; m_pParaPreMouseWheel = 0;
		m_fcnPostMouseWheel = 0; m_pParaPostMouseWheel = 0;
		m_fcnPreKeyDown = 0; m_pParaPreKeyDown = 0;
		m_fcnPostKeyDown = 0; m_pParaPostKeyDown = 0;
		m_fcnAddPluginMenu = 0; m_fcnInterpretPluginMenu = 0;
		m_pParaAddPluginMenu = 0; m_pParaInterpretPluginMenu = 0;
	}

public:
	virtual bool		OnLButtonDown( HDC hDC, POINT point, UINT ctrlKey )=0;
	virtual bool		OnLButtonUp( HDC hDC, POINT point, UINT ctrlKey )=0;
	virtual bool		OnLButtonDblClk( HDC hDC, POINT point, UINT ctrlKey )=0;
	virtual bool		OnMouseMove( HDC hDC, POINT point, UINT ctrlKey )=0;
	virtual bool		OnMouseLeave( HDC hDC, POINT point, UINT ctrlKey )=0;
	virtual bool		OnMouseWheel( HDC hDC, POINT point, UINT ctrlKey )=0;
	virtual bool		OnContextMenu( HMENU hMenu, HDC hDC, POINT point )=0;
	virtual bool		OnKeyDown( HDC hDC, UINT key ) = 0;
public:
	virtual bool		OnLButtonDown( HWND hWnd, POINT point, UINT ctrlKey );
	virtual bool		OnLButtonUp( HWND hWnd, POINT point, UINT ctrlKey );
	virtual bool		OnLButtonDblClk( HWND hWnd, POINT point, UINT ctrlKey );
	virtual bool		OnMouseMove( HWND hWnd, POINT point, UINT ctrlKey );
	virtual bool		OnMouseLeave( HWND hWnd, POINT point, UINT ctrlKey );
	virtual bool		OnMouseWheel( HWND hWnd, POINT point, UINT ctrlKey );
	virtual bool		OnContextMenu( HMENU hMenu, HWND hWnd, POINT point );
	virtual bool		OnKeyDown( HWND hWnd, UINT key );
	
	virtual	bool		OnEvent(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);
	virtual	bool		OnEvent(HDC hDC, UINT message, WPARAM wParam, LPARAM lParam);
};

template<class PlotImplT>
class CHandlerInteractive
{
public:
	CHandlerInteractive()
	{
		this->m_bAutoRedraw = true;
	}
	virtual ~CHandlerInteractive()
	{

	}

protected:
	DECLARE_FIELD_BOOL_V(bool, AutoRedraw, b);

public:
	virtual	void		Interactive(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
	{
		PlotImplT *pT=static_cast<PlotImplT*>(this);
		if(!pT->GetPlot()->IsReact())return;
		/* [FIX HD1] RAII: MyUnlock() now runs on every exit path. */
		CHandlerLockGuard __hd1_lock;
		if(pT->OnEvent(hWnd, message, wParam, lParam))
		{
			if(this->m_bAutoRedraw)pT->GetPlot()->OptionalDraw(hWnd);
		}
	}

	virtual	void		Interactive(HDC hDC, UINT message, WPARAM wParam, LPARAM lParam)
	{
		PlotImplT *pT=static_cast<PlotImplT*>(this);
		if(!pT->GetPlot()->IsReact())return;
		/* [FIX HD1] RAII: MyUnlock() now runs on every exit path. */
		CHandlerLockGuard __hd1_lock;
		if(pT->OnEvent(hDC, message, wParam, lParam))
		{
			if(this->m_bAutoRedraw)pT->GetPlot()->OptionalDraw(hDC);
		}
	}
};

Declare_Namespace_End
