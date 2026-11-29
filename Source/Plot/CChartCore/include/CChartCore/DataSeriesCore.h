#ifndef CCHART_CORE_DATASERIES_H
#define CCHART_CORE_DATASERIES_H

/* Platform-neutral mirror of the numeric part of CPlotData: an append-only
 * (x,y) series plus running min/max aggregation (GetRangeDB semantics are a
 * pure min/max over stored X and Y, see PlotDataBase.h:474-511).
 * No SQLite, no GDI, no Win32 types. P1 mirrors numbers only; storage backend
 * remains a platform concern.
 */
#include "CoreTypes.h"
#include <vector>

namespace NsCChart { namespace Core {

class DataSeriesCore
{
public:
    DataSeriesCore();

    void   Append(double x, double y);
    void   Clear();
    int    Count() const { return static_cast<int>(m_pts.size()); }

    double XAt(int i) const;
    double YAt(int i) const;

    bool   HasData() const { return !m_pts.empty(); }
    /* Returns false for an empty series; leaves outputs untouched. */
    bool   GetXRange(double &lo, double &hi) const { return RangeOf(0, lo, hi); }
    bool   GetYRange(double &lo, double &hi) const { return RangeOf(1, lo, hi); }

    /* Running aggregate snapshot without exposing storage layout. */
    struct Aggregate
    {
        int    count;
        double xMin, xMax, yMin, yMax;
        Aggregate() : count(0), xMin(0), xMax(0), yMin(0), yMax(0) {}
    };
    Aggregate AggregateOf() const;

private:
    bool RangeOf(int dim, double &lo, double &hi) const;

    struct Pt { double x, y; Pt(double px = 0, double py = 0) : x(px), y(py) {} };
    std::vector<Pt> m_pts;
};

}} /* namespace NsCChart::Core */

#endif /* CCHART_CORE_DATASERIES_H */
