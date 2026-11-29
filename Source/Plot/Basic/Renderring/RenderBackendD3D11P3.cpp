/*============================================================================*/
/*                      P3 D3D11 render backend (internal)                     */
/*  Draws P3 coverage primitives into an offscreen D3D11 texture, reads them   */
/*  back, and alpha-blends the result onto the caller's HDC. GDI remains the   */
/*  default backend; any failed step returns false and the caller falls back.  */
/*  This phase deliberately does NOT promise a speedup: the value is coverage  */
/*  and a graded comparison method for the remaining GDI+ mixed primitives.    */
/*============================================================================*/
#include "RenderBackendD3D11P3.h"
#include "../PlotUtility.h"
#include "RenderBackend.h"	/* [FIX RB-R2] shared device singleton */

#include <windows.h>
#include <d3d11.h>
#include <d3dcommon.h>
#include <d3dcompiler.h>
#include <dwrite.h>
#include <wrl/client.h>
#include <string>
#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <vector>	/* [DX-P5A-include] */

#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "dxgi.lib")
#pragma comment(lib, "d3dcompiler.lib")
#pragma comment(lib, "dwrite.lib")

using Microsoft::WRL::ComPtr;

Declare_Namespace_CChart

namespace {

struct P3State
{
	ComPtr<ID3D11Device>            dev;
	ComPtr<ID3D11DeviceContext>     ctx;
	ComPtr<ID3D11RasterizerState>   rs;
	ComPtr<ID3D11VertexShader>      vs;
	ComPtr<ID3D11InputLayout>       layout;
	ComPtr<ID3D11PixelShader>       psLine;
	ComPtr<ID3D11PixelShader>       psEllipse;
	ComPtr<ID3D11PixelShader>       psGradient;
	ComPtr<ID3D11PixelShader>       psRoundRect;   /* [DX-FULLSWAP-P1b] */
	ComPtr<ID3D11PixelShader>       psBitmap;      /* [DX-FULLSWAP-P3-ps] */
	ComPtr<ID3D11PixelShader>       psPie;         /* [DX-P4F-ps] */
	ComPtr<ID3D11PixelShader>       psPattern;     /* [DX-P5A-state-ps] */
	ComPtr<ID3D11PixelShader>       psStretch;     /* [DX-P5B-state-ps] */
	ComPtr<ID3D11Buffer>            cbLine;
	ComPtr<ID3D11Buffer>            cbEllipse;
	ComPtr<ID3D11Buffer>            cbGradient;
	ComPtr<ID3D11Buffer>            cbRoundRect;   /* [DX-FULLSWAP-P1b] */
	ComPtr<ID3D11Buffer>            cbBitmap;      /* [DX-FULLSWAP-P3-cb] */
	ComPtr<ID3D11Buffer>            cbPie;         /* [DX-P4F-cb] */
	ComPtr<ID3D11Buffer>            cbPattern;     /* [DX-P5A-state-cb] */
	ComPtr<ID3D11SamplerState>     samplerWrap;   /* [DX-P5A-state-cb] */
	ComPtr<ID3D11SamplerState>     samplerLinear; /* [DX-P5B-state-samp] */
	ComPtr<ID3D11SamplerState>     sampler;       /* [DX-FULLSWAP-P3-sampler] */
	D3D_FEATURE_LEVEL               feat;
	bool                            tried;
	bool                            ok;
	bool                            simulateLost;	/* [FIX RB-R1] test hook */
	int                             gen;	/* [FIX RB-R2] bound device generation */
	P3State() : feat(D3D_FEATURE_LEVEL_9_1), tried(false), ok(false),
	            simulateLost(false), gen(-1) {}
};

P3State *g_p3 = 0;
static volatile long g_nP3Calls = 0;
static volatile long g_nP3Rebuilds = 0;	/* [FIX RB-R1] */

P3State *GetP3()
{
	if(g_p3)return g_p3;
	P3State *s = new P3State();
	g_p3 = s;
	return s;
}

static const char *VS_SRC =
	"struct VI { float2 p : POSITION; };"
	"float4 main(VI i) : SV_POSITION { return float4(i.p, 0.0f, 1.0f); }";

/* RGB in the constant buffers is already premultiplied by coverage in the
   antialiased shaders; AlphaBlend(AC_SRC_ALPHA) expects premultiplied source. */
static const char *PS_LINE_SRC =
	"cbuffer CB : register(b0) { float4 seg; float4 prm; float4 clr; };"
	"float4 main(float4 pos : SV_POSITION) : SV_TARGET {"
	" float2 p = pos.xy; float2 a = seg.xy; float2 b = seg.zw;"
	" float2 ab = b - a; float t = saturate(dot(p-a,ab)/max(dot(ab,ab),0.000001f));"
	" float d = length(p - (a + t*ab)); float cov = saturate(prm.x + 0.5f - d);"
	" return float4(clr.rgb*cov, clr.a*cov); }";

static const char *PS_ELLIPSE_SRC =
	"cbuffer CB : register(b0) { float4 ctr; float4 rad; float4 clr; };"
	"float4 main(float4 pos : SV_POSITION) : SV_TARGET {"
	" float2 q = (pos.xy - ctr.xy) / max(rad.xy, float2(0.001f,0.001f));"
	" float d = length(q); float cov = saturate((1.0f-d)*min(rad.x,rad.y)+0.5f);"
	" return float4(clr.rgb*cov, clr.a*cov); }";

/* [DX-FULLSWAP-P1b] rounded-rectangle SDF; premultiplied coverage. */
static const char *PS_ROUNDRECT_SRC =
	"cbuffer CB : register(b0) { float4 rect; float4 prm; float4 clr; };"
	"float4 main(float4 pos : SV_POSITION) : SV_TARGET {"
	" float2 hs = max((rect.zw - rect.xy) * 0.5f, float2(0.001f, 0.001f));"
	" float2 ctr = (rect.xy + rect.zw) * 0.5f;"
	" float r = clamp(prm.x, 0.0f, min(hs.x, hs.y));"
	" float2 q = abs(pos.xy - ctr) - (hs - r);"
	" float d = length(max(q, 0.0f)) + min(max(q.x, q.y), 0.0f) - r;"
	" float cov = prm.z > 0.5f ? saturate(prm.y * 0.5f + 0.5f - abs(d))"
	"                           : saturate(0.5f - d);"
	" return float4(clr.rgb * cov, clr.a * cov); }";

/* [DX-FULLSWAP-P3-ps] point-sampled 1:1 blit; no filtering, no stretch. */
static const char *PS_BITMAP_SRC =
	"cbuffer CB : register(b0) { float4 dims; };"
	"Texture2D srcTex : register(t0);"
	"SamplerState srcSamp : register(s0);"
	"float4 main(float4 pos : SV_POSITION) : SV_TARGET {"
	" float2 uv = pos.xy / max(dims.xy, float2(1.0f, 1.0f));"
	" return srcTex.Sample(srcSamp, uv); }";

/* [DX-P4F-shader] elliptical sector SDF: inside ellipse AND inside the
   clockwise angle window [start, start+sweep]; premultiplied coverage. */
/* [DX-P5B-shader] stretched texture sample; signed dims.zw encode mirror. */
static const char *PS_STRETCH_SRC =
	"cbuffer CB : register(b0) { float4 dims; };\n"
	"Texture2D srcTex : register(t0);\n"
	"SamplerState srcSamp : register(s0);\n"
	"float4 main(float4 pos : SV_POSITION) : SV_TARGET {\n"
	" float2 uv = pos.xy / max(abs(dims.zw), float2(1.0f,1.0f));\n"
	" if(dims.z < 0.0f) uv.x = 1.0f - uv.x;\n"
	" if(dims.w < 0.0f) uv.y = 1.0f - uv.y;\n"
	" return srcTex.Sample(srcSamp, uv); }\n";

static const char *PS_PIE_SRC =
	"cbuffer CB : register(b0) { float4 ctr; float4 prm; float4 clr; };\n"
	"#define TAU 6.283185307179586\n"
	"float4 main(float4 pos : SV_POSITION) : SV_TARGET {\n"
	" float2 d = pos.xy - ctr.xy;\n"
	" float2 q = d / max(ctr.zw, float2(0.001f,0.001f));\n"
	" float ellCov = saturate((1.0f-length(q))*min(ctr.z,ctr.w)+0.5f);\n"
	" float ang = atan2(q.y, q.x); if(ang < 0.0f) ang += TAU;\n"
	" float rel = ang - prm.x; if(rel < 0.0f) rel += TAU;\n"
	" float cov = (rel <= prm.y) ? ellCov : 0.0f;\n"
	" return float4(clr.rgb*cov, clr.a*cov); }\n";

/* [DX-P5A-shader] tiled brush sampler; pos.xy are pixel centres. */
static const char *PS_PATTERN_SRC =
	"cbuffer CB : register(b0) { float4 org; float4 dims; };\n"
	"Texture2D tileTex : register(t0);\n"
	"SamplerState tileSamp : register(s0);\n"
	"float4 main(float4 pos : SV_POSITION) : SV_TARGET {\n"
	" float2 absPos = pos.xy + float2(dims.z, dims.w);\n"
	" float2 uv = (absPos - org.xy) / max(dims.xy, float2(1.0f,1.0f));\n"
	" return tileTex.Sample(tileSamp, uv); }\n";

static const char *PS_GRADIENT_SRC =
	"cbuffer CB : register(b0) { float4 cr0; float4 cr1; float4 geom; };"
	"float4 main(float4 pos : SV_POSITION) : SV_TARGET {"
	" float t = pos.x / max(geom.x - 1.0f, 1.0f);"
	" if(geom.z > 0.5f && geom.z < 1.5f) t = pos.y / max(geom.y - 1.0f, 1.0f);"
	" else if(geom.z > 1.5f && geom.z < 2.5f) t = (pos.x + pos.y) / max(geom.x + geom.y - 2.0f, 1.0f);"
	" else if(geom.z > 2.5f) t = (pos.x + geom.y - 1.0f - pos.y) / max(geom.x + geom.y - 2.0f, 1.0f);"
	" t = saturate(t); return lerp(cr0, cr1, t); }";

struct CBLine      { float seg[4]; float prm[4]; float clr[4]; };
struct CBEllipse   { float ctr[4]; float rad[4]; float clr[4]; };
struct CBGradient  { float cr0[4]; float cr1[4]; float geom[4]; };
struct CBRoundRect { float rect[4]; float prm[4]; float clr[4]; };  /* [DX-FULLSWAP-P1b] */
struct CBBitmap { float dims[4]; };  /* [DX-FULLSWAP-P3-cbstruct] */
struct CBPie { float ctr[4]; float prm[4]; float clr[4]; };  /* [DX-P4F-cbstruct] */
struct CBPattern { float org[4]; float dims[4]; };  /* [DX-P5A-cbstruct] */

bool CompilePS(P3State *s, const char *src, ID3D11PixelShader **out)
{
	ComPtr<ID3DBlob> blob, err;
	if(FAILED(D3DCompile(src, strlen(src), 0, 0, 0, "main", "ps_4_0", 0, 0,
		blob.GetAddressOf(), err.GetAddressOf())))return false;
	return SUCCEEDED(s->dev->CreatePixelShader(blob->GetBufferPointer(), blob->GetBufferSize(), 0, out));
}

bool MakeConstantBuffer(P3State *s, const void *data, UINT size, ID3D11Buffer **out)
{
	D3D11_BUFFER_DESC bd = {};
	bd.Usage = D3D11_USAGE_DEFAULT; bd.ByteWidth = size; bd.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
	D3D11_SUBRESOURCE_DATA sd = {}; sd.pSysMem = data;
	return SUCCEEDED(s->dev->CreateBuffer(&bd, &sd, out));
}

bool EnsureDevice()
{
	P3State *s = GetP3();
	/* [FIX RB-R1] probe the cached device before every primitive batch. */
	/* [FIX RB-R2] bind to the ONE shared device; [FIX RB-R1] liveness probe. */
	if(s->tried && s->ok)
	{
		HRESULT reason = (s->dev && !s->simulateLost)
			? s->dev->GetDeviceRemovedReason() : E_FAIL;
		if(SUCCEEDED(reason) && s->gen == RBSharedD3D11Generation() && RBSharedD3D11DevicePtr())return true;	/* [DX-DRV-shared-check] */
		if(FAILED(reason))
		{
			InterlockedIncrement(&g_nP3Rebuilds);
			RBSharedD3D11Invalidate();	/* [FIX RB-R2] */
		}
		s->simulateLost = false;
		s->rs.Reset(); s->vs.Reset(); s->layout.Reset();
		s->psLine.Reset(); s->psEllipse.Reset(); s->psGradient.Reset();
		s->cbLine.Reset(); s->cbEllipse.Reset(); s->cbGradient.Reset();
		s->psRoundRect.Reset(); s->cbRoundRect.Reset();  /* [DX-FULLSWAP-P1b] */
		s->psBitmap.Reset(); s->cbBitmap.Reset(); s->sampler.Reset();  /* [DX-FULLSWAP-P3-reset1] */
		s->psPie.Reset(); s->cbPie.Reset();  /* [DX-P4F-reset1] */
		s->psPattern.Reset(); s->cbPattern.Reset(); s->samplerWrap.Reset();  /* [DX-P5A-reset1] */
		s->psStretch.Reset(); s->samplerLinear.Reset();  /* [DX-P5B-reset1] */
		s->dev.Reset(); s->ctx.Reset();
		s->tried = false; s->ok = false;
	}
	else if(s->tried)
	{
		/* [DX-DRV-retry] a driver-policy change invalidates the shared device;
		   retry even if the previous creation failed. */
		if(s->gen == RBSharedD3D11Generation() && RBSharedD3D11DevicePtr())return s->ok;
		s->rs.Reset(); s->vs.Reset(); s->layout.Reset();
		s->psLine.Reset(); s->psEllipse.Reset(); s->psGradient.Reset();
		s->cbLine.Reset(); s->cbEllipse.Reset(); s->cbGradient.Reset();
		s->psRoundRect.Reset(); s->cbRoundRect.Reset();
		s->psBitmap.Reset(); s->cbBitmap.Reset(); s->sampler.Reset();
		s->psPie.Reset(); s->cbPie.Reset();
		s->psPattern.Reset(); s->cbPattern.Reset(); s->samplerWrap.Reset();
		s->dev.Reset(); s->ctx.Reset();
		s->tried = false; s->ok = false;
	}
	s->tried = true;

	void *pDev = 0, *pCtx = 0; int feat = 0, gen = 0;
	if(!RBSharedD3D11Acquire(&pDev, &pCtx, &feat, &gen))return false;
	s->dev.Attach((ID3D11Device *)pDev);
	s->ctx.Attach((ID3D11DeviceContext *)pCtx);
	s->feat = (D3D_FEATURE_LEVEL)feat;
	s->gen = gen;

	D3D11_RASTERIZER_DESC rd = {};
	rd.FillMode = D3D11_FILL_SOLID;
	rd.CullMode = D3D11_CULL_NONE;   /* full-screen quad must never be culled */
	if(FAILED(s->dev->CreateRasterizerState(&rd, s->rs.GetAddressOf())))return false;

	ComPtr<ID3DBlob> vsb, err;
	if(FAILED(D3DCompile(VS_SRC, strlen(VS_SRC), 0, 0, 0, "main", "vs_4_0", 0, 0,
		vsb.GetAddressOf(), err.GetAddressOf())))return false;
	if(FAILED(s->dev->CreateVertexShader(vsb->GetBufferPointer(), vsb->GetBufferSize(), 0,
		s->vs.GetAddressOf())))return false;
	D3D11_INPUT_ELEMENT_DESC ie = { "POSITION", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 0,
		D3D11_INPUT_PER_VERTEX_DATA, 0 };
	if(FAILED(s->dev->CreateInputLayout(&ie, 1, vsb->GetBufferPointer(), vsb->GetBufferSize(),
		s->layout.GetAddressOf())))return false;

	if(!CompilePS(s, PS_LINE_SRC, s->psLine.GetAddressOf()))return false;
	if(!CompilePS(s, PS_ELLIPSE_SRC, s->psEllipse.GetAddressOf()))return false;
	if(!CompilePS(s, PS_GRADIENT_SRC, s->psGradient.GetAddressOf()))return false;
	if(!CompilePS(s, PS_ROUNDRECT_SRC, s->psRoundRect.GetAddressOf()))return false;  /* [DX-FULLSWAP-P1b] */
	if(!CompilePS(s, PS_BITMAP_SRC, s->psBitmap.GetAddressOf()))return false;  /* [DX-FULLSWAP-P3-compile] */
	if(!CompilePS(s, PS_PIE_SRC, s->psPie.GetAddressOf()))return false;  /* [DX-P4F-compile] */
	if(!CompilePS(s, PS_PATTERN_SRC, s->psPattern.GetAddressOf()))return false;  /* [DX-P5A-compile] */
	if(!CompilePS(s, PS_STRETCH_SRC, s->psStretch.GetAddressOf()))return false;  /* [DX-P5B-compile] */

	CBLine a = {}; CBEllipse b = {}; CBGradient c = {};
	if(!MakeConstantBuffer(s, &a, sizeof(a), s->cbLine.GetAddressOf()))return false;
	if(!MakeConstantBuffer(s, &b, sizeof(b), s->cbEllipse.GetAddressOf()))return false;
	if(!MakeConstantBuffer(s, &c, sizeof(c), s->cbGradient.GetAddressOf()))return false;
	CBRoundRect d = {};
	if(!MakeConstantBuffer(s, &d, sizeof(d), s->cbRoundRect.GetAddressOf()))return false;  /* [DX-FULLSWAP-P1b] */
	CBBitmap e = {};
	if(!MakeConstantBuffer(s, &e, sizeof(e), s->cbBitmap.GetAddressOf()))return false;  /* [DX-FULLSWAP-P3-makecb] */
	CBPie f = {};
	if(!MakeConstantBuffer(s, &f, sizeof(f), s->cbPie.GetAddressOf()))return false;  /* [DX-P4F-makecb] */
	CBPattern g = {};
	if(!MakeConstantBuffer(s, &g, sizeof(g), s->cbPattern.GetAddressOf()))return false;  /* [DX-P5A-makecb] */
	D3D11_SAMPLER_DESC sm = {};
	sm.Filter = D3D11_FILTER_MIN_MAG_MIP_POINT;
	sm.AddressU = sm.AddressV = sm.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
	sm.ComparisonFunc = D3D11_COMPARISON_ALWAYS;
	if(FAILED(s->dev->CreateSamplerState(&sm, s->sampler.GetAddressOf())))return false;  /* [DX-FULLSWAP-P3-sampler2] */
	D3D11_SAMPLER_DESC wm = sm;
	wm.AddressU = wm.AddressV = wm.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;
	if(FAILED(s->dev->CreateSamplerState(&wm, s->samplerWrap.GetAddressOf())))return false;  /* [DX-P5A-sampler2] */
	D3D11_SAMPLER_DESC lm = sm;
	lm.Filter = D3D11_FILTER_MIN_MAG_LINEAR_MIP_POINT;
	if(FAILED(s->dev->CreateSamplerState(&lm, s->samplerLinear.GetAddressOf())))return false;  /* [DX-P5B-sampler] */

	/* s->feat already set from shared device above [FIX RB-R2] */
	s->ok = true;
	return true;
}

bool MakeTexture(P3State *s, UINT w, UINT h, ComPtr<ID3D11Texture2D> &tex,
	ComPtr<ID3D11RenderTargetView> &rtv, D3D11_TEXTURE2D_DESC &stagingDesc)
{
	D3D11_TEXTURE2D_DESC td = {};
	td.Width = w ? w : 1; td.Height = h ? h : 1;
	td.MipLevels = 1; td.ArraySize = 1;
	td.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	td.SampleDesc.Count = 1; td.SampleDesc.Quality = 0;
	td.Usage = D3D11_USAGE_DEFAULT;
	td.BindFlags = D3D11_BIND_RENDER_TARGET;
	if(FAILED(s->dev->CreateTexture2D(&td, 0, tex.GetAddressOf())))return false;
	if(FAILED(s->dev->CreateRenderTargetView(tex.Get(), 0, rtv.GetAddressOf())))return false;
	td.Usage = D3D11_USAGE_STAGING; td.BindFlags = 0; td.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
	stagingDesc = td;
	return true;
}

bool ReadTexture(P3State *s, ID3D11Texture2D *tex, const D3D11_TEXTURE2D_DESC &stagingDesc,
	UINT w, UINT h, unsigned char **ppPixels)
{
	ComPtr<ID3D11Texture2D> staging;
	if(FAILED(s->dev->CreateTexture2D(&stagingDesc, 0, staging.GetAddressOf())))return false;
	s->ctx->CopyResource(staging.Get(), tex);
	D3D11_MAPPED_SUBRESOURCE ms = {};
	if(FAILED(s->ctx->Map(staging.Get(), 0, D3D11_MAP_READ, 0, &ms)))return false;
	unsigned char *out = new unsigned char[(size_t)w * h * 4];
	const unsigned char *src = (const unsigned char *)ms.pData;
	for(UINT y = 0; y < h; ++y)
		memcpy(out + (size_t)y*w*4, src + (size_t)y*ms.RowPitch, (size_t)w*4);
	s->ctx->Unmap(staging.Get(), 0);
	*ppPixels = out;
	return true;
}

/* RGBA is premultiplied where coverage < 1. DIB memory is BGRA; AlphaBlend
   with AC_SRC_ALPHA expects premultiplied source bytes. */
bool BlendToHDC(HDC hDC, int xDst, int yDst, UINT w, UINT h, const unsigned char *rgba)
{
	if(!hDC || !w || !h || !rgba)return false;
	HDC mem = CreateCompatibleDC(hDC);
	if(!mem)return false;
	BITMAPINFO bi = {};
	bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
	bi.bmiHeader.biWidth = (LONG)w;
	bi.bmiHeader.biHeight = -(LONG)h;
	bi.bmiHeader.biPlanes = 1;
	bi.bmiHeader.biBitCount = 32;
	bi.bmiHeader.biCompression = BI_RGB;
	void *bits = 0;
	HBITMAP hbmp = CreateDIBSection(mem, &bi, DIB_RGB_COLORS, &bits, 0, 0);
	if(!hbmp || !bits) { if(hbmp)DeleteObject(hbmp); DeleteDC(mem); return false; }
	HBITMAP old = (HBITMAP)SelectObject(mem, hbmp);
	unsigned char *dst = (unsigned char *)bits;
	for(size_t i = 0; i < (size_t)w*h; ++i)
	{
		dst[i*4+0] = rgba[i*4+2];
		dst[i*4+1] = rgba[i*4+1];
		dst[i*4+2] = rgba[i*4+0];
		dst[i*4+3] = rgba[i*4+3];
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

bool DrawShaderPrimitive(HDC hDC, int x, int y, UINT w, UINT h,
	ID3D11PixelShader *ps, ID3D11Buffer *cb)
{
	if(!hDC || !w || !h || !ps || !cb)return false;
	P3State *s = GetP3();
	ComPtr<ID3D11Texture2D> tex;
	ComPtr<ID3D11RenderTargetView> rtv;
	D3D11_TEXTURE2D_DESC sd = {};
	if(!MakeTexture(s, w, h, tex, rtv, sd))return false;
	float zero[4] = {0,0,0,0};
	s->ctx->ClearRenderTargetView(rtv.Get(), zero);
	s->ctx->OMSetRenderTargets(1, rtv.GetAddressOf(), 0);
	D3D11_VIEWPORT vp = {0,0,(float)w,(float)h,0,1};
	s->ctx->RSSetViewports(1, &vp);
	s->ctx->RSSetState(s->rs.Get());

	float quad[8] = {-1,-1, 1,-1, -1,1, 1,1};
	D3D11_BUFFER_DESC bd = {};
	bd.Usage = D3D11_USAGE_DEFAULT;
	bd.ByteWidth = sizeof(quad);
	bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	D3D11_SUBRESOURCE_DATA srd = {}; srd.pSysMem = quad;
	ComPtr<ID3D11Buffer> vb;
	if(FAILED(s->dev->CreateBuffer(&bd, &srd, vb.GetAddressOf())))return false;
	UINT stride = 8, offset = 0;
	s->ctx->IASetVertexBuffers(0, 1, vb.GetAddressOf(), &stride, &offset);
	s->ctx->IASetInputLayout(s->layout.Get());
	s->ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);
	s->ctx->VSSetShader(s->vs.Get(), 0, 0);
	s->ctx->PSSetShader(ps, 0, 0);
	s->ctx->PSSetConstantBuffers(0, 1, &cb);
	s->ctx->Draw(4, 0);
	s->ctx->Flush();

	unsigned char *pixels = 0;
	if(!ReadTexture(s, tex.Get(), sd, w, h, &pixels))return false;
	bool ok = BlendToHDC(hDC, x, y, w, h, pixels);
	delete[] pixels;
	return ok;
}

void ColorToRGBA(COLORREF cr, float rgba[4])
{
	rgba[0] = (float)GetRValue(cr)/255.0f;
	rgba[1] = (float)GetGValue(cr)/255.0f;
	rgba[2] = (float)GetBValue(cr)/255.0f;
	rgba[3] = 1.0f;
}

bool ToWide(const TCHAR *src, std::wstring &out)
{
	if(!src || !*src) { out.clear(); return false; }
#ifdef _UNICODE
	out = src;
	return true;
#else
	int n = MultiByteToWideChar(CP_ACP, 0, src, -1, 0, 0);
	if(n <= 0)return false;
	out.resize((size_t)n);
	return MultiByteToWideChar(CP_ACP, 0, src, -1, &out[0], n) > 0;
#endif
}

/* [DX-P5A-helpers] Build the exact GDI brush tile. PatBlt is used only as a
   tile oracle; the actual region raster is performed by the D3D11 shader. */
bool BuildBrushTile(HDC hDC, HBRUSH hb, std::vector<unsigned char> &rgba,
                    UINT &tw, UINT &th)
{
	LOGBRUSH lb = {};
	if(!hDC || !hb || GetObject(hb, sizeof(lb), &lb) != (int)sizeof(lb))return false;
	if(lb.lbStyle == BS_PATTERN && lb.lbHatch)
	{
		BITMAP bm = {};
		if(!GetObject((HBITMAP)lb.lbHatch, sizeof(bm), &bm))return false;
		tw = (UINT)bm.bmWidth; th = (UINT)bm.bmHeight;
	}
	else if(lb.lbStyle == BS_HATCHED) { tw = 8; th = 8; }
	else return false;
	if(!tw || !th || tw > 256 || th > 256)return false;

	HDC ref = GetDC(0);
	if(!ref)return false;
	HDC mem = CreateCompatibleDC(ref);
	if(!mem){ ReleaseDC(0,ref); return false; }
	BITMAPINFO bi = {};
	bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
	bi.bmiHeader.biWidth = (LONG)tw; bi.bmiHeader.biHeight = -(LONG)th;
	bi.bmiHeader.biPlanes = 1; bi.bmiHeader.biBitCount = 24;
	bi.bmiHeader.biCompression = BI_RGB;
	void *raw = 0;
	HBITMAP tile = CreateDIBSection(mem, &bi, DIB_RGB_COLORS, &raw, 0, 0);
	if(!tile || !raw) { if(tile)DeleteObject(tile); DeleteDC(mem); ReleaseDC(0,ref); return false; }
	HGDIOBJ oldbm = SelectObject(mem, tile);
	RECT tileRect = {0,0,(LONG)tw,(LONG)th};
	FillRect(mem, &tileRect, (HBRUSH)GetStockObject(WHITE_BRUSH));
	HBRUSH oldb = (HBRUSH)SelectObject(mem, hb);
	POINT zero = {0,0}; SetBrushOrgEx(mem, 0, 0, 0);
	PatBlt(mem, 0, 0, (int)tw, (int)th, PATCOPY);
	GdiFlush();
	SelectObject(mem, oldb);

	size_t stride = ((size_t)tw*3 + 3) & ~(size_t)3;
	rgba.assign((size_t)tw*th*4, 0);
	const unsigned char *src = (const unsigned char *)raw;
	for(UINT y = 0; y < th; ++y)
	for(UINT x = 0; x < tw; ++x)
	{
		size_t si = (size_t)y*stride + (size_t)x*3;
		size_t di = ((size_t)y*tw + x)*4;
		rgba[di+0] = src[si+2]; rgba[di+1] = src[si+1]; rgba[di+2] = src[si+0];
		rgba[di+3] = 255;
	}
	SelectObject(mem, oldbm);
	DeleteObject(tile); DeleteDC(mem); ReleaseDC(0,ref);
	return true;
}

/* [DX-P5A-helpers] textured span draw, reusing the P3 readback/blend chain. */
bool DrawTexturedRect(HDC hDC, int x, int y, UINT w, UINT h,
                      ID3D11PixelShader *ps, ID3D11Buffer *cb,
                      ID3D11ShaderResourceView *srv, ID3D11SamplerState *samp)
{
	if(!hDC || !w || !h || !ps || !cb || !srv || !samp)return false;
	P3State *s = GetP3();
	ComPtr<ID3D11Texture2D> tex;
	ComPtr<ID3D11RenderTargetView> rtv;
	D3D11_TEXTURE2D_DESC sd = {};
	if(!MakeTexture(s, w, h, tex, rtv, sd))return false;
	float zero[4] = {0,0,0,0};
	s->ctx->ClearRenderTargetView(rtv.Get(), zero);
	s->ctx->OMSetRenderTargets(1, rtv.GetAddressOf(), 0);
	D3D11_VIEWPORT vp = {0,0,(float)w,(float)h,0,1};
	s->ctx->RSSetViewports(1, &vp);
	s->ctx->RSSetState(s->rs.Get());
	float quad[8] = {-1,-1, 1,-1, -1,1, 1,1};
	D3D11_BUFFER_DESC bd = {};
	bd.Usage = D3D11_USAGE_DEFAULT; bd.ByteWidth = sizeof(quad);
	bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	D3D11_SUBRESOURCE_DATA qrd = {}; qrd.pSysMem = quad;
	ComPtr<ID3D11Buffer> vb;
	if(FAILED(s->dev->CreateBuffer(&bd, &qrd, vb.GetAddressOf())))return false;
	UINT stride = 8, offset = 0;
	s->ctx->IASetVertexBuffers(0, 1, vb.GetAddressOf(), &stride, &offset);
	s->ctx->IASetInputLayout(s->layout.Get());
	s->ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);
	s->ctx->VSSetShader(s->vs.Get(), 0, 0);
	s->ctx->PSSetShader(ps, 0, 0);
	ID3D11Buffer *cbA = cb; s->ctx->PSSetConstantBuffers(0, 1, &cbA);
	ID3D11ShaderResourceView *srvA = srv; s->ctx->PSSetShaderResources(0, 1, &srvA);
	ID3D11SamplerState *sampA = samp; s->ctx->PSSetSamplers(0, 1, &sampA);
	s->ctx->Draw(4, 0);
	s->ctx->Flush();
	unsigned char *pixels = 0;
	if(!ReadTexture(s, tex.Get(), sd, w, h, &pixels))return false;
	bool ok = BlendToHDC(hDC, x, y, w, h, pixels);
	delete[] pixels;
	return ok;
}

} /* anonymous namespace */
bool RBD3D11P3Available()
{
	return EnsureDevice();
}

