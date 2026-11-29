/*============================================================================*/
/*                                                                            */
/*                            C O P Y R I G H T                               */
/*                                                                            */
/*                       (C) Copyright 2006-2024 by                           */
/*                              Yang Guojun                                   */
/*                           All Rights Reserved                              */
/*                                                                            */
/*      The author assumes no responsibility for the use or reliability of    */
/*      his software.                                                         */
/*                                                                            */
/*============================================================================*/
////////////////////////////////////////////////////////////////////////////////
//                                  版权申明                                  //
//                         版权所有(C)2006-2024，杨国君                       //
//                                保留所有权利                                //
////////////////////////////////////////////////////////////////////////////////
/* ############################################################################################################################## */

#include "MyGdiPlus.h"

#include <windows.h>
#include <math.h>
#include <time.h>
#include <string>

#include "PlotUtility.h"
#include "mytime.h"
#include "MyConst.h"
#include "Global.h"

// For function GradientFill
#pragma comment(lib, "msimg32")

using namespace NsCChart;

Declare_Namespace_CChart

BOOL		__IsValidAddress(const void* lp, size_t nBytes, BOOL bReadWrite /* = TRUE */)
{
	// simple version using Win-32 APIs for pointer validation.
	return (lp != NULL && 	!IsBadReadPtr(lp, nBytes) && 
		(!bReadWrite || !IsBadWritePtr((LPVOID)lp, nBytes)));
}

bool		FloatEqual(double v1, double v2)
{
	return fabs(v1-v2)<=DBL_EPSILON*max(fabs(v1), fabs(v2));
}

bool		IsInteger(double val)
{
	return FloatEqual(val, MySign(val)>0.0?floor(val):ceil(val));
}

double		MySign(double val)
{
	return val>0.0?1.0:(val<0.0?-1.0:0.0);
}

double		Ipl_1D_Lin(double x, double x1, double x2, double v1, double v2)
{
	if(FloatEqual(x, x1))return v1;
	else if(FloatEqual(x, x2))return v2;
	
	if(FloatEqual(x2, x1))return (v1+v2)/2.0;
	return v1+(x-x1)*(v2-v1)/(x2-x1);
}

double		Ipl_1D_Lin(double x, double *px, double *pv)
{
	return Ipl_1D_Lin(x, px[0], px[1], pv[0], pv[1]);
}

//三阶非线性插值
//等距前向差分
double		FDif(int order, double *y, int len)
{
	if(order<=0 || order>len)return 0.0;
	
	if(order>1)
	{
		return FDif(order-1, y+1, len-1) - FDif(order-1, y, len-1);
	}
	else
	{
		return y[1] - y[0];
	}
}
//等距前向插值，各节点对应的x值分别为0, 1, 2, ......t的值对应x[0]+t*h,这里h为x相邻节点距离
double Ipl_FD(double t, double *y, int len)
{
	double ret, val;
	ret = y[0];
	val = 1.0;
	for(int i=1; i<=len-1; ++i)
	{
		val *= (t-i+1.0)/i;
		ret += val*FDif(i, y, i+2);
	}
	return ret;
}
//等距反向差分
double BDif(int order, double *y, int len)
{
	if(order<=0 || order>len)return 0.0;
	
	if(order>1)
	{
		return BDif(order-1, y, len) - BDif(order-1, y, len-1);
	}
	else
	{
		return y[len-1] - y[len-2];
	}
}
//等距反向插值，各节点对应的x值分别为0, 1, 2, ......t的值对应x[0]+t*h,这里h为x相邻节点距离
double Ipl_BD(double t, double *y, int len)
{
	int i;
	
	double ret, val;
	ret = y[len-1];// + t*d1 + t*(t-1.0)*d2/2.0;
	val = 1.0;
	for(i=1; i<=len-1; ++i)
	{
		val *= (t+i-1.0)/i;
		ret += val*BDif(i, y, len);
	}
	return ret;
}
//不等距差商
double GDif(int order, double *x, double *y, int len)
{
	if(order<=0 || order>=len)return 0.0;
	
	if(order>1)
	{
		return (GDif(order-1, x, y, len-1) - GDif(order-1, x+1, y+1, len-1))/(x[0] - x[order]);
	}
	else
	{
		return (y[1] - y[0])/(x[1] - x[0]);
	}
}
//不等距牛顿插值
double Ipl_Nl(double t, double *x, double *ya, int len)
{
	double ret, val;
	ret = ya[0];
	val = 1.0;
	for(int i=1; i<=len-1; ++i)
	{
		val *= (t - x[i-1]);
		ret += val*GDif(i, x, ya, i+1);
	}
	return ret;
}

