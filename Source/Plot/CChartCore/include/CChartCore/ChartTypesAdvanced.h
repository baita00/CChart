#ifndef CCHART_CORE_CHART_TYPES_ADVANCED_H
#define CCHART_CORE_CHART_TYPES_ADVANCED_H

/* CChartCore post-release - contour and box-and-whisker chart types.
 *
 * Separate from ChartTypesExtended.h so its eight frozen type hashes are
 * untouched.  A new enum and a new entry point are used; no CcPlotKind or
 * CcExtendedPlotKind value is changed.  Nothing here links into cchartcore.lib.
 *
 * Contour input convention: each series is one row of a regular scalar grid;
 * series[i].data.XAt(j) is the grid x, series[s].data.YAt(j) is z, and the
 * series order supplies y.  Marching squares is evaluated on the grid with a
 * fixed set of levels derived from the data min/max, so output is fully
 * deterministic across compilers (no RNG, no runtime trig).
 *
 * Box-plot input convention: each series supplies one sample group; its
 * data.YAt(j) values feed a deterministic five-number summary using sorted
 * order statistics (linear interpolation between neighbours).
 *
 * Pure ASCII.  No platform headers, no virtual calls, no global state.
 */
#include "CChartCore/ChartTypesExtended.h"
#include <algorithm>
#include <cmath>
#include <vector>

namespace NsCChart { namespace Core {

enum CcAdvancedPlotKind
{
    kAdvContour = 0,
    kAdvBoxPlot = 1
};

struct CcAdvancedChartConfig
{
    int width, height;
    int marginLeft, marginTop, marginRight, marginBottom;
    CcString title;
    CcString xTitle;
    CcString yTitle;
    CcAdvancedPlotKind kind;
    CcChartStyle style;
    int contourLevels;      /* number of iso levels, clamped to [2,16] */
    double boxWidthRatio;   /* box width as fraction of category slot    */

    CcAdvancedChartConfig()
        : width(800), height(600),
          marginLeft(76), marginTop(50), marginRight(72), marginBottom(62),
          kind(kAdvContour), contourLevels(6), boxWidthRatio(0.55) {}
};

struct CcAdvancedLayout
{
    CcRect plotRect;
    CcRect titleRect;
    CcRect legendRect;
    std::vector<double> xMajor, yMajor;
    std::vector<double> xMinor, yMinor;
    double xMin, xMax, yMin, yMax, xStep, yStep;
    int textCount;
    int segmentCount;   /* contour segments or box primitives                */