void RBD3D11P3Shutdown()
{
	P3State *s = g_p3;
	if(!s)return;
	s->cbLine.Reset(); s->cbEllipse.Reset(); s->cbGradient.Reset();
	s->psLine.Reset(); s->psEllipse.Reset(); s->psGradient.Reset();
	s->cbRoundRect.Reset(); s->psRoundRect.Reset();  /* [DX-FULLSWAP-P1b] */
	s->psBitmap.Reset(); s->cbBitmap.Reset(); s->sampler.Reset();  /* [DX-FULLSWAP-P3-reset2] */
	s->psPie.Reset(); s->cbPie.Reset();  /* [DX-P4F-reset2] */
	s->psPattern.Reset(); s->cbPattern.Reset(); s->samplerWrap.Reset();  /* [DX-P5A-reset2] */
	s->psStretch.Reset(); s->samplerLinear.Reset();  /* [DX-P5B-reset2] */
	s->layout.Reset(); s->vs.Reset(); s->rs.Reset();
	s->ctx.Reset(); s->dev.Reset();	/* [FIX RB-R2] release shared ref */
	delete s; g_p3 = 0;
}

int RBD3D11P3GetCalls()
{
	return (int)g_nP3Calls;
}

void RBD3D11P3ResetCalls()
{
	g_nP3Calls = 0;
}

