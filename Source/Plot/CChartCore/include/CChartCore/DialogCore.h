#ifndef CCHART_CORE_DIALOG_H
#define CCHART_CORE_DIALOG_H

/* CChartCore P5f-full - platform-neutral dialog contract.
 *
 * The legacy CChart owns 82 native dialog templates (986 controls) and 22
 * property-page closures.  This header describes them as POD data and gives a
 * deterministic router that a platform shell (Win32 or wxGTK) realises with
 * its own widgets.  No HWND/HMENU/wx/GTK/RECT/COLORREF crosses this boundary.
 *
 * Header-only: nothing enters cchartcore.lib.  Pure ASCII; all Chinese text
 * is carried as UTF-32 escape sequences in the generated catalog data.
 *
 * Layering:
 *   CcDialogCatalog  - templates + closures, find / validate / fingerprint
 *   CcDialogState    - in-memory control values, deterministic apply/save
 *   IDialogShellHost - shell implements widget creation and modal loop
 *   DialogRouter     - request -> host call -> result, traceable
 */
#include "CoreTypes.h"
#include <cstdint>
#include <string>
#include <vector>

namespace NsCChart { namespace Core {

/* --- control kinds (mirrors the legacy .rc statement types) --------------- */

enum CcDlgControlType
{
    kDlgCtrlLText = 0,   /* left-aligned static                        */
    kDlgCtrlCText,       /* centered static                            */
    kDlgCtrlEdit,        /* edit box                                   */
    kDlgCtrlCombo,       /* combo box                                  */
    kDlgCtrlGroupBox,    /* group frame                                */
    kDlgCtrlPushButton,  /* button                                     */
    kDlgCtrlIcon,        /* icon placeholder                           */
    kDlgCtrlCustom       /* CONTROL with a WNDCLASS                    */
};

enum CcDlgControlClass
{
    kDlgClsNone = 0,
    kDlgClsButton,
    kDlgClsColorControl,  /* legacy colorcontrol custom WNDCLASS       */
    kDlgClsTab,           /* SysTabControl32                            */
    kDlgClsTrackBar,      /* msctls_trackbar32                          */
    kDlgClsStatic
};

struct CcDlgControl
{
    int       id;          /* -1 for static IDC-less controls           */
    CcString  idName;
    int       type;        /* CcDlgControlType                          */
    int       cls;         /* CcDlgControlClass                         */
    CcString  text;
    int       x, y, w, h;  /* dialog units, top-left origin             */
    CcString  style;       /* original .rc style expression, ASCII      */
    bool      initialChecked;
    std::vector<CcString> comboItems;

    CcDlgControl()
        : id(0), type(kDlgCtrlLText), cls(kDlgClsNone),
          x(0), y(0), w(0), h(0), initialChecked(false) {}
};

struct CcDlgTemplate
{
    int       id;          /* legacy IDD_ numeric value                 */
    CcString  name;        /* IDD_ symbolic name                        */
    CcString  title;       /* decoded from codepage                     */
    int       width, height;
    int       codepage;    /* 1252 or 936 in the source catalog        */
    std::vector<CcDlgControl> controls;

    CcDlgTemplate() : id(0), width(0), height(0), codepage(1252) {}

    const CcDlgControl *Find(int controlId) const
    {
        for(std::size_t i = 0; i < controls.size(); ++i)
            if(controls[i].id == controlId) return &controls[i];
        return 0;
    }
};

struct CcDlgClosure
{
    int       templateId;
    CcString  templateName;
    CcString  dlgProc;
    std::vector<CcString> setupFunctions;
    std::vector<CcString> saveFunctions;
    std::vector<int>      initializedIdcs;
    std::vector<int>      requiredIdcs;
    std::vector<int>      missingIdcs;
    bool      closed;
    bool      runtimeInitSeen;

    CcDlgClosure() : templateId(0), closed(false), runtimeInitSeen(false) {}

    bool HasRequired(int id) const
    {
        for(std::size_t i = 0; i < requiredIdcs.size(); ++i)
            if(requiredIdcs[i] == id) return true;
        return false;
    }
};

/* --- catalog: all templates and closures, immutable after Build ----------- */

class CcDialogCatalog
{
public:
    void AddTemplate(const CcDlgTemplate &t) { m_templates.push_back(t); }
    void AddClosure(const CcDlgClosure &c)   { m_closures.push_back(c); }

