#ifndef CCHART_CORE_TEXTCORE_H
#define CCHART_CORE_TEXTCORE_H

/* CChartCore P5c - platform-neutral text metrics / font boundary.
 *
 * Header-only on purpose: adding a .cpp to cchartcore.lib would change the
 * static library consumed by the P0-P5b gates and by the Linux 8/8 byte-parity
 * driver.  Keeping the P5c contract inline keeps every existing gate frozen
 * while still making the abstraction part of the public Core include tree.
 *
 * Contract inherited from the route-2 GL3D text work (do NOT "fix" these):
 *   - gmptGlyphOrigin.y is POSITIVE above the baseline in the GDI contract.
 *     A Cairo y_bearing is negative and must be negated by the backend before
 *     it reaches this layer.  Feeding a raw Cairo bearing here drops every
 *     glyph one em below the baseline.
 *   - coverage alpha is normalised to 0..255.  Raw GDI GGO_GRAY8 delivers
 *     0..64 and must be scaled by the backend; clamping to 0..64 here would
 *     darken text to ~25% opacity and made the 3D titles nearly invisible.
 *   - UTF-32 (char32_t) is the only text currency crossing the Core boundary.
 *   - A GBK / non-printable-ASCII font face is invalid; fall back to
 *     DejaVu Sans instead of rendering invisible 1x1 blanks.
 *
 * Pure ASCII, platform-free POD: no HDC/HFONT/GLYPHMETRICS/cairo types.
 */
#include "CoreTypes.h"

namespace NsCChart { namespace Core {

/* One glyph, expressed in the GDI GLYPHMETRICS coordinate contract. */
struct CcGlyphMetrics
{
    int blackW;     /* gmBlackBoxX                                    */
    int blackH;     /* gmBlackBoxY                                    */
    int originX;    /* gmptGlyphOrigin.x, ink left offset from pen    */
    int originY;    /* gmptGlyphOrigin.y, POSITIVE upward from baseline*/
    int advanceX;   /* gmCellIncX                                     */
    int advanceY;   /* gmCellIncY                                     */
    int alphaMin;   /* normalised coverage 0..255                     */
    int alphaMax;   /* normalised coverage 0..255                     */

    CcGlyphMetrics()
        : blackW(0), blackH(0), originX(0), originY(0),
          advanceX(0), advanceY(0), alphaMin(0), alphaMax(0) {}

    bool CoverageValid() const
    {
        return alphaMin >= 0 && alphaMax >= alphaMin && alphaMax <= 255;
    }
    bool Visible() const { return blackW > 0 && blackH > 0; }
};

/* Whole-run aggregate produced by MeasureTextRun(). */
struct CcTextMetrics
{
    int glyphCount;     /* non-NUL codepoints measured                */
    int visibleGlyphs;  /* glyphs with a non-empty black box          */
    int advanceX;       /* pen advance, screen pixels                 */
    int inkLeft, inkTop, inkRight, inkBottom; /* screen-space ink box  */

    CcTextMetrics()
        : glyphCount(0), visibleGlyphs(0), advanceX(0),
          inkLeft(0), inkTop(0), inkRight(0), inkBottom(0) {}
};

/* Platform-neutral font slot.  family is UTF-32; the default is the same
 * DejaVu Sans fallback the route-2 2D shim and 3D glyph provider install. */
struct CcFontDesc
{
    CcString family;
    int heightPx;
    int weight;         /* 400 normal, 700 bold */
    int style;          /* bit0 italic, bit1 underline */

    CcFontDesc()
        : family(U"DejaVu Sans"), heightPx(12), weight(400), style(0) {}
};

/* True only for a non-empty printable ASCII face name.  A GBK name has bytes
 * >= 0x80 and is rejected, which is exactly the route-2 fallback condition. */
inline bool IsPrintableAsciiName(const char *bytes, int len)
{
    if(!bytes || len <= 0) return false;
    for(int i = 0; i < len; ++i)
    {
        const unsigned char c = (unsigned char)bytes[i];
        if(c < 0x20 || c > 0x7E) return false;
    }
    return true;
}

inline CcString ResolveFontFamilyBytes(const char *bytes, int len)
{
    if(!IsPrintableAsciiName(bytes, len)) return CcString(U"DejaVu Sans");
    CcString out;
    for(int i = 0; i < len; ++i) out.push_back((char32_t)(unsigned char)bytes[i]);
    return out;
}

/* Platform text-metrics provider.  Implemented in platform/ (GDI / Cairo),
 * never in cchartcore.lib.  One call per UTF-32 codepoint keeps the contract
 * identical on every backend and makes per-glyph diffing possible. */
class IFontMetrics
{
public:
    virtual ~IFontMetrics() {}
    virtual bool MeasureGlyph(unsigned int cp, int fontId,
                              CcGlyphMetrics &out) const = 0;
};

/* Deterministic run aggregation.  Returns false when any glyph failed or
 * reported coverage outside 0..255, but still accumulates the rest so a test
 * can report exactly which probe broke the contract. */
inline bool MeasureTextRun(const IFontMetrics &m, const char32_t *text, int len,
                           int fontId, CcTextMetrics &out)
{
    out = CcTextMetrics();
    if(!text || len <= 0) return false;

    bool ok = true;
    bool haveInk = false;
    int penX = 0;
    for(int i = 0; i < len; ++i)
    {
        const unsigned int cp = (unsigned int)text[i];
        if(cp == 0) break;
        CcGlyphMetrics gm;
        if(!m.MeasureGlyph(cp, fontId, gm))
        {
            ok = false;
            continue;
        }
        if(!gm.CoverageValid()) ok = false;

        ++out.glyphCount;
        out.advanceX += gm.advanceX;

        if(gm.Visible())
        {
            ++out.visibleGlyphs;
            const int l = penX + gm.originX;
            const int b = gm.originY;             /* y-up origin */
            const int t = b - gm.blackH;          /* top edge in y-up space */
            const int r = l + gm.blackW;
            if(!haveInk)
            {
                out.inkLeft = l; out.inkTop = t;
                out.inkRight = r; out.inkBottom = b;
                haveInk = true;
            }
            else
            {
                if(l < out.inkLeft) out.inkLeft = l;
                if(t < out.inkTop) out.inkTop = t;
                if(r > out.inkRight) out.inkRight = r;
                if(b > out.inkBottom) out.inkBottom = b;
            }
        }
        penX += gm.advanceX;
    }
    return ok && out.glyphCount > 0;
}

/* Language probes.  Codepoints are written as escapes so this file stays
 * pure ASCII; label is an ASCII test identifier, never a displayed caption. */
struct CcTextProbe
{
    const char *label;
    CcString text;
};

inline int TextProbeCount() { return 3; }

inline CcTextProbe TextProbe(int i)
{
    CcTextProbe p;
    p.label = "";
    switch(i)
    {
    case 0:
        p.label = "latin";
        p.text = U"Chart";
        break;
    case 1:
        p.label = "cjk_short";                 /* U+56FE U+8868 */
        p.text = CcString(1, (char32_t)0x56FE) + (char32_t)0x8868;
        break;
    case 2:
        p.label = "cjk_axis";                  /* U+5750 U+6807 U+8F74 */
        p.text = CcString(1, (char32_t)0x5750) +
                 (char32_t)0x6807 + (char32_t)0x8F74;
        break;
    default:
        break;
    }
    return p;
}

}} /* namespace NsCChart::Core */

#endif /* CCHART_CORE_TEXTCORE_H */