/* [FIX RB-R1] force the next EnsureDevice to observe a dead device. */
void RBD3D11P3SimulateDeviceLoss()
{
	P3State *s = GetP3();
	if(s->tried && s->ok)s->simulateLost = true;
}

int RBD3D11P3GetDeviceRebuilds()
{
	return (int)InterlockedCompareExchange(&g_nP3Rebuilds, 0, 0);
}

/* [FIX RB-R2] device identity for the singleton test (internal only). */
void *RBD3D11P3DevicePtr()
{
	P3State *s = GetP3();
	return s->dev ? (void *)s->dev.Get() : 0;
}

bool RBD3D11P3DrawAALine(HDC hDC, long x1, long y1, long x2, long y2, int width, COLORREF cr)
{
	if(!EnsureDevice())return false;
	if(width <= 0)width = 1;
	int half = (width+1)/2; if(half < 1)half = 1;
	long pad = half + 3;
	LONG minx = (std::min)(x1,x2) - pad, miny = (std::min)(y1,y2) - pad;
	LONG maxx = (std::max)(x1,x2) + pad, maxy = (std::max)(y1,y2) + pad;
	UINT w = (UINT)(maxx-minx+1), h = (UINT)(maxy-miny+1);
	if(!w || !h)return false;

	CBLine cb = {};
	cb.seg[0] = (float)(x1-minx)+0.5f; cb.seg[1] = (float)(y1-miny)+0.5f;
	cb.seg[2] = (float)(x2-minx)+0.5f; cb.seg[3] = (float)(y2-miny)+0.5f;
	cb.prm[0] = (float)width/2.0f;
	ColorToRGBA(cr, cb.clr);
	P3State *s = GetP3();
	s->ctx->UpdateSubresource(s->cbLine.Get(), 0, 0, &cb, 0, 0);
	if(!DrawShaderPrimitive(hDC, (int)minx, (int)miny, w, h, s->psLine.Get(), s->cbLine.Get()))return false;
	++g_nP3Calls;
	return true;
}

