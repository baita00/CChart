#ifndef CCHART_CORE_TICKMATH_H
#define CCHART_CORE_TICKMATH_H

/* Platform-neutral, bit-exact mirror of the shipped library's numeric tick
 * math (PlotUtility.cpp: NiceTickStep / ComputeNiceTicks, NT-3 patch).
 * P1 reconciles this against the real Plotu.lib via snapshot; NO legacy code
 * is modified and nothing here is linked into CChart.dll / Plotu.lib.
 */
namespace NsCChart { namespace Core {

struct CcTickFrame
{
    double step;      /* nice step; 0.0 when the algorithm guards out */
    double tickMin;   /* aligned lower bound */
    double tickMax;   /* aligned upper bound */
    int    nTicks;    /* CAxis convention: intervals - 1 */
    int    nMinor;    /* always 5 in the shipped algorithm */

    CcTickFrame()
        : step(0.0), tickMin(0.0), tickMax(0.0), nTicks(0), nMinor(5) {}
};

class TickMathCore
{
public:
    /* Mirror of void SetTickCalcMode(int): clamps to [0,2]. */
    static int ClampMode(int mode);

    /* Mirror of double NiceTickStep(dMin, dMax, nTargetTicks). */
    static double NiceTickStep(double lo, double hi, int target);

    /* Mirror of void ComputeNiceTicks(dMin, dMax, nTargetTicks, ...). */
    static CcTickFrame ComputeNiceTicks(double lo, double hi, int target);
};

}} /* namespace NsCChart::Core */

#endif /* CCHART_CORE_TICKMATH_H */
