/*============================================================================*/
/*                 Step 3 SwapChain direct presentation (internal)              */
/*  Binds an IDXGISwapChain to the dedicated Step2 HWND. The Step1 DIB frame is  */
/*  still rendered first; its pixels are uploaded once and Present()ed instead  */
/*  of the GDI BitBlt. Failure always falls back to the Step1 BitBlt path.       */
/*  Internal header only: no exported symbol, no class layout/vtable change.    */
/*============================================================================*/
#pragma once
#include <windows.h>
#include "../CChartNameSpace.h"

Declare_Namespace_CChart

/* Lifecycle: create/destroy one SwapChain per dedicated host HWND. */
bool RBSwapChainCreate(HWND hWnd, int width, int height);
void RBSwapChainDestroy(HWND hWnd);
void RBSwapChainShutdown();

/* [FIX RB-R1] device-lost recovery instrumentation (internal only). */
int  RBSwapChainGetDeviceRebuilds();
void RBSwapChainSimulateDeviceLoss();
/* [FIX RB-R2] shared-device singleton identity (internal only). */
void *RBSwapChainDevicePtr();

/* ResizeBuffers is called from the host WM_SIZE handler. */
bool RBSwapChainResize(HWND hWnd, int width, int height);

/* Upload the Step1 32bpp top-down DIB pixels (BGRX) to the back buffer and
   Present. Returns false when no SwapChain is bound so the caller can BitBlt. */
bool RBSwapChainPresentFrame(HWND hWnd, const void *bits, int width, int height);

/* Introspection for runtime tests. */
bool RBSwapChainIsActive(HWND hWnd);
bool RBSwapChainGetSize(HWND hWnd, int *width, int *height);
int  RBSwapChainGetLastNonBackground();
int  RBSwapChainGetCreates();
int  RBSwapChainGetDestroys();
int  RBSwapChainGetResizes();
int  RBSwapChainGetPresents();
void RBSwapChainResetCounters();

Declare_Namespace_End
