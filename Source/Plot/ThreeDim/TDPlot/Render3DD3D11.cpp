#ifndef NOMINMAX
#define NOMINMAX 1
#endif

/*============================================================================*/
/*  Render3DD3D11.cpp - opt-in D3D11 backend for CChart 3D plots               */
/*                                                                            */
/*  Design constraints (same as the 2D backend work):                         */
/*   - default path is unchanged OpenGL; this module is dormant unless         */
/*     CChart::SetRenderBackend(kRenderBackendD3D11) selected it;               */
/*   - no exported symbol, no public header, no class-layout change;           */
/*   - renders into an offscreen D3D11 target and blits to the caller's HDC,    */
/*     so no swapchain/pixel-format conflict with the legacy WGL window;       */
/*   - any device/compile/resource failure disables the frame and falls back   */
/*     to the original GL renderer for that draw.                              */
/*============================================================================*/
#include "Render3DD3D11.h"
#include "../../Basic/Renderring/RenderBackend.h"

#include <d3d11.h>
#include <d3dcommon.h>
#include <d3dcompiler.h>
#include <wrl/client.h>

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <map>
#include <vector>

namespace NsCChart {

namespace {

using Microsoft::WRL::ComPtr;

/* Interleaved geometry vertex: pos(3), colour(4), uv(2) = 36 bytes. */
struct R3Vertex
{
    float x, y, z;
    float r, g, b, a;
    float u, v;
};

/* Text vertex: NDC pos(2), colour(4), uv(2) = 32 bytes. */
struct R3TextVertex
{
    float x, y;
    float r, g, b, a;
    float u, v;
};

static const char *kR3GeomVS =
    "struct VI { float3 pos:POSITION; float4 col:COLOR0; float2 uv:TEXCOORD0; };\n"
    "struct VO { float4 pos:SV_POSITION; float4 col:COLOR0; float2 uv:TEXCOORD0; };\n"
    "VO VS(VI i){ VO o; o.pos=float4(i.pos,1.0f); o.col=i.col; o.uv=i.uv; return o; }\n";

static const char *kR3GeomPS =
    "struct VO { float4 pos:SV_POSITION; float4 col:COLOR0; float2 uv:TEXCOORD0; };\n"
    "float4 PS(VO i):SV_Target{ return i.col; }\n";

static const char *kR3TextVS =
    "struct VI { float2 pos:POSITION; float4 col:COLOR0; float2 uv:TEXCOORD0; };\n"
    "struct VO { float4 pos:SV_POSITION; float4 col:COLOR0; float2 uv:TEXCOORD0; };\n"
    "VO VS(VI i){ VO o; o.pos=float4(i.pos,0.0f,1.0f); o.col=i.col; o.uv=i.uv; return o; }\n";

static const char *kR3TextPS =
    "Texture2D tex:register(t0);\n"
    "SamplerState samp:register(s0);\n"
    "struct VO { float4 pos:SV_POSITION; float4 col:COLOR0; float2 uv:TEXCOORD0; };\n"
    "float4 PS(VO i):SV_Target{ float4 c=i.col; c.a*=tex.Sample(samp,i.uv).a; return c; }\n";

struct R3State
{
    ID3D11Device *dev;
    ID3D11DeviceContext *ctx;
    int gen;

    ComPtr<ID3D11Texture2D> colorTex;
    ComPtr<ID3D11Texture2D> depthTex;
    ComPtr<ID3D11Texture2D> staging;
    ComPtr<ID3D11RenderTargetView> rtv;
    ComPtr<ID3D11DepthStencilView> dsv;

    ComPtr<ID3D11VertexShader> vsGeom;
    ComPtr<ID3D11PixelShader> psGeom;
    ComPtr<ID3D11VertexShader> vsText;
    ComPtr<ID3D11PixelShader> psText;
    ComPtr<ID3D11InputLayout> ilGeom;
    ComPtr<ID3D11InputLayout> ilText;

    ComPtr<ID3D11Buffer> vbGeom;
    ComPtr<ID3D11Buffer> vbText;
    size_t capGeom;
    size_t capText;

    ComPtr<ID3D11SamplerState> sampler;
    ComPtr<ID3D11DepthStencilState> dsState;
    ComPtr<ID3D11BlendState> blendState;
    ComPtr<ID3D11RasterizerState> rsState;

    std::map<GLuint, ComPtr<ID3D11ShaderResourceView> > textures;
    std::map<GLuint, ComPtr<ID3D11Buffer> > captured;
    GLuint nextCaptureKey;

    std::vector<BYTE> dib;
    int w, h;
    int vpX, vpY, vpW, vpH;

    bool frameOpen;
    bool active;
    bool shadersReady;

    float clear[4];
    bool depthTest;
    bool cull;
    bool blend;
    GLenum cullMode;
    GLenum depthFunc;
    float pointSize;
    float lineWidth;

    int colorMode;
    float flat[3];
    bool lit;                 /* [FIX 3D-LIGHT] Lambert enabled by SetLighting */
    float lightDir[3];
    float ambient;
    bool hcOn;
    float hcZExtent;
    int hcCount;
    float hcStops[8][4];

