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

#include "Global.h"
#include "Renderring/RenderActions.h"	/* [DX-P6C-include] */
using NsCChart::BitBltGuarded;	/* [DX-P6C-include] */
using NsCChart::StretchBltGuarded;	/* [DX-P6C-include] */
using NsCChart::AlphaBlendGuarded;	/* [DX-P6C-include] */
using NsCChart::PlgBltGuarded;	/* [DX-P6C-include] */
#include "PlotUtility.h"
#include "MyMemDC.h"

#include "PlotBasicImpl.h"

#include "PlotData/PlotData.h"

//#include "MyGdiPlus.h"
using namespace NsCChart;

/* [FIX RB-2] per-plot backend accessors (non-virtual, no ABI change) */
int	CPlotBasicImpl::GetRenderBackend() const
{
	return m_nRenderBackend;
}

void	CPlotBasicImpl::SetRenderBackend(int nBackend)
{
	if(nBackend < 0 || nBackend > kRenderSelectGpuHw)return;	/* [DX-DRV-set] [GPUHW-P8A] */
	if(nBackend == kRenderSelectHardware || nBackend == kRenderSelectWarp)
	{
		RBSetD3D11DriverPreference(nBackend == kRenderSelectHardware ? kDXPrefHardware : kDXPrefWarp);	/* [DX-DRV-set] */
		nBackend = kRenderBackendD3D11;
	}
	else if(nBackend == kRenderSelectAuto)RBSetD3D11DriverPreference(kDXPrefAuto);
	if(!RBBackendUsable(nBackend))nBackend = kRenderBackendGDI;	/* [DX-OPT-set] */
	m_nRenderBackend = nBackend;
}

CPlotBasicImpl::CPlotBasicImpl()
{
	m_bDoubleBuffer = true;

	m_bDirectRedraw = false;

	m_hWnd = 0;
	m_bRectConfined = false;
	SetRectEmpty(&m_rctConfined);
	m_nPlotID = -1;

	m_bForceUpdatePlotRect = true;
	SetRectEmpty(&m_rctLastClientRect);
	SetRectEmpty(&m_rctLastPlotRect);
	SetRectEmpty(&m_rctLastOriginClientRect);
	SetRectEmpty(&m_rctLastOriginPlotRect);
	SetRectEmpty(&m_rctLastAnotherClientRect);
	SetRectEmpty(&m_rctLastAnotherPlotRect);

	m_nVirtualWidth = GetSystemMetrics(SM_CXSCREEN);
	m_nVirtualHeight = GetSystemMetrics(SM_CYSCREEN);
	m_bVirtualShrink = false;
	m_bVirtualMode = false;
	m_nRenderBackend = kRenderBackendGDI;	/* [FIX RB-2] */
	{	/* [DX-OPT-default] process option; DirectX falls back to GDI */
		int configured = RBGetConfiguredBackend();
		m_nRenderBackend = RBBackendUsable(configured) ? configured : kRenderBackendGDI;	/* [DX-OPT-default] */
	}

	//
	//Reset();
#ifdef _DEBUG
	_TRACE(_T("The CPlotBasicImpl object is initilized.\n"));
#endif
}

CPlotBasicImpl::~CPlotBasicImpl()
{
}

void	CPlotBasicImpl::CopySettings(const CPlotBasicImpl *src)
{
	DECLARE_MEMBER_SET(DoubleBuffer, b);
	
	DECLARE_MEMBER_SET(DirectRedraw, b);
	DECLARE_MEMBER_SET(Wnd, h);
	DECLARE_MEMBER_SET(RectConfined, b);
	DECLARE_MEMBER_SET(PlotID, n);
	DECLARE_MEMBER_SET(ForceUpdatePlotRect, b);
	DECLARE_MEMBER_SET(LastClientRect, rct);
	DECLARE_MEMBER_SET(LastPlotRect, rct);
	DECLARE_MEMBER_SET(LastOriginClientRect, rct);
	DECLARE_MEMBER_SET(LastOriginPlotRect, rct);
	DECLARE_MEMBER_SET(LastAnotherClientRect, rct);
	DECLARE_MEMBER_SET(LastAnotherPlotRect, rct);
	
	DECLARE_MEMBER_SET(VirtualWidth, n);
	DECLARE_MEMBER_SET(VirtualHeight, n);
	DECLARE_MEMBER_SET(VirtualShrink, b);
	DECLARE_MEMBER_SET(VirtualMode, b);
	
	DECLARE_MEMBER_SET(Confined, rct);
}

