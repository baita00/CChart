#ifndef CCHART_CORE_CHART_ORCHESTRATION_H
#define CCHART_CORE_CHART_ORCHESTRATION_H

/* CChartCore P5e - basic chart orchestration (XY / Line / Bar).
 *
 * This header turns (data + style + axis configuration) into a deterministic
 * DrawCommand stream.  It is header-only so nothing is added to
 * cchartcore.lib and the P0-P5d byte parity gates stay frozen.
 *
 * Scope (PoC, NOT full CChart parity):
 *   - plot types: XY (points + line), Line, Bar
 *   - plot furniture: title, axis titles, major/minor ticks, grid, legend,
 *     plot border, data-area clip
 *   - no log axes, no secondary axes, no smooth curves, no interaction,
 *     no dialogs, no 3D, no GDI+ antialiasing
 *
 * Alignment contract with the shipped library:
 *   - tick positions come from TickMathCore::ComputeNiceTicks, the P1
 *     bit-exact mirror of PlotUtility.cpp (snapshot diff=0 vs Plotu.lib)
 *   - data -> client mapping mirrors RangeCore::ToClient (P0/P1)
 *   - tick label text uses an integer-only formatter, so the same value
 *     renders byte-identically under MSVC and GCC
 *   - structural parity means command sequence / tick values / legend / curve
 *     geometry agree, NOT raster pixel equality with the route-2 GDI image
 *
 * Pure ASCII.  No platform types.  No virtual calls.  No global state.
 */
#include "CoreTypes.h"
#include "DataSeriesCore.h"
#include "DrawCommand.h"
#include "TickMathCore.h"
#include "RangeCore.h"
#include <cmath>
#include <cstdio>
#include <vector>

namespace NsCChart { namespace Core {

/* --- Public configuration PODs ------------------------------------------- */

enum CcPlotKind
{
    kPlotLine = 0, /* connected polyline only                       */
    kPlotXY   = 1, /* connected polyline + per-point markers        */
    kPlotBar  = 2  /* one filled rect per point, from the baseline  */
};

struct CcChartStyle
{
    CcColor background;
    CcColor plotBackground;
    CcColor axisColor;
    CcColor gridColor;
    CcColor textColor;
    CcColor seriesColor[8];
    int     seriesColorCount;
    int     lineWidth;
    int     markerRadius;
    int     gridStyle;       /* pen style passed to kDrawLine */
    bool    showGrid;
    bool    showLegend;
    bool    showBorder;
    bool    showTitle;
    int     tickTarget;      /* preferred major tick count per axis */

    CcChartStyle()
        : background(255, 255, 255, 255),
          plotBackground(250, 250, 252, 255),
          axisColor(40, 40, 40, 255),
          gridColor(210, 214, 220, 255),
          textColor(20, 20, 20, 255),
          seriesColorCount(6), lineWidth(2), markerRadius(3),
          gridStyle(2), showGrid(true), showLegend(true),
          showBorder(true), showTitle(true), tickTarget(5)
    {
        seriesColor[0] = CcColor(200,  40,  40, 255);
        seriesColor[1] = CcColor( 40,  90, 200, 255);
        seriesColor[2] = CcColor( 40, 160,  90, 255);
        seriesColor[3] = CcColor(190, 130,  30, 255);
        seriesColor[4] = CcColor(130,  60, 170, 255);
        seriesColor[5] = CcColor( 30, 160, 170, 255);
        for(int i = 6; i < 8; ++i) seriesColor[i] = CcColor(80, 80, 80, 255);
    }
};

struct CcChartSeries
{
    CcString       name;   /* UTF-32 legend label */
    DataSeriesCore data;
    CcChartSeries() {}
    CcChartSeries(const CcString &n) : name(n) {}
};

struct CcChartConfig
{
    int         width, height;
    int         marginLeft, marginTop, marginRight, marginBottom;
    CcString    title;
    CcString    xTitle;
    CcString    yTitle;
    CcPlotKind  kind;
    CcChartStyle style;

