/*============================================================================*/
/*                      P2 D3D11 render backend (internal)                     */
/*  Draws three primitives into an offscreen D3D11 texture, reads them back    */
/*  and blends the result onto the caller's HDC. GDI is always the default;    */
/*  any failure makes the primitive return false and the caller falls back.   */
/*============================================================================*/
#include "RenderBackendD3D11.h"
#include "RenderBackend.h"	/* [FIX RB-R2] shared device singleton */

#include <windows.h>
#include <d3d11.h>
#include <d3d11_1.h>
#include <d3dcommon.h>
#include <d3dcompiler.h>
#include <wrl/client.h>
#include <cstring>
#include <cmath>

#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "dxgi.lib")
#pragma comment(lib, "d3dcompiler.lib")

using Microsoft::WRL::ComPtr;

Declare_Namespace_CChart

namespace {

/* [FIX RB-R2] ONE process-wide D3D11 device. Never freed (no static
   destruction race). Acquire hands out an AddRef'd dev/ctx; Invalidate
   drops the device and bumps the generation so every module can rebind. */
struct Shared11
{
	ComPtr<ID3D11Device>            dev;
	ComPtr<ID3D11DeviceContext>     ctx;
	D3D_FEATURE_LEVEL               feat;
	int                             generation;
	int                             driverType;	/* [DX-DRV-state] D3D_DRIVER_TYPE */
	Shared11() : feat(D3D_FEATURE_LEVEL_9_1), generation(0), driverType(0) {}
};
static Shared11 *g_shared11 = 0;
static Shared11 *GetShared11()
{
	if(!g_shared11)g_shared11 = new Shared11();
	return g_shared11;
}

struct D3DState
{
	ComPtr<ID3D11Device>            dev;
	ComPtr<ID3D11DeviceContext>     ctx;
	ComPtr<ID3D11DeviceContext1>    ctx1;
	D3D_FEATURE_LEVEL               feat;
	bool                            tried;
	bool                            ok;
	bool                            simulateLost;	/* [FIX RB-R1] test hook */
	int                             gen;	/* [FIX RB-R2] bound device generation */
	D3DState() : feat(D3D_FEATURE_LEVEL_9_1), tried(false), ok(false),
	            simulateLost(false), gen(-1) {}
};

/* process-wide singleton; pointer is never freed so no static-destruction race */
D3DState *g_pD3D = 0;

/* P2 instrumentation: number of primitives consumed by the D3D11 backend.
   Lets runtime tests prove that OnDraw actually activated the backend. */
static volatile long g_nPrimitiveCalls = 0;
static volatile long g_nRebuilds = 0;	/* [FIX RB-R1] */

D3DState *GetState()
{
	if(g_pD3D)return g_pD3D;
	D3DState *s = new D3DState();
	g_pD3D = s;
	return s;
}

struct Vtx { float x, y; };

ComPtr<ID3D11VertexShader>      g_vs;
ComPtr<ID3D11PixelShader>       g_psSolid;
ComPtr<ID3D11InputLayout>       g_layout;
ComPtr<ID3D11Buffer>            g_constColor;   /* PS cbuffer: float4 color */

static const char *VS_SRC =
	"struct VI { float2 p : POSITION; };"
	"float4 main(VI i) : SV_POSITION { return float4(i.p, 0.0f, 1.0f); }";

static const char *PS_SOLID_SRC =
	"cbuffer CB : register(b0) { float4 clr; };"
	"float4 main() : SV_TARGET { return clr; }";

bool CompileAndCreateShaders(D3DState *s)
{
	ComPtr<ID3DBlob> vsb, psb, err;
	HRESULT hr = D3DCompile(VS_SRC, strlen(VS_SRC), 0, 0, 0, "main", "vs_4_0", 0, 0,
		vsb.GetAddressOf(), err.GetAddressOf());
	if(FAILED(hr) || !vsb)return false;
	hr = D3DCompile(PS_SOLID_SRC, strlen(PS_SOLID_SRC), 0, 0, 0, "main", "ps_4_0", 0, 0,
		psb.GetAddressOf(), err.GetAddressOf());
	if(FAILED(hr) || !psb)return false;

	hr = s->dev->CreateVertexShader(vsb->GetBufferPointer(), vsb->GetBufferSize(), 0, g_vs.GetAddressOf());
	if(FAILED(hr))return false;
	hr = s->dev->CreatePixelShader(psb->GetBufferPointer(), psb->GetBufferSize(), 0, g_psSolid.GetAddressOf());
	if(FAILED(hr))return false;

	D3D11_INPUT_ELEMENT_DESC ie = { "POSITION", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 };
	hr = s->dev->CreateInputLayout(&ie, 1, vsb->GetBufferPointer(), vsb->GetBufferSize(), g_layout.GetAddressOf());
	if(FAILED(hr))return false;

	D3D11_BUFFER_DESC cb = {};
	cb.Usage = D3D11_USAGE_DEFAULT; cb.ByteWidth = 16; cb.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
	hr = s->dev->CreateBuffer(&cb, 0, g_constColor.GetAddressOf());
	if(FAILED(hr))return false;
	return true;
}

bool EnsureDevice()
{
	D3DState *s = GetState();
	/* [FIX RB-R2] bind to the ONE shared device; [FIX RB-R1] keep the
	   per-entry liveness probe and the module-local rebuild counter. */
	if(s->tried && s->ok)
	{
		HRESULT reason = (s->dev && !s->simulateLost)
			? s->dev->GetDeviceRemovedReason() : E_FAIL;
		if(SUCCEEDED(reason) && s->gen == RBSharedD3D11Generation() && RBSharedD3D11DevicePtr())return true;	/* [DX-DRV-shared-check] */
		if(FAILED(reason))
		{
			InterlockedIncrement(&g_nRebuilds);
			RBSharedD3D11Invalidate();	/* [FIX RB-R2] drop shared device */
		}
		s->simulateLost = false;
		g_vs.Reset(); g_psSolid.Reset(); g_layout.Reset(); g_constColor.Reset();
		s->dev.Reset(); s->ctx.Reset(); s->ctx1.Reset();
		s->tried = false; s->ok = false;
	}
	else if(s->tried)
	{
		/* [DX-DRV-retry] a driver-policy change invalidates the shared device;
		   retry even if the previous creation failed. */
		if(s->gen == RBSharedD3D11Generation() && RBSharedD3D11DevicePtr())return s->ok;
		g_vs.Reset(); g_psSolid.Reset(); g_layout.Reset(); g_constColor.Reset();
		s->dev.Reset(); s->ctx.Reset(); s->ctx1.Reset();
		s->tried = false; s->ok = false;
	}
	s->tried = true;

	void *pDev = 0, *pCtx = 0; int feat = 0, gen = 0;
	if(!RBSharedD3D11Acquire(&pDev, &pCtx, &feat, &gen))return false;
	s->dev.Attach((ID3D11Device *)pDev);
	s->ctx.Attach((ID3D11DeviceContext *)pCtx);
	s->feat = (D3D_FEATURE_LEVEL)feat;
	s->gen = gen;
	s->ctx.As(&s->ctx1);   /* needed for ClearView(scissor) */
	if(!CompileAndCreateShaders(s))return false;
	s->ok = true;
	return true;
}

/* Create a CPU-writable offscreen texture sized w x h. */
bool MakeTexture(D3DState *s, UINT w, UINT h, ComPtr<ID3D11Texture2D> &tex,
	ComPtr<ID3D11RenderTargetView> &rtv, D3D11_TEXTURE2D_DESC &descOut)
{
	D3D11_TEXTURE2D_DESC td = {};
	td.Width = w ? w : 1; td.Height = h ? h : 1;
	td.MipLevels = 1; td.ArraySize = 1;
	td.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	td.SampleDesc.Count = 1; td.SampleDesc.Quality = 0;
	td.Usage = D3D11_USAGE_DEFAULT;
	td.BindFlags = D3D11_BIND_RENDER_TARGET;
	HRESULT hr = s->dev->CreateTexture2D(&td, 0, tex.GetAddressOf());
	if(FAILED(hr))return false;
	hr = s->dev->CreateRenderTargetView(tex.Get(), 0, rtv.GetAddressOf());
	if(FAILED(hr))return false;
	td.Usage = D3D11_USAGE_STAGING; td.BindFlags = 0; td.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
	descOut = td;
	return true;
}

/* Read a render-target texture into a freshly allocated RGBA buffer (row-major,
   tightly packed w*4 bytes per row). Caller owns *ppPixels. */
bool ReadTexture(D3DState *s, ID3D11Texture2D *tex, const D3D11_TEXTURE2D_DESC &stagingDesc,
	UINT w, UINT h, unsigned char **ppPixels)
{
	ComPtr<ID3D11Texture2D> staging;
	HRESULT hr = s->dev->CreateTexture2D(&stagingDesc, 0, staging.GetAddressOf());
	if(FAILED(hr))return false;
	s->ctx->CopyResource(staging.Get(), tex);
	D3D11_MAPPED_SUBRESOURCE ms = {};
	hr = s->ctx->Map(staging.Get(), 0, D3D11_MAP_READ, 0, &ms);
	if(FAILED(hr))return false;
	unsigned char *out = new unsigned char[(size_t)w * h * 4];
	const unsigned char *src = (const unsigned char *)ms.pData;
	for(UINT y = 0; y < h; ++y)
		memcpy(out + (size_t)y * w * 4, src + (size_t)y * ms.RowPitch, (size_t)w * 4);
	s->ctx->Unmap(staging.Get(), 0);
	*ppPixels = out;
	return true;
}

/* COLORREF (0x00BBGGRR) -> RGBA float4 for the D3D pipeline. */
void ColorRefToRGBA(COLORREF cr, float rgba[4])
{
	rgba[0] = (float)GetRValue(cr) / 255.0f;
	rgba[1] = (float)GetGValue(cr) / 255.0f;
	rgba[2] = (float)GetBValue(cr) / 255.0f;
	rgba[3] = 1.0f;
}

/* Build a 32bpp DIB section from a tightly-packed RGBA buffer, then alpha-blend
   it onto hDC at (xDst,yDst). Uses only GDI (no GDI+ dependency). */
bool BlendRGBAToHDC(HDC hDC, int xDst, int yDst, UINT w, UINT h, const unsigned char *rgba)
{
	if(!hDC || !w || !h || !rgba)return false;
	HDC mem = CreateCompatibleDC(hDC);
	if(!mem)return false;

	BITMAPINFO bi = {};
	bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
	bi.bmiHeader.biWidth = (LONG)w;
	bi.bmiHeader.biHeight = -(LONG)h;   /* top-down so row 0 = top */
	bi.bmiHeader.biPlanes = 1;
	bi.bmiHeader.biBitCount = 32;
	bi.bmiHeader.biCompression = BI_RGB;

	void *bits = 0;
	HBITMAP hbmp = CreateDIBSection(mem, &bi, DIB_RGB_COLORS, &bits, 0, 0);
	if(!hbmp || !bits) { if(hbmp)DeleteObject(hbmp); DeleteDC(mem); return false; }

	HBITMAP old = (HBITMAP)SelectObject(mem, hbmp);
	/* DIB 32bpp is BGRA in memory; our buffer is RGBA -> swap R/B. */
	unsigned char *dst = (unsigned char *)bits;
	for(size_t i = 0; i < (size_t)w * h; ++i) {
		dst[i*4+0] = rgba[i*4+2]; /* B */
		dst[i*4+1] = rgba[i*4+1]; /* G */
		dst[i*4+2] = rgba[i*4+0]; /* R */
		dst[i*4+3] = rgba[i*4+3]; /* A */
	}
	GdiFlush();

	BLENDFUNCTION bf = {};
	bf.BlendOp = AC_SRC_OVER;
	bf.SourceConstantAlpha = 255;
	bf.AlphaFormat = AC_SRC_ALPHA;
	BOOL ok = AlphaBlend(hDC, xDst, yDst, (int)w, (int)h, mem, 0, 0, (int)w, (int)h, bf);

	SelectObject(mem, old);
	DeleteObject(hbmp);
	DeleteDC(mem);
	return ok ? true : false;
}

} /* anonymous namespace */

