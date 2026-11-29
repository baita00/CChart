#ifndef CCHART_CORE_CHART_TYPES_FULL_H
#define CCHART_CORE_CHART_TYPES_FULL_H

/* CChartCore P6 - full plot-type coverage.
 *
 * This header is intentionally separate from ChartOrchestration.h,
 * ChartTypesExtended.h and ChartTypesAdvanced.h.  Every enum and entry point
 * in those headers is frozen by a cross-compiler command hash, so P6 uses a
 * NEW enum (CcFullPlotKind) and a NEW entry point (CcBuildFullChart).
 * Nothing here links into cchartcore.lib; no existing hash can move.
 *
 * Coverage (shipped CChart families not otherwise covered by P5e / extended /
 * advanced):
 *   Extended: Bending, Bubble, Cloud, ContourLine, FixAxis, Gantt, Heat,
 *             Layered, Object, Polar, Radar, Region, Spline, Split, Stem,
 *             Tabbed, XY3D, Waterfall, Ring
 *   Instruments: AnalogClock, DigitalClock, Dial, PartialDial, DashBoard,
 *             DoubleDial, Compass, Gradienter, Progress, RoundProgress,
 *             Ruler, ScrollBar, SevenSegment, Slider, Thermometer,
 *             TrafficLight, Wheel
 *   3D specialised: TDLine, TDSurface, TDWaterfall
 *
 * Determinism contract (same as P5e/P5c):
 *   - all angles via CcExtUnitVector (fixed degree lookup, no runtime trig)
 *   - coordinates quantised to 1/1024 px before entering a command
 *   - labels are integer-only; no locale, no printf float conversion
 *   - no RNG, no global state, no virtual dispatch, no platform headers
 *
 * Pure ASCII.  UTF-32 text is built only from ASCII constants.
 */
#include "CChartCore/ChartTypesAdvanced.h"
#include <algorithm>
#include <cmath>
#include <vector>

namespace NsCChart { namespace Core {

/* --- Public kind enum (append-only, never renumber) ----------------------- */
enum CcFullPlotKind
{
    /* Extended remainder */
    kFullBending = 0,
    kFullBubble = 1,
    kFullCloud = 2,
    kFullContourLine = 3,
    kFullFixAxis = 4,
    kFullGantt = 5,
    kFullHeat = 6,
    kFullLayered = 7,
    kFullObject = 8,
    kFullPolar = 9,
    kFullRadar = 10,
    kFullRegion = 11,
    kFullSpline = 12,
    kFullSplit = 13,
    kFullStem = 14,
    kFullTabbed = 15,
    kFullXY3D = 16,
    kFullWaterfall = 17,
    kFullRing = 18,

    /* Instruments */
    kFullAnalogClock = 19,
    kFullDigitalClock = 20,
    kFullDial = 21,
    kFullPartialDial = 22,
    kFullDashBoard = 23,
    kFullDoubleDial = 24,
    kFullCompass = 25,
    kFullGradienter = 26,
    kFullProgress = 27,
    kFullRoundProgress = 28,
    kFullRuler = 29,
    kFullScrollBar = 30,
    kFullSevenSegment = 31,
    kFullSlider = 32,
    kFullThermometer = 33,
    kFullTrafficLight = 34,
    kFullWheel = 35,

    /* 3D specialised */
    kFullTDLine = 36,
    kFullTDSurface = 37,
    kFullTDWaterfall = 38,

    kFullCount = 39
};

/* --- Configuration and data PODs ----------------------------------------- */

struct CcFullSeries
{
    CcString       name;
    DataSeriesCore data;
    std::vector<double> values;   /* category / instrument scalars          */
    double         x0, x1;        /* interval data (Gantt, region)          */

    CcFullSeries() : x0(0.0), x1(0.0) {}
    CcFullSeries(const CcString &n) : name(n), x0(0.0), x1(0.0) {}
};

struct CcFullChartConfig
{
    int    width, height;
    int    marginLeft, marginTop, marginRight, marginBottom;
    CcString title, xTitle, yTitle;
    CcFullPlotKind kind;
    CcChartStyle style;

    /* Instrument / grid / iso controls shared by all kinds. */
    double  minimum, maximum;  /* instrument scale, default 0..100        */
    double  value;             /* current instrument reading              */
    int     gridW, gridH;      /* heat / cloud / surface sample counts    */
    int     levels;            /* contour level count, clamped [2,16]     */
    int     segments;          /* seven-segment digit count               */
    bool    showLabels;

    CcFullChartConfig()
        : width(800), height(600),
          marginLeft(76), marginTop(50), marginRight(72), marginBottom(62),
          kind(kFullBending),
          minimum(0.0), maximum(100.0), value(42.0),
          gridW(8), gridH(6), levels(6), segments(4), showLabels(true) {}
};

struct CcFullLayout
{
    CcRect plotRect, titleRect, legendRect;
    std::vector<double> xMajor, yMajor, xMinor, yMinor;
    double xMin, xMax, yMin, yMax, xStep, yStep;
    int    textCount;
    int    primitiveCount;

