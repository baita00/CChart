#ifndef NOMINMAX
#define NOMINMAX 1
#endif

#include "GpuHwNative.h"
#include "GpuHwCanvas.h"
#include "../CChartCore/platform/D3d11Backend.h"

#include <windows.h>
#include <d3d11.h>
#include <d3dcompiler.h>
#include <dxgi.h>

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

namespace NsCChart { namespace GpuHw {

namespace {

/* [GPUHW-P8B] rank an adapter for a semantic preference without exposing a
 * vendor constant.  Hardware score remains the stable tie-breaker. */
int PreferenceRank(int adapterPreference, const NsCChart::Core::CcD3d11AdapterInfo &a)
{
	const std::string n(a.name ? a.name : "");
	bool discrete = a.vendorId == 0x10DE ||
	                n.find("RTX") != std::string::npos ||
	                n.find("GTX") != std::string::npos ||
	                n.find("GeForce") != std::string::npos ||
	                n.find("Quadro") != std::string::npos ||
	                n.find("Radeon RX") != std::string::npos ||
	                n.find("Radeon Pro") != std::string::npos;
	const int hint = adapterPreference == 1 ? (discrete ? 1000 : 0)
	               : adapterPreference == 2 ? (discrete ? 0 : 1000)
	               : 0;
	return hint + a.preference;
}

struct GpuVertex
{
    float x, y, z;
    float r, g, b, a;
    float r2, g2, b2, a2;
    float p0, p1, p2, p3;
    float u, v;
    float mode;
};

static const char *kNativeVS =
    "struct VI { float2 pos:POSITION; float4 col:COLOR0; float4 col2:COLOR1; "
    "float4 par:TEXCOORD0; float2 uv:TEXCOORD1; float mode:TEXCOORD2; };\n"
    "struct VO { float4 pos:SV_POSITION; float4 col:COLOR0; float4 col2:COLOR1; "
    "float4 par:TEXCOORD0; float2 uv:TEXCOORD1; float mode:TEXCOORD2; };\n"
    "VO Main(VI i){ VO o; o.pos=float4(i.pos,0.5f,1.0f); o.col=i.col; "
    "o.col2=i.col2; o.par=i.par; o.uv=i.uv; o.mode=i.mode; return o; }\n";

static const char *kNativePS =
    "Texture2D gTex; SamplerState gSamp;\n"
    "struct VO { float4 pos:SV_POSITION; float4 col:COLOR0; float4 col2:COLOR1; "
    "float4 par:TEXCOORD0; float2 uv:TEXCOORD1; float mode:TEXCOORD2; };\n"
    "float4 Main(VO i):SV_Target {\n"
    "  int m=(int)(i.mode+0.5f);\n"
    "  if(m==1) return lerp(i.col,i.col2,saturate(i.uv.x));\n"
    "  if(m==2) { float t=gTex.Sample(gSamp,i.uv).r; "
    "return float4(i.col.rgb,i.col.a*t); }\n"
    "  if(m==3) { float4 t=gTex.Sample(gSamp,i.uv); return t*i.col; }\n"
    "  if(m==4) { float d=distance(i.uv,i.par.xy); "
    "float t=saturate(d/max(i.par.z,0.000001f)); "
    "return lerp(i.col,i.col2,t); }\n"
    "  if(m==5) { float2 h=(i.par.zw-i.par.xy)*0.5f; "
    "float2 c=(i.par.xy+i.par.zw)*0.5f; "
    "float r=clamp(i.col2.r,0.0f,min(h.x,h.y)); "
    "float2 q=abs(i.uv-c)-(h-r); "
    "float d=length(max(q,0.0f))+min(max(q.x,q.y),0.0f)-r; "
    "float cov=saturate(0.5f-d); return float4(i.col.rgb,i.col.a*cov); }\n"
    "  return i.col;\n"
    "}\n";

bool Compile(const char *src, const char *target, ID3DBlob **out)
{
    ID3DBlob *err = 0;
    HRESULT hr = D3DCompile(src, std::strlen(src), 0, 0, 0,
                            "Main", target, D3DCOMPILE_OPTIMIZATION_LEVEL3,
                            0, out, &err);
    if(err)
    {
        if(hr != S_OK) std::fprintf(stderr, "GPUHW_SHADER: %s\n",
                                    (const char *)err->GetBufferPointer());
        err->Release();
    }
    return SUCCEEDED(hr);
}

void ReleaseIUnknown(IUnknown *p)
{
    if(p) p->Release();
}

} /* anonymous */

struct GpuHwNativeRenderer::Impl
{
    ID3D11Device        *dev;
    ID3D11DeviceContext *ctx;
    ID3D11RenderTargetView *rtv;
    ID3D11Texture2D     *offscreen;
    ID3D11Texture2D     *staging;
    IDXGISwapChain      *swap;
    ID3D11Texture2D     *backbuf;

    ID3D11VertexShader  *vs;
    ID3D11PixelShader   *ps;
    ID3D11InputLayout   *layout;
    ID3D11BlendState    *blend;
    ID3D11RasterizerState *raster;
    ID3D11SamplerState  *pointSampler;
    ID3D11SamplerState  *linearSampler;
    ID3D11Texture2D     *atlas;
    ID3D11ShaderResourceView *atlasSrv;
    ID3D11Texture2D     *white;
    ID3D11ShaderResourceView *whiteSrv;

