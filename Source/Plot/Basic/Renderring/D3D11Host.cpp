/*============================================================================*/
/*                  Step 2 1:1 D3D11 host window (internal)                    */
/*============================================================================*/
#include "D3D11Host.h"
#include "../../Wrapper/Chart.h"
#include "RenderFrameBuffer.h"
#include "RenderSwapChain.h"	/* [FIX S3-2] */

#include <windows.h>
#include <map>

Declare_Namespace_CChart

namespace {

typedef std::map<HWND, CChart *> HostMap;
typedef std::map<CChart *, HWND> RevMap;

HostMap  g_hostByHwnd;
RevMap   g_hostByChart;

/* [FIX RB-R3] reentrant CS guards both cross-window maps. Global object
   construction runs single-threaded at DLL load; zero ABI impact. */
struct HostLock
{
	CRITICAL_SECTION cs;
	HostLock()  { InitializeCriticalSection(&cs); }
	~HostLock() { DeleteCriticalSection(&cs); }
};
static HostLock g_hostLock;
struct HostAutoLock
{
	HostAutoLock()  { EnterCriticalSection(&g_hostLock.cs); }
	~HostAutoLock() { LeaveCriticalSection(&g_hostLock.cs); }
};

volatile long g_creates = 0;
volatile long g_destroys = 0;
volatile long g_paints = 0;
volatile long g_resizes = 0;

const TCHAR *HOST_CLASS = _T("ChartD3D11Host");
ATOM          g_hostAtom = 0;

LRESULT CALLBACK HostWndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	switch(msg)
	{
	case WM_PAINT:
	{
		PAINTSTRUCT ps;
		HDC hdc = BeginPaint(hWnd, &ps);
		/* [FIX RB-R3] resolve chart under lock, RELEASE before OnDraw:
		   OnDraw re-enters the swap-chain and host registries. */
		CChart *chart = D3D11HostGetChart(hWnd);
		if(chart && hdc)
		{
			RECT rc; GetClientRect(hWnd, &rc);
			chart->OnDraw(hdc, rc);   /* frame composite activates inside OnDraw */
			InterlockedIncrement(&g_paints);
		}
		EndPaint(hWnd, &ps);
		return 0;
	}
	case WM_SIZE:
		InterlockedIncrement(&g_resizes);
		/* [FIX S3-2] real ResizeBuffers on the dedicated host. */
		if(LOWORD(lParam) > 0 && HIWORD(lParam) > 0)
			RBSwapChainResize(hWnd, LOWORD(lParam), HIWORD(lParam));
		InvalidateRect(hWnd, 0, TRUE);
		return 0;
	case WM_ERASEBKGND:
		return 1;   /* chart paints its own background */
	case WM_DESTROY:
	{
		RBSwapChainDestroy(hWnd);	/* [FIX S3-2] */
		HostAutoLock lock;	/* [FIX RB-R3] */
		HostMap::iterator it = g_hostByHwnd.find(hWnd);
		if(it != g_hostByHwnd.end())
		{
			RevMap::iterator ri = g_hostByChart.find(it->second);
			if(ri != g_hostByChart.end())g_hostByChart.erase(ri);
			g_hostByHwnd.erase(it);
		}
		return 0;
	}
	default:
		return DefWindowProc(hWnd, msg, wParam, lParam);
	}
}

bool EnsureHostClassActual()
{
	if(g_hostAtom)return true;
	WNDCLASS wc;
	ZeroMemory(&wc, sizeof(wc));
	if(GetClassInfo(GetModuleHandle(0), HOST_CLASS, &wc))
	{
		g_hostAtom = (ATOM)1;
		return true;
	}
	wc.style = CS_HREDRAW | CS_VREDRAW | CS_DBLCLKS;
	wc.lpfnWndProc = HostWndProc;
	wc.hInstance = GetModuleHandle(0);
	wc.hCursor = LoadCursor(0, IDC_ARROW);
	wc.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH);
	wc.lpszClassName = HOST_CLASS;
	g_hostAtom = RegisterClass(&wc);
	return g_hostAtom != 0;
}

} /* anonymous namespace */

HWND D3D11HostCreate(CChart *chart, int width, int height, const TCHAR *title)
{
	if(!chart)return 0;
	if(!EnsureHostClassActual())return 0;
	if(width < 64)width = 640;
	if(height < 64)height = 480;
	if(!title)title = _T("CChart D3D11 Host");

	HWND hWnd = CreateWindowEx(0, HOST_CLASS, title,
		WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN | WS_CLIPSIBLINGS,
		CW_USEDEFAULT, CW_USEDEFAULT, width, height,
		0, 0, GetModuleHandle(0), 0);
	if(!hWnd)return 0;

	/* [FIX S3-2] opt-in via AttachD3D11Host; failure leaves Step1 BitBlt. */
	RBSwapChainCreate(hWnd, width, height);
	{
		HostAutoLock lock;	/* [FIX RB-R3] */
		g_hostByHwnd[hWnd] = chart;
		g_hostByChart[chart] = hWnd;
	}
	InterlockedIncrement(&g_creates);
	ShowWindow(hWnd, SW_SHOW);
	UpdateWindow(hWnd);
	return hWnd;
}

bool D3D11HostDestroy(CChart *chart)
{
	if(!chart)return false;
	HWND hWnd = D3D11HostGetHWND(chart);
	if(!hWnd)return false;
	RBSwapChainDestroy(hWnd);	/* [FIX S3-2] */
	DestroyWindow(hWnd);
	/* WM_DESTROY clears both maps; also clear defensively here. */
	{
		HostAutoLock lock;	/* [FIX RB-R3] */
		g_hostByHwnd.erase(hWnd);
		g_hostByChart.erase(chart);
	}
	InterlockedIncrement(&g_destroys);
	return true;
}

CChart *D3D11HostGetChart(HWND hWnd)
{
	HostAutoLock lock;	/* [FIX RB-R3] */
	HostMap::iterator it = g_hostByHwnd.find(hWnd);
	return (it == g_hostByHwnd.end()) ? 0 : it->second;
}

HWND D3D11HostGetHWND(CChart *chart)
{
	HostAutoLock lock;	/* [FIX RB-R3] */
	RevMap::iterator it = g_hostByChart.find(chart);
	return (it == g_hostByChart.end()) ? 0 : it->second;
}

int  D3D11HostGetCreates()  { return (int)InterlockedCompareExchange(&g_creates, 0, 0); }
int  D3D11HostGetDestroys() { return (int)InterlockedCompareExchange(&g_destroys, 0, 0); }
int  D3D11HostGetPaints()   { return (int)InterlockedCompareExchange(&g_paints, 0, 0); }
int  D3D11HostGetResizes()  { return (int)InterlockedCompareExchange(&g_resizes, 0, 0); }
void D3D11HostResetCounters()
{
	InterlockedExchange(&g_creates, 0);
	InterlockedExchange(&g_destroys, 0);
	InterlockedExchange(&g_paints, 0);
	InterlockedExchange(&g_resizes, 0);
}

Declare_Namespace_End
