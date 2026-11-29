#ifndef CCHART_CORE_DRAWCOMMAND_H
#define CCHART_CORE_DRAWCOMMAND_H

/* Platform-neutral display-list primitives for CChartCore (P2 + P5a).
 *
 * The Core decides WHAT to draw (layout + these commands); a platform canvas
 * decides HOW (HDC GDI, wxDC, Cairo, future Skia/Metal...).  Only POD payloads
 * cross the ICanvas boundary: no HDC/HWND/COLORREF/RECT/POINT, no Windows
 * headers, and no STL containers passed by value through a virtual method.
 *
 * P2 scope is the GDI-raster subset that the shipped RenderActions implements
 * with native GDI calls (FillRct / DrawRectEdge).  GDI+ antialiased paths
 * (gradients, rounded rects, arrows, text metrics) stay in the platform layer
 * and are out of this bit-exact gate.
 *
 * P5a (append-only) extends the vocabulary to the primitives a real chart
 * needs: polyline, polygon, rounded rect, gradient, text, clip and image.
 * Enum values 0..4 and the original DrawCommand field order are FROZEN so the
 * P2 pixel baselines (4A5AB308 / 5566E599) and all P0-P4 gates stay valid.
 * New variable-length payloads live inside DrawCommand (Core-internal storage
 * only); ICanvas still receives raw pointers and POD scalars.
 */
#include "CoreTypes.h"
#include "EffectCore.h"
#include <vector>

namespace NsCChart { namespace Core {

enum DrawCommandType
{
    /* P2 - frozen values, do not renumber */
    kDrawClear       = 0, /* solid background fill, whole surface          */
    kDrawFillRect    = 1, /* solid rect (FillRct: CreateSolidBrush+FillRect)*/
    kDrawRectEdge    = 2, /* rect outline (DrawRectEdge: CreatePen+Rectangle)*/
    kDrawLine        = 3, /* solid line (CreatePen+MoveToEx+LineTo)        */
    kDrawFillEllipse = 4, /* filled ellipse (GDI Ellipse, solid brush)     */

    /* P5a - append-only */
    kDrawPolyline     = 5,  /* open polyline (curves, grid)                 */
    kDrawPolygon      = 6,  /* filled polygon (areas, markers)              */
    kDrawRoundedRect  = 7,  /* rounded rectangle (UI, callouts)             */
    kDrawGradientRect = 8,  /* linear gradient rectangle                    */
    kDrawText         = 9,  /* UTF-32 text run                              */
    kDrawPushClipRect = 10, /* push clip rectangle                          */
    kDrawPopClip      = 11, /* pop clip rectangle                           */
    kDrawImage        = 12, /* bitmap at pos with uniform scale             */

    /* P5c - append-only, never renumber the frozen P2/P5a values above */
    kDrawRadialGradient = 13, /* radial gradient rectangle                 */
    kDrawArrow          = 14  /* arrow from -> to with configurable head    */
};

/* Capability bits reported by a canvas.  Default ICanvas::Caps() is 0
 * meaning "P2 basic primitives only"; backends opt in explicitly so a
 * missing implementation is a reported condition, not a silent assumption. */
enum CanvasCapBits
{
    kCapBasic       = 0x0001,
    kCapPolyline    = 0x0002,
    kCapPolygon     = 0x0004,
    kCapRoundedRect = 0x0008,
    kCapGradient    = 0x0010,
    kCapText        = 0x0020,
    kCapClip        = 0x0040,
    kCapImage       = 0x0080,
    /* P5c bits are deliberately OUTSIDE kCapAll so P5a/P5b capability
     * assertions stay frozen.  Use ICanvas::EffectCaps() for these. */
    kCapRadialGradient = 0x0100,
    kCapArrow          = 0x0200,
    kCapAll         = 0x00FF
};

struct DrawCommand
{
    /* --- P2 frozen fields: order and meaning must not change --- */
    int       type;        /* one of DrawCommandType */
    CcRect    rect;        /* geometry for rect/ellipse; (x,y)=line p0     */
    CcPoint   p1;          /* line end point (kDrawLine)                   */
    CcColor   color;       /* fill or stroke color                         */
    int       width;       /* line width (>=1)                             */
    int       style;       /* pen style mirror of PS_* (0=solid,1=dash...) */

    /* --- P5a appended payloads (Core-internal, never across ICanvas) --- */
    std::vector<CcPoint> points;   /* polyline / polygon vertex list        */
    CcColor color2;                /* gradient end color                    */
    int     dir;                   /* gradient direction (0=H, 1=V)         */
    double  radius;                /* rounded-rect corner radius            */
    CcPoint pos;                   /* text / image origin                   */
    CcString text;                 /* UTF-32 text run                       */
    int     fontId;                /* platform-neutral font slot id         */
    int     flags;                 /* text/image flags (alignment, etc.)    */
    int     imageId;               /* platform-neutral image slot id        */
    double  scale;                 /* uniform image scale                   */

    /* --- P5c appended payloads (append-only, after all P5a fields) --- */
    CcPoint radialCenter;          /* normalised 0..1 inside rect            */
    double  radialRadius;          /* normalised to max(w,h)                 */
    CcPoint arrowFrom, arrowTo;    /* arrow geometry                         */
    double  arrowHeadLen;          /* wing length                            */
    double  arrowAngle;            /* wing half-angle (radians)              */