void	CPlotBasicImpl::CopyAll(const CPlotBasicImpl *src)
{
	CopySettings(src);
}

void	CPlotBasicImpl::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForPlotBasicImpl);

	DECLARE_SERIAL_MEMBER(DoubleBuffer, b);
	
	DECLARE_SERIAL_MEMBER(DirectRedraw, b);
//	DECLARE_SERIAL_MEMBER(Wnd, h);
	DECLARE_SERIAL_MEMBER(RectConfined, b);
	DECLARE_SERIAL_MEMBER(PlotID, n);
	DECLARE_SERIAL_MEMBER(ForceUpdatePlotRect, b);
	DECLARE_SERIAL_MEMBER(LastClientRect, rct);
	DECLARE_SERIAL_MEMBER(LastPlotRect, rct);
	DECLARE_SERIAL_MEMBER(LastOriginClientRect, rct);
	DECLARE_SERIAL_MEMBER(LastOriginPlotRect, rct);
	DECLARE_SERIAL_MEMBER(LastAnotherClientRect, rct);
	DECLARE_SERIAL_MEMBER(LastAnotherPlotRect, rct);
	
	DECLARE_SERIAL_MEMBER(VirtualWidth, n);
	DECLARE_SERIAL_MEMBER(VirtualHeight, n);
	DECLARE_SERIAL_MEMBER(VirtualShrink, b);
	DECLARE_SERIAL_MEMBER(VirtualMode, b);
	
	DECLARE_SERIAL_MEMBER(Confined, rct);
}

void	CPlotBasicImpl::OnDraw()
{
	if(m_hWnd == 0)
	{
		CGlobal::SetLastError(_TEXT("Drawing without a window."));
		return;
	}
	OnDraw(m_hWnd);
}

void	CPlotBasicImpl::OnDraw( HWND hWnd )
{
	if(!IsWindow(hWnd))
	{
		CGlobal::SetLastError(_TEXT("Drawing object is not a valid window."));
		return;
	}
	
	RECT rect;
	if(!m_bRectConfined)GetClientRect(hWnd, &rect);
	else rect = m_rctConfined;
	
	HDC hDC = GetDC(hWnd);
	
	FinalDraw(hDC, rect);
	
	ReleaseDC(hWnd, hDC);
}

void	CPlotBasicImpl::OnDraw( HWND hWnd, const RECT &destRect )
{
	if(!IsWindow(hWnd))
	{
		CGlobal::SetLastError(_TEXT("Drawing object is not a valid window."));
		return;
	}
	HDC hDC = GetDC(hWnd);
	
	FinalDraw(hDC, destRect);
	
	ReleaseDC(hWnd, hDC);
}

void	CPlotBasicImpl::OnDraw(HDC hDC)
{
	RECT destRect;
	if(!m_bRectConfined)
	{
		GetClipBox(hDC, &destRect);
		if(!RectValid(destRect))GetClientRect(WindowFromDC(hDC), &destRect);
	}
	else destRect = m_rctConfined;
	
	FinalDraw(hDC, destRect);
}

void	CPlotBasicImpl::OnDraw(HDC hDC, const RECT &destRect)
{
	FinalDraw(hDC, destRect);
}

void	CPlotBasicImpl::Update(HDC hDC, const RECT &destRect)
{
	FinalDraw(hDC, destRect);
}

void	CPlotBasicImpl::VirtualDraw( HWND hWnd )
{
	if(!IsWindow(hWnd))
	{
		CGlobal::SetLastError(_TEXT("Drawing object is not a valid window."));
		return;
	}
	
	RECT rect;
	if(!m_bRectConfined)GetClientRect(hWnd, &rect);
	else rect = m_rctConfined;
	
	HDC hDC = GetDC(hWnd);
	
	VirtualDraw(hDC, rect);
	
	ReleaseDC(hWnd, hDC);
}