    int templateCount() const { return static_cast<int>(m_templates.size()); }
    int controlCount() const
    {
        int n = 0;
        for(std::size_t i = 0; i < m_templates.size(); ++i)
            n += static_cast<int>(m_templates[i].controls.size());
        return n;
    }
    int closureCount() const { return static_cast<int>(m_closures.size()); }

    const CcDlgTemplate *FindTemplate(int id) const
    {
        for(std::size_t i = 0; i < m_templates.size(); ++i)
            if(m_templates[i].id == id) return &m_templates[i];
        return 0;
    }
    const CcDlgClosure *FindClosure(int templateId) const
    {
        for(std::size_t i = 0; i < m_closures.size(); ++i)
            if(m_closures[i].templateId == templateId) return &m_closures[i];
        return 0;
    }
    const std::vector<CcDlgTemplate> &Templates() const { return m_templates; }
    const std::vector<CcDlgClosure>  &Closures()  const { return m_closures;  }

    /* Structural validation: unique template ids, every closure has a
     * template, every required IDC exists, every missing IDC is really
     * absent.  Returns false with a short ASCII reason on failure. */
    bool Validate(std::string *why) const
    {
        for(std::size_t i = 0; i < m_templates.size(); ++i)
        {
            for(std::size_t j = i + 1; j < m_templates.size(); ++j)
                if(m_templates[i].id == m_templates[j].id)
                {
                    if(why) *why = "duplicate template id";
                    return false;
                }
        }
        for(std::size_t i = 0; i < m_closures.size(); ++i)
        {
            const CcDlgTemplate *t = FindTemplate(m_closures[i].templateId);
            if(!t)
            {
                if(why) *why = "closure without template";
                return false;
            }
            for(std::size_t j = 0; j < m_closures[i].requiredIdcs.size(); ++j)
                if(!t->Find(m_closures[i].requiredIdcs[j]))
                {
                    if(why) *why = "required IDC absent";
                    return false;
                }
            for(std::size_t j = 0; j < m_closures[i].missingIdcs.size(); ++j)
                if(t->Find(m_closures[i].missingIdcs[j]))
                {
                    if(why) *why = "missing IDC present";
                    return false;
                }
        }
        if(why) why->clear();
        return true;
    }

    /* FNV-1a over ids, geometry and decoded UTF-32 text.  Stable across
     * MSVC/GCC because it never hashes pointers, locale or float output. */
    std::uint32_t Fingerprint() const
    {
        std::uint32_t h = 2166136261u;
        for(std::size_t i = 0; i < m_templates.size(); ++i)
        {
            const CcDlgTemplate &t = m_templates[i];
            MixInt(h, t.id); MixInt(h, t.width); MixInt(h, t.height);
            MixInt(h, t.codepage); MixText(h, t.name); MixText(h, t.title);
            MixInt(h, static_cast<int>(t.controls.size()));
            for(std::size_t k = 0; k < t.controls.size(); ++k)
            {
                const CcDlgControl &c = t.controls[k];
                MixInt(h, c.id); MixInt(h, c.type); MixInt(h, c.cls);
                MixInt(h, c.x); MixInt(h, c.y); MixInt(h, c.w); MixInt(h, c.h);
                MixInt(h, c.initialChecked ? 1 : 0);
                MixText(h, c.idName); MixText(h, c.text); MixText(h, c.style);
                for(std::size_t q = 0; q < c.comboItems.size(); ++q)
                    MixText(h, c.comboItems[q]);
            }
        }
        for(std::size_t i = 0; i < m_closures.size(); ++i)
        {
            const CcDlgClosure &c = m_closures[i];
            MixInt(h, c.templateId);
            MixText(h, c.templateName); MixText(h, c.dlgProc);
            MixInt(h, static_cast<int>(c.setupFunctions.size()));
            for(std::size_t k = 0; k < c.setupFunctions.size(); ++k)
                MixText(h, c.setupFunctions[k]);
            MixInt(h, static_cast<int>(c.saveFunctions.size()));
            for(std::size_t k = 0; k < c.saveFunctions.size(); ++k)
                MixText(h, c.saveFunctions[k]);
            MixInt(h, static_cast<int>(c.initializedIdcs.size()));
            for(std::size_t k = 0; k < c.initializedIdcs.size(); ++k)
                MixInt(h, c.initializedIdcs[k]);
            MixInt(h, static_cast<int>(c.requiredIdcs.size()));
            for(std::size_t k = 0; k < c.requiredIdcs.size(); ++k)
                MixInt(h, c.requiredIdcs[k]);
            MixInt(h, c.closed ? 1 : 0);
            MixInt(h, c.runtimeInitSeen ? 1 : 0);
        }
        return h;
    }

private:
    static void MixByte(std::uint32_t &h, unsigned char b)
    {
        h ^= static_cast<std::uint32_t>(b);
        h *= 16777619u;
    }
    static void MixInt(std::uint32_t &h, int v)
    {
        const std::uint32_t u = static_cast<std::uint32_t>(v);
        MixByte(h, static_cast<unsigned char>(u & 0xFFu));
        MixByte(h, static_cast<unsigned char>((u >> 8) & 0xFFu));
        MixByte(h, static_cast<unsigned char>((u >> 16) & 0xFFu));
        MixByte(h, static_cast<unsigned char>((u >> 24) & 0xFFu));
    }
    static void MixText(std::uint32_t &h, const CcString &s)
    {
        MixInt(h, static_cast<int>(s.size()));
        for(std::size_t i = 0; i < s.size(); ++i)
        {
            const std::uint32_t cp = static_cast<std::uint32_t>(s[i]);
            MixInt(h, static_cast<int>(cp));
        }
    }
    std::vector<CcDlgTemplate> m_templates;
    std::vector<CcDlgClosure>  m_closures;
};

/* --- dialog state: value round-trip without any widget ------------------- */

struct CcDlgValue
{
    int       controlId;
    CcString  text;
    int       checked;      /* 0/1 for button-like controls             */
    int       comboSel;     /* selected combo index, -1 if none         */
    unsigned  color;        /* 0x00RRGGBB, only for colorcontrol        */