//一维线性/非线性插值(nOrder阶非线性插值，需要nOrder+1个点，例如两个点只能是1阶线性插值)
double	Map1D(double fV, double *pGrid, double *pHeight, int nLen, bool bNonlin, int nOrder)
{
	int idx = GetGridIndex(fV, pGrid, nLen);
	if(idx>=0 && FloatEqual(fV, pGrid[idx]))return pHeight[idx];

	if(nLen<=0)
	{
		return 0.0;
	}
	else if(nLen==1)// 此方向只有1个格点，直接返回格点值
	{
		return pHeight[0];
	}
	else if(nLen==2)// 此方向只有2个格点，线性插值
	{
		return Ipl_1D_Lin(fV, pGrid, pHeight);
	}

	if(!bNonlin)
	{
		if(idx<0)idx=0;
		if(idx>nLen-2)idx=nLen-2;
		return Ipl_1D_Lin(fV, pGrid+idx, pHeight+idx);
	}

	if(nLen<=nOrder+1)//nOrder阶插值，需要nOrder+1个点，例如两个点只能是1阶线性插值
	{
		return Ipl_Nl(fV, pGrid, pHeight, nLen);
	}

	if(idx<0)idx=0;
	if(idx>nLen-nOrder-1)idx=nLen-nOrder-1;
	return Ipl_Nl(fV, pGrid+idx, pHeight+idx, nOrder+1);
}
//二维线性/非线性插值
//bXPrior=true时，pHeight的排列方式必须是按先行(x)后列(y)的顺序，反之亦然，亦即bXPrior的选择是和数据排列方式相关的
double		Map2D(double fX, double fY, double *pGx, int nLx, double *pGy, int nLy, double *pHeight, bool bXPrior, bool bNonlin, int nOrder)
{
	vector<double> vH;
	vH.resize(bXPrior?nLy:nLx);
	if(bNonlin)
	{
		for(int j=0; j<(bXPrior?nLy:nLx); ++j)
		{
			vH[j] = Map1D(bXPrior?fX:fY, bXPrior?pGx:pGy, pHeight+j*(bXPrior?nLx:nLy), bXPrior?nLx:nLy, bNonlin, nOrder); 
		}
		return Map1D(bXPrior?fY:fX, bXPrior?pGy:pGx, &vH[0], bXPrior?nLy:nLx, bNonlin, nOrder);
	}
	else
	{
		int idx = GetGridIndex(bXPrior?fY:fX, bXPrior?pGy:pGx, bXPrior?nLy:nLx);
		if(idx>=0 && FloatEqual(bXPrior?fY:fX, bXPrior?pGy[idx]:pGx[idx]))
		{
			return Map1D(bXPrior?fX:fY, bXPrior?pGx:pGy, pHeight+idx*(bXPrior?nLx:nLy), bXPrior?nLx:nLy, bNonlin, nOrder); 
		}

		int nLen = bXPrior?nLy:nLx;
		if(nLen<=0)
		{
			return 0.0;
		}
		else if(nLen==1)// 此方向只有1个格点，直接返回格点值
		{
			return Map1D(bXPrior?fX:fY, bXPrior?pGx:pGy, pHeight+0*(bXPrior?nLx:nLy), bXPrior?nLx:nLy, bNonlin, nOrder); 
		}
		else if(nLen==2)// 此方向只有2个格点，线性插值
		{
			double pV[2];
			pV[0] = Map1D(bXPrior?fX:fY, bXPrior?pGx:pGy, pHeight+0*(bXPrior?nLx:nLy), bXPrior?nLx:nLy, bNonlin, nOrder); 
			pV[1] = Map1D(bXPrior?fX:fY, bXPrior?pGx:pGy, pHeight+1*(bXPrior?nLx:nLy), bXPrior?nLx:nLy, bNonlin, nOrder); 
			return Ipl_1D_Lin(bXPrior?fY:fX, bXPrior?pGy:pGx, pV);
		}
		else//为简化，这里只用两点插值
		{
			if(idx<0)idx=0;
			if(idx>=nLen)idx = nLen-2;
			double pV[2];
			pV[0] = Map1D(bXPrior?fX:fY, bXPrior?pGx:pGy, pHeight+(idx+0)*(bXPrior?nLx:nLy), bXPrior?nLx:nLy, bNonlin, nOrder); 
			pV[1] = Map1D(bXPrior?fX:fY, bXPrior?pGx:pGy, pHeight+(idx+1)*(bXPrior?nLx:nLy), bXPrior?nLx:nLy, bNonlin, nOrder); 
			return Ipl_1D_Lin(bXPrior?fY:fX, bXPrior?(pGy+idx):(pGx+idx), pV);
		}
	}
}

COLORREF		Ipl_Color(double x, double x1, double x2, COLORREF cr1, COLORREF cr2)
{
	short r,g,b;
	short c1, c2;

	if(FloatEqual(x2, x1)) return cr1; // [FIX GH3] avoid div-by-zero when x2==x1

	c1 = GetRValue(cr1); c2 = GetRValue(cr2);
	r = short( c1 + (c2 - c1)/(x2 - x1)*(x - x1) );
	c1 = GetGValue(cr1); c2 = GetGValue(cr2);
	g = short( c1 + (c2 - c1)/(x2 - x1)*(x - x1) );
	c1 = GetBValue(cr1); c2 = GetBValue(cr2);
	b = short ( c1 + (c2 - c1)/(x2 - x1)*(x - x1) );

	return RGB(r, g, b);
}

bool			Xor(bool a, bool b)
{
	return ( (a && !b) || (!a && b) );
}

// Rounds any number to any number. i.e. round 1.9
// to the nearest 0.4 yields 2.0
double			RoundToRange( double value, double range )
{
	double		scale = value / range;
	double		mantissa;
	__int64		exponent;
	int			sign = value>0?1:-1;

	mantissa = scale - (__int64) scale;
	exponent = (__int64) scale;

	if( sign > 0 )
	{
		if( fabs( mantissa ) >= 0.5 )
			return range * (exponent + sign);
		else
			return range * exponent;
	}
	else
	{
		if( fabs( mantissa ) >= 0.5 ) // [FIX P1] symmetric round-half-away-from-zero
			return range * (exponent + sign);
		else
			return range * exponent;
	}
}

int				GetMagnitude( double value )
{
	if(value == 0.0)
		return 0;
	else
	{
		return (int)floor(log10(fabs(value)));
	}
}

double			GetRemain(double value)
{
	int mag = GetMagnitude(value);
	double remain = value * pow(10.0, -mag);
	return remain;
}

bool			IsSameMag( double v1, double v2 )
{
	if(v1 == 0.0 || v2 == 0.0)return false;

	return GetMagnitude(v1) == GetMagnitude(v2);
}

double			RoundToInt( double value )
{
	if(value == 0.0)
		return 0.0;
	else if(value > 0)
		return floor(value + 0.5);
	else
		return ceil(value - 0.5);
}

double			Round( double value, int level )
{
	if(value == 0.0)return 0.0;
	int mag = GetMagnitude(value);
	double remain = value * pow(10.0, -mag + level);
	remain = RoundToInt(remain);
	return remain * pow(10.0, mag - level);
}

// Get the digit numbers of the value
int				GetRemainLength(double value)
{
	int mag = GetMagnitude(value);
	double remain = value * pow(10.0, -mag);
	int len = 0;
	while( fabs(remain-RoundToInt(remain)) >= 1e-9 )
	{
		len++;
		remain -= RoundToInt(remain);
		remain *= 10;

		if(len>=20)break;
	}
	return len;
}

double	MyRange(const double *range)
{
	return fabs(range[1]-range[0]);
}

bool	InRange(double val, const double *range)
{
	return (val-range[0])*(val-range[1])<=0.0;
}

bool	InRange(const double *data, const double *xRange, const double *yRange)
{
	return InRange(data[0], xRange) && InRange(data[1], yRange);
}

void	MoveRange(double *range, double dx)
{
	range[0] += dx;
	range[1] += dx;
}

bool	CompareRange(const double *range1, const double *range2)
{
	return range1[0]==range2[0] && range1[1]==range2[1];
}

void	ResetTicks(const double *range, int &ticks)
{
	if(fabs(range[1]-range[0]) <= fMinVal) return; // [FIX FT7] degenerate: log10(0)->-inf, mantissa=NaN, (int)floor(NaN) UB
	// addtional ticks modify
	double temp = log10( fabs( range[1] - range[0] ) );
	
	double mantissa = pow( 10.0, temp - floor(temp) );  // [FIX P5] mantissa in [1,10); trunc was wrong for sub-1 ranges
	int prefer = (int)floor(mantissa + 0.5);              // [FIX P5] robust nearest-int snap
	if(fabs(mantissa - prefer) <= 1e-6)                    // [FIX P5] relative epsilon on unrounded value
	{
		if(prefer >= 3.0)
			ticks = prefer - 1;
		else if(prefer <= 2.0)
			ticks = 3;
	}
	else
	{
		prefer = (int)Round(10.0*mantissa, 3);
		if(prefer==12)
			ticks = 5;
		else if(prefer==15)
			ticks = 4;
	}
}

