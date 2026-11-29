#ifndef CCHART_GPUHW_CANVAS_H
#define CCHART_GPUHW_CANVAS_H

/*============================================================================*/
/*  Windows GPU-hardware acceleration path (P7)                                */
/*                                                                              */
/*  Additive only: not part of Plot.sln, Plotu.lib, CChart.dll, shipped headers */
/*  or the 119-file frozen baseline.  GpuHwCanvas translates a Core display     */
/*  list into additive native D3D11 buckets.  P7.1 supplies geometry clipping  */
/*  and semantic accounting; P7.2 supplies glyph atlas, image textures, shader */
/*  gradients, ear-clipped polygons and rounded-rect SDF.                      */
/*============================================================================*/

#include "../CChartCore/include/CChartCore/DrawCommand.h"
#include "../CChartCore/include/CChartCore/Transform3DCore.h"
#include "GpuHwNative.h"

#include <vector>

namespace NsCChart { namespace GpuHw {

/* 5x7 ASCII glyphs, rows low-five-bits, row 0 = top. */
struct Glyph5x7
{
    unsigned char row[7];
};

/* Returns 0 for code points outside the implemented ASCII subset. */
const Glyph5x7 *GpuHwGlyph(unsigned int ch);

class GpuHwCanvas : public Core::ICanvas
{
public:
    /* policy follows CcD3d11DriverPolicy: 0 WARP, 1 auto, 2 hardware-only.
     * forcedAdapterIndex >= 0 is a P7.3 opt-in and does not change the old
     * one-argument construction semantics. */
    explicit GpuHwCanvas(int policy = 2, int forcedAdapterIndex = -1, int adapterPreference = 0);	/* [GPUHW-P8B] */
    ~GpuHwCanvas() override;

    /* Core::ICanvas frozen vocabulary. */
    void Clear(const Core::CcColor &color) override;
    void FillRect(const Core::CcRect &rect, const Core::CcColor &color) override;
    void RectEdge(const Core::CcRect &rect, const Core::CcColor &color,
                  int width, int style) override;
    void Line(const Core::CcPoint &p0, const Core::CcPoint &p1,
              const Core::CcColor &color, int width, int style) override;
    void FillEllipse(const Core::CcRect &rect, const Core::CcColor &color) override;

    unsigned Caps() const override;
    unsigned EffectCaps() const override;
    void Polyline(const Core::CcPoint *pts, int n, const Core::CcColor &color,
                  int width, int style) override;
    void Polygon(const Core::CcPoint *pts, int n, const Core::CcColor &color) override;
    void RoundedRect(const Core::CcRect &rect, double radius,
                     const Core::CcColor &fill, const Core::CcColor &stroke,
                     int width) override;
    void GradientRect(const Core::CcRect &rect, const Core::CcColor &c0,
                      const Core::CcColor &c1, int dir) override;
    void Text(const Core::CcPoint &pos, const char32_t *text, int len,
              int fontId, int flags, const Core::CcColor &color) override;
    void PushClipRect(const Core::CcRect &rect) override;
    void PopClip() override;
    void Image(const Core::CcPoint &pos, int imageId, double scale) override;
    void RadialGradient(const Core::CcRect &rect, const Core::CcPoint &center,
                        double radius, const Core::CcColor &c0,
                        const Core::CcColor &c1) override;
    void Arrow(const Core::CcPoint &from, const Core::CcPoint &to,
               const Core::CcColor &color, double headLen, double headAngle,
               int style) override;

    /* Frame lifecycle. */
    bool BeginFrame(int w, int h);
    void EndFrame();
    bool ReadRgba(unsigned char *rgba, int w, int h);

    bool AttachPresentTarget(void *hwnd, int w, int h);
    void SetPresentOptions(int syncInterval, int preferFlip);
    bool PresentAttached() const;

    bool Render(const std::vector<Core::DrawCommand> &cmds, int w, int h);
    /* P8a release bridge: present one top-down RGBA framebuffer as a
     * full-screen image quad.  No Core draw-command vector is required. */
    bool RenderImageFrame(const unsigned char *rgba, int w, int h, int imageId);