/* [DX-DRV-state] process-wide DirectX driver preference.  Pure file-static
   state: no class layout, vtable, export table or archive-slot change. */
static volatile long g_rbD3D11DriverPref = kDXPrefAuto;

int RBGetD3D11DriverPreference()
{
	int pref = (int)InterlockedCompareExchange(&g_rbD3D11DriverPref, kDXPrefAuto, kDXPrefAuto);
	return (pref == kDXPrefHardware || pref == kDXPrefWarp) ? pref : kDXPrefAuto;
}

void RBSetD3D11DriverPreference(int nPref)
{
	if(nPref != kDXPrefHardware && nPref != kDXPrefWarp)nPref = kDXPrefAuto;
	long old = InterlockedExchange(&g_rbD3D11DriverPref, (long)nPref);
	if(old != (long)nPref)RBSharedD3D11Invalidate();	/* [DX-DRV-invalidate] */
}

int RBD3D11ActualDriverType()
{
	Shared11 *sh = GetShared11();
	return sh->dev ? sh->driverType : -1;
}

void *RBSharedD3D11DevicePtr()
{
	Shared11 *sh = GetShared11();
	return sh->dev ? (void *)sh->dev.Get() : 0;
}

/* [DX-DRV-create] driver policy: auto keeps legacy WARP->HARDWARE;
   hardware and warp are explicit single-driver modes. */
