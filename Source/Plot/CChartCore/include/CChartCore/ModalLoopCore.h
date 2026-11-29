#ifndef CCHART_CORE_MODALLOOPCORE_H
#define CCHART_CORE_MODALLOOPCORE_H

/* CChartCore P5f-full completion - platform-neutral modal dialog loop.
 *
 * The frozen P5f-full test shells use a straight-through ShowModal so headless
 * gates never block.  This header adds the missing state machine that a real
 * shell can drive from its native message pump (Win32 GetMessage / wxGTK
 * wxDialog::ShowModal).  It introduces no native calls and does not change
 * IDialogShellHost or the frozen 29-line interaction trace.
 *
 * Contract:
 *   Begin() arms the loop for one dialog instance.
 *   Pump(event) feeds a platform-translated event; kModalAccept / kModalCancel
 *   terminate the loop.  kModalIdle just returns the current state.
 *   A repeat begin while active is rejected, so nested modals are explicit.
 *   End() always returns to the inactive state and records the outcome.
 *
 * Pure ASCII, header-only, no global state.
 */
#include "DialogCore.h"
#include <string>
#include <vector>

namespace NsCChart { namespace Core {

enum CcModalEvent
{
    kModalIdle = 0,
    kModalAccept = 1,
    kModalCancel = 2,
    kModalPaint = 3,
    kModalKeyNav = 4
};

enum CcModalState
{
    kModalInactive = 0,
    kModalWaiting = 1,
    kModalAccepted = 2,
    kModalCancelled = 3
};

class ModalLoopCore
{
public:
    ModalLoopCore() { Reset(); }

    bool Begin(int dialogId)
    {
        if(m_state == kModalWaiting) return false;
        m_dialogId = dialogId;
        m_state = kModalWaiting;
        m_pumps = 0;
        m_trace.clear();
        Note("BEGIN");
        return true;
    }

    CcModalState Pump(CcModalEvent ev)
    {
        Note("PUMP");
        ++m_pumps;
        if(m_state != kModalWaiting) return m_state;
        if(ev == kModalAccept)
        {
            m_state = kModalAccepted;
            Note("ACCEPT");
        }
        else if(ev == kModalCancel)
        {
            m_state = kModalCancelled;
            Note("CANCEL");
        }
        else if(ev == kModalPaint)
        {
            Note("PAINT");
        }
        else if(ev == kModalKeyNav)
        {
            Note("KEYNAV");
        }
        return m_state;
    }

    CcModalState End()
    {
        if(m_state == kModalWaiting)
        {
            m_state = kModalCancelled;
            Note("TIMEOUT_CANCEL");
        }
        Note("END");
        return m_state;
    }

    void Reset()
    {
        m_dialogId = -1;
        m_state = kModalInactive;
        m_pumps = 0;
        m_trace.clear();
    }

    bool Active() const { return m_state == kModalWaiting; }
    CcModalState State() const { return m_state; }
    int DialogId() const { return m_dialogId; }
    int PumpCount() const { return m_pumps; }
    const std::vector<std::string> &Trace() const { return m_trace; }
    static unsigned TraceHash(const std::vector<std::string> &trace)
    {
        unsigned h = 2166136261u;
        for(std::size_t i = 0; i < trace.size(); ++i)
        {
            for(std::size_t j = 0; j < trace[i].size(); ++j)
            {
                h ^= (unsigned char)trace[i][j];
                h *= 16777619u;
            }
            h ^= 0x0A;
            h *= 16777619u;
        }
        return h;
    }

private:
    void Note(const char *s) { m_trace.push_back(s ? s : ""); }

    int m_dialogId;
    CcModalState m_state;
    int m_pumps;
    std::vector<std::string> m_trace;
};

/* Convenience: a single deterministic modal session with bounded pumps.
 * A real shell may call this from its native event loop; if no accept/cancel
 * event arrives within maxPumps, the session cancels deterministically. */
inline CcModalState CcRunModalSession(ModalLoopCore &loop, int dialogId,
                                      const std::vector<CcModalEvent> &events,
                                      int maxPumps)
{
    if(!loop.Begin(dialogId)) return loop.State();
    const int limit = maxPumps < 0 ? (int)events.size() : maxPumps;
    for(int i = 0; i < limit && i < (int)events.size(); ++i)
    {
        if(loop.Pump(events[i]) != kModalWaiting) break;
    }
    return loop.End();
}

}} /* namespace NsCChart::Core */

#endif /* CCHART_CORE_MODALLOOPCORE_H */
