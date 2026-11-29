#ifndef NOMINMAX
#define NOMINMAX 1
#endif

#include "D3d11Backend.h"

#include <windows.h>
#include <d3d11.h>
#include <d3dcompiler.h>
#include <dxgi.h>

#include <cstdio>
#include <cstring>
#include <vector>

namespace NsCChart { namespace Core {

namespace {

void AsciiAdapterName(const WCHAR *wide, char *out, size_t cap)
{
    size_t j = 0;
    if(!wide || cap == 0) { if(cap) out[0] = 0; return; }
    for(size_t i = 0; wide[i] && j + 1 < cap; ++i)
    {
        WCHAR c = wide[i];
        out[j++] = (c >= 32 && c < 127) ? (char)c : '?';
    }
    out[j] = 0;
}

int AdapterPreference(unsigned vendorId, unsigned deviceId,
                      bool software, const char *name)
{
    return CcD3d11AdapterPreference(vendorId, deviceId, software, name);
}

const char *FeatureLevelName(D3D_FEATURE_LEVEL level)
{
    if(level == D3D_FEATURE_LEVEL_11_0) return "11_0";
    if(level == D3D_FEATURE_LEVEL_10_1) return "10_1";
    if(level == D3D_FEATURE_LEVEL_10_0) return "10_0";
    return "unknown";
}

void EnumerateAdapterList(IDXGIFactory1 *factory,
                          std::vector<CcD3d11AdapterInfo> *out,
                          int *hardwareCount)
{
    if(out) out->clear();
    if(hardwareCount) *hardwareCount = 0;
    if(!factory || !out) return;
    UINT i = 0;
    IDXGIAdapter1 *a = 0;
    while(SUCCEEDED(factory->EnumAdapters1(i, &a)) && a)
    {
        DXGI_ADAPTER_DESC1 d;
        std::memset(&d, 0, sizeof(d));
        if(SUCCEEDED(a->GetDesc1(&d)))
        {
            CcD3d11AdapterInfo info;
            AsciiAdapterName(d.Description, info.name, sizeof(info.name));
            info.vendorId = d.VendorId;
            info.deviceId = d.DeviceId;
            info.software = (d.Flags & DXGI_ADAPTER_FLAG_SOFTWARE) != 0 ||
                            (d.VendorId == 0x1414 && d.DeviceId == 0x8C);
            info.preference = CcD3d11AdapterPreference(info.vendorId, info.deviceId,
                                                info.software, info.name);
            if(!info.software && hardwareCount) ++*hardwareCount;
            out->push_back(info);
        }
        a->Release();
        a = 0;
        ++i;
    }
}

/* Passthrough geometry shaders: P4 Transform3DCore already applied the MVP,
   the cw guard, the GL->D3D depth mapping and colour/Lambert shading. */
static const char *kGeomVS =
    "struct VI { float3 pos:POSITION; float4 col:COLOR0; float2 uv:TEXCOORD0; };\n"
    "struct VO { float4 pos:SV_POSITION; float4 col:COLOR0; float2 uv:TEXCOORD0; };\n"
    "VO VS(VI i){ VO o; o.pos=float4(i.pos,1.0f); o.col=i.col; o.uv=i.uv; return o; }\n";
static const char *kGeomPS =
    "struct VO { float4 pos:SV_POSITION; float4 col:COLOR0; float2 uv:TEXCOORD0; };\n"
    "float4 PS(VO i):SV_Target{ return i.col; }\n";

static D3D11_PRIMITIVE_TOPOLOGY ToTopo(Cc3DPrim prim)
{
    switch (prim)
    {
    case k3DPoints:        return D3D11_PRIMITIVE_TOPOLOGY_POINTLIST;
    case k3DLines:         return D3D11_PRIMITIVE_TOPOLOGY_LINELIST;
    case k3DLineStrip:     return D3D11_PRIMITIVE_TOPOLOGY_LINESTRIP;
    case k3DLineLoop:      return D3D11_PRIMITIVE_TOPOLOGY_LINESTRIP; /* D3D11 has no line loop */
    case k3DTriangles:     return D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
    case k3DTriangleStrip: return D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP;
    case k3DTriangleFan:   return D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP; /* no fan */
    default:               return D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
    }
}

} /* anonymous */

struct D3d11Backend::Impl
{
    ID3D11Device *dev;
    ID3D11DeviceContext *ctx;
    ID3D11Texture2D *colorTex;
    ID3D11Texture2D *depthTex;
    ID3D11Texture2D *staging;
    ID3D11RenderTargetView *rtv;
    ID3D11DepthStencilView *dsv;
    ID3D11VertexShader *vs;
    ID3D11PixelShader *ps;
    ID3D11InputLayout *il;
    ID3D11Buffer *vb;
    ID3D11Buffer *ib;
    IDXGISwapChain *swapChain;
    ID3D11Texture2D *backBuffer;
    ID3D11RasterizerState *rs;
    ID3D11DepthStencilState *dsState;
    ID3D11BlendState *blendState;