bool RBSharedD3D11Acquire(void **ppDevice, void **ppContext,
                          int *pFeatureLevel, int *pGeneration)
{
	Shared11 *sh = GetShared11();
	if(!sh->dev || FAILED(sh->dev->GetDeviceRemovedReason()))
	{
		sh->dev.Reset(); sh->ctx.Reset();
		D3D_FEATURE_LEVEL levels[] = {
			D3D_FEATURE_LEVEL_11_0, D3D_FEATURE_LEVEL_10_1,
			D3D_FEATURE_LEVEL_10_0, D3D_FEATURE_LEVEL_9_3,
			D3D_FEATURE_LEVEL_9_1
		};
		D3D_FEATURE_LEVEL featOut = D3D_FEATURE_LEVEL_9_1;
		int pref = RBGetD3D11DriverPreference();
		D3D_DRIVER_TYPE first = (pref == kDXPrefHardware)
			? D3D_DRIVER_TYPE_HARDWARE : D3D_DRIVER_TYPE_WARP;
		D3D_DRIVER_TYPE second = (pref == kDXPrefAuto)
			? D3D_DRIVER_TYPE_HARDWARE : first;
		D3D_DRIVER_TYPE used = first;
		HRESULT hr = D3D11CreateDevice(0, first, 0, 0, levels,
			(UINT)(sizeof(levels)/sizeof(levels[0])), D3D11_SDK_VERSION,
			sh->dev.GetAddressOf(), &featOut, sh->ctx.GetAddressOf());
		if(FAILED(hr) && pref == kDXPrefAuto)
		{
			used = second;
			hr = D3D11CreateDevice(0, second, 0, 0, levels,
				(UINT)(sizeof(levels)/sizeof(levels[0])), D3D11_SDK_VERSION,
				sh->dev.GetAddressOf(), &featOut, sh->ctx.GetAddressOf());
		}
		if(FAILED(hr))return false;
		sh->feat = featOut;
		sh->driverType = (int)used;	/* [DX-DRV-actual] */
		++sh->generation;
	}
	if(ppDevice) { *ppDevice = sh->dev.Get(); sh->dev->AddRef(); }
	if(ppContext) { *ppContext = sh->ctx.Get(); sh->ctx->AddRef(); }
	if(pFeatureLevel)*pFeatureLevel = (int)sh->feat;
	if(pGeneration)*pGeneration = sh->generation;
	return true;
}