// This algorithm comes from a paper by Dorothy Pugh (KarlG87710@aol.com)
// "A Robust Generalized Axis-Scaling Macro", presumably from the proceedings
// of the Southeast SAS Users Group Conference and was translated from
// SAS macro langauge to C by yours truly.

void	GetOptimalRange( double *inRange, double *outRange, bool closeRange,
						bool optimalExact, bool optimalZeroRepair, bool optimalSymetryRepair, bool optimalExtendL, bool optimalExtendU )
{
	int			nTicks, nMinor;

	GetOptimalRange( inRange, outRange, &nTicks, &nMinor, closeRange, optimalExact, optimalZeroRepair, optimalSymetryRepair, optimalExtendL, optimalExtendU );
}

void	GetOptimalRange( double *inRange, double *outRange,
								int *nTicks, int *nMinor, bool closeRange,
								bool optimalExact, bool optimalZeroRepair, bool optimalSymetryRepair, bool optimalExtendL, bool optimalExtendU )
{
	double		wasted = 0.8, margin = 0.01;

	if( closeRange == true ) { wasted = 0.9; margin = 0.00; }

	GetOptimalRangePrivate( inRange, outRange, nTicks, nMinor, margin, wasted, optimalExact, optimalZeroRepair, optimalSymetryRepair, optimalExtendL, optimalExtendU );
}

void	GetOptimalRangePrivate( double *inRange, double *outRange,
								int *nTicks, int *nMinor, double margin, double wasted,
								bool optimalExact, bool optimalZeroRepair, bool optimalSymetryRepair, bool optimalExtendL, bool optimalExtendU )
{
	const double	cutPoint1 = 1.0, cutPoint2 = 1.25, cutPoint3 = sqrt( 10. );
	const int		maxTick = 11, minTick = 3;

	double		mantissa, range, temp, interval, mn, mx;
	double		oldNew, tickTest, oldMax = inRange[1], oldMin = inRange[0];
	int			rexp, minorTick = 0, flag;
	long		test;

	if(FloatEqual(inRange[1], inRange[0]))
	{
		if(FloatEqual(inRange[0], 0.0))
		{
			outRange[0] = -1.0;
			outRange[1] = 1.0;
			*nTicks = 1;
			*nMinor = 5;
			return;
		}
		else
		{
			temp = log10(fabs(inRange[0]));
			rexp = (int)ceil(temp);
			mantissa = inRange[0]/pow(10.0, (double)rexp);
			mn = floor(mantissa);
			mx = ceil(mantissa);
			if(mn == mx)mx += 1.0;
			outRange[0] = mn*pow(10.0, rexp);
			outRange[1] = mx*pow(10.0, rexp);
			*nTicks = 1;
			*nMinor = 2;
			return;
		}
	}

	temp = log10( fabs( inRange[1] - inRange[0] ) );

	rexp = (int) floor( temp );                 // [FIX P2] sub-1 ranges need floor, not trunc-toward-zero
	mantissa = pow( 10.0, temp - rexp );

	// Which cut point regime do we belong in?
	if( mantissa >= cutPoint3 )
	{
		interval = pow( 10.0, rexp );
		minorTick = 9;
	}
	else if( mantissa >= cutPoint2 )
	{
		interval = 0.5 * pow( 10.0, rexp );
		minorTick = 4;
	}
	else
	{
		interval = pow( 10.0, rexp-1 );
		minorTick = 9;
	}

	int factor(0);
	do 
	{
		++factor;
		mx = RoundToRange( inRange[1] + factor*(0.5 + margin) * interval, interval );
		mn = RoundToRange( inRange[0] - factor*(0.5 + margin) * interval, interval );
	} while (mx==mn && factor < 100);   // [FIX P6] defend infinite loop on symmetric input
	

	// check tick ranges and axis spacing
	flag = 0;
	range = mx - mn;
	oldNew = (inRange[1]-inRange[0])/range;
	tickTest = RoundToRange( 1. + (mx-mn-interval)/(0.5*interval),1. );

	if( oldNew < wasted && tickTest <= maxTick && margin <= 0.01 &&
		oldMax < (mx - 0.5*interval) && oldMin > (mn + 0.5 * interval) )
	{
		mx = mx - 0.5 * interval;
		mn = mn + 0.5 * interval;
		interval = 0.5 * interval;
		flag = 1;
		if( minorTick == 9 ) minorTick = 4;
	}

	// Moderate number of tick marks
	test = (long)RoundToRange( (mx - mn) / interval, 1. );

	while( test >= maxTick && flag == 0 )
	{
		if( test % 2 != 0 ) mx = mx + interval;

		interval = 2 * interval;
		test = (long)RoundToRange((mx-mn)/interval,1.);
		if( minorTick == 4 ) minorTick = 9;
	}

	while( test <= minTick && flag == 0 )
	{
		if( test <= 3 ) interval = 0.5 * interval;

		test = (long)RoundToRange( (mx-mn) / interval, 1. );
		if( minorTick == 9 ) minorTick = 4;
	}

	// Done!
	outRange[0] = mn;
	outRange[1] = mx;

	// additional checking
	if(optimalZeroRepair)
	{
		if(inRange[0] >= 0.0 && outRange[0] < 0.0)
		{
			outRange[1] -= outRange[0];
			outRange[0] = 0.0;
		}
		else if(inRange[1] <= 0.0 && outRange[1] > 0.0)
		{
			outRange[0] -= outRange[1];
			outRange[1] = 0.0;
		}
	}
	
	if(optimalSymetryRepair)
	{
		if(fabs(inRange[0]+inRange[1])/max(fabs(inRange[0]), fabs(inRange[1]))<2.0e-2 && !FloatEqual(outRange[0]+outRange[1], 0.0))
		{
			double val = max(fabs(outRange[0]), fabs(outRange[1]));
			outRange[0] = -val;
			outRange[1] = val;
		}
	}

	if(optimalExact)
	{
		if(!FloatEqual(inRange[0] , outRange[0]))
		{
			double dlt = (inRange[0] - outRange[0])/interval;
			if(fabs(dlt-(int)dlt)<1e-3)
				outRange[0] += ((int)dlt)*interval;
		}
		if(!FloatEqual(outRange[1] , inRange[1]))
		{
			double dlt = (outRange[1] - inRange[1])/interval;
			if(fabs(dlt-(int)dlt)<1e-3)
				outRange[1] -= ((int)dlt)*interval;
		}
	}
	
	if(optimalExtendL)
	{
		if( fabs(inRange[0]-outRange[0])/max(max(fabs(inRange[0]), fabs(outRange[0])), 1.0e-9)<2.0e-2 )
		{
			outRange[0] -= interval;
		}
	}
	if(optimalExtendU)
	{
		if(fabs(inRange[1]-outRange[1])/max(max(fabs(inRange[1]), fabs(outRange[1])), 1.0e-9)<2.0e-2)
		{
			outRange[1] += interval;
		}
	}

	// ticks
	long nt = (long)fabs(RoundToRange( (outRange[1]-outRange[0]) / interval, 1. ))-1; // [FIX P7]
	if(nt<1)nt=1; if(nt>10000)nt=10000;
	*nTicks = (int)nt;
	*nMinor = minorTick+1;

}