    /* P7.2 additive image slot registry.  rgba is top-down w*h*4 bytes. */
    int  SetImageSlot(int imageId, const void *rgba, int w, int h);
    bool HasImageSlot(int imageId) const;

    /* Diagnostics. */
    bool HardwareAccelerated() const;
    const char *AdapterName() const;
    const char *DriverName() const;
    const char *Identity() const;
    const char *FallbackReason() const;
    int  DrawCalls() const;
    int  TriangleCount() const;
    int  CommandCount() const;
    int  HardwareAdapterCount() const;
    int  LastGpuDrawCalls() const;
    int  VertexCount() const;
    int  IndexCount() const;
    int  BucketCount() const;
    int  SelectedAdapterIndex() const;
    int  SelectedAdapterPreference() const;
    int  TimestampSupported() const;
    double LastGpuMs() const;

    /* Correctness ledgers.  Additive-module only; no shipped header/ABI. */
    int  ClipPushCount() const;
    int  ClipPopCount() const;
    int  ClipRejectCount() const;
    int  ClipTrimCount() const;
    int  StyleCount(int style) const;
    int  StyleFallbackCount() const;
    int  OpaqueTriangleCount() const;
    int  AlphaTriangleCount() const;
    int  DegradedRoundedRectCount() const;
    int  DegradedImageCount() const;
    int  TextRunCount() const;
    int  AtlasGlyphCount() const;
    int  GlyphFallbackCount() const;
    int  FontFlagsIgnoredCount() const;
    int  ShaderGradientCount() const;
    int  RadialShaderCount() const;
    int  RoundedSdfCount() const;
    int  ImageQuadCount() const;
    int  EarClipPolygonCount() const;
    int  DegenerateTriangleCount() const;
    int  TextureEvictionCount() const;
    void QueryLedger(char *buf, int cap) const;
    void QueryStats(char *buf, int cap) const;

private:
    GpuHwNativeRenderer m_native;
    int  m_w, m_h;
    int  m_drawCalls;
    int  m_lastGpuDrawCalls;
    int  m_commandCount;
    GpuHwBucketMap m_buckets;
    std::vector<Core::CcRect> m_clips;

    int  m_clipPushes;
    int  m_clipPops;
    int  m_clipRejects;
    int  m_clipTrims;
    int  m_styleCounts[16];
    int  m_styleFallbacks;
    int  m_opaqueTris;
    int  m_alphaTris;
    int  m_degradedRoundedRects;
    int  m_degradedImages;
    int  m_textRuns;
    int  m_atlasGlyphs;
    int  m_glyphFallbacks;
    int  m_fontFlagsIgnored;
    int  m_shaderGradients;
    int  m_radialShaders;
    int  m_roundedSdf;
    int  m_imageQuads;
    int  m_earClipPolygons;
    int  m_degenerateTriangles;

    GpuHwVertex MakeVertex(double x, double y, const Core::CcColor &c) const;
    GpuHwVertex MakeEffect(double x, double y, const Core::CcColor &c0,
                           const Core::CcColor &c1, double p0, double p1,
                           double p2, double p3, double u, double v,
                           int mode, int texture) const;
    void EmitPolygon(const std::vector<GpuHwVertex> &v);
    void Tri(const Core::CcPoint &a, const Core::CcPoint &b,
             const Core::CcPoint &c, const Core::CcColor &ca,
             const Core::CcColor &cb, const Core::CcColor &cc);
    void Quad(const Core::CcPoint &a, const Core::CcPoint &b,
              const Core::CcPoint &c, const Core::CcPoint &d,
              const Core::CcColor &color);
    void ThickLine(const Core::CcPoint &a, const Core::CcPoint &b,
                   const Core::CcColor &color, int width);
    bool Visible(const Core::CcRect &r) const;

    Core::CcRect EffectiveClip() const;
    void ClipPolygonAgainstRect(const std::vector<GpuHwVertex> &in,
                                const Core::CcRect &clip,
                                std::vector<GpuHwVertex> *out);

    GpuHwCanvas(const GpuHwCanvas &);
    GpuHwCanvas &operator=(const GpuHwCanvas &);
};

}} /* namespace NsCChart::GpuHw */

#endif /* CCHART_GPUHW_CANVAS_H */
