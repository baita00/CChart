#ifndef CCHART_CORE_UISERVICE_H
#define CCHART_CORE_UISERVICE_H

/* P3 - platform-neutral UI service boundary.
 *
 * Menus and dialogs are the strongest Win32 coupling in the legacy CChart
 * (HMENU, TrackPopupMenu, color/font COMMDLG, clipboard, printing).  Core must
 * never call those APIs.  Instead it emits semantic UI requests; a platform
 * shell (wx, Win32, Qt...) implements ICoreUiService and performs the real
 * work.  This is the IUiService promised in the feasibility split.
 *
 * Pure POD + one interface.  No HWND/HMENU/HDC, no Windows header.
 */
#include "CoreTypes.h"
#include <vector>

namespace NsCChart { namespace Core {

enum CoreUiRequestKind
{
    kUiNone = 0,
    kUiContextMenu,   /* show a popup menu at a client point            */
    kUiColorDialog,   /* ask for a color; result in CcUiResult.value    */
    kUiFontDialog,    /* ask for a font description                     */
    kUiFileOpen,      /* ask for an input file path                     */
    kUiFileSave,      /* ask for an output file path                    */
    kUiMessageBox     /* informational / error message                  */
};

struct CcUiRequest
{
    int      kind;      /* CoreUiRequestKind */
    CcPoint  at;        /* anchor in client coordinates (menus)         */
    CcString title;     /* dialog caption / menu label                  */
    CcString value;     /* initial or default value                     */
    int      flags;     /* kind-specific bit flags                      */

    CcUiRequest()
        : kind(kUiNone), flags(0) {}
};

struct CcUiResult
{
    bool     accepted;  /* true if the user confirmed                   */
    CcString value;     /* chosen color/font/path as text               */

    CcUiResult() : accepted(false) {}
};

class ICoreUiService
{
public:
    virtual ~ICoreUiService() {}
    /* Core asks the shell to fulfil a request; shell fills *out. */
    virtual bool Request(const CcUiRequest &req, CcUiResult *out) = 0;
};

/* Deterministic recording service: used by self-tests and as a reference for
 * shell implementers.  Returns a canned result and logs every request. */
class RecordingUiService : public ICoreUiService
{
public:
    bool Request(const CcUiRequest &req, CcUiResult *out) override;

    int Count() const { return static_cast<int>(m_requests.size()); }
    const std::vector<CcUiRequest> &Requests() const { return m_requests; }
    void Reset() { m_requests.clear(); m_lastAccepted = false; m_lastValue = CcString(); }

    /* Test hook: configure the canned answer returned by the next Request. */
    void SetAnswer(bool accepted, const CcString &value)
    {
        m_lastAccepted = accepted;
        m_lastValue = value;
    }
    bool LastAccepted() const { return m_lastAccepted; }
    const CcString &LastValue() const { return m_lastValue; }

private:
    std::vector<CcUiRequest> m_requests;
    bool     m_lastAccepted;
    CcString m_lastValue;
};

const char *CoreUiRequestName(int kind);

}} /* namespace NsCChart::Core */

#endif /* CCHART_CORE_UISERVICE_H */