void	GetLogValue(double val, int &ev, double &rv)

{
	if(fabs(val)<=fMinVal)
	{
		ev = 0;
		rv = 0;
		return; // [FIX GH2] near-zero guard must return; else log10(0)=-inf -> NaN/UB
	}
	ev = (int)floor(log10(fabs(val)));
	rv = val*pow(10.0, -(double)ev);
}

/* [FIX NT-3] ---- standard nice-number tick algorithm (runtime mode 2) ---- */
static int g_nTickCalcMode = kTickCalcCChart; /* process-wide, not serialized */

void SetTickCalcMode(int mode)
{
	if(mode < kTickCalcCChart)mode = kTickCalcCChart;
	if(mode > kTickCalcNice)mode = kTickCalcNice;
	g_nTickCalcMode = mode;
}

int GetTickCalcMode(void)
{
	return g_nTickCalcMode;
}

double NiceTickStep(double dMin, double dMax, int nTargetTicks)
{
	double range = fabs(dMax - dMin);
	if(!(range > 0.0) || range > 1.0e300)return 0.0;
	int target = nTargetTicks;
	if(target < 2)target = 2;
	if(target > 100)target = 100;
	double rough = range / (double)target;
	double mag = pow(10.0, floor(log10(rough)));
	if(!(mag > 0.0))return 0.0;
	double frac = rough / mag;
	double nice;
	if(frac <= 1.0)nice = 1.0;
	else if(frac <= 2.0)nice = 2.0;
	else if(frac <= 2.5)nice = 2.5;
	else if(frac <= 5.0)nice = 5.0;
	else nice = 10.0;
	double step = nice * mag;
	if(!(step > 0.0) || step > 1.0e300)return 0.0;
	return step;
}

void ComputeNiceTicks(double dMin, double dMax, int nTargetTicks,
					  int &nTicks, int &nMinorTicks,
					  double &tickMin, double &tickMax)
{
	nMinorTicks = 5;
	if(dMin > dMax){double tmp = dMin; dMin = dMax; dMax = tmp;}
	double step = NiceTickStep(dMin, dMax, nTargetTicks);
	if(!(step > 0.0))
	{
		nTicks = 0; tickMin = dMin; tickMax = dMax;
		return;
	}
	double lo = floor(dMin / step + 1.0e-12) * step;
	double hi = ceil (dMax / step - 1.0e-12) * step;
	if(!(hi > lo)){lo = dMin; hi = dMax;}
	int intervals = (int)floor((hi - lo) / step + 0.5);
	if(intervals < 1)intervals = 1;
	if(intervals > 10000)intervals = 10000;
	tickMin = lo;
	tickMax = hi;
	/* CAxis convention: nTicks = (number of tick lines) - 2 = intervals - 1 */
	nTicks = intervals - 1;
	if(nTicks < 0)nTicks = 0;
}

/* [FIX NT-3] ---- end nice-number tick algorithm ---- */

