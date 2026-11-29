#ifndef CCHART_CORE_INTERACTION_FULL_H
#define CCHART_CORE_INTERACTION_FULL_H

/* CChartCore P5f-full - complete interaction contract.
 *
 * P5f's CoreShellRouter covers the P3-verified mouse subset (down/move/up/
 * wheel plus right-click menu) with a frozen 18-event trace.  This header
 * extends coverage to the remaining real-CChart interactions without
 * changing any frozen enum value or P3 behaviour:
 *
 *   - WM_LBUTTONDBLCLK   -> open settings dialog
 *   - cursor keys        -> pan view
 *   - +/- keys           -> zoom in / out
 *   - Home               -> reset view
 *   - Escape / Enter     -> cancel / apply dialog
 *
 * Header-only, pure ASCII, POD + one thin router.  No platform or widget
 * type crosses this boundary.  New enum values are appended after all P5f
 * values; the existing CoreShellRouter is left byte-for-byte unchanged.
 */
#include "CoreShell.h"
#include <cstdint>
#include <vector>

namespace NsCChart { namespace Core {

/* Appended event kind: 0..4 are the frozen CcShellEventKind values. */
enum CcFullEventKind
{
    kFullDblClick = 5
};

/* Platform-neutral key codes (virtual-key equivalent, no Win32 dependency). */
enum CcFullKey
{
    kFullKeyNone = 0,
    kFullKeyLeft,
    kFullKeyRight,
    kFullKeyUp,
    kFullKeyDown,
    kFullKeyPlus,
    kFullKeyMinus,
    kFullKeyHome,
    kFullKeyEscape,
    kFullKeyEnter
};

enum CcFullActionKind
{
    kFullNone = 0,
    kFullOpenDialog,
    kFullBoxSelect,
    kFullPanLeft,
    kFullPanRight,
    kFullPanUp,
    kFullPanDown,
    kFullZoomIn,
    kFullZoomOut,
    kFullResetView,
    kFullCancelDialog,
    kFullApplyDialog,
    kFullHover,
    kFullContextMenu
};

struct CcFullAction
{
    int       kind;      /* CcFullActionKind */
    CcPoint   point;
    CcSize    delta;
    double    factor;
    int       key;

    CcFullAction() : kind(kFullNone), factor(1.0), key(kFullKeyNone) {}
};

inline const char *CcFullActionName(int k)
{
    switch(k)
    {
        case kFullOpenDialog:  return "OPEN_DIALOG";
        case kFullBoxSelect:   return "BOX_SELECT";
        case kFullPanLeft:     return "PAN_LEFT";
        case kFullPanRight:    return "PAN_RIGHT";
        case kFullPanUp:       return "PAN_UP";
        case kFullPanDown:     return "PAN_DOWN";
        case kFullZoomIn:      return "ZOOM_IN";
        case kFullZoomOut:     return "ZOOM_OUT";
        case kFullResetView:   return "RESET_VIEW";
        case kFullCancelDialog:return "CANCEL_DIALOG";
        case kFullApplyDialog: return "APPLY_DIALOG";
        case kFullHover:       return "HOVER";
        case kFullContextMenu: return "CONTEXT_MENU";
        default:               return "NONE";
    }
}

/* Key translation: one deterministic switch over neutral key codes. */
inline int CcKeyToAction(int key)
{
    switch(key)
    {
        case kFullKeyLeft:   return kFullPanLeft;
        case kFullKeyRight:  return kFullPanRight;
        case kFullKeyUp:     return kFullPanUp;
        case kFullKeyDown:   return kFullPanDown;
        case kFullKeyPlus:   return kFullZoomIn;
        case kFullKeyMinus:  return kFullZoomOut;
        case kFullKeyHome:   return kFullResetView;
        case kFullKeyEscape: return kFullCancelDialog;
        case kFullKeyEnter:  return kFullApplyDialog;
        default:             return kFullNone;
    }
}

/* Full router: delegates the frozen subset to CoreShellRouter, then maps the
 * added double-click / key events into semantic full actions. */
class FullShellRouter
{
public:
    explicit FullShellRouter(ICoreShellHost *host)
        : m_base(host), m_host(host), m_traceEnabled(true) {}

    CcFullAction Route(const CcShellEvent &e)
    {
        CcFullAction out;
        out.point = e.pos;
        if(e.kind == kFullDblClick)
        {
            out.kind = kFullOpenDialog;
            Append("DBLCLICK");
            return out;
        }
        if(e.kind == kShellKey)
        {
            out.key = e.key;
            out.kind = CcKeyToAction(e.key);
            Append("KEY");
            return out;
        }
        const CcViewCommand v = m_base.OnEvent(e);
        out.factor = v.factor;
        out.delta.w = v.delta.w; out.delta.h = v.delta.h;
        out.point = v.point;
        switch(v.kind)
        {
            case kViewTooltip:     out.kind = kFullHover;       break;
            case kViewPan:
                out.kind = (v.delta.w > 0.0) ? kFullPanRight
                         : (v.delta.w < 0.0) ? kFullPanLeft
                         : (v.delta.h >= 0.0) ? kFullPanDown : kFullPanUp;
                break;
            case kViewBoxSelect:   out.kind = kFullBoxSelect;   break;
            case kViewZoom:        out.kind = (v.factor >= 1.0)
                                              ? kFullZoomIn : kFullZoomOut;
                                   break;
            case kViewContextMenu: out.kind = kFullContextMenu; break;
            default:               out.kind = kFullNone;        break;
        }
        Append(CcViewCommandName(v.kind));
        return out;
    }

    const CoreAction &LastBaseAction() const { return m_base.LastAction(); }
    const std::vector<std::string> &Trace() const { return m_trace; }
    void Reset() { m_base.Reset(); m_trace.clear(); }
    void PauseTrace() { m_traceEnabled = false; }
    void ResumeTrace() { m_traceEnabled = true; }

private:
    void Append(const char *step)
    {
        if(m_traceEnabled) m_trace.push_back(step ? step : "");
    }
    CoreShellRouter m_base;
    ICoreShellHost *m_host;
    std::vector<std::string> m_trace;
    bool m_traceEnabled;
};

}} /* namespace NsCChart::Core */

#endif /* CCHART_CORE_INTERACTION_FULL_H */