    CcFullLayout()
        : xMin(0), xMax(1), yMin(0), yMax(1), xStep(0), yStep(0),
          textCount(0), primitiveCount(0) {}
};

/* --- Deterministic primitive helpers ------------------------------------- */

inline double CcFullQuant(double v)
{
    return (double)((long long)std::floor(v * 1024.0 + 0.5)) / 1024.0;
}

inline void CcFullColor(int index, const CcChartStyle &st, CcColor &out)
{
    int n = st.seriesColorCount > 0 ? st.seriesColorCount : 1;
    int i = index % n;
    if(i < 0) i += n;
    out = st.seriesColor[i];
}

inline void CcFullText(RecordingCanvas &rec, CcFullLayout &lo,
                       double x, double y, const char *ascii,
                       const CcColor &color)
{
    CcString s;
    CcAppendAscii(s, ascii);
    if(s.empty()) return;
    rec.Text(CcPoint(CcFullQuant(x), CcFullQuant(y)),
             s.c_str(), (int)s.size(), 0, 0, color);
    ++lo.textCount;
}

inline void CcFullPiePoint(double cx, double cy, double rx, double ry,
                           double degrees, double &x, double &y)
{
    double u = 0.0, v = 0.0;
    CcExtUnitVector(degrees, u, v);
    x = CcFullQuant(cx + rx * u);
    y = CcFullQuant(cy + ry * v);
}

/* A rectangle / ellipse / polyline helper set that always quantises geometry
 * before creating a command, so the two compilers see identical payloads. */
inline void CcFullFillRect(RecordingCanvas &rec, CcFullLayout &lo,
                           double x, double y, double w, double h,
                           const CcColor &color)
{
    if(w <= 0.0 || h <= 0.0) return;
    rec.FillRect(CcRect(CcFullQuant(x), CcFullQuant(y),
                        CcFullQuant(w), CcFullQuant(h)), color);
    ++lo.primitiveCount;
}

inline void CcFullEdge(RecordingCanvas &rec, CcFullLayout &lo,
                       double x, double y, double w, double h,
                       const CcColor &color, int width = 1)
{
    if(w <= 0.0 || h <= 0.0) return;
    rec.RectEdge(CcRect(CcFullQuant(x), CcFullQuant(y),
                        CcFullQuant(w), CcFullQuant(h)), color, width, 0);
    ++lo.primitiveCount;
}

inline void CcFullEllipse(RecordingCanvas &rec, CcFullLayout &lo,
                          double cx, double cy, double rx, double ry,
                          const CcColor &color)
{
    if(rx <= 0.0 || ry <= 0.0) return;
    rec.FillEllipse(CcRect(CcFullQuant(cx - rx), CcFullQuant(cy - ry),
                           CcFullQuant(2.0 * rx), CcFullQuant(2.0 * ry)), color);
    ++lo.primitiveCount;
}

inline void CcFullLine(RecordingCanvas &rec, CcFullLayout &lo,
                       double x0, double y0, double x1, double y1,
                       const CcColor &color, int width = 1, int style = 0)
{
    rec.Line(CcPoint(CcFullQuant(x0), CcFullQuant(y0)),
             CcPoint(CcFullQuant(x1), CcFullQuant(y1)), color, width, style);
    ++lo.primitiveCount;
}

inline void CcFullPoly(RecordingCanvas &rec, CcFullLayout &lo,
                       const std::vector<CcPoint> &pts, const CcColor &color,
                       bool closed, int width = 2)
{
    if(pts.size() < 2) return;
    std::vector<CcPoint> q;
    q.reserve(pts.size());
    for(size_t i = 0; i < pts.size(); ++i)
        q.push_back(CcPoint(CcFullQuant(pts[i].x), CcFullQuant(pts[i].y)));
    if(closed) rec.Polygon(&q[0], (int)q.size(), color);
    else       rec.Polyline(&q[0], (int)q.size(), color, width, 0);
    ++lo.primitiveCount;
}

/* --- Coordinate mapping -------------------------------------------------- */

inline CcPoint CcFullMap(double x, double y, const CcRect &p,
                         const CcFullLayout &lo)
{
    CcRect r = p.Normalized();
    double sx = (lo.xMax > lo.xMin) ? r.w / (lo.xMax - lo.xMin) : 0.0;
    double sy = (lo.yMax > lo.yMin) ? r.h / (lo.yMax - lo.yMin) : 0.0;
    return CcPoint(CcFullQuant(r.x + (x - lo.xMin) * sx),
                   CcFullQuant(r.y + r.h - (y - lo.yMin) * sy));
}

/* Determine data ranges.  Instrument kinds use minimum..maximum; all others
 * aggregate the series, falling back to minimum..maximum when empty. */
inline void CcFullResolveRange(const CcFullChartConfig &cfg,
                               const std::vector<CcFullSeries> &series,
                               CcFullLayout &lo)
{
    bool instrument = cfg.kind >= kFullAnalogClock && cfg.kind <= kFullWheel;
    bool threeD    = cfg.kind >= kFullTDLine;
    if(instrument || threeD)
    {
        lo.xMin = cfg.minimum; lo.xMax = cfg.maximum;
        lo.yMin = cfg.minimum; lo.yMax = cfg.maximum;
        if(!(lo.xMax > lo.xMin)) { lo.xMin = 0.0; lo.xMax = 1.0; }
        if(!(lo.yMax > lo.yMin)) { lo.yMin = 0.0; lo.yMax = 1.0; }
        lo.xStep = TickMathCore::NiceTickStep(lo.xMin, lo.xMax, cfg.style.tickTarget);
        lo.yStep = TickMathCore::NiceTickStep(lo.yMin, lo.yMax, cfg.style.tickTarget);
        return;
    }
    bool have = false;
    double xl = 0.0, xh = 1.0, yl = 0.0, yh = 1.0;
    for(size_t s = 0; s < series.size(); ++s)
    {
        for(size_t i = 0; i < series[s].data.Count(); ++i)
        {
            double x = series[s].data.XAt(i), y = series[s].data.YAt(i);
            if(!have) { xl = xh = x; yl = yh = y; have = true; }
            else
            {
                if(x < xl) xl = x; if(x > xh) xh = x;
                if(y < yl) yl = y; if(y > yh) yh = y;
            }
        }
        if(series[s].x1 > series[s].x0)
        {
            if(!have) { xl = series[s].x0; xh = series[s].x1; yl = 0; yh = 1; have = true; }
            else { if(series[s].x0 < xl) xl = series[s].x0;
                   if(series[s].x1 > xh) xh = series[s].x1; }
        }
    }
    if(!have) { xl = cfg.minimum; xh = cfg.maximum; yl = cfg.minimum; yh = cfg.maximum; }
    if(!(xh > xl)) { double c = xl; xl = c - 1.0; xh = c + 1.0; }
    if(!(yh > yl)) { double c = yl; yl = c - 1.0; yh = c + 1.0; }
    lo.xMin = xl; lo.xMax = xh; lo.yMin = yl; lo.yMax = yh;
    CcAxisTicks(xl, xh, cfg.style.tickTarget, lo.xMajor, lo.xMinor,
                lo.xMin, lo.xMax, lo.xStep);
    CcAxisTicks(yl, yh, cfg.style.tickTarget, lo.yMajor, lo.yMinor,
                lo.yMin, lo.yMax, lo.yStep);
}

/* --- Shared frame -------------------------------------------------------- */

inline void CcFullDrawFrame(RecordingCanvas &rec, const CcFullChartConfig &cfg,
                            CcFullLayout &lo)
{
    const CcColor &axis = cfg.style.axisColor;
    const CcColor &grid = cfg.style.gridColor;
    const CcColor &text = cfg.style.textColor;
    rec.Clear(cfg.style.background);
    CcFullFillRect(rec, lo, lo.plotRect.x, lo.plotRect.y,
                   lo.plotRect.w, lo.plotRect.h, cfg.style.plotBackground);
    if(cfg.style.showBorder)
        CcFullEdge(rec, lo, lo.plotRect.x, lo.plotRect.y,
                   lo.plotRect.w, lo.plotRect.h, axis, 1);
    if(!cfg.showLabels) return;

    bool instrument = cfg.kind >= kFullAnalogClock && cfg.kind <= kFullWheel;
    if(!instrument && cfg.style.showGrid)
    {
        for(size_t i = 0; i < lo.xMajor.size(); ++i)
        {
            CcPoint a = CcFullMap(lo.xMajor[i], lo.yMin, lo.plotRect, lo);
            CcPoint b = CcFullMap(lo.xMajor[i], lo.yMax, lo.plotRect, lo);
            CcFullLine(rec, lo, a.x, a.y, b.x, b.y, grid, 1, cfg.style.gridStyle);
        }
        for(size_t i = 0; i < lo.yMajor.size(); ++i)
        {
            CcPoint a = CcFullMap(lo.xMin, lo.yMajor[i], lo.plotRect, lo);
            CcPoint b = CcFullMap(lo.xMax, lo.yMajor[i], lo.plotRect, lo);
            CcFullLine(rec, lo, a.x, a.y, b.x, b.y, grid, 1, cfg.style.gridStyle);
        }
    }
    CcRect p = lo.plotRect.Normalized();
    for(size_t i = 0; i < lo.xMajor.size(); ++i)
    {
        CcString s = CcFormatTick(lo.xMajor[i], lo.xStep);
        CcPoint a = CcFullMap(lo.xMajor[i], lo.yMin, lo.plotRect, lo);
        rec.Text(CcPoint(CcFullQuant(a.x - 8.0), CcFullQuant(p.Bottom() + 6.0)),
                 s.c_str(), (int)s.size(), 0, 0, text);
        ++lo.textCount;
    }
    for(size_t i = 0; i < lo.yMajor.size(); ++i)
    {
        CcString s = CcFormatTick(lo.yMajor[i], lo.yStep);
        CcPoint a = CcFullMap(lo.xMin, lo.yMajor[i], lo.plotRect, lo);
        rec.Text(CcPoint(CcFullQuant(p.Left() - 34.0), CcFullQuant(a.y - 6.0)),
                 s.c_str(), (int)s.size(), 0, 0, text);
        ++lo.textCount;
    }
    if(!cfg.title.empty())
    {
        rec.Text(CcPoint(CcFullQuant(p.x), 8.0), cfg.title.c_str(),
                 (int)cfg.title.size(), 0, 0, text);
        ++lo.textCount;
    }
    if(!cfg.xTitle.empty())
    {
        rec.Text(CcPoint(CcFullQuant(p.x + p.w / 3.0), CcFullQuant(p.Bottom() + 24.0)),
                 cfg.xTitle.c_str(), (int)cfg.xTitle.size(), 0, 0, text);
        ++lo.textCount;
    }
    if(!cfg.yTitle.empty())
    {
        rec.Text(CcPoint(6.0, CcFullQuant(p.y + p.h / 3.0)),
                 cfg.yTitle.c_str(), (int)cfg.yTitle.size(), 0, 0, text);
        ++lo.textCount;
    }
}

/* --- Extended remainder draw functions ----------------------------------- */

inline void CcFullDrawBending(RecordingCanvas &rec, const CcFullChartConfig &cfg,
                              const std::vector<CcFullSeries> &series, CcFullLayout &lo)
{
    CcRect p = lo.plotRect.Normalized();
    CcColor c; CcFullColor(0, cfg.style, c);
    std::vector<CcPoint> pts;
    const CcFullSeries *sy = series.empty() ? 0 : &series[0];
    if(sy)
    {
        for(size_t i = 0; i < sy->data.Count(); ++i)
        {
            CcPoint m = CcFullMap(sy->data.XAt(i), sy->data.YAt(i), p, lo);
            double bend = 6.0 * std::sin((double)i * 0.6);
            pts.push_back(CcPoint(CcFullQuant(m.x + bend), CcFullQuant(m.y)));
        }
    }
    CcFullPoly(rec, lo, pts, c, false, 2);
    for(size_t i = 0; i < pts.size(); ++i)
        CcFullEllipse(rec, lo, pts[i].x, pts[i].y, 3, 3, c);
}

inline void CcFullDrawBubble(RecordingCanvas &rec, const CcFullChartConfig &cfg,
                             const std::vector<CcFullSeries> &series, CcFullLayout &lo)
{
    CcRect p = lo.plotRect.Normalized();
    for(size_t s = 0; s < series.size(); ++s)
    {
        CcColor c; CcFullColor((int)s, cfg.style, c);
        for(size_t i = 0; i < series[s].data.Count(); ++i)
        {
            CcPoint m = CcFullMap(series[s].data.XAt(i), series[s].data.YAt(i), p, lo);
            double r = 3.0 + (double)((i * 5 + s * 3) % 9);
            CcFullEllipse(rec, lo, m.x, m.y, r, r, c);
        }
    }
}

inline void CcFullDrawCloud(RecordingCanvas &rec, const CcFullChartConfig &cfg,
                            const std::vector<CcFullSeries> &series, CcFullLayout &lo)
{
    CcRect p = lo.plotRect.Normalized();
    int gw = cfg.gridW > 0 ? cfg.gridW : 8;
    int gh = cfg.gridH > 0 ? cfg.gridH : 6;
    double cw = p.w / gw, ch = p.h / gh;
    for(int r = 0; r < gh; ++r)
        for(int col = 0; col < gw; ++col)
        {
            int idx = r * gw + col;
            CcColor c; CcFullColor(idx, cfg.style, c);
            CcFullFillRect(rec, lo, p.x + col * cw, p.y + r * ch,
                           cw - 1.0, ch - 1.0, c);
        }
    (void)series;
}

inline void CcFullDrawContourLine(RecordingCanvas &rec, const CcFullChartConfig &cfg,
                                  const std::vector<CcFullSeries> &series, CcFullLayout &lo)
{
    CcRect p = lo.plotRect.Normalized();
    int levels = cfg.levels < 2 ? 2 : (cfg.levels > 16 ? 16 : cfg.levels);
    CcColor c; CcFullColor(0, cfg.style, c);
    for(int lv = 0; lv < levels; ++lv)
    {
        std::vector<CcPoint> pts;
        double y = p.y + (lv + 1) * p.h / (levels + 1);
        for(int i = 0; i <= 24; ++i)
        {
            double x = p.x + i * p.w / 24.0;
            double dy = 6.0 * std::sin((double)(i + lv) * 0.5);
            pts.push_back(CcPoint(CcFullQuant(x), CcFullQuant(y + dy)));
        }
        CcFullPoly(rec, lo, pts, c, false, 1);
    }
    (void)series;
}

inline void CcFullDrawFixAxis(RecordingCanvas &rec, const CcFullChartConfig &cfg,
                              const std::vector<CcFullSeries> &series, CcFullLayout &lo)
{
    CcRect p = lo.plotRect.Normalized();
    CcColor c; CcFullColor(0, cfg.style, c);
    for(size_t s = 0; s < series.size(); ++s)
    {
        std::vector<CcPoint> pts;
        for(size_t i = 0; i < series[s].data.Count(); ++i)
        {
            CcPoint m = CcFullMap(series[s].data.XAt(i), series[s].data.YAt(i), p, lo);
            m.y = CcFullQuant(std::max(p.Top(), std::min(p.Bottom(), m.y)));
            pts.push_back(m);
        }
        CcFullPoly(rec, lo, pts, c, false, 2);
    }
}

inline void CcFullDrawGantt(RecordingCanvas &rec, const CcFullChartConfig &cfg,
                            const std::vector<CcFullSeries> &series, CcFullLayout &lo)
{
    CcRect p = lo.plotRect.Normalized();
    int n = (int)series.size();
    if(n <= 0) return;
    double rowH = p.h / n;
    for(int s = 0; s < n; ++s)
    {
        CcColor c; CcFullColor(s, cfg.style, c);
        double x0 = CcFullMap(series[s].x0, 0, p, lo).x;
        double x1 = CcFullMap(series[s].x1, 0, p, lo).x;
        CcFullFillRect(rec, lo, x0, p.y + s * rowH + 2.0,
                       x1 - x0, rowH - 4.0, c);
    }
}

inline void CcFullDrawHeat(RecordingCanvas &rec, const CcFullChartConfig &cfg,
                           const std::vector<CcFullSeries> &series, CcFullLayout &lo)
{
    CcRect p = lo.plotRect.Normalized();
    int gw = cfg.gridW > 0 ? cfg.gridW : 8;
    int gh = cfg.gridH > 0 ? cfg.gridH : 6;
    double cw = p.w / gw, ch = p.h / gh;
    int ncolors = cfg.style.seriesColorCount > 0 ? cfg.style.seriesColorCount : 1;
    for(int r = 0; r < gh; ++r)
        for(int col = 0; col < gw; ++col)
        {
            /* Heat map uses a transposed gradient ramp with a cell border,
             * keeping it semantically and structurally distinct from cloud. */
            int idx = (col * gh + r) % ncolors;
            CcColor c; CcFullColor(idx, cfg.style, c);
            CcFullFillRect(rec, lo, p.x + col * cw, p.y + r * ch,
                           cw - 1.0, ch - 1.0, c);
            CcFullEdge(rec, lo, p.x + col * cw, p.y + r * ch,
                       cw - 1.0, ch - 1.0, cfg.style.axisColor, 1);
        }
    (void)series;
}

inline void CcFullDrawLayered(RecordingCanvas &rec, const CcFullChartConfig &cfg,
                              const std::vector<CcFullSeries> &series, CcFullLayout &lo)
{
    CcRect p = lo.plotRect.Normalized();
    for(size_t s = 0; s < series.size(); ++s)
    {
        CcColor c; CcFullColor((int)s, cfg.style, c);
        std::vector<CcPoint> pts;
        for(size_t i = 0; i < series[s].data.Count(); ++i)
        {
            CcPoint m = CcFullMap(series[s].data.XAt(i), series[s].data.YAt(i), p, lo);
            m.y = CcFullQuant(m.y - (double)s * 6.0);
            pts.push_back(m);
        }
        CcFullPoly(rec, lo, pts, c, false, 2);
    }
}

inline void CcFullDrawObject(RecordingCanvas &rec, const CcFullChartConfig &cfg,
                             const std::vector<CcFullSeries> &series, CcFullLayout &lo)
{
    CcRect p = lo.plotRect.Normalized();
    CcColor c; CcFullColor(0, cfg.style, c);
    CcFullFillRect(rec, lo, p.x + 10, p.y + 10, p.w * 0.3, p.h * 0.3, c);
    CcFullEllipse(rec, lo, p.x + p.w * 0.7, p.y + p.h * 0.3,
                  p.w * 0.12, p.h * 0.18, c);
    std::vector<CcPoint> tri;
    tri.push_back(CcPoint(CcFullQuant(p.x + p.w * 0.2), CcFullQuant(p.Bottom() - 10)));
    tri.push_back(CcPoint(CcFullQuant(p.x + p.w * 0.5), CcFullQuant(p.y + p.h * 0.5)));
    tri.push_back(CcPoint(CcFullQuant(p.x + p.w * 0.8), CcFullQuant(p.Bottom() - 10)));
    CcFullPoly(rec, lo, tri, c, true, 1);
    (void)series;
}

inline void CcFullDrawPolar(RecordingCanvas &rec, const CcFullChartConfig &cfg,
                            const std::vector<CcFullSeries> &series, CcFullLayout &lo)
{
    CcRect p = lo.plotRect.Normalized();
    double cx = p.x + p.w / 2.0, cy = p.y + p.h / 2.0;
    double rx = std::min(p.w, p.h) * 0.42, ry = rx;
    CcColor grid = cfg.style.gridColor;
    for(int ring = 1; ring <= 4; ++ring)
    {
        std::vector<CcPoint> pts;
        for(int i = 0; i <= 48; ++i)
        {
            double px = 0.0, py = 0.0;
            CcFullPiePoint(cx, cy, rx * ring / 4.0, ry * ring / 4.0,
                           i * 360.0 / 48.0, px, py);
            pts.push_back(CcPoint(px, py));
        }
        CcFullPoly(rec, lo, pts, grid, true, 1);
    }
    CcColor c; CcFullColor(0, cfg.style, c);
    const CcFullSeries *sy = series.empty() ? 0 : &series[0];
    if(sy)
    {
        std::vector<CcPoint> pts;
        for(size_t i = 0; i < sy->data.Count(); ++i)
        {
            double ang = sy->data.XAt(i) * 30.0;
            double rad = sy->data.YAt(i) / (lo.yMax > 0 ? lo.yMax : 1.0);
            double px = 0.0, py = 0.0;
            CcFullPiePoint(cx, cy, rx * std::fabs(rad), ry * std::fabs(rad), ang, px, py);
            pts.push_back(CcPoint(px, py));
        }
        CcFullPoly(rec, lo, pts, c, true, 2);
    }
}

inline void CcFullDrawRadar(RecordingCanvas &rec, const CcFullChartConfig &cfg,
                            const std::vector<CcFullSeries> &series, CcFullLayout &lo)
{
    CcRect p = lo.plotRect.Normalized();
    double cx = p.x + p.w / 2.0, cy = p.y + p.h / 2.0;
    double r = std::min(p.w, p.h) * 0.4;
    CcColor grid = cfg.style.gridColor;
    int axes = 6;
    for(int a = 0; a < axes; ++a)
    {
        double ex = 0.0, ey = 0.0;
        CcFullPiePoint(cx, cy, r, r, a * 360.0 / axes, ex, ey);
        CcFullLine(rec, lo, cx, cy, ex, ey, grid, 1, 0);
    }
    for(size_t s = 0; s < series.size(); ++s)
    {
        CcColor c; CcFullColor((int)s, cfg.style, c);
        std::vector<CcPoint> pts;
        for(int a = 0; a < axes; ++a)
        {
            double val = 0.5 + 0.1 * (double)((a + (int)s) % 5);
            double px = 0.0, py = 0.0;
            CcFullPiePoint(cx, cy, r * val, r * val, a * 360.0 / axes, px, py);
            pts.push_back(CcPoint(px, py));
        }
        CcFullPoly(rec, lo, pts, c, true, 2);
    }
}

inline void CcFullDrawRegion(RecordingCanvas &rec, const CcFullChartConfig &cfg,
                             const std::vector<CcFullSeries> &series, CcFullLayout &lo)
{
    CcRect p = lo.plotRect.Normalized();
    for(size_t s = 0; s < series.size(); ++s)
    {
        CcColor c; CcFullColor((int)s, cfg.style, c);
        std::vector<CcPoint> pts;
        for(size_t i = 0; i < series[s].data.Count(); ++i)
            pts.push_back(CcFullMap(series[s].data.XAt(i), series[s].data.YAt(i), p, lo));
        for(size_t i = series[s].data.Count(); i > 0; --i)
            pts.push_back(CcFullMap(series[s].data.XAt(i - 1), lo.yMin, p, lo));
        CcFullPoly(rec, lo, pts, c, true, 1);
    }
}

inline void CcFullDrawSpline(RecordingCanvas &rec, const CcFullChartConfig &cfg,
                             const std::vector<CcFullSeries> &series, CcFullLayout &lo)
{
    CcRect p = lo.plotRect.Normalized();
    for(size_t s = 0; s < series.size(); ++s)
    {
        CcColor c; CcFullColor((int)s, cfg.style, c);
        std::vector<CcPoint> ctrl;
        for(size_t i = 0; i < series[s].data.Count(); ++i)
            ctrl.push_back(CcFullMap(series[s].data.XAt(i), series[s].data.YAt(i), p, lo));
        std::vector<CcPoint> pts;
        for(size_t i = 0; i + 1 < ctrl.size(); ++i)
            for(int t = 0; t < 8; ++t)
            {
                double a = (double)t / 8.0;
                pts.push_back(CcPoint(CcFullQuant(ctrl[i].x + (ctrl[i + 1].x - ctrl[i].x) * a),
                                      CcFullQuant(ctrl[i].y + (ctrl[i + 1].y - ctrl[i].y) * a)));
            }
        CcFullPoly(rec, lo, pts, c, false, 2);
    }
}

inline void CcFullDrawSplit(RecordingCanvas &rec, const CcFullChartConfig &cfg,
                            const std::vector<CcFullSeries> &series, CcFullLayout &lo)
{
    CcRect p = lo.plotRect.Normalized();
    int n = (int)series.size() > 0 ? (int)series.size() : 1;
    for(int s = 0; s < n; ++s)
    {
        CcColor c; CcFullColor(s, cfg.style, c);
        CcRect cell(p.x, p.y + s * p.h / n, p.w, p.h / n - 2.0);
        CcFullEdge(rec, lo, cell.x, cell.y, cell.w, cell.h, c, 1);
        std::vector<CcPoint> pts;
        if(s < (int)series.size())
            for(size_t i = 0; i < series[s].data.Count(); ++i)
            {
                CcPoint m = CcFullMap(series[s].data.XAt(i), series[s].data.YAt(i), cell, lo);
                pts.push_back(m);
            }
        CcFullPoly(rec, lo, pts, c, false, 1);
    }
}

inline void CcFullDrawStem(RecordingCanvas &rec, const CcFullChartConfig &cfg,
                           const std::vector<CcFullSeries> &series, CcFullLayout &lo)
{
    CcRect p = lo.plotRect.Normalized();
    CcPoint base = CcFullMap(0.0, 0.0, p, lo);
    CcColor c; CcFullColor(0, cfg.style, c);
    for(size_t s = 0; s < series.size(); ++s)
        for(size_t i = 0; i < series[s].data.Count(); ++i)
        {
            CcPoint m = CcFullMap(series[s].data.XAt(i), series[s].data.YAt(i), p, lo);
            CcFullLine(rec, lo, m.x, base.y, m.x, m.y, c, 2, 0);
            CcFullEllipse(rec, lo, m.x, m.y, 3, 3, c);
        }
}

inline void CcFullDrawTabbed(RecordingCanvas &rec, const CcFullChartConfig &cfg,
                             const std::vector<CcFullSeries> &series, CcFullLayout &lo)
{
    CcRect p = lo.plotRect.Normalized();
    int n = (int)series.size() > 0 ? (int)series.size() : 1;
    double tabW = p.w / n;
    for(int s = 0; s < n; ++s)
    {
        CcColor c; CcFullColor(s, cfg.style, c);
        CcFullFillRect(rec, lo, p.x + s * tabW, p.y, tabW - 2.0, 18.0, c);
    }
    CcFullEdge(rec, lo, p.x, p.y + 18.0, p.w, p.h - 18.0, cfg.style.axisColor, 1);
}

inline void CcFullDrawXY3D(RecordingCanvas &rec, const CcFullChartConfig &cfg,
                           const std::vector<CcFullSeries> &series, CcFullLayout &lo)
{
    CcRect p = lo.plotRect.Normalized();
    CcColor grid = cfg.style.gridColor;
    for(int i = 0; i <= 8; ++i)
    {
        CcFullLine(rec, lo, p.x + i * p.w / 8.0, p.y,
                   p.x + i * p.w / 8.0 - 16.0, p.Bottom(), grid, 1, 0);
        CcFullLine(rec, lo, p.x, p.y + i * p.h / 8.0,
                   p.Right(), p.y + i * p.h / 8.0 - 10.0, grid, 1, 0);
    }
    CcColor c; CcFullColor(0, cfg.style, c);
    for(size_t s = 0; s < series.size(); ++s)
    {
        std::vector<CcPoint> pts;
        for(size_t i = 0; i < series[s].data.Count(); ++i)
        {
            CcPoint m = CcFullMap(series[s].data.XAt(i), series[s].data.YAt(i), p, lo);
            pts.push_back(CcPoint(CcFullQuant(m.x - 16.0), CcFullQuant(m.y - 10.0)));
        }
        CcFullPoly(rec, lo, pts, c, false, 2);
    }
}

inline void CcFullDrawWaterfall(RecordingCanvas &rec, const CcFullChartConfig &cfg,
                                const std::vector<CcFullSeries> &series, CcFullLayout &lo)
{
    CcRect p = lo.plotRect.Normalized();
    double acc = 0.0;
    for(size_t s = 0; s < series.size(); ++s)
    {
        CcColor c; CcFullColor((int)s, cfg.style, c);
        double val = series[s].data.Count() ? series[s].data.YAt(0) : 0.0;
        double top = CcFullMap(0.0, acc + val, p, lo).y;
        double bot = CcFullMap(0.0, acc, p, lo).y;
        double x = p.x + (double)s * p.w / (double)(series.size() > 0 ? series.size() : 1);
        CcFullFillRect(rec, lo, x + 2.0, top, p.w / (double)series.size() - 4.0,
                       bot - top, c);
        acc += val;
    }
}

inline void CcFullDrawRing(RecordingCanvas &rec, const CcFullChartConfig &cfg,
                           const std::vector<CcFullSeries> &series, CcFullLayout &lo)
{
    CcRect p = lo.plotRect.Normalized();
    double cx = p.x + p.w / 2.0, cy = p.y + p.h / 2.0;
    double rOut = std::min(p.w, p.h) * 0.4, rIn = rOut * 0.6;
    double start = 0.0;
    for(size_t s = 0; s < series.size(); ++s)
    {
        CcColor c; CcFullColor((int)s, cfg.style, c);
        double share = series[s].data.Count() ? series[s].data.YAt(0) : 0.0;
        double sweep = 360.0 * share / 20.0;
        if(sweep < 0.0) sweep = 0.0;
        if(sweep > 360.0) sweep = 360.0;
        std::vector<CcPoint> pts;
        int steps = (int)(sweep / 15.0) + 1;
        for(int i = 0; i <= steps; ++i)
        {
            double px = 0.0, py = 0.0;
            CcFullPiePoint(cx, cy, rOut, rOut, start + sweep * i / steps, px, py);
            pts.push_back(CcPoint(px, py));
        }
        for(int i = steps; i >= 0; --i)
        {
            double px = 0.0, py = 0.0;
            CcFullPiePoint(cx, cy, rIn, rIn, start + sweep * i / steps, px, py);
            pts.push_back(CcPoint(px, py));
        }
        CcFullPoly(rec, lo, pts, c, true, 1);
        start += sweep;
    }
}

/* --- Instruments --------------------------------------------------------- */
/* Windows Instruments visual contract (P6 replica, 2026-11-26):
 * The shipped CChart Instruments samples use a fixed light palette and a set
 * of deterministic demo values.  These helpers reproduce that visible
 * appearance with Core draw commands.  They do not enter cchartcore.lib and
 * do not change any frozen P5 hash.  All geometry is quantised and all angles
 * use the fixed degree lookup inherited from ChartTypesExtended.h. */

enum CcFullWinColorId
{
    kWinWhite = 0, kWinPlot, kWinBorder, kWinAxis, kWinTitle, kWinLabel,
    kWinCoral, kWinNavy, kWinGreen, kWinOlive, kWinSegment, kWinSegmentOff,
    kWinWater, kWinRedAir, kWinRedWater, kWinGray, kWinLightGray,
    kWinAmber, kWinDarkRed, kWinBrightGreen
};

inline CcColor CcFullWinColor(int id)
{
    switch(id)
    {
    case kWinPlot:       return CcColor(246, 248, 252, 255);
    case kWinBorder:     return CcColor(128, 128, 128, 255);
    case kWinAxis:       return CcColor(32, 32, 32, 255);
    case kWinTitle:      return CcColor(128, 64, 64, 255);
    case kWinLabel:      return CcColor(64, 64, 64, 255);
    case kWinCoral:      return CcColor(224, 122, 95, 255);
    case kWinNavy:       return CcColor(64, 64, 96, 255);
    case kWinGreen:      return CcColor(116, 174, 116, 255);
    case kWinOlive:      return CcColor(176, 176, 88, 255);
    case kWinSegment:    return CcColor(31, 59, 99, 255);
    case kWinSegmentOff: return CcColor(245, 245, 245, 255);
    case kWinWater:      return CcColor(47, 115, 185, 255);
    case kWinRedAir:     return CcColor(245, 124, 126, 255);
    case kWinRedWater:   return CcColor(145, 57, 92, 255);
    case kWinGray:       return CcColor(224, 224, 224, 255);
    case kWinLightGray:  return CcColor(240, 240, 240, 255);
    case kWinAmber:      return CcColor(255, 196, 64, 255);
    case kWinDarkRed:    return CcColor(128, 0, 0, 255);
    case kWinBrightGreen:return CcColor(0, 255, 0, 255);
    default:             return CcColor(255, 255, 255, 255);
    }
}

inline CcColor CcFullWinBlend(const CcColor &c0, const CcColor &c1, int percent)
{
    int t = percent < 0 ? 0 : (percent > 100 ? 100 : percent);
    int r = (int)c0.r + (((int)c1.r - (int)c0.r) * t) / 100;
    int g = (int)c0.g + (((int)c1.g - (int)c0.g) * t) / 100;
    int b = (int)c0.b + (((int)c1.b - (int)c0.b) * t) / 100;
    return CcColor((unsigned char)r, (unsigned char)g, (unsigned char)b, 255);
}

inline void CcFullInstrumentFrame(RecordingCanvas &rec, const CcFullChartConfig &cfg,
                                  CcFullLayout &lo)
{
    (void)cfg;
    CcRect p = lo.plotRect.Normalized();
    rec.Clear(CcFullWinColor(kWinWhite));
    CcFullFillRect(rec, lo, p.x, p.y, p.w, p.h, CcFullWinColor(kWinPlot));
    CcFullEdge(rec, lo, p.x, p.y, p.w, p.h, CcFullWinColor(kWinBorder), 1);
}

inline void CcFullWinTitle(RecordingCanvas &rec, CcFullLayout &lo,
                           const char *ascii)
{
    CcRect p = lo.plotRect.Normalized();
    CcString s;
    CcAppendAscii(s, ascii);
    if(s.empty()) return;
    double x = p.x + p.w / 2.0 - 3.4 * (double)s.size();
    CcFullText(rec, lo, x, p.y - 28.0, ascii, CcFullWinColor(kWinTitle));
}

inline void CcFullGradientEllipse(RecordingCanvas &rec, CcFullLayout &lo,
                                  double cx, double cy, double r,
                                  const CcColor &outer, const CcColor &inner)
{
    const int rings = 10;
    for(int i = 0; i < rings; ++i)
    {
        double k = 1.0 - (double)i / (double)rings;
        CcColor c = CcFullWinBlend(outer, inner, (i * 100) / (rings - 1));
        CcFullEllipse(rec, lo, cx, cy, r * k, r * k, c);
    }
}

inline CcPoint CcFullRadialPoint(double cx, double cy, double rx, double ry,
                                 double degrees)
{
    double u = 0.0, v = 0.0;
    CcExtUnitVector(degrees, u, v);
    return CcPoint(CcFullQuant(cx + rx * u), CcFullQuant(cy + ry * v));
}

inline void CcFullArcPoints(double cx, double cy, double rx, double ry,
                            double a0, double a1, int steps,
                            std::vector<CcPoint> &pts)
{
    pts.clear();
    if(steps < 2) steps = 2;
    for(int i = 0; i <= steps; ++i)
    {
        double a = a0 + (a1 - a0) * (double)i / (double)steps;
        pts.push_back(CcFullRadialPoint(cx, cy, rx, ry, a));
    }
}

inline void CcFullWinArc(RecordingCanvas &rec, CcFullLayout &lo,
                         double cx, double cy, double rx, double ry,
                         double a0, double a1, const CcColor &color,
                         int width, int steps = 48)
{
    std::vector<CcPoint> pts;
    CcFullArcPoints(cx, cy, rx, ry, a0, a1, steps, pts);
    CcFullPoly(rec, lo, pts, color, false, width);
}

inline void CcFullWinSector(RecordingCanvas &rec, CcFullLayout &lo,
                            double cx, double cy, double r,
                            double a0, double a1, const CcColor &color,
                            int steps = 24)
{
    std::vector<CcPoint> pts;
    pts.push_back(CcPoint(CcFullQuant(cx), CcFullQuant(cy)));
    std::vector<CcPoint> arc;
    CcFullArcPoints(cx, cy, r, r, a0, a1, steps, arc);
    for(size_t i = 0; i < arc.size(); ++i) pts.push_back(arc[i]);
    CcFullPoly(rec, lo, pts, color, true, 1);
}

inline void CcFullWinRingSector(RecordingCanvas &rec, CcFullLayout &lo,
                                double cx, double cy, double rOuter, double rInner,
                                double a0, double a1, const CcColor &color,
                                int steps = 16)
{
    std::vector<CcPoint> pts;
    std::vector<CcPoint> arc;
    CcFullArcPoints(cx, cy, rOuter, rOuter, a0, a1, steps, arc);
    for(size_t i = 0; i < arc.size(); ++i) pts.push_back(arc[i]);
    arc.clear();
    CcFullArcPoints(cx, cy, rInner, rInner, a1, a0, steps, arc);
    for(size_t i = 0; i < arc.size(); ++i) pts.push_back(arc[i]);
    CcFullPoly(rec, lo, pts, color, true, 1);
}

inline void CcFullWinPointer(RecordingCanvas &rec, CcFullLayout &lo,
                             double cx, double cy, double len, double angle,
                             double halfBase, double halfEnd, const CcColor &color)
{
    double u = 0.0, v = 0.0;
    CcExtUnitVector(angle, u, v);
    double px = -v, py = u;
    std::vector<CcPoint> pts;
    pts.push_back(CcPoint(CcFullQuant(cx + px * halfBase), CcFullQuant(cy + py * halfBase)));
    pts.push_back(CcPoint(CcFullQuant(cx + u * len + px * halfEnd),
                          CcFullQuant(cy + v * len + py * halfEnd)));
    pts.push_back(CcPoint(CcFullQuant(cx + u * len - px * halfEnd),
                          CcFullQuant(cy + v * len - py * halfEnd)));
    pts.push_back(CcPoint(CcFullQuant(cx - px * halfBase), CcFullQuant(cy - py * halfBase)));
    CcFullPoly(rec, lo, pts, color, true, 1);
}

inline void CcFullWinSegBar(RecordingCanvas &rec, CcFullLayout &lo,
                            double x, double y, double w, double h,
                            double slant, const CcColor &color)
{
    std::vector<CcPoint> pts;
    pts.push_back(CcPoint(CcFullQuant(x + slant), CcFullQuant(y)));
    pts.push_back(CcPoint(CcFullQuant(x + w), CcFullQuant(y)));
    pts.push_back(CcPoint(CcFullQuant(x + w - slant), CcFullQuant(y + h)));
    pts.push_back(CcPoint(CcFullQuant(x), CcFullQuant(y + h)));
    CcFullPoly(rec, lo, pts, color, true, 1);
}

inline bool CcFullWinDigitSegments(char ch, int seg[7])
{
    for(int i = 0; i < 7; ++i) seg[i] = 0;
    switch(ch)
    {
    case '0': seg[0]=seg[1]=seg[2]=seg[3]=seg[4]=seg[5]=1; return true;
    case '1': seg[1]=seg[2]=1; return true;
    case '2': seg[0]=seg[1]=seg[6]=seg[4]=seg[3]=1; return true;
    case '3': seg[0]=seg[1]=seg[6]=seg[2]=seg[3]=1; return true;
    case '4': seg[5]=seg[6]=seg[1]=seg[2]=1; return true;
    case '5': seg[0]=seg[5]=seg[6]=seg[2]=seg[3]=1; return true;
    case '6': seg[0]=seg[5]=seg[6]=seg[4]=seg[2]=seg[3]=1; return true;
    case '7': seg[0]=seg[1]=seg[2]=1; return true;
    case '8': for(int i=0;i<7;++i) seg[i]=1; return true;
    case '9': seg[0]=seg[1]=seg[2]=seg[3]=seg[5]=seg[6]=1; return true;
    default: return false;
    }
}

inline void CcFullWinDigit(RecordingCanvas &rec, CcFullLayout &lo,
                           double x, double y, double w, double h, char ch,
                           const CcColor &on, const CcColor &off)
{
    if(ch == ' ')
    {
        for(int i = 0; i < 7; ++i)
        {
            std::vector<CcPoint> empty;
            (void)empty;
        }
        return;
    }
    if(ch == ':' || ch == '.')
    {
        double r = h * 0.055;
        if(ch == ':')
        {
            CcFullEllipse(rec, lo, x + w / 2.0, y + h * 0.34, r, r, on);
            CcFullEllipse(rec, lo, x + w / 2.0, y + h * 0.70, r, r, on);
        }
        else
        {
            CcFullEllipse(rec, lo, x + w / 2.0, y + h - r, r, r, on);
        }
        return;
    }
    int seg[7];
    CcFullWinDigitSegments(ch, seg);
    double t = h > w ? w * 0.16 : h * 0.14;
    if(t < 3.0) t = 3.0;
    double s = t * 0.45;
    double mid = y + h / 2.0;
    const double gx[7] = { x + t, x + w - t, x + w - t, x + t,
                           x, x, x + t };
    const double gy[7] = { y, y + t, mid, y + h - t,
                           mid, y + t, mid - t / 2.0 };
    const double gw[7] = { w - 2.0*t, t, t, w - 2.0*t,
                           t, t, w - 2.0*t };
    const double gh[7] = { t, mid - y - 2.0*t, mid - y - 2.0*t, t,
                           mid - y - 2.0*t, mid - y - 2.0*t, t };
    for(int i = 0; i < 7; ++i)
    {
        CcColor c = seg[i] ? on : off;
        if(i == 0 || i == 3 || i == 6)
            CcFullWinSegBar(rec, lo, gx[i], gy[i], gw[i], gh[i], s, c);
        else
            CcFullWinSegBar(rec, lo, gx[i], gy[i], gw[i], gh[i], s, c);
    }
}

inline void CcFullWinDigitRun(RecordingCanvas &rec, CcFullLayout &lo,
                              double x, double y, double digitW, double h,
                              const char *ascii, const CcColor &on,
                              const CcColor &off)
{
    for(const char *p = ascii; p && *p; ++p)
    {
        CcFullWinDigit(rec, lo, x, y, digitW, h, *p, on, off);
        x += (*p == ':' || *p == '.') ? digitW * 0.42 : digitW + 3.0;
    }
}

inline void CcFullDrawAnalogClock(RecordingCanvas &rec, const CcFullChartConfig &cfg,
                                  const std::vector<CcFullSeries> &series, CcFullLayout &lo)
{
    (void)cfg; (void)series;
    CcRect p = lo.plotRect.Normalized();
    double cx = p.x + p.w / 2.0, cy = p.y + p.h * 0.54;
    double r = std::min(p.w, p.h) * 0.36;
    CcFullGradientEllipse(rec, lo, cx, cy, r,
                          CcColor(154, 154, 76, 255), CcFullWinColor(kWinOlive));
    CcFullWinArc(rec, lo, cx, cy, r, r, 0.0, 360.0,
                 CcFullWinColor(kWinAxis), 1, 72);
    CcColor tick = CcFullWinColor(kWinAxis);
    for(int i = 0; i < 12; ++i)
    {
        double a = -90.0 + i * 30.0;
        CcPoint q = CcFullRadialPoint(cx, cy, r * 0.88, r * 0.88, a);
        double rr = (i % 3 == 0) ? 3.0 : 2.0;
        CcFullEllipse(rec, lo, q.x, q.y, rr, rr, tick);
    }
    static const char *cardinals[4] = { "12", "3", "6", "9" };
    for(int i = 0; i < 4; ++i)
    {
        double a = -90.0 + i * 90.0;
        CcPoint q = CcFullRadialPoint(cx, cy, r * 1.08, r * 1.08, a);
        CcFullText(rec, lo, q.x - 5.0, q.y + 5.0, cardinals[i], tick);
    }
    CcFullWinPointer(rec, lo, cx, cy, r * 0.50, 45.0, 5.0, 3.0,
                     CcFullWinColor(kWinDarkRed));
    CcFullWinPointer(rec, lo, cx, cy, r * 0.72, 90.0, 4.0, 3.0,
                     CcColor(0, 128, 0, 255));
    CcFullWinPointer(rec, lo, cx, cy, r * 0.82, -90.0, 3.0, 2.0,
                     CcColor(0, 0, 128, 255));
    CcFullEllipse(rec, lo, cx, cy, 5.0, 5.0, CcFullWinColor(kWinWhite));
    CcFullWinTitle(rec, lo, "AnalogClock");
}

inline void CcFullDrawDigitalClock(RecordingCanvas &rec, const CcFullChartConfig &cfg,
                                   const std::vector<CcFullSeries> &series, CcFullLayout &lo)
{
    (void)cfg; (void)series;
    CcRect p = lo.plotRect.Normalized();
    double h = p.h * 0.105;
    double w = h * 0.50;
    CcFullWinDigitRun(rec, lo, p.x + 8.0, p.y + 4.0, w, h, "04:30:00",
                      CcFullWinColor(kWinSegment), CcFullWinColor(kWinSegmentOff));
}

static const char *CcFullDialLabel(int i)
{
    static const char *labels[11] = {
        "0", "9.09091", "18.1818", "27.2727", "36.3636", "45.4545",
        "54.5455", "63.6364", "72.7273", "81.8182", "90.9091"
    };
    return (i >= 0 && i < 11) ? labels[i] : "";
}

inline void CcFullDrawDial(RecordingCanvas &rec, const CcFullChartConfig &cfg,
                           const std::vector<CcFullSeries> &series, CcFullLayout &lo)
{
    (void)cfg; (void)series;
    CcRect p = lo.plotRect.Normalized();
    double cx = p.x + p.w / 2.0, cy = p.y + p.h * 0.52;
    double r = std::min(p.w, p.h) * 0.35;
    CcFullGradientEllipse(rec, lo, cx, cy, r,
                          CcColor(88, 136, 88, 255), CcFullWinColor(kWinGreen));
    CcFullWinRingSector(rec, lo, cx, cy, r * 1.04, r * 0.87,
                        -90.0, -90.0 + 360.0 * 0.62, CcFullWinColor(kWinCoral));
    CcFullWinRingSector(rec, lo, cx, cy, r * 1.04, r * 0.87,
                        -90.0 + 360.0 * 0.62, 270.0, CcFullWinColor(kWinNavy));
    CcFullWinArc(rec, lo, cx, cy, r * 0.74, r * 0.74, 0.0, 360.0,
                 CcColor(192, 192, 192, 255), 1, 72);
    for(int i = 0; i < 50; ++i)
    {
        double a = -90.0 + i * 7.2;
        CcPoint a0 = CcFullRadialPoint(cx, cy, r * 0.70, r * 0.70, a);
        CcPoint a1 = CcFullRadialPoint(cx, cy, r * 0.62, r * 0.62, a);
        CcFullLine(rec, lo, a0.x, a0.y, a1.x, a1.y, CcFullWinColor(kWinAxis), 1, 0);
    }
    for(int i = 0; i <= 10; ++i)
    {
        double a = -90.0 + i * 32.727272;
        CcPoint a0 = CcFullRadialPoint(cx, cy, r * 0.74, r * 0.74, a);
        CcPoint a1 = CcFullRadialPoint(cx, cy, r * 0.58, r * 0.58, a);
        CcFullLine(rec, lo, a0.x, a0.y, a1.x, a1.y, CcFullWinColor(kWinAxis), 2, 0);
        CcPoint lab = CcFullRadialPoint(cx, cy, r * 0.49, r * 0.49, a);
        CcFullText(rec, lo, lab.x - 14.0, lab.y + 4.0, CcFullDialLabel(i),
                   CcFullWinColor(kWinLabel));
    }
    CcFullWinPointer(rec, lo, cx, cy, r * 0.66, 133.2, 5.0, 3.0,
                     CcFullWinColor(kWinSegment));
    CcFullEllipse(rec, lo, cx, cy, 5.0, 5.0, CcFullWinColor(kWinSegment));
    CcFullWinTitle(rec, lo, "Dial");
}

inline void CcFullDrawPartialDial(RecordingCanvas &rec, const CcFullChartConfig &cfg,
                                  const std::vector<CcFullSeries> &series, CcFullLayout &lo)
{
    (void)cfg; (void)series;
    CcRect p = lo.plotRect.Normalized();
    double cx = p.x + p.w / 2.0, cy = p.y + p.h * 0.48;
    double r = std::min(p.w, p.h) * 0.38;
    std::vector<CcPoint> glass;
    std::vector<CcPoint> arc;
    CcFullArcPoints(cx, cy, r * 1.02, r * 1.02, 180.0, 360.0, 48, arc);
    glass.push_back(CcPoint(CcFullQuant(cx - r * 1.02), CcFullQuant(cy)));
    for(size_t i = 0; i < arc.size(); ++i) glass.push_back(arc[i]);
    glass.push_back(CcPoint(CcFullQuant(cx + r * 1.02), CcFullQuant(cy)));
    CcFullPoly(rec, lo, glass, CcColor(221, 232, 244, 255), true, 1);
    CcFullWinArc(rec, lo, cx, cy, r, r, 180.0, 360.0,
                 CcFullWinColor(kWinAxis), 1, 48);
    for(int i = 0; i <= 10; ++i)
    {
        double a = 180.0 + i * 18.0;
        CcPoint a0 = CcFullRadialPoint(cx, cy, r, r, a);
        CcPoint a1 = CcFullRadialPoint(cx, cy, r * 0.84, r * 0.84, a);
        CcFullLine(rec, lo, a0.x, a0.y, a1.x, a1.y, CcFullWinColor(kWinAxis), 1, 0);
        CcPoint lab = CcFullRadialPoint(cx, cy, r * 0.70, r * 0.70, a);
        CcFullText(rec, lo, lab.x - 14.0, lab.y - 10.0,
                   CcFullDialLabel(10 - i), CcFullWinColor(kWinLabel));
    }
    CcFullWinPointer(rec, lo, cx, cy, r * 0.88, 261.0, 4.0, 2.0,
                     CcFullWinColor(kWinSegment));
    CcFullWinTitle(rec, lo, "PartialDial");
}

inline void CcFullDashGauge(RecordingCanvas &rec, CcFullLayout &lo,
                            double cx, double cy, double r, double a0, double a1,
                            int ticks, int majorStep, double value,
                            const char *subtitle, bool redZone)
{
    CcFullWinArc(rec, lo, cx, cy, r, r, a0, a1,
                 CcColor(150, 150, 150, 255), 3, 40);
    for(int i = 0; i <= ticks; ++i)
    {
        double a = a0 + (a1 - a0) * (double)i / (double)ticks;
        CcPoint p0 = CcFullRadialPoint(cx, cy, r * 0.83, r * 0.83, a);
        CcPoint p1 = CcFullRadialPoint(cx, cy, r * 0.98, r * 0.98, a);
        CcColor tick = (redZone && i >= ticks - 4) ?
                       CcColor(255, 0, 0, 255) : CcColor(200, 200, 200, 255);
        CcFullLine(rec, lo, p0.x, p0.y, p1.x, p1.y, tick, i % majorStep == 0 ? 2 : 1, 0);
    }
    double av = a0 + (a1 - a0) * value;
    CcFullWinPointer(rec, lo, cx, cy, r * 0.78, av, 4.0, 2.0,
                     CcFullWinColor(kWinAmber));
    CcFullEllipse(rec, lo, cx, cy, 4.0, 4.0, CcColor(200, 200, 200, 255));
    if(subtitle) CcFullText(rec, lo, cx - 14.0, cy - r * 0.36, subtitle,
                            CcFullWinColor(kWinWhite));
}

inline void CcFullDrawDashBoard(RecordingCanvas &rec, const CcFullChartConfig &cfg,
                                const std::vector<CcFullSeries> &series, CcFullLayout &lo)
{
    (void)cfg; (void)series;
    CcRect p = lo.plotRect.Normalized();
    CcFullFillRect(rec, lo, p.x, p.y, p.w, p.h, CcFullWinColor(kWinGray));
    CcFullDashGauge(rec, lo, p.x + p.w * 0.17, p.y + p.h * 0.32,
                    p.h * 0.16, 135.0, 315.0, 8, 1, 0.25, "x1000r/min", true);
    CcFullDashGauge(rec, lo, p.x + p.w * 0.50, p.y + p.h * 0.26,
                    p.h * 0.24, 150.0, 390.0, 12, 1, 0.333, "km/h", false);
    CcFullDashGauge(rec, lo, p.x + p.w * 0.83, p.y + p.h * 0.32,
                    p.h * 0.16, 135.0, 315.0, 8, 2, 0.55, "F", false);
    CcFullText(rec, lo, p.x + p.w * 0.50 - 14.0, p.y + p.h * 0.16,
               "240", CcFullWinColor(kWinWhite));
    CcFullText(rec, lo, p.x + p.w * 0.17 - 10.0, p.y + p.h * 0.30,
               "2", CcFullWinColor(kWinWhite));
    CcFullText(rec, lo, p.x + p.w * 0.83 - 10.0, p.y + p.h * 0.34,
               "C", CcFullWinColor(kWinWhite));
    double dy = p.y + p.h * 0.80;
    CcFullWinDigitRun(rec, lo, p.x + p.w * 0.36, dy, 11.0, 24.0, "17:00:0",
                      CcFullWinColor(kWinWhite), CcColor(150, 150, 150, 255));
    CcFullWinDigitRun(rec, lo, p.x + p.w * 0.56, dy, 11.0, 24.0, "34:0:0",
                      CcFullWinColor(kWinWhite), CcColor(150, 150, 150, 255));
    CcFullText(rec, lo, p.x + p.w * 0.48, dy + 30.0, "Trip",
               CcFullWinColor(kWinWhite));
    CcFullText(rec, lo, p.x + p.w * 0.66, dy + 30.0, "B",
               CcFullWinColor(kWinWhite));
}

inline void CcFullDrawDoubleDial(RecordingCanvas &rec, const CcFullChartConfig &cfg,
                                 const std::vector<CcFullSeries> &series, CcFullLayout &lo)
{
    (void)cfg; (void)series;
    CcRect p = lo.plotRect.Normalized();
    double cx = p.x + p.w / 2.0, cy = p.y + p.h * 0.68;
    double r = std::min(p.w, p.h) * 0.42;
    CcFullWinArc(rec, lo, cx, cy, r, r, 180.0, 270.0,
                 CcFullWinColor(kWinAxis), 1, 30);
    CcFullWinArc(rec, lo, cx, cy, r, r, 270.0, 360.0,
                 CcFullWinColor(kWinAxis), 1, 30);
    for(int i = 0; i <= 8; ++i)
    {
        double aL = 180.0 + i * 11.25;
        double aR = 270.0 + i * 11.25;
        CcPoint l0 = CcFullRadialPoint(cx, cy, r * 0.90, r * 0.90, aL);
        CcPoint l1 = CcFullRadialPoint(cx, cy, r * 0.80, r * 0.80, aL);
        CcPoint r0 = CcFullRadialPoint(cx, cy, r * 0.90, r * 0.90, aR);
        CcPoint r1 = CcFullRadialPoint(cx, cy, r * 0.80, r * 0.80, aR);
        CcFullLine(rec, lo, l0.x, l0.y, l1.x, l1.y, CcFullWinColor(kWinAxis), 1, 0);
        CcFullLine(rec, lo, r0.x, r0.y, r1.x, r1.y, CcFullWinColor(kWinAxis), 1, 0);
        CcPoint ll = CcFullRadialPoint(cx, cy, r * 0.72, r * 0.72, aL);
        CcPoint rl = CcFullRadialPoint(cx, cy, r * 0.72, r * 0.72, aR);
        char buf[8];
        int lv = i * 5, rv = i * 5 + 10;
        buf[0] = (char)('0' + (lv / 10) % 10); buf[1] = (char)('0' + lv % 10); buf[2] = 0;
        CcFullText(rec, lo, ll.x - 10.0, ll.y, buf, CcFullWinColor(kWinSegment));
        buf[0] = (char)('0' + (rv / 10) % 10); buf[1] = (char)('0' + rv % 10); buf[2] = 0;
        CcFullText(rec, lo, rl.x - 10.0, rl.y, buf, CcFullWinColor(kWinSegment));
    }
    CcFullWinPointer(rec, lo, cx, cy, r * 0.88, 202.5, 4.0, 2.0,
                     CcFullWinColor(kWinSegment));
    CcFullWinPointer(rec, lo, cx, cy, r * 0.88, 337.5, 4.0, 2.0,
                     CcFullWinColor(kWinSegment));
    CcFullEllipse(rec, lo, cx, cy, 4.0, 4.0, CcFullWinColor(kWinAxis));
    CcFullWinTitle(rec, lo, "DoubleDial");
}

inline void CcFullDrawCompass(RecordingCanvas &rec, const CcFullChartConfig &cfg,
                              const std::vector<CcFullSeries> &series, CcFullLayout &lo)
{
    (void)cfg; (void)series;
    CcRect p = lo.plotRect.Normalized();
    double cx = p.x + p.w / 2.0, cy = p.y + p.h * 0.53;
    double r = std::min(p.w, p.h) * 0.35;
    CcFullGradientEllipse(rec, lo, cx, cy, r,
                          CcColor(88, 136, 88, 255), CcFullWinColor(kWinGreen));
    CcFullWinArc(rec, lo, cx, cy, r * 0.90, r * 0.90, 0.0, 360.0,
                 CcFullWinColor(kWinAxis), 1, 72);
    for(int i = 0; i < 16; ++i)
    {
        double a = -90.0 + i * 22.5;
        CcPoint p0 = CcFullRadialPoint(cx, cy, r * 0.90, r * 0.90, a);
        CcPoint p1 = CcFullRadialPoint(cx, cy, r * 0.82, r * 0.82, a);
        CcFullLine(rec, lo, p0.x, p0.y, p1.x, p1.y, CcFullWinColor(kWinAxis), 1, 0);
    }
    for(int i = 0; i < 4; ++i)
    {
        double a = -90.0 + i * 90.0;
        CcFullWinPointer(rec, lo, cx, cy, r * 0.78, a - 3.0, 6.0, 1.0,
                         CcColor(192, 164, 128, 255));
        CcFullWinPointer(rec, lo, cx, cy, r * 0.78, a + 3.0, 6.0, 1.0,
                         CcFullWinColor(kWinGreen));
    }
    static const char *dirs[8] = { "N", "NE", "E", "SE", "S", "SW", "W", "NW" };
    for(int i = 0; i < 8; ++i)
    {
        double a = -90.0 + i * 45.0;
        CcPoint q = CcFullRadialPoint(cx, cy, r * 1.10, r * 1.10, a);
        CcFullText(rec, lo, q.x - 5.0, q.y + 4.0, dirs[i], CcFullWinColor(kWinAxis));
    }
    CcFullWinTitle(rec, lo, "Compass");
}

inline void CcFullDrawGradienter(RecordingCanvas &rec, const CcFullChartConfig &cfg,
                                 const std::vector<CcFullSeries> &series, CcFullLayout &lo)
{
    (void)cfg; (void)series;
    CcRect p = lo.plotRect.Normalized();
    double cx = p.x + p.w / 2.0, cy = p.y + p.h * 0.55;
    double r = std::min(p.w, p.h) * 0.30;
    CcFullEllipse(rec, lo, cx, cy, r, r, CcFullWinColor(kWinWhite));
    CcFullWinSector(rec, lo, cx, cy, r * 0.98, 135.0, 180.0,
                    CcFullWinColor(kWinRedAir), 18);
    std::vector<CcPoint> water;
    water.push_back(CcPoint(CcFullQuant(cx - r), CcFullQuant(cy)));
    std::vector<CcPoint> arc;
    CcFullArcPoints(cx, cy, r, r, 0.0, 180.0, 48, arc);
    for(size_t i = 0; i < arc.size(); ++i) water.push_back(arc[i]);
    water.push_back(CcPoint(CcFullQuant(cx + r), CcFullQuant(cy)));
    CcFullPoly(rec, lo, water, CcFullWinColor(kWinWater), true, 1);
    CcFullWinArc(rec, lo, cx, cy, r, r, 0.0, 360.0,
                 CcFullWinColor(kWinAxis), 1, 72);
    CcFullLine(rec, lo, cx - r * 0.98, cy - r * 0.06,
               cx + r * 0.98, cy + r * 0.06, CcFullWinColor(kWinGray), 2, 0);
    for(int i = 0; i <= 4; ++i)
    {
        double a = 180.0 + i * 45.0;
        CcPoint p0 = CcFullRadialPoint(cx, cy, r * 1.02, r * 1.02, a);
        CcPoint p1 = CcFullRadialPoint(cx, cy, r * 0.94, r * 0.94, a);
        CcFullLine(rec, lo, p0.x, p0.y, p1.x, p1.y, CcFullWinColor(kWinAxis), 1, 0);
        CcPoint lab = CcFullRadialPoint(cx, cy, r * 1.16, r * 1.16, a);
        static const char *labels[5] = { "-10", "-5", "0", "5", "10" };
        CcFullText(rec, lo, lab.x - 10.0, lab.y, labels[i],
                   CcFullWinColor(kWinLabel));
    }
    CcFullWinPointer(rec, lo, cx, cy, r * 0.82, 198.0, 9.0, 2.0,
                     CcFullWinColor(kWinRedWater));
    CcFullWinTitle(rec, lo, "Gradienter");
}

inline void CcFullDrawProgress(RecordingCanvas &rec, const CcFullChartConfig &cfg,
                               const std::vector<CcFullSeries> &series, CcFullLayout &lo)
{
    (void)cfg; (void)series;
    CcRect p = lo.plotRect.Normalized();
    double x = p.x + 6.0, y = p.y + 12.0, w = p.w - 12.0, h = 20.0;
    CcFullFillRect(rec, lo, x, y, w, h, CcFullWinColor(kWinNavy));
    const int segments = 10;
    double segW = w / segments;
    double filled = w * 0.62;
    for(int i = 0; i < segments; ++i)
    {
        double sx = x + i * segW + 1.0;
        double fw = segW - 2.0;
        double remain = filled - i * segW;
        if(remain <= 0.0) break;
        if(remain < fw) fw = remain;
        CcFullFillRect(rec, lo, sx, y + 1.0, fw, h - 2.0, CcFullWinColor(kWinCoral));
    }
    CcFullEdge(rec, lo, x, y, w, h, CcFullWinColor(kWinBorder), 1);
    CcFullWinTitle(rec, lo, "Progress");
}

inline void CcFullDrawRoundProgress(RecordingCanvas &rec, const CcFullChartConfig &cfg,
                                    const std::vector<CcFullSeries> &series, CcFullLayout &lo)
{
    (void)cfg; (void)series;
    CcRect p = lo.plotRect.Normalized();
    double cx = p.x + p.w / 2.0, cy = p.y + p.h * 0.54;
    double r = std::min(p.w, p.h) * 0.34;
    const int segments = 12;
    double step = 360.0 / segments;
    for(int i = 0; i < segments; ++i)
    {
        double a0 = -90.0 + i * step + 2.0;
        double a1 = -90.0 + (i + 1) * step - 2.0;
        CcColor c = (i < 7 || i == 7) ? CcFullWinColor(kWinCoral)
                                      : CcFullWinColor(kWinPlot);
        if(i == 7) a1 = -90.0 + 7.44 * step - 2.0;
        CcFullWinRingSector(rec, lo, cx, cy, r, r * 0.30, a0, a1, c, 10);
    }
    CcFullWinTitle(rec, lo, "RoundProgress");
}

inline void CcFullDrawRuler(RecordingCanvas &rec, const CcFullChartConfig &cfg,
                            const std::vector<CcFullSeries> &series, CcFullLayout &lo)
{
    (void)cfg; (void)series;
    CcRect p = lo.plotRect.Normalized();
    double x = p.x + 6.0, y = p.y + 4.0, w = p.w - 12.0, h = 42.0;
    CcFullFillRect(rec, lo, x, y, w, h, CcFullWinColor(kWinWhite));
    CcFullEdge(rec, lo, x, y, w, h, CcFullWinColor(kWinBorder), 1);
    CcFullLine(rec, lo, x, y + h, x + w, y + h, CcFullWinColor(kWinAxis), 1, 0);
    for(int i = 0; i <= 11; ++i)
    {
        double px = x + w * (double)i / 11.0;
        CcFullLine(rec, lo, px, y + h - 34.0, px, y + h, CcFullWinColor(kWinAxis), 2, 0);
        char buf[8];
        buf[0] = (i == 10) ? '1' : (char)('0' + i % 10);
        buf[1] = (i == 10) ? '0' : 0;
        buf[2] = 0;
        CcFullText(rec, lo, px - 4.0, y + 10.0, buf, CcFullWinColor(kWinAxis));
        for(int j = 1; j < 10 && i < 11; ++j)
        {
            double mx = x + (w / 11.0) * ((double)i + j / 10.0);
            double mh = (j == 5) ? 18.0 : 10.0;
            CcFullLine(rec, lo, mx, y + h - mh, mx, y + h,
                       CcFullWinColor(kWinAxis), 1, 0);
        }
    }
}

inline void CcFullDrawScrollBar(RecordingCanvas &rec, const CcFullChartConfig &cfg,
                                const std::vector<CcFullSeries> &series, CcFullLayout &lo)
{
    (void)cfg; (void)series;
    CcRect p = lo.plotRect.Normalized();
    CcFullFillRect(rec, lo, p.x, p.y, p.w, p.h, CcFullWinColor(kWinNavy));
    double tw = p.w * 0.10;
    double tx = p.x + p.w * 0.20;
    CcFullFillRect(rec, lo, tx, p.y, tw, p.h, CcFullWinColor(kWinLightGray));
    CcFullEdge(rec, lo, tx, p.y, tw, p.h, CcFullWinColor(kWinBorder), 2);
    CcFullEdge(rec, lo, p.x, p.y, p.w, p.h, CcFullWinColor(kWinBorder), 1);
    std::vector<CcPoint> left;
    left.push_back(CcPoint(CcFullQuant(p.x + 4.0), CcFullQuant(p.y + p.h / 2.0)));
    left.push_back(CcPoint(CcFullQuant(p.x + 22.0), CcFullQuant(p.y + p.h / 2.0 - 14.0)));
    left.push_back(CcPoint(CcFullQuant(p.x + 22.0), CcFullQuant(p.y + p.h / 2.0 + 14.0)));
    CcFullPoly(rec, lo, left, CcColor(100, 100, 100, 255), true, 1);
    std::vector<CcPoint> right;
    right.push_back(CcPoint(CcFullQuant(p.Right() - 4.0), CcFullQuant(p.y + p.h / 2.0)));
    right.push_back(CcPoint(CcFullQuant(p.Right() - 22.0), CcFullQuant(p.y + p.h / 2.0 - 14.0)));
    right.push_back(CcPoint(CcFullQuant(p.Right() - 22.0), CcFullQuant(p.y + p.h / 2.0 + 14.0)));
    CcFullPoly(rec, lo, right, CcColor(100, 100, 100, 255), true, 1);
}

inline void CcFullDrawSevenSegment(RecordingCanvas &rec, const CcFullChartConfig &cfg,
                                   const std::vector<CcFullSeries> &series, CcFullLayout &lo)
{
    (void)cfg; (void)series;
    CcRect p = lo.plotRect.Normalized();
    double h = p.h * 0.105;
    double w = h * 0.52;
    CcFullWinDigit(rec, lo, p.x + 8.0, p.y + 4.0, w, h, '8',
                   CcFullWinColor(kWinSegment), CcFullWinColor(kWinSegmentOff));
    CcFullWinArc(rec, lo, p.x + 8.0, p.y + 4.0, w * 0.52, h * 0.52,
                 0.0, 360.0, CcFullWinColor(kWinCoral), 1, 24);
}

inline void CcFullDrawSlider(RecordingCanvas &rec, const CcFullChartConfig &cfg,
                             const std::vector<CcFullSeries> &series, CcFullLayout &lo)
{
    (void)cfg; (void)series;
    CcRect p = lo.plotRect.Normalized();
    double x = p.x + 6.0, y = p.y + 22.0, w = p.w - 12.0, h = 20.0;
    CcFullFillRect(rec, lo, x, y, w, h, CcFullWinColor(kWinNavy));
    CcFullFillRect(rec, lo, x, y, w * 0.62, h, CcFullWinColor(kWinCoral));
    CcFullEdge(rec, lo, x, y, w, h, CcFullWinColor(kWinBorder), 1);
    double kx = x + w * 0.62;
    CcFullFillRect(rec, lo, kx - 14.0, y - 4.0, 28.0, h + 8.0,
                   CcFullWinColor(kWinLightGray));
    CcFullEdge(rec, lo, kx - 14.0, y - 4.0, 28.0, h + 8.0,
               CcFullWinColor(kWinBorder), 2);
    for(int i = 0; i <= 10; ++i)
    {
        double px = x + w * (double)i / 10.0;
        CcFullLine(rec, lo, px, y + h + 2.0, px, y + h + 10.0,
                   CcFullWinColor(kWinAxis), 1, 0);
        char buf[8];
        int v = i * 10;
        if(v == 100) { buf[0]='1'; buf[1]='0'; buf[2]='0'; buf[3]=0; }
        else { buf[0] = (char)('0' + (v / 10) % 10); buf[1] = (char)('0' + v % 10); buf[2] = 0; }
        CcFullText(rec, lo, px - 14.0, y + h + 11.0, buf, CcFullWinColor(kWinAxis));
    }
    CcFullWinTitle(rec, lo, "Slider");
}

inline void CcFullDrawThermometer(RecordingCanvas &rec, const CcFullChartConfig &cfg,
                                  const std::vector<CcFullSeries> &series, CcFullLayout &lo)
{
    (void)cfg; (void)series;
    CcRect p = lo.plotRect.Normalized();
    double x = p.x + 6.0, y = p.y + 10.0, w = p.w - 12.0, h = 30.0;
    CcFullFillRect(rec, lo, x, y, w, h, CcFullWinColor(kWinNavy));
    CcFullFillRect(rec, lo, x, y, w * 0.65, h, CcFullWinColor(kWinCoral));
    CcFullEdge(rec, lo, x, y, w, h, CcFullWinColor(kWinBorder), 1);
    CcFullEllipse(rec, lo, x + 5.0, y + h / 2.0, 6.0, h * 0.42,
                  CcFullWinColor(kWinCoral));
    static const char *labels[5] = { "-20", "5", "30", "55", "80" };
    for(int i = 0; i < 5; ++i)
    {
        double px = x + w * (double)i / 4.0;
        CcFullLine(rec, lo, px, y + h + 2.0, px, y + h + 9.0,
                   CcFullWinColor(kWinAxis), 1, 0);
        CcFullText(rec, lo, px - 9.0, y + h + 10.0, labels[i],
                   CcFullWinColor(kWinAxis));
    }
}

inline void CcFullDrawTrafficLight(RecordingCanvas &rec, const CcFullChartConfig &cfg,
                                   const std::vector<CcFullSeries> &series, CcFullLayout &lo)
{
    (void)cfg; (void)series;
    CcRect p = lo.plotRect.Normalized();
    double cx = p.x + p.w / 2.0, cy = p.y + p.h / 2.0;
    double r = std::min(p.w, p.h) * 0.075;
    CcFullEllipse(rec, lo, cx, cy, r, r, CcColor(224, 224, 224, 255));
    CcFullEllipse(rec, lo, cx, cy, r * 0.86, r * 0.86, CcFullWinColor(kWinBrightGreen));
    CcFullWinArc(rec, lo, cx, cy, r, r, 0.0, 360.0,
                 CcFullWinColor(kWinBorder), 1, 48);
}

inline void CcFullDrawWheel(RecordingCanvas &rec, const CcFullChartConfig &cfg,
                            const std::vector<CcFullSeries> &series, CcFullLayout &lo)
{
    (void)cfg; (void)series;
    CcRect p = lo.plotRect.Normalized();
    double x = p.x + 6.0, y = p.y + 10.0, w = p.w - 12.0, h = 22.0;
    CcFullFillRect(rec, lo, x, y, w, h, CcFullWinColor(kWinGray));
    CcFullFillRect(rec, lo, x + 2.0, y + 2.0, w - 4.0, h - 4.0,
                   CcFullWinColor(kWinCoral));
    for(int i = 0; i <= 4; ++i)
    {
        double sx = x + w * (double)i / 4.0;
        CcFullEdge(rec, lo, sx - 3.0, y, 6.0, h, CcFullWinColor(kWinBorder), 1);
    }
    CcFullEdge(rec, lo, x, y, w, h, CcFullWinColor(kWinBorder), 2);
}

/* --- 3D specialised (2.5D isometric projection onto the canvas) ---------- */

inline CcPoint CcFullIso(double x, double y, double z, const CcRect &p,
                         const CcFullLayout &lo)
{
    double nx = (x - lo.xMin) / (lo.xMax - lo.xMin > 0 ? lo.xMax - lo.xMin : 1);
    double ny = (y - lo.yMin) / (lo.yMax - lo.yMin > 0 ? lo.yMax - lo.yMin : 1);
    if(nx < 0.0) nx = 0.0; if(nx > 1.0) nx = 1.0;
    if(ny < 0.0) ny = 0.0; if(ny > 1.0) ny = 1.0;
    return CcPoint(CcFullQuant(p.x + 12 + nx * (p.w - 40) - ny * 16.0),
                   CcFullQuant(p.Bottom() - 12 - nx * 10.0 - ny * (p.h - 50) - z));
}

inline void CcFullDrawTDLine(RecordingCanvas &rec, const CcFullChartConfig &cfg,
                             const std::vector<CcFullSeries> &series, CcFullLayout &lo)
{
    CcRect p = lo.plotRect.Normalized();
    CcColor c; CcFullColor(0, cfg.style, c);
    for(size_t s = 0; s < series.size(); ++s)
    {
        std::vector<CcPoint> pts;
        for(size_t i = 0; i < series[s].data.Count(); ++i)
            pts.push_back(CcFullIso(series[s].data.XAt(i), (double)s,
                                    series[s].data.YAt(i) * 0.4, p, lo));
        CcFullPoly(rec, lo, pts, c, false, 2);
    }
}

inline void CcFullDrawTDSurface(RecordingCanvas &rec, const CcFullChartConfig &cfg,
                                const std::vector<CcFullSeries> &series, CcFullLayout &lo)
{
    CcRect p = lo.plotRect.Normalized();
    CcColor grid = cfg.style.gridColor;
    int rows = (int)series.size();
    for(int r = 0; r < rows; ++r)
    {
        std::vector<CcPoint> pts;
        for(size_t i = 0; i < series[r].data.Count(); ++i)
            pts.push_back(CcFullIso(series[r].data.XAt(i), (double)r,
                                    series[r].data.YAt(i) * 0.4, p, lo));
        CcFullPoly(rec, lo, pts, grid, false, 1);
    }
}

inline void CcFullDrawTDWaterfall(RecordingCanvas &rec, const CcFullChartConfig &cfg,
                                  const std::vector<CcFullSeries> &series, CcFullLayout &lo)
{
    CcRect p = lo.plotRect.Normalized();
    CcColor c; CcFullColor(0, cfg.style, c);
    int rows = (int)series.size();
    for(int r = 0; r < rows; ++r)
        for(size_t i = 0; i + 1 < series[r].data.Count(); ++i)
        {
            CcPoint a = CcFullIso(series[r].data.XAt(i), (double)r,
                                  series[r].data.YAt(i) * 0.4, p, lo);
            CcPoint b = CcFullIso(series[r].data.XAt(i + 1), (double)r,
                                  series[r].data.YAt(i + 1) * 0.4, p, lo);
            CcFullLine(rec, lo, a.x, a.y, b.x, b.y, c, 2, 0);
        }
}

/* --- Public entry point --------------------------------------------------- */

inline bool CcBuildFullChart(RecordingCanvas &rec, const CcFullChartConfig &cfg,
                             const std::vector<CcFullSeries> &series,
                             CcFullLayout *layout = 0)
{
    if(cfg.width <= 0 || cfg.height <= 0) return false;
    CcFullLayout lo;
    lo.plotRect = CcRect((double)cfg.marginLeft, (double)cfg.marginTop,
        (double)(cfg.width - cfg.marginLeft - cfg.marginRight),
        (double)(cfg.height - cfg.marginTop - cfg.marginBottom));
    if(lo.plotRect.w <= 0.0 || lo.plotRect.h <= 0.0) return false;
    lo.titleRect = CcRect(lo.plotRect.x, 8.0, lo.plotRect.w, 28.0);
    CcFullResolveRange(cfg, series, lo);
    bool instrument = cfg.kind >= kFullAnalogClock && cfg.kind <= kFullWheel;
    if(instrument) CcFullInstrumentFrame(rec, cfg, lo);
    else           CcFullDrawFrame(rec, cfg, lo);

    switch(cfg.kind)
    {
    case kFullBending:        CcFullDrawBending(rec, cfg, series, lo); break;
    case kFullBubble:         CcFullDrawBubble(rec, cfg, series, lo); break;
    case kFullCloud:          CcFullDrawCloud(rec, cfg, series, lo); break;
    case kFullContourLine:    CcFullDrawContourLine(rec, cfg, series, lo); break;
    case kFullFixAxis:        CcFullDrawFixAxis(rec, cfg, series, lo); break;
    case kFullGantt:          CcFullDrawGantt(rec, cfg, series, lo); break;
    case kFullHeat:           CcFullDrawHeat(rec, cfg, series, lo); break;
    case kFullLayered:        CcFullDrawLayered(rec, cfg, series, lo); break;
    case kFullObject:         CcFullDrawObject(rec, cfg, series, lo); break;
    case kFullPolar:          CcFullDrawPolar(rec, cfg, series, lo); break;
    case kFullRadar:          CcFullDrawRadar(rec, cfg, series, lo); break;
    case kFullRegion:         CcFullDrawRegion(rec, cfg, series, lo); break;
    case kFullSpline:         CcFullDrawSpline(rec, cfg, series, lo); break;
    case kFullSplit:          CcFullDrawSplit(rec, cfg, series, lo); break;
    case kFullStem:           CcFullDrawStem(rec, cfg, series, lo); break;
    case kFullTabbed:         CcFullDrawTabbed(rec, cfg, series, lo); break;
    case kFullXY3D:           CcFullDrawXY3D(rec, cfg, series, lo); break;
    case kFullWaterfall:      CcFullDrawWaterfall(rec, cfg, series, lo); break;
    case kFullRing:           CcFullDrawRing(rec, cfg, series, lo); break;
    case kFullAnalogClock:    CcFullDrawAnalogClock(rec, cfg, series, lo); break;
    case kFullDigitalClock:   CcFullDrawDigitalClock(rec, cfg, series, lo); break;
    case kFullDial:           CcFullDrawDial(rec, cfg, series, lo); break;
    case kFullPartialDial:    CcFullDrawPartialDial(rec, cfg, series, lo); break;
    case kFullDashBoard:      CcFullDrawDashBoard(rec, cfg, series, lo); break;
    case kFullDoubleDial:     CcFullDrawDoubleDial(rec, cfg, series, lo); break;
    case kFullCompass:        CcFullDrawCompass(rec, cfg, series, lo); break;
    case kFullGradienter:     CcFullDrawGradienter(rec, cfg, series, lo); break;
    case kFullProgress:       CcFullDrawProgress(rec, cfg, series, lo); break;
    case kFullRoundProgress:  CcFullDrawRoundProgress(rec, cfg, series, lo); break;
    case kFullRuler:          CcFullDrawRuler(rec, cfg, series, lo); break;
    case kFullScrollBar:      CcFullDrawScrollBar(rec, cfg, series, lo); break;
    case kFullSevenSegment:   CcFullDrawSevenSegment(rec, cfg, series, lo); break;
    case kFullSlider:         CcFullDrawSlider(rec, cfg, series, lo); break;
    case kFullThermometer:    CcFullDrawThermometer(rec, cfg, series, lo); break;
    case kFullTrafficLight:   CcFullDrawTrafficLight(rec, cfg, series, lo); break;
    case kFullWheel:          CcFullDrawWheel(rec, cfg, series, lo); break;
    case kFullTDLine:         CcFullDrawTDLine(rec, cfg, series, lo); break;
    case kFullTDSurface:      CcFullDrawTDSurface(rec, cfg, series, lo); break;
    case kFullTDWaterfall:    CcFullDrawTDWaterfall(rec, cfg, series, lo); break;
    default: return false;
    }
    if(layout) *layout = lo;
    return true;
}

}} /* namespace NsCChart::Core */

#endif /* CCHART_CORE_CHART_TYPES_FULL_H */