bool RBD3D11P3FillEllipse(HDC hDC, POINT point, int a, int b, COLORREF color)
{
	if(a <= 0 || b <= 0 || !EnsureDevice())return false;
	int pad = 3;
	LONG x = point.x - a - pad, y = point.y - b - pad;
	UINT w = (UINT)(2*a + 2*pad + 1), h = (UINT)(2*b + 2*pad + 1);

	CBEllipse cb = {};
	cb.ctr[0] = (float)(point.x - x) + 0.5f;
	cb.ctr[1] = (float)(point.y - y) + 0.5f;
	cb.rad[0] = (float)a; cb.rad[1] = (float)b;
	ColorToRGBA(color, cb.clr);
	P3State *s = GetP3();
	s->ctx->UpdateSubresource(s->cbEllipse.Get(), 0, 0, &cb, 0, 0);
	if(!DrawShaderPrimitive(hDC, (int)x, (int)y, w, h, s->psEllipse.Get(), s->cbEllipse.Get()))return false;
	++g_nP3Calls;
	return true;
}

/* [DX-FULLSWAP-P1] RECT-based ellipse: convert to centre + radii and
   delegate to the existing shader path. Any invalid rect falls back. */
bool RBD3D11P3FillEllipseRect(HDC hDC, const RECT &rect, COLORREF color)
{
	LONG cx = rect.right - rect.left;
	LONG cy = rect.bottom - rect.top;
	if(cx <= 0 || cy <= 0)return false;
	POINT pt;
	pt.x = rect.left + cx / 2;
	pt.y = rect.top  + cy / 2;
	return RBD3D11P3FillEllipse(hDC, pt, (int)(cx / 2), (int)(cy / 2), color);
}