    size_t vbCap;
    size_t ibCap;
    int width;
    int height;
    int vpX, vpY, vpW, vpH;
    bool depthOn;
    bool blendOn;
    bool rsDirty;
    bool dsDirty;
    bool blendDirty;
    char identity[512];
    char driverName[32];
    char fallbackReason[128];
    char adapterName[128];
    CcD3d11DriverPolicy policy;
    int forcedAdapterIndex;
    int hardwareAdapterCount;
    unsigned adapterVendor;
    unsigned adapterDevice;

    Impl()
        : dev(0), ctx(0), colorTex(0), depthTex(0), staging(0),
          rtv(0), dsv(0), vs(0), ps(0), il(0), vb(0), ib(0),
          swapChain(0), backBuffer(0),
          rs(0), dsState(0), blendState(0),
          vbCap(0), ibCap(0), width(0), height(0),
          vpX(0), vpY(0), vpW(1), vpH(1),
          depthOn(false), blendOn(false),
          rsDirty(true), dsDirty(true), blendDirty(true),
          policy(kD3d11Auto), forcedAdapterIndex(-1),
          hardwareAdapterCount(0), adapterVendor(0), adapterDevice(0)
    {
        identity[0] = 0;
        driverName[0] = 0;
        fallbackReason[0] = 0;
        adapterName[0] = 0;
    }

    static void SafeRelease(IUnknown *p)
    {
        if (p) p->Release();
    }

    bool CompileShader(const char *src, const char *entry, const char *target,
                       ID3DBlob **out)
    {
        ID3DBlob *err = 0;
        HRESULT hr = D3DCompile(src, std::strlen(src), 0, 0, 0, entry, target,
                                D3DCOMPILE_OPTIMIZATION_LEVEL3, 0, out, &err);
        if (FAILED(hr) && err)
        {
            SafeRelease(err);
            return false;
        }
        if (err) SafeRelease(err);
        return SUCCEEDED(hr);
    }

    bool InitShaders()
    {
        if (vs) return true;
        ID3DBlob *vsg = 0, *psg = 0;
        if (!CompileShader(kGeomVS, "VS", "vs_4_0", &vsg)) return false;
        if (!CompileShader(kGeomPS, "PS", "ps_4_0", &psg))
        {
            SafeRelease(vsg);
            return false;
        }
        bool ok = SUCCEEDED(dev->CreateVertexShader(
                      vsg->GetBufferPointer(), vsg->GetBufferSize(), 0, &vs)) &&
                  SUCCEEDED(dev->CreatePixelShader(
                      psg->GetBufferPointer(), psg->GetBufferSize(), 0, &ps));
        if (ok)
        {
            D3D11_INPUT_ELEMENT_DESC desc[3];
            std::memset(desc, 0, sizeof(desc));
            desc[0].SemanticName = "POSITION";
            desc[0].Format = DXGI_FORMAT_R32G32B32_FLOAT;
            desc[0].AlignedByteOffset = 0;
            desc[1].SemanticName = "COLOR";
            desc[1].Format = DXGI_FORMAT_R32G32B32A32_FLOAT;
            desc[1].AlignedByteOffset = 12;
            desc[2].SemanticName = "TEXCOORD";
            desc[2].Format = DXGI_FORMAT_R32G32_FLOAT;
            desc[2].AlignedByteOffset = 28;
            ok = SUCCEEDED(dev->CreateInputLayout(
                     desc, 3, vsg->GetBufferPointer(), vsg->GetBufferSize(), &il));
        }
        SafeRelease(vsg);
        SafeRelease(psg);
        return ok;
    }