    struct ImageEntry
    {
        ID3D11Texture2D *tex;
        ID3D11ShaderResourceView *srv;
        int texture;
        int w, h, lastFrame;
        ImageEntry() : tex(0), srv(0), texture(0),
                       w(0), h(0), lastFrame(0) {}
    };
    std::map<int, ImageEntry> images;
    int nextTexture;
    int evictions;

    ID3D11Query *qDisjoint;
    ID3D11Query *qStart;
    ID3D11Query *qEnd;
    bool timestampStarted;
    double lastGpuMs;

    int policy, forcedAdapter, adapterPreference;	/* [GPUHW-P8B] */
    bool initialized, hardware;
    int hardwareCount, selectedIndex, selectedPreference;
    int w, h;
    int drawCalls, indexCount;
    int syncInterval, preferFlip;
    int frame;
    std::string identity, driver, fallback;

    Impl()
        : dev(0), ctx(0), rtv(0), offscreen(0), staging(0), swap(0), backbuf(0),
          vs(0), ps(0), layout(0), blend(0), raster(0), pointSampler(0),
          linearSampler(0), atlas(0), atlasSrv(0), white(0), whiteSrv(0),
          nextTexture(1000), evictions(0), qDisjoint(0), qStart(0), qEnd(0),
          timestampStarted(false), lastGpuMs(0.0),
          policy(2), forcedAdapter(-1), adapterPreference(0),	/* [GPUHW-P8B] */
          initialized(false), hardware(false),
          hardwareCount(0), selectedIndex(-1), selectedPreference(0),
          w(1), h(1), drawCalls(0), indexCount(0),
          syncInterval(1), preferFlip(0), frame(0),
          driver("SOFTWARE"), fallback("not_initialised")
    {
        identity = "uninitialised";
    }

    ~Impl()
    {
        ReleaseIUnknown(qEnd);
        ReleaseIUnknown(qStart);
        ReleaseIUnknown(qDisjoint);
        for(std::map<int, ImageEntry>::iterator it = images.begin();
            it != images.end(); ++it)
        {
            ReleaseIUnknown(it->second.srv);
            ReleaseIUnknown(it->second.tex);
        }
        ReleaseIUnknown(atlasSrv); ReleaseIUnknown(atlas);
        ReleaseIUnknown(whiteSrv); ReleaseIUnknown(white);
        ReleaseIUnknown(pointSampler); ReleaseIUnknown(linearSampler);
        ReleaseIUnknown(raster); ReleaseIUnknown(blend);
        ReleaseIUnknown(layout); ReleaseIUnknown(ps); ReleaseIUnknown(vs);
        ReleaseIUnknown(rtv);
        ReleaseIUnknown(backbuf); ReleaseIUnknown(swap);
        ReleaseIUnknown(staging); ReleaseIUnknown(offscreen);
        ReleaseIUnknown(ctx); ReleaseIUnknown(dev);
    }

    bool MakeAtlas()
    {
        const int aw = 128, ah = 64, cell = 8;
        std::vector<unsigned char> bits((std::size_t)aw * ah, 0);
        for(unsigned int ch = 0x20; ch <= 0x7E; ++ch)
        {
            const Glyph5x7 *g = GpuHwGlyph(ch);
            const int idx = (int)(ch - 0x20);
            const int ox = (idx % 16) * cell;
            const int oy = (idx / 16) * cell;
            if(!g) continue;
            for(int row = 0; row < 7; ++row)
            {
                for(int col = 0; col < 5; ++col)
                {
                    if(g->row[row] & (1u << (4 - col)))
                        bits[(std::size_t)(oy + row) * aw + ox + col] = 255;
                }
            }
        }
        D3D11_TEXTURE2D_DESC td;
        std::memset(&td, 0, sizeof(td));
        td.Width = aw; td.Height = ah; td.MipLevels = 1; td.ArraySize = 1;
        td.Format = DXGI_FORMAT_R8_UNORM;
        td.SampleDesc.Count = 1;
        td.Usage = D3D11_USAGE_IMMUTABLE;
        td.BindFlags = D3D11_BIND_SHADER_RESOURCE;
        D3D11_SUBRESOURCE_DATA sd;
        std::memset(&sd, 0, sizeof(sd));
        sd.pSysMem = &bits[0]; sd.SysMemPitch = aw;
        if(FAILED(dev->CreateTexture2D(&td, &sd, &atlas))) return false;
        D3D11_SHADER_RESOURCE_VIEW_DESC vd;
        std::memset(&vd, 0, sizeof(vd));
        vd.Format = td.Format;
        vd.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
        vd.Texture2D.MipLevels = 1;
        return SUCCEEDED(dev->CreateShaderResourceView(atlas, &vd, &atlasSrv));
    }

