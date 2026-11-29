#ifndef CCHART_CORE_RANGE_H
#define CCHART_CORE_RANGE_H

/* Platform-neutral range, tick and data-to-client mapping.
 * Seed implementation for P0.  It does NOT modify the legacy CRange and is
 * NOT linked by any existing shell.  P1 will align it numerically with the
 * shipped library via snapshot tests before any consumer switches to it.
 */
#include "CoreTypes.h"
#include <vector>

namespace NsCChart { namespace Core {

class RangeCore
{
public:
    enum TickMode
    {
        kCChart = 0,
        kFloat  = 1,
        kNice   = 2
    };

    RangeCore();

    void   SetRange(double lo, double hi);
    double Lower() const { return m_lo; }
    double Upper() const { return m_hi; }
    void   GetRange(double &lo, double &hi) const { lo = m_lo; hi = m_hi; }
    void   Expand(double fraction);

    /* Pure layout decisions; the platform layer only executes drawing. */
    CcPoint ToClient(double x, double y, const CcRect &plotRect) const;
    double  FromClientX(double px, const CcRect &plotRect) const;
    double  FromClientY(double py, const CcRect &plotRect) const;

    void   CalcTicks(int preferredCount,
                     std::vector<double> &major,
                     std::vector<double> &minor) const;

    static double NiceStep(double rawStep);
    static void   SetTickMode(int mode);
    static int    TickModeValue();

private:
    double m_lo, m_hi;
    static int s_tickMode;
};

}} /* namespace NsCChart::Core */

#endif /* CCHART_CORE_RANGE_H */