    void Enumerate(IDXGIFactory1 *factory,
                   std::vector<CcD3d11AdapterInfo> *out)
    {
        EnumerateAdapterList(factory, out, &hardwareAdapterCount);
    }

    bool CreateOnAdapter(IDXGIAdapter *adapter,
                         const D3D_FEATURE_LEVEL *levels, UINT levelsCount,
                         D3D_FEATURE_LEVEL *got)
    {
        /* When pAdapter is supplied the driver type must be UNKNOWN. */
        HRESULT hr = D3D11CreateDevice(
            adapter, D3D_DRIVER_TYPE_UNKNOWN, 0,
            D3D11_CREATE_DEVICE_BGRA_SUPPORT,
            levels, levelsCount, D3D11_SDK_VERSION, &dev, got, &ctx);
        if(FAILED(hr))
        {
            dev = 0;
            ctx = 0;
            return false;
        }
        return true;
    }

    bool CreateWarp(const D3D_FEATURE_LEVEL *levels, UINT levelsCount,
                    D3D_FEATURE_LEVEL *got)
    {
        HRESULT hr = D3D11CreateDevice(
            0, D3D_DRIVER_TYPE_WARP, 0,
            D3D11_CREATE_DEVICE_BGRA_SUPPORT,
            levels, levelsCount, D3D11_SDK_VERSION, &dev, got, &ctx);
        if(FAILED(hr))
        {
            dev = 0;
            ctx = 0;
            return false;
        }
        return true;
    }

    bool TryHardware(const D3D_FEATURE_LEVEL *levels, UINT levelsCount,
                     D3D_FEATURE_LEVEL *got)
    {
        IDXGIFactory1 *factory = 0;
        std::vector<CcD3d11AdapterInfo> live;
        if(FAILED(CreateDXGIFactory1(__uuidof(IDXGIFactory1), (void **)&factory)) ||
           !factory)
        {
            std::snprintf(fallbackReason, sizeof(fallbackReason),
                          "dxgi_factory_failed");
            return false;
        }
        Enumerate(factory, &live);
        if(forcedAdapterIndex >= 0)
        {
            if((std::size_t)forcedAdapterIndex >= live.size())
            {
                std::snprintf(fallbackReason, sizeof(fallbackReason),
                              "forced_index_out_of_range");
                factory->Release();
                return false;
            }
            const CcD3d11AdapterInfo &info = live[(std::size_t)forcedAdapterIndex];
            if(info.software)
            {
                std::snprintf(fallbackReason, sizeof(fallbackReason),
                              "forced_index_software");
                factory->Release();
                return false;
            }
        }
        /* P5 post-release: try hardware adapters in preference order while
         * preserving the original DXGI enumeration slot for EnumAdapters1.
         * A forced index still overrides the ranking (diagnostic semantics). */
        std::vector<int> order;
        for(UINT i = 0; i < live.size(); ++i) order.push_back((int)i);
        if(forcedAdapterIndex < 0)
        {
            /* stable insertion sort: preference desc, enumeration index asc */
            for(std::size_t a = 1; a < order.size(); ++a)
            {
                const int key = order[a];
                std::size_t b = a;
                while(b > 0)
                {
                    const int prev = order[b - 1];
                    const bool prevBetter =
                        live[prev].preference > live[key].preference ||
                        (live[prev].preference == live[key].preference &&
                         prev < key);
                    if(!prevBetter) break;
                    order[b] = prev;
                    --b;
                }
                order[b] = key;
            }
        }
        for(std::size_t oi = 0; oi < order.size(); ++oi)
        {
            const int i = order[oi];
            if(i < 0 || (std::size_t)i >= live.size()) continue;
            if(forcedAdapterIndex >= 0 && i != forcedAdapterIndex) continue;
            if(live[i].software) continue;
            IDXGIAdapter1 *a = 0;
            if(FAILED(factory->EnumAdapters1((UINT)i, &a)) || !a) continue;
            bool ok = CreateOnAdapter(a, levels, levelsCount, got);
            if(ok)
            {
                std::snprintf(adapterName, sizeof(adapterName), "%s", live[i].name);
                adapterVendor = live[i].vendorId;
                adapterDevice = live[i].deviceId;
                std::snprintf(driverName, sizeof(driverName), "HARDWARE");
                fallbackReason[0] = 0;
                a->Release();
                factory->Release();
                return true;
            }
            a->Release();
        }
        factory->Release();
        std::snprintf(fallbackReason, sizeof(fallbackReason),
                      hardwareAdapterCount > 0 ? "hardware_create_failed"
                                               : "no_hardware_adapter");
        return false;
    }