    bool MakeWhite()
    {
        const unsigned char px[4] = {255, 255, 255, 255};
        D3D11_TEXTURE2D_DESC td;
        std::memset(&td, 0, sizeof(td));
        td.Width = 1; td.Height = 1; td.MipLevels = 1; td.ArraySize = 1;
        td.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        td.SampleDesc.Count = 1;
        td.Usage = D3D11_USAGE_IMMUTABLE;
        td.BindFlags = D3D11_BIND_SHADER_RESOURCE;
        D3D11_SUBRESOURCE_DATA sd;
        std::memset(&sd, 0, sizeof(sd));
        sd.pSysMem = px; sd.SysMemPitch = 4;
        if(FAILED(dev->CreateTexture2D(&td, &sd, &white))) return false;
        D3D11_SHADER_RESOURCE_VIEW_DESC vd;
        std::memset(&vd, 0, sizeof(vd));
        vd.Format = td.Format;
        vd.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
        vd.Texture2D.MipLevels = 1;
        return SUCCEEDED(dev->CreateShaderResourceView(white, &vd, &whiteSrv));
    }

    bool MakeShaders()
    {
        ID3DBlob *vsBlob = 0, *psBlob = 0;
        const bool ok = Compile(kNativeVS, "vs_4_0", &vsBlob) &&
                        Compile(kNativePS, "ps_4_0", &psBlob);
        if(!ok)
        {
            ReleaseIUnknown(vsBlob); ReleaseIUnknown(psBlob);
            return false;
        }
        bool good = SUCCEEDED(dev->CreateVertexShader(vsBlob->GetBufferPointer(),
                                  vsBlob->GetBufferSize(), 0, &vs)) &&
                    SUCCEEDED(dev->CreatePixelShader(psBlob->GetBufferPointer(),
                                  psBlob->GetBufferSize(), 0, &ps));
        if(good)
        {
            D3D11_INPUT_ELEMENT_DESC d[6];
            std::memset(d, 0, sizeof(d));
            d[0].SemanticName = "POSITION"; d[0].Format = DXGI_FORMAT_R32G32_FLOAT;
            d[0].AlignedByteOffset = 0;
            d[1].SemanticName = "COLOR"; d[1].Format = DXGI_FORMAT_R32G32B32A32_FLOAT;
            d[1].AlignedByteOffset = 8;
            d[2].SemanticName = "COLOR"; d[2].SemanticIndex = 1;
            d[2].Format = DXGI_FORMAT_R32G32B32A32_FLOAT;
            d[2].AlignedByteOffset = 24;
            d[3].SemanticName = "TEXCOORD"; d[3].Format = DXGI_FORMAT_R32G32B32A32_FLOAT;
            d[3].AlignedByteOffset = 40;
            d[4].SemanticName = "TEXCOORD"; d[4].SemanticIndex = 1;
            d[4].Format = DXGI_FORMAT_R32G32_FLOAT; d[4].AlignedByteOffset = 56;
            d[5].SemanticName = "TEXCOORD"; d[5].SemanticIndex = 2;
            d[5].Format = DXGI_FORMAT_R32_FLOAT; d[5].AlignedByteOffset = 64;
            good = SUCCEEDED(dev->CreateInputLayout(d, 6, vsBlob->GetBufferPointer(),
                                                     vsBlob->GetBufferSize(), &layout));
        }
        ReleaseIUnknown(vsBlob); ReleaseIUnknown(psBlob);
        if(!good) return false;

        D3D11_BLEND_DESC bd;
        std::memset(&bd, 0, sizeof(bd));
        bd.RenderTarget[0].BlendEnable = TRUE;
        bd.RenderTarget[0].SrcBlend = D3D11_BLEND_SRC_ALPHA;
        bd.RenderTarget[0].DestBlend = D3D11_BLEND_INV_SRC_ALPHA;
        bd.RenderTarget[0].BlendOp = D3D11_BLEND_OP_ADD;
        bd.RenderTarget[0].SrcBlendAlpha = D3D11_BLEND_ONE;
        bd.RenderTarget[0].DestBlendAlpha = D3D11_BLEND_INV_SRC_ALPHA;
        bd.RenderTarget[0].BlendOpAlpha = D3D11_BLEND_OP_ADD;
        bd.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;
        if(FAILED(dev->CreateBlendState(&bd, &blend))) return false;

        D3D11_RASTERIZER_DESC rd;
        std::memset(&rd, 0, sizeof(rd));
        rd.FillMode = D3D11_FILL_SOLID;
        rd.CullMode = D3D11_CULL_NONE;
        rd.DepthClipEnable = TRUE;
        rd.ScissorEnable = FALSE;
        if(FAILED(dev->CreateRasterizerState(&rd, &raster))) return false;

        D3D11_SAMPLER_DESC sp;
        std::memset(&sp, 0, sizeof(sp));
        sp.Filter = D3D11_FILTER_MIN_MAG_MIP_POINT;
        sp.AddressU = sp.AddressV = sp.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
        sp.ComparisonFunc = D3D11_COMPARISON_NEVER;
        if(FAILED(dev->CreateSamplerState(&sp, &pointSampler))) return false;
        sp.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
        return SUCCEEDED(dev->CreateSamplerState(&sp, &linearSampler));
    }

