#include "GdiCanvas.h"

#include <vector>
#include <string>
#include <cmath>

namespace NsCChart { namespace Core {

void GdiCanvas::Clear(const CcColor &color)
{
    if(!m_hdc || m_width <= 0 || m_height <= 0) return;
    RECT r;
    r.left = 0; r.top = 0; r.right = m_width; r.bottom = m_height;
    HBRUSH brush = CreateSolidBrush(ToColor(color));
    ::FillRect(m_hdc, &r, brush);
    DeleteObject(brush);
    m_trace.Note(kDrawClear);
}

/* Mirrors shipped FillRct(): CreateSolidBrush + FillRect. */
void GdiCanvas::FillRect(const CcRect &rect, const CcColor &color)
{
    if(!m_hdc) return;
    RECT r;
    r.left   = static_cast<LONG>(rect.x);
    r.top    = static_cast<LONG>(rect.y);
    r.right  = static_cast<LONG>(rect.x + rect.w);
    r.bottom = static_cast<LONG>(rect.y + rect.h);
    HBRUSH brush = CreateSolidBrush(ToColor(color));
    ::FillRect(m_hdc, &r, brush);
    DeleteObject(brush);
    m_trace.Note(kDrawFillRect);
}

/* Mirrors shipped DrawRectEdge(): CreatePen + NULL_BRUSH + Rectangle. */
void GdiCanvas::RectEdge(const CcRect &rect, const CcColor &color,
                         int width, int style)
{
    if(!m_hdc) return;
    RECT r;
    r.left   = static_cast<LONG>(rect.x);
    r.top    = static_cast<LONG>(rect.y);
    r.right  = static_cast<LONG>(rect.x + rect.w);
    r.bottom = static_cast<LONG>(rect.y + rect.h);
    HPEN pen = CreatePen(style < 0 ? PS_SOLID : style,
                         width < 1 ? 1 : width, ToColor(color));
    HBRUSH oldBrush = (HBRUSH)SelectObject(m_hdc, GetStockObject(NULL_BRUSH));
    HPEN oldPen = (HPEN)SelectObject(m_hdc, pen);
    Rectangle(m_hdc, r.left, r.top, r.right, r.bottom);
    SelectObject(m_hdc, oldPen);
    SelectObject(m_hdc, oldBrush);
    DeleteObject(pen);
    m_trace.Note(kDrawRectEdge);
}

/* Pure GDI solid line: CreatePen + MoveToEx + LineTo. */
void GdiCanvas::Line(const CcPoint &p0, const CcPoint &p1,
                     const CcColor &color, int width, int style)
{
    if(!m_hdc) return;
    HPEN pen = CreatePen(style < 0 ? PS_SOLID : style,
                         width < 1 ? 1 : width, ToColor(color));
    HPEN oldPen = (HPEN)SelectObject(m_hdc, pen);
    MoveToEx(m_hdc, static_cast<int>(p0.x), static_cast<int>(p0.y), NULL);
    LineTo(m_hdc, static_cast<int>(p1.x), static_cast<int>(p1.y));
    SelectObject(m_hdc, oldPen);
    DeleteObject(pen);
    m_trace.Note(kDrawLine);
}

/* Pure GDI filled ellipse (solid brush + Ellipse); legacy baseline uses the
 * identical call sequence in the P2 pixel harness. */
void GdiCanvas::FillEllipse(const CcRect &rect, const CcColor &color)
{
    if(!m_hdc) return;
    HBRUSH brush = CreateSolidBrush(ToColor(color));
    HBRUSH oldBrush = (HBRUSH)SelectObject(m_hdc, brush);
    HPEN oldPen = (HPEN)SelectObject(m_hdc, GetStockObject(NULL_PEN));
    Ellipse(m_hdc,
            static_cast<int>(rect.x),
            static_cast<int>(rect.y),
            static_cast<int>(rect.x + rect.w),
            static_cast<int>(rect.y + rect.h));
    SelectObject(m_hdc, oldPen);
    SelectObject(m_hdc, oldBrush);
    DeleteObject(brush);
    m_trace.Note(kDrawFillEllipse);
}

/* ------------------------------------------------------------------ */
/* P5b - appended extended primitives.  The five frozen P2 functions above
 * keep their GDI call sequence unchanged (a trace counter was added only).
 * These use classic GDI so no GDI+ link is needed; gradient / alpha / exact
 * text metrics are refined in P5c.                                        */
/* ------------------------------------------------------------------ */

unsigned GdiCanvas::Caps() const
{
    /* Everything except true image decode; PNG registry arrives in P5c. */
    return kCapBasic | kCapPolyline | kCapPolygon | kCapRoundedRect |
           kCapGradient | kCapText | kCapClip;
}

void GdiCanvas::Polyline(const CcPoint *pts, int n, const CcColor &color,
                         int width, int style)
{
    if(!m_hdc || !pts || n < 2) return;
    HPEN pen = CreatePen(style < 0 ? PS_SOLID : style,
                         width < 1 ? 1 : width, ToColor(color));
    HPEN oldPen = (HPEN)SelectObject(m_hdc, pen);
    MoveToEx(m_hdc, (int)pts[0].x, (int)pts[0].y, NULL);
    for(int i = 1; i < n; ++i) LineTo(m_hdc, (int)pts[i].x, (int)pts[i].y);
    SelectObject(m_hdc, oldPen);
    DeleteObject(pen);
    m_trace.Note(kDrawPolyline);
}

void GdiCanvas::Polygon(const CcPoint *pts, int n, const CcColor &color)
{
    if(!m_hdc || !pts || n < 3) return;
    std::vector<POINT> pv;
    pv.reserve((std::size_t)n);
    for(int i = 0; i < n; ++i)
    {
        POINT q; q.x = (LONG)pts[i].x; q.y = (LONG)pts[i].y; pv.push_back(q);
    }
    HBRUSH brush = CreateSolidBrush(ToColor(color));
    HBRUSH oldBrush = (HBRUSH)SelectObject(m_hdc, brush);
    HPEN oldPen = (HPEN)SelectObject(m_hdc, GetStockObject(NULL_PEN));
    ::Polygon(m_hdc, &pv[0], n);
    SelectObject(m_hdc, oldPen);
    SelectObject(m_hdc, oldBrush);
    DeleteObject(brush);
    m_trace.Note(kDrawPolygon);
}

void GdiCanvas::RoundedRect(const CcRect &rect, double radius,
                            const CcColor &fill, const CcColor &stroke, int width)
{
    if(!m_hdc) return;
    HBRUSH brush = CreateSolidBrush(ToColor(fill));
    HPEN pen = CreatePen(PS_SOLID, width < 1 ? 1 : width, ToColor(stroke));
    HBRUSH oldBrush = (HBRUSH)SelectObject(m_hdc, brush);
    HPEN oldPen = (HPEN)SelectObject(m_hdc, pen);
    int w = (int)(radius * 2);
    if(w < 1) w = 1;
    int h = (int)(radius * 2);
    if(h < 1) h = 1;
    RoundRect(m_hdc, (int)rect.x, (int)rect.y,
              (int)(rect.x + rect.w), (int)(rect.y + rect.h), w, h);
    SelectObject(m_hdc, oldPen);
    SelectObject(m_hdc, oldBrush);
    DeleteObject(pen);
    DeleteObject(brush);
    m_trace.Note(kDrawRoundedRect);
}

void GdiCanvas::GradientRect(const CcRect &rect, const CcColor &c0,
                             const CcColor &c1, int dir)
{
    /* Deterministic classic-GDI band gradient.  GDI+ true gradient is P5c. */
    if(!m_hdc) return;
    const int steps = 16;
    const int x0 = (int)rect.x, y0 = (int)rect.y;
    const int w = (int)rect.w, h = (int)rect.h;
    for(int i = 0; i < steps; ++i)
    {
        double t = steps > 1 ? (double)i / (steps - 1) : 0.0;
        CcColor c;
        /* lerp form: c0*(1-t) + c1*t */
        c.r = (std::uint8_t)((int)c0.r * (1.0 - t) + (int)c1.r * t);
        c.g = (std::uint8_t)((int)c0.g * (1.0 - t) + (int)c1.g * t);
        c.b = (std::uint8_t)((int)c0.b * (1.0 - t) + (int)c1.b * t);
        RECT band;
        if(dir)
        {
            band.left = x0; band.right = x0 + w;
            band.top = y0 + (int)(h * (double)i / steps);
            band.bottom = y0 + (int)(h * (double)(i + 1) / steps);
        }
        else
        {
            band.top = y0; band.bottom = y0 + h;
            band.left = x0 + (int)(w * (double)i / steps);
            band.right = x0 + (int)(w * (double)(i + 1) / steps);
        }
        HBRUSH brush = CreateSolidBrush(ToColor(c));
        ::FillRect(m_hdc, &band, brush);
        DeleteObject(brush);
    }
    m_trace.Note(kDrawGradientRect);
}

void GdiCanvas::Text(const CcPoint &pos, const char32_t *text, int len,
                     int fontId, int flags, const CcColor &color)
{
    (void)fontId; (void)flags; /* P5c refines font registry + metrics. */
    if(!m_hdc || !text || len <= 0) return;
    /* ASCII-only deterministic path in P5b; full UTF-32->UTF-16 in P5c. */
    std::string narrow;
    for(int i = 0; i < len; ++i)
        narrow.push_back(text[i] < 0x80 ? (char)text[i] : '?');
    HFONT font = CreateFontA(14, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                             DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                             CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY,
                             DEFAULT_PITCH | FF_SWISS, "Arial");
    HFONT oldFont = (HFONT)SelectObject(m_hdc, font);
    SetTextColor(m_hdc, ToColor(color));
    SetBkMode(m_hdc, TRANSPARENT);
    TextOutA(m_hdc, (int)pos.x, (int)pos.y, narrow.c_str(), (int)narrow.size());
    SelectObject(m_hdc, oldFont);
    DeleteObject(font);
    m_trace.Note(kDrawText);
}

void GdiCanvas::PushClipRect(const CcRect &rect)
{
    if(!m_hdc) return;
    SaveDC(m_hdc);
    IntersectClipRect(m_hdc, (int)rect.x, (int)rect.y,
                      (int)(rect.x + rect.w), (int)(rect.y + rect.h));
    m_trace.Note(kDrawPushClipRect);
}

void GdiCanvas::PopClip()
{
    if(!m_hdc) return;
    RestoreDC(m_hdc, -1);
    m_trace.Note(kDrawPopClip);
}

void GdiCanvas::Image(const CcPoint &pos, int imageId, double scale)
{
    /* Deterministic placeholder; real PNG registry arrives in P5c. */
    if(!m_hdc) return;
    double s = scale > 0 ? scale : 1.0;
    int w = (int)(16 * s), h = (int)(12 * s);
    HBRUSH brush = CreateSolidBrush(ToColor(CcColor(
        (std::uint8_t)((imageId * 37) & 0xFF),
        (std::uint8_t)((imageId * 91) & 0xFF),
        (std::uint8_t)((imageId * 151) & 0xFF), 255)));
    RECT r; r.left = (int)pos.x; r.top = (int)pos.y;
    r.right = r.left + w; r.bottom = r.top + h;
    ::FillRect(m_hdc, &r, brush);
    DeleteObject(brush);
    m_trace.Note(kDrawImage);
}

/* ------------------------------------------------------------------ */
/* P5c - effects.  Reported via EffectCaps(); PNG decode is not available
 * in the pure-GDI backend, so kEffectPngImage is deliberately NOT claimed. */
/* ------------------------------------------------------------------ */

unsigned GdiCanvas::EffectCaps() const
{
    return kEffectRadialGradient | kEffectArrow |
           kEffectAlphaBlend | kEffectGlyphMetrics;
}

void GdiCanvas::RadialGradient(const CcRect &rect, const CcPoint &center,
                               double radius, const CcColor &c0,
                               const CcColor &c1)
{
    if(!m_hdc || rect.w <= 0 || rect.h <= 0) return;
    const double cx = rect.x + center.x * rect.w;
    const double cy = rect.y + center.y * rect.h;
    const double rad = radius * (rect.w > rect.h ? rect.w : rect.h);
    const int cells = 16;

    for(int iy = 0; iy < cells; ++iy)
    {
        for(int ix = 0; ix < cells; ++ix)
        {
            const double px = rect.x + rect.w * (ix + 0.5) / cells;
            const double py = rect.y + rect.h * (iy + 0.5) / cells;
            const double dx = px - cx, dy = py - cy;
            double t = rad > 0 ? std::sqrt(dx * dx + dy * dy) / rad : 0.0;
            if(t > 1.0) t = 1.0;

            CcColor c;
            c.r = (std::uint8_t)((int)c0.r * (1.0 - t) + (int)c1.r * t);
            c.g = (std::uint8_t)((int)c0.g * (1.0 - t) + (int)c1.g * t);
            c.b = (std::uint8_t)((int)c0.b * (1.0 - t) + (int)c1.b * t);
            c.a = (std::uint8_t)((int)c0.a * (1.0 - t) + (int)c1.a * t);

            RECT band;
            band.left   = (int)(rect.x + rect.w * ix / cells);
            band.top    = (int)(rect.y + rect.h * iy / cells);
            band.right  = (int)(rect.x + rect.w * (ix + 1) / cells) + 1;
            band.bottom = (int)(rect.y + rect.h * (iy + 1) / cells) + 1;
            HBRUSH brush = CreateSolidBrush(ToColor(c));
            ::FillRect(m_hdc, &band, brush);
            DeleteObject(brush);
        }
    }
    m_trace.Note(kDrawRadialGradient);
}

void GdiCanvas::Arrow(const CcPoint &from, const CcPoint &to,
                      const CcColor &color, double headLen, double headAngle,
                      int style)
{
    if(!m_hdc) return;
    Line(from, to, color, 2, 0);

    CcArrowDesc desc;
    desc.from = from; desc.to = to;
    desc.headLen = headLen; desc.headAngleRad = headAngle; desc.style = style;
    CcPoint wings[2];
    ArrowWings(desc, wings);

    if(style == 0)
    {
        std::vector<POINT> pv;
        pv.resize(3);
        pv[0].x = (LONG)to.x;    pv[0].y = (LONG)to.y;
        pv[1].x = (LONG)wings[0].x; pv[1].y = (LONG)wings[0].y;
        pv[2].x = (LONG)wings[1].x; pv[2].y = (LONG)wings[1].y;
        HBRUSH brush = CreateSolidBrush(ToColor(color));
        HBRUSH oldBrush = (HBRUSH)SelectObject(m_hdc, brush);
        HPEN oldPen = (HPEN)SelectObject(m_hdc, GetStockObject(NULL_PEN));
        ::Polygon(m_hdc, &pv[0], 3);
        SelectObject(m_hdc, oldPen);
        SelectObject(m_hdc, oldBrush);
        DeleteObject(brush);
    }
    else
    {
        Line(to, wings[0], color, 2, 0);
        Line(to, wings[1], color, 2, 0);
    }
    /* The helper Line() calls already contributed kDrawLine counts; add the
     * semantic arrow call once so the trace reports the command the Core
     * actually issued. */
    m_trace.Note(kDrawArrow);
}

}} /* namespace NsCChart::Core */