void	 RegulateTicks(double dMin, double dMax, int &nTicks, int &nMinorTicks, double &tickMin, double &tickMax)
{
	/* [FIX NT-4] nice mode overrides this regulator */
	if(g_nTickCalcMode == kTickCalcNice)
	{
		ComputeNiceTicks(dMin, dMax, nTicks, nTicks, nMinorTicks, tickMin, tickMax);
		return;
	}
	int eMin, eMax;
	double rMin, rMax;

	nMinorTicks = 5;

	if(dMin>dMax)
	{
		std::swap(dMin, dMax);
	}

	GetLogValue(dMin, eMin, rMin);
	GetLogValue(dMax, eMax, rMax);

	double r1, r2, gap;
	double rm;
	int er, de;
	double rr;

	if(FloatEqual(dMax, dMin))
	{
		nTicks = 2;
		tickMin = floor(rMax)*pow(10.0, eMax);
		tickMax = ceil(rMax)*pow(10.0, eMax);
		if(floor(rMax)==ceil(rMax))
		{
			tickMin -= pow(10.0, eMax);
			tickMax += pow(10.0, eMax);
		}
	}
	else if(FloatEqual(dMin, 0.0))
	{
		tickMin = 0;
		if(rMax < 1.5)
		{
			nTicks = (int)floor(rMax*5.0)+1;
			nMinorTicks = 4;
			tickMax = (nTicks-1)*pow(10.0, eMax)/5.0;
		}
		else if(rMax < 1.6)
		{
			nTicks = (int)floor(rMax*2)+1;
			tickMax = (nTicks-1)*pow(10.0, eMax)/2;
		}
		else if(rMax < 2.0)
		{
			nTicks = (int)floor(rMax*2.5)+1;
			nMinorTicks = 4;
			tickMax = (nTicks-1)*pow(10.0, eMax)/2.5;
		}
		else if(rMax < 2.5)
		{
			nTicks = (int)floor(rMax)+3;
			tickMax	= (nTicks-3)*pow(10.0, eMax);
		}
		else if(rMax < 3.0)
		{
			nTicks = (int)floor(rMax)+4;
			tickMax	= (nTicks-3.5)*pow(10.0, eMax);
		}
		else if(rMax >= 3.0)
		{
			nTicks = (int)floor(rMax)+1;
			tickMax	= (nTicks-1)*pow(10.0, eMax);
		}
		
	}
	else if(FloatEqual(dMax, 0.0))
	{
		RegulateTicks(0.0, -dMin, nTicks, nMinorTicks, tickMin, tickMax);
		nTicks+=2;//后面又要减去2
		tickMin = -tickMax;
		tickMax = 0;
	}
	else if(dMax> 0.0 && dMin>0.0)
	{
		if(eMin == eMax)
		{
			r1 = ceil(rMin);
			r2 = floor(rMax);
			
			if(r2-r1<1.0)
			{
				rm = dMax - dMin;
				GetLogValue(rm, er, rr);
				de = eMin - er;
				
				r1 = ceil(dMin / pow(10.0, er));
				r2 = floor(dMax / pow(10.0, er));

				if(r2-r1 == 0.0)
				{
					r1 = ceil(dMin *2/ pow(10.0, er));
					r2 = floor(dMax *2/ pow(10.0, er));
					nTicks = (int)(r2 - r1 + 1);
					tickMin = r1 * pow(10.0, er) /2;
					tickMax = r2 * pow(10.0, er) /2;
				}
				else if(r2-r1<=2.0)
				{
					nTicks = (int)(2.0*(r2-r1)+1.0);
					tickMin = r1 * pow(10.0, er);
					tickMax = r2 * pow(10.0, er);
				}
				else
				{
					nTicks = (int)(r2 - r1 + 1);
					tickMin = r1 * pow(10.0, er);
					tickMax = r2 * pow(10.0, er);
				}
				
			}
			else if(r2-r1 <= 2.0)
			{
				nTicks = int(2.0*(r2-r1)+1.0);
				tickMin = r1*pow(10.0, eMin);
				tickMax = r2*pow(10.0, eMin);
			}
			else
			{
				nTicks = (int)(r2 - r1 + 1);
				tickMin = r1*pow(10.0, eMin);
				tickMax = r2*pow(10.0, eMin);
			}
		}
		else
		{
			r2 = floor(rMax);
			if(r2>=2)
			{
				nTicks = max((int)r2, 3);
				tickMin = pow(10.0, eMax);
				tickMax = r2 * pow(10.0, eMax);
			}
			else
			{
				if(eMax == eMin+1)
				{
					r1 = ceil(rMin);
					r2 = floor(dMax / pow(10.0, eMax-1));
					if(r1<=9 || r2 >= 11)
					{
						nTicks = (int)(r2 - r1 + 1);
						if(r2 - r1 < 3)
						{
							r1 = ceil(dMin*2.0 / pow(10.0, eMin));
							r2 = floor(dMax*2.0 / pow(10.0, eMax-1));
							nTicks = (int)(r2 - r1 + 1);
							tickMin = r1 * pow(10.0, eMin)/2.0;
							tickMax = r2 * pow(10.0, eMax-1)/2.0;

							if(nTicks == 1)
							{
								r1 = ceil(dMin*4.0 / pow(10.0, eMin));
								r2 = floor(dMax*4.0 / pow(10.0, eMax-1));
								nTicks = (int)(r2 - r1 + 1);
								tickMin = r1 * pow(10.0, eMin)/4.0;
								tickMax = r2 * pow(10.0, eMax-1)/4.0;
							}
						}
						else if(r2 - r1 < 6)
						{
							tickMin = r1 * pow(10.0, eMin);
							tickMax = r2 * pow(10.0, eMax-1);
						}
						else if(r2 - r1 < 12)
						{
							r1 = ceil(dMin/2.0 / pow(10.0, eMin));
							r2 = floor(dMax/2.0 / pow(10.0, eMax-1));
							nTicks = (int)(r2 - r1 + 1);
							tickMin = r1 * pow(10.0, eMin)*2.0;
							tickMax = r2 * pow(10.0, eMax-1)*2.0;
						}
						else
						{
							r1 = ceil(dMin/4.0 / pow(10.0, eMin));
							r2 = floor(dMax/4.0 / pow(10.0, eMax-1));
							nTicks = (int)(r2 - r1 + 1);
							tickMin = r1 * pow(10.0, eMin)*4.0;
							tickMax = r2 * pow(10.0, eMax-1)*4.0;
						}
					}
					else
					{
						rm = dMax - dMin;
						gap = pow(10.0, eMin);
						
						if(rm >= gap)
						{
							r1 = ceil(dMin*2 / pow(10.0, eMin));
							r2 = floor(dMax*2 / pow(10.0, eMax-1));
							nTicks = (int)(r2 - r1 + 1);
							tickMin = r1 * pow(10.0, eMin)/2.0;
							tickMax = r2 * pow(10.0, eMax-1)/2.0;
						}
						else
						{
							GetLogValue(rm, er, rr);
							de = eMin - er;
							r1 = ceil(dMin / pow(10.0, eMin - de));
							r2 = floor(dMax / pow(10.0, eMin - de));
							nTicks = (int)(r2 - r1 + 1);
							tickMin = r1 * pow(10.0, eMin - de);
							tickMax = r2 * pow(10.0, eMin - de);
						}
					}
				}
				else
				{
					r2 = floor(dMax / pow(10.0, eMax-1));
					if(r2 >= 11)
					{
						r2 = floor(dMax/ 2.0 / pow(10.0, eMax-1));
						nTicks = (int)r2;
						tickMin = 2 * pow(10.0, eMax-1);
						tickMax = r2 * pow(10.0, eMax-1)*2.0;
					}
					else
					{
						r1 = 1; 
						nTicks = (int)(r2 - r1 + 1);
						tickMin = r1 * pow(10.0, eMax-1);
						tickMax = r2 * pow(10.0, eMax-1);
					}
					
				}
			}
		}
	}
	else if(dMax<0.0 && dMin<0.0)
	{
		RegulateTicks(-dMax, -dMin, nTicks, nMinorTicks, tickMin, tickMax);
		nTicks+=2;//后面又要减去2
		double tmp = tickMin;
		tickMin = -tickMax;
		tickMax = -tmp;
	}
	else
	{
		r1 = ceil(rMin);
		r2 = floor(rMax);
		if(eMin == eMax)
		{
			if(r2-r1 >= 1)
			{
				if(r2-r1 <= 6)
				{
					nTicks = (int)(r2 - r1 + 1);
					tickMin = r1 * pow(10.0, eMin);
					tickMax = r2 * pow(10.0, eMax);
				}
				else if(r2-r1 <= 12)
				{
					r1 = ceil(dMin / 2.0 / pow(10.0, eMin));
					r2 = floor(dMax / 2.0 / pow(10.0, eMax));
					nTicks = (int)(r2 - r1 + 1);
					tickMin = r1 * pow(10.0, eMin)*2.0;
					tickMax = r2 * pow(10.0, eMin)*2.0;
				}
				else
				{
					r1 = ceil(dMin / 4.0 / pow(10.0, eMin));
					r2 = floor(dMax / 4.0 / pow(10.0, eMax));
					nTicks = (int)(r2 - r1 + 1);
					tickMin = r1 * pow(10.0, eMin)*4.0;
					tickMax = r2 * pow(10.0, eMin)*4.0;
				}
			}
			else
			{
				rm = dMax - dMin;
				GetLogValue(rm, er, rr);
				de = eMin - er;
				r1 = ceil(dMin / pow(10.0, eMin - de));
				r2 = floor(dMax / pow(10.0, eMin - de));
				nTicks = (int)(r2 - r1 + 1);
				tickMin = r1 * pow(10.0, eMin - de);
				tickMax = r2 * pow(10.0, eMin - de);
			}
		}
		else if(eMin < eMax)
		{
			if(r2 <= 1.0)
			{
				r1 = ceil(dMin*4 / pow(10.0, eMax));
				r2 = floor(dMax*4 / pow(10.0, eMax));
				nTicks = (int)(r2 - r1 + 1);
				tickMin = r1 * pow(10.0, eMax)/4;
				tickMax = r2 * pow(10.0, eMax)/4;
			}
			else if(r2 <= 2)
			{
				r1 = ceil(dMin*2 / pow(10.0, eMax));
				r2 = floor(dMax*2 / pow(10.0, eMax));
				nTicks = (int)(r2 - r1 + 1);
				tickMin = r1 * pow(10.0, eMax)/2;
				tickMax = r2 * pow(10.0, eMax)/2;
			}
			else
			{
				r1 = ceil(dMin / pow(10.0, eMax));
				r2 = floor(dMax / pow(10.0, eMax));
				nTicks = (int)(r2 - r1 + 1);
				tickMin = r1 * pow(10.0, eMax);
				tickMax = r2 * pow(10.0, eMax);
			}
		}
		else
		{
			RegulateTicks(-dMax, -dMin, nTicks, nMinorTicks, tickMin, tickMax);
			nTicks+=2;//后面又要减去2
			double tmp = tickMin;
			tickMin = -tickMax;
			tickMax = -tmp;
		}
	}

	// modification
	gap = (nTicks>1) ? (tickMax - tickMin)/(nTicks - 1) : (tickMax - tickMin); // [FIX P4] avoid div-by-zero
	// [FIX FT1] GetLogValue() flattens |val|<=fMinVal to e=0,r=0; the
	// log-magnitude branch then produces a non-positive gap and both
	// unbounded expansion loops hang the process. Return a finite frame.
	if(!(gap > 0.0) || gap > DBL_MAX || !(tickMin==tickMin) || !(tickMax==tickMax)) // [FIX FT1]
	{
		nTicks = 1; nMinorTicks = 5; tickMin = dMin; tickMax = dMax;
		return;
	}
	double tol = fabs(dMax-dMin)*DBL_EPSILON*16.0; // [FIX FT8] 2-ulp ceil/floor/pow roundtrip tolerance
	int nExpand = 0; // [FIX FT1] bounded expansion
	while(tickMin >= dMin + gap + tol && nExpand++ < 10000)
	{
		nTicks++;
		tickMin -= gap;
	}
	while(tickMax <= dMax - gap - tol && nExpand++ < 10000)
	{
		nTicks++;
		tickMax += gap;
	}

	nTicks-=2;// CAxis need this;
	if(nTicks<0)nTicks=0; // [FIX P4] guard pathological nTicks==1
}

