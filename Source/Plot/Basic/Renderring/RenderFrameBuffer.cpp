/*============================================================================*/
/*                    Step 1 frame-composite buffer (internal)                 */
/*============================================================================*/
#include "RenderFrameBuffer.h"
#include "RenderBackend.h"
#include "RenderSwapChain.h"	/* [FIX S3-1] */

#include <windows.h>

Declare_Namespace_CChart

namespace {

static volatile long g_rbFrameEnabled = 0;   /* opt-in, default OFF */
static volatile long g_rbFrameComposites = 0;
static volatile long g_rbFrameBlits = 0;
static volatile long g_rbFramePresents = 0;	/* [FIX S3-1] */

} /* anonymous namespace */

void RBFrameSetEnabled(bool bEnable)
{
	InterlockedExchange(&g_rbFrameEnabled, bEnable ? 1 : 0);
}

bool RBFrameGetEnabled()
{
	return InterlockedCompareExchange(&g_rbFrameEnabled, 0, 0) != 0;
}

int RBFrameGetComposites()
{
	return (int)InterlockedCompareExchange(&g_rbFrameComposites, 0, 0);
}

int RBFrameGetBlits()
{
	return (int)InterlockedCompareExchange(&g_rbFrameBlits, 0, 0);
}

int RBFrameGetPresents()
{
	return (int)InterlockedCompareExchange(&g_rbFramePresents, 0, 0);
}

void RBFrameResetCounters()
{
	InterlockedExchange(&g_rbFrameComposites, 0);
	InterlockedExchange(&g_rbFrameBlits, 0);
	InterlockedExchange(&g_rbFramePresents, 0);	/* [FIX S3-1] */
}

CRenderFrameComposite::CRenderFrameComposite(HDC hTarget, const RECT &rect)
	: m_hTarget(hTarget), m_hMem(0), m_hDraw(0), m_hBmp(0), m_hOld(0),
	  m_pBits(0),	/* [FIX S3-1] */
	  m_rect(rect), m_bActive(false)
{
	/* [GPUHW-P8A] GpuHw is always frame-composited; D3D11 keeps its opt-in. */
	int backend = RBGetCurrentBackend();
	if(!hTarget ||
	   !(backend == kRenderBackendGpuHw ||
	     (RBFrameGetEnabled() && backend == kRenderBackendD3D11)))
		return;
	LONG w = rect.right - rect.left;
	LONG h = rect.bottom - rect.top;
	if(w <= 0 || h <= 0)return;

	m_hMem = CreateCompatibleDC(hTarget);
	if(!m_hMem)return;

	BITMAPINFO bi;
	ZeroMemory(&bi, sizeof(bi));
	bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
	bi.bmiHeader.biWidth = w;
	bi.bmiHeader.biHeight = -h;   /* top-down: row 0 = top */
	bi.bmiHeader.biPlanes = 1;
	bi.bmiHeader.biBitCount = 32;
	bi.bmiHeader.biCompression = BI_RGB;

	void *bits = 0;
	m_hBmp = CreateDIBSection(m_hMem, &bi, DIB_RGB_COLORS, &bits, 0, 0);
	if(!m_hBmp || !bits)
	{
		if(m_hBmp)DeleteObject(m_hBmp);
		m_hBmp = 0;
		DeleteDC(m_hMem);
		m_hMem = 0;
		return;
	}

	m_hOld = (HBITMAP)SelectObject(m_hMem, m_hBmp);
	m_pBits = bits;	/* [FIX S3-1] */

	/* Seed the offscreen buffer with what is already on the target HDC, so
	   untouched regions and translucent primitives composite identically. */
	BitBlt(m_hMem, 0, 0, w, h, hTarget, rect.left, rect.top, SRCCOPY);

	m_hDraw = m_hMem;
	m_bActive = true;
	InterlockedIncrement(&g_rbFrameComposites);
}

CRenderFrameComposite::~CRenderFrameComposite()
{
	if(!m_bActive)return;

	GdiFlush();
	LONG w = m_rect.right - m_rect.left;
	LONG h = m_rect.bottom - m_rect.top;
	/* [FIX S3-1] Present the Step1 DIB through the dedicated host SwapChain.
	   Memory-DC callers (print/clipboard/probes) keep the GDI BitBlt path. */
	HWND hwnd = WindowFromDC(m_hTarget);
	bool presented = false;
	if(hwnd && m_pBits && RBGetCurrentBackend() == kRenderBackendGpuHw)
		presented = RBGpuHwPresentFrame(hwnd, m_pBits, (int)w, (int)h);	/* [GPUHW-P8A] */
	if(!presented && hwnd && m_pBits)
		presented = RBSwapChainPresentFrame(hwnd, m_pBits, (int)w, (int)h);
	if(presented)
		InterlockedIncrement(&g_rbFramePresents);
	else
	{
		BitBlt(m_hTarget, m_rect.left, m_rect.top, w, h, m_hMem, 0, 0, SRCCOPY);
		InterlockedIncrement(&g_rbFrameBlits);
	}

	if(m_hOld)
	{
		SelectObject(m_hMem, m_hOld);
		m_hOld = 0;
	}
	if(m_hBmp)
	{
		DeleteObject(m_hBmp);
		m_hBmp = 0;
	}
	if(m_hMem)
	{
		DeleteDC(m_hMem);
		m_hMem = 0;
	}
	m_hDraw = 0;
	m_bActive = false;
}

Declare_Namespace_End