    CcDlgValue() : controlId(0), checked(0), comboSel(-1), color(0) {}
};

class CcDialogState
{
public:
    CcDialogState() : m_templateId(0), m_dirty(false) {}

    bool Open(const CcDialogCatalog &cat, int templateId)
    {
        const CcDlgTemplate *t = cat.FindTemplate(templateId);
        if(!t) return false;
        m_templateId = templateId;
        m_values.clear();
        for(std::size_t i = 0; i < t->controls.size(); ++i)
        {
            const CcDlgControl &c = t->controls[i];
            if(c.id < 0) continue;
            CcDlgValue v;
            v.controlId = c.id;
            v.text = c.text;
            v.checked = c.initialChecked ? 1 : 0;
            v.comboSel = c.comboItems.empty() ? -1 : 0;
            m_values.push_back(v);
        }
        m_dirty = false;
        return true;
    }

    int templateId() const { return m_templateId; }
    bool dirty() const { return m_dirty; }
    int count() const { return static_cast<int>(m_values.size()); }

    CcDlgValue *Find(int controlId)
    {
        for(std::size_t i = 0; i < m_values.size(); ++i)
            if(m_values[i].controlId == controlId) return &m_values[i];
        return 0;
    }
    const CcDlgValue *Find(int controlId) const
    {
        for(std::size_t i = 0; i < m_values.size(); ++i)
            if(m_values[i].controlId == controlId) return &m_values[i];
        return 0;
    }

    bool SetText(int controlId, const CcString &text)
    {
        CcDlgValue *v = Find(controlId);
        if(!v) return false;
        v->text = text; m_dirty = true; return true;
    }
    bool SetChecked(int controlId, int checked)
    {
        CcDlgValue *v = Find(controlId);
        if(!v) return false;
        v->checked = checked ? 1 : 0; m_dirty = true; return true;
    }
    bool SetCombo(int controlId, int sel)
    {
        CcDlgValue *v = Find(controlId);
        if(!v) return false;
        v->comboSel = sel; m_dirty = true; return true;
    }
    bool SetColor(int controlId, unsigned rgb)
    {
        CcDlgValue *v = Find(controlId);
        if(!v) return false;
        v->color = rgb; m_dirty = true; return true;
    }
    void ClearDirty() { m_dirty = false; }

