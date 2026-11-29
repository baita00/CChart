/*============================================================================*/
/*                      P2 D3D11 render backend (internal)                     */
/*  Internal header: NOT part of the exported / installed public API.          */
/*  Only free functions; no exported symbols, no class layout / vtable change. */
/*============================================================================*/
#pragma once
#include <windows.h>
#include "../CChartNameSpace.h"

Declare_Namespace_CChart

/* Lazily create a WARP/hardware D3D11 device. Returns true if usable.
   Thread-safe; on failure every primitive returns false -> GDI fallback. */
bool RBD3D11Available();
void RBD3D11Shutdown();

/* [FIX RB-R1] device-lost recovery instrumentation (internal only).
   SimulateDeviceLoss forces the next entry to take the real recovery path. */
int  RBD3D11GetDeviceRebuilds();
void RBD3D11SimulateDeviceLoss();
/* [FIX RB-R2] shared-device singleton identity (internal only). */
void *RBD3D11DevicePtr();

/* P2 instrumentation: primitives consumed since last reset. Lets runtime tests
   prove that CChart::OnDraw actually activated the D3D11 backend. */
int  RBD3D11GetPrimitiveCalls();
void RBD3D11ResetCallCount();

/* Each primitive draws into an offscreen D3D11 texture, reads pixels back and
   alpha-blends them onto hDC at the requested device coordinates. Returns true
   when a non-GDI backend consumed the call; false means caller must use GDI. */
bool RBD3D11FillRect(HDC hDC, const RECT &rect, COLORREF color);
bool RBD3D11DrawLine(HDC hDC, POINT pt1, POINT pt2, int style, int width, COLORREF cr);
bool RBD3D11DrawRectEdge(HDC hDC, const RECT &rect, COLORREF color, int nLineSize, int nLineStyle);

Declare_Namespace_End
