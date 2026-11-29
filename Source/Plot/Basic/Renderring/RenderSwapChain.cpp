/*============================================================================*/
/*                 Step 3 SwapChain direct presentation (internal)              */
/*============================================================================*/
#include "RenderSwapChain.h"

#include "RenderBackend.h"	/* [FIX RB-R2] shared device singleton */
#include <d3d11.h>
#include <dxgi.h>
#include <wrl/client.h>
#include <map>
#include <set>	/* [FIX RB-R1] */

#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "dxgi.lib")

Declare_Namespace_CChart

namespace {

using Microsoft::WRL::ComPtr;

struct SwapContext
{
	ComPtr<ID3D11Device>        dev;
	ComPtr<ID3D11DeviceContext> ctx;
	ComPtr<IDXGISwapChain>      swap;
	int  w;
	int  h;
	SwapContext() : w(0), h(0) {}
};

std::map<HWND, SwapContext> g_swaps;
ComPtr<ID3D11Device>        g_dev;
ComPtr<ID3D11DeviceContext> g_ctx;
int                         g_gen = -1;	/* [FIX RB-R2] bound device generation */

/* [FIX RB-R3] reentrant CS guards g_swaps / g_dev / g_ctx. Reentrancy is
   required because PresentFrame calls Resize on the same thread. */
struct SwapLock
{
	CRITICAL_SECTION cs;
	SwapLock()  { InitializeCriticalSection(&cs); }
	~SwapLock() { DeleteCriticalSection(&cs); }
};
static SwapLock g_swapLock;
struct SwapAutoLock
{
	SwapAutoLock()  { EnterCriticalSection(&g_swapLock.cs); }
	~SwapAutoLock() { LeaveCriticalSection(&g_swapLock.cs); }
};

volatile long g_creates  = 0;
volatile long g_destroys = 0;
volatile long g_resizes  = 0;
volatile long g_presents = 0;
int           g_lastNonBg = 0;
volatile long g_rebuilds = 0;		/* [FIX RB-R1] */
static bool   g_swapSimulateLost = false;	/* [FIX RB-R1] test hook */
/* [FIX RB-R1] explicit RBSwapChainDestroy must NOT be undone by the
   automatic rebuild; only device-lost drops may re-create a SwapChain. */
static std::set<HWND> g_noAutoRecreate;

/* [FIX RB-R1] every SwapContext owns a SwapChain created from g_dev, so
   none of them can survive a device rebuild. Drop them before resetting. */
static void DropLostSwapDevice()
{
	for(std::map<HWND, SwapContext>::iterator it = g_swaps.begin();
	    it != g_swaps.end(); ++it)
	{
		it->second.swap.Reset();
		it->second.ctx.Reset();
		it->second.dev.Reset();
	}
	g_swaps.clear();
	g_ctx.Reset();
	g_dev.Reset();
	g_swapSimulateLost = false;
	InterlockedIncrement(&g_rebuilds);
}

bool EnsureDevice()
{
	/* [FIX RB-R2] bind to the ONE shared device. The shared singleton has a
	   WARP->HARDWARE fallback, so SwapChain now matches P2/P3 driver policy.
	   [FIX RB-R1] keep the per-entry liveness probe + rebuild counter. */
	int curGen = RBSharedD3D11Generation();
	bool haveDev = g_dev && g_ctx;
	bool devLost = !haveDev || g_swapSimulateLost
	               || FAILED(g_dev->GetDeviceRemovedReason());
	if(haveDev && !devLost && g_gen == curGen)return true;
	if(haveDev && (devLost || g_gen != curGen))
	{
		if(devLost)RBSharedD3D11Invalidate();	/* [FIX RB-R2] */
		DropLostSwapDevice();
	}
	void *pDev = 0, *pCtx = 0; int feat = 0, gen = 0;
	if(!RBSharedD3D11Acquire(&pDev, &pCtx, &feat, &gen))return false;
	g_dev.Attach((ID3D11Device *)pDev);
	g_ctx.Attach((ID3D11DeviceContext *)pCtx);
	g_gen = gen;
	return true;
}

bool GetFactory(ComPtr<IDXGIFactory> &factory)
{
	ComPtr<IDXGIDevice>  dxgiDev;
	ComPtr<IDXGIAdapter> adapter;
	if(!g_dev)return false;
	HRESULT hr = g_dev->QueryInterface(dxgiDev.GetAddressOf());
	if(SUCCEEDED(hr))hr = dxgiDev->GetParent(__uuidof(IDXGIAdapter), (void **)adapter.GetAddressOf());
	if(SUCCEEDED(hr))hr = adapter->GetParent(__uuidof(IDXGIFactory), (void **)factory.GetAddressOf());
	return SUCCEEDED(hr);
}

} /* anonymous namespace */

