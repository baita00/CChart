#include "GpuHwFacade.h"
#include "GpuHwCanvas.h"

#include "CChartCore/ChartTypesFull.h"
#include "p6_full_shared.h"

#include <cstring>
#include <vector>

namespace {

NsCChart::GpuHw::GpuHwCanvas *g_canvas = 0;

void CopyAscii(char *buf, int cap, const char *src)
{
    if(!buf || cap <= 0) return;
    int i = 0;
    if(src)
    {
        for(; src[i] && i + 1 < cap; ++i) buf[i] = src[i];
    }
    buf[i] = 0;
}

} /* anonymous */

extern "C" int GhwInitializeEx(int policy, int forcedAdapterIndex)
{
    if(g_canvas) delete g_canvas;
    g_canvas = new NsCChart::GpuHw::GpuHwCanvas(policy, forcedAdapterIndex);
    return g_canvas->HardwareAccelerated() ? 1 : 0;
}

extern "C" int GhwInitialize(int policy)
{
    return GhwInitializeEx(policy, -1);
}

extern "C" void GhwShutdown(void)
{
    if(g_canvas) { delete g_canvas; g_canvas = 0; }
}

extern "C" int GhwIsHardware(void)
{
    return g_canvas && g_canvas->HardwareAccelerated() ? 1 : 0;
}

extern "C" int GhwHardwareAdapterCount(void)
{
    return g_canvas ? g_canvas->HardwareAdapterCount() : 0;
}

extern "C" void GhwQueryIdentity(char *buf, int cap)
{
    CopyAscii(buf, cap, g_canvas ? g_canvas->Identity() : "");
}

extern "C" void GhwQueryDriver(char *buf, int cap)
{
    CopyAscii(buf, cap, g_canvas ? g_canvas->DriverName() : "");
}

extern "C" int GhwRenderCommands(const void *commandVector, int w, int h,
                                 unsigned char *rgba)
{
    if(!g_canvas || !commandVector || !rgba || w <= 0 || h <= 0) return 0;
    const std::vector<NsCChart::Core::DrawCommand> *cmds =
        static_cast<const std::vector<NsCChart::Core::DrawCommand> *>(commandVector);
    if(!g_canvas->Render(*cmds, w, h)) return 0;
    return g_canvas->ReadRgba(rgba, w, h) ? 1 : 0;
}

extern "C" int GhwRenderScene(int sceneKind, int w, int h, unsigned char *rgba)
{
    if(!g_canvas || !rgba || w <= 0 || h <= 0 || sceneKind < 0 || sceneKind >= 39)
        return 0;
    using namespace NsCChart::Core;
    CcFullChartConfig cfg;
    P6MakeConfig(cfg, (CcFullPlotKind)sceneKind);
    cfg.width = w; cfg.height = h;

    std::vector<CcFullSeries> series;
    P6MakeSeries(series, (CcFullPlotKind)sceneKind);

    RecordingCanvas rec;
    if(!CcBuildFullChart(rec, cfg, series)) return 0;
    if(!g_canvas->Render(rec.Commands(), w, h)) return 0;
    return g_canvas->ReadRgba(rgba, w, h) ? 1 : 0;
}

extern "C" int GhwLastGpuDrawCalls(void)
{
    return g_canvas ? g_canvas->LastGpuDrawCalls() : 0;
}

extern "C" int GhwLastTriangles(void)
{
    return g_canvas ? g_canvas->TriangleCount() : 0;
}

extern "C" int GhwLastCommands(void)
{
    return g_canvas ? g_canvas->CommandCount() : 0;
}

extern "C" void GhwQueryLedger(char *buf, int cap)
{
    if(g_canvas) g_canvas->QueryLedger(buf, cap);
    else CopyAscii(buf, cap, "uninitialized");
}

extern "C" int GhwSetImageSlot(int imageId, const void *rgba, int w, int h)
{
    return g_canvas ? g_canvas->SetImageSlot(imageId, rgba, w, h) : 0;
}

extern "C" void GhwQueryStats(char *buf, int cap)
{
    if(g_canvas) g_canvas->QueryStats(buf, cap);
    else CopyAscii(buf, cap, "uninitialized");
}

extern "C" void GhwSetPresentOptions(int syncInterval, int preferFlip)
{
    if(g_canvas) g_canvas->SetPresentOptions(syncInterval, preferFlip);
}
