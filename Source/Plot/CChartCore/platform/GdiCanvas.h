#ifndef CCHART_CORE_GDICANVAS_H
#define CCHART_CORE_GDICANVAS_H

/* P2 GDI execution backend for CChartCore display lists (P5b: + extended
 * primitives).  Lives in the platform layer (not in cchartcore.lib, not in any
 * shipped DLL).  Uses the same native GDI call sequence as the shipped
 * RenderActions raster primitives so replay is bit-exact against the legacy
 * path for the frozen P2 five.  P5b appends the new primitives; the P2 GDI
 * call sequence is unchanged (only an in-memory trace counter was added,
 * which has no effect on pixels). */
#include "CChartCore/DrawCommand.h"
#include "CanvasTrace.h"
#include <windows.h>

namespace NsCChart { namespace Core {

class GdiCanvas : public ICanvas
{
public:
    explicit GdiCanvas(HDC hdc) : m_hdc(hdc), m_width(0), m_height(0) {}
    void SetSurface(int w, int h) { m_width = w; m_height = h; }

    /* P2 - frozen, byte-identical to baseline. */
    void Clear(const CcColor &color) override;
    void FillRect(const CcRect &rect, const CcColor &color) override;
    void RectEdge(const CcRect &rect, const CcColor &color,
                  int width, int style) override;
    void Line(const CcPoint &p0, const CcPoint &p1,
              const CcColor &color, int width, int style) override;
    void FillEllipse(const CcRect &rect, const CcColor &color) override;

    /* P5b - appended extended primitives. */
    unsigned Caps() const override;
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
    unsigned EffectCaps() const override;
    void RadialGradient(const CcRect &rect, const CcPoint &center,
                        double radius, const CcColor &c0,
                        const CcColor &c1) override;
    void Arrow(const CcPoint &from, const CcPoint &to,
               const CcColor &color, double headLen, double headAngle,
               int style) override;

    const CanvasTrace &Trace() const { return m_trace; }
    /* Platform subclasses may record a semantic command after drawing it.
       This is memory-only and does not alter any frozen pixel path. */
    void NoteCommand(int type) { m_trace.Note(type); }

private:
    static COLORREF ToColor(const CcColor &c)
    {
        return RGB(c.r, c.g, c.b);
    }
    HDC m_hdc;
    int m_width, m_height;
    CanvasTrace m_trace;
};

}} /* namespace NsCChart::Core */

#endif /* CCHART_CORE_GDICANVAS_H */
