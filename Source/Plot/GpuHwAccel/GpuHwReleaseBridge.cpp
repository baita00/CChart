#include "GpuHwReleaseBridge.h"
#include "GpuHwCanvas.h"

#include "../Basic/Renderring/RenderBackend.h"	/* [GPUHW-P8B] */

#include <windows.h>
#include <vector>

namespace NsCChart
{

namespace {

static GpuHw::GpuHwCanvas *g_canvas = 0;
static volatile long g_state = 0;   /* 0 = untried, 1 = ok, -1 = failed */
static volatile long g_presentBusy = 0;

static long g_canvasPolicy = -1;	/* [GPUHW-P8B] policy used by cached canvas */

GpuHw::GpuHwCanvas *EnsureCanvas()
{
    int policy = RBGetGpuHwAdapterPolicy();	/* [GPUHW-P8B] */
    if(g_canvas && g_canvasPolicy != policy)
    {
        delete g_canvas; g_canvas = 0; InterlockedExchange(&g_state, 0);
    }
    g_canvasPolicy = policy;
    long s = InterlockedCompareExchange(&g_state, 0, 0);
    if(s == 0)
    {
        GpuHw::GpuHwCanvas *c = new GpuHw::GpuHwCanvas(2, -1, policy);
        if(c && c->HardwareAccelerated())
        {
            c->SetPresentOptions(1, 0);   /* legacy DISCARD + VSync */
            g_canvas = c;
            s = 1;
        }
        else
        {
            delete c;
            s = -1;
        }
        InterlockedExchange(&g_state, s);
    }
    return s == 1 ? g_canvas : 0;
}

} /* anonymous */

int RBGpuHwSelectedAdapterIndex()
{
	return g_canvas ? g_canvas->SelectedAdapterIndex() : -1;
}

bool RBGpuHwAvailable()
{
    return EnsureCanvas() != 0;
}

bool RBGpuHwPresentFrame(HWND hwnd, const void *topDownBgra, int w, int h)
{
    if(!hwnd || !topDownBgra || w <= 0 || h <= 0) return false;
    if(InterlockedCompareExchange(&g_presentBusy, 1, 0) != 0) return false;

    bool ok = false;
    GpuHw::GpuHwCanvas *canvas = EnsureCanvas();
    if(canvas && canvas->AttachPresentTarget(hwnd, w, h))
    {
        const std::size_t count = (std::size_t)w * (std::size_t)h * 4;
        const unsigned char *src = static_cast<const unsigned char *>(topDownBgra);
        std::vector<unsigned char> rgba(count, 0);
        for(std::size_t i = 0; i + 3 < count; i += 4)
        {
            rgba[i]     = src[i + 2];   /* B -> R */
            rgba[i + 1] = src[i + 1];
            rgba[i + 2] = src[i];       /* R -> B */
            rgba[i + 3] = src[i + 3];
        }
        ok = canvas->RenderImageFrame(&rgba[0], w, h, 9001);
    }

    InterlockedExchange(&g_presentBusy, 0);
    return ok;
}

} /* namespace NsCChart */