void RBSharedD3D11Invalidate()
{
	Shared11 *sh = GetShared11();
	sh->dev.Reset(); sh->ctx.Reset();
}

int RBSharedD3D11Generation()
{
	return GetShared11()->generation;
}

bool RBD3D11Available()
{
	return EnsureDevice();
}

int RBD3D11GetPrimitiveCalls()
{
	return (int)g_nPrimitiveCalls;
}

void RBD3D11ResetCallCount()
{
	g_nPrimitiveCalls = 0;
}

/* [FIX RB-R1] force the next EnsureDevice to observe a dead device. */
void RBD3D11SimulateDeviceLoss()
{
	D3DState *s = GetState();
	if(s->tried && s->ok)s->simulateLost = true;
}

int RBD3D11GetDeviceRebuilds()
{
	return (int)InterlockedCompareExchange(&g_nRebuilds, 0, 0);
}

/* [FIX RB-R2] device identity for the singleton test (internal only). */
void *RBD3D11DevicePtr()
{
	D3DState *s = GetState();
	return s->dev ? (void *)s->dev.Get() : 0;
}

void RBD3D11Shutdown()
{
	/* [FIX RB-R2] release this module's device ref via the state dtor;
	   the shared singleton intentionally stays alive for other modules. */
	g_vs.Reset(); g_psSolid.Reset(); g_layout.Reset(); g_constColor.Reset();
	if(g_pD3D) {
		g_pD3D->dev.Reset(); g_pD3D->ctx.Reset(); g_pD3D->ctx1.Reset();
		delete g_pD3D; g_pD3D = 0;   /* next call lazily recreates */
	}
}

