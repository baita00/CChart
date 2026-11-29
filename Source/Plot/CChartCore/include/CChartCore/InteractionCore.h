#ifndef CCHART_CORE_INTERACTION_H
#define CCHART_CORE_INTERACTION_H

/* Platform-neutral interaction seed for CChartCore.
 * Behaviour mirrors the bridge state machine so P3 can converge the two:
 * hover, left-drag pan, Shift+drag box select, wheel zoom, right-click menu.
 * No wx, no Win32, no native event type crosses this boundary.
 */
#include "CoreTypes.h"
#include <cstdint>

namespace NsCChart { namespace Core {

enum CoreButtonBits
{
    CORE_BTN_NONE   = 0,
    CORE_BTN_LEFT   = 1 << 0,
    CORE_BTN_RIGHT  = 1 << 1,
    CORE_BTN_MIDDLE = 1 << 2
};

enum CoreModifierBits
{
    CORE_MOD_NONE  = 0,
    CORE_MOD_SHIFT = 1 << 0,
    CORE_MOD_CTRL  = 1 << 1,
    CORE_MOD_ALT   = 1 << 2
};

struct CorePointerEvent
{
    CcPoint  pos;
    unsigned buttons;
    unsigned modifiers;
    double   wheelDelta;
    std::uint64_t timestamp;

    CorePointerEvent()
        : buttons(CORE_BTN_NONE), modifiers(CORE_MOD_NONE),
          wheelDelta(0.0), timestamp(0) {}
};

struct CoreAction
{
    enum Kind
    {
        NONE = 0,
        HOVER,
        PAN,
        BOX_SELECT,
        ZOOM_AT,
        CONTEXT_MENU
    };

    Kind    kind;
    CcPoint point;
    CcPoint anchor;
    CcPoint end;
    CcSize  delta;
    double  factor;

    CoreAction() : kind(NONE), factor(1.0) {}
};

class ICoreInputHost
{
public:
    virtual ~ICoreInputHost() {}
    virtual void CapturePointer() = 0;
    virtual void ReleasePointer() = 0;
    virtual void ShowTooltip(const CcPoint &p) = 0;
    virtual void ShowContextMenu(const CcPoint &p) = 0;
    virtual void Invalidate() = 0;
};

class CoreInteraction
{
public:
    explicit CoreInteraction(ICoreInputHost *host);

    CoreAction OnDown(const CorePointerEvent &e);
    CoreAction OnMove(const CorePointerEvent &e);
    CoreAction OnUp(const CorePointerEvent &e);
    CoreAction OnWheel(const CorePointerEvent &e);

    int  captureDepth() const { return m_captureDepth; }
    bool isDragging() const { return m_dragging; }
    void reset();

private:
    ICoreInputHost *m_host;
    bool   m_dragging;
    bool   m_boxSelect;
    CcPoint m_anchor;
    CcPoint m_last;
    int    m_captureDepth;
};

const char *CoreActionName(CoreAction::Kind k);

}} /* namespace NsCChart::Core */

#endif /* CCHART_CORE_INTERACTION_H */