    bool EnsureDevice()
    {
        if (dev) return true;
        D3D_FEATURE_LEVEL levels[] = {
            D3D_FEATURE_LEVEL_11_0, D3D_FEATURE_LEVEL_10_1,
            D3D_FEATURE_LEVEL_10_0
        };
        const UINT levelsCount = (UINT)(sizeof(levels) / sizeof(levels[0]));
        D3D_FEATURE_LEVEL got = D3D_FEATURE_LEVEL_11_0;
        bool hardware = false;

        if(policy == kD3d11WarpOnly)
        {
            if(!CreateWarp(levels, levelsCount, &got)) return false;
            std::snprintf(driverName, sizeof(driverName), "WARP");
            fallbackReason[0] = 0;
        }
        else
        {
            hardware = TryHardware(levels, levelsCount, &got);
            if(!hardware)
            {
                if(policy == kD3d11HardwareOnly) return false;
                got = D3D_FEATURE_LEVEL_11_0;
                if(!CreateWarp(levels, levelsCount, &got)) return false;
                std::snprintf(driverName, sizeof(driverName), "WARP_FALLBACK");
            }
        }
        if (!InitShaders())
        {
            SafeRelease(ctx); ctx = 0;
            SafeRelease(dev); dev = 0;
            return false;
        }
        const char *fl = FeatureLevelName(got);
        if(hardware)
            std::snprintf(identity, sizeof(identity),
                          "driver=HW adapter=%s vendor=%04X device=%04X "
                          "feature=%s vs=4_0 rt=B8G8R8A8 ds=D24",
                          adapterName, adapterVendor, adapterDevice, fl);
        else if(policy == kD3d11Auto || policy == kD3d11HardwareOnly)
            std::snprintf(identity, sizeof(identity),
                          "driver=WARP_FALLBACK reason=%s hardware_count=%d "
                          "feature=%s vs=4_0 rt=B8G8R8A8 ds=D24",
                          fallbackReason, hardwareAdapterCount, fl);
        else
            std::snprintf(identity, sizeof(identity),
                          "driver=WARP feature=%s vs=4_0 rt=B8G8R8A8 ds=D24", fl);
        return true;
    }

    void ReleaseTargets()
    {
        SafeRelease(dsv); dsv = 0;
        SafeRelease(rtv); rtv = 0;
        SafeRelease(staging); staging = 0;
        SafeRelease(depthTex); depthTex = 0;
        if(backBuffer)
        {
            SafeRelease(backBuffer); backBuffer = 0;
            colorTex = 0; /* borrowed alias of backBuffer */
        }
        else SafeRelease(colorTex);
        colorTex = 0;
        width = height = 0;
    }