bool RBD3D11FillRect(HDC hDC, const RECT &rect, COLORREF color)
{
	if(!EnsureDevice())return false;
	++g_nPrimitiveCalls;
	LONG l = rect.left, t = rect.top, r = rect.right, b = rect.bottom;
	if(r <= l || b <= t)return false;
	UINT w = (UINT)(r - l), h = (UINT)(b - t);

	ComPtr<ID3D11Texture2D> tex;
	ComPtr<ID3D11RenderTargetView> rtv;
	D3D11_TEXTURE2D_DESC sd = {};
	if(!MakeTexture(GetState(), w, h, tex, rtv, sd))return false;

	float rgba[4]; ColorRefToRGBA(color, rgba);
	float clear[4] = { rgba[0], rgba[1], rgba[2], rgba[3] };
	GetState()->ctx->ClearRenderTargetView(rtv.Get(), clear);

	unsigned char *pixels = 0;
	if(!ReadTexture(GetState(), tex.Get(), sd, w, h, &pixels))return false;
	bool ok = BlendRGBAToHDC(hDC, l, t, w, h, pixels);
	delete[] pixels;
	return ok;
}

bool RBD3D11DrawLine(HDC hDC, POINT pt1, POINT pt2, int style, int width, COLORREF cr)
{
	(void)style;   /* P2: solid quad only; dashed handled by GDI fallback path */
	if(!EnsureDevice())return false;
	++g_nPrimitiveCalls;
	D3DState *s = GetState();

	int half = (width + 1) / 2; if(half < 1) half = 1;
	LONG minx = (pt1.x < pt2.x ? pt1.x : pt2.x) - half - 2;
	LONG miny = (pt1.y < pt2.y ? pt1.y : pt2.y) - half - 2;
	LONG maxx = (pt1.x > pt2.x ? pt1.x : pt2.x) + half + 2;
	LONG maxy = (pt1.y > pt2.y ? pt1.y : pt2.y) + half + 2;
	UINT w = (UINT)(maxx - minx), h = (UINT)(maxy - miny);
	if(!w || !h)return false;

	ComPtr<ID3D11Texture2D> tex;
	ComPtr<ID3D11RenderTargetView> rtv;
	D3D11_TEXTURE2D_DESC sd = {};
	if(!MakeTexture(s, w, h, tex, rtv, sd))return false;

	/* quad perpendicular to the segment -> 4 vertices in pixel space relative
	   to (minx,miny), then mapped to NDC to match D3D viewport (origin top-left). */
	float dx = (float)(pt2.x - pt1.x), dy = (float)(pt2.y - pt1.y);
	float len = sqrtf(dx*dx + dy*dy);
	if(len < 0.0001f) {
		/* degenerate point: just fill a tiny rect via scissor clear */
		float rgba[4]; ColorRefToRGBA(cr, rgba);
		D3D11_RECT sc = { (LONG)(pt1.x-minx), (LONG)(pt1.y-miny),
		                  (LONG)(pt1.x-minx+half), (LONG)(pt1.y-miny+half) };
		float c[4] = { rgba[0], rgba[1], rgba[2], rgba[3] };
		float zero[4] = { 0,0,0,0 };
		s->ctx->ClearRenderTargetView(rtv.Get(), zero);
		if(s->ctx1)s->ctx1->ClearView(rtv.Get(), c, &sc, 1);
		unsigned char *px = 0;
		if(!ReadTexture(s, tex.Get(), sd, w, h, &px))return false;
		bool ok = BlendRGBAToHDC(hDC, minx, miny, w, h, px);
		delete[] px; return ok;
	}
	float nx = -dy / len * half, ny = dx / len * half;
	float ax = (float)pt1.x - minx, ay = (float)pt1.y - miny;
	float bx = (float)pt2.x - minx, by = (float)pt2.y - miny;
	Vtx verts[4] = {
		{ ax+nx, ay+ny }, { ax-nx, ay-ny },
		{ bx+nx, by+ny }, { bx-nx, by-ny }
	};
	/* pixel -> NDC: x: [0,w]->[-1,1], y: [0,h]->[1,-1] */
	for(int i = 0; i < 4; ++i) {
		verts[i].x = verts[i].x / (float)w * 2.0f - 1.0f;
		verts[i].y = 1.0f - verts[i].y / (float)h * 2.0f;
	}

	D3D11_BUFFER_DESC bd = {};
	bd.Usage = D3D11_USAGE_DEFAULT; bd.ByteWidth = sizeof(verts); bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	D3D11_SUBRESOURCE_DATA srd = {}; srd.pSysMem = verts;
	ComPtr<ID3D11Buffer> vb;
	if(FAILED(s->dev->CreateBuffer(&bd, &srd, vb.GetAddressOf())))return false;

	float rgba[4]; ColorRefToRGBA(cr, rgba);
	s->ctx->UpdateSubresource(g_constColor.Get(), 0, 0, rgba, 0, 0);

	float zero[4] = { 0,0,0,0 };
	s->ctx->ClearRenderTargetView(rtv.Get(), zero);
	s->ctx->OMSetRenderTargets(1, rtv.GetAddressOf(), 0);
	D3D11_VIEWPORT vp = { 0, 0, (float)w, (float)h, 0, 1 };
	s->ctx->RSSetViewports(1, &vp);
	s->ctx->IASetInputLayout(g_layout.Get());
	UINT stride = sizeof(Vtx), off = 0;
	s->ctx->IASetVertexBuffers(0, 1, vb.GetAddressOf(), &stride, &off);
	s->ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);
	s->ctx->VSSetShader(g_vs.Get(), 0, 0);
	s->ctx->PSSetShader(g_psSolid.Get(), 0, 0);
	s->ctx->PSSetConstantBuffers(0, 1, g_constColor.GetAddressOf());
	s->ctx->Draw(4, 0);
	s->ctx->Flush();

	unsigned char *pixels = 0;
	if(!ReadTexture(s, tex.Get(), sd, w, h, &pixels))return false;
	bool ok = BlendRGBAToHDC(hDC, minx, miny, w, h, pixels);
	delete[] pixels;
	return ok;
}

