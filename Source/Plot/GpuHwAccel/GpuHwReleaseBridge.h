#ifndef CCHART_GPUHW_RELEASE_BRIDGE_H
#define CCHART_GPUHW_RELEASE_BRIDGE_H

/*============================================================================*/
/*  P8a release bridge: SetRenderBackend(4) -> GpuHwAccel frame presentation.  */
/*  Internal only.  No exported symbol, no public header, no class layout.   */
/*============================================================================*/

#include <windows.h>

namespace NsCChart
{

bool RBGpuHwAvailable();
bool RBGpuHwPresentFrame(HWND hwnd, const void *topDownBgra, int w, int h);

}

#endif /* CCHART_GPUHW_RELEASE_BRIDGE_H */
