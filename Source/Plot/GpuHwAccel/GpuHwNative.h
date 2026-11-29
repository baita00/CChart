#ifndef CCHART_GPUHW_NATIVE_H
#define CCHART_GPUHW_NATIVE_H

/*============================================================================*/
/*  Additive P7.2 native D3D11 renderer.                                       */
/*                                                                              */
/*  This file is NOT part of Plot.sln, Plotu.lib, CChart.dll, shipped headers  */
/*  or the frozen 119-file baseline.  It intentionally does not modify         */
/*  CChartCore/platform/D3d11Backend.*: that module is part of the frozen Core  */
/*  evidence chain.  GpuHwNative owns its own device, shaders, vertex buffers,  */
/*  glyph atlas and image textures so GpuHwAccel can exercise genuine GPU      */
/*  primitives while keeping every shipped path untouched.                     */
/*============================================================================*/

#include <map>
#include <vector>

namespace NsCChart { namespace GpuHw {

/* Effect modes understood by the additive pixel shader. */
enum GpuHwEffectMode
{
    kGhwModeSolid   = 0, /* straight vertex colour                         */
    kGhwModeGradient= 1, /* uv.x lerp(vertex colour, colour2)              */
    kGhwModeAtlas   = 2, /* R8 glyph atlas, colour multiplies coverage     */
    kGhwModeImage   = 3, /* RGBA image slot, colour multiplies texel       */
    kGhwModeRadial  = 4, /* p.xy=centre, p.z=radius, uv=screen position     */
    kGhwModeRounded = 5  /* p=rect bounds, colour2.r=radius, signed distance*/
};

/* Screen-space vertex.  Conversion to NDC happens at upload, so geometry
 * clipping can interpolate all attributes in a single coordinate system. */
struct GpuHwVertex
{
    double x, y;
    float  r, g, b, a;       /* primary colour / gradient start             */
    float  r2, g2, b2, a2;   /* gradient end / rounded radius in r2          */
    float  p0, p1, p2, p3;   /* shader parameters                            */
    double u, v;             /* atlas uv, gradient t or screen coordinate   */
    int    mode;
    int    texture;          /* 0 none, 1 atlas, >=1000 image slot texture   */

    GpuHwVertex()
        : x(0), y(0), r(0), g(0), b(0), a(1),
          r2(0), g2(0), b2(0), a2(1),
          p0(0), p1(0), p2(0), p3(0), u(0), v(0),
          mode(kGhwModeSolid), texture(0) {}
};

struct GpuHwBucket
{
    std::vector<GpuHwVertex>   vertices;
    std::vector<unsigned int>  indices;
};

/* Mode in the high 32 bits, texture id in the low 32 bits.  std::map keeps a
 * stable submit order, which is required for deterministic pixel hashes. */
inline unsigned long long GpuHwBucketKey(int mode, int texture)
{
    return ((unsigned long long)(unsigned int)mode << 32) |
           (unsigned long long)(unsigned int)texture;
}

typedef std::map<unsigned long long, GpuHwBucket> GpuHwBucketMap;

class GpuHwNativeRenderer
{
public:
    /* policy: 0 WARP only, 1 auto, 2 hardware only (no silent fallback).
     * forcedAdapterIndex >= 0 selects that DXGI enumeration slot explicitly. */
    GpuHwNativeRenderer(int policy, int forcedAdapterIndex = -1, int adapterPreference = 0);	/* [GPUHW-P8B] */
    ~GpuHwNativeRenderer();

    bool Initialize();

    bool BeginFrame(int w, int h);
    void Clear(float r, float g, float b, float a);
    void DrawBuckets(const GpuHwBucketMap &buckets);
    void EndFrame();
    bool ReadFramebuffer(unsigned char *rgba, int w, int h);

    /* Optional HWND present path.  syncInterval 0 disables VSync; preferFlip
     * requests MODERN/FLIP_DISCARD where the SDK permits it. */
    bool CreatePresentTarget(void *hwnd, int w, int h);
    void SetPresentOptions(int syncInterval, int preferFlip);
    bool PresentAttached() const;

    /* Image slot registry.  Returns texture id (>=1000) or 0 on failure.
     * rgba is top-down w*h*4 bytes.  LRU eviction keeps the cache bounded. */
    int  SetImageSlot(int imageId, const void *rgba, int w, int h);
    bool HasImageSlot(int imageId) const;
    int  TextureIdForImage(int imageId) const;
    int  ImageSlotCount() const;
    int  TextureEvictionCount() const;
    int  AtlasTextureId() const;

    /* Diagnostics and P7.3 measurement hooks. */
    bool Initialized() const;
    bool IsHardware() const;
    const char *DriverName() const;
    const char *Identity() const;
    const char *FallbackReason() const;
    int  HardwareAdapterCount() const;
    int  DrawCalls() const;
    int  IndexCount() const;
    int  SelectedAdapterIndex() const;
    int  SelectedAdapterPreference() const;
    int  TimestampSupported() const;
    double LastGpuMs() const;
    void QueryStats(char *buf, int cap) const;

private:
    struct Impl;
    Impl *m;

    GpuHwNativeRenderer(const GpuHwNativeRenderer &);
    GpuHwNativeRenderer &operator=(const GpuHwNativeRenderer &);
};

}} /* namespace NsCChart::GpuHw */

#endif /* CCHART_GPUHW_NATIVE_H */