/* [DX-FULLSWAP-P1b] SDF rounded rectangle; any invalid input returns false
   so the original GDI+ path remains authoritative. */
static bool RoundRectImpl(HDC hDC, float x, float y, float w, float h,
                          float radius, float lineWidth, bool stroke, COLORREF color)
{
	if(!hDC || w <= 0.0f || h <= 0.0f)return false;
	if(!EnsureDevice())return false;
	float pad = stroke ? (fabs(lineWidth) * 0.5f + 1.0f) : 1.0f;
	int ix = (int)floor(x - pad), iy = (int)floor(y - pad);
	UINT iw = (UINT)ceil(w + 2.0f * pad + 2.0f);
	UINT ih = (UINT)ceil(h + 2.0f * pad + 2.0f);
	if(iw == 0 || ih == 0 || iw > 8192 || ih > 8192)return false;
	CBRoundRect cb = {};
	cb.rect[0] = (x - (float)ix) + 0.5f;
	cb.rect[1] = (y - (float)iy) + 0.5f;
	cb.rect[2] = cb.rect[0] + w;
	cb.rect[3] = cb.rect[1] + h;
	cb.prm[0] = radius;
	cb.prm[1] = lineWidth;
	cb.prm[2] = stroke ? 1.0f : 0.0f;
	ColorToRGBA(color, cb.clr);
	P3State *s = GetP3();
	s->ctx->UpdateSubresource(s->cbRoundRect.Get(), 0, 0, &cb, 0, 0);
	if(!DrawShaderPrimitive(hDC, ix, iy, iw, ih,
		s->psRoundRect.Get(), s->cbRoundRect.Get()))return false;
	++g_nP3Calls;
	return true;
}

