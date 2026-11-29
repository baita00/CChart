#ifndef CCHART_CORE_CANVASTRACE_H
#define CCHART_CORE_CANVASTRACE_H

/* P5b backend semantic trace.  Lives in platform/ (not in cchartcore.lib).
 * Records how many times each DrawCommandType reached a concrete backend, so
 * different raster backends can be compared on WHAT they executed even when
 * their pixels are not byte-identical.  Pure ASCII, platform-free POD. */
#include "CChartCore/DrawCommand.h"

namespace NsCChart { namespace Core {

struct CanvasTrace
{
    /* P5c widens the array to cover the two appended primitives.  P5b's
     * TraceIsFullSet still inspects 0..kDrawImage only, so its 13-command
     * scene and all P5b assertions remain byte-for-byte unchanged. */
    int calls[kDrawArrow + 1];

    CanvasTrace()
    {
        for(int i = 0; i <= kDrawArrow; ++i) calls[i] = 0;
    }
    void Note(int type)
    {
        if(type >= 0 && type <= kDrawArrow) ++calls[type];
    }
    int Total() const
    {
        int n = 0;
        for(int i = 0; i <= kDrawArrow; ++i) n += calls[i];
        return n;
    }
    bool SameAs(const CanvasTrace &o) const
    {
        for(int i = 0; i <= kDrawArrow; ++i)
            if(calls[i] != o.calls[i]) return false;
        return true;
    }
};

}} /* namespace NsCChart::Core */

#endif /* CCHART_CORE_CANVASTRACE_H */