void	ComputeTicksWithGap(double dMin, double dMax, double gap, int &nTicks, int &nMinorTicks, double &tickMin, double &tickMax)
{
	/* [FIX NT-5] nice mode ignores the fixed gap */
	if(g_nTickCalcMode == kTickCalcNice)
	{
		ComputeNiceTicks(dMin, dMax, nTicks, nTicks, nMinorTicks, tickMin, tickMax);
		return;
	}
	if(gap<=0)
	{
		nTicks = 0; nMinorTicks = 0; tickMin = 0.0; tickMax = 0.0; // [FIX P3] avoid returning uninitialized out-params (UB)
		return;
	}

	if(fabs(dMax-dMin) <= fMinVal || !(dMax==dMax) || !(dMin==dMin)) // [FIX FT2] degenerate range
	{
		nTicks = 0; nMinorTicks = 5; tickMin = dMin; tickMax = dMax;
		return;
	}
	double halfRange = fabs(dMax-dMin)/2.0;
	int nHalf = 0; // [FIX FT2] bounded halving
	while(gap > halfRange && nHalf++ < 1024)
	{
		gap/=2.0;
	}
	if(!(gap > 0.0) || gap > DBL_MAX) // [FIX FT2] underflowed to zero
	{
		nTicks = 0; nMinorTicks = 5; tickMin = dMin; tickMax = dMax;
		return;
	}
	tickMin = ceil(dMin/gap)*gap;
	tickMax = floor(dMax/gap)*gap;
	nTicks = int(floor(dMax/gap) - ceil(dMin/gap))-1;
	if(!(tickMin==tickMin) || !(tickMax==tickMax)) // [FIX FT2] NaN frame
	{
		nTicks = 0; nMinorTicks = 5; tickMin = dMin; tickMax = dMax;
		return;
	}
	if(nTicks < 0)nTicks = 0; // [FIX FT2] clamp; (int)NaN was UB
	if(nTicks > 10000)nTicks = 10000; // [FIX FT2] clamp overflow
	nMinorTicks = 5;
}

// This does a silly, but useful check for an optimal tick interval
// given a known range. It tries to find the interval set with
// the least remainder. The order is from my head, and what
// I think works best. There's no other good reason for the order.
double		GetTickOptimalTickInterval( double lower, double upper )
{
	// this is written by the original author, i modified it..
/*	double		range = fabs(upper - lower);
	double		error = fMAXVAL, minError = fMAXVAL, logi;

	const int			tries[] = { 7, 6, 8, 5, 9, 4, 10, 3, 2 };
	const int			divTries[] = {4, 5, 3, 8, 6, 7, 2, 9, 10 };

	int			minDiv = 1, i;

	if(fabs(range)<fMINVAL)return 0;

	for( i = 0; i < 9; ++i )
	{
		// Take log base i of range
		logi = log( range ) / log( (double)tries[i] );

		// See how its error compares to others
		error = fabs(logi - (long) logi);

		if( error < minError )
		{
			minError = error;
			minDiv = tries[i];
		}

		error = fabs(range / divTries[i] - RoundToRange(range / divTries[i], 1.));

		if( error < minError )
		{
			minError = error;
			minDiv = divTries[i];
		}
	}

	return range / (double)minDiv;

*/
	double		range = fabs(upper - lower);

	const int			tries[] = { 7, 6, 4, 8, 3, 5, 10, 9, 2 };

	int mag = GetMagnitude(range);
	double remain = range*pow(10.0, -mag+1);
	int rti = (int)RoundToInt(remain);
	if(fabs(remain - rti) < 1.0e-2)range = rti*pow(10.0, mag-1); // [FIX FT4] symmetric tolerance

	int nlen=100, nthis, nindex=0;  // [FIX P8] init (degenerate-range path)
	for(int i=0; i<sizeof(tries)/sizeof(tries[0]); ++i)
	{
		nthis = GetRemainLength(range/tries[i]);
		if(nthis<nlen)
		{
			nlen = nthis;
			nindex = i;
		}
	}
	return range/(double)tries[nindex];
}