void	CPlotBasicImpl::VirtualDraw(HWND hWnd, const RECT &destRect)
{
	HDC hDC = GetDC(hWnd);
	VirtualDraw(hDC, destRect);
	ReleaseDC(hWnd, hDC);
}

void	CPlotBasicImpl::VirtualDraw(HDC hDC)
{
	RECT destRect;
	if(!m_bRectConfined)
	{
		GetClipBox(hDC, &destRect);
		if(!RectValid(destRect))GetClientRect(WindowFromDC(hDC), &destRect);
	}
	else destRect = m_rctConfined;
	
	VirtualDraw(hDC, destRect);
}

void	CPlotBasicImpl::VirtualDraw(HDC hDC, const RECT &destRect)
{
	VirtualFinalDraw(hDC, destRect);
}

void	CPlotBasicImpl::VirtualFinalDraw(HDC hDC, const RECT &destRect)
{
	RECT vDestRect = GetVirtualRect(destRect);
	
	HDC hMemDC = CreateCompatibleDC(hDC);
	HBITMAP hBm = CreateCompatibleBitmap(hDC, Width(vDestRect), Height(vDestRect));
	HBITMAP hOldBm = (HBITMAP)SelectObject(hMemDC, hBm);
	
	bool bDb = m_bDoubleBuffer;
	m_bDoubleBuffer = false;
	FinalDraw(hMemDC, vDestRect);
	m_bDoubleBuffer = bDb;
	
	SetStretchBltMode(hDC, HALFTONE);
	//SetStretchBltMode(hDC, STRETCH_ORSCANS);
	SetBrushOrgEx(hDC, 0, 0, NULL);
	
	if(!StretchBltGuarded(hDC, destRect.left, destRect.top, Width(destRect), Height(destRect), hMemDC, vDestRect.left, vDestRect.top, Width(vDestRect), Height(vDestRect), SRCCOPY)) StretchBlt(hDC, destRect.left, destRect.top, Width(destRect), Height(destRect), hMemDC, vDestRect.left, vDestRect.top, Width(vDestRect), Height(vDestRect), SRCCOPY) /* [DX-P6C-blt] */;
	
	hBm = (HBITMAP)SelectObject(hMemDC, hOldBm);
	DeleteObject(hBm);
	DeleteDC(hMemDC);
	
	// needed
	SetLastOriginClientRect(destRect);
	SetLastOriginPlotRect(ScaleOriginRect(m_rctLastPlotRect));
}

void	CPlotBasicImpl::OptionalDraw()
{
	if(m_hWnd == 0)
	{
		CGlobal::SetLastError(_TEXT("Drawing without a window."));
		return;
	}
	if(!IsWindow(m_hWnd))
	{
		CGlobal::SetLastError(_TEXT("Drawing object is not a valid window."));
		return;
	}
	if(IsVirtualMode())
	{
		VirtualDraw(m_hWnd);
	}
	else
	{
		if(IsDirectRedraw())
		{
			OnDraw(m_hWnd);
		}
		else
		{
			RECT rect = GetRealRect();
			InvalidateRect(m_hWnd, &rect, FALSE);
			//UpdateWindow(m_hWnd);
		}
	}
}

void	CPlotBasicImpl::OptionalDraw(HWND hWnd)
{
	m_hWnd = hWnd;
	OptionalDraw();
}

void	CPlotBasicImpl::OptionalDraw(HDC hDC)
{
	HWND hWnd = WindowFromDC(RestoreFromMemDC(hDC));
	OptionalDraw(hWnd);
}

