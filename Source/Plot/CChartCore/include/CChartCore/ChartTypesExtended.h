#ifndef CCHART_CORE_CHART_TYPES_EXTENDED_H
#define CCHART_CORE_CHART_TYPES_EXTENDED_H

/* CChartCore P5e extension - additional chart types.
 *
 * This header is intentionally separate from ChartOrchestration.h.
 * CcPlotKind and CcBuildChart are frozen by the P5e hashes
 * 69313DB4 / 9562C9C4 / 77FC3D2A, so every extended type uses a new enum and
 * a new entry point.  Nothing here is linked into cchartcore.lib.
 *
 * Covered types:
 *   - pie chart (deterministic fixed-trigonometry sector polygons)
 *   - area chart
 *   - step chart
 *   - histogram
 *   - smoothed line chart (deterministic Catmull-Rom sampling)
 *   - error-bar chart
 *   - log-axis XY chart
 *   - secondary-axis chart
 *
 * Pure ASCII.  No platform headers, no virtual calls, no global state.
 */
#include "CChartCore/ChartOrchestration.h"
#include <cmath>
#include <cstdio>
#include <vector>

namespace NsCChart { namespace Core {

enum CcExtendedPlotKind
{
    kExtPie = 0,
    kExtArea = 1,
    kExtStep = 2,
    kExtHistogram = 3,
    kExtSmooth = 4,
    kExtErrorBars = 5,
    kExtLogXY = 6,
    kExtSecondaryAxis = 7
};

struct CcExtendedSeries
{
    CcString       name;
    DataSeriesCore data;
    /* Optional positive/negative error magnitudes, one entry per data point.
       A missing entry is treated as zero. */
    std::vector<double> errors;
    /* Optional right-hand-axis data for kExtSecondaryAxis. */
    DataSeriesCore secondary;

    CcExtendedSeries() {}
    CcExtendedSeries(const CcString &n) : name(n) {}
};

struct CcExtendedChartConfig
{
    int         width, height;
    int         marginLeft, marginTop, marginRight, marginBottom;
    CcString    title;
    CcString    xTitle;
    CcString    yTitle;
    CcString    y2Title;
    CcExtendedPlotKind kind;
    CcChartStyle style;
    bool        logX;
    bool        logY;
    int         histogramBins;

    CcExtendedChartConfig()
        : width(800), height(600),
          marginLeft(76), marginTop(50), marginRight(72), marginBottom(62),
          kind(kExtSmooth), logX(false), logY(false), histogramBins(8) {}
};

struct CcExtendedLayout
{
    CcRect plotRect;
    CcRect titleRect;
    CcRect legendRect;
    std::vector<double> xMajor, yMajor;
    std::vector<double> xMinor, yMinor;
    std::vector<double> y2Major, y2Minor;
    double xMin, xMax, yMin, yMax, xStep, yStep;
    double y2Min, y2Max, y2Step;
    int textCount;
    int dataVertexCount;