bool RBSwapChainCreate(HWND hWnd, int width, int height)
{
	if(!hWnd || width <= 0 || height <= 0)return false;
	SwapAutoLock lock;	/* [FIX RB-R3] */
	if(g_swaps.find(hWnd) != g_swaps.end())return true;
	g_noAutoRecreate.erase(hWnd);	/* [FIX RB-R1] */
	if(!EnsureDevice())return false;

	RECT rc;
	if(GetClientRect(hWnd, &rc) && rc.right > rc.left && rc.bottom > rc.top)
	{
		width  = (int)(rc.right - rc.left);
		height = (int)(rc.bottom - rc.top);
	}

	ComPtr<IDXGIFactory> factory;
	if(!GetFactory(factory))return false;

	DXGI_SWAP_CHAIN_DESC scd;
	ZeroMemory(&scd, sizeof(scd));
	scd.BufferDesc.Width  = (UINT)width;
	scd.BufferDesc.Height = (UINT)height;
	scd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	scd.BufferDesc.RefreshRate.Numerator = 60;
	scd.BufferDesc.RefreshRate.Denominator = 1;
	scd.SampleDesc.Count = 1;
	scd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
	scd.BufferCount = 2;
	scd.OutputWindow = hWnd;
	scd.Windowed = TRUE;
	scd.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;

	ComPtr<IDXGISwapChain> swap;
	if(FAILED(factory->CreateSwapChain(g_dev.Get(), &scd, swap.GetAddressOf())))return false;

	SwapContext ctx;
	ctx.dev  = g_dev;
	ctx.ctx  = g_ctx;
	ctx.swap = swap;
	ctx.w    = width;
	ctx.h    = height;
	g_swaps[hWnd] = ctx;
	InterlockedIncrement(&g_creates);
	return true;
}

void RBSwapChainDestroy(HWND hWnd)
{
	g_noAutoRecreate.insert(hWnd);	/* [FIX RB-R1] */
	SwapAutoLock lock;	/* [FIX RB-R3] */
	std::map<HWND, SwapContext>::iterator it = g_swaps.find(hWnd);
	if(it == g_swaps.end())return;
	it->second.swap.Reset();
	it->second.ctx.Reset();
	it->second.dev.Reset();
	g_swaps.erase(it);
	InterlockedIncrement(&g_destroys);
}

void RBSwapChainShutdown()
{
	SwapAutoLock lock;	/* [FIX RB-R3] */
	g_swaps.clear();
	g_ctx.Reset();
	g_dev.Reset();
	g_gen = -1;	/* [FIX RB-R2] release shared ref */
	g_noAutoRecreate.clear();	/* [FIX RB-R1] */
	g_swapSimulateLost = false;	/* [FIX RB-R1] */
}

bool RBSwapChainResize(HWND hWnd, int width, int height)
{
	if(!hWnd || width <= 0 || height <= 0)return false;
	SwapAutoLock lock;	/* [FIX RB-R3] reentrant: called by PresentFrame */
	std::map<HWND, SwapContext>::iterator it = g_swaps.find(hWnd);
	if(it == g_swaps.end() || !it->second.swap)return false;
	if(it->second.w == width && it->second.h == height)return true;
	/* No back-buffer/RTV reference is kept between calls, so ResizeBuffers
	   never sees a live reference and returns 0x887A0001. */
	HRESULT hr = it->second.swap->ResizeBuffers(2, (UINT)width, (UINT)height,
		DXGI_FORMAT_R8G8B8A8_UNORM, 0);
	if(FAILED(hr))return false;
	it->second.w = width;
	it->second.h = height;
	InterlockedIncrement(&g_resizes);
	return true;
}