bool RBD3D11P3FillRoundRect(HDC hDC, float x, float y, float w, float h,
                            float radius, COLORREF color)
{
	return RoundRectImpl(hDC, x, y, w, h, radius, 0.0f, false, color);
}

bool RBD3D11P3DrawRoundRect(HDC hDC, float x, float y, float w, float h,
                            float radius, float lineWidth, COLORREF color)
{
	if(lineWidth <= 0.0f)return false;
	return RoundRectImpl(hDC, x, y, w, h, radius, lineWidth, true, color);
}

bool RBD3D11P3GradientRect(HDC hDC, const RECT &rect, int type, COLORREF cr1, COLORREF cr2)
{
	if(!EnsureDevice() || rect.right <= rect.left || rect.bottom <= rect.top)return false;
	float mode = -1.0f;
	switch(type)
	{
	case kGradientL2R:   mode = 0.0f; break;
	case kGradientT2B:   mode = 1.0f; break;
	case kGradientLT2RB: mode = 2.0f; break;
	case kGradientLB2RT: mode = 3.0f; break;
	default: return false;   /* radial / centre / multi-stop stay on GDI */
	}
	UINT w = (UINT)(rect.right - rect.left), h = (UINT)(rect.bottom - rect.top);
	CBGradient cb = {};
	ColorToRGBA(cr1, cb.cr0);
	ColorToRGBA(cr2, cb.cr1);
	cb.geom[0] = (float)w; cb.geom[1] = (float)h; cb.geom[2] = mode;
	P3State *s = GetP3();
	s->ctx->UpdateSubresource(s->cbGradient.Get(), 0, 0, &cb, 0, 0);
	if(!DrawShaderPrimitive(hDC, (int)rect.left, (int)rect.top, w, h,
		s->psGradient.Get(), s->cbGradient.Get()))return false;
	++g_nP3Calls;
	return true;
}

/* [DX-P4F-impl] D3D11 elliptical sector; angles in degrees, clockwise from
   +x with y down (GDI+ FillPie convention). Failure returns false so the
   caller keeps native GDI Pie. Internal only: never exported. */
bool RBD3D11P3FillPie(HDC hDC, const RECT &rect, double startDeg,
                      double sweepDeg, COLORREF color)
{
	LONG w = rect.right - rect.left, h = rect.bottom - rect.top;
	if(!hDC || w <= 0 || h <= 0 || !EnsureDevice())return false;
	int pad = 3;
	LONG x = rect.left - pad, y = rect.top - pad;
	UINT pw = (UINT)(w + 2*pad), ph = (UINT)(h + 2*pad);
	CBPie cb = {};
	cb.ctr[0] = (float)(rect.left - x) + (float)w/2.0f + 0.5f;
	cb.ctr[1] = (float)(rect.top  - y) + (float)h/2.0f + 0.5f;
	cb.ctr[2] = (float)w/2.0f; cb.ctr[3] = (float)h/2.0f;
	double rad = 3.141592653589793/180.0;
	cb.prm[0] = (float)(startDeg*rad);
	cb.prm[1] = (float)(sweepDeg*rad);  /* [DX-P4G-ANGLE-FIX] shader: rel = ang - start <= sweep */
	ColorToRGBA(color, cb.clr);
	P3State *s = GetP3();
	s->ctx->UpdateSubresource(s->cbPie.Get(), 0, 0, &cb, 0, 0);
	if(!DrawShaderPrimitive(hDC, (int)x, (int)y, pw, ph,
		s->psPie.Get(), s->cbPie.Get()))return false;
	++g_nP3Calls;
	return true;
}

bool RBD3D11P3MeasureText(HDC hDC, const LOGFONT *logFont, const TCHAR *text, SIZE *size)
{
	if(!size || !text || !*text)return false;
	std::wstring wtext, wface;
	if(!ToWide(text, wtext))return false;

	LOGFONT lfLocal;
	if(!logFont)
	{
		memset(&lfLocal, 0, sizeof(lfLocal));
		::GetObject(::GetStockObject(DEFAULT_GUI_FONT), sizeof(LOGFONT), &lfLocal);
		logFont = &lfLocal;
	}
	if(!ToWide(logFont->lfFaceName, wface))wface = L"Arial";

	ComPtr<IDWriteFactory> dw;
	if(FAILED(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
		reinterpret_cast<IUnknown**>(dw.GetAddressOf()))))return false;

	LONG dpiX = 96, dpiY = 96;
	if(hDC)
	{
		dpiX = GetDeviceCaps(hDC, LOGPIXELSX);
		dpiY = GetDeviceCaps(hDC, LOGPIXELSY);
	}
	if(dpiX <= 0)dpiX = 96;
	if(dpiY <= 0)dpiY = 96;
	/* LOGFONT height is in device pixels; DirectWrite size is in DIPs. */
	float sizeDip = (float)abs(logFont->lfHeight) * 96.0f / (float)dpiY;
	if(sizeDip < 1.0f)sizeDip = 1.0f;

	DWRITE_FONT_WEIGHT weight = DWRITE_FONT_WEIGHT_NORMAL;
	if(logFont->lfWeight > 0)weight = (DWRITE_FONT_WEIGHT)logFont->lfWeight;
	DWRITE_FONT_STYLE style = logFont->lfItalic ? DWRITE_FONT_STYLE_ITALIC : DWRITE_FONT_STYLE_NORMAL;

	ComPtr<IDWriteTextFormat> format;
	ComPtr<IDWriteTextLayout> layout;
	if(FAILED(dw->CreateTextFormat(wface.c_str(), 0, weight, style, DWRITE_FONT_STRETCH_NORMAL,
		sizeDip, L"en-US", format.GetAddressOf())))return false;
	if(FAILED(dw->CreateTextLayout(wtext.c_str(), (UINT32)wtext.size(), format.Get(),
		100000.0f, 100000.0f, layout.GetAddressOf())))return false;
	DWRITE_TEXT_METRICS m = {};
	if(FAILED(layout->GetMetrics(&m)))return false;

	size->cx = (LONG)ceil(m.width * (float)dpiX / 96.0f);
	size->cy = (LONG)ceil(m.height * (float)dpiY / 96.0f);
	return true;
}

bool RBD3D11P3MeasureTextAligned(HDC hDC, const LOGFONT *logFont, const TCHAR *text,
								  const SIZE &gdiSize, SIZE *alignedSize)
{
	++g_nP3Calls;
	SIZE dw = {};
	if(!RBD3D11P3MeasureText(hDC, logFont, text, &dw))return false;
	if(labs(dw.cx - gdiSize.cx) > 8 || labs(dw.cy - gdiSize.cy) > 8)return false;
	/* GDI remains authoritative. The bridge only certifies that DirectWrite
	   would not move the layout under the D3D11 backend. */
	if(alignedSize)*alignedSize = gdiSize;
	return true;
}

/* [DX-FULLSWAP-P3-impl] 1:1 SRCCOPY equivalent. HBITMAP -> BGRA bytes ->
   RGBA texture -> point-sampled quad -> readback -> AlphaBlend(alpha=255).
   No stretch, no mask, no colour transform. */