    bool CreateTargets(int w, int h)
    {
        ReleaseTargets();
        D3D11_TEXTURE2D_DESC td;
        std::memset(&td, 0, sizeof(td));
        td.Width = (UINT)w;
        td.Height = (UINT)h;
        td.MipLevels = 1;
        td.ArraySize = 1;
        td.SampleDesc.Count = 1;
        td.Usage = D3D11_USAGE_DEFAULT;

        td.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
        td.BindFlags = D3D11_BIND_RENDER_TARGET;
        if(swapChain)
        {
            /* Present path: render into the swap chain back buffer. */
            if(FAILED(swapChain->GetBuffer(0, __uuidof(ID3D11Texture2D),
                                           (void **)&backBuffer))) return false;
            colorTex = backBuffer; /* alias; ReleaseTargets releases once */
        }
        else if (FAILED(dev->CreateTexture2D(&td, 0, &colorTex))) return false;
        if (FAILED(dev->CreateRenderTargetView(colorTex, 0, &rtv))) return false;

        td.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
        td.BindFlags = D3D11_BIND_DEPTH_STENCIL;
        if (FAILED(dev->CreateTexture2D(&td, 0, &depthTex))) return false;
        if (FAILED(dev->CreateDepthStencilView(depthTex, 0, &dsv))) return false;

        td.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
        td.BindFlags = 0;
        td.Usage = D3D11_USAGE_STAGING;
        td.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
        if (FAILED(dev->CreateTexture2D(&td, 0, &staging))) return false;

        width = w;
        height = h;
        vpX = 0; vpY = 0; vpW = w; vpH = h;
        rsDirty = dsDirty = blendDirty = true;
        return true;
    }

    bool EnsureVertexBuffer(size_t need)
    {
        if (vb && vbCap >= need) return true;
        SafeRelease(vb); vb = 0;
        size_t cap = vbCap ? vbCap : 1024;
        while (cap < need) cap *= 2;
        D3D11_BUFFER_DESC bd;
        std::memset(&bd, 0, sizeof(bd));
        bd.ByteWidth = (UINT)(cap * sizeof(CcR3Vertex));
        bd.Usage = D3D11_USAGE_DYNAMIC;
        bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
        bd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
        if (FAILED(dev->CreateBuffer(&bd, 0, &vb))) { vbCap = 0; return false; }
        vbCap = cap;
        return true;
    }

    bool EnsureIndexBuffer(size_t need)
    {
        if (ib && ibCap >= need) return true;
        SafeRelease(ib); ib = 0;
        size_t cap = ibCap ? ibCap : 2048;
        while (cap < need) cap *= 2;
        D3D11_BUFFER_DESC bd;
        std::memset(&bd, 0, sizeof(bd));
        bd.ByteWidth = (UINT)(cap * sizeof(unsigned int));
        bd.Usage = D3D11_USAGE_DYNAMIC;
        bd.BindFlags = D3D11_BIND_INDEX_BUFFER;
        bd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
        if (FAILED(dev->CreateBuffer(&bd, 0, &ib))) { ibCap = 0; return false; }
        ibCap = cap;
        return true;
    }

    void ApplyStates()
    {
        if (rsDirty)
        {
            SafeRelease(rs); rs = 0;
            D3D11_RASTERIZER_DESC rd;
            std::memset(&rd, 0, sizeof(rd));
            rd.FillMode = D3D11_FILL_SOLID;
            rd.CullMode = D3D11_CULL_NONE;        /* GLX disables cull */
            rd.FrontCounterClockwise = TRUE;      /* GL winding convention */
            rd.DepthClipEnable = TRUE;
            if (SUCCEEDED(dev->CreateRasterizerState(&rd, &rs)))
                ctx->RSSetState(rs);
            rsDirty = false;
        }
        if (dsDirty)
        {
            SafeRelease(dsState); dsState = 0;
            D3D11_DEPTH_STENCIL_DESC dd;
            std::memset(&dd, 0, sizeof(dd));
            dd.DepthEnable = depthOn ? TRUE : FALSE;
            dd.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
            dd.DepthFunc = D3D11_COMPARISON_LESS_EQUAL;
            dd.StencilEnable = FALSE;
            if (SUCCEEDED(dev->CreateDepthStencilState(&dd, &dsState)))
                ctx->OMSetDepthStencilState(dsState, 0);
            dsDirty = false;
        }
        if (blendDirty)
        {
            SafeRelease(blendState); blendState = 0;
            D3D11_BLEND_DESC bd;
            std::memset(&bd, 0, sizeof(bd));
            bd.RenderTarget[0].BlendEnable = blendOn ? TRUE : FALSE;
            bd.RenderTarget[0].SrcBlend = D3D11_BLEND_SRC_ALPHA;
            bd.RenderTarget[0].DestBlend = D3D11_BLEND_INV_SRC_ALPHA;
            bd.RenderTarget[0].BlendOp = D3D11_BLEND_OP_ADD;
            bd.RenderTarget[0].SrcBlendAlpha = D3D11_BLEND_ONE;
            bd.RenderTarget[0].DestBlendAlpha = D3D11_BLEND_INV_SRC_ALPHA;
            bd.RenderTarget[0].BlendOpAlpha = D3D11_BLEND_OP_ADD;
            bd.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;
            if (SUCCEEDED(dev->CreateBlendState(&bd, &blendState)))
                ctx->OMSetBlendState(blendState, 0, 0xFFFFFFFF);
            blendDirty = false;
        }
        D3D11_VIEWPORT vp;
        vp.TopLeftX = (FLOAT)vpX;
        vp.TopLeftY = (FLOAT)vpY;
        vp.Width = (FLOAT)(vpW > 0 ? vpW : 1);
        vp.Height = (FLOAT)(vpH > 0 ? vpH : 1);
        vp.MinDepth = 0.0f;
        vp.MaxDepth = 1.0f;
        ctx->RSSetViewports(1, &vp);
    }