bool RBSwapChainPresentFrame(HWND hWnd, const void *bits, int width, int height)
{
	if(!hWnd || !bits || width <= 0 || height <= 0)return false;
	SwapAutoLock lock;	/* [FIX RB-R3] held across Resize (reentrant CS) */
	/* [FIX RB-R1] rebuild BEFORE taking an iterator, then recreate this
	   window's SwapChain if the rebuild dropped it. */
	if(!EnsureDevice())return false;
	if(g_swaps.find(hWnd) == g_swaps.end()
	   && g_noAutoRecreate.find(hWnd) == g_noAutoRecreate.end()
	   && !RBSwapChainCreate(hWnd, width, height))return false;
	std::map<HWND, SwapContext>::iterator it = g_swaps.find(hWnd);
	if(it == g_swaps.end() || !it->second.swap || !it->second.ctx)return false;
	if(!RBSwapChainResize(hWnd, width, height))return false;

	D3D11_TEXTURE2D_DESC sd;
	ZeroMemory(&sd, sizeof(sd));
	sd.Width = (UINT)width;
	sd.Height = (UINT)height;
	sd.MipLevels = 1;
	sd.ArraySize = 1;
	sd.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	sd.SampleDesc.Count = 1;
	sd.Usage = D3D11_USAGE_STAGING;
	sd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

	ComPtr<ID3D11Texture2D> staging;
	if(FAILED(it->second.dev->CreateTexture2D(&sd, 0, staging.GetAddressOf())))return false;

	D3D11_MAPPED_SUBRESOURCE mapped;
	ZeroMemory(&mapped, sizeof(mapped));
	if(FAILED(it->second.ctx->Map(staging.Get(), 0, D3D11_MAP_WRITE, 0, &mapped)))return false;

	const unsigned char *src = (const unsigned char *)bits;
	unsigned char *dst = (unsigned char *)mapped.pData;
	int nonBg = 0;
	for(int y = 0; y < height; ++y)
	{
		unsigned char *row = dst + (size_t)y * mapped.RowPitch;
		const unsigned char *srow = src + (size_t)y * (size_t)width * 4;
		for(int x = 0; x < width; ++x)
		{
			unsigned char b = srow[x * 4 + 0];
			unsigned char g = srow[x * 4 + 1];
			unsigned char r = srow[x * 4 + 2];
			row[x * 4 + 0] = r;
			row[x * 4 + 1] = g;
			row[x * 4 + 2] = b;
			row[x * 4 + 3] = 255;
			if(r < 250 || g < 250 || b < 250)++nonBg;
		}
	}
	it->second.ctx->Unmap(staging.Get(), 0);

	ComPtr<ID3D11Texture2D> back;
	if(FAILED(it->second.swap->GetBuffer(0, __uuidof(ID3D11Texture2D),
		(void **)back.GetAddressOf())))return false;
	it->second.ctx->CopyResource(back.Get(), staging.Get());
	back.Reset();   /* mandatory before ResizeBuffers on a later frame */

	if(FAILED(it->second.swap->Present(1, 0)))return false;
	g_lastNonBg = nonBg;
	InterlockedIncrement(&g_presents);
	return true;
}

bool RBSwapChainIsActive(HWND hWnd)
{
	SwapAutoLock lock;	/* [FIX RB-R3] */
	std::map<HWND, SwapContext>::iterator it = g_swaps.find(hWnd);
	return it != g_swaps.end() && it->second.swap != 0;
}

bool RBSwapChainGetSize(HWND hWnd, int *width, int *height)
{
	SwapAutoLock lock;	/* [FIX RB-R3] */
	std::map<HWND, SwapContext>::iterator it = g_swaps.find(hWnd);
	if(it == g_swaps.end())return false;
	if(width)*width = it->second.w;
	if(height)*height = it->second.h;
	return true;
}

int  RBSwapChainGetLastNonBackground() { SwapAutoLock lock; return g_lastNonBg; }	/* [FIX RB-R3] */
int  RBSwapChainGetCreates()  { return (int)InterlockedCompareExchange(&g_creates, 0, 0); }
int  RBSwapChainGetDestroys() { return (int)InterlockedCompareExchange(&g_destroys, 0, 0); }
int  RBSwapChainGetResizes()  { return (int)InterlockedCompareExchange(&g_resizes, 0, 0); }
int  RBSwapChainGetPresents() { return (int)InterlockedCompareExchange(&g_presents, 0, 0); }
void RBSwapChainResetCounters()
{
	InterlockedExchange(&g_creates, 0);
	InterlockedExchange(&g_destroys, 0);
	InterlockedExchange(&g_resizes, 0);
	InterlockedExchange(&g_presents, 0);
	g_lastNonBg = 0;
}

/* [FIX RB-R1] force the shared swap device into the lost state. */
void RBSwapChainSimulateDeviceLoss()
{
	SwapAutoLock lock;
	if(g_dev)g_swapSimulateLost = true;
}

int RBSwapChainGetDeviceRebuilds()
{
	return (int)InterlockedCompareExchange(&g_rebuilds, 0, 0);
}

/* [FIX RB-R2] device identity for the singleton test (internal only). */
void *RBSwapChainDevicePtr()
{
	return g_dev ? (void *)g_dev.Get() : 0;
}

Declare_Namespace_End
