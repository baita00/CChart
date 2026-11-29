#ifndef CCHART_CORE_SHELL_H
#define CCHART_CORE_SHELL_H

/* CChartCore P5f - platform-neutral shell contract.
 *
 * A GUI shell (wx on Linux/macOS, Win32 on Windows) maps its native mouse /
 * wheel / key messages into CcShellEvent PODs.  CoreShellRouter translates
 * those into CorePointerEvent, drives the P3-verified CoreInteraction state
 * machine, and returns a platform-neutral CcViewCommand that each shell turns
 * into its own scroll/refresh/menu calls.  UI requests emitted by Core are
 * forwarded through ICoreUiService; no HWND/HMENU/wx/GTK type crosses here.
 *
 * Header-only: nothing is added to cchartcore.lib, so the P0-P5e 8/8 byte
 * parity and all frozen baselines are untouched.  Pure ASCII, POD + one
 * small router, no global state, no virtual calls except the host interface.
 */
#include "CoreTypes.h"
#include "InteractionCore.h"
#include "UiServiceCore.h"
#include <cstdint>
#include <string>
#include <vector>

namespace NsCChart { namespace Core {

/* --- neutral shell event -------------------------------------------------- */

enum CcShellEventKind
{
    kShellDown   = 0,
    kShellMove   = 1,
    kShellUp     = 2,
    kShellWheel  = 3,
    kShellKey    = 4
};

enum CcShellButtonBits
{
    kShellBtnNone   = 0,
    kShellBtnLeft   = 1 << 0,
    kShellBtnRight  = 1 << 1,
    kShellBtnMiddle = 1 << 2
};

enum CcShellModifierBits
{
    kShellModNone  = 0,
    kShellModShift = 1 << 0,
    kShellModCtrl  = 1 << 1,
    kShellModAlt   = 1 << 2
};

struct CcShellEvent
{
    int      kind;        /* CcShellEventKind */
    CcPoint  pos;         /* client coordinates */
    unsigned buttons;     /* CcShellButtonBits */
    unsigned modifiers;   /* CcShellModifierBits */
    double   wheel;       /* +1 up / -1 down / 0 none */
    int      key;         /* platform-neutral key code, 0 if unused */
    std::uint64_t timestamp;

    CcShellEvent()
        : kind(kShellMove), buttons(0), modifiers(0),
          wheel(0.0), key(0), timestamp(0) {}
};

/* Translate a neutral shell event into the Core pointer event consumed by
 * CoreInteraction.  Bit remap + geometric identity => the 18-event P3 trace
 * is reproduced exactly when the same script is fed through the shell. */
inline CorePointerEvent CcShellToPointer(const CcShellEvent &e)
{
    CorePointerEvent p;
    p.pos = e.pos;
    p.buttons = 0;
    if(e.buttons & kShellBtnLeft)   p.buttons |= CORE_BTN_LEFT;
    if(e.buttons & kShellBtnRight)  p.buttons |= CORE_BTN_RIGHT;
    if(e.buttons & kShellBtnMiddle) p.buttons |= CORE_BTN_MIDDLE;
    p.modifiers = 0;
    if(e.modifiers & kShellModShift) p.modifiers |= CORE_MOD_SHIFT;
    if(e.modifiers & kShellModCtrl)  p.modifiers |= CORE_MOD_CTRL;
    if(e.modifiers & kShellModAlt)   p.modifiers |= CORE_MOD_ALT;
    p.wheelDelta = e.wheel;
    p.timestamp = e.timestamp;
    return p;
}

/* --- view command: the shell-level effect of an interaction action -------- */

enum CcViewCommandKind
{
    kViewNone = 0,
    kViewTooltip,
    kViewPan,
    kViewBoxSelect,
    kViewZoom,
    kViewContextMenu
};

struct CcViewCommand
{
    int      kind;     /* CcViewCommandKind */
    CcPoint  point;    /* anchor point (tooltip / zoom / menu) */
    CcPoint  anchor;   /* box-select first corner */
    CcPoint  end;      /* box-select second corner */
    CcSize   delta;    /* pan delta in client pixels */
    double   factor;   /* zoom factor */

