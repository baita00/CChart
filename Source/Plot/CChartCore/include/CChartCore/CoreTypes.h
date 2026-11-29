#ifndef CCHART_CORE_TYPES_H
#define CCHART_CORE_TYPES_H

/* Platform-neutral POD types for CChartCore.
 * No HWND/HDC/RECT/POINT/COLORREF/TCHAR and no Windows header dependency.
 * New files are UTF-8; legacy GBK library sources remain untouched.
 */
#include <cstdint>
#include <string>

namespace NsCChart { namespace Core {

struct CcPoint
{
    double x, y;
    CcPoint(double px = 0.0, double py = 0.0) : x(px), y(py) {}
};

struct CcSize
{
    double w, h;
    CcSize(double pw = 0.0, double ph = 0.0) : w(pw), h(ph) {}
};

struct CcRect
{
    double x, y, w, h;
    CcRect(double px = 0.0, double py = 0.0, double pw = 0.0, double ph = 0.0)
        : x(px), y(py), w(pw), h(ph) {}

    double Left()   const { return x; }
    double Top()    const { return y; }
    double Right()  const { return x + w; }
    double Bottom() const { return y + h; }

    CcRect Normalized() const
    {
        CcRect r(*this);
        if(r.w < 0) { r.x += r.w; r.w = -r.w; }
        if(r.h < 0) { r.y += r.h; r.h = -r.h; }
        return r;
    }

    bool Contains(const CcPoint &p) const
    {
        CcRect r = Normalized();
        return p.x >= r.x && p.x <= r.Right() && p.y >= r.y && p.y <= r.Bottom();
    }
};

struct CcColor
{
    std::uint8_t r, g, b, a;
    CcColor(std::uint8_t pr = 0, std::uint8_t pg = 0,
            std::uint8_t pb = 0, std::uint8_t pa = 255)
        : r(pr), g(pg), b(pb), a(pa) {}
};

/* char32_t, not wchar_t: Windows uses 2-byte wchar_t while Linux/macOS use 4. */
typedef std::u32string CcString;

}} /* namespace NsCChart::Core */

#endif /* CCHART_CORE_TYPES_H */
