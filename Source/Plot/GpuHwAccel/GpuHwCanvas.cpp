#include "GpuHwCanvas.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>

namespace NsCChart { namespace GpuHw {

namespace {

/* Deterministic 5x7 ASCII glyph table. */
const Glyph5x7 *GlyphFor(unsigned int ch)
{
    static const Glyph5x7 qmark = {{0x0E,0x11,0x01,0x02,0x04,0x00,0x04}};
    if(ch >= 'a' && ch <= 'z') ch -= 32;
    static const Glyph5x7 table[] = {
        {{0,0,0,0,0,0,0}}, {{0x04,0x04,0x04,0x04,0x04,0x00,0x04}},
        {{0x0A,0x0A,0x00,0x00,0x00,0x00,0x00}},
        {{0x0A,0x0A,0x1F,0x0A,0x1F,0x0A,0x0A}},
        {{0x04,0x0F,0x14,0x0E,0x05,0x1E,0x04}},
        {{0x19,0x19,0x02,0x04,0x08,0x13,0x13}},
        {{0x0C,0x12,0x14,0x08,0x15,0x12,0x0D}},
        {{0x04,0x04,0x00,0x00,0x00,0x00,0x00}},
        {{0x02,0x04,0x08,0x08,0x08,0x04,0x02}},
        {{0x08,0x04,0x02,0x02,0x02,0x04,0x08}},
        {{0x00,0x04,0x15,0x0E,0x15,0x04,0x00}},
        {{0x00,0x04,0x04,0x1F,0x04,0x04,0x00}},
        {{0x00,0x00,0x00,0x00,0x0C,0x04,0x08}},
        {{0x00,0x00,0x00,0x1F,0x00,0x00,0x00}},
        {{0x00,0x00,0x00,0x00,0x00,0x0C,0x0C}},
        {{0x01,0x01,0x02,0x04,0x08,0x10,0x10}},
        {{0x0E,0x11,0x13,0x15,0x19,0x11,0x0E}},
        {{0x04,0x0C,0x04,0x04,0x04,0x04,0x0E}},
        {{0x0E,0x11,0x01,0x02,0x04,0x08,0x1F}},
        {{0x1F,0x02,0x04,0x02,0x01,0x11,0x0E}},
        {{0x02,0x06,0x0A,0x12,0x1F,0x02,0x02}},
        {{0x1F,0x10,0x1E,0x01,0x01,0x11,0x0E}},
        {{0x06,0x08,0x10,0x1E,0x11,0x11,0x0E}},
        {{0x1F,0x01,0x02,0x04,0x08,0x08,0x08}},
        {{0x0E,0x11,0x11,0x0E,0x11,0x11,0x0E}},
        {{0x0E,0x11,0x11,0x0F,0x01,0x02,0x0C}},
        {{0x00,0x0C,0x0C,0x00,0x0C,0x0C,0x00}},
        {{0x00,0x0C,0x0C,0x00,0x0C,0x04,0x08}},
        {{0x02,0x04,0x08,0x10,0x08,0x04,0x02}},
        {{0x00,0x00,0x1F,0x00,0x1F,0x00,0x00}},
        {{0x08,0x04,0x02,0x01,0x02,0x04,0x08}},
        {{0x0E,0x11,0x01,0x02,0x04,0x00,0x04}},
        {{0x0E,0x11,0x17,0x15,0x17,0x10,0x0E}},
        {{0x0E,0x11,0x11,0x1F,0x11,0x11,0x11}},
        {{0x1E,0x11,0x11,0x1E,0x11,0x11,0x1E}},
        {{0x0E,0x11,0x10,0x10,0x10,0x11,0x0E}},
        {{0x1C,0x12,0x11,0x11,0x11,0x12,0x1C}},
        {{0x1F,0x10,0x10,0x1E,0x10,0x10,0x1F}},
        {{0x1F,0x10,0x10,0x1E,0x10,0x10,0x10}},
        {{0x0E,0x11,0x10,0x17,0x11,0x11,0x0F}},
        {{0x11,0x11,0x11,0x1F,0x11,0x11,0x11}},
        {{0x0E,0x04,0x04,0x04,0x04,0x04,0x0E}},
        {{0x07,0x02,0x02,0x02,0x02,0x12,0x0C}},
        {{0x11,0x12,0x14,0x18,0x14,0x12,0x11}},
        {{0x10,0x10,0x10,0x10,0x10,0x10,0x1F}},
        {{0x11,0x1B,0x15,0x15,0x11,0x11,0x11}},
        {{0x11,0x19,0x15,0x13,0x11,0x11,0x11}},
        {{0x0E,0x11,0x11,0x11,0x11,0x11,0x0E}},
        {{0x1E,0x11,0x11,0x1E,0x10,0x10,0x10}},
        {{0x0E,0x11,0x11,0x11,0x15,0x12,0x0D}},
        {{0x1E,0x11,0x11,0x1E,0x14,0x12,0x11}},
        {{0x0F,0x10,0x10,0x0E,0x01,0x01,0x1E}},
        {{0x1F,0x04,0x04,0x04,0x04,0x04,0x04}},
        {{0x11,0x11,0x11,0x11,0x11,0x11,0x0E}},
        {{0x11,0x11,0x11,0x11,0x11,0x0A,0x04}},
        {{0x11,0x11,0x11,0x15,0x15,0x1B,0x11}},
        {{0x11,0x11,0x0A,0x04,0x0A,0x11,0x11}},
        {{0x11,0x11,0x0A,0x04,0x04,0x04,0x04}},
        {{0x1F,0x01,0x02,0x04,0x08,0x10,0x1F}},
        {{0x0E,0x08,0x08,0x08,0x08,0x08,0x0E}},
        {{0x00,0x10,0x08,0x04,0x02,0x01,0x00}},
        {{0x0E,0x02,0x02,0x02,0x02,0x02,0x0E}},
        {{0x04,0x0A,0x11,0x00,0x00,0x00,0x00}},
        {{0x00,0x00,0x00,0x00,0x00,0x00,0x1F}},
        {{0x04,0x02,0x00,0x00,0x00,0x00,0x00}}
    };
    if(ch >= 0x20 && ch <= 0x60) return &table[ch - 0x20];
    if(ch >= 0x61 && ch <= 0x7A) return &table[ch - 0x20];
    if(ch == 0x7F) return &qmark;
    return 0;
}

enum LocalPenStyle
{
    kPsSolid = 0, kPsDash = 1, kPsDot = 2, kPsDashDot = 3,
    kPsDashDotDot = 4, kPsNull = 5, kPsInsideFrame = 6,
    kPsUserStyle = 7, kPsAlternate = 8
};

struct PenStyleSpec
{
    bool solid, nullPen, fallback, insideFrame;
    int n;
    double seg[6];
    const char *name;
    PenStyleSpec()
        : solid(false), nullPen(false), fallback(false), insideFrame(false),
          n(0), name("unknown")
    {
        std::memset(seg, 0, sizeof(seg));
    }
};

PenStyleSpec DecodePenStyle(int style, int width)
{
    const double w = (double)(width > 0 ? width : 1);
    PenStyleSpec s;
    switch(style)
    {
    case kPsSolid:
        s.solid = true; s.n = 1; s.seg[0] = 1.0; s.name = "solid"; break;
    case kPsDash:
        s.n = 2; s.seg[0] = 3.0 * w; s.seg[1] = w; s.name = "dash"; break;
    case kPsDot:
        s.n = 2; s.seg[0] = w; s.seg[1] = w; s.name = "dot"; break;
    case kPsDashDot:
        s.n = 4; s.seg[0] = 3.0 * w; s.seg[1] = w;
        s.seg[2] = w; s.seg[3] = w; s.name = "dashdot"; break;
    case kPsDashDotDot:
        s.n = 6; s.seg[0] = 3.0 * w; s.seg[1] = w;
        s.seg[2] = w; s.seg[3] = w; s.seg[4] = w; s.seg[5] = w;
        s.name = "dashdotdot"; break;
    case kPsNull:
        s.nullPen = true; s.n = 0; s.name = "null"; break;
    case kPsInsideFrame:
        s.solid = true; s.insideFrame = true; s.n = 1; s.seg[0] = 1.0;
        s.name = "insideframe_solid"; break;
    default:
        s.solid = true; s.fallback = true; s.n = 1; s.seg[0] = 1.0;
        s.name = "fallback_solid"; break;
    }
    return s;
}

bool PointInsideEdge(const Core::CcPoint &p, int edge, const Core::CcRect &clip)
{
    if(edge == 0) return p.x >= clip.Left();
    if(edge == 1) return p.x <= clip.Right();
    if(edge == 2) return p.y >= clip.Top();
    return p.y <= clip.Bottom();
}

Core::CcColor LerpColor(const Core::CcColor &a, const Core::CcColor &b, double t)
{
    Core::CcColor c;
    c.r = (unsigned char)(a.r + (b.r - a.r) * t + 0.5);
    c.g = (unsigned char)(a.g + (b.g - a.g) * t + 0.5);
    c.b = (unsigned char)(a.b + (b.b - a.b) * t + 0.5);
    c.a = (unsigned char)(a.a + (b.a - a.a) * t + 0.5);
    return c;
}

GpuHwVertex LerpVertex(const GpuHwVertex &a, const GpuHwVertex &b, double t)
{
    GpuHwVertex v = a;
    v.x = a.x + (b.x - a.x) * t;
    v.y = a.y + (b.y - a.y) * t;
    v.r = (float)(a.r + (b.r - a.r) * t);
    v.g = (float)(a.g + (b.g - a.g) * t);
    v.b = (float)(a.b + (b.b - a.b) * t);
    v.a = (float)(a.a + (b.a - a.a) * t);
    v.r2 = (float)(a.r2 + (b.r2 - a.r2) * t);
    v.g2 = (float)(a.g2 + (b.g2 - a.g2) * t);
    v.b2 = (float)(a.b2 + (b.b2 - a.b2) * t);
    v.a2 = (float)(a.a2 + (b.a2 - a.a2) * t);
    v.p0 = (float)(a.p0 + (b.p0 - a.p0) * t);
    v.p1 = (float)(a.p1 + (b.p1 - a.p1) * t);
    v.p2 = (float)(a.p2 + (b.p2 - a.p2) * t);
    v.p3 = (float)(a.p3 + (b.p3 - a.p3) * t);
    v.u = a.u + (b.u - a.u) * t;
    v.v = a.v + (b.v - a.v) * t;
    return v;
}

double Cross2(const Core::CcPoint &a, const Core::CcPoint &b,
              const Core::CcPoint &c)
{
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}

bool PointInTriangle(const Core::CcPoint &p, const Core::CcPoint &a,
                     const Core::CcPoint &b, const Core::CcPoint &c)
{
    const double d1 = Cross2(a, b, p);
    const double d2 = Cross2(b, c, p);
    const double d3 = Cross2(c, a, p);
    const bool neg = (d1 < 0) || (d2 < 0) || (d3 < 0);
    const bool pos = (d1 > 0) || (d2 > 0) || (d3 > 0);
    return !(neg && pos);
}

} /* anonymous */

const Glyph5x7 *GpuHwGlyph(unsigned int ch) { return GlyphFor(ch); }

GpuHwCanvas::GpuHwCanvas(int policy, int forcedAdapterIndex, int adapterPreference)
    : m_native(policy, forcedAdapterIndex, adapterPreference),
      m_w(1), m_h(1), m_drawCalls(0), m_lastGpuDrawCalls(0),
      m_commandCount(0), m_clipPushes(0), m_clipPops(0),
      m_clipRejects(0), m_clipTrims(0), m_styleCounts(), m_styleFallbacks(0),
      m_opaqueTris(0), m_alphaTris(0), m_degradedRoundedRects(0),
      m_degradedImages(0), m_textRuns(0), m_atlasGlyphs(0),
      m_glyphFallbacks(0), m_fontFlagsIgnored(0), m_shaderGradients(0),
      m_radialShaders(0), m_roundedSdf(0), m_imageQuads(0),
      m_earClipPolygons(0), m_degenerateTriangles(0)
{
    m_native.Initialize();
}

GpuHwCanvas::~GpuHwCanvas() {}

GpuHwVertex GpuHwCanvas::MakeVertex(double x, double y,
                                    const Core::CcColor &c) const
{
    GpuHwVertex v;
    v.x = x; v.y = y;
    v.r = (float)c.r / 255.0f;
    v.g = (float)c.g / 255.0f;
    v.b = (float)c.b / 255.0f;
    v.a = (float)c.a / 255.0f;
    v.mode = kGhwModeSolid;
    return v;
}

GpuHwVertex GpuHwCanvas::MakeEffect(double x, double y,
                                    const Core::CcColor &c0,
                                    const Core::CcColor &c1,
                                    double p0, double p1, double p2, double p3,
                                    double u, double v, int mode,
                                    int texture) const
{
    GpuHwVertex q = MakeVertex(x, y, c0);
    q.r2 = (float)c1.r / 255.0f;
    q.g2 = (float)c1.g / 255.0f;
    q.b2 = (float)c1.b / 255.0f;
    q.a2 = (float)c1.a / 255.0f;
    q.p0 = (float)p0; q.p1 = (float)p1; q.p2 = (float)p2; q.p3 = (float)p3;
    q.u = u; q.v = v;
    q.mode = mode;
    q.texture = texture;
    return q;
}

Core::CcRect GpuHwCanvas::EffectiveClip() const
{
    double l = 0.0, t = 0.0;
    double r = (double)m_w, b = (double)m_h;
    for(std::size_t i = 0; i < m_clips.size(); ++i)
    {
        const Core::CcRect c = m_clips[i].Normalized();
        l = std::max(l, c.Left());
        t = std::max(t, c.Top());
        r = std::min(r, c.Right());
        b = std::min(b, c.Bottom());
        if(r < l || b < t) return Core::CcRect(0.0, 0.0, 0.0, 0.0);
    }
    if(r < l || b < t) return Core::CcRect(0.0, 0.0, 0.0, 0.0);
    return Core::CcRect(l, t, r - l, b - t);
}

void GpuHwCanvas::ClipPolygonAgainstRect(const std::vector<GpuHwVertex> &in,
                                         const Core::CcRect &clip,
                                         std::vector<GpuHwVertex> *out)
{
    if(!out) return;
    out->clear();
    if(in.size() < 3) return;
    std::vector<GpuHwVertex> poly = in;
    bool fullyInside = true;
    for(std::size_t i = 0; i < poly.size(); ++i)
    {
        for(int e = 0; e < 4; ++e)
            if(!PointInsideEdge(Core::CcPoint(poly[i].x, poly[i].y), e, clip))
                fullyInside = false;
    }

    std::vector<GpuHwVertex> tmp;
    for(int edge = 0; edge < 4 && !poly.empty(); ++edge)
    {
        tmp.clear();
        for(std::size_t i = 0; i < poly.size(); ++i)
        {
            const GpuHwVertex &cur = poly[i];
            const GpuHwVertex &nxt = poly[(i + 1) % poly.size()];
            const bool ic = PointInsideEdge(Core::CcPoint(cur.x, cur.y), edge, clip);
            const bool in = PointInsideEdge(Core::CcPoint(nxt.x, nxt.y), edge, clip);
            if(ic) tmp.push_back(cur);
            if(ic != in)
            {
                double t = 0.0;
                if(edge == 0) t = (clip.Left()   - cur.x) / (nxt.x - cur.x);
                else if(edge == 1) t = (clip.Right()  - cur.x) / (nxt.x - cur.x);
                else if(edge == 2) t = (clip.Top()    - cur.y) / (nxt.y - cur.y);
                else t = (clip.Bottom() - cur.y) / (nxt.y - cur.y);
                if(std::fabs(t) <= 1.0 + 1e-9)
                {
                    const double tc = t < 0.0 ? 0.0 : (t > 1.0 ? 1.0 : t);
                    tmp.push_back(LerpVertex(cur, nxt, tc));
                }
            }
        }
        poly = tmp;
    }
    if(poly.size() < 3)
    {
        ++m_clipRejects;
        return;
    }
    if(!fullyInside) ++m_clipTrims;
    *out = poly;
}

void GpuHwCanvas::EmitPolygon(const std::vector<GpuHwVertex> &v)
{
    const Core::CcRect clip = EffectiveClip();
    if(clip.w <= 0.0 || clip.h <= 0.0)
    {
        ++m_clipRejects;
        return;
    }
    std::vector<GpuHwVertex> poly;
    ClipPolygonAgainstRect(v, clip, &poly);
    if(poly.size() < 3) return;

    const unsigned long long key = GpuHwBucketKey(poly[0].mode, poly[0].texture);
    GpuHwBucket &bucket = m_buckets[key];
    const unsigned int base = (unsigned int)bucket.vertices.size();
    bucket.vertices.push_back(poly[0]);
    for(std::size_t i = 1; i + 1 < poly.size(); ++i)
    {
        bucket.vertices.push_back(poly[i]);
        bucket.vertices.push_back(poly[i + 1]);
        bucket.indices.push_back(base);
        bucket.indices.push_back(base + (unsigned int)i);
        bucket.indices.push_back(base + (unsigned int)i + 1);
        const float a = std::min(poly[0].a, std::min(poly[i].a, poly[i + 1].a));
        if(a >= 0.999f) ++m_opaqueTris;
        else ++m_alphaTris;
    }
}

void GpuHwCanvas::Tri(const Core::CcPoint &a, const Core::CcPoint &b,
                      const Core::CcPoint &c, const Core::CcColor &ca,
                      const Core::CcColor &cb, const Core::CcColor &cc)
{
    std::vector<GpuHwVertex> v;
    v.push_back(MakeVertex(a.x, a.y, ca));
    v.push_back(MakeVertex(b.x, b.y, cb));
    v.push_back(MakeVertex(c.x, c.y, cc));
    EmitPolygon(v);
}

void GpuHwCanvas::Quad(const Core::CcPoint &a, const Core::CcPoint &b,
                       const Core::CcPoint &c, const Core::CcPoint &d,
                       const Core::CcColor &color)
{
    std::vector<GpuHwVertex> v;
    v.push_back(MakeVertex(a.x, a.y, color));
    v.push_back(MakeVertex(b.x, b.y, color));
    v.push_back(MakeVertex(c.x, c.y, color));
    v.push_back(MakeVertex(d.x, d.y, color));
    EmitPolygon(v);
}

void GpuHwCanvas::ThickLine(const Core::CcPoint &a, const Core::CcPoint &b,
                            const Core::CcColor &color, int width)
{
    const double dx = b.x - a.x, dy = b.y - a.y;
    const double len = std::sqrt(dx * dx + dy * dy);
    if(len < 1e-9)
    {
        const double r = (double)(width > 1 ? width : 1) * 0.5;
        Quad(Core::CcPoint(a.x - r, a.y - r), Core::CcPoint(a.x + r, a.y - r),
             Core::CcPoint(a.x + r, a.y + r), Core::CcPoint(a.x - r, a.y + r),
             color);
        return;
    }
    const double half = (double)(width > 1 ? width : 1) * 0.5;
    const double nx = -dy / len * half, ny = dx / len * half;
    Quad(Core::CcPoint(a.x + nx, a.y + ny), Core::CcPoint(b.x + nx, b.y + ny),
         Core::CcPoint(b.x - nx, b.y - ny), Core::CcPoint(a.x - nx, a.y - ny),
         color);
}

bool GpuHwCanvas::Visible(const Core::CcRect &r) const
{
    const Core::CcRect q = r.Normalized();
    const Core::CcRect c = EffectiveClip();
    if(c.w <= 0.0 || c.h <= 0.0) return false;
    if(q.Right() < c.Left() || q.Left() > c.Right() ||
       q.Bottom() < c.Top() || q.Top() > c.Bottom())
        return false;
    return true;
}

void GpuHwCanvas::Clear(const Core::CcColor &color)
{
    (void)color;
}

void GpuHwCanvas::FillRect(const Core::CcRect &rect, const Core::CcColor &color)
{
    Core::CcRect r = rect.Normalized();
    if(!Visible(r)) return;
    Quad(Core::CcPoint(r.Left(), r.Top()), Core::CcPoint(r.Right(), r.Top()),
         Core::CcPoint(r.Right(), r.Bottom()), Core::CcPoint(r.Left(), r.Bottom()),
         color);
}

void GpuHwCanvas::RectEdge(const Core::CcRect &rect, const Core::CcColor &color,
                           int width, int style)
{
    Core::CcRect r = rect.Normalized();
    if(!Visible(r)) return;
    const int w = width > 0 ? width : 1;
    const PenStyleSpec spec = DecodePenStyle(style, w);
    if(spec.nullPen) return;
    if(spec.insideFrame)
    {
        const double inset = (double)w * 0.5;
        if(r.w > inset * 2.0 && r.h > inset * 2.0)
        {
            r.x += inset; r.y += inset;
            r.w -= inset * 2.0; r.h -= inset * 2.0;
        }
    }
    Line(Core::CcPoint(r.Left(),  r.Top()),    Core::CcPoint(r.Right(), r.Top()),    color, w, style);
    Line(Core::CcPoint(r.Right(), r.Top()),    Core::CcPoint(r.Right(), r.Bottom()), color, w, style);
    Line(Core::CcPoint(r.Right(), r.Bottom()), Core::CcPoint(r.Left(),  r.Bottom()), color, w, style);
    Line(Core::CcPoint(r.Left(),  r.Bottom()), Core::CcPoint(r.Left(),  r.Top()),    color, w, style);
}

void GpuHwCanvas::Line(const Core::CcPoint &p0, const Core::CcPoint &p1,
                       const Core::CcColor &color, int width, int style)
{
    const int w = width > 0 ? width : 1;
    const PenStyleSpec spec = DecodePenStyle(style, w);
    if(style >= 0 && style < 16) ++m_styleCounts[style];
    else ++m_styleFallbacks;
    if(spec.fallback) ++m_styleFallbacks;
    if(spec.nullPen) return;
    if(spec.solid || spec.n <= 1)
    {
        ThickLine(p0, p1, color, w);
        return;
    }

    const double dx = p1.x - p0.x, dy = p1.y - p0.y;
    const double len = std::sqrt(dx * dx + dy * dy);
    if(len < 1e-9) return;
    const double ux = dx / len, uy = dy / len;
    double phase = 0.0;
    int runIndex = 0;
    bool drawRun = true;
    while(phase < len && runIndex < 4096)
    {
        const double run = spec.seg[runIndex % spec.n];
        if(run <= 0.0)
        {
            ++runIndex; drawRun = !drawRun; continue;
        }
        const double next = std::min(len, phase + run);
        if(drawRun)
            ThickLine(Core::CcPoint(p0.x + ux * phase, p0.y + uy * phase),
                      Core::CcPoint(p0.x + ux * next, p0.y + uy * next), color, w);
        phase = next;
        ++runIndex;
        drawRun = !drawRun;
    }
}

void GpuHwCanvas::FillEllipse(const Core::CcRect &rect, const Core::CcColor &color)
{
    Core::CcRect r = rect.Normalized();
    if(!Visible(r)) return;
    const double cx = r.x + r.w * 0.5, cy = r.y + r.h * 0.5;
    const double rx = r.w * 0.5, ry = r.h * 0.5;
    Core::CcPoint center(cx, cy), prev(cx + rx, cy);
    for(int i = 1; i <= 32; ++i)
    {
        const double a = 6.28318530717958647692 * (double)i / 32.0;
        Core::CcPoint cur(cx + rx * std::cos(a), cy + ry * std::sin(a));
        Tri(center, prev, cur, color, color, color);
        prev = cur;
    }
}

unsigned GpuHwCanvas::Caps() const { return Core::kCapAll; }
unsigned GpuHwCanvas::EffectCaps() const
{
    return Core::kEffectRadialGradient | Core::kEffectArrow |
           Core::kEffectAlphaBlend;
}

void GpuHwCanvas::Polyline(const Core::CcPoint *pts, int n,
                           const Core::CcColor &color, int width, int style)
{
    if(!pts || n < 2) return;
    for(int i = 1; i < n; ++i) Line(pts[i - 1], pts[i], color, width, style);
}

void GpuHwCanvas::Polygon(const Core::CcPoint *pts, int n,
                          const Core::CcColor &color)
{
    if(!pts || n < 3) return;
    std::vector<Core::CcPoint> p(pts, pts + n);
    if(Cross2(p[0], p[1], p[2]) < 0.0) std::reverse(p.begin(), p.end());

    std::vector<int> idx(n);
    for(int i = 0; i < n; ++i) idx[i] = i;

    /* Indexed ear clipping: concave polygons are emitted through the index
     * buffer instead of the P7.1 fan approximation. */
    int guard = n * n * 4;
    while((int)idx.size() > 3 && guard-- > 0)
    {
        bool clipped = false;
        for(std::size_t k = 0; k < idx.size(); ++k)
        {
            const int ip = idx[(k + idx.size() - 1) % idx.size()];
            const int ic = idx[k];
            const int in = idx[(k + 1) % idx.size()];
            const Core::CcPoint &a = p[ip], &b = p[ic], &c = p[in];
            if(Cross2(a, b, c) <= 1e-9) continue;
            bool contains = false;
            for(std::size_t j = 0; j < idx.size(); ++j)
            {
                if(j == (k + idx.size() - 1) % idx.size() || j == k ||
                   j == (k + 1) % idx.size()) continue;
                if(PointInTriangle(p[idx[j]], a, b, c)) { contains = true; break; }
            }
            if(contains) continue;
            Tri(a, b, c, color, color, color);
            idx.erase(idx.begin() + k);
            clipped = true;
            break;
        }
        if(!clipped) break;
    }
    if(idx.size() == 3)
        Tri(p[idx[0]], p[idx[1]], p[idx[2]], color, color, color);
    else
    {
        for(int i = 1; i + 1 < n; ++i)
            Tri(p[0], p[i], p[i + 1], color, color, color);
        ++m_degenerateTriangles;
    }
    ++m_earClipPolygons;
}

void GpuHwCanvas::RoundedRect(const Core::CcRect &rect, double radius,
                              const Core::CcColor &fill,
                              const Core::CcColor &stroke, int width)
{
    Core::CcRect r = rect.Normalized();
    if(!Visible(r)) return;
    const double rad = radius > 0 ? radius : 0.0;
    const Core::CcColor zero(0, 0, 0, 255);
    std::vector<GpuHwVertex> v;
    v.push_back(MakeEffect(r.Left(), r.Top(), fill, zero,
                           r.Left(), r.Top(), r.Right(), r.Bottom(),
                           0, 0, kGhwModeRounded, 0));
    v.push_back(MakeEffect(r.Right(), r.Top(), fill, zero,
                           r.Left(), r.Top(), r.Right(), r.Bottom(),
                           1, 0, kGhwModeRounded, 0));
    v.push_back(MakeEffect(r.Right(), r.Bottom(), fill, zero,
                           r.Left(), r.Top(), r.Right(), r.Bottom(),
                           1, 1, kGhwModeRounded, 0));
    v.push_back(MakeEffect(r.Left(), r.Bottom(), fill, zero,
                           r.Left(), r.Top(), r.Right(), r.Bottom(),
                           0, 1, kGhwModeRounded, 0));
    v[0].r2 = (float)rad;
    v[1].r2 = v[0].r2; v[2].r2 = v[0].r2; v[3].r2 = v[0].r2;
    EmitPolygon(v);
    ++m_roundedSdf;
    if(stroke.a) RectEdge(r, stroke, width, 0);
}

void GpuHwCanvas::GradientRect(const Core::CcRect &rect,
                               const Core::CcColor &c0,
                               const Core::CcColor &c1, int dir)
{
    Core::CcRect r = rect.Normalized();
    if(!Visible(r)) return;
    const double x0 = r.Left(), y0 = r.Top(), x1 = r.Right(), y1 = r.Bottom();
    const double w = x1 - x0, h = y1 - y0;
    double u0 = 0, u1 = 0, u2 = 0, u3 = 0;
    if(dir == 1)
    {
        u0 = 0; u1 = 0; u2 = 1; u3 = 1;
    }
    else
    {
        u0 = 0; u1 = 1; u2 = 1; u3 = 0;
    }
    (void)w; (void)h;
    std::vector<GpuHwVertex> v;
    v.push_back(MakeEffect(x0, y0, c0, c1, 0, 0, 0, 0, u0, 0,
                           kGhwModeGradient, 0));
    v.push_back(MakeEffect(x1, y0, c0, c1, 0, 0, 0, 0, u1, 0,
                           kGhwModeGradient, 0));
    v.push_back(MakeEffect(x1, y1, c0, c1, 0, 0, 0, 0, u2, 0,
                           kGhwModeGradient, 0));
    v.push_back(MakeEffect(x0, y1, c0, c1, 0, 0, 0, 0, u3, 0,
                           kGhwModeGradient, 0));
    EmitPolygon(v);
    ++m_shaderGradients;
}

void GpuHwCanvas::Text(const Core::CcPoint &pos, const char32_t *text, int len,
                       int fontId, int flags, const Core::CcColor &color)
{
    if(!text || len <= 0) return;
    ++m_textRuns;
    if(fontId || flags) ++m_fontFlagsIgnored;
    const double cell = 1.0;
    double pen = pos.x;
    const int atlasTexture = m_native.AtlasTextureId();
    for(int i = 0; i < len; ++i)
    {
        const unsigned int code = (unsigned int)text[i];
        const Glyph5x7 *g = GlyphFor(code);
        if(!g)
        {
            ++m_glyphFallbacks;
            pen += 6.0 * cell;
            continue;
        }
        const unsigned int cellCode = code <= 0x7E ? code : (unsigned int)'?';
        const int idx = (int)(cellCode - 0x20);
        const int cx = (idx % 16) * 8, cy = (idx / 16) * 8;
        const double u0 = (double)cx / 128.0, u1 = (double)(cx + 8) / 128.0;
        const double v0 = (double)cy / 64.0,  v1 = (double)(cy + 8) / 64.0;
        const double x = pen, y = pos.y;
        std::vector<GpuHwVertex> q;
        q.push_back(MakeEffect(x, y, color, color, 0, 0, 0, 0, u0, v0,
                               kGhwModeAtlas, atlasTexture));
        q.push_back(MakeEffect(x + 6 * cell, y, color, color, 0, 0, 0, 0,
                               u1, v0, kGhwModeAtlas, atlasTexture));
        q.push_back(MakeEffect(x + 6 * cell, y + 7 * cell, color, color,
                               0, 0, 0, 0, u1, v1, kGhwModeAtlas, atlasTexture));
        q.push_back(MakeEffect(x, y + 7 * cell, color, color, 0, 0, 0, 0,
                               u0, v1, kGhwModeAtlas, atlasTexture));
        EmitPolygon(q);
        ++m_atlasGlyphs;
        pen += 6.0 * cell;
    }
}

void GpuHwCanvas::PushClipRect(const Core::CcRect &rect)
{
    ++m_clipPushes;
    m_clips.push_back(rect);
}

void GpuHwCanvas::PopClip()
{
    if(!m_clips.empty())
    {
        ++m_clipPops;
        m_clips.pop_back();
    }
}

void GpuHwCanvas::Image(const Core::CcPoint &pos, int imageId, double scale)
{
    const int texture = m_native.TextureIdForImage(imageId);
    const double s = 16.0 * (scale > 0 ? scale : 1.0);
    if(texture)
    {
        const Core::CcColor white(255, 255, 255, 255);
        std::vector<GpuHwVertex> q;
        q.push_back(MakeEffect(pos.x, pos.y, white, white, 0, 0, 0, 0,
                               0, 0, kGhwModeImage, texture));
        q.push_back(MakeEffect(pos.x + s, pos.y, white, white, 0, 0, 0, 0,
                               1, 0, kGhwModeImage, texture));
        q.push_back(MakeEffect(pos.x + s, pos.y + s, white, white, 0, 0, 0, 0,
                               1, 1, kGhwModeImage, texture));
        q.push_back(MakeEffect(pos.x, pos.y + s, white, white, 0, 0, 0, 0,
                               0, 1, kGhwModeImage, texture));
        EmitPolygon(q);
        ++m_imageQuads;
        return;
    }
    ++m_degradedImages;
    const Core::CcColor c(160, 160, 160, 255);
    RectEdge(Core::CcRect(pos.x, pos.y, s, s), c, 1, 0);
}

void GpuHwCanvas::RadialGradient(const Core::CcRect &rect,
                                 const Core::CcPoint &center, double radius,
                                 const Core::CcColor &c0,
                                 const Core::CcColor &c1)
{
    Core::CcRect r = rect.Normalized();
    if(!Visible(r)) return;
    const double cx = r.x + r.w * center.x;
    const double cy = r.y + r.h * center.y;
    const double rad = (double)(radius > 0 ? radius : 0.5) *
                       (r.w > r.h ? r.w : r.h);
    std::vector<GpuHwVertex> q;
    q.push_back(MakeEffect(r.Left(), r.Top(), c0, c1, cx, cy, rad, 0,
                           r.Left(), r.Top(), kGhwModeRadial, 0));
    q.push_back(MakeEffect(r.Right(), r.Top(), c0, c1, cx, cy, rad, 0,
                           r.Right(), r.Top(), kGhwModeRadial, 0));
    q.push_back(MakeEffect(r.Right(), r.Bottom(), c0, c1, cx, cy, rad, 0,
                           r.Right(), r.Bottom(), kGhwModeRadial, 0));
    q.push_back(MakeEffect(r.Left(), r.Bottom(), c0, c1, cx, cy, rad, 0,
                           r.Left(), r.Bottom(), kGhwModeRadial, 0));
    EmitPolygon(q);
    ++m_radialShaders;
}

void GpuHwCanvas::Arrow(const Core::CcPoint &from, const Core::CcPoint &to,
                        const Core::CcColor &color, double headLen,
                        double headAngle, int style)
{
    Line(from, to, color, 1, style);
    const double dx = to.x - from.x, dy = to.y - from.y;
    const double len = std::sqrt(dx * dx + dy * dy);
    if(len < 1e-9) return;
    const double ux = dx / len, uy = dy / len;
    const double bx = to.x - ux * headLen, by = to.y - uy * headLen;
    const double w1 = headLen * std::sin(headAngle);
    const double w2 = headLen * std::cos(headAngle);
    Tri(to, Core::CcPoint(bx - uy * w1, by + ux * w1),
        Core::CcPoint(bx + uy * w1, by - ux * w1), color, color, color);
    Tri(Core::CcPoint(bx - uy * w1, by + ux * w1),
        Core::CcPoint(bx + ux * (w2 - w1), by + uy * (w2 - w1)),
        Core::CcPoint(bx + uy * w1, by - ux * w1), color, color, color);
}

bool GpuHwCanvas::BeginFrame(int w, int h)
{
    if(w <= 0 || h <= 0) return false;
    m_w = w; m_h = h;
    m_buckets.clear();
    m_clips.clear();
    m_lastGpuDrawCalls = 0;
    m_clipPushes = 0; m_clipPops = 0;
    m_clipRejects = 0; m_clipTrims = 0;
    std::memset(m_styleCounts, 0, sizeof(m_styleCounts));
    m_styleFallbacks = 0;
    m_opaqueTris = 0; m_alphaTris = 0;
    m_degradedRoundedRects = 0; m_degradedImages = 0; m_textRuns = 0;
    m_atlasGlyphs = 0; m_glyphFallbacks = 0; m_fontFlagsIgnored = 0;
    m_shaderGradients = 0; m_radialShaders = 0; m_roundedSdf = 0;
    m_imageQuads = 0; m_earClipPolygons = 0; m_degenerateTriangles = 0;
    if(!m_native.BeginFrame(w, h)) return false;
    const Core::CcColor white(255, 255, 255, 255);
    m_native.Clear((float)white.r / 255.0f, (float)white.g / 255.0f,
                   (float)white.b / 255.0f, (float)white.a / 255.0f);
    return true;
}

void GpuHwCanvas::EndFrame()
{
    m_native.DrawBuckets(m_buckets);
    m_lastGpuDrawCalls = m_native.DrawCalls();
    m_native.EndFrame();
}

bool GpuHwCanvas::ReadRgba(unsigned char *rgba, int w, int h)
{
    return m_native.ReadFramebuffer(rgba, w, h);
}

bool GpuHwCanvas::AttachPresentTarget(void *hwnd, int w, int h)
{
    return m_native.CreatePresentTarget(hwnd, w, h);
}

void GpuHwCanvas::SetPresentOptions(int syncInterval, int preferFlip)
{
    m_native.SetPresentOptions(syncInterval, preferFlip);
}

bool GpuHwCanvas::PresentAttached() const
{
    return m_native.PresentAttached();
}

bool GpuHwCanvas::Render(const std::vector<Core::DrawCommand> &cmds, int w, int h)
{
    m_commandCount = (int)cmds.size();
    if(!BeginFrame(w, h)) return false;
    for(std::size_t i = 0; i < cmds.size(); ++i)
    {
        if(cmds[i].type == Core::kDrawClear)
        {
            const Core::CcColor &c = cmds[i].color;
            m_native.Clear((float)c.r / 255.0f, (float)c.g / 255.0f,
                           (float)c.b / 255.0f, (float)c.a / 255.0f);
            break;
        }
    }
    for(std::size_t i = 0; i < cmds.size(); ++i)
    {
        const Core::DrawCommand &c = cmds[i];
        switch(c.type)
        {
        case Core::kDrawClear: break;
        case Core::kDrawFillRect: FillRect(c.rect, c.color); break;
        case Core::kDrawRectEdge: RectEdge(c.rect, c.color, c.width, c.style); break;
        case Core::kDrawLine:
            Line(Core::CcPoint(c.rect.x, c.rect.y), c.p1, c.color, c.width, c.style);
            break;
        case Core::kDrawFillEllipse: FillEllipse(c.rect, c.color); break;
        case Core::kDrawPolyline:
            Polyline(c.points.empty() ? 0 : &c.points[0], (int)c.points.size(),
                     c.color, c.width, c.style);
            break;
        case Core::kDrawPolygon:
            Polygon(c.points.empty() ? 0 : &c.points[0], (int)c.points.size(),
                    c.color);
            break;
        case Core::kDrawRoundedRect:
            RoundedRect(c.rect, c.radius, c.color, c.color2, c.width);
            break;
        case Core::kDrawGradientRect:
            GradientRect(c.rect, c.color, c.color2, c.dir);
            break;
        case Core::kDrawText:
            Text(c.pos, c.text.c_str(), (int)c.text.size(), c.fontId,
                 c.flags, c.color);
            break;
        case Core::kDrawPushClipRect: PushClipRect(c.rect); break;
        case Core::kDrawPopClip: PopClip(); break;
        case Core::kDrawImage: Image(c.pos, c.imageId, c.scale); break;
        case Core::kDrawRadialGradient:
            RadialGradient(c.rect, c.radialCenter, c.radialRadius,
                           c.color, c.color2);
            break;
        case Core::kDrawArrow:
            Arrow(c.arrowFrom, c.arrowTo, c.color, c.arrowHeadLen,
                  c.arrowAngle, c.style);
            break;
        default: break;
        }
    }
    EndFrame();
    ++m_drawCalls;
    return true;
}

bool GpuHwCanvas::RenderImageFrame(const unsigned char *rgba, int w, int h,
                                   int imageId)
{
    const int texture = SetImageSlot(imageId, rgba, w, h);
    if(!texture || !BeginFrame(w, h)) return false;
    const int mapped = m_native.TextureIdForImage(imageId);
    if(!mapped) return false;
    const Core::CcColor white(255, 255, 255, 255);
    std::vector<GpuHwVertex> q;
    q.push_back(MakeEffect(0, 0, white, white, 0, 0, 0, 0,
                           0, 0, kGhwModeImage, mapped));
    q.push_back(MakeEffect((double)w, 0, white, white, 0, 0, 0, 0,
                           1, 0, kGhwModeImage, mapped));
    q.push_back(MakeEffect((double)w, (double)h, white, white, 0, 0, 0, 0,
                           1, 1, kGhwModeImage, mapped));
    q.push_back(MakeEffect(0, (double)h, white, white, 0, 0, 0, 0,
                           0, 1, kGhwModeImage, mapped));
    EmitPolygon(q);
    EndFrame();
    ++m_drawCalls;
    return true;
}

int GpuHwCanvas::SetImageSlot(int imageId, const void *rgba, int w, int h)
{
    return m_native.SetImageSlot(imageId, rgba, w, h);
}

bool GpuHwCanvas::HasImageSlot(int imageId) const
{
    return m_native.HasImageSlot(imageId);
}

bool GpuHwCanvas::HardwareAccelerated() const { return m_native.IsHardware(); }
const char *GpuHwCanvas::AdapterName() const { return m_native.Identity(); }
const char *GpuHwCanvas::DriverName() const { return m_native.DriverName(); }
const char *GpuHwCanvas::Identity() const { return m_native.Identity(); }
const char *GpuHwCanvas::FallbackReason() const { return m_native.FallbackReason(); }
int GpuHwCanvas::DrawCalls() const { return m_drawCalls; }
int GpuHwCanvas::LastGpuDrawCalls() const { return m_lastGpuDrawCalls; }
int GpuHwCanvas::TriangleCount() const { return m_native.IndexCount() / 3; }
int GpuHwCanvas::CommandCount() const { return m_commandCount; }
int GpuHwCanvas::HardwareAdapterCount() const
{
    return m_native.HardwareAdapterCount();
}
int GpuHwCanvas::VertexCount() const { return m_native.IndexCount(); }
int GpuHwCanvas::IndexCount() const { return m_native.IndexCount(); }
int GpuHwCanvas::BucketCount() const { return (int)m_buckets.size(); }
int GpuHwCanvas::SelectedAdapterIndex() const
{
    return m_native.SelectedAdapterIndex();
}
int GpuHwCanvas::SelectedAdapterPreference() const
{
    return m_native.SelectedAdapterPreference();
}
int GpuHwCanvas::TimestampSupported() const
{
    return m_native.TimestampSupported();
}
double GpuHwCanvas::LastGpuMs() const { return m_native.LastGpuMs(); }

int GpuHwCanvas::ClipPushCount() const { return m_clipPushes; }
int GpuHwCanvas::ClipPopCount() const { return m_clipPops; }
int GpuHwCanvas::ClipRejectCount() const { return m_clipRejects; }
int GpuHwCanvas::ClipTrimCount() const { return m_clipTrims; }
int GpuHwCanvas::StyleCount(int style) const
{
    if(style < 0 || style >= 16) return 0;
    return m_styleCounts[style];
}
int GpuHwCanvas::StyleFallbackCount() const { return m_styleFallbacks; }
int GpuHwCanvas::OpaqueTriangleCount() const { return m_opaqueTris; }
int GpuHwCanvas::AlphaTriangleCount() const { return m_alphaTris; }
int GpuHwCanvas::DegradedRoundedRectCount() const { return m_degradedRoundedRects; }
int GpuHwCanvas::DegradedImageCount() const { return m_degradedImages; }
int GpuHwCanvas::TextRunCount() const { return m_textRuns; }
int GpuHwCanvas::AtlasGlyphCount() const { return m_atlasGlyphs; }
int GpuHwCanvas::GlyphFallbackCount() const { return m_glyphFallbacks; }
int GpuHwCanvas::FontFlagsIgnoredCount() const { return m_fontFlagsIgnored; }
int GpuHwCanvas::ShaderGradientCount() const { return m_shaderGradients; }
int GpuHwCanvas::RadialShaderCount() const { return m_radialShaders; }
int GpuHwCanvas::RoundedSdfCount() const { return m_roundedSdf; }
int GpuHwCanvas::ImageQuadCount() const { return m_imageQuads; }
int GpuHwCanvas::EarClipPolygonCount() const { return m_earClipPolygons; }
int GpuHwCanvas::DegenerateTriangleCount() const { return m_degenerateTriangles; }
int GpuHwCanvas::TextureEvictionCount() const
{
    return m_native.TextureEvictionCount();
}

void GpuHwCanvas::QueryLedger(char *buf, int cap) const
{
    if(!buf || cap <= 0) return;
    std::snprintf(buf, (std::size_t)cap,
        "clip_push=%d clip_pop=%d clip_reject=%d clip_trim=%d "
        "style_solid=%d style_dash=%d style_dot=%d style_dashdot=%d "
        "style_dashdotdot=%d style_null=%d style_insideframe=%d "
        "style_fallback=%d blend=src_alpha_inv_src_alpha "
        "opaque_tris=%d alpha_tris=%d text_runs=%d "
        "atlas_glyphs=%d glyph_fallback=%d font_flags_ignored=%d "
        "shader_gradient=%d radial_shader=%d rounded_sdf=%d image_quads=%d "
        "ear_clip_polygons=%d degenerate_tris=%d "
        "degraded_rounded_rect=%d degraded_image=%d",
        m_clipPushes, m_clipPops, m_clipRejects, m_clipTrims,
        StyleCount(kPsSolid), StyleCount(kPsDash), StyleCount(kPsDot),
        StyleCount(kPsDashDot), StyleCount(kPsDashDotDot),
        StyleCount(kPsNull), StyleCount(kPsInsideFrame), m_styleFallbacks,
        m_opaqueTris, m_alphaTris, m_textRuns,
        m_atlasGlyphs, m_glyphFallbacks, m_fontFlagsIgnored,
        m_shaderGradients, m_radialShaders, m_roundedSdf, m_imageQuads,
        m_earClipPolygons, m_degenerateTriangles,
        m_degradedRoundedRects, m_degradedImages);
}

void GpuHwCanvas::QueryStats(char *buf, int cap) const
{
    if(!buf || cap <= 0) return;
    char n[512], l[1024];
    m_native.QueryStats(n, (int)sizeof(n));
    QueryLedger(l, (int)sizeof(l));
    std::snprintf(buf, (std::size_t)cap, "%s %s", n, l);
}

}} /* namespace NsCChart::GpuHw */