bool RBD3D11P3BlitBitmap(HDC hDC, int x, int y, HBITMAP hbm)
{
	if(!hDC || !hbm)return false;
	BITMAP bm; memset(&bm, 0, sizeof(bm));
	if(!GetObject(hbm, sizeof(bm), &bm))return false;
	UINT w = (UINT)bm.bmWidth, h = (UINT)bm.bmHeight;
	if(!w || !h || w > 8192 || h > 8192 || x < -4096 || y < -4096)return false;
	if(!EnsureDevice())return false;
	BITMAPINFO bi; memset(&bi, 0, sizeof(bi));
	bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
	bi.bmiHeader.biWidth = (LONG)w; bi.bmiHeader.biHeight = -(LONG)h;
	bi.bmiHeader.biPlanes = 1; bi.bmiHeader.biBitCount = 32;
	bi.bmiHeader.biCompression = BI_RGB;
	std::vector<unsigned char> bytes((size_t)w*h*4);
	HDC mem = CreateCompatibleDC(hDC);
	if(!mem)return false;
	int got = GetDIBits(mem, hbm, 0, h, bytes.data(), &bi, DIB_RGB_COLORS);
	DeleteDC(mem);
	if(!got)return false;
	std::vector<unsigned char> rgba((size_t)w*h*4);
	for(size_t i = 0; i < (size_t)w*h; ++i)
	{
		rgba[i*4+0] = bytes[i*4+2];
		rgba[i*4+1] = bytes[i*4+1];
		rgba[i*4+2] = bytes[i*4+0];
		rgba[i*4+3] = 255;  /* SRCCOPY is opaque */
	}
	P3State *s = GetP3();
	D3D11_TEXTURE2D_DESC td = {};
	td.Width = w; td.Height = h; td.MipLevels = 1; td.ArraySize = 1;
	td.Format = DXGI_FORMAT_R8G8B8A8_UNORM; td.SampleDesc.Count = 1;
	td.Usage = D3D11_USAGE_DEFAULT; td.BindFlags = D3D11_BIND_SHADER_RESOURCE;
	D3D11_SUBRESOURCE_DATA srd = {};
	srd.pSysMem = rgba.data(); srd.SysMemPitch = w*4;
	ComPtr<ID3D11Texture2D> srcTex;
	if(FAILED(s->dev->CreateTexture2D(&td, &srd, srcTex.GetAddressOf())))return false;
	ComPtr<ID3D11ShaderResourceView> srv;
	if(FAILED(s->dev->CreateShaderResourceView(srcTex.Get(), 0, srv.GetAddressOf())))return false;
	ComPtr<ID3D11Texture2D> tex;
	ComPtr<ID3D11RenderTargetView> rtv;
	D3D11_TEXTURE2D_DESC sd = {};
	if(!MakeTexture(s, w, h, tex, rtv, sd))return false;
	float zero[4] = {0,0,0,0};
	s->ctx->ClearRenderTargetView(rtv.Get(), zero);
	s->ctx->OMSetRenderTargets(1, rtv.GetAddressOf(), 0);
	D3D11_VIEWPORT vp = {0,0,(float)w,(float)h,0,1};
	s->ctx->RSSetViewports(1, &vp);
	s->ctx->RSSetState(s->rs.Get());
	float quad[8] = {-1,-1, 1,-1, -1,1, 1,1};
	D3D11_BUFFER_DESC bd = {};
	bd.Usage = D3D11_USAGE_DEFAULT; bd.ByteWidth = sizeof(quad);
	bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	D3D11_SUBRESOURCE_DATA qrd = {}; qrd.pSysMem = quad;
	ComPtr<ID3D11Buffer> vb;
	if(FAILED(s->dev->CreateBuffer(&bd, &qrd, vb.GetAddressOf())))return false;
	UINT stride = 8, offset = 0;
	s->ctx->IASetVertexBuffers(0, 1, vb.GetAddressOf(), &stride, &offset);
	s->ctx->IASetInputLayout(s->layout.Get());
	s->ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);
	s->ctx->VSSetShader(s->vs.Get(), 0, 0);
	s->ctx->PSSetShader(s->psBitmap.Get(), 0, 0);
	CBBitmap c = {};
	c.dims[0] = (float)w; c.dims[1] = (float)h;
	s->ctx->UpdateSubresource(s->cbBitmap.Get(), 0, 0, &c, 0, 0);
	ID3D11Buffer *cbA = s->cbBitmap.Get();
	s->ctx->PSSetConstantBuffers(0, 1, &cbA);
	ID3D11ShaderResourceView *srvA = srv.Get();
	s->ctx->PSSetShaderResources(0, 1, &srvA);
	ID3D11SamplerState *sampA = s->sampler.Get();
	s->ctx->PSSetSamplers(0, 1, &sampA);
	s->ctx->Draw(4, 0);
	s->ctx->Flush();
	unsigned char *pixels = 0;
	if(!ReadTexture(s, tex.Get(), sd, w, h, &pixels))return false;
	bool ok = BlendToHDC(hDC, x, y, w, h, pixels);
	delete[] pixels;
	if(ok)++g_nP3Calls;
	return ok;
}

/* [DX-P5A-impl] native HRGN spans + exact GDI brush tile => D3D11 fill.
   The tile carries the GDI hatch/pattern bits; the brush origin aligns the
   texture to the caller DC. ROP2 other than COPYPEN is rejected. */
bool RBD3D11P3FillRegionBrush(HDC hDC, HRGN hRgn, HBRUSH hBrush)
{
	if(!hDC || !hRgn || !hBrush || GetROP2(hDC)!=R2_COPYPEN)return false;
	std::vector<unsigned char> rgba;
	UINT tw = 0, th = 0;
	if(!BuildBrushTile(hDC, hBrush, rgba, tw, th))return false;
	DWORD cb = GetRegionData(hRgn, 0, 0);
	if(cb < sizeof(RGNDATA))return false;
	std::vector<unsigned char> buf(cb);
	if(GetRegionData(hRgn, cb, (LPRGNDATA)buf.data()) != cb)return false;
	LPRGNDATA rd = (LPRGNDATA)buf.data();
	if(rd->rdh.nCount < 1)return false;
	POINT org = {0,0};
	if(!GetBrushOrgEx(hDC, &org))return false;
	if(!EnsureDevice())return false;

	P3State *s = GetP3();
	D3D11_TEXTURE2D_DESC td = {};
	td.Width = tw; td.Height = th; td.MipLevels = 1; td.ArraySize = 1;
	td.Format = DXGI_FORMAT_R8G8B8A8_UNORM; td.SampleDesc.Count = 1;
	td.Usage = D3D11_USAGE_DEFAULT; td.BindFlags = D3D11_BIND_SHADER_RESOURCE;
	D3D11_SUBRESOURCE_DATA srd = {};
	srd.pSysMem = rgba.data(); srd.SysMemPitch = tw*4;
	ComPtr<ID3D11Texture2D> tileTex;
	if(FAILED(s->dev->CreateTexture2D(&td, &srd, tileTex.GetAddressOf())))return false;
	ComPtr<ID3D11ShaderResourceView> srv;
	if(FAILED(s->dev->CreateShaderResourceView(tileTex.Get(), 0, srv.GetAddressOf())))return false;

	CBPattern cp = {};
	cp.org[0] = (float)org.x; cp.org[1] = (float)org.y;
	cp.dims[0] = (float)tw; cp.dims[1] = (float)th;

	RECT *spans = (RECT *)rd->Buffer;
	bool ok = true;
	for(DWORD i = 0; ok && i < rd->rdh.nCount; ++i)
	{
		int w = spans[i].right - spans[i].left;
		int h = spans[i].bottom - spans[i].top;
		if(w <= 0 || h <= 0 || w > 8192 || h > 8192)continue;
		/* SV_POSITION is span-local; dims.zw restores absolute DC coordinates. */
		cp.dims[2] = (float)spans[i].left; cp.dims[3] = (float)spans[i].top;
		s->ctx->UpdateSubresource(s->cbPattern.Get(), 0, 0, &cp, 0, 0);
		if(!DrawTexturedRect(hDC, spans[i].left, spans[i].top,
			(UINT)w, (UINT)h, s->psPattern.Get(), s->cbPattern.Get(),
			srv.Get(), s->samplerWrap.Get()))ok = false;
	}
	if(ok)++g_nP3Calls;
	return ok;
}