    void BindGeometry(const std::vector<CcR3Vertex> &verts, Cc3DPrim prim)
    {
        UINT stride = sizeof(CcR3Vertex);
        UINT offset = 0;
        ctx->IASetVertexBuffers(0, 1, &vb, &stride, &offset);
        ctx->IASetInputLayout(il);
        ctx->IASetPrimitiveTopology(ToTopo(prim));
        ctx->VSSetShader(vs, 0, 0);
        ctx->PSSetShader(ps, 0, 0);
    }

    void Release()
    {
        ReleaseTargets(); /* releases backBuffer alias before swap chain */
        SafeRelease(swapChain); swapChain = 0;
        SafeRelease(ib); ib = 0;
        SafeRelease(vb); vb = 0;
        SafeRelease(blendState); blendState = 0;
        SafeRelease(dsState); dsState = 0;
        SafeRelease(rs); rs = 0;
        SafeRelease(il); il = 0;
        SafeRelease(ps); ps = 0;
        SafeRelease(vs); vs = 0;
        ReleaseTargets();
        SafeRelease(ctx); ctx = 0;
        SafeRelease(dev); dev = 0;
    }
};




int CcD3d11EnumerateAdapters(std::vector<CcD3d11AdapterInfo> *out)
{
    if(out) out->clear();
    IDXGIFactory1 *factory = 0;
    if(FAILED(CreateDXGIFactory1(__uuidof(IDXGIFactory1), (void **)&factory)) ||
       !factory)
        return 0;
    std::vector<CcD3d11AdapterInfo> found;
    EnumerateAdapterList(factory, &found, 0);
    factory->Release();
    if(out) *out = found;
    return (int)found.size();
}

D3d11Backend::D3d11Backend(CcD3d11DriverPolicy policy,
                           int forcedAdapterIndex) : m(new Impl)
{
    m->policy = policy;
    m->forcedAdapterIndex = forcedAdapterIndex;
}

D3d11Backend::~D3d11Backend()
{
    if (!m) return;
    m->Release();
    delete m;
    m = 0;
}

bool D3d11Backend::BeginFrame(int surfaceW, int surfaceH, int texW, int texH)
{
    if (surfaceW <= 0 || surfaceH <= 0) return false;
    (void)texW; (void)texH;
    if (!m->EnsureDevice()) return false;
    if (!m->rtv || surfaceW != m->width || surfaceH != m->height)
        if (!m->CreateTargets(surfaceW, surfaceH)) return false;
    m->ctx->OMSetRenderTargets(1, &m->rtv, m->dsv);
    m->vpX = 0; m->vpY = 0; m->vpW = surfaceW; m->vpH = surfaceH;
    m->ApplyStates();
    return true;
}

void D3d11Backend::EndFrame()
{
    if (m->swapChain)
    {
        m->swapChain->Present(1, 0);
        return;
    }
    /* Offscreen target: no present.  Ensure GPU work is visible to Map(). */
    if (m->ctx) m->ctx->Flush();
}

void D3d11Backend::Clear(float r, float g, float b, float a)
{
    if (!m->ctx || !m->rtv) return;
    float c[4] = { r, g, b, a };
    m->ctx->ClearRenderTargetView(m->rtv, c);
    if (m->depthOn && m->dsv)
        m->ctx->ClearDepthStencilView(m->dsv, D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL,
                                      1.0f, 0);
}

void D3d11Backend::SetState(const CcR3State &state)
{
    (void)state;
    /* Transform3DCore already applied colour mode and CPU Lambert. */
}

void D3d11Backend::Draw(const std::vector<CcR3Vertex> &verts, Cc3DPrim prim)
{
    if (verts.empty() || !m->dev || !m->ctx) return;
    if (!m->EnsureVertexBuffer(verts.size())) return;
    D3D11_MAPPED_SUBRESOURCE mr;
    if (FAILED(m->ctx->Map(m->vb, 0, D3D11_MAP_WRITE_DISCARD, 0, &mr))) return;
    std::memcpy(mr.pData, &verts[0], verts.size() * sizeof(CcR3Vertex));
    m->ctx->Unmap(m->vb, 0);
    m->BindGeometry(verts, prim);
    m->ctx->Draw((UINT)verts.size(), 0);
}

void D3d11Backend::DrawIndexed(const std::vector<CcR3Vertex> &verts,
                               const std::vector<unsigned int> &indices,
                               Cc3DPrim prim)
{
    if (verts.empty() || indices.empty() || !m->dev || !m->ctx) return;
    if (!m->EnsureVertexBuffer(verts.size())) return;
    if (!m->EnsureIndexBuffer(indices.size())) return;
    D3D11_MAPPED_SUBRESOURCE vmr;
    if (FAILED(m->ctx->Map(m->vb, 0, D3D11_MAP_WRITE_DISCARD, 0, &vmr))) return;
    std::memcpy(vmr.pData, &verts[0], verts.size() * sizeof(CcR3Vertex));
    m->ctx->Unmap(m->vb, 0);
    D3D11_MAPPED_SUBRESOURCE imr;
    if (FAILED(m->ctx->Map(m->ib, 0, D3D11_MAP_WRITE_DISCARD, 0, &imr))) return;
    std::memcpy(imr.pData, &indices[0], indices.size() * sizeof(unsigned int));
    m->ctx->Unmap(m->ib, 0);
    m->BindGeometry(verts, prim);
    m->ctx->IASetIndexBuffer(m->ib, DXGI_FORMAT_R32_UINT, 0);
    m->ctx->DrawIndexed((UINT)indices.size(), 0, 0);
}

void D3d11Backend::SetViewport(int x, int y, int w, int h)
{
    if (!m->ctx) return;
    m->vpX = x; m->vpY = y; m->vpW = w; m->vpH = h;
    D3D11_VIEWPORT vp;
    vp.TopLeftX = (FLOAT)x;
    vp.TopLeftY = (FLOAT)y;
    vp.Width = (FLOAT)(w > 0 ? w : 1);
    vp.Height = (FLOAT)(h > 0 ? h : 1);
    vp.MinDepth = 0.0f;
    vp.MaxDepth = 1.0f;
    m->ctx->RSSetViewports(1, &vp);
}

void D3d11Backend::EnableDepthTest(bool on)
{
    if (m->depthOn == on) return;
    m->depthOn = on;
    m->dsDirty = true;
    if (m->ctx) m->ApplyStates();
}

void D3d11Backend::EnableBlend(bool on)
{
    if (m->blendOn == on) return;
    m->blendOn = on;
    m->blendDirty = true;
    if (m->ctx) m->ApplyStates();
}

bool D3d11Backend::ReadFramebuffer(unsigned char *rgba, int w, int h)
{
    if (!rgba || w <= 0 || h <= 0 || !m->staging || !m->ctx) return false;
    if (w != m->width || h != m->height) return false;
    m->ctx->OMSetRenderTargets(0, 0, 0);
    m->ctx->CopyResource(m->staging, m->colorTex);
    D3D11_MAPPED_SUBRESOURCE mr;
    if (FAILED(m->ctx->Map(m->staging, 0, D3D11_MAP_READ, 0, &mr))) return false;
    const unsigned char *src = (const unsigned char *)mr.pData;
    for (int y = 0; y < h; ++y)
    {
        const unsigned char *row = src + (size_t)y * mr.RowPitch;
        unsigned char *dst = rgba + (size_t)y * (size_t)w * 4;
        /* BGRA in D3D staging -> RGBA out, to match the GLX RGBA contract. */
        for (int x = 0; x < w; ++x)
        {
            dst[x * 4 + 0] = row[x * 4 + 2];
            dst[x * 4 + 1] = row[x * 4 + 1];
            dst[x * 4 + 2] = row[x * 4 + 0];
            dst[x * 4 + 3] = row[x * 4 + 3];
        }
    }
    m->ctx->Unmap(m->staging, 0);
    m->ctx->OMSetRenderTargets(1, &m->rtv, m->dsv);
    return true;
}

const char *D3d11Backend::Identity() const
{
    return m ? m->identity : "";
}

unsigned D3d11Backend::CapsEx() const
{
    unsigned c = k3DCapAll | k3DCapTrueIndexed; /* no native loop/fan */
    if(m && m->swapChain) c |= k3DCapPresent;
    return c;
}

CcD3d11DriverPolicy D3d11Backend::Policy() const
{
    return m ? m->policy : kD3d11WarpOnly;
}

const char *D3d11Backend::DriverName() const
{
    return m ? m->driverName : "";
}

const char *D3d11Backend::FallbackReason() const
{
    return m ? m->fallbackReason : "";
}

int D3d11Backend::HardwareAdapterCount() const
{
    return m ? m->hardwareAdapterCount : 0;
}

bool D3d11Backend::Initialized() const
{
    return m && m->dev && m->ctx && m->rtv;
}

bool D3d11Backend::CreatePresentTarget(void *hwnd, int w, int h)
{
    if(!hwnd || w <= 0 || h <= 0 || !m) return false;
    if(!m->EnsureDevice()) return false;

    /* Obtain the DXGI factory that owns the device's adapter. */
    IDXGIDevice *dxgiDev = 0;
    IDXGIAdapter *adapter = 0;
    IDXGIFactory *factory = 0;
    HRESULT hr = m->dev->QueryInterface(__uuidof(IDXGIDevice), (void **)&dxgiDev);
    if(FAILED(hr) || !dxgiDev) return false;
    hr = dxgiDev->GetAdapter(&adapter);
    if(FAILED(hr) || !adapter)
    {
        dxgiDev->Release();
        return false;
    }
    hr = adapter->GetParent(__uuidof(IDXGIFactory), (void **)&factory);
    adapter->Release();
    dxgiDev->Release();
    if(FAILED(hr) || !factory) return false;

    DXGI_SWAP_CHAIN_DESC scd;
    std::memset(&scd, 0, sizeof(scd));
    scd.BufferDesc.Width = (UINT)w;
    scd.BufferDesc.Height = (UINT)h;
    scd.BufferDesc.RefreshRate.Numerator = 60;
    scd.BufferDesc.RefreshRate.Denominator = 1;
    scd.BufferDesc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
    scd.SampleDesc.Count = 1;
    scd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    scd.BufferCount = 2;
    scd.OutputWindow = (HWND)hwnd;
    scd.Windowed = TRUE;
    scd.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;

    IDXGISwapChain *sc = 0;
    hr = factory->CreateSwapChain(m->dev, &scd, &sc);
    factory->Release();
    if(FAILED(hr) || !sc) return false;
    m->swapChain = sc;
    if(!m->CreateTargets(w, h))
    {
        m->SafeRelease(m->swapChain); m->swapChain = 0;
        return false;
    }
    m->ctx->OMSetRenderTargets(1, &m->rtv, m->dsv);
    m->ApplyStates();
    return true;
}

bool D3d11Backend::PresentAttached() const
{
    return m && m->swapChain != 0;
}

}} /* namespace NsCChart::Core */