RECT	CPlotBasicImpl::GetVirtualRect(const RECT &destRect)
{
	if(!m_bVirtualMode)return destRect;

	//RECT vDestRect = {destRect.left, destRect.top, destRect.left+m_nVirtualWidth, destRect.top+m_nVirtualHeight};
	RECT vDestRect = {0, 0, m_nVirtualWidth, m_nVirtualHeight};
	
	double ratioD = Width(destRect)/(double)Height(destRect);
	bool wide = ratioD>m_nVirtualWidth/(double)m_nVirtualHeight;
	if((m_bVirtualShrink&&wide) || (!m_bVirtualShrink&&!wide))
	{
		vDestRect.bottom = m_nVirtualWidth/ratioD;
	}
	else
	{
		vDestRect.right = m_nVirtualHeight*ratioD;
	}

	return vDestRect;
}

RECT	CPlotBasicImpl::GetVirtualRect()
{
	return m_rctLastClientRect;
}

double	CPlotBasicImpl::GetVirtualScale()
{
	if(!m_bVirtualMode || !RectValid(m_rctLastOriginClientRect) || !RectValid(m_rctLastClientRect))return 1.0;
	else return Width(m_rctLastOriginClientRect)/(double)Width(m_rctLastClientRect);
}

POINT	CPlotBasicImpl::ScaleVirtualPoint(const POINT &point)
{
	if(!m_bVirtualMode)return point;
	
	double scale = GetVirtualScale();
	POINT vPt;
	vPt.x = (point.x - m_rctLastOriginClientRect.left)/scale;
	vPt.y = (point.y - m_rctLastOriginClientRect.top)/scale;
	return vPt;
}

POINT	CPlotBasicImpl::ScaleOriginPoint(const POINT &point)
{
	if(!m_bVirtualMode)return point;
	
	double scale = GetVirtualScale();
	POINT oPt;
	oPt.x = point.x*scale + m_rctLastOriginClientRect.left;
	oPt.y = point.y*scale + m_rctLastOriginClientRect.top;
	return oPt;
}

RECT	CPlotBasicImpl::ScaleVirtualRect(const RECT &rect)
{
	if(!m_bVirtualMode)return rect;
	
	double scale = GetVirtualScale();
	RECT vRt;
	vRt.left = (rect.left - m_rctLastOriginClientRect.left)/scale;
	vRt.right = (rect.right - m_rctLastOriginClientRect.left)/scale;
	vRt.top = (rect.top - m_rctLastOriginClientRect.top)/scale;
	vRt.bottom = (rect.bottom - m_rctLastOriginClientRect.top)/scale;
	return vRt;
}

RECT	CPlotBasicImpl::ScaleOriginRect(const RECT &rect)
{
	if(!m_bVirtualMode)return rect;
	
	double scale = GetVirtualScale();
	RECT oRt;
	oRt.left = rect.left*scale + m_rctLastOriginClientRect.left;
	oRt.right = rect.right*scale + m_rctLastOriginClientRect.left;
	oRt.top = rect.top*scale + m_rctLastOriginClientRect.top;
	oRt.bottom = rect.bottom*scale + m_rctLastOriginClientRect.top;
	return oRt;
}


RECT	CPlotBasicImpl::GetConfineRect()
{
	if(!RectValid(m_rctConfined) && m_bRectConfined && IsWindow(m_hWnd))
	{
		RECT rect={0, 0, 0, 0};
		GetClientRect(m_hWnd, &rect);
		return rect;
	}
	return m_rctConfined;
}

void	CPlotBasicImpl::SetConfineRect(const RECT &rect)
{
	m_rctConfined = rect;
}

RECT	CPlotBasicImpl::GetRealRect(const HWND &hWnd)
{
	RECT rect = GetLastClientRect();
	if(RectValid(rect))return rect;

//	RECT rect;
	if(IsRectConfined())
	{
		rect = GetConfineRect();
		if(RectValid(rect))return rect;
	}

	GetClientRect(hWnd, &rect);
	return rect;
}

RECT	CPlotBasicImpl::GetRealRect()
{
	return GetRealRect(m_hWnd);
}

bool	CPlotBasicImpl::PtInDataRegion(HDC hDC, const POINT &point)
{
	RECT plotRect = GetLastPlotRect( );
	
	return PtInRect(&plotRect, point)==TRUE;
}