    const std::vector<CcDlgValue> &Values() const { return m_values; }

private:
    int m_templateId;
    bool m_dirty;
    std::vector<CcDlgValue> m_values;
};

/* --- shell host: platform side implements real widgets ------------------- */

class IDialogShellHost
{
public:
    virtual ~IDialogShellHost() {}
    virtual bool CreateTemplate(const CcDlgTemplate &tpl,
                                const CcDlgClosure *closure) = 0;
    virtual bool PushValue(const CcDlgValue &v) = 0;
    virtual bool PullValue(int controlId, CcDlgValue *out) = 0;
    virtual bool ShowModal(const CcDlgTemplate &tpl, CcDialogState *state) = 0;
    virtual void Note(const char *step) = 0;   /* ASCII trace for gates      */
};

/* Deterministic recording host: reference implementation for real shells. */
class RecordingDialogHost : public IDialogShellHost
{
public:
    RecordingDialogHost()
        : creates(0), pushes(0), pulls(0), modals(0), failCreate(false),
          failPush(false), failPull(false), failModal(false) {}

    bool CreateTemplate(const CcDlgTemplate &, const CcDlgClosure *) override
    {
        Note("CREATE");
        if(failCreate) return false;
        ++creates; return true;
    }
    bool PushValue(const CcDlgValue &) override
    {
        if(failPush) return false;
        ++pushes; return true;
    }
    bool PullValue(int, CcDlgValue *out) override
    {
        if(failPull) return false;
        ++pulls;
        if(out) out->checked = 1;
        return true;
    }
    bool ShowModal(const CcDlgTemplate &, CcDialogState *state) override
    {
        Note("MODAL");
        if(failModal) return false;
        ++modals;
        if(state) state->ClearDirty();
        return true;
    }
    void Note(const char *step) override { trace.push_back(step ? step : ""); }

    int creates, pushes, pulls, modals;
    bool failCreate, failPush, failPull, failModal;
    std::vector<std::string> trace;
};

/* --- request / result / router ------------------------------------------- */

enum CcDlgRequestKind
{
    kDlgReqNone = 0,
    kDlgReqOpen,      /* create widgets and show modal                     */
    kDlgReqApply,     /* push state into widgets, then pull back           */
    kDlgReqCancel     /* discard state                                     */
};

struct CcDlgRequest
{
    int kind;
    int templateId;
    CcDlgRequest() : kind(kDlgReqNone), templateId(0) {}
};

struct CcDlgResult
{
    bool accepted;
    int  templateId;
    int  pushed, pulled;
    CcDlgResult() : accepted(false), templateId(0), pushed(0), pulled(0) {}
};

class DialogRouter
{
public:
    DialogRouter(const CcDialogCatalog *catalog, IDialogShellHost *host)
        : m_catalog(catalog), m_host(host) {}

    CcDlgResult Route(const CcDlgRequest &req, CcDialogState *state)
    {
        CcDlgResult r;
        if(!m_catalog || !m_host || !state) return r;
        const CcDlgTemplate *tpl = m_catalog->FindTemplate(req.templateId);
        if(!tpl) return r;
        r.templateId = req.templateId;

        if(req.kind == kDlgReqOpen)
        {
            if(!state->Open(*m_catalog, req.templateId)) return r;
            if(!m_host->CreateTemplate(*tpl,
                    m_catalog->FindClosure(req.templateId))) return r;
            const std::vector<CcDlgValue> &vals = state->Values();
            for(std::size_t i = 0; i < vals.size(); ++i)
                if(!m_host->PushValue(vals[i])) return r;
            if(!m_host->ShowModal(*tpl, state)) return r;
            for(std::size_t i = 0; i < vals.size(); ++i)
            {
                CcDlgValue v;
                v.controlId = vals[i].controlId;
                if(!m_host->PullValue(vals[i].controlId, &v)) return r;
                v.controlId = vals[i].controlId;  /* shell may leave it unset */
                CcDlgValue *slot = state->Find(vals[i].controlId);
                if(slot) *slot = v;
                ++r.pulled;
            }
            r.pushed = static_cast<int>(vals.size());
            r.accepted = true;
        }
        else if(req.kind == kDlgReqApply)
        {
            if(state->templateId() != req.templateId) return r;
            const std::vector<CcDlgValue> &vals = state->Values();
            for(std::size_t i = 0; i < vals.size(); ++i)
                if(!m_host->PushValue(vals[i])) return r;
            r.pushed = static_cast<int>(vals.size());
            r.accepted = true;
        }
        else if(req.kind == kDlgReqCancel)
        {
            state->ClearDirty();
            r.accepted = true;
        }
        return r;
    }

private:
    const CcDialogCatalog *m_catalog;
    IDialogShellHost      *m_host;
};

}} /* namespace NsCChart::Core */

#endif /* CCHART_CORE_DIALOG_H */
