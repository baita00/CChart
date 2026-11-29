/*============================================================================*/
/*                          P1 render backend skeleton                        */
/*  Internal header: NOT part of the exported / installed public API.          */
/*  ABI: only enum + free functions + a context object used by value locally.  */
/*============================================================================*/
#pragma once
#include <windows.h>
#include "../CChartNameSpace.h"

Declare_Namespace_CChart

/* [FIX RB-R2] shared D3D11 device singleton (internal free functions).
   All D3D11 feature modules (P2/P3/SwapChain) bind to ONE physical device.
   void* keeps d3d11.h out of this skeleton header. Zero ABI impact. */
bool  RBSharedD3D11Acquire(void **ppDevice, void **ppContext,
                           int *pFeatureLevel, int *pGeneration);
void  RBSharedD3D11Invalidate();
int   RBSharedD3D11Generation();

/* [FIX RB-1] backend identifiers. 0 is always the original GDI pipeline so
   default-constructed plots and legacy archives keep the exact same pixels. */
enum CChartRenderBackend
{
	kRenderBackendGDI    = 0,
	kRenderBackendD3D11  = 1,
	kRenderBackendGpuHw  = 4,	/* [GPUHW-P8A] */
	kRenderBackendCount  = 5
};

/* [FIX RB-1] process-level current backend, set by the RAII guard below.
   Static state: zero object-layout / vtable / exported-symbol change. */
int  RBGetCurrentBackend();
void RBSetCurrentBackend(int nBackend);

/* [FIX RB-1] RAII guard: set on draw entry, restore on scope exit. */
class CRenderBackendContext
{
public:
	explicit CRenderBackendContext(int nBackend) : m_nOld(RBGetCurrentBackend()) { RBSetCurrentBackend(nBackend); }
	~CRenderBackendContext() { RBSetCurrentBackend(m_nOld); }
private:
	int m_nOld;
};

/* [FIX RB-3] primitive dispatch probes: return true if a non-GDI backend
   consumed the call; false means caller must draw with the original GDI code. */
bool RBDrawFillRect(HDC hDC, const RECT &rect, COLORREF color);
bool RBDrawLine(HDC hDC, POINT pt1, POINT pt2, int style, int width, COLORREF cr);
bool RBDrawRectEdge(HDC hDC, const RECT &rect, COLORREF color, int nLineSize, int nLineStyle);

/* [DX-OPT-config] Process default renderer option.
   CCHART_RENDER_BACKEND = gdi|0 (default) or d3d11|directx|dx|1.
   Resolved once per process. Invalid values resolve to GDI. */
int  RBGetConfiguredBackend();
bool RBBackendUsable(int nBackend);
bool RBGpuHwAvailable();	/* [GPUHW-P8A] internal, not exported */
bool RBGpuHwPresentFrame(HWND hwnd, const void *topDownBgra, int w, int h);	/* [GPUHW-P8A] */

/* [GPUHW-P8B] machine-independent adapter preference, internal only. */
void RBSetGpuHwAdapterPolicy(int nPolicy);
int  RBGetGpuHwAdapterPolicy();
int  RBGpuHwSelectedAdapterIndex();
void RBSetDirectXUnavailableForTest(bool bUnavailable);	/* [DX-OPT-test] internal harness hook, not exported */

/* [DX-DRV-config] DirectX driver policy, internal only. */
enum CChartD3D11DriverPref
{
	kDXPrefAuto     = 0,
	kDXPrefHardware = 1,
	kDXPrefWarp     = 2
};
enum CChartRenderSelect
{
	kRenderSelectAuto     = 1,
	kRenderSelectHardware = 2,
	kRenderSelectWarp     = 3,
	kRenderSelectGpuHw    = 4	/* [GPUHW-P8A] */
};
enum CChartD3D11ActualDriver
{
	kDXActualHardware = 1,
	kDXActualWarp     = 5
};
int  RBGetD3D11DriverPreference();
void RBSetD3D11DriverPreference(int nPref);	/* [DX-DRV-test] internal hook, not exported */
int  RBD3D11ActualDriverType();	/* [DX-DRV-test] internal hook, not exported */
void *RBSharedD3D11DevicePtr();	/* [DX-DRV-test] internal hook, not exported */

Declare_Namespace_End
