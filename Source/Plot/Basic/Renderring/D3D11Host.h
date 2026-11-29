/*============================================================================*/
/*                  Step 2 1:1 D3D11 host window (internal)                    */
/*  A dedicated per-chart HWND whose WndProc paints through CChart::OnDraw and */
/*  handles WM_SIZE / WM_ERASEBKGND. 1 HWND : 1 CChart, independent of the      */
/*  legacy 1:N ChartCtrl subclass. State is process-level static: zero class    */
/*  layout / vtable change. Step 3 will attach a SwapChain to this same HWND.   */
/*============================================================================*/
#pragma once
#include <windows.h>
#include "../CChartNameSpace.h"

Declare_Namespace_CChart

class CChart;  /* forward: avoid pulling the whole wrapper into the host header */

/* Create a 1:1 host window for 'chart'. Returns the HWND or 0 on failure.
   The chart's own Wnd is updated by the caller (CChart::AttachD3D11Host). */
HWND D3D11HostCreate(CChart *chart, int width, int height, const TCHAR *title);

/* Destroy a host previously created for 'chart'. Safe if none exists. */
bool D3D11HostDestroy(CChart *chart);

/* Reverse lookup (used by the WndProc and by runtime tests). */
CChart *D3D11HostGetChart(HWND hWnd);
HWND    D3D11HostGetHWND(CChart *chart);

/* Instrumentation for runtime verification. */
int  D3D11HostGetCreates();
int  D3D11HostGetDestroys();
int  D3D11HostGetPaints();
int  D3D11HostGetResizes();
void D3D11HostResetCounters();

Declare_Namespace_End
