#ifndef CCHART_CORE_D3D11BACKEND_H
#define CCHART_CORE_D3D11BACKEND_H

/* P5d Windows D3D11 backend.  Platform layer only; never part of cchartcore.
 * D3D11/COM types are hidden behind Impl so this header stays includable by
 * platform-neutral code.  A WARP software device is used so the backend is
 * deterministic and runs on machines without a discrete GPU.  This adapter
 * does not touch the shipped D3D11 renderer, SetRenderBackend API or DLL. */
#include "CChartCore/I3DBackend.h"

#include <string>
#include <vector>

namespace NsCChart { namespace Core {

/* Device selection policy.  kWarpOnly is the frozen deterministic path used
 * by the archived P5d evidence.  kAuto enumerates DXGI adapters, prefers the
 * first usable hardware adapter and falls back to WARP.  kHardwareOnly never
 * falls back and is intended for diagnostics. */
enum CcD3d11DriverPolicy
{
    kD3d11WarpOnly = 0,
    kD3d11Auto = 1,
    kD3d11HardwareOnly = 2
};

/* ASCII-only snapshot of one DXGI adapter, for platform-neutral callers. */
struct CcD3d11AdapterInfo
{
    char   name[128];
    unsigned vendorId;
    unsigned deviceId;
    bool   software;
    /* P5 post-release: preference score for hardware ordering.  Higher is
       preferred.  Populated by the enumerator; zero for legacy callers. */
    int    preference;
    CcD3d11AdapterInfo() : vendorId(0), deviceId(0), software(false),
                           preference(0)
    {
        name[0] = 0;
    }
};

/* Deterministic hardware-adapter ranking used by kD3d11Auto.  Scores are
 * derived only from fields already present in the DXGI adapter desc, so the
 * choice is reproducible without benchmark timing.  WARP always scores below
 * any hardware adapter.  Returns a positive score for preferred devices. */
inline int CcD3d11AdapterPreference(unsigned vendorId, unsigned deviceId,
                                    bool software, const char *name)
{
    if(software) return 0;
    int score = 0;
    if(vendorId == 0x10DE || vendorId == 0x1002) score = 300;
    else if(vendorId == 0x8086) score = 200;
    else score = 100;
    if(name)
    {
        const std::string n(name);
        if(n.find("RTX") != std::string::npos ||
           n.find("Radeon RX") != std::string::npos ||
           n.find("Quadro") != std::string::npos) score += 20;
        if(n.find("Basic Render") != std::string::npos) score -= 400;
    }
    score += (int)(deviceId & 0x0Fu);
    return score;
}

/* Returns the index of the highest-scored hardware adapter in `adapters`,
 * or -1 when none is usable.  Ties keep enumeration order (stable). */
inline int CcD3d11PickBestHardware(const std::vector<CcD3d11AdapterInfo> &adapters)
{
    int best = -1, bestScore = 0;
    for(std::size_t i = 0; i < adapters.size(); ++i)
    {
        if(adapters[i].software) continue;
        const int score = adapters[i].preference > 0 ? adapters[i].preference
            : CcD3d11AdapterPreference(adapters[i].vendorId, adapters[i].deviceId,
                                       false, adapters[i].name);
        if(score <= 0) continue;
        if(best < 0 || score > bestScore) { best = (int)i; bestScore = score; }
    }
    return best;
}

/* Returns a stable textual reason describing the chosen ranking, used by
 * Identity() diagnostics so the selection rule is auditable. */
inline const char *CcD3d11SelectionRule()
{
    return "discrete_vendor=300 integrated_vendor=200 other_hw=100 "
           "discrete_name_hint=+20 software=0 stable_tie_by_enum_index";
}

/* Returns adapter count.  Requires a Windows process with DXGI available. */
int CcD3d11EnumerateAdapters(std::vector<CcD3d11AdapterInfo> *out);

class D3d11Backend : public I3DBackend
{
public:
    /* forcedAdapterIndex >= 0 selects that enumeration slot for hardware
     * attempts (out-of-range / software slots force the fallback path). */
    explicit D3d11Backend(CcD3d11DriverPolicy policy = kD3d11Auto,
                          int forcedAdapterIndex = -1);
    ~D3d11Backend() override;

    CcD3d11DriverPolicy Policy() const;
    const char *DriverName() const;
    const char *FallbackReason() const;
    int HardwareAdapterCount() const;

    Cc3DBackendKind Kind() const override { return k3DD3D11; }
    unsigned Caps() const override { return k3DCapAll; } /* frozen base */
    /* CapsEx() declares native DrawIndexed, but line-loop / fan fall back to
       strip; k3DCapPresent appears once a swap chain is attached. */
    unsigned CapsEx() const override;

    bool BeginFrame(int surfaceW, int surfaceH, int texW, int texH) override;
    void EndFrame() override;
    void Clear(float r, float g, float b, float a) override;
    void SetState(const CcR3State &state) override;
    void Draw(const std::vector<CcR3Vertex> &verts, Cc3DPrim prim) override;
    void DrawIndexed(const std::vector<CcR3Vertex> &verts,
                     const std::vector<unsigned int> &indices,
                     Cc3DPrim prim) override;

    void SetViewport(int x, int y, int w, int h) override;
    void EnableDepthTest(bool on) override;
    void EnableBlend(bool on) override;
    bool ReadFramebuffer(unsigned char *rgba, int w, int h) override;

    const char *Identity() const;
    bool Initialized() const;

    /* P5g: optional native present path.  hwnd is a Win32 HWND passed as void*
       so this header needs no windows.h.  Creates a DXGI swap chain on the
       selected device; EndFrame() then calls Present().  Returns false if the
       device/swap chain cannot be created (offscreen path remains usable).
       Purely opt-in: the shipped renderer and DLL are untouched. */
    bool CreatePresentTarget(void *hwnd, int w, int h);
    bool PresentAttached() const;

private:
    struct Impl;
    Impl *m;

    D3d11Backend(const D3d11Backend &);
    D3d11Backend &operator=(const D3d11Backend &);
};

}} /* namespace NsCChart::Core */

#endif /* CCHART_CORE_D3D11BACKEND_H */