bool RBD3D11DrawRectEdge(HDC hDC, const RECT &rect, COLORREF color, int nLineSize, int nLineStyle)
{
	(void)nLineStyle;  /* P2: solid edges; dashed handled by GDI fallback path */
	if(!EnsureDevice())return false;
	++g_nPrimitiveCalls;
	D3DState *s = GetState();
	LONG l = rect.left, t = rect.top, r = rect.right, b = rect.bottom;
	if(r <= l || b <= t)return false;
	int pen = nLineSize > 0 ? nLineSize : 1;
	UINT w = (UINT)(r - l), h = (UINT)(b - t);

	ComPtr<ID3D11Texture2D> tex;
	ComPtr<ID3D11RenderTargetView> rtv;
	D3D11_TEXTURE2D_DESC sd = {};
	if(!MakeTexture(s, w, h, tex, rtv, sd))return false;

	float rgba[4]; ColorRefToRGBA(color, rgba);
	float c[4] = { rgba[0], rgba[1], rgba[2], rgba[3] };
	float zero[4] = { 0,0,0,0 };
	s->ctx->ClearRenderTargetView(rtv.Get(), zero);

	if(s->ctx1) {
		D3D11_RECT edges[4];
		edges[0] = { 0, 0, (LONG)w, (LONG)pen };                    /* top */
		edges[1] = { 0, (LONG)h-pen, (LONG)w, (LONG)h };            /* bottom */
		edges[2] = { 0, 0, (LONG)pen, (LONG)h };                    /* left */
		edges[3] = { (LONG)w-pen, 0, (LONG)w, (LONG)h };            /* right */
		s->ctx1->ClearView(rtv.Get(), c, edges, 4);
	} else {
		/* no ClearView: draw four quads via the line routine's shader path is
		   overkill here; fall back to GDI for this primitive. */
		return false;
	}

	unsigned char *pixels = 0;
	if(!ReadTexture(s, tex.Get(), sd, w, h, &pixels))return false;
	bool ok = BlendRGBAToHDC(hDC, l, t, w, h, pixels);
	delete[] pixels;
	return ok;
}

Declare_Namespace_End