// Simply gets the number of tick marks, major and minor, given
// the exact specified range
void	GetOptimalRangeExact( double *inRange, double *outRange,
								int *nTicks, int *nMinor, int nSegsPrefer )
{
	double		temp, tempRange;

	if(fabs(inRange[1]-inRange[0]) <= fMinVal) // [FIX FT5] degenerate: 0/0, log10(0), RoundToRange(NaN), (int)NaN UB
	{
		*nTicks = 4; *nMinor = 4;
		outRange[0] = inRange[0]; outRange[1] = inRange[1];
		return;
	}

	if(nSegsPrefer<=0)temp = GetTickOptimalTickInterval( inRange[0], inRange[1] );
	else temp = (inRange[1]-inRange[0])/nSegsPrefer;

	if(fabs(temp)/fabs(inRange[1]-inRange[0])<1e-2)
	{
		*nTicks = 4;
		*nMinor = 4;
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
		memcpy_s(outRange, 2*sizeof(double), inRange, 2*sizeof(double));
#else
		memcpy(outRange, inRange, 2*sizeof(double));
#endif
		return;
	}
	//the interval is not integer
	double ratio = temp/pow( 10.0, floor( log10( fabs( temp ) ) )-1 );
	if(fabs(ratio - RoundToInt(ratio))>1e-2)
	{
		*nTicks = 4;
		*nMinor = 4;
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
		memcpy_s(outRange, 2*sizeof(double), inRange, 2*sizeof(double));
#else
		memcpy(outRange, inRange, 2*sizeof(double));
#endif
		return;
	}
	//
	*nTicks = 4;
	if(inRange[0] == 0.0 && inRange[1] > 0.0 && GetRemain(inRange[1])<=9.9 && FloatEqual(GetRemain(inRange[1])*10.0, floor(GetRemain(inRange[1])*10.0)) )
	{
		double remain = Round(GetRemain(inRange[1]), 6);

		int r2 = (int)ceil(10*remain);
		if(remain < 2)
		{
			if(r2 == 10)
			{
				*nTicks = 9;
			}
			else if(r2 == 11 || r2 == 13 || r2 == 17 || r2 == 19)
			{
				*nTicks = r2 - 1;
			}
			else if(r2 == 12)
			{
				*nTicks = 3;
			}
			else if(r2 == 14 || r2 == 16 || r2 == 18)
			{
				*nTicks = r2/2 -1;
			}
			else if(r2 == 15)
			{
				*nTicks = 4;
			}
		}
		else if(remain == 2.0)
		{
			*nTicks = 9;
		}
		else if(remain < 3.0)
		{
			if(r2 == 21 || r2 == 28)
			{
				*nTicks = 6;
			}
			else if(r2 == 22)
			{
				*nTicks = 10;
			}
			else if(r2 == 23 || r2 == 25 || r2 == 29)
			{
				*nTicks = 4;
			}
			else if(r2 == 24)
			{
				*nTicks = 5;
			}
			else if(r2 == 26)
			{
				*nTicks = 12;
			}
			else if(r2 == 27)
			{
				*nTicks = 8;
			}
		}
		else if(remain == 3.0)
		{
			*nTicks = 5;
		}
		else if(remain < 4.0)
		{
			if(r2 == 31 || r2 == 37 || r2 == 38)
			{
				*nTicks = 4;
			}
			else if(r2 == 32)
			{
				*nTicks = 3;
			}
			else if(r2 == 33)
			{
				*nTicks = 10;
			}
			else if(r2 == 34)
			{
				*nTicks = 16;
			}
			else if(r2 == 35)
			{
				*nTicks = 6;
			}
			else if(r2 == 36)
			{
				*nTicks = 8;
			}
			else if(r2 == 39)
			{
				*nTicks = 12;
			}
		}
		else if(remain == 4.0)
		{
			*nTicks = 7;
		}
		else if(remain < 5.0)
		{
			if(r2 == 41 || r2 == 43 || r2 == 46 || r2 == 47)
			{
				*nTicks = 4;
			}
			else if(r2 == 42 || r2 == 49)
			{
				*nTicks = 6;
			}
			else if(r2 == 44)
			{
				*nTicks = 10;
			}
			else if(r2 == 45)
			{
				*nTicks = 8;
			}
			else if(r2 == 48)
			{
				*nTicks = 7;
			}
		}
		else if(remain == 5.0)
		{
			*nTicks = 9;
		}
		else if(remain < 6.0)
		{
			if(r2 == 51)
			{
				*nTicks = 2;
			}
			else if(r2 == 52)
			{
				*nTicks = 3;
			}
			else if(r2 == 53 || r2 == 58 || r2 == 59)
			{
				*nTicks = 4;
			}
			else if(r2 == 54)
			{
				*nTicks = 8;
			}
			else if(r2 == 55)
			{
				*nTicks = 11;
			}
			else if(r2 == 56)
			{
				*nTicks = 6;
			}
			else if(r2 == 57)
			{
				*nTicks = 2;
			}
		}
		else if(remain == 6.0)
		{
			*nTicks = 5;
		}
		else if(remain < 7.0)
		{
			if(r2 == 61 || r2 == 62 || r2 == 65 || r2 == 67)
			{
				*nTicks = 4;
			}
			else if(r2 == 63)
			{
				*nTicks = 8;
			}
			else if(r2 == 64)
			{
				*nTicks = 7;
			}
			else if(r2 == 66)
			{
				*nTicks = 10;
			}
			else if(r2 == 68)
			{
				*nTicks = 3;
			}
			else if(r2 == 69)
			{
				*nTicks = 2;
			}
		}
		else if(remain == 7.0)
		{
			*nTicks = 6;
		}
		else if(remain <8.0)
		{
			if(r2 == 71 || r2 == 73 || r2 == 74 || r2 == 75 || r2 == 79)
			{
				*nTicks = 4;
			}
			else if(r2 == 72)
			{
				*nTicks = 8;
			}
			else if(r2 == 76)
			{
				*nTicks = 3;
			}
			else if(r2 == 77)
			{
				*nTicks = 10;
			}
			else if(r2 == 78)
			{
				*nTicks = 5;
			}
		}
		else if(remain == 8.0)
		{
			*nTicks = 7;
		}
		else if(remain< 9.0)
		{
			if(r2 == 81)
			{
				*nTicks = 8;
			}
			else if(r2 == 82 || r2 == 83 || r2 == 89)
			{
				*nTicks = 4;
			}
			else if(r2 == 84)
			{
				*nTicks = 6;
			}
			else if(r2 == 85)
			{
				*nTicks = 4;
			}
			else if(r2 == 87)
			{
				*nTicks = 2;
			}
			else if(r2 == 88)
			{
				*nTicks = 7;
			}
		}
		else if(remain == 9.0)
		{
			*nTicks = 8;
		}
		else if(remain <= 9.9)
		{
			if(r2 == 91)
			{
				*nTicks = 6;
			}
			else if(r2 == 92)
			{
				*nTicks = 3;
			}
			else if(r2 == 93)
			{
				*nTicks = 2;
			}
			else if(r2 == 94 || r2 == 95 || r2 == 97)
			{
				*nTicks = 4;
			}
			else if(r2 == 96)
			{
				*nTicks = 5;
			}
			else if(r2 == 98)
			{
				*nTicks = 6;
			}
			else if(r2 == 99)
			{
				*nTicks = 8;
			}
		}

		*nMinor = 4;
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
		memcpy_s(outRange, 2*sizeof(double), inRange, 2*sizeof(double));
#else
		memcpy(outRange, inRange, 2*sizeof(double));
#endif
		return;
	}
	else if(IsSameMag(inRange[0], inRange[1]) || ( (GetMagnitude(inRange[1])-GetMagnitude(inRange[0])==1) && GetRemain(inRange[1])<1.5) )
	{
		int mag = min(GetMagnitude(inRange[0]), GetMagnitude(inRange[1]));
		double r1, r2;
		r1 = inRange[0]/pow(10.0, mag);
		r2 = inRange[1]/pow(10.0, mag);
		r1 = Round(r1, 6);
		r2 = Round(r2, 6);
		if( !FloatEqual(ceil(r2), r2) || !FloatEqual(floor(r1), r1) )goto originMethod;

		*nTicks = int(ceil(r2)-floor(r1)-1);

		if(*nTicks <= 2)*nTicks = 3;
		
//		if(*nTicks <= 0)*nTicks = 3;
//		else if(*nTicks <= 2)*nTicks = 3;
	}
	else
	{
originMethod:
		*nTicks = (int)fabs(RoundToRange((inRange[1] - inRange[0]) / temp, 1.0 )) - 1;
	}

	tempRange = temp;
	temp = GetTickOptimalTickInterval( inRange[0], inRange[0] + temp );
	if(fabs(temp)/fabs(inRange[1]-inRange[0])<1e-2)
	{
		*nTicks = 4;
		*nMinor = 4;
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
		memcpy_s(outRange, 2*sizeof(double), inRange, 2*sizeof(double));
#else
		memcpy(outRange, inRange, 2*sizeof(double));
#endif
		return;
	}
	*nMinor = (int)fabs(RoundToRange( tempRange / temp, 1.0 ));

	// Done!
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
	memcpy_s(outRange, 2*sizeof(double), inRange, 2*sizeof(double));
#else
	memcpy(outRange, inRange, 2*sizeof(double));
#endif

	// Additional
	int nOldTicks = *nTicks;
	ResetTicks(outRange, *nTicks);
	if(nOldTicks != *nTicks)
	{
		*nMinor = 5;
	}
}