    bool EnsureTarget(int nw, int nh)
    {
        if(nw <= 0 || nh <= 0) return false;
        if(swap)
        {
            if(w == nw && h == nh && rtv) return true;
            /* P7.4 resizes the swap chain in place; a size change here is a
             * caller error rather than a silent offscreen substitution. */
            return false;
        }
        if(offscreen && rtv && w == nw && h == nh) return true;
        ReleaseIUnknown(rtv);
        ReleaseIUnknown(offscreen);
        ReleaseIUnknown(staging);
        w = nw; h = nh;
        D3D11_TEXTURE2D_DESC td;
        std::memset(&td, 0, sizeof(td));
        td.Width = w; td.Height = h; td.MipLevels = 1; td.ArraySize = 1;
        td.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        td.SampleDesc.Count = 1;
        td.Usage = D3D11_USAGE_DEFAULT;
        td.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;
        if(FAILED(dev->CreateTexture2D(&td, 0, &offscreen))) return false;
        return SUCCEEDED(dev->CreateRenderTargetView(offscreen, 0, &rtv));
    }
};

GpuHwNativeRenderer::GpuHwNativeRenderer(int policy, int forcedAdapterIndex, int adapterPreference)
    : m(new Impl)
{
    m->policy = policy;
    m->forcedAdapter = forcedAdapterIndex;
    m->adapterPreference = (adapterPreference >= 0 && adapterPreference <= 2) ? adapterPreference : 0;
}

GpuHwNativeRenderer::~GpuHwNativeRenderer()
{
    delete m;
}

bool GpuHwNativeRenderer::Initialize()
{
    if(m->initialized) return m->hardware || m->policy != 2;

    IDXGIFactory1 *factory = 0;
    if(FAILED(CreateDXGIFactory1(__uuidof(IDXGIFactory1), (void **)&factory)))
    {
        m->fallback = "dxgi_factory_failed";
        return false;
    }

    struct Entry { IDXGIAdapter1 *ptr; NsCChart::Core::CcD3d11AdapterInfo info; };
    std::vector<Entry> adapters;
    UINT i = 0;
    IDXGIAdapter1 *a = 0;
    while(SUCCEEDED(factory->EnumAdapters1(i, &a)) && a)
    {
        DXGI_ADAPTER_DESC1 d;
        std::memset(&d, 0, sizeof(d));
        if(SUCCEEDED(a->GetDesc1(&d)))
        {
            Entry e;
            e.ptr = a;
            char name[128];
            std::memset(name, 0, sizeof(name));
            for(size_t j = 0; d.Description[j] && j + 1 < sizeof(name); ++j)
                name[j] = (d.Description[j] >= 32 && d.Description[j] < 127)
                        ? (char)d.Description[j] : '?';
            e.info.name[0] = 0;
            std::strncpy(e.info.name, name, sizeof(e.info.name) - 1);
            e.info.vendorId = d.VendorId;
            e.info.deviceId = d.DeviceId;
            e.info.software = (d.Flags & DXGI_ADAPTER_FLAG_SOFTWARE) != 0 ||
                              (d.VendorId == 0x1414 && d.DeviceId == 0x8C);
            e.info.preference = NsCChart::Core::CcD3d11AdapterPreference(
                e.info.vendorId, e.info.deviceId, e.info.software, e.info.name);
            if(!e.info.software) ++m->hardwareCount;
            adapters.push_back(e);
            a = 0; /* ownership moved to Entry */
        }
        else
        {
            a->Release();
            a = 0;
        }
        ++i;
    }
    if(a) a->Release();

    std::vector<int> order;
    ID3D11Device *dev = 0;
    ID3D11DeviceContext *ctx = 0;
    D3D_FEATURE_LEVEL level = D3D_FEATURE_LEVEL_11_0;
    const D3D_FEATURE_LEVEL levels[] = {
        D3D_FEATURE_LEVEL_11_0, D3D_FEATURE_LEVEL_10_1, D3D_FEATURE_LEVEL_10_0
    };
    int chosen = -1;
    std::string reason;
    if(m->forcedAdapter >= 0)
    {
        if(m->forcedAdapter >= (int)adapters.size())
            reason = "forced_adapter_out_of_range";
        else if(m->policy == 2 && adapters[m->forcedAdapter].info.software)
            reason = "forced_adapter_is_software_in_hardware_only";
        else
        {
            chosen = m->forcedAdapter;
            order.push_back(chosen);
            reason = "explicit_forced_adapter";
        }
    }
    else if(m->policy == 0)
    {
        reason = "warp_only_policy";
    }
    else
    {
        for(std::size_t k = 0; k < adapters.size(); ++k)
            if(!adapters[k].info.software)order.push_back((int)k);
        std::stable_sort(order.begin(), order.end(), [&](int lhs, int rhs) {
            return PreferenceRank(m->adapterPreference, adapters[lhs].info) >
                   PreferenceRank(m->adapterPreference, adapters[rhs].info);
        });
        if(!order.empty())
        {
            chosen = order[0];
            reason = m->adapterPreference == 1 ? "prefer_discrete"
                   : m->adapterPreference == 2 ? "prefer_integrated"
                   : "best_hardware_score";
        }
        else if(m->policy == 1)
            reason = "no_hardware_auto_warp";
        else
            reason = "no_hardware_in_hardware_only";
    }

    if(m->policy == 2 && chosen < 0)
    {
        m->fallback = reason;
        for(std::size_t k = 0; k < adapters.size(); ++k) adapters[k].ptr->Release();
        factory->Release();
        return false;
    }

    HRESULT hr = E_FAIL;
    if(chosen >= 0)
    {
        for(std::size_t k = 0; k < order.size(); ++k)
        {
            hr = D3D11CreateDevice(adapters[order[k]].ptr,
                                   D3D_DRIVER_TYPE_UNKNOWN, 0,
                                   D3D11_CREATE_DEVICE_BGRA_SUPPORT,
                                   levels, 3, D3D11_SDK_VERSION,
                                   &dev, &level, &ctx);
            if(SUCCEEDED(hr))
            {
                chosen = order[k];
                if(k > 0)reason += "_candidate_retry";
                break;
            }
            ReleaseIUnknown(dev); dev = 0;
            ReleaseIUnknown(ctx); ctx = 0;
        }
    }
    else
    {
        D3D_DRIVER_TYPE dt = (m->policy == 1) ? D3D_DRIVER_TYPE_HARDWARE
                                              : D3D_DRIVER_TYPE_WARP;
        hr = D3D11CreateDevice(0, dt, 0, D3D11_CREATE_DEVICE_BGRA_SUPPORT,
                               levels, 3, D3D11_SDK_VERSION,
                               &dev, &level, &ctx);
    }
    for(std::size_t k = 0; k < adapters.size(); ++k) adapters[k].ptr->Release();
    factory->Release();

    if(FAILED(hr))
    {
        m->fallback = reason + ";device_create_failed";
        ReleaseIUnknown(dev); ReleaseIUnknown(ctx);
        return false;
    }

    m->dev = dev; m->ctx = ctx;
    m->selectedIndex = chosen;
    m->selectedPreference = 0;
    /* adapters was released after device creation; recover the score from the
     * identity string below, not from dangling COM pointers. */
    if(chosen >= 0)
    {
        char name[128];
        std::memset(name, 0, sizeof(name));
        /* Re-enumerate only for diagnostics; this happens once at init. */
        IDXGIFactory1 *f2 = 0;
        if(SUCCEEDED(CreateDXGIFactory1(__uuidof(IDXGIFactory1), (void **)&f2)))
        {
            IDXGIAdapter1 *sel = 0;
            if(SUCCEEDED(f2->EnumAdapters1((UINT)chosen, &sel)) && sel)
            {
                DXGI_ADAPTER_DESC1 d;
                std::memset(&d, 0, sizeof(d));
                if(SUCCEEDED(sel->GetDesc1(&d)))
                {
                    for(size_t j = 0; d.Description[j] && j + 1 < sizeof(name); ++j)
                        name[j] = (d.Description[j] >= 32 && d.Description[j] < 127)
                                ? (char)d.Description[j] : '?';
                    m->selectedPreference = NsCChart::Core::CcD3d11AdapterPreference(
                        d.VendorId, d.DeviceId, false, name);
                }
                sel->Release();
            }
            f2->Release();
        }
        m->identity = name;
        m->hardware = true;
        m->driver = "HARDWARE";
    }
    else
    {
        m->identity = "Microsoft WARP";
        m->hardware = false;
        m->driver = "SOFTWARE";
    }
    m->fallback = reason;

    if(!m->MakeShaders() || !m->MakeAtlas() || !m->MakeWhite())
    {
        m->fallback += ";resource_create_failed";
        return false;
    }
    D3D11_QUERY_DESC qd;
    std::memset(&qd, 0, sizeof(qd));
    qd.Query = D3D11_QUERY_TIMESTAMP_DISJOINT;
    const HRESULT hd = m->dev->CreateQuery(&qd, &m->qDisjoint);
    qd.Query = D3D11_QUERY_TIMESTAMP;
    const HRESULT h1 = m->dev->CreateQuery(&qd, &m->qStart);
    const HRESULT h2 = m->dev->CreateQuery(&qd, &m->qEnd);
    if(SUCCEEDED(hd) && SUCCEEDED(h1) && SUCCEEDED(h2))
    {
        m->lastGpuMs = 0.0;
    }
    else
    {
        ReleaseIUnknown(m->qEnd); m->qEnd = 0;
        ReleaseIUnknown(m->qStart); m->qStart = 0;
        ReleaseIUnknown(m->qDisjoint); m->qDisjoint = 0;
    }
    m->initialized = true;
    return true;
}

bool GpuHwNativeRenderer::BeginFrame(int w, int h)
{
    if(!m->dev || !m->ctx) return false;
    if(!m->EnsureTarget(w, h)) return false;
    m->drawCalls = 0;
    m->indexCount = 0;
    m->timestampStarted = false;
    ++m->frame;
    m->ctx->OMSetRenderTargets(1, &m->rtv, 0);
    D3D11_VIEWPORT vp;
    vp.TopLeftX = 0; vp.TopLeftY = 0;
    vp.Width = (float)w; vp.Height = (float)h;
    vp.MinDepth = 0; vp.MaxDepth = 1;
    m->ctx->RSSetViewports(1, &vp);
    m->ctx->IASetInputLayout(m->layout);
    m->ctx->VSSetShader(m->vs, 0, 0);
    m->ctx->PSSetShader(m->ps, 0, 0);
    m->ctx->OMSetBlendState(m->blend, 0, 0xFFFFFFFF);
    m->ctx->RSSetState(m->raster);
    if(m->qDisjoint) m->ctx->Begin(m->qDisjoint);
    return true;
}

void GpuHwNativeRenderer::Clear(float r, float g, float b, float a)
{
    if(!m->ctx || !m->rtv) return;
    const float c[4] = {r, g, b, a};
    m->ctx->ClearRenderTargetView(m->rtv, c);
}

void GpuHwNativeRenderer::DrawBuckets(const GpuHwBucketMap &buckets)
{
    if(!m->dev || !m->ctx || buckets.empty()) return;
    if(!m->timestampStarted && m->qStart)
    {
        m->ctx->End(m->qStart);
        m->timestampStarted = true;
    }

    for(GpuHwBucketMap::const_iterator it = buckets.begin(); it != buckets.end(); ++it)
    {
        const GpuHwBucket &b = it->second;
        if(b.indices.empty() || b.vertices.empty()) continue;
        const int mode = (int)(it->first >> 32);
        const int texture = (int)(it->first & 0xFFFFFFFFu);

        std::vector<GpuVertex> gpu(b.vertices.size());
        for(std::size_t i = 0; i < b.vertices.size(); ++i)
        {
            const GpuHwVertex &v = b.vertices[i];
            GpuVertex &g = gpu[i];
            g.x = (float)(2.0 * v.x / (double)(m->w > 0 ? m->w : 1) - 1.0);
            g.y = (float)(1.0 - 2.0 * v.y / (double)(m->h > 0 ? m->h : 1));
            g.z = 0.5f;
            g.r = v.r; g.g = v.g; g.b = v.b; g.a = v.a;
            g.r2 = v.r2; g.g2 = v.g2; g.b2 = v.b2; g.a2 = v.a2;
            g.p0 = v.p0; g.p1 = v.p1; g.p2 = v.p2; g.p3 = v.p3;
            g.u = (float)v.u; g.v = (float)v.v;
            g.mode = (float)mode;
        }

        D3D11_BUFFER_DESC vbd;
        std::memset(&vbd, 0, sizeof(vbd));
        vbd.ByteWidth = (UINT)(gpu.size() * sizeof(GpuVertex));
        vbd.Usage = D3D11_USAGE_DYNAMIC;
        vbd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
        vbd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
        D3D11_SUBRESOURCE_DATA vsd;
        std::memset(&vsd, 0, sizeof(vsd));
        vsd.pSysMem = &gpu[0];
        ID3D11Buffer *vb = 0;
        if(FAILED(m->dev->CreateBuffer(&vbd, &vsd, &vb))) continue;

        D3D11_BUFFER_DESC ibd;
        std::memset(&ibd, 0, sizeof(ibd));
        ibd.ByteWidth = (UINT)(b.indices.size() * sizeof(unsigned int));
        ibd.Usage = D3D11_USAGE_DYNAMIC;
        ibd.BindFlags = D3D11_BIND_INDEX_BUFFER;
        ibd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
        D3D11_SUBRESOURCE_DATA isd;
        std::memset(&isd, 0, sizeof(isd));
        isd.pSysMem = &b.indices[0];
        ID3D11Buffer *ib = 0;
        if(FAILED(m->dev->CreateBuffer(&ibd, &isd, &ib)))
        {
            vb->Release();
            continue;
        }

        ID3D11ShaderResourceView *srv = m->whiteSrv;
        ID3D11SamplerState *sampler = m->linearSampler;
        if(mode == kGhwModeAtlas)
        {
            srv = m->atlasSrv;
            sampler = m->pointSampler;
        }
        else if(mode == kGhwModeImage)
        {
            for(std::map<int, Impl::ImageEntry>::iterator im = m->images.begin();
                im != m->images.end(); ++im)
            {
                if(im->second.texture == texture && im->second.srv)
                {
                    srv = im->second.srv;
                    im->second.lastFrame = m->frame;
                    break;
                }
            }
        }
        m->ctx->PSSetShaderResources(0, 1, &srv);
        m->ctx->PSSetSamplers(0, 1, &sampler);

        UINT stride = sizeof(GpuVertex), offset = 0;
        m->ctx->IASetVertexBuffers(0, 1, &vb, &stride, &offset);
        m->ctx->IASetIndexBuffer(ib, DXGI_FORMAT_R32_UINT, 0);
        m->ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
        m->ctx->DrawIndexed((UINT)b.indices.size(), 0, 0);
        ++m->drawCalls;
        m->indexCount += (int)b.indices.size();

        vb->Release(); ib->Release();
    }
}

void GpuHwNativeRenderer::EndFrame()
{
    if(!m->ctx) return;
    if(m->timestampStarted && m->qEnd)
        m->ctx->End(m->qEnd);
    if(m->qDisjoint) m->ctx->End(m->qDisjoint);
    if(m->swap)
    {
        UINT flags = 0;
        if(m->preferFlip && m->syncInterval == 0) flags = DXGI_PRESENT_ALLOW_TEARING;
        m->swap->Present((UINT)m->syncInterval, flags);
    }
    if(m->qStart && m->qEnd && m->qDisjoint)
    {
        UINT64 a = 0, b = 0;
        D3D11_QUERY_DATA_TIMESTAMP_DISJOINT dj;
        std::memset(&dj, 0, sizeof(dj));
        if(SUCCEEDED(m->ctx->GetData(m->qStart, &a, sizeof(a), 0)) &&
           SUCCEEDED(m->ctx->GetData(m->qEnd, &b, sizeof(b), 0)) &&
           SUCCEEDED(m->ctx->GetData(m->qDisjoint, &dj, sizeof(dj), 0)) &&
           !dj.Disjoint && dj.Frequency > 0)
            m->lastGpuMs = (double)(b - a) * 1000.0 / (double)dj.Frequency;
    }
}

bool GpuHwNativeRenderer::ReadFramebuffer(unsigned char *rgba, int w, int h)
{
    if(!m->dev || !m->ctx || !rgba || w <= 0 || h <= 0) return false;
    ID3D11Texture2D *src = m->swap ? m->backbuf : m->offscreen;
    if(!src) return false;
    if(!m->staging || m->w != w || m->h != h)
    {
        ReleaseIUnknown(m->staging);
        D3D11_TEXTURE2D_DESC td;
        std::memset(&td, 0, sizeof(td));
        td.Width = w; td.Height = h; td.MipLevels = 1; td.ArraySize = 1;
        td.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        td.SampleDesc.Count = 1;
        td.Usage = D3D11_USAGE_STAGING;
        td.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
        if(FAILED(m->dev->CreateTexture2D(&td, 0, &m->staging))) return false;
    }
    m->ctx->CopyResource(m->staging, src);
    D3D11_MAPPED_SUBRESOURCE mr;
    std::memset(&mr, 0, sizeof(mr));
    if(FAILED(m->ctx->Map(m->staging, 0, D3D11_MAP_READ, 0, &mr))) return false;
    for(int y = 0; y < h; ++y)
    {
        const unsigned char *s = (const unsigned char *)mr.pData + (std::size_t)y * mr.RowPitch;
        std::memcpy(rgba + (std::size_t)y * w * 4, s, (std::size_t)w * 4);
    }
    m->ctx->Unmap(m->staging, 0);
    return true;
}

bool GpuHwNativeRenderer::CreatePresentTarget(void *hwnd, int w, int h)
{
    if(!m->dev || !hwnd || w <= 0 || h <= 0) return false;
    IDXGIDevice *dxdev = 0;
    IDXGIAdapter *adapter = 0;
    IDXGIFactory1 *factory = 0;
    if(FAILED(m->dev->QueryInterface(__uuidof(IDXGIDevice), (void **)&dxdev)))
        return false;
    if(SUCCEEDED(dxdev->GetAdapter(&adapter)))
        adapter->GetParent(__uuidof(IDXGIFactory1), (void **)&factory);
    dxdev->Release();
    if(!factory) { ReleaseIUnknown(adapter); return false; }

    ReleaseIUnknown(m->rtv);
    m->rtv = 0;
    ReleaseIUnknown(m->backbuf);
    ReleaseIUnknown(m->swap);

    DXGI_SWAP_CHAIN_DESC scd;
    std::memset(&scd, 0, sizeof(scd));
    scd.BufferDesc.Width = (UINT)w;
    scd.BufferDesc.Height = (UINT)h;
    scd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    scd.BufferDesc.RefreshRate.Numerator = 60;
    scd.BufferDesc.RefreshRate.Denominator = 1;
    scd.SampleDesc.Count = 1;
    scd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    scd.BufferCount = 2;
    scd.OutputWindow = (HWND)hwnd;
    scd.Windowed = TRUE;
    scd.SwapEffect = m->preferFlip ? DXGI_SWAP_EFFECT_FLIP_DISCARD
                                   : DXGI_SWAP_EFFECT_DISCARD;
    scd.Flags = (m->preferFlip && m->syncInterval == 0)
              ? DXGI_SWAP_CHAIN_FLAG_ALLOW_TEARING : 0;

    HRESULT hr = factory->CreateSwapChain(m->dev, &scd, &m->swap);
    if(FAILED(hr) && m->preferFlip)
    {
        scd.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;
        scd.Flags = 0;
        hr = factory->CreateSwapChain(m->dev, &scd, &m->swap);
    }
    factory->Release();
    ReleaseIUnknown(adapter);
    if(FAILED(hr)) return false;

    if(FAILED(m->swap->GetBuffer(0, __uuidof(ID3D11Texture2D),
                                 (void **)&m->backbuf)))
        return false;
    if(FAILED(m->dev->CreateRenderTargetView(m->backbuf, 0, &m->rtv)))
        return false;
    m->w = w; m->h = h;
    ReleaseIUnknown(m->offscreen);
    ReleaseIUnknown(m->staging);
    return true;
}

void GpuHwNativeRenderer::SetPresentOptions(int syncInterval, int preferFlip)
{
    m->syncInterval = syncInterval < 0 ? 0 : (syncInterval > 4 ? 4 : syncInterval);
    m->preferFlip = preferFlip ? 1 : 0;
}

bool GpuHwNativeRenderer::PresentAttached() const
{
    return m->swap != 0 && m->rtv != 0;
}

int GpuHwNativeRenderer::SetImageSlot(int imageId, const void *rgba, int w, int h)
{
    if(!m->dev || !imageId || !rgba || w <= 0 || h <= 0) return 0;
    std::map<int, Impl::ImageEntry>::iterator old = m->images.find(imageId);
    if(old != m->images.end())
    {
        ReleaseIUnknown(old->second.srv);
        ReleaseIUnknown(old->second.tex);
        m->images.erase(old);
    }
    D3D11_TEXTURE2D_DESC td;
    std::memset(&td, 0, sizeof(td));
    td.Width = w; td.Height = h; td.MipLevels = 1; td.ArraySize = 1;
    td.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    td.SampleDesc.Count = 1;
    td.Usage = D3D11_USAGE_DEFAULT;
    td.BindFlags = D3D11_BIND_SHADER_RESOURCE;
    D3D11_SUBRESOURCE_DATA sd;
    std::memset(&sd, 0, sizeof(sd));
    sd.pSysMem = rgba; sd.SysMemPitch = (UINT)w * 4;
    ID3D11Texture2D *tex = 0;
    ID3D11ShaderResourceView *srv = 0;
    if(FAILED(m->dev->CreateTexture2D(&td, &sd, &tex))) return 0;
    D3D11_SHADER_RESOURCE_VIEW_DESC vd;
    std::memset(&vd, 0, sizeof(vd));
    vd.Format = td.Format;
    vd.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
    vd.Texture2D.MipLevels = 1;
    if(FAILED(m->dev->CreateShaderResourceView(tex, &vd, &srv)))
    {
        tex->Release();
        return 0;
    }
    if(m->images.size() >= 16)
    {
        std::map<int, Impl::ImageEntry>::iterator victim = m->images.end();
        int oldest = 0;
        for(std::map<int, Impl::ImageEntry>::iterator it = m->images.begin();
            it != m->images.end(); ++it)
        {
            if(victim == m->images.end() || it->second.lastFrame < oldest)
            {
                victim = it; oldest = it->second.lastFrame;
            }
        }
        if(victim != m->images.end())
        {
            ReleaseIUnknown(victim->second.srv);
            ReleaseIUnknown(victim->second.tex);
            m->images.erase(victim);
            ++m->evictions;
        }
    }
    const int textureId = m->nextTexture++;
    Impl::ImageEntry e;
    e.tex = tex; e.srv = srv; e.texture = textureId;
    e.w = w; e.h = h; e.lastFrame = m->frame;
    m->images[imageId] = e;
    return textureId;
}

bool GpuHwNativeRenderer::HasImageSlot(int imageId) const
{
    return m->images.find(imageId) != m->images.end();
}

int GpuHwNativeRenderer::TextureIdForImage(int imageId) const
{
    std::map<int, Impl::ImageEntry>::const_iterator it = m->images.find(imageId);
    return it == m->images.end() ? 0 : it->second.texture;
}

int GpuHwNativeRenderer::ImageSlotCount() const { return (int)m->images.size(); }
int GpuHwNativeRenderer::TextureEvictionCount() const { return m->evictions; }
int GpuHwNativeRenderer::AtlasTextureId() const { return 1; }

bool GpuHwNativeRenderer::Initialized() const { return m->initialized; }
bool GpuHwNativeRenderer::IsHardware() const { return m->initialized && m->hardware; }
const char *GpuHwNativeRenderer::DriverName() const { return m->driver.c_str(); }
const char *GpuHwNativeRenderer::Identity() const { return m->identity.c_str(); }
const char *GpuHwNativeRenderer::FallbackReason() const { return m->fallback.c_str(); }
int GpuHwNativeRenderer::HardwareAdapterCount() const { return m->hardwareCount; }
int GpuHwNativeRenderer::DrawCalls() const { return m->drawCalls; }
int GpuHwNativeRenderer::IndexCount() const { return m->indexCount; }
int GpuHwNativeRenderer::SelectedAdapterIndex() const { return m->selectedIndex; }
int GpuHwNativeRenderer::SelectedAdapterPreference() const { return m->selectedPreference; }
int GpuHwNativeRenderer::TimestampSupported() const { return m->qStart ? 1 : 0; }
double GpuHwNativeRenderer::LastGpuMs() const { return m->lastGpuMs; }

void GpuHwNativeRenderer::QueryStats(char *buf, int cap) const
{
    if(!buf || cap <= 0) return;
    std::snprintf(buf, (std::size_t)cap,
        "policy=%d forced=%d selected=%d pref=%d apref=%d hw_count=%d driver=%s "
        "reason=%s gpu_ms=%.3f draws=%d indices=%d images=%d evictions=%d "
        "sync=%d flip=%d",
        m->policy, m->forcedAdapter, m->selectedIndex, m->selectedPreference,
        m->adapterPreference,
        m->hardwareCount, m->driver.c_str(), m->fallback.c_str(), m->lastGpuMs,
        m->drawCalls, m->indexCount, ImageSlotCount(), m->evictions,
        m->syncInterval, m->preferFlip);
}

}} /* namespace NsCChart::GpuHw */