    CcExtendedLayout()
        : xMin(0), xMax(1), yMin(0), yMax(1), xStep(0), yStep(0),
          y2Min(0), y2Max(1), y2Step(0),
          textCount(0), dataVertexCount(0) {}
};

/* --- Deterministic formatting helpers ------------------------------------ */

inline CcString CcExtFormatInt(long long value)
{
    bool neg = value < 0;
    unsigned long long mag = neg ? (unsigned long long)(-value)
                                 : (unsigned long long)value;
    char digits[32];
    int n = 0;
    if(mag == 0) digits[n++] = '0';
    while(mag > 0) { digits[n++] = (char)('0' + (int)(mag % 10)); mag /= 10; }
    CcString out;
    if(neg) out.push_back(U'-');
    for(int i = n - 1; i >= 0; --i) out.push_back((char32_t)digits[i]);
    return out;
}

inline CcString CcExtFormatAxis(double value, double step, bool logAxis)
{
    if(!logAxis) return CcFormatTick(value, step);
    long long exponent = (long long)(value >= 0.0 ? std::floor(value + 0.5)
                                                 : std::ceil(value - 0.5));
    CcString out;
    CcAppendAscii(out, "10^");
    CcString e = CcExtFormatInt(exponent);
    out.append(e);
    return out;
}

inline double CcExtCoordinate(double value, bool logAxis)
{
    if(!logAxis) return value;
    const double floorValue = 1e-12;
    return std::log10(value > floorValue ? value : floorValue);
}

inline void CcExtExpandRange(double &lo, double &hi)
{
    if(hi > lo) return;
    double c = lo;
    double pad = (c == 0.0) ? 1.0 : (c > 0.0 ? c * 0.5 : -c * 0.5);
    lo = c - pad;
    hi = c + pad;
}

/* Fixed cos/sin table for 0..90 degrees in 6-degree steps.  Interpolation is
 * explicit and compiler-independent, avoiding runtime sin/cos byte drift. */
static const double kCcExtTrig[16][2] =
{
    { 1, 0 },
    { 0.99452189536827329, 0.10452846326765347 },
    { 0.97814760073380569, 0.20791169081775934 },
    { 0.95105651629515353, 0.3090169943749474 },
    { 0.91354545764260087, 0.40673664307580021 },
    { 0.86602540378443871, 0.49999999999999994 },
    { 0.80901699437494745, 0.58778525229247314 },
    { 0.74314482547739424, 0.66913060635885824 },
    { 0.66913060635885824, 0.74314482547739424 },
    { 0.58778525229247314, 0.80901699437494745 },
    { 0.50000000000000011, 0.8660254037844386 },
    { 0.40673664307580021, 0.91354545764260087 },
    { 0.30901699437494745, 0.95105651629515353 },
    { 0.20791169081775945, 0.97814760073380558 },
    { 0.10452846326765346, 0.99452189536827329 },
    { 6.123233995736766e-17, 1 }
};

inline void CcExtUnitVector(double degrees, double &cx, double &sy)
{
    double a = degrees;
    while(a < 0.0) a += 360.0;
    while(a >= 360.0) a -= 360.0;

    double base = 0.0;
    double sc = 1.0, ss = 1.0;
    if(a <= 90.0) { base = a; }
    else if(a <= 180.0) { base = 180.0 - a; sc = -1.0; }
    else if(a <= 270.0) { base = a - 180.0; sc = -1.0; ss = -1.0; }
    else { base = 360.0 - a; ss = -1.0; }

    double idx = base / 6.0;
    int i = (int)std::floor(idx);
    if(i < 0) i = 0;
    if(i > 15) i = 15;
    int j = i + 1;
    if(j > 15) j = 15;
    double t = idx - (double)i;
    if(t < 0.0) t = 0.0;
    if(t > 1.0) t = 1.0;
    double c = kCcExtTrig[i][0] * (1.0 - t) + kCcExtTrig[j][0] * t;
    double s = kCcExtTrig[i][1] * (1.0 - t) + kCcExtTrig[j][1] * t;
    cx = sc * c;
    sy = ss * s;
}

/* --- Geometry helpers ---------------------------------------------------- */

inline CcPoint CcExtMap(double x, double y, const CcRect &plot,
                        const CcExtendedLayout &lo, bool logX, bool logY)
{
    return CcChartToClient(CcExtCoordinate(x, logX),
                           CcExtCoordinate(y, logY),
                           plot, lo.xMin, lo.xMax, lo.yMin, lo.yMax);
}

inline CcPoint CcExtMapSecondary(double x, double y, const CcRect &plot,
                                 const CcExtendedLayout &lo, bool logX)
{
    return CcChartToClient(CcExtCoordinate(x, logX), y,
                           plot, lo.xMin, lo.xMax, lo.y2Min, lo.y2Max);
}

inline void CcExtDrawPolyline(RecordingCanvas &rec,
                              const std::vector<CcPoint> &pts,
                              const CcColor &color, int width)
{
    if(pts.empty()) return;
    rec.Polyline(&pts[0], (int)pts.size(), color, width, 0);
}

inline std::vector<CcPoint> CcExtSmoothPoints(const std::vector<CcPoint> &src,
                                              int steps)
{
    std::vector<CcPoint> out;
    if(src.empty()) return out;
    if(src.size() < 3 || steps < 2)
    {
        out = src;
        return out;
    }
    if(steps > 16) steps = 16;
    out.reserve((src.size() - 1) * (size_t)steps + 1);
    for(size_t i = 0; i + 1 < src.size(); ++i)
    {
        const CcPoint &p0 = src[i == 0 ? 0 : i - 1];
        const CcPoint &p1 = src[i];
        const CcPoint &p2 = src[i + 1];
        const CcPoint &p3 = src[i + 2 >= src.size() ? src.size() - 1 : i + 2];
        for(int k = 0; k < steps; ++k)
        {
            double t = (double)k / (double)steps;
            double t2 = t * t;
            double t3 = t2 * t;
            double c0 = -0.5 * t3 + t2 - 0.5 * t;
            double c1 = 1.5 * t3 - 2.5 * t2 + 1.0;
            double c2 = -1.5 * t3 + 2.0 * t2 + 0.5 * t;
            double c3 = 0.5 * t3 - 0.5 * t2;
            out.push_back(CcPoint(p0.x * c0 + p1.x * c1 + p2.x * c2 + p3.x * c3,
                                  p0.y * c0 + p1.y * c1 + p2.y * c2 + p3.y * c3));
        }
    }
    out.push_back(src[src.size() - 1]);
    return out;
}

inline std::vector<CcPoint> CcExtStepPoints(const std::vector<CcPoint> &src)
{
    std::vector<CcPoint> out;
    if(src.empty()) return out;
    out.push_back(src[0]);
    for(size_t i = 1; i < src.size(); ++i)
    {
        out.push_back(CcPoint(src[i - 1].x, src[i].y));
        out.push_back(src[i]);
    }
    return out;
}

/* --- Chart furniture ----------------------------------------------------- */

inline void CcExtDrawFrame(RecordingCanvas &rec,
                           const CcExtendedChartConfig &cfg,
                           const CcExtendedLayout &lo,
                           int &textCount,
                           bool logX, bool logY, bool showY2)
{
    const CcColor &axis = cfg.style.axisColor;
    const CcColor &grid = cfg.style.gridColor;
    const CcColor &text = cfg.style.textColor;
    const CcRect &p = lo.plotRect;

    rec.Clear(cfg.style.background);
    rec.FillRect(p, cfg.style.plotBackground);
    if(cfg.style.showBorder) rec.RectEdge(p, axis, 1, 0);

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

    rec.Line(CcPoint(p.x, p.y + p.h), CcPoint(p.x + p.w, p.y + p.h), axis, 1, 0);
    rec.Line(CcPoint(p.x, p.y), CcPoint(p.x, p.y + p.h), axis, 1, 0);
    if(showY2)
        rec.Line(CcPoint(p.x + p.w, p.y), CcPoint(p.x + p.w, p.y + p.h),
                 axis, 1, 0);

    for(size_t i = 0; i < lo.xMajor.size(); ++i)
    {
        CcPoint a = CcChartToClient(lo.xMajor[i], lo.yMin, p,
                                    lo.xMin, lo.xMax, lo.yMin, lo.yMax);
        rec.Line(CcPoint(a.x, p.y + p.h), CcPoint(a.x, p.y + p.h + 5), axis, 1, 0);
        CcString lab = CcExtFormatAxis(lo.xMajor[i], lo.xStep, logX);
        rec.Text(CcPoint(a.x - 3.0 * (double)lab.size(), p.y + p.h + 8),
                 lab.c_str(), (int)lab.size(), 0, 0, text);
        ++textCount;
    }
    for(size_t i = 0; i < lo.yMajor.size(); ++i)
    {
        CcPoint a = CcChartToClient(lo.xMin, lo.yMajor[i], p,
                                    lo.xMin, lo.xMax, lo.yMin, lo.yMax);
        rec.Line(CcPoint(p.x - 5, a.y), CcPoint(p.x, a.y), axis, 1, 0);
        CcString lab = CcExtFormatAxis(lo.yMajor[i], lo.yStep, logY);
        rec.Text(CcPoint(p.x - 8.0 - 6.0 * (double)lab.size(), a.y - 6),
                 lab.c_str(), (int)lab.size(), 0, 0, text);
        ++textCount;
    }
    if(showY2)
    {
        for(size_t i = 0; i < lo.y2Major.size(); ++i)
        {
            CcPoint a = CcChartToClient(lo.xMin, lo.y2Major[i], p,
                                        lo.xMin, lo.xMax, lo.y2Min, lo.y2Max);
            rec.Line(CcPoint(p.x + p.w, a.y), CcPoint(p.x + p.w + 5, a.y),
                     axis, 1, 0);
            CcString lab = CcFormatTick(lo.y2Major[i], lo.y2Step);
            rec.Text(CcPoint(p.x + p.w + 8, a.y - 6), lab.c_str(),
                     (int)lab.size(), 0, 0, text);
            ++textCount;
        }
    }

    if(cfg.style.showTitle && !cfg.title.empty())
    {
        rec.Text(CcPoint(p.x + p.w * 0.35, p.y - 30), cfg.title.c_str(),
                 (int)cfg.title.size(), 0, 0, text);
        ++textCount;
    }
    if(!cfg.xTitle.empty())
    {
        rec.Text(CcPoint(p.x + p.w * 0.40, p.y + p.h + 30), cfg.xTitle.c_str(),
                 (int)cfg.xTitle.size(), 0, 0, text);
        ++textCount;
    }
    if(!cfg.yTitle.empty())
    {
        rec.Text(CcPoint(p.x - 52, p.y - 32), cfg.yTitle.c_str(),
                 (int)cfg.yTitle.size(), 0, 0, text);
        ++textCount;
    }
    if(showY2 && !cfg.y2Title.empty())
    {
        rec.Text(CcPoint(p.x + p.w - 24, p.y - 32), cfg.y2Title.c_str(),
                 (int)cfg.y2Title.size(), 0, 0, text);
        ++textCount;
    }
}

inline void CcExtDrawLegend(RecordingCanvas &rec,
                            const CcExtendedChartConfig &cfg,
                            const std::vector<CcExtendedSeries> &series,
                            CcExtendedLayout &lo, int &textCount)
{
    if(!cfg.style.showLegend || series.empty())
    {
        lo.legendRect = CcRect(0, 0, 0, 0);
        return;
    }
    const CcRect &p = lo.plotRect;
    const CcColor &axis = cfg.style.axisColor;
    const CcColor &text = cfg.style.textColor;
    const int rows = (int)series.size() > 8 ? 8 : (int)series.size();
    const double lw = 116.0, lh = 18.0;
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
        {
            rec.Text(CcPoint(lr.x + 22, cy + 11), nm.c_str(), (int)nm.size(),
                     0, 0, text);
            ++textCount;
        }
    }
}

/* --- Dedicated builders -------------------------------------------------- */

inline bool CcExtBuildPie(RecordingCanvas &rec,
                          const CcExtendedChartConfig &cfg,
                          const std::vector<CcExtendedSeries> &series,
                          CcExtendedLayout &lo, int &textCount)
{
    std::vector<double> values;
    double total = 0.0;
    for(size_t s = 0; s < series.size(); ++s)
    {
        if(series[s].data.Count() <= 0) continue;
        double v = series[s].data.YAt(series[s].data.Count() - 1);
        if(!(v > 0.0) || !std::isfinite(v)) return false;
        values.push_back(v);
        total += v;
    }
    if(values.empty() || !(total > 0.0)) return false;

    const CcRect &p = lo.plotRect;
    rec.Clear(cfg.style.background);
    rec.FillRect(p, cfg.style.plotBackground);
    if(cfg.style.showBorder) rec.RectEdge(p, cfg.style.axisColor, 1, 0);

    double cx = p.x + p.w * 0.40;
    double cy = p.y + p.h * 0.50;
    double rx = p.w * 0.30;
    double ry = p.h * 0.40;
    double start = -90.0;
    const int stepsPerSlice = 24;
    for(size_t s = 0; s < values.size(); ++s)
    {
        double sweep = values[s] / total * 360.0;
        std::vector<CcPoint> poly;
        poly.push_back(CcPoint(cx, cy));
        for(int k = 0; k <= stepsPerSlice; ++k)
        {
            double deg = start + sweep * (double)k / (double)stepsPerSlice;
            double ux = 0.0, uy = 0.0;
            CcExtUnitVector(deg, ux, uy);
            poly.push_back(CcPoint(cx + ux * rx, cy + uy * ry));
        }
        poly.push_back(CcPoint(cx, cy));
        CcColor col = cfg.style.seriesColor[s % cfg.style.seriesColorCount];
        rec.Polygon(&poly[0], (int)poly.size(), col);
        start += sweep;
    }
    lo.dataVertexCount = (int)values.size();
    if(cfg.style.showTitle && !cfg.title.empty())
    {
        rec.Text(CcPoint(p.x + p.w * 0.35, p.y - 30), cfg.title.c_str(),
                 (int)cfg.title.size(), 0, 0, cfg.style.textColor);
        ++textCount;
    }
    CcExtDrawLegend(rec, cfg, series, lo, textCount);
    return true;
}

inline bool CcExtBuildHistogram(RecordingCanvas &rec,
                                const CcExtendedChartConfig &cfg,
                                const std::vector<CcExtendedSeries> &series,
                                CcExtendedLayout &lo, int &textCount)
{
    int bins = cfg.histogramBins;
    if(bins < 2) bins = 2;
    if(bins > 32) bins = 32;

    double dmin = 0.0, dmax = 1.0;
    bool have = false;
    int total = 0;
    for(size_t s = 0; s < series.size(); ++s)
    {
        for(int i = 0; i < series[s].data.Count(); ++i)
        {
            double v = series[s].data.YAt(i);
            if(!std::isfinite(v)) continue;
            if(!have) { dmin = dmax = v; have = true; }
            else
            {
                if(v < dmin) dmin = v;
                if(v > dmax) dmax = v;
            }
            ++total;
        }
    }
    if(!have || total == 0) return false;
    CcExtExpandRange(dmin, dmax);

    std::vector<int> counts((size_t)bins, 0);
    int maxCount = 0;
    for(size_t s = 0; s < series.size(); ++s)
    {
        for(int i = 0; i < series[s].data.Count(); ++i)
        {
            double v = series[s].data.YAt(i);
            if(!std::isfinite(v)) continue;
            double u = (v - dmin) / (dmax - dmin) * (double)bins;
            int b = (int)std::floor(u);
            if(b < 0) b = 0;
            if(b >= bins) b = bins - 1;
            ++counts[(size_t)b];
            if(counts[(size_t)b] > maxCount) maxCount = counts[(size_t)b];
        }
    }
    if(maxCount < 1) maxCount = 1;

    CcAxisTicks(0.0, (double)bins, cfg.style.tickTarget,
                lo.xMajor, lo.xMinor, lo.xMin, lo.xMax, lo.xStep);
    CcAxisTicks(0.0, (double)maxCount, cfg.style.tickTarget,
                lo.yMajor, lo.yMinor, lo.yMin, lo.yMax, lo.yStep);
    lo.dataVertexCount = total;
    CcExtDrawFrame(rec, cfg, lo, textCount, false, false, false);

    const CcRect &p = lo.plotRect;
    double slot = p.w / (double)bins;
    rec.PushClipRect(p);
    CcColor col = cfg.style.seriesColor[0];
    for(int b = 0; b < bins; ++b)
    {
        CcPoint top = CcChartToClient((double)b + 0.5, (double)counts[(size_t)b],
                                      p, lo.xMin, lo.xMax, lo.yMin, lo.yMax);
        CcPoint base = CcChartToClient((double)b + 0.5, 0.0,
                                       p, lo.xMin, lo.xMax, lo.yMin, lo.yMax);
        double left = p.x + (double)b * slot + slot * 0.14;
        rec.FillRect(CcRect(left, top.y, slot * 0.72, base.y - top.y).Normalized(), col);
    }
    rec.PopClip();
    CcExtDrawLegend(rec, cfg, series, lo, textCount);
    return true;
}

inline bool CcExtBuildCartesian(RecordingCanvas &rec,
                                const CcExtendedChartConfig &cfg,
                                const std::vector<CcExtendedSeries> &series,
                                CcExtendedLayout &lo, int &textCount)
{
    const bool logX = cfg.logX || cfg.kind == kExtLogXY;
    const bool logY = cfg.logY || cfg.kind == kExtLogXY;
    const bool showY2 = cfg.kind == kExtSecondaryAxis;

    double xmin = 0.0, xmax = 1.0, ymin = 0.0, ymax = 1.0;
    bool have = false;
    int total = 0;
    for(size_t s = 0; s < series.size(); ++s)
    {
        for(int i = 0; i < series[s].data.Count(); ++i)
        {
            double xv = CcExtCoordinate(series[s].data.XAt(i), logX);
            double yv = CcExtCoordinate(series[s].data.YAt(i), logY);
            if(!std::isfinite(xv) || !std::isfinite(yv)) continue;
            if(!have)
            {
                xmin = xmax = xv;
                ymin = ymax = yv;
                have = true;
            }
            else
            {
                if(xv < xmin) xmin = xv;
                if(xv > xmax) xmax = xv;
                if(yv < ymin) ymin = yv;
                if(yv > ymax) ymax = yv;
            }
            ++total;
        }
    }
    if(!have || total == 0) return false;
    CcExtExpandRange(xmin, xmax);
    CcExtExpandRange(ymin, ymax);

    CcAxisTicks(xmin, xmax, cfg.style.tickTarget,
                lo.xMajor, lo.xMinor, lo.xMin, lo.xMax, lo.xStep);
    CcAxisTicks(ymin, ymax, cfg.style.tickTarget,
                lo.yMajor, lo.yMinor, lo.yMin, lo.yMax, lo.yStep);

    if(showY2)
    {
        double y2min = 0.0, y2max = 1.0;
        bool have2 = false;
        for(size_t s = 0; s < series.size(); ++s)
        {
            for(int i = 0; i < series[s].secondary.Count(); ++i)
            {
                double v = series[s].secondary.YAt(i);
                if(!std::isfinite(v)) continue;
                if(!have2) { y2min = y2max = v; have2 = true; }
                else
                {
                    if(v < y2min) y2min = v;
                    if(v > y2max) y2max = v;
                }
            }
        }
        if(!have2) return false;
        CcExtExpandRange(y2min, y2max);
        CcAxisTicks(y2min, y2max, cfg.style.tickTarget,
                    lo.y2Major, lo.y2Minor, lo.y2Min, lo.y2Max, lo.y2Step);
    }

    lo.dataVertexCount = total;
    CcExtDrawFrame(rec, cfg, lo, textCount, logX, logY, showY2);

    const CcRect &p = lo.plotRect;
    rec.PushClipRect(p);
    for(size_t s = 0; s < series.size(); ++s)
    {
        const CcExtendedSeries &sy = series[s];
        if(sy.data.Count() <= 0) continue;
        CcColor col = cfg.style.seriesColor[s % cfg.style.seriesColorCount];
        std::vector<CcPoint> pts;
        pts.reserve((size_t)sy.data.Count());
        for(int i = 0; i < sy.data.Count(); ++i)
            pts.push_back(CcExtMap(sy.data.XAt(i), sy.data.YAt(i),
                                   p, lo, logX, logY));
        if(pts.empty()) continue;

        if(cfg.kind == kExtArea)
        {
            std::vector<CcPoint> area = pts;
            double baseY = p.y + p.h;
            area.push_back(CcPoint(pts[pts.size() - 1].x, baseY));
            area.push_back(CcPoint(pts[0].x, baseY));
            rec.Polygon(&area[0], (int)area.size(), col);
            CcExtDrawPolyline(rec, pts, col, cfg.style.lineWidth);
        }
        else if(cfg.kind == kExtStep)
        {
            std::vector<CcPoint> st = CcExtStepPoints(pts);
            CcExtDrawPolyline(rec, st, col, cfg.style.lineWidth);
        }
        else if(cfg.kind == kExtSmooth)
        {
            std::vector<CcPoint> sm = CcExtSmoothPoints(pts, 8);
            CcExtDrawPolyline(rec, sm, col, cfg.style.lineWidth);
        }
        else if(cfg.kind == kExtErrorBars)
        {
            CcExtDrawPolyline(rec, pts, col, cfg.style.lineWidth);
            const double r = (double)cfg.style.markerRadius;
            for(size_t i = 0; i < pts.size(); ++i)
                rec.FillEllipse(CcRect(pts[i].x - r, pts[i].y - r, 2 * r, 2 * r), col);
            for(size_t i = 0; i < pts.size(); ++i)
            {
                double e = i < sy.errors.size() ? sy.errors[i] : 0.0;
                if(!(e > 0.0)) continue;
                CcPoint up = CcExtMap(sy.data.XAt((int)i),
                                      sy.data.YAt((int)i) + e, p, lo, logX, logY);
                CcPoint dn = CcExtMap(sy.data.XAt((int)i),
                                      sy.data.YAt((int)i) - e, p, lo, logX, logY);
                rec.Line(up, dn, col, 1, 0);
                rec.Line(CcPoint(up.x - 4, up.y), CcPoint(up.x + 4, up.y),
                         col, 1, 0);
                rec.Line(CcPoint(dn.x - 4, dn.y), CcPoint(dn.x + 4, dn.y),
                         col, 1, 0);
            }
        }
        else
        {
            CcExtDrawPolyline(rec, pts, col, cfg.style.lineWidth);
            if(cfg.kind == kExtLogXY || cfg.kind == kExtSecondaryAxis)
            {
                const double r = (double)cfg.style.markerRadius;
                for(size_t i = 0; i < pts.size(); ++i)
                    rec.FillEllipse(CcRect(pts[i].x - r, pts[i].y - r, 2 * r, 2 * r), col);
            }
        }
    }

    if(showY2)
    {
        for(size_t s = 0; s < series.size(); ++s)
        {
            if(series[s].secondary.Count() <= 0) continue;
            CcColor col = cfg.style.seriesColor[(s + 2) % cfg.style.seriesColorCount];
            std::vector<CcPoint> pts;
            pts.reserve((size_t)series[s].secondary.Count());
            for(int i = 0; i < series[s].secondary.Count(); ++i)
            {
                CcPoint q = CcExtMapSecondary(series[s].secondary.XAt(i),
                                              series[s].secondary.YAt(i),
                                              p, lo, logX);
                pts.push_back(q);
            }
            CcExtDrawPolyline(rec, pts, col, cfg.style.lineWidth);
            const double r = (double)cfg.style.markerRadius;
            for(size_t i = 0; i < pts.size(); ++i)
                rec.FillEllipse(CcRect(pts[i].x - r, pts[i].y - r, 2 * r, 2 * r), col);
        }
    }
    rec.PopClip();
    CcExtDrawLegend(rec, cfg, series, lo, textCount);
    return true;
}

/* Main entry.  Returns false for degenerate input. */
inline bool CcBuildExtendedChart(RecordingCanvas &rec,
                                 const CcExtendedChartConfig &cfg,
                                 const std::vector<CcExtendedSeries> &series,
                                 CcExtendedLayout *layout = 0)
{
    if(cfg.width <= 0 || cfg.height <= 0 || series.empty()) return false;
    CcExtendedLayout lo;
    lo.plotRect = CcRect((double)cfg.marginLeft, (double)cfg.marginTop,
        (double)(cfg.width - cfg.marginLeft - cfg.marginRight),
        (double)(cfg.height - cfg.marginTop - cfg.marginBottom));
    if(lo.plotRect.w <= 0.0 || lo.plotRect.h <= 0.0) return false;
    lo.titleRect = CcRect(lo.plotRect.x, 8.0, lo.plotRect.w, 28.0);

    int textCount = 0;
    bool ok = false;
    if(cfg.kind == kExtPie)
        ok = CcExtBuildPie(rec, cfg, series, lo, textCount);
    else if(cfg.kind == kExtHistogram)
        ok = CcExtBuildHistogram(rec, cfg, series, lo, textCount);
    else
        ok = CcExtBuildCartesian(rec, cfg, series, lo, textCount);

    lo.textCount = textCount;
    if(layout) *layout = lo;
    return ok;
}

}} /* namespace NsCChart::Core */

#endif /* CCHART_CORE_CHART_TYPES_EXTENDED_H */