    CcViewCommand() : kind(kViewNone), factor(1.0) {}
};

inline const char *CcViewCommandName(int k)
{
    switch(k)
    {
        case kViewTooltip:     return "TOOLTIP";
        case kViewPan:         return "PAN";
        case kViewBoxSelect:   return "BOX_SELECT";
        case kViewZoom:        return "ZOOM";
        case kViewContextMenu: return "CONTEXT_MENU";
        default:               return "NONE";
    }
}

/* Map a Core interaction action to its platform-neutral view command. */
inline CcViewCommand CcActionToView(const CoreAction &a)
{
    CcViewCommand v;
    switch(a.kind)
    {
        case CoreAction::HOVER:
            v.kind = kViewTooltip; v.point = a.point; break;
        case CoreAction::PAN:
            v.kind = kViewPan; v.delta = a.delta; break;
        case CoreAction::BOX_SELECT:
            v.kind = kViewBoxSelect; v.anchor = a.anchor; v.end = a.end; break;
        case CoreAction::ZOOM_AT:
            v.kind = kViewZoom; v.point = a.point; v.factor = a.factor; break;
        case CoreAction::CONTEXT_MENU:
            v.kind = kViewContextMenu; v.point = a.point; break;
        default:
            v.kind = kViewNone; break;
    }
    return v;
}

/* --- view state: navigation state owned by the shell ---------------------- */

struct CcViewState
{
    double xMin, xMax, yMin, yMax;
    CcViewState() : xMin(0.0), xMax(1.0), yMin(0.0), yMax(1.0) {}
    bool valid() const { return xMax > xMin && yMax > yMin; }
};

/* Apply a view command to a view state.  Deterministic, integer-safe scaling;
 * this is shell-side navigation state (status bar / scroll extents), not a
 * change to P5e chart geometry, which stays data-driven. */
inline void CcApplyView(CcViewState &s, const CcViewCommand &v)
{
    const double sx = s.xMax - s.xMin;
    const double sy = s.yMax - s.yMin;
    if(v.kind == kViewPan && sx > 0.0 && sy > 0.0)
    {
        double dx = -v.delta.w * sx / 400.0;
        double dy =  v.delta.h * sy / 400.0;
        s.xMin += dx; s.xMax += dx;
        s.yMin += dy; s.yMax += dy;
    }
    else if(v.kind == kViewZoom && sx > 0.0 && sy > 0.0 && v.factor > 0.0)
    {
        double nx = sx / v.factor;
        double ny = sy / v.factor;
        double cx = s.xMin + sx * 0.5;
        double cy = s.yMin + sy * 0.5;
        s.xMin = cx - nx * 0.5; s.xMax = cx + nx * 0.5;
        s.yMin = cy - ny * 0.5; s.yMax = cy + ny * 0.5;
    }
}

/* --- shell host: window side effects + UI forwarding ---------------------- */

class ICoreShellHost : public ICoreInputHost
{
public:
    /* Core asks the shell to realise a semantic UI request (menu/dialog). */
    virtual void RequestUi(const CcUiRequest &req) = 0;
    /* Status text; len is char32_t count.  Optional no-op for simple shells. */
    virtual void SetStatus(const char32_t *text, int len) = 0;
};

/* Deterministic recording host: self-tests and a reference for real shells. */
class RecordingShellHost : public ICoreShellHost
{
public:
    RecordingShellHost() : cap(0), rel(0), tip(0), menu(0), inv(0), ui(0), statusLen(0) {}

    void CapturePointer()                 override { ++cap; }
    void ReleasePointer()                 override { ++rel; }
    void ShowTooltip(const CcPoint &)     override { ++tip; }
    void ShowContextMenu(const CcPoint &) override { ++menu; }
    void Invalidate()                     override { ++inv; }
    void RequestUi(const CcUiRequest &r)  override { ++ui; requests.push_back(r); }
    void SetStatus(const char32_t *t, int len) override
    {
        statusLen = len;
        status.clear();
        if(t && len > 0) status.assign(t, static_cast<std::size_t>(len));
    }

    int cap, rel, tip, menu, inv, ui, statusLen;
    CcString status;
    std::vector<CcUiRequest> requests;

    void Reset()
    {
        cap = rel = tip = menu = inv = ui = statusLen = 0;
        status.clear();
        requests.clear();
    }
};

/* --- router: event -> interaction -> view command ------------------------- */

class CoreShellRouter
{
public:
    explicit CoreShellRouter(ICoreShellHost *host)
        : m_host(host), m_interaction(host) {}

    /* Feed one neutral shell event; returns the platform-neutral view command
     * and remembers the underlying CoreAction for trace/assert purposes. */
    CcViewCommand OnEvent(const CcShellEvent &e)
    {
        CorePointerEvent pe = CcShellToPointer(e);
        switch(e.kind)
        {
            case kShellDown:  m_action = m_interaction.OnDown(pe);  break;
            case kShellMove:  m_action = m_interaction.OnMove(pe);  break;
            case kShellUp:    m_action = m_interaction.OnUp(pe);    break;
            case kShellWheel: m_action = m_interaction.OnWheel(pe); break;
            case kShellKey:   m_action = CoreAction();              break;
            default:          m_action = CoreAction();              break;
        }
        return CcActionToView(m_action);
    }

    /* Convenience: directly feed a Core pointer event (used by P3 parity). */
    CcViewCommand OnPointer(const CorePointerEvent &pe, int kind)
    {
        switch(kind)
        {
            case kShellDown:  m_action = m_interaction.OnDown(pe);  break;
            case kShellMove:  m_action = m_interaction.OnMove(pe);  break;
            case kShellUp:    m_action = m_interaction.OnUp(pe);    break;
            case kShellWheel: m_action = m_interaction.OnWheel(pe); break;
            default:          m_action = CoreAction();              break;
        }
        return CcActionToView(m_action);
    }

    void Reset() { m_interaction.reset(); m_action = CoreAction(); }

    const CoreAction &LastAction() const { return m_action; }
    int  captureDepth() const { return m_interaction.captureDepth(); }
    bool isDragging()  const { return m_interaction.isDragging(); }

private:
    ICoreShellHost  *m_host;
    CoreInteraction  m_interaction;
    CoreAction       m_action;
};

/* Build a semantic UI request for the host from a context-menu action. */
inline CcUiRequest CcMakeContextMenuRequest(const CcViewCommand &v)
{
    CcUiRequest req;
    req.kind = kUiContextMenu;
    req.at = v.point;
    req.title = U"Chart";
    return req;
}

}} /* namespace NsCChart::Core */

#endif /* CCHART_CORE_SHELL_H */