    CcAdvancedLayout()
        : xMin(0), xMax(1), yMin(0), yMax(1), xStep(0), yStep(0),
          textCount(0), segmentCount(0) {}
};

/* --- deterministic helpers ------------------------------------------------ */

inline double CcAdvQuantile(const std::vector<double> &sorted, double p)
{
    if(sorted.empty()) return 0.0;
    if(sorted.size() == 1) return sorted[0];
    const double pos = p * (double)(sorted.size() - 1);
    const int lo = (int)std::floor(pos);
    const int hi = (int)std::ceil(pos);
    if(lo == hi) return sorted[(std::size_t)lo];
    const double t = pos - lo;
    return sorted[(std::size_t)lo] * (1.0 - t) + sorted[(std::size_t)hi] * t;
}

inline int CcAdvCaseIndex(double tl, double tr, double br, double bl, double level)
{
    int code = 0;
    if(tl >= level) code |= 1;
    if(tr >= level) code |= 2;
    if(br >= level) code |= 4;
    if(bl >= level) code |= 8;
    return code;
}

inline CcPoint CcAdvInterp(const CcPoint &a, const CcPoint &b,
                           double va, double vb, double level)
{
    const double den = vb - va;
    const double t = den == 0.0 ? 0.5 : (level - va) / den;
    return CcPoint(a.x + (b.x - a.x) * t, a.y + (b.y - a.y) * t);
}

inline CcPoint CcAdvMap(double x, double y, const CcRect &p,
                        const CcAdvancedLayout &lo)
{
    const double sx = (lo.xMax > lo.xMin) ? p.w / (lo.xMax - lo.xMin) : 0.0;
    const double sy = (lo.yMax > lo.yMin) ? p.h / (lo.yMax - lo.yMin) : 0.0;
    return CcPoint(p.x + (x - lo.xMin) * sx, p.y + p.h - (y - lo.yMin) * sy);
}

/* --- local frame drawing --------------------------------------------------- */

inline void CcAdvDrawFrame(RecordingCanvas &rec,
                           const CcAdvancedChartConfig &cfg,
                           CcAdvancedLayout &lo, int &textCount)
{
    const CcColor &axis = cfg.style.axisColor;
    const CcColor &grid = cfg.style.gridColor;
    const CcColor &text = cfg.style.textColor;
    const CcRect &p = lo.plotRect;

    if(!cfg.title.empty())
    {
        rec.Text(CcPoint(p.x, 16.0), cfg.title.c_str(), (int)cfg.title.size(),
                 0, 0, text);
        ++textCount;
    }
    rec.FillRect(p, CcColor(255, 255, 255, 255));
    rec.RectEdge(p, axis, 1, 0);

    for(size_t i = 0; i < lo.xMajor.size(); ++i)
    {
        const double xv = CcAdvMap(lo.xMajor[i], 0.0, p, lo).x;
        rec.Line(CcPoint(xv, p.y), CcPoint(xv, p.y + p.h), grid, 1, 0);
        const CcString s = CcFormatTick(lo.xMajor[i], lo.xStep);
        rec.Text(CcPoint(xv - 6.0, p.y + p.h + 6.0), s.c_str(), (int)s.size(),
                 0, 0, text);
        ++textCount;
    }
    for(size_t i = 0; i < lo.yMajor.size(); ++i)
    {
        const double yv = CcAdvMap(0.0, lo.yMajor[i], p, lo).y;
        rec.Line(CcPoint(p.x, yv), CcPoint(p.x + p.w, yv), grid, 1, 0);
        const CcString s = CcFormatTick(lo.yMajor[i], lo.yStep);
        rec.Text(CcPoint(p.x - 40.0, yv - 6.0), s.c_str(), (int)s.size(),
                 0, 0, text);
        ++textCount;
    }
}

/* --- contour builder ------------------------------------------------------ */

inline bool CcAdvBuildContour(RecordingCanvas &rec,
                              const CcAdvancedChartConfig &cfg,
                              const std::vector<CcExtendedSeries> &series,
                              CcAdvancedLayout &lo, int &textCount)
{
    const int rows = (int)series.size();
    if(rows < 2) return false;
    int cols = series[0].data.Count();
    if(cols < 2) return false;
    for(int r = 1; r < rows; ++r)
        if(series[r].data.Count() != cols) return false;

    double zmin = 0.0, zmax = 0.0;
    double xmin = 0.0, xmax = 1.0;
    bool have = false;
    for(int r = 0; r < rows; ++r)
    {
        for(int c = 0; c < cols; ++c)
        {
            const double z = series[r].data.YAt(c);
            const double x = series[r].data.XAt(c);
            if(!std::isfinite(z) || !std::isfinite(x)) continue;
            if(!have) { zmin = zmax = z; xmin = xmax = x; have = true; }
            else
            {
                if(z < zmin) zmin = z;
                if(z > zmax) zmax = z;
                if(x < xmin) xmin = x;
                if(x > xmax) xmax = x;
            }
        }
    }
    if(!have || zmax <= zmin) return false;

    const double ymin = 0.0, ymax = (double)(rows - 1);
    CcAxisTicks(xmin, xmax, cfg.style.tickTarget,
                lo.xMajor, lo.xMinor, lo.xMin, lo.xMax, lo.xStep);
    CcAxisTicks(ymin, ymax, cfg.style.tickTarget,
                lo.yMajor, lo.yMinor, lo.yMin, lo.yMax, lo.yStep);
    CcAdvDrawFrame(rec, cfg, lo, textCount);

    int levels = cfg.contourLevels;
    if(levels < 2) levels = 2;
    if(levels > 16) levels = 16;

    const CcRect &p = lo.plotRect;
    rec.PushClipRect(p);
    for(int li = 0; li < levels; ++li)
    {
        const double level = zmin + (zmax - zmin) * ((double)li + 1.0) / ((double)levels + 1.0);
        const CcColor col = cfg.style.seriesColor[li % cfg.style.seriesColorCount];
        for(int r = 0; r < rows - 1; ++r)
        {
            for(int c = 0; c < cols - 1; ++c)
            {
                const double ztl = series[r].data.YAt(c);
                const double ztr = series[r].data.YAt(c + 1);
                const double zbr = series[r + 1].data.YAt(c + 1);
                const double zbl = series[r + 1].data.YAt(c);
                const int code = CcAdvCaseIndex(ztl, ztr, zbr, zbl, level);
                if(code == 0 || code == 15) continue;

                const CcPoint ptl = CcAdvMap(series[r].data.XAt(c), (double)r, p, lo);
                const CcPoint ptr = CcAdvMap(series[r].data.XAt(c + 1), (double)r, p, lo);
                const CcPoint pbr = CcAdvMap(series[r + 1].data.XAt(c + 1), (double)(r + 1), p, lo);
                const CcPoint pbl = CcAdvMap(series[r + 1].data.XAt(c), (double)(r + 1), p, lo);

                std::vector<CcPoint> cuts;
                /* Both sides of each test must be normalised to 0/1.  Using
                 * the raw (code & 2/4/8) masks yields 0/2/4/8, which never
                 * equals the 0/1 right side and produced spurious cross-cell
                 * segments. */
                if(!!(code & 1) != !!(code & 2)) cuts.push_back(CcAdvInterp(ptl, ptr, ztl, ztr, level));
                if(!!(code & 2) != !!(code & 4)) cuts.push_back(CcAdvInterp(ptr, pbr, ztr, zbr, level));
                if(!!(code & 4) != !!(code & 8)) cuts.push_back(CcAdvInterp(pbr, pbl, zbr, zbl, level));
                if(!!(code & 8) != !!(code & 1)) cuts.push_back(CcAdvInterp(pbl, ptl, zbl, ztl, level));
                if(cuts.size() < 2) continue;
                rec.Line(cuts[0], cuts[1], col, cfg.style.lineWidth, 0);
                ++lo.segmentCount;
                if(cuts.size() == 4)
                {
                    rec.Line(cuts[2], cuts[3], col, cfg.style.lineWidth, 0);
                    ++lo.segmentCount;
                }
            }
        }
    }
    rec.PopClip();
    return true;
}

/* --- box plot builder ----------------------------------------------------- */

inline bool CcAdvBuildBoxPlot(RecordingCanvas &rec,
                              const CcAdvancedChartConfig &cfg,
                              const std::vector<CcExtendedSeries> &series,
                              CcAdvancedLayout &lo, int &textCount)
{
    if(series.empty()) return false;
    const int groups = (int)series.size();
    double vmin = 0.0, vmax = 0.0;
    bool have = false;
    std::vector<std::vector<double> > samples(groups);
    for(int g = 0; g < groups; ++g)
    {
        const int n = series[g].data.Count();
        for(int i = 0; i < n; ++i)
        {
            const double v = series[g].data.YAt(i);
            if(!std::isfinite(v)) continue;
            samples[g].push_back(v);
            if(!have) { vmin = vmax = v; have = true; }
            else { if(v < vmin) vmin = v; if(v > vmax) vmax = v; }
        }
        if(!samples[g].empty()) std::sort(samples[g].begin(), samples[g].end());
    }
    if(!have || vmax <= vmin) return false;

    const double xmin = 0.5, xmax = (double)groups + 0.5;
    CcAxisTicks(xmin, xmax, cfg.style.tickTarget,
                lo.xMajor, lo.xMinor, lo.xMin, lo.xMax, lo.xStep);
    CcAxisTicks(vmin, vmax, cfg.style.tickTarget,
                lo.yMajor, lo.yMinor, lo.yMin, lo.yMax, lo.yStep);
    CcAdvDrawFrame(rec, cfg, lo, textCount);

    const CcRect &p = lo.plotRect;
    const double slot = p.w / (double)groups;
    double bw = slot * cfg.boxWidthRatio;
    if(bw < 2.0) bw = 2.0;
    const CcColor &axis = cfg.style.axisColor;

    rec.PushClipRect(p);
    for(int g = 0; g < groups; ++g)
    {
        if(samples[g].empty()) continue;
        const double q1 = CcAdvQuantile(samples[g], 0.25);
        const double med = CcAdvQuantile(samples[g], 0.50);
        const double q3 = CcAdvQuantile(samples[g], 0.75);
        const double loV = samples[g].front();
        const double hiV = samples[g].back();
        const double cx = xmin + (double)g + 1.0;

        const CcPoint pl = CcAdvMap(cx - bw / (2.0 * slot), loV, p, lo);
        const CcPoint ph = CcAdvMap(cx - bw / (2.0 * slot), hiV, p, lo);
        rec.Line(pl, ph, axis, 1, 0);
        ++lo.segmentCount;

        const CcPoint capL = CcAdvMap(cx - bw / (2.0 * slot), loV, p, lo);
        const CcPoint capR = CcAdvMap(cx + bw / (2.0 * slot), loV, p, lo);
        const CcPoint capH = CcAdvMap(cx + bw / (2.0 * slot), hiV, p, lo);
        const CcPoint capHL = CcAdvMap(cx - bw / (2.0 * slot), hiV, p, lo);
        rec.Line(capL, capR, axis, 1, 0);
        rec.Line(capHL, capH, axis, 1, 0);
        lo.segmentCount += 2;

        const CcPoint boxTL = CcAdvMap(cx - bw / (2.0 * slot), q3, p, lo);
        const CcPoint boxBR = CcAdvMap(cx + bw / (2.0 * slot), q1, p, lo);
        const CcColor col = cfg.style.seriesColor[g % cfg.style.seriesColorCount];
        rec.FillRect(CcRect(boxTL.x, boxTL.y, boxBR.x - boxTL.x,
                            boxBR.y - boxTL.y).Normalized(), col);
        rec.RectEdge(CcRect(boxTL.x, boxTL.y, boxBR.x - boxTL.x,
                            boxBR.y - boxTL.y).Normalized(), axis, 1, 0);

        const CcPoint m1 = CcAdvMap(cx - bw / (2.0 * slot), med, p, lo);
        const CcPoint m2 = CcAdvMap(cx + bw / (2.0 * slot), med, p, lo);
        rec.Line(m1, m2, axis, 2, 0);
        ++lo.segmentCount;
    }
    rec.PopClip();

    /* x category labels */
    for(int g = 0; g < groups; ++g)
    {
        const CcString &nm = series[g].name;
        if(nm.empty()) continue;
        const double cx = xmin + (double)g + 1.0;
        const CcPoint cp = CcAdvMap(cx, lo.yMin, p, lo);
        rec.Text(CcPoint(cp.x - 6.0, cp.y + 14.0), nm.c_str(), (int)nm.size(),
                 0, 0, cfg.style.textColor);
        ++textCount;
    }
    return true;
}

/* Main entry.  Returns false for degenerate input. */
inline bool CcBuildAdvancedChart(RecordingCanvas &rec,
                                 const CcAdvancedChartConfig &cfg,
                                 const std::vector<CcExtendedSeries> &series,
                                 CcAdvancedLayout *layout = 0)
{
    if(cfg.width <= 0 || cfg.height <= 0 || series.empty()) return false;
    CcAdvancedLayout lo;
    lo.plotRect = CcRect((double)cfg.marginLeft, (double)cfg.marginTop,
        (double)(cfg.width - cfg.marginLeft - cfg.marginRight),
        (double)(cfg.height - cfg.marginTop - cfg.marginBottom));
    if(lo.plotRect.w <= 0.0 || lo.plotRect.h <= 0.0) return false;
    lo.titleRect = CcRect(lo.plotRect.x, 8.0, lo.plotRect.w, 28.0);

    int textCount = 0;
    bool ok = false;
    if(cfg.kind == kAdvContour)
        ok = CcAdvBuildContour(rec, cfg, series, lo, textCount);
    else if(cfg.kind == kAdvBoxPlot)
        ok = CcAdvBuildBoxPlot(rec, cfg, series, lo, textCount);

    lo.textCount = textCount;
    if(layout) *layout = lo;
    return ok;
}

}} /* namespace NsCChart::Core */

#endif /* CCHART_CORE_CHART_TYPES_ADVANCED_H */