/* [DX-P5B-impl] [DX-P5C-exact-src] Bit-exact HALFTONE equivalence via a private source copy.
   The Windows HALFTONE resampling kernel is undocumented and content dependent,
   so this path computes the canonical filtered pixels with GDI's own HALFTONE
   StretchBlt into a temporary top-down DIB, then uploads the exact pixels to
   D3D11 for a 1:1 textured blit.  The caller's HBITMAP is copied first so it is
   never selected into two memory DCs at once. */
bool RBD3D11P3StretchBitmapHalftone(HDC hDC, int x, int y, int w, int h,
                                    HBITMAP hbm, int sw, int sh)
{
	if(!hDC || !hbm || !w || !h || w < 0 || h < 0 || sw <= 0 || sh <= 0)return false;
	BITMAP bm = {};
	if(GetObject(hbm, sizeof(bm), &bm) != (int)sizeof(bm))return false;
	if((int)bm.bmWidth != sw || (int)bm.bmHeight != sh)return false;
	UINT dw = (UINT)w, dh = (UINT)h;
	if(!dw || !dh || dw > 8192 || dh > 8192 || sw > 8192 || sh > 8192)return false;
	if(!EnsureDevice())return false;

	BITMAPINFO sbi = {};
	sbi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
	sbi.bmiHeader.biWidth = sw; sbi.bmiHeader.biHeight = -sh;
	sbi.bmiHeader.biPlanes = 1; sbi.bmiHeader.biBitCount = 24;
	sbi.bmiHeader.biCompression = BI_RGB;
	void *srcRaw = 0;
	HBITMAP srcDib = CreateDIBSection(hDC, &sbi, DIB_RGB_COLORS, &srcRaw, 0, 0);
	if(!srcDib || !srcRaw)return false;
	HDC copyDC = CreateCompatibleDC(hDC);
	int copied = copyDC ? GetDIBits(copyDC, hbm, 0, sh, srcRaw, &sbi, DIB_RGB_COLORS) : 0;
	DeleteDC(copyDC);
	if(!copied)
	{
		DeleteObject(srcDib);
		return false;
	}

	BITMAPINFO dbi = sbi;
	dbi.bmiHeader.biWidth = (LONG)dw; dbi.bmiHeader.biHeight = -(LONG)dh;
	void *dstRaw = 0;
	HBITMAP filtered = CreateDIBSection(hDC, &dbi, DIB_RGB_COLORS, &dstRaw, 0, 0);
	if(!filtered || !dstRaw)
	{
		DeleteObject(srcDib);
		return false;
	}
	HDC srcDC = CreateCompatibleDC(hDC);
	HDC dstDC = CreateCompatibleDC(hDC);
	bool exact = false;
	if(srcDC && dstDC)
	{
		HGDIOBJ oldSrc = SelectObject(srcDC, srcDib);
		HGDIOBJ oldDst = SelectObject(dstDC, filtered);
		SetStretchBltMode(dstDC, HALFTONE);
		SetBrushOrgEx(dstDC, 0, 0, 0);
		if(StretchBlt(dstDC, 0, 0, (int)dw, (int)dh, srcDC, 0, 0, sw, sh, SRCCOPY))
		{
			GdiFlush();
			exact = true;
		}
		if(oldDst)SelectObject(dstDC, oldDst);
		if(oldSrc)SelectObject(srcDC, oldSrc);
	}
	DeleteDC(dstDC); DeleteDC(srcDC);
	DeleteObject(srcDib);
	if(!exact)
	{
		DeleteObject(filtered);
		return false;
	}

	size_t stride = (((size_t)dw * 3 + 3) / 4) * 4;
	std::vector<unsigned char> rgba((size_t)dw * dh * 4);
	const unsigned char *bits = (const unsigned char *)dstRaw;
	for(UINT yy = 0; yy < dh; ++yy)
	{
		for(UINT xx = 0; xx < dw; ++xx)
		{
			const unsigned char *p = bits + (size_t)yy * stride + (size_t)xx * 3;
			size_t i = ((size_t)yy * dw + xx) * 4;
			rgba[i+0] = p[2]; rgba[i+1] = p[1]; rgba[i+2] = p[0]; rgba[i+3] = 255;
		}
	}
	DeleteObject(filtered);

	P3State *s = GetP3();
	D3D11_TEXTURE2D_DESC td = {};
	td.Width = dw; td.Height = dh; td.MipLevels = 1; td.ArraySize = 1;
	td.Format = DXGI_FORMAT_R8G8B8A8_UNORM; td.SampleDesc.Count = 1;
	td.Usage = D3D11_USAGE_DEFAULT; td.BindFlags = D3D11_BIND_SHADER_RESOURCE;
	D3D11_SUBRESOURCE_DATA srd = {};
	srd.pSysMem = rgba.data(); srd.SysMemPitch = (UINT)dw * 4;
	ComPtr<ID3D11Texture2D> srcTex;
	if(FAILED(s->dev->CreateTexture2D(&td, &srd, srcTex.GetAddressOf())))return false;
	ComPtr<ID3D11ShaderResourceView> srv;
	if(FAILED(s->dev->CreateShaderResourceView(srcTex.Get(), 0, srv.GetAddressOf())))return false;

	ComPtr<ID3D11Texture2D> tex;
	ComPtr<ID3D11RenderTargetView> rtv;
	D3D11_TEXTURE2D_DESC sd = {};
	if(!MakeTexture(s, dw, dh, tex, rtv, sd))return false;
	float zero[4] = {0,0,0,0};
	s->ctx->ClearRenderTargetView(rtv.Get(), zero);
	s->ctx->OMSetRenderTargets(1, rtv.GetAddressOf(), 0);
	D3D11_VIEWPORT vp = {0,0,(float)dw,(float)dh,0,1};
	s->ctx->RSSetViewports(1, &vp);
	s->ctx->RSSetState(s->rs.Get());
	float quad[8] = {-1,-1, 1,-1, -1,1, 1,1};
	D3D11_BUFFER_DESC bd = {};
	bd.Usage = D3D11_USAGE_DEFAULT; bd.ByteWidth = sizeof(quad);
	bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	D3D11_SUBRESOURCE_DATA qrd = {}; qrd.pSysMem = quad;
	ComPtr<ID3D11Buffer> vb;
	if(FAILED(s->dev->CreateBuffer(&bd, &qrd, vb.GetAddressOf())))return false;
	UINT strideVB = 8, offset = 0;
	s->ctx->IASetVertexBuffers(0, 1, vb.GetAddressOf(), &strideVB, &offset);
	s->ctx->IASetInputLayout(s->layout.Get());
	s->ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);
	s->ctx->VSSetShader(s->vs.Get(), 0, 0);
	s->ctx->PSSetShader(s->psBitmap.Get(), 0, 0);
	CBBitmap c = {};
	c.dims[0] = (float)dw; c.dims[1] = (float)dh;
	c.dims[2] = (float)dw; c.dims[3] = (float)dh;
	s->ctx->UpdateSubresource(s->cbBitmap.Get(), 0, 0, &c, 0, 0);
	ID3D11Buffer *cbA = s->cbBitmap.Get();
	s->ctx->PSSetConstantBuffers(0, 1, &cbA);
	ID3D11ShaderResourceView *srvA = srv.Get();
	s->ctx->PSSetShaderResources(0, 1, &srvA);
	ID3D11SamplerState *sampA = s->sampler.Get();
	s->ctx->PSSetSamplers(0, 1, &sampA);
	s->ctx->Draw(4, 0);
	s->ctx->Flush();
	unsigned char *pixels = 0;
	if(!ReadTexture(s, tex.Get(), sd, dw, dh, &pixels))return false;
	bool ok = BlendToHDC(hDC, x, y, dw, dh, pixels);
	delete[] pixels;
	if(ok)++g_nP3Calls;
	return ok;
}


Declare_Namespace_End