void	GetOptimalRangeByInterval(double *inRange, double *outRange, double interval, int *nTicks, int *nMinor)
{
	if(interval <= 0.0)
	{
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
		memcpy_s(outRange, 2*sizeof(double), inRange, 2*sizeof(double));
#else // [FIX FT6] was malformed '#else#if ...'
		memcpy(outRange, inRange, 2*sizeof(double));
#endif
		*nTicks = 5;
		*nMinor = 5;
		return;
	}

	outRange[0] = floor(inRange[0]/interval)*interval;
	outRange[1] = ceil(inRange[1]/interval)*interval;

	*nTicks = (int)(MyRange(outRange)/interval)-1;
	if(*nTicks < 1)*nTicks = 1; // [FIX FT6] degenerate range gave 0/-1
	if(*nTicks > 10000)*nTicks = 10000; // [FIX FT6] clamp tiny-interval overflow
	*nMinor = 5; // [FIX FT6] honour output contract (never written before)
}

bool	MyStr2Time(const tstring &strTime, const tstring &fmt, time_t &tmTime)
{
	time_t myTime;
	struct tm myTm = {0};

	tstring strT = strTime;
	
	trimleft(strT, _TEXT(" "));
	trimright(strT, _TEXT(" "));

	if(!_tcsptime(strT.c_str(), fmt.c_str(), &myTm))
	{
		CGlobal::SetLastError(_TEXT("String to time failed!"));
		return false;
	}

	myTime = mktime(&myTm);
	tmTime = myTime;
	
	return true;
}

time_t	MyStr2Time(const tstring &strTime, const tstring &fmt)
{
	time_t tmTime;
	if(!MyStr2Time(strTime, fmt, tmTime))
	{
		CGlobal::SetLastError(_TEXT("String to time failed!"));
		return false;
	}

	return tmTime;
}

bool	MyTime2Str(time_t tmTime, tstring &strTime, const tstring &fmt)
{
	if(tmTime<0)return false;

	TCHAR strLabel[32];
	struct tm *myTm;
	
#if defined(_MSC_VER) && (_MSC_VER>=1300)
	myTm = new struct tm;
	localtime_s(myTm, &tmTime);
#else
	myTm = localtime(&tmTime);
#endif
	
	memset(strLabel, 0, sizeof(TCHAR)*32);
	_tcsftime(strLabel, 31, fmt.c_str(), myTm);
	
#if defined(_MSC_VER) && (_MSC_VER>=1300)
	delete myTm;
#endif

	tstrset(strTime, strLabel);
	return true;
}

tstring		MyTime2Str(time_t tmTime, const tstring &fmt)
{
	if(tmTime<0)return _T("");
	tstring strTime;
	if(!MyTime2Str(tmTime, strTime, fmt))
	{
		CGlobal::SetLastError(_T("Time to string failed!"));
		return strTime;
	}
	return strTime;
}

tstring		GetFileName(const tstring &pathName)
{
	tstring::size_type pos = pathName.find_last_of(_T("\\"));
	if(pos==string::npos)return pathName;
	return pathName.substr(pos+1);
}

tstring		GetFileExt(const tstring &pathName)
{
	tstring::size_type pos = pathName.find_last_of(_T("."));
	if(pos==string::npos)return _T("");

	tstring ext = pathName.substr(pos+1);
//	string_tolower(ext);
	return ext;
}

bool		CheckFileExt(const tstring &pathName, const tstring &ext, bool caseSensitive)
{
	tstring ext1 = GetFileExt(pathName);
	tstring ext0 = ext;
	if(!caseSensitive)
	{
		string_tolower(ext1);
		string_tolower(ext0);
	}
	return ext1 == ext0;
}

bool	ValInInterval(double val, double low, double high)
{
	return (val - low) * (high - val) >= 0.0;
}

void	SetMyCapture(HWND hWnd)
{
	SetCapture(hWnd);
	RECT clientRect;
	GetClientRect(hWnd, &clientRect);
	ClientToScreen(hWnd,(LPPOINT)&clientRect);
	ClientToScreen(hWnd,(LPPOINT)&clientRect+1);
	ClipCursor(&clientRect);
}

bool	IsHandle(HANDLE handle)
{
	DWORD dwFlags;
	return GetHandleInformation(handle, &dwFlags) ? true : false;
}

FIXED	FloatToFixed( double fval )
{
	long l;
	l = (long)(fval * 65536L);
	return *(FIXED *)&l;
}

COLORREF	MixColor(COLORREF cr1, COLORREF cr2, double rat)
{
	double denom = 1.0 + rat;
	if(denom == 0.0) denom = 1.0; // [FIX GH5] avoid div-by-zero when rat==-1
	double r = (GetRValue(cr1)+rat*GetRValue(cr2))/denom;
	double g = (GetGValue(cr1)+rat*GetGValue(cr2))/denom;
	double b = (GetBValue(cr1)+rat*GetBValue(cr2))/denom;
	return RGB(__min(255,__max(0,(int)r)), __min(255,__max(0,(int)g)), __min(255,__max(0,(int)b))); // [FIX GH5] clamp
}

COLORREF	ReverseColor(COLORREF cr)
{
	return RGB(255-GetRValue(cr), 255-GetGValue(cr), 255-GetBValue(cr));
}

Declare_Namespace_End