    CcChartConfig()
        : width(640), height(480),
          marginLeft(64), marginTop(48), marginRight(28), marginBottom(52),
          kind(kPlotLine) {}
};

/* Computed geometry + the exact tick values used to build the stream.
 * Everything here is observable and can be asserted without a raster backend. */
struct CcChartLayout
{
    CcRect plotRect;
    CcRect titleRect;
    CcRect legendRect;
    std::vector<double> xMajor, yMajor;
    std::vector<double> xMinor, yMinor;
    double xMin, xMax, yMin, yMax;
    double xStep, yStep;
    int    textCount;
    int    dataVertexCount;

    CcChartLayout()
        : xMin(0), xMax(1), yMin(0), yMax(1),
          xStep(0), yStep(0), textCount(0), dataVertexCount(0) {}
};

/* --- Deterministic helpers ------------------------------------------------ */

/* Mirror of RangeCore::ToClient, inlined here so the header stands alone.
 * y is flipped: larger data y is higher on screen (smaller client y). */
inline CcPoint CcChartToClient(double x, double y, const CcRect &plot,
                               double xMin, double xMax,
                               double yMin, double yMax)
{
    CcRect r = plot.Normalized();
    double sx = xMax - xMin;
    double sy = yMax - yMin;
    double px = r.x, py = r.y + r.h;
    if(sx > 0.0 && r.w > 0.0) px = r.x + (x - xMin) / sx * r.w;
    if(sy > 0.0 && r.h > 0.0) py = r.y + r.h - (y - yMin) / sy * r.h;
    return CcPoint(px, py);
}

/* Integer-only double -> UTF-32 label.  No locale, no printf float conversion.
 * decimals is derived from the nice step so 0.2 / 2.5 / 25 / 250 all render
 * with the minimum digits that uniquely identify the tick. */
inline int CcTickDecimals(double step)
{
    if(!(step > 0.0) || !std::isfinite(step)) return 0;
    double s = step;
    int d = 0;
    while(d < 9 && std::fabs(s - std::floor(s + 0.5)) > 1e-9)
    {
        s *= 10.0;
        ++d;
    }
    return d > 6 ? 6 : d;
}

inline CcString CcFormatTick(double value, double step)
{
    const int dec = CcTickDecimals(step);
    double scale = 1.0;
    for(int i = 0; i < dec; ++i) scale *= 10.0;

    /* Work in integer domain; ticks are exact multiples of a nice step. */
    double scaled = value * scale;
    long long iv = (long long)(scaled >= 0.0 ? std::floor(scaled + 0.5)
                                             : std::ceil(scaled - 0.5));
    bool neg = iv < 0;
    unsigned long long mag = neg ? (unsigned long long)(-iv)
                                 : (unsigned long long)iv;

    char digits[32];
    int nd = 0;
    if(mag == 0) { digits[nd++] = '0'; }
    else
    {
        while(mag > 0) { digits[nd++] = (char)('0' + (int)(mag % 10)); mag /= 10; }
    }

    CcString out;
    if(neg) out.push_back(U'-');
    for(int i = nd - 1; i >= 0; --i)
    {
        if(dec > 0 && i == nd - 1 - dec) out.push_back(U'.');
        out.push_back((char32_t)digits[i]);
    }
    if(dec > 0 && nd <= dec)
    {
        if(neg) { /* insert 0 before the decimal point for -0.x */ }
        /* Pad leading zeros so 0.2 does not become ".2". */
        CcString padded;
        int p = 0;
        if(neg) { padded.push_back(U'-'); ++p; }
        padded.push_back(U'0');
        padded.push_back(U'.');
        for(int z = nd; z < dec; ++z) padded.push_back(U'0');
        for(size_t k = (size_t)p; k < out.size(); ++k) padded.push_back(out[k]);
        out = padded;
    }
    return out;
}

inline void CcAppendAscii(CcString &dst, const char *src)
{
    for(const char *p = src; *p; ++p) dst.push_back((char32_t)(unsigned char)*p);
}

/* Major + minor tick value lists from the P1-verified nice algorithm.
 * tickMin/tickMax are the aligned axis bounds; nTicks = intervals - 1. */
inline void CcAxisTicks(double dataMin, double dataMax, int target,
                        std::vector<double> &major, std::vector<double> &minor,
                        double &axisMin, double &axisMax, double &step)
{
    major.clear();
    minor.clear();
    CcTickFrame f = TickMathCore::ComputeNiceTicks(dataMin, dataMax, target);
    step = f.step;
    if(!(step > 0.0))
    {
        axisMin = dataMin; axisMax = dataMax;
        return;
    }
    axisMin = f.tickMin;
    axisMax = f.tickMax;
    const double eps = step * 1e-9;
    const int count = f.nTicks + 2; /* intervals + 1 */
    for(int i = 0; i < count && (int)major.size() < 10002; ++i)
    {
        double v = f.tickMin + (double)i * step;
        if(v >= f.tickMin - eps && v <= f.tickMax + eps) major.push_back(v);
    }
    const double sub = step / (double)(f.nMinor > 0 ? f.nMinor : 5);
    for(double v = f.tickMin; v <= f.tickMax + eps && minor.size() < 50002; v += sub)
    {
        bool onMajor = false;
        for(size_t i = 0; i < major.size(); ++i)
            if(std::fabs(v - major[i]) <= eps) { onMajor = true; break; }
        if(!onMajor) minor.push_back(v);
    }
}

/* --- Main orchestration entry -------------------------------------------- */

/* Emit the full chart into a recorder.  Returns false for degenerate input.
 * The recorder can be replayed into RecordingCanvas (structural check) or any
 * platform ICanvas (GdiCanvas / CairoCanvas) for raster evidence. */
inline bool CcBuildChart(RecordingCanvas &rec,
                         const CcChartConfig &cfg,
                         const std::vector<CcChartSeries> &series,
                         CcChartLayout *layout = 0)
{
    if(cfg.width <= 0 || cfg.height <= 0) return false;
    if(series.empty()) return false;

    CcChartLayout lo;
    lo.plotRect = CcRect((double)cfg.marginLeft, (double)cfg.marginTop,
        (double)(cfg.width - cfg.marginLeft - cfg.marginRight),
        (double)(cfg.height - cfg.marginTop - cfg.marginBottom));
    if(lo.plotRect.w <= 0.0 || lo.plotRect.h <= 0.0) return false;
    lo.titleRect = CcRect(lo.plotRect.x, 8.0, lo.plotRect.w, 28.0);

    /* 1. Aggregate data ranges from every non-empty series. */
    double dmin[2] = {0.0, 0.0}, dmax[2] = {1.0, 1.0};
    bool have = false;
    int totalPoints = 0;
    for(size_t s = 0; s < series.size(); ++s)
    {
        CcChartSeries sy = series[s];
        if(sy.data.Count() <= 0) continue;
        totalPoints += sy.data.Count();
        double xl, xh, yl, yh;
        sy.data.GetXRange(xl, xh);
        sy.data.GetYRange(yl, yh);
        if(!have) { dmin[0] = xl; dmax[0] = xh; dmin[1] = yl; dmax[1] = yh; have = true; }
        else
        {
            if(xl < dmin[0]) dmin[0] = xl;
            if(xh > dmax[0]) dmax[0] = xh;
            if(yl < dmin[1]) dmin[1] = yl;
            if(yh > dmax[1]) dmax[1] = yh;
        }
    }
    if(!have && cfg.kind != kPlotBar) return false;
    if(!have) { dmin[0] = 0.0; dmax[0] = 1.0; dmin[1] = 0.0; dmax[1] = 1.0; }

    /* Degenerate single-value range: expand symmetrically before ticks. */
    for(int d = 0; d < 2; ++d)
    {
        if(!(dmax[d] > dmin[d]))
        {
            double c = dmin[d];
            double pad = (c == 0.0) ? 1.0 : (c > 0.0 ? c * 0.5 : -c * 0.5);
            dmin[d] = c - pad; dmax[d] = c + pad;
        }
    }

    CcAxisTicks(dmin[0], dmax[0], cfg.style.tickTarget,
                lo.xMajor, lo.xMinor, lo.xMin, lo.xMax, lo.xStep);
    CcAxisTicks(dmin[1], dmax[1], cfg.style.tickTarget,
                lo.yMajor, lo.yMinor, lo.yMin, lo.yMax, lo.yStep);
    lo.dataVertexCount = totalPoints;
    if(layout) *layout = lo;

    const CcColor &axis = cfg.style.axisColor;
    const CcColor &grid = cfg.style.gridColor;
    const CcColor &text = cfg.style.textColor;
    const CcRect &p = lo.plotRect;

    /* 2. Background and plot frame. */
    rec.Clear(cfg.style.background);
    rec.FillRect(p, cfg.style.plotBackground);
    if(cfg.style.showBorder)
        rec.RectEdge(p, axis, 1, 0);

    /* 3. Grid (minor first, major second so major wins visually). */
    if(cfg.style.showGrid)
    {
        for(size_t i = 0; i < lo.xMinor.size(); ++i)
        {
            CcPoint a = CcChartToClient(lo.xMinor[i], lo.yMin, p,
                                        lo.xMin, lo.xMax, lo.yMin, lo.yMax);
            rec.Line(CcPoint(a.x, p.y), CcPoint(a.x, p.y + p.h),
                     grid, 1, cfg.style.gridStyle);
        }
        for(size_t i = 0; i < lo.yMinor.size(); ++i)
        {
            CcPoint a = CcChartToClient(lo.xMin, lo.yMinor[i], p,
                                        lo.xMin, lo.xMax, lo.yMin, lo.yMax);
            rec.Line(CcPoint(p.x, a.y), CcPoint(p.x + p.w, a.y),
                     grid, 1, cfg.style.gridStyle);
        }
        for(size_t i = 0; i < lo.xMajor.size(); ++i)
        {
            CcPoint a = CcChartToClient(lo.xMajor[i], lo.yMin, p,
                                        lo.xMin, lo.xMax, lo.yMin, lo.yMax);
            rec.Line(CcPoint(a.x, p.y), CcPoint(a.x, p.y + p.h),
                     grid, 1, cfg.style.gridStyle);
        }
        for(size_t i = 0; i < lo.yMajor.size(); ++i)
        {
            CcPoint a = CcChartToClient(lo.xMin, lo.yMajor[i], p,
                                        lo.xMin, lo.xMax, lo.yMin, lo.yMax);
            rec.Line(CcPoint(p.x, a.y), CcPoint(p.x + p.w, a.y),
                     grid, 1, cfg.style.gridStyle);
        }
    }

    /* 4. Axes, tick marks and tick labels. */
    rec.Line(CcPoint(p.x, p.y + p.h), CcPoint(p.x + p.w, p.y + p.h), axis, 1, 0);
    rec.Line(CcPoint(p.x, p.y), CcPoint(p.x, p.y + p.h), axis, 1, 0);

    int labelCount = 0;
    for(size_t i = 0; i < lo.xMajor.size(); ++i)
    {
        CcPoint a = CcChartToClient(lo.xMajor[i], lo.yMin, p,
                                    lo.xMin, lo.xMax, lo.yMin, lo.yMax);
        rec.Line(CcPoint(a.x, p.y + p.h), CcPoint(a.x, p.y + p.h + 5), axis, 1, 0);
        CcString lab = CcFormatTick(lo.xMajor[i], lo.xStep);
        rec.Text(CcPoint(a.x - 6.0 * (double)lab.size(), p.y + p.h + 8),
                 lab.c_str(), (int)lab.size(), 0, 0, text);
        ++labelCount;
    }
    for(size_t i = 0; i < lo.yMajor.size(); ++i)
    {
        CcPoint a = CcChartToClient(lo.xMin, lo.yMajor[i], p,
                                    lo.xMin, lo.xMax, lo.yMin, lo.yMax);
        rec.Line(CcPoint(p.x - 5, a.y), CcPoint(p.x, a.y), axis, 1, 0);
        CcString lab = CcFormatTick(lo.yMajor[i], lo.yStep);
        rec.Text(CcPoint(p.x - 8.0 - 6.0 * (double)lab.size(), a.y - 6),
                 lab.c_str(), (int)lab.size(), 0, 0, text);
        ++labelCount;
    }

    /* 5. Title + axis titles. */
    if(cfg.style.showTitle && !cfg.title.empty())
        rec.Text(CcPoint(p.x + p.w * 0.35, p.y - 30), cfg.title.c_str(),
                 (int)cfg.title.size(), 0, 0, text), ++labelCount;
    if(!cfg.xTitle.empty())
        rec.Text(CcPoint(p.x + p.w * 0.40, p.y + p.h + 30), cfg.xTitle.c_str(),
                 (int)cfg.xTitle.size(), 0, 0, text), ++labelCount;
    if(!cfg.yTitle.empty())
        rec.Text(CcPoint(p.x - 52, p.y - 32), cfg.yTitle.c_str(),
                 (int)cfg.yTitle.size(), 0, 0, text), ++labelCount;

    /* 6. Data series, clipped to the plot rectangle. */
    rec.PushClipRect(p);
    for(size_t s = 0; s < series.size(); ++s)
    {
        const CcChartSeries &sy = series[s];
        if(sy.data.Count() <= 0) continue;
        CcColor col = cfg.style.seriesColor[s % cfg.style.seriesColorCount];
        if(cfg.kind == kPlotBar)
        {
            CcPoint zero = CcChartToClient(lo.xMin, 0.0, p,
                                           lo.xMin, lo.xMax, lo.yMin, lo.yMax);
            if(zero.y < p.y) zero.y = p.y;
            if(zero.y > p.y + p.h) zero.y = p.y + p.h;
            /* Grouped bars: split each x slot across the visible series so
               series A/B do not overlap (overlap was a real P5e PoC defect
               found by visual inspection of the Cairo evidence). */
            int seriesCount = 0;
            for(size_t k = 0; k < series.size(); ++k)
                if(series[k].data.Count() > 0) ++seriesCount;
            if(seriesCount < 1) seriesCount = 1;
            double groupSlot = p.w / (double)(sy.data.Count() > 0 ? sy.data.Count() : 1);
            double bw = groupSlot * 0.72 / (double)seriesCount;
            int visibleIndex = 0;
            for(size_t k = 0; k < s; ++k)
                if(series[k].data.Count() > 0) ++visibleIndex;
            for(int i = 0; i < sy.data.Count(); ++i)
            {
                CcPoint q = CcChartToClient(sy.data.XAt(i), sy.data.YAt(i), p,
                                            lo.xMin, lo.xMax, lo.yMin, lo.yMax);
                double groupLeft = p.x + (double)i * groupSlot
                                 + groupSlot * 0.14;
                double left = groupLeft + (double)visibleIndex * bw;
                CcRect bar(left, q.y, bw, zero.y - q.y);
                rec.FillRect(bar.Normalized(), col);
            }
        }
        else
        {
            std::vector<CcPoint> pts;
            pts.reserve((size_t)sy.data.Count());
            for(int i = 0; i < sy.data.Count(); ++i)
                pts.push_back(CcChartToClient(sy.data.XAt(i), sy.data.YAt(i), p,
                                              lo.xMin, lo.xMax, lo.yMin, lo.yMax));
            rec.Polyline(pts.empty() ? 0 : &pts[0], (int)pts.size(),
                         col, cfg.style.lineWidth, 0);
            if(cfg.kind == kPlotXY)
            {
                for(size_t i = 0; i < pts.size(); ++i)
                {
                    double r = (double)cfg.style.markerRadius;
                    rec.FillEllipse(CcRect(pts[i].x - r, pts[i].y - r, 2 * r, 2 * r), col);
                }
            }
        }
    }
    rec.PopClip();

    /* 7. Legend (top-right inside plot). */
    if(cfg.style.showLegend && !series.empty())
    {
        const int rows = (int)series.size() > 8 ? 8 : (int)series.size();
        const double lw = 112.0, lh = 18.0;
        CcRect lr(p.x + p.w - lw - 8, p.y + 8, lw, lh * (double)rows + 8);
        lo.legendRect = lr;
        rec.RectEdge(lr, axis, 1, 0);
        for(int i = 0; i < rows; ++i)
        {
            CcColor col = cfg.style.seriesColor[i % cfg.style.seriesColorCount];
            double cy = lr.y + 4 + lh * (double)i;
            rec.FillRect(CcRect(lr.x + 6, cy + 3, 10, 8), col);
            const CcString &nm = series[i].name;
            if(!nm.empty())
                rec.Text(CcPoint(lr.x + 22, cy + 11), nm.c_str(), (int)nm.size(),
                         0, 0, text), ++labelCount;
        }
    }
    else
    {
        lo.legendRect = CcRect(0, 0, 0, 0);
    }

    lo.textCount = labelCount;
    if(layout) *layout = lo;
    return true;
}

/* Stable structural fingerprint: command type/geometry/colour/text.
 * Used for deterministic and cross-backend structural comparison. */
inline unsigned CcCommandStreamHash(const std::vector<DrawCommand> &cmds)
{
    unsigned h = 2166136261u;
    for(size_t i = 0; i < cmds.size(); ++i)
    {
        const DrawCommand &c = cmds[i];
        const int fields[5] = { c.type, c.width, c.style, c.fontId,
                                (int)c.points.size() };
        for(int k = 0; k < 5; ++k) { h ^= (unsigned)fields[k]; h *= 16777619u; }
        const double geo[8] = { c.rect.x, c.rect.y, c.rect.w, c.rect.h,
                                c.p1.x, c.p1.y, c.pos.x, c.pos.y };
        for(int k = 0; k < 8; ++k)
        {
            /* Quantise to 1/1024 px so FP noise cannot change the hash. */
            long long q = (long long)std::floor(geo[k] * 1024.0 + 0.5);
            unsigned lo = (unsigned)(q & 0xFFFFFFFFULL);
            unsigned hi = (unsigned)((q >> 32) & 0xFFFFFFFFULL);
            h ^= lo; h *= 16777619u; h ^= hi; h *= 16777619u;
        }
        const unsigned char col[4] = { c.color.r, c.color.g, c.color.b, c.color.a };
        for(int k = 0; k < 4; ++k) { h ^= col[k]; h *= 16777619u; }
        for(size_t k = 0; k < c.text.size(); ++k)
        { h ^= (unsigned)c.text[k]; h *= 16777619u; }
        for(size_t k = 0; k < c.points.size(); ++k)
        {
            long long qx = (long long)std::floor(c.points[k].x * 1024.0 + 0.5);
            long long qy = (long long)std::floor(c.points[k].y * 1024.0 + 0.5);
            h ^= (unsigned)(qx & 0xFFFFFFFFULL); h *= 16777619u;
            h ^= (unsigned)(qy & 0xFFFFFFFFULL); h *= 16777619u;
        }
    }
    return h;
}

}} /* namespace NsCChart::Core */

#endif /* CCHART_CORE_CHART_ORCHESTRATION_H */
