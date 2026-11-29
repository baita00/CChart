#ifndef CCHART_CORE_P6_FULL_SHARED_H
#define CCHART_CORE_P6_FULL_SHARED_H

/* CChartCore P6 - shared scene definition for the 39-kind coverage tests.
 *
 * The helpers below are copied verbatim from p6_full_core_test.cpp so that
 * the GDI and Cairo backend replay tests feed exactly the same configuration
 * and series into CcBuildFullChart().  That is what lets the replay tests
 * cross-check their command hashes against the frozen 39-entry manifest.
 *
 * Only the DEFINITION SITE changed (core test -> shared header); no logic,
 * constant or ordering was modified, so no frozen hash can move.
 * Pure ASCII.
 */
#include "CChartCore/ChartTypesFull.h"

#include <vector>

using namespace NsCChart;
using namespace NsCChart::Core;

static const char *P6KindName(int k)
{
    static const char *names[39] = {
        "bending", "bubble", "cloud", "contourline", "fixaxis",
        "gantt", "heat", "layered", "object", "polar", "radar",
        "region", "spline", "split", "stem", "tabbed", "xy3d",
        "waterfall", "ring", "analogclock", "digitalclock", "dial",
        "partialdial", "dashboard", "doubledial", "compass", "gradienter",
        "progress", "roundprogress", "ruler", "scrollbar", "sevensegment",
        "slider", "thermometer", "trafficlight", "wheel",
        "tdline", "tdsurface", "tdwaterfall"
    };
    return (k >= 0 && k < 39) ? names[k] : "unknown";
}

static void P6MakeConfig(CcFullChartConfig &cfg, CcFullPlotKind kind)
{
    CcAppendAscii(cfg.title, "CChart Full");
    CcAppendAscii(cfg.xTitle, "X axis");
    CcAppendAscii(cfg.yTitle, "Y axis");
    cfg.width = 800;
    cfg.height = 600;
    cfg.kind = kind;
    cfg.style.tickTarget = 5;
    cfg.minimum = 0.0;
    cfg.maximum = 100.0;
    cfg.value = 42.0;
    cfg.gridW = 8;
    cfg.gridH = 6;
    cfg.levels = 6;
    cfg.segments = 4;
    cfg.showLabels = true;
}

static void P6MakeSeries(std::vector<CcFullSeries> &series, CcFullPlotKind kind)
{
    CcString a, b;
    CcAppendAscii(a, "Alpha");
    CcAppendAscii(b, "Beta");
    series.clear();
    series.push_back(CcFullSeries(a));
    series.push_back(CcFullSeries(b));

    bool instruments = kind >= kFullAnalogClock && kind <= kFullWheel;
    if(instruments)
    {
        for(int i = 0; i < 4; ++i)
        {
            series[0].values.push_back((double)(i * 3 + 1));
            series[1].values.push_back((double)(i * 5 + 2));
        }
        return;
    }

    for(int i = 0; i <= 8; ++i)
    {
        series[0].data.Append((double)i, (double)(3 + (i * 7) % 13));
        series[1].data.Append((double)i, (double)(2 + (i * 5) % 9));
    }
    series[0].x0 = 1.0; series[0].x1 = 4.0;
    series[1].x0 = 3.0; series[1].x1 = 7.0;
    if(kind == kFullRing || kind == kFullWaterfall)
    {
        series[0].data.Clear(); series[1].data.Clear();
        series[0].data.Append(0.0, 7.0);
        series[1].data.Append(0.0, 3.0);
    }
}

#endif /* CCHART_CORE_P6_FULL_SHARED_H */