    DrawCommand()
        : type(kDrawFillRect), p1(0, 0), color(0, 0, 0, 255), width(1), style(0),
          color2(0, 0, 0, 255), dir(0), radius(0), pos(0, 0),
          fontId(0), flags(0), imageId(0), scale(1.0),
          radialCenter(0.5, 0.5), radialRadius(0.5),
          arrowFrom(0, 0), arrowTo(0, 0), arrowHeadLen(8.0), arrowAngle(0.5) {}
};

/* Abstract sink implemented by each platform canvas. */
class ICanvas
{
public:
    virtual ~ICanvas() {}

    /* P2 - pure virtual, every backend must implement. */
    virtual void Clear(const CcColor &color) = 0;
    virtual void FillRect(const CcRect &rect, const CcColor &color) = 0;
    virtual void RectEdge(const CcRect &rect, const CcColor &color,
                          int width, int style) = 0;
    virtual void Line(const CcPoint &p0, const CcPoint &p1,
                      const CcColor &color, int width, int style) = 0;
    virtual void FillEllipse(const CcRect &rect, const CcColor &color) = 0;

    /* P5a - default no-op so existing P2 backends keep compiling unchanged.
     * Backends override what they support and report it through Caps(). */
    virtual unsigned Caps() const { return kCapBasic; }

    virtual void Polyline(const CcPoint *pts, int n, const CcColor &color,
                          int width, int style)
    { (void)pts; (void)n; (void)color; (void)width; (void)style; }

    virtual void Polygon(const CcPoint *pts, int n, const CcColor &color)
    { (void)pts; (void)n; (void)color; }

    virtual void RoundedRect(const CcRect &rect, double radius,
                             const CcColor &fill, const CcColor &stroke, int width)
    { (void)rect; (void)radius; (void)fill; (void)stroke; (void)width; }

    virtual void GradientRect(const CcRect &rect, const CcColor &c0,
                              const CcColor &c1, int dir)
    { (void)rect; (void)c0; (void)c1; (void)dir; }

    virtual void Text(const CcPoint &pos, const char32_t *text, int len,
                      int fontId, int flags, const CcColor &color)
    { (void)pos; (void)text; (void)len; (void)fontId; (void)flags; (void)color; }

    virtual void PushClipRect(const CcRect &rect) { (void)rect; }
    virtual void PopClip() {}

    virtual void Image(const CcPoint &pos, int imageId, double scale)
    { (void)pos; (void)imageId; (void)scale; }

    /* P5c - default no-op so P2/P5a/P5b backends keep compiling unchanged.
     * EffectCaps() uses CcEffectCapBits and is independent of Caps()/kCapAll. */
    virtual unsigned EffectCaps() const { return 0; }

    virtual void RadialGradient(const CcRect &rect, const CcPoint &center,
                                double radius, const CcColor &c0,
                                const CcColor &c1)
    { (void)rect; (void)center; (void)radius; (void)c0; (void)c1; }

    virtual void Arrow(const CcPoint &from, const CcPoint &to,
                       const CcColor &color, double headLen, double headAngle,
                       int style)
    { (void)from; (void)to; (void)color; (void)headLen; (void)headAngle;
      (void)style; }
};

/* Core-side recorder: turns ICanvas calls into a replayable command list. */
class RecordingCanvas : public ICanvas
{
public:
    /* P2 - frozen recorders. */
    void Clear(const CcColor &color) override;
    void FillRect(const CcRect &rect, const CcColor &color) override;
    void RectEdge(const CcRect &rect, const CcColor &color,
                  int width, int style) override;
    void Line(const CcPoint &p0, const CcPoint &p1,
              const CcColor &color, int width, int style) override;
    void FillEllipse(const CcRect &rect, const CcColor &color) override;

    /* P5a - record extended primitives. */
    unsigned Caps() const override { return kCapAll; }
    void Polyline(const CcPoint *pts, int n, const CcColor &color,
                  int width, int style) override;
    void Polygon(const CcPoint *pts, int n, const CcColor &color) override;
    void RoundedRect(const CcRect &rect, double radius,
                     const CcColor &fill, const CcColor &stroke, int width) override;
    void GradientRect(const CcRect &rect, const CcColor &c0,
                      const CcColor &c1, int dir) override;
    void Text(const CcPoint &pos, const char32_t *text, int len,
              int fontId, int flags, const CcColor &color) override;
    void PushClipRect(const CcRect &rect) override;
    void PopClip() override;
    void Image(const CcPoint &pos, int imageId, double scale) override;

    /* P5c */
    unsigned EffectCaps() const override { return kEffectAll; }
    void RadialGradient(const CcRect &rect, const CcPoint &center,
                        double radius, const CcColor &c0,
                        const CcColor &c1) override;
    void Arrow(const CcPoint &from, const CcPoint &to,
               const CcColor &color, double headLen, double headAngle,
               int style) override;

    const std::vector<DrawCommand> &Commands() const { return m_cmds; }
    void Reset() { m_cmds.clear(); }
    int Count() const { return static_cast<int>(m_cmds.size()); }

    /* Replay a recorded stream into any concrete canvas. */
    static void Replay(const std::vector<DrawCommand> &cmds, ICanvas &sink);
    /* Replay into another recorder (used by P5a double-record parity test). */
    static void Replay(const std::vector<DrawCommand> &cmds, RecordingCanvas &sink);

private:
    std::vector<DrawCommand> m_cmds;
};

}} /* namespace NsCChart::Core */

#endif /* CCHART_CORE_DRAWCOMMAND_H */
