#ifndef CCHART_CORE_EFFECTCORE_H
#define CCHART_CORE_EFFECTCORE_H

/* CChartCore P5c - platform-neutral effect descriptors and degradation rules.
 *
 * Header-only for the same reason as TextCore.h: no change to cchartcore.lib,
 * the P0-P5b gate chain, or the Linux 8/8 byte-parity driver.  The Core owns
 * the semantic description (what a gradient/arrow/image means and how to
 * degrade it); platform/ owns rasterisation.
 *
 * BlendRgba() is integer-only and deterministic on MSVC and GCC, so it can be
 * used as a cross-backend alpha-compositing oracle.  Pure ASCII, no platform
 * headers, no floating point in the tested path.
 */
#include "CoreTypes.h"
#include <cmath>

namespace NsCChart { namespace Core {

enum CcGradientKind
{
    kGradientLinearH = 0,
    kGradientLinearV = 1,
    kGradientRadial  = 2
};

struct CcGradientDesc
{
    int     kind;      /* CcGradientKind */
    CcColor c0, c1;    /* start / end colour (RGBA) */
    double  cx, cy;    /* radial centre, normalised 0..1 inside the rect */
    double  radius;    /* radial radius, normalised to max(rect.w, rect.h) */

    CcGradientDesc()
        : kind(kGradientLinearH),
          c0(255, 255, 255, 255), c1(0, 0, 0, 255),
          cx(0.5), cy(0.5), radius(0.5) {}
};

/* Capability bits for P5c effects.  Deliberately a SEPARATE mask from
 * CanvasCapBits: kCapAll stays 0x00FF so P5a/P5b capability assertions do not
 * move.  A backend reports these through ICanvas::EffectCaps(). */
enum CcEffectCapBits
{
    kEffectRadialGradient = 0x0001,
    kEffectArrow          = 0x0002,
    kEffectAlphaBlend     = 0x0004,
    kEffectPngImage       = 0x0008,
    kEffectGlyphMetrics   = 0x0010,
    kEffectAll            = 0x001F
};

/* Src-over alpha compositing with integer rounding, 8-bit per channel.
 * outA = sa + da*(1-sa); outC = (srcC*sa + dstC*da*(1-sa)) / outA.
 * All intermediate products fit in 32-bit unsigned (max 255*255*255). */
inline CcColor BlendRgba(const CcColor &src, const CcColor &dst)
{
    const unsigned sa = (unsigned)src.a;
    const unsigned da = (unsigned)dst.a;
    if(sa == 0) return dst;
    if(sa == 255) return src;

    const unsigned inv = 255u - sa;
    const unsigned oa  = sa + (da * inv + 127u) / 255u;
    if(oa == 0) return CcColor(0, 0, 0, 0);

    const unsigned denom = oa * 255u;
    const unsigned half  = denom / 2u;
    CcColor out;
    out.r = (unsigned char)((src.r * sa * 255u + dst.r * da * inv + half) / denom);
    out.g = (unsigned char)((src.g * sa * 255u + dst.g * da * inv + half) / denom);
    out.b = (unsigned char)((src.b * sa * 255u + dst.b * da * inv + half) / denom);
    out.a = (unsigned char)oa;
    return out;
}

struct CcArrowDesc
{
    CcPoint from, to;
    double  headLen;       /* length of each wing from the tip */
    double  headAngleRad;  /* half-angle at the tip */
    int     style;         /* 0 = filled, 1 = outline */

    CcArrowDesc()
        : from(0, 0), to(0, 0), headLen(8.0), headAngleRad(0.5), style(0) {}
};

/* Compute the two arrow-wing endpoints.  Geometry is checked by symmetry and
 * length inside one backend; no atan2 is used, so there is no quadrant
 * ambiguity.  Cross-compiler bit parity is NOT claimed for cos/sin results. */
inline void ArrowWings(const CcArrowDesc &a, CcPoint out[2])
{
    const double dx = a.to.x - a.from.x;
    const double dy = a.to.y - a.from.y;
    const double len = std::sqrt(dx * dx + dy * dy);
    if(len <= 0.0)
    {
        out[0] = a.to;
        out[1] = a.to;
        return;
    }
    const double ux = dx / len, uy = dy / len;
    const double c = std::cos(a.headAngleRad);
    const double s = std::sin(a.headAngleRad);
    /* Rotate the reverse direction by +/- half-angle. */
    out[0] = CcPoint(a.to.x + a.headLen * (-ux * c + uy * s),
                     a.to.y + a.headLen * (-uy * c - ux * s));
    out[1] = CcPoint(a.to.x + a.headLen * (-ux * c - uy * s),
                     a.to.y + a.headLen * (-uy * c + ux * s));
}

/* If the backend lacks radial gradients, degrade to a linear vertical
 * gradient between the same two colours.  This is a REPORTED degradation,
 * not a silent no-op: tests assert the returned kind. */
inline CcGradientDesc DegradeGradient(const CcGradientDesc &g, unsigned effectCaps)
{
    CcGradientDesc out = g;
    if(out.kind == kGradientRadial && !(effectCaps & kEffectRadialGradient))
        out.kind = kGradientLinearV;
    return out;
}

/* Image slot descriptor.  format 0 = PNG bytes registered with the platform
 * backend; a missing slot is degraded by the backend to the deterministic
 * id-derived placeholder already used by P5b. */
struct CcImageSlot
{
    int id;
    int width, height;
    int format;   /* 0 = PNG */
    CcImageSlot(int i = 0, int w = 16, int h = 12, int f = 0)
        : id(i), width(w), height(h), format(f) {}
};

inline CcImageSlot MissingImageSlot(int id)
{
    return CcImageSlot(id, 16, 12, 0);
}

}} /* namespace NsCChart::Core */

#endif /* CCHART_CORE_EFFECTCORE_H */