    R3State()
        : dev(0), ctx(0), gen(0), capGeom(0), capText(0), nextCaptureKey(1),
          w(0), h(0), vpX(0), vpY(0), vpW(1), vpH(1),
          frameOpen(false), active(false), shadersReady(false),
          clear{0.0f, 0.0f, 0.0f, 1.0f}, depthTest(false), cull(false), blend(false),
          cullMode(GL_BACK), depthFunc(GL_LEQUAL), pointSize(1.0f), lineWidth(1.0f),
          colorMode(0), flat{1.0f, 1.0f, 1.0f}, lit(false), lightDir{0.4f, 0.5f, 1.0f}, ambient(0.35f), hcOn(false), hcZExtent(1.0f), hcCount(0)
    {
        std::memset(hcStops, 0, sizeof(hcStops));
    }
};

static R3State g_r3;
static int g_r3FramesPresented = 0;
static int g_r3TextCalls = 0;
static int g_r3TextTexturesFound = 0;
static int g_r3LightVerts = 0;   /* [FIX 3D-LIGHT] vertices shaded by Lambert */
static int g_r3LightOverride = -1;  /* -1=normal, 0=off, 1=on (test hook) */

static void R3Log(const char *msg)
{
    OutputDebugStringA(msg);
    OutputDebugStringA("\n");
}

static bool R3Compile(ID3D11Device *dev, const char *src, const char *entry,
                      const char *target, ComPtr<ID3DBlob> &out)
{
    ComPtr<ID3DBlob> err;
    HRESULT hr = D3DCompile(src, std::strlen(src), 0, 0, 0, entry, target,
                            D3DCOMPILE_OPTIMIZATION_LEVEL3, 0, &out, &err);
    if(FAILED(hr) && err.Get())
    {
        R3Log((const char *)err->GetBufferPointer());
    }
    return SUCCEEDED(hr);
}

static void R3ReleaseResources()
{
    g_r3.colorTex.Reset();
    g_r3.depthTex.Reset();
    g_r3.staging.Reset();
    g_r3.rtv.Reset();
    g_r3.dsv.Reset();
    g_r3.vsGeom.Reset();
    g_r3.psGeom.Reset();
    g_r3.vsText.Reset();
    g_r3.psText.Reset();
    g_r3.ilGeom.Reset();
    g_r3.ilText.Reset();
    g_r3.vbGeom.Reset();
    g_r3.vbText.Reset();
    g_r3.sampler.Reset();
    g_r3.dsState.Reset();
    g_r3.blendState.Reset();
    g_r3.rsState.Reset();
    g_r3.textures.clear();
    g_r3.captured.clear();
    g_r3.capGeom = 0;
    g_r3.capText = 0;
    g_r3.w = g_r3.h = 0;
    g_r3.shadersReady = false;
}

static bool R3InitShaders()
{
    ID3D11Device *dev = g_r3.dev;
    if(!dev) return false;

    ComPtr<ID3DBlob> vsg, psg, vst, pst;
    if(!R3Compile(dev, kR3GeomVS, "VS", "vs_4_0", vsg)) return false;
    if(!R3Compile(dev, kR3GeomPS, "PS", "ps_4_0", psg)) return false;
    if(!R3Compile(dev, kR3TextVS, "VS", "vs_4_0", vst)) return false;
    if(!R3Compile(dev, kR3TextPS, "PS", "ps_4_0", pst)) return false;

    if(FAILED(dev->CreateVertexShader(vsg->GetBufferPointer(), vsg->GetBufferSize(), 0, &g_r3.vsGeom))) return false;
    if(FAILED(dev->CreatePixelShader(psg->GetBufferPointer(), psg->GetBufferSize(), 0, &g_r3.psGeom))) return false;
    if(FAILED(dev->CreateVertexShader(vst->GetBufferPointer(), vst->GetBufferSize(), 0, &g_r3.vsText))) return false;
    if(FAILED(dev->CreatePixelShader(pst->GetBufferPointer(), pst->GetBufferSize(), 0, &g_r3.psText))) return false;

    D3D11_INPUT_ELEMENT_DESC geomDesc[] = {
        { "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT,    0,  0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
        { "COLOR",    0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0 },
        { "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT,       0, 28, D3D11_INPUT_PER_VERTEX_DATA, 0 }
    };
    D3D11_INPUT_ELEMENT_DESC textDesc[] = {
        { "POSITION", 0, DXGI_FORMAT_R32G32_FLOAT,       0,  0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
        { "COLOR",    0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0,  8, D3D11_INPUT_PER_VERTEX_DATA, 0 },
        { "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT,       0, 24, D3D11_INPUT_PER_VERTEX_DATA, 0 }
    };
    if(FAILED(dev->CreateInputLayout(geomDesc, 3, vsg->GetBufferPointer(), vsg->GetBufferSize(), &g_r3.ilGeom))) return false;
    if(FAILED(dev->CreateInputLayout(textDesc, 3, vst->GetBufferPointer(), vst->GetBufferSize(), &g_r3.ilText))) return false;

    D3D11_SAMPLER_DESC sd;
    std::memset(&sd, 0, sizeof(sd));
    sd.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
    sd.AddressU = sd.AddressV = sd.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
    sd.ComparisonFunc = D3D11_COMPARISON_NEVER;
    sd.MinLOD = 0.0f;
    sd.MaxLOD = D3D11_FLOAT32_MAX;
    if(FAILED(dev->CreateSamplerState(&sd, &g_r3.sampler))) return false;

    g_r3.shadersReady = true;
    return true;
}

static bool R3EnsureDevice()
{
    void *pDev = 0, *pCtx = 0;
    int feature = 0, gen = 0;
    if(!RBSharedD3D11Acquire(&pDev, &pCtx, &feature, &gen)) return false;
    ID3D11Device *dev = (ID3D11Device *)pDev;
    ID3D11DeviceContext *ctx = (ID3D11DeviceContext *)pCtx;
    if(!dev || !ctx) return false;

    if(g_r3.dev && g_r3.gen == gen) return true;

    R3ReleaseResources();
    g_r3.dev = dev;
    g_r3.ctx = ctx;
    g_r3.gen = gen;

    if(FAILED(dev->GetDeviceRemovedReason()))
    {
        R3Log("[3D-DX] device removed on acquire; falling back to OpenGL");
        g_r3.dev = 0;
        g_r3.ctx = 0;
        return false;
    }
    if(!R3InitShaders())
    {
        R3Log("[3D-DX] shader init failed; falling back to OpenGL");
        g_r3.dev = 0;
        g_r3.ctx = 0;
        return false;
    }
    return true;
}

static bool R3CreateTargets(int w, int h)
{
    ID3D11Device *dev = g_r3.dev;
    if(!dev || w <= 0 || h <= 0) return false;

    g_r3.colorTex.Reset();
    g_r3.depthTex.Reset();
    g_r3.staging.Reset();
    g_r3.rtv.Reset();
    g_r3.dsv.Reset();
    g_r3.dib.clear();

    D3D11_TEXTURE2D_DESC td;
    std::memset(&td, 0, sizeof(td));
    td.Width = (UINT)w;
    td.Height = (UINT)h;
    td.MipLevels = 1;
    td.ArraySize = 1;
    td.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
    td.SampleDesc.Count = 1;
    td.Usage = D3D11_USAGE_DEFAULT;
    td.BindFlags = D3D11_BIND_RENDER_TARGET;
    if(FAILED(dev->CreateTexture2D(&td, 0, &g_r3.colorTex))) return false;
    if(FAILED(dev->CreateRenderTargetView(g_r3.colorTex.Get(), 0, &g_r3.rtv))) return false;

    std::memset(&td, 0, sizeof(td));
    td.Width = (UINT)w;
    td.Height = (UINT)h;
    td.MipLevels = 1;
    td.ArraySize = 1;
    td.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
    td.SampleDesc.Count = 1;
    td.Usage = D3D11_USAGE_DEFAULT;
    td.BindFlags = D3D11_BIND_DEPTH_STENCIL;
    if(FAILED(dev->CreateTexture2D(&td, 0, &g_r3.depthTex))) return false;
    if(FAILED(dev->CreateDepthStencilView(g_r3.depthTex.Get(), 0, &g_r3.dsv))) return false;

    std::memset(&td, 0, sizeof(td));
    td.Width = (UINT)w;
    td.Height = (UINT)h;
    td.MipLevels = 1;
    td.ArraySize = 1;
    td.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
    td.SampleDesc.Count = 1;
    td.Usage = D3D11_USAGE_STAGING;
    td.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
    if(FAILED(dev->CreateTexture2D(&td, 0, &g_r3.staging))) return false;

    g_r3.dib.resize((size_t)w * (size_t)h * 4);
    g_r3.w = w;
    g_r3.h = h;
    return true;
}

static D3D11_COMPARISON_FUNC R3DepthFunc(GLenum f)
{
    switch(f)
    {
    case GL_NEVER:    return D3D11_COMPARISON_NEVER;
    case GL_LESS:     return D3D11_COMPARISON_LESS;
    case GL_EQUAL:    return D3D11_COMPARISON_EQUAL;
    case GL_LEQUAL:   return D3D11_COMPARISON_LESS_EQUAL;
    case GL_GREATER:  return D3D11_COMPARISON_GREATER;
    case GL_NOTEQUAL: return D3D11_COMPARISON_NOT_EQUAL;
    case GL_GEQUAL:   return D3D11_COMPARISON_GREATER_EQUAL;
    default:          return D3D11_COMPARISON_ALWAYS;
    }
}

static void R3ApplyStates()
{
    ID3D11Device *dev = g_r3.dev;
    ID3D11DeviceContext *ctx = g_r3.ctx;
    if(!dev || !ctx) return;

    D3D11_RASTERIZER_DESC rd;
    std::memset(&rd, 0, sizeof(rd));
    rd.FillMode = D3D11_FILL_SOLID;
    rd.CullMode = g_r3.cull
        ? (g_r3.cullMode == GL_FRONT ? D3D11_CULL_FRONT : D3D11_CULL_BACK)
        : D3D11_CULL_NONE;
    rd.FrontCounterClockwise = TRUE;   /* GL default winding */
    rd.DepthClipEnable = TRUE;
    g_r3.rsState.Reset();
    if(SUCCEEDED(dev->CreateRasterizerState(&rd, &g_r3.rsState)))
        ctx->RSSetState(g_r3.rsState.Get());

    D3D11_DEPTH_STENCIL_DESC dd;
    std::memset(&dd, 0, sizeof(dd));
    dd.DepthEnable = g_r3.depthTest ? TRUE : FALSE;
    dd.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
    dd.DepthFunc = R3DepthFunc(g_r3.depthFunc);
    dd.StencilEnable = FALSE;
    g_r3.dsState.Reset();
    if(SUCCEEDED(dev->CreateDepthStencilState(&dd, &g_r3.dsState)))
        ctx->OMSetDepthStencilState(g_r3.dsState.Get(), 0);

    D3D11_BLEND_DESC bd;
    std::memset(&bd, 0, sizeof(bd));
    bd.RenderTarget[0].BlendEnable = g_r3.blend ? TRUE : FALSE;
    bd.RenderTarget[0].SrcBlend = D3D11_BLEND_SRC_ALPHA;
    bd.RenderTarget[0].DestBlend = D3D11_BLEND_INV_SRC_ALPHA;
    bd.RenderTarget[0].BlendOp = D3D11_BLEND_OP_ADD;
    bd.RenderTarget[0].SrcBlendAlpha = D3D11_BLEND_ONE;
    bd.RenderTarget[0].DestBlendAlpha = D3D11_BLEND_INV_SRC_ALPHA;
    bd.RenderTarget[0].BlendOpAlpha = D3D11_BLEND_OP_ADD;
    bd.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;
    g_r3.blendState.Reset();
    if(SUCCEEDED(dev->CreateBlendState(&bd, &g_r3.blendState)))
        ctx->OMSetBlendState(g_r3.blendState.Get(), 0, 0xFFFFFFFF);

    D3D11_VIEWPORT vp;
    vp.TopLeftX = (FLOAT)g_r3.vpX;
    vp.TopLeftY = (FLOAT)g_r3.vpY;
    vp.Width = (FLOAT)(g_r3.vpW > 0 ? g_r3.vpW : 1);
    vp.Height = (FLOAT)(g_r3.vpH > 0 ? g_r3.vpH : 1);
    vp.MinDepth = 0.0f;
    vp.MaxDepth = 1.0f;
    ctx->RSSetViewports(1, &vp);
}

static bool R3EnsureBuffer(ComPtr<ID3D11Buffer> &buf, size_t &cap, size_t need)
{
    if(buf && cap >= need) return true;
    size_t newCap = cap ? cap : 1024;
    while(newCap < need) newCap *= 2;

    D3D11_BUFFER_DESC bd;
    std::memset(&bd, 0, sizeof(bd));
    bd.ByteWidth = (UINT)(newCap * sizeof(R3Vertex));
    bd.Usage = D3D11_USAGE_DYNAMIC;
    bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
    bd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    ComPtr<ID3D11Buffer> tmp;
    if(FAILED(g_r3.dev->CreateBuffer(&bd, 0, &tmp))) return false;
    buf = tmp;
    cap = newCap;
    return true;
}

static bool R3EnsureTextBuffer(size_t need)
{
    size_t newCap = g_r3.capText ? g_r3.capText : 512;
    if(g_r3.vbText && g_r3.capText >= need) return true;
    while(newCap < need) newCap *= 2;

    D3D11_BUFFER_DESC bd;
    std::memset(&bd, 0, sizeof(bd));
    bd.ByteWidth = (UINT)(newCap * sizeof(R3TextVertex));
    bd.Usage = D3D11_USAGE_DYNAMIC;
    bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
    bd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    ComPtr<ID3D11Buffer> tmp;
    if(FAILED(g_r3.dev->CreateBuffer(&bd, 0, &tmp))) return false;
    g_r3.vbText = tmp;
    g_r3.capText = newCap;
    return true;
}

static D3D11_PRIMITIVE_TOPOLOGY R3Topology(GLenum mode)
{
    switch(mode)
    {
    case GL_LINES:         return D3D11_PRIMITIVE_TOPOLOGY_LINELIST;
    case GL_LINE_STRIP:    return D3D11_PRIMITIVE_TOPOLOGY_LINESTRIP;
    case GL_LINE_LOOP:     return D3D11_PRIMITIVE_TOPOLOGY_LINESTRIP;
    case GL_TRIANGLE_STRIP:return D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP;
    default:               return D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
    }
}

static void R3Expand(const std::vector<TDVertex> &v, GLenum mode,
                     std::vector<TDVertex> &out, GLenum &outMode)
{
    outMode = mode;
    if(mode == GL_QUADS)
    {
        out.reserve((v.size() / 4) * 6);
        for(size_t i = 0; i + 3 < v.size(); i += 4)
        {
            out.push_back(v[i]); out.push_back(v[i + 1]); out.push_back(v[i + 2]);
            out.push_back(v[i]); out.push_back(v[i + 2]); out.push_back(v[i + 3]);
        }
        outMode = GL_TRIANGLES;
    }
    else if(mode == GL_QUAD_STRIP)
    {
        for(size_t i = 0; i + 3 < v.size(); i += 2)
        {
            out.push_back(v[i]); out.push_back(v[i + 1]); out.push_back(v[i + 3]);
            out.push_back(v[i]); out.push_back(v[i + 3]); out.push_back(v[i + 2]);
        }
        outMode = GL_TRIANGLES;
    }
    else if(mode == GL_POLYGON)
    {
        for(size_t i = 1; i + 1 < v.size(); ++i)
        {
            out.push_back(v[0]); out.push_back(v[i]); out.push_back(v[i + 1]);
        }
        outMode = GL_TRIANGLES;
    }
    else
    {
        out = v;
    }
}

static void R3HeightColor(float z, float out[3])
{
    const GLuint n = (GLuint)std::max(1, g_r3.hcCount);
    float t = g_r3.hcZExtent != 0.0f ? z / g_r3.hcZExtent : 0.0f;
    t = std::max(0.0f, std::min(1.0f, t));
    out[0] = g_r3.hcStops[0][1];
    out[1] = g_r3.hcStops[0][2];
    out[2] = g_r3.hcStops[0][3];
    for(GLuint i = 0; i + 1 < n && i < 7; ++i)
    {
        float p0 = g_r3.hcStops[i][0];
        float p1 = g_r3.hcStops[i + 1][0];
        if(t >= p0 && t <= p1)
        {
            float k = (std::fabs(p1 - p0) > 1e-5f) ? (t - p0) / (p1 - p0) : 0.0f;
            out[0] = g_r3.hcStops[i][1]     + k * (g_r3.hcStops[i + 1][1] - g_r3.hcStops[i][1]);
            out[1] = g_r3.hcStops[i][2]     + k * (g_r3.hcStops[i + 1][2] - g_r3.hcStops[i][2]);
            out[2] = g_r3.hcStops[i][3]     + k * (g_r3.hcStops[i + 1][3] - g_r3.hcStops[i][3]);
            break;
        }
    }
}

static void R3Transform(const TDVertex &src, const float mvp[16], R3Vertex &out)
{
    float cx = mvp[0] * src.x + mvp[4] * src.y + mvp[8]  * src.z + mvp[12];
    float cy = mvp[1] * src.x + mvp[5] * src.y + mvp[9]  * src.z + mvp[13];
    float cz = mvp[2] * src.x + mvp[6] * src.y + mvp[10] * src.z + mvp[14];
    float cw = mvp[3] * src.x + mvp[7] * src.y + mvp[11] * src.z + mvp[15];
    if(std::fabs(cw) < 1e-8f) cw = 1e-8f;
    out.x = cx / cw;
    out.y = cy / cw;
    out.z = 0.5f * (cz / cw) + 0.5f;   /* GL [-1,1] -> D3D [0,1] */
    out.a = 1.0f;
    out.u = src.tx;
    out.v = src.ty;

    if(g_r3.colorMode == 1)
    {
        out.r = g_r3.flat[0];
        out.g = g_r3.flat[1];
        out.b = g_r3.flat[2];
    }
    else if(g_r3.colorMode == 2)
    {
        float col[3];
        R3HeightColor(src.z, col);
        out.r = col[0]; out.g = col[1]; out.b = col[2];
        /* [FIX 3D-LIGHT] CPU Lambert on the analytic normal (model space),
           matching the legacy GL_LIGHT0 direction from CTDGL::SetLighting.
           Only the height-coloured surface fill enters this branch; overlay
           lines/points and flat axis walls stay unlit, as on the GL path. */
        if(g_r3.lit && g_r3LightOverride != 0)
        {
            float nl = sqrtf(src.nx*src.nx + src.ny*src.ny + src.nz*src.nz);
            if(nl > 1e-6f)
            {
                float ll = sqrtf(g_r3.lightDir[0]*g_r3.lightDir[0] +
                                 g_r3.lightDir[1]*g_r3.lightDir[1] +
                                 g_r3.lightDir[2]*g_r3.lightDir[2]);
                float d = 0.0f;
                if(ll > 1e-6f)
                {
                    d = (src.nx*g_r3.lightDir[0] + src.ny*g_r3.lightDir[1] +
                         src.nz*g_r3.lightDir[2]) / (nl*ll);
                    if(d < 0.0f) d = 0.0f;
                    if(d > 1.0f) d = 1.0f;
                }
                float f = g_r3.ambient + (1.0f - g_r3.ambient) * d;
                out.r *= f; out.g *= f; out.b *= f;
                ++g_r3LightVerts;
            }
        }
    }
    else
    {
        out.r = src.r; out.g = src.g; out.b = src.b;
    }
}

static void R3AddPointQuad(const R3Vertex &p, std::vector<R3Vertex> &out)
{
    float s = std::max(2.0f, g_r3.pointSize);
    float dx = s / (float)std::max(1, g_r3.vpW);
    float dy = s / (float)std::max(1, g_r3.vpH);
    R3Vertex q[4] = { p, p, p, p };
    q[0].x -= dx; q[0].y += dy;
    q[1].x -= dx; q[1].y -= dy;
    q[2].x += dx; q[2].y -= dy;
    q[3].x += dx; q[3].y += dy;
    out.push_back(q[0]); out.push_back(q[1]); out.push_back(q[2]);
    out.push_back(q[0]); out.push_back(q[2]); out.push_back(q[3]);
}

static void R3DrawGeometry(const std::vector<R3Vertex> &verts,
                           D3D11_PRIMITIVE_TOPOLOGY topo)
{
    if(verts.empty()) return;
    ID3D11DeviceContext *ctx = g_r3.ctx;
    if(!ctx || !R3EnsureBuffer(g_r3.vbGeom, g_r3.capGeom, verts.size())) return;

    D3D11_MAPPED_SUBRESOURCE mr;
    if(FAILED(ctx->Map(g_r3.vbGeom.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mr))) return;
    std::memcpy(mr.pData, verts.data(), verts.size() * sizeof(R3Vertex));
    ctx->Unmap(g_r3.vbGeom.Get(), 0);

    UINT stride = sizeof(R3Vertex);
    UINT offset = 0;
    ctx->IASetVertexBuffers(0, 1, g_r3.vbGeom.GetAddressOf(), &stride, &offset);
    ctx->IASetInputLayout(g_r3.ilGeom.Get());
    ctx->IASetPrimitiveTopology(topo);
    ctx->VSSetShader(g_r3.vsGeom.Get(), 0, 0);
    ctx->PSSetShader(g_r3.psGeom.Get(), 0, 0);
    ctx->Draw((UINT)verts.size(), 0);
}

} // namespace

bool TD3D11IsActive() { return g_r3.active; }
int TD3D11LastFrameSucceeded() { return g_r3FramesPresented; }
void TD3D11TextStats(int *calls, int *texturesFound)
{
    if(calls) *calls = g_r3TextCalls;
    if(texturesFound) *texturesFound = g_r3TextTexturesFound;
}

bool TD3D11BeginFrame(HDC hDC, const RECT &rect)
{
    (void)hDC;
    if(RBGetCurrentBackend() != kRenderBackendD3D11) return false;
    int w = (int)std::labs((long)rect.right - (long)rect.left);
    int h = (int)std::labs((long)rect.bottom - (long)rect.top);
    if(w <= 0 || h <= 0) return false;
    if(!R3EnsureDevice()) return false;
    if(!g_r3.rtv || w != g_r3.w || h != g_r3.h)
    {
        if(!R3CreateTargets(w, h)) return false;
    }
    if(FAILED(g_r3.dev->GetDeviceRemovedReason()))
    {
        RBSharedD3D11Invalidate();
        R3ReleaseResources();
        g_r3.dev = 0;
        g_r3.ctx = 0;
        return false;
    }

    g_r3.frameOpen = true;
    g_r3.active = true;
    g_r3.vpX = 0;
    g_r3.vpY = 0;
    g_r3.vpW = w;
    g_r3.vpH = h;
    g_r3.ctx->OMSetRenderTargets(1, g_r3.rtv.GetAddressOf(), g_r3.dsv.Get());
    R3ApplyStates();
    return true;
}

void TD3D11EndFrame(HDC hDC, const RECT &rect)
{
    if(!g_r3.frameOpen || !g_r3.ctx || !g_r3.staging.Get()) return;

    g_r3.ctx->OMSetRenderTargets(0, 0, 0);
    g_r3.ctx->CopyResource(g_r3.staging.Get(), g_r3.colorTex.Get());

    D3D11_MAPPED_SUBRESOURCE mr;
    if(SUCCEEDED(g_r3.ctx->Map(g_r3.staging.Get(), 0, D3D11_MAP_READ, 0, &mr)))
    {
        const BYTE *src = (const BYTE *)mr.pData;
        for(int y = 0; y < g_r3.h; ++y)
        {
            std::memcpy(&g_r3.dib[(size_t)y * (size_t)g_r3.w * 4],
                        src + (size_t)y * mr.RowPitch,
                        (size_t)g_r3.w * 4);
        }
        g_r3.ctx->Unmap(g_r3.staging.Get(), 0);

        BITMAPINFO bmi;
        std::memset(&bmi, 0, sizeof(bmi));
        bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bmi.bmiHeader.biWidth = g_r3.w;
        bmi.bmiHeader.biHeight = -g_r3.h;    /* top-down, matches D3D rows */
        bmi.bmiHeader.biPlanes = 1;
        bmi.bmiHeader.biBitCount = 32;
        bmi.bmiHeader.biCompression = BI_RGB;
        StretchDIBits(hDC, rect.left, rect.top, g_r3.w, g_r3.h,
                      0, 0, g_r3.w, g_r3.h, g_r3.dib.data(), &bmi,
                      DIB_RGB_COLORS, SRCCOPY);
        ++g_r3FramesPresented;
    }

    g_r3.frameOpen = false;
    g_r3.active = false;
}

void TD3D11Release()
{
    g_r3.frameOpen = false;
    g_r3.active = false;
    R3ReleaseResources();
    g_r3.dev = 0;
    g_r3.ctx = 0;
}

void TD3D11SetViewport(int x, int y, int w, int h)
{
    if(!g_r3.active) return;
    g_r3.vpX = x;
    g_r3.vpY = y;
    g_r3.vpW = w;
    g_r3.vpH = h;
    D3D11_VIEWPORT vp;
    vp.TopLeftX = (FLOAT)x; vp.TopLeftY = (FLOAT)y;
    vp.Width = (FLOAT)(w > 0 ? w : 1); vp.Height = (FLOAT)(h > 0 ? h : 1);
    vp.MinDepth = 0.0f; vp.MaxDepth = 1.0f;
    if(g_r3.ctx) g_r3.ctx->RSSetViewports(1, &vp);
}

void TD3D11Enable(GLenum cap)
{
    if(!g_r3.active) return;
    if(cap == GL_DEPTH_TEST) g_r3.depthTest = true;
    else if(cap == GL_CULL_FACE) g_r3.cull = true;
    else if(cap == GL_BLEND) g_r3.blend = true;
}

void TD3D11Disable(GLenum cap)
{
    if(!g_r3.active) return;
    if(cap == GL_DEPTH_TEST) g_r3.depthTest = false;
    else if(cap == GL_CULL_FACE) g_r3.cull = false;
    else if(cap == GL_BLEND) g_r3.blend = false;
}

bool TD3D11IsEnabled(GLenum cap)
{
    if(!g_r3.active) return false;
    if(cap == GL_DEPTH_TEST) return g_r3.depthTest;
    if(cap == GL_CULL_FACE) return g_r3.cull;
    if(cap == GL_BLEND) return g_r3.blend;
    return false;
}

void TD3D11CullFace(GLenum mode)
{
    if(g_r3.active) g_r3.cullMode = mode;
}

void TD3D11DepthFunc(GLenum func)
{
    if(g_r3.active) g_r3.depthFunc = func;
}

void TD3D11Clear(GLbitfield mask)
{
    if(!g_r3.active || !g_r3.ctx) return;
    if(mask & GL_COLOR_BUFFER_BIT)
        g_r3.ctx->ClearRenderTargetView(g_r3.rtv.Get(), g_r3.clear);
    if(mask & GL_DEPTH_BUFFER_BIT)
        g_r3.ctx->ClearDepthStencilView(g_r3.dsv.Get(), D3D11_CLEAR_DEPTH, 1.0f, 0);
}

void TD3D11ClearColor(float r, float g, float b, float a)
{
    g_r3.clear[0] = r; g_r3.clear[1] = g; g_r3.clear[2] = b; g_r3.clear[3] = a;
}

void TD3D11PointSize(float s)  { g_r3.pointSize = s; }
void TD3D11LineWidth(float w)  { g_r3.lineWidth = w; }

void TD3D11SetColorMode(int mode) { g_r3.colorMode = mode; }
/* [FIX 3D-LIGHT] public (still internal-linkage) lighting state setters. */
void TD3D11SetLighting(bool on, float dx, float dy, float dz, float ambient)
{
    g_r3.lit = on;
    g_r3.lightDir[0] = dx; g_r3.lightDir[1] = dy; g_r3.lightDir[2] = dz;
    g_r3.ambient = ambient;
}
void TD3D11LightingStats(int *litVerts)
{
    if(litVerts) *litVerts = g_r3LightVerts;
}
void TD3D11SetLightingOverride(int mode)
{
    g_r3LightOverride = (mode < 0) ? -1 : ((mode > 1) ? 1 : mode);
}
int TD3D11ReadFrame(DWORD *px, int capacity)
{
    int n = (int)(g_r3.dib.size() / 4);
    if(!px || capacity < n) return -n;   /* caller sizes from |return| */
    if(n > 0) std::memcpy(px, g_r3.dib.data(), (size_t)n * 4);
    return n;
}
void TD3D11SetFlatColor(float r, float g, float b)
{
    g_r3.flat[0] = r; g_r3.flat[1] = g; g_r3.flat[2] = b;
}
void TD3D11SetHeightColor(bool on, float zExtent, int count, const float stops[][4])
{
    g_r3.hcOn = on;
    g_r3.hcZExtent = zExtent;
    g_r3.hcCount = std::max(0, std::min(8, count));
    for(int i = 0; i < g_r3.hcCount; ++i)
        for(int k = 0; k < 4; ++k)
            g_r3.hcStops[i][k] = stops[i][k];
}

void TD3D11UploadTexture(GLuint key, int w, int h, const void *rgba)
{
    if(!key || !g_r3.dev || w <= 0 || h <= 0 || !rgba) return;
    D3D11_TEXTURE2D_DESC td;
    std::memset(&td, 0, sizeof(td));
    td.Width = (UINT)w;
    td.Height = (UINT)h;
    td.MipLevels = 1;
    td.ArraySize = 1;
    td.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
    td.SampleDesc.Count = 1;
    td.Usage = D3D11_USAGE_DEFAULT;
    td.BindFlags = D3D11_BIND_SHADER_RESOURCE;

    D3D11_SUBRESOURCE_DATA sd;
    std::memset(&sd, 0, sizeof(sd));
    sd.pSysMem = rgba;
    sd.SysMemPitch = (UINT)(w * 4);

    ComPtr<ID3D11Texture2D> tex;
    if(FAILED(g_r3.dev->CreateTexture2D(&td, &sd, &tex))) return;
    ComPtr<ID3D11ShaderResourceView> srv;
    if(FAILED(g_r3.dev->CreateShaderResourceView(tex.Get(), 0, &srv))) return;
    g_r3.textures[key] = srv;
}

bool TD3D11HasTexture(GLuint key)
{
    return key != 0 && g_r3.textures.find(key) != g_r3.textures.end();
}

void TD3D11DrawImmediate(const std::vector<TDVertex> &verts, GLenum mode)
{
    if(!g_r3.active || verts.empty()) return;
    float mvp[16];
    TDGL().GetMVP(mvp);

    /* Immediate batches in TDGL are overlay lines/points: always per-vertex colour. */
    const int savedMode = g_r3.colorMode;
    g_r3.colorMode = 0;
    R3ApplyStates();

    std::vector<TDVertex> expanded;
    GLenum outMode = mode;
    R3Expand(verts, mode, expanded, outMode);

    std::vector<R3Vertex> out;
    out.reserve(expanded.size() * 2);
    for(size_t i = 0; i < expanded.size(); ++i)
    {
        R3Vertex v;
        R3Transform(expanded[i], mvp, v);
        out.push_back(v);
    }
    if(outMode == GL_POINTS)
    {
        std::vector<R3Vertex> quads;
        quads.reserve(out.size() * 6);
        for(size_t i = 0; i < out.size(); ++i) R3AddPointQuad(out[i], quads);
        out.swap(quads);
        R3DrawGeometry(out, D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    }
    else
    {
        if(outMode == GL_LINE_LOOP && out.size() > 1) out.push_back(out[0]);
        R3DrawGeometry(out, R3Topology(outMode));
    }
    g_r3.colorMode = savedMode;
}

void TD3D11Replay(const TDCapturedGeom &geom, bool heightColor)
{
    if(!g_r3.active || geom.verts.empty()) return;
    float mvp[16];
    TDGL().GetMVP(mvp);

    const int savedMode = g_r3.colorMode;
    const bool savedDepth = g_r3.depthTest;
    const bool savedCull = g_r3.cull;
    const bool savedBlend = g_r3.blend;
    const float savedFlat[3] = { g_r3.flat[0], g_r3.flat[1], g_r3.flat[2] };

    g_r3.blend = true;
    if(!heightColor) g_r3.cull = false;
    R3ApplyStates();

    for(size_t gi = 0; gi < geom.groups.size(); ++gi)
    {
        const TDGeomGroup &grp = geom.groups[gi];
        if(!grp.count) continue;
        bool isTri = (grp.mode == GL_TRIANGLES || grp.mode == GL_TRIANGLE_STRIP || grp.mode == GL_TRIANGLE_FAN);
        bool isPoint = (grp.mode == GL_POINTS);
        if(isTri && heightColor)
        {
            g_r3.colorMode = 2;
        }
        else if(isTri)
        {
            g_r3.colorMode = 1;
            g_r3.flat[0] = grp.col[0];
            g_r3.flat[1] = grp.col[1];
            g_r3.flat[2] = grp.col[2];
        }
        else
        {
            g_r3.colorMode = 0;
        }
        g_r3.depthTest = isPoint ? false : savedDepth;
        g_r3.pointSize = grp.pointSize;
        g_r3.lineWidth = grp.lineWidth;
        R3ApplyStates();

        std::vector<R3Vertex> out;
        out.reserve(grp.count * (isPoint ? 6 : 1));
        size_t end = std::min(geom.verts.size(), grp.offset + grp.count);
        for(size_t i = grp.offset; i < end; ++i)
        {
            R3Vertex v;
            R3Transform(geom.verts[i], mvp, v);
            if(isPoint) R3AddPointQuad(v, out);
            else out.push_back(v);
        }
        D3D11_PRIMITIVE_TOPOLOGY topo = isPoint
            ? D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST
            : R3Topology(grp.mode);
        if(!isPoint && grp.mode == GL_LINE_LOOP && out.size() > 1) out.push_back(out[0]);
        R3DrawGeometry(out, topo);
    }

    g_r3.colorMode = savedMode;
    g_r3.depthTest = savedDepth;
    g_r3.cull = savedCull;
    g_r3.blend = savedBlend;
    g_r3.flat[0] = savedFlat[0];
    g_r3.flat[1] = savedFlat[1];
    g_r3.flat[2] = savedFlat[2];
    R3ApplyStates();
}

void TD3D11DrawText(const float *quads, const float *uvs, int count,
                    GLuint tex, const float color[4])
{
    if(!g_r3.active || !quads || !uvs || count <= 0 || !g_r3.dev) return;
    ++g_r3TextCalls;
    std::map<GLuint, ComPtr<ID3D11ShaderResourceView> >::iterator it = g_r3.textures.find(tex);
    if(it == g_r3.textures.end()) return;
    ++g_r3TextTexturesFound;
    if(!R3EnsureTextBuffer((size_t)count * 6)) return;

    std::vector<R3TextVertex> verts;
    verts.reserve((size_t)count * 6);
    for(int i = 0; i < count; ++i)
    {
        const float *q = quads + (size_t)i * 8;
        const float *t = uvs + (size_t)i * 4;
        int idx[6] = { 0, 1, 2, 0, 2, 3 };
        for(int k = 0; k < 6; ++k)
        {
            R3TextVertex v;
            v.x = q[idx[k] * 2];
            v.y = q[idx[k] * 2 + 1];
            v.r = color[0]; v.g = color[1]; v.b = color[2]; v.a = 1.0f;
            /* q corners are TL, BL, BR, TR. Atlas rect is (u0,v0,u1,v1). */
            v.u = (idx[k] >= 2) ? t[2] : t[0];
            v.v = (idx[k] == 1 || idx[k] == 2) ? t[3] : t[1];
            verts.push_back(v);
        }
    }

    const bool savedDepth = g_r3.depthTest;
    const bool savedCull = g_r3.cull;
    const bool savedBlend = g_r3.blend;
    g_r3.depthTest = false;
    g_r3.cull = false;
    g_r3.blend = true;
    R3ApplyStates();

    ID3D11DeviceContext *ctx = g_r3.ctx;
    D3D11_MAPPED_SUBRESOURCE mr;
    if(SUCCEEDED(ctx->Map(g_r3.vbText.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mr)))
    {
        std::memcpy(mr.pData, verts.data(), verts.size() * sizeof(R3TextVertex));
        ctx->Unmap(g_r3.vbText.Get(), 0);

        UINT stride = sizeof(R3TextVertex);
        UINT offset = 0;
        ctx->IASetVertexBuffers(0, 1, g_r3.vbText.GetAddressOf(), &stride, &offset);
        ctx->IASetInputLayout(g_r3.ilText.Get());
        ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
        ctx->VSSetShader(g_r3.vsText.Get(), 0, 0);
        ctx->PSSetShader(g_r3.psText.Get(), 0, 0);
        ctx->PSSetShaderResources(0, 1, it->second.GetAddressOf());
        ctx->PSSetSamplers(0, 1, g_r3.sampler.GetAddressOf());
        ctx->Draw((UINT)verts.size(), 0);

        ID3D11ShaderResourceView *nullSrv = 0;
        ctx->PSSetShaderResources(0, 1, &nullSrv);
    }

    g_r3.depthTest = savedDepth;
    g_r3.cull = savedCull;
    g_r3.blend = savedBlend;
    R3ApplyStates();
}

void TD3D11FreeCaptured(TDCapturedGeom &geom)
{
    if(!geom.vbo) return;
    g_r3.captured.erase(geom.vbo);
    geom.vbo = 0;
    geom.gpuValid = false;
}

} // namespace NsCChart
