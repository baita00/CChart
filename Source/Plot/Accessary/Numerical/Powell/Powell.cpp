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

//#include "stdafx.h"
#include "Powell.h"
#include <math.h>
#include "bobyqa_cpp/bobyqa.h"

namespace NsCChart{

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//

double TestFunction(double x, double y, void *pPara)
{
	//return 0.5 * (cos(x + 3.1415926536 / 4) + sin(y + 3.1415926536 / 4));
	return 1.0/((x-1.5)*(x-1.5)+(y-0.8)*(y-0.8)+1.0)+1.0/((x+1.5)*(x+1.5)+(y-0.8)*(y-0.8)+1.0)+1.0/(x*x+(y+0.8)*(y+0.8)+1.0);
};


// Adapter: translate the project's legacy objective-callback convention
//   void fcn(int *n, double *x, double *f)   // f is written by the callback
// into the C++ BOBYQA objective signature
//   REAL bobyqa_objfun(INTEGER n, const REAL *x, void *data)  // returns f
static REAL bobyqa_objfun_adapter(const INTEGER n, const REAL* x, void* data)
{
    void (*fcn)(int*, double*, double*) =
        reinterpret_cast<void(*)(int*,double*,double*)>(data);
    int nn = static_cast<int>(n);
    REAL f = 0.0;
    fcn(&nn, const_cast<double*>(x), &f);
    return f;
}


// Forward declaration: defined further below; used by BoundedPowell for n==1.
static bool BoundedBrent1D(void (*fcn)(int *,double *, double*),
                           double a, double b, double xstart,
                           double &xmin, double &fmin,
                           double tol, int maxiter, int &iflag);

bool BoundedPowell(void (*fcn)(int *,double *, double*), int n, double *x, double *xlb, double *xub, double rhobeg, double rhoend,int maxfun,int &iflag)
{
	if(n==1){
		// 1D bounded minimization: golden-section search on [xlb[0], xub[0]].
		double xmin=0.0, fmin=0.0;
		int iflag1=0;
		double tol = (rhoend>0.0)? rhoend : 1.0e-6;
		int maxf = (maxfun>0)? maxfun : 200;
		bool ok = BoundedBrent1D(fcn, xlb[0], xub[0], x[0], xmin, fmin, tol, maxf, iflag1);
		x[0]=xmin;
		iflag = (ok && iflag1==0)? 0 : 3;
		return (ok && iflag1==0);
	}
	if(n<2)return false;

	int npt=2*n+1;
	double *w=new double[(npt+5)*(npt+n)+3*n*(n+5)/2];
	int iprint=0;

	//确定rhobeg
	if(rhobeg<=0.0)rhobeg=1.0;
	for(int i=0;i<n;i++)
	{
		if(rhobeg>fabs(xub[i]-xlb[i])/10.0)rhobeg=fabs(xub[i]-xlb[i])/10.0;
	}
	//确定rhoend;
	if(rhoend<=0.0)rhoend=1.0e-6;
	if(rhoend>rhobeg/10.0)rhoend=rhobeg/10.0;

	int status = bobyqa((INTEGER)n, (INTEGER)npt, bobyqa_objfun_adapter, (void*)fcn, x, xlb, xub, (REAL)rhobeg, (REAL)rhoend, (INTEGER)iprint, (INTEGER)maxfun, w);

	delete []w;

	// Map the C++ status back onto the documented IFLAG=1..5 convention of the
// original Fortran interface.  The two implementations reorder the MAXFUN
// (3) and rounding (4) codes, so map explicitly rather than just negating.
switch (status) {
case BOBYQA_SUCCESS:              iflag = 0; break;
case BOBYQA_BAD_NPT:              iflag = 1; break;
case BOBYQA_TOO_CLOSE:            iflag = 2; break;
case BOBYQA_TOO_MANY_EVALUATIONS: iflag = 3; break;
case BOBYQA_ROUNDING_ERRORS:      iflag = 4; break;
case BOBYQA_STEP_FAILED:          iflag = 5; break;
default:                          iflag = -status; break;
}

if(status!=0)return false;

	return true;
}

//============================================================================//
// 1D bounded minimization (golden-section search)
//
// The previous 1D path used Numerical-Recipes mnbrak/brent together with a
// Confine() that clamped every probe point back into [mn,mx].  Clamping is
// wrong for a bracket method: when the minimum sits at (or near) a boundary,
// several probes collapse onto the same boundary value, the distinct-point
// assumption behind the parabolic step breaks, and the search converges to
// the wrong point or stalls.
//
// Golden-section only ever SHRINKS the user bracket [a,b]; it never evaluates
// outside it, so no clamping is needed and a boundary minimum is found
// correctly.  Convergence is linear (~0.618/step), ample for one scalar
// objective (a few tens of evaluations).
//============================================================================//
static bool BoundedBrent1D(void (*fcn)(int *,double *, double*),
                           double a, double b,
                           double xstart,
                           double &xmin, double &fmin,
                           double tol, int maxiter, int &iflag)
{
	iflag = 0;
	if (maxiter <= 0) maxiter = 200;

	// Order the bounds; degenerate interval -> evaluate and return the point.
	if (a > b) { double t = a; a = b; b = t; }
	if (a == b) {
		int n0 = 1; double f;
		fcn(&n0, &a, &f);
		xmin = a; fmin = f;
		return true;
	}

	// Two interior points at the golden ratio (C = 1/phi^2 = 0.3819660...).
	const double C = 0.6180339887498948482;  // golden-ratio conjugate R=(sqrt5-1)/2
	double c = b - C*(b - a);
	double d = a + C*(b - a);
	int n0 = 1;
	double fc, fd;
	fcn(&n0, &c, &fc);
	fcn(&n0, &d, &fd);

	int iter = 0;
	for (; iter < maxiter; ++iter) {
		if (fc < fd) {
			b = d; d = c; fd = fc;
			c = b - C*(b - a);
			fcn(&n0, &c, &fc);
		} else {
			a = c; c = d; fc = fd;
			d = a + C*(b - a);
			fcn(&n0, &d, &fd);
		}
		double xm = 0.5*(a + b);
		if ((b - a) <= tol*(fabs(xm) + 1.0)) break;
	}

	if (iter >= maxiter) iflag = 16; // legacy: did not fully converge

	xmin = 0.5*(a + b);
	fmin = (fc < fd) ? fc : fd;
	return true;
}

bool ExecuteBrent(void (*fcn)(int *,double *, double*), double mx,double mn, double vFrom, double vTo,double &vmin, double &fret, double ftol, int maxiter, int &iflag)
{
	double a = mn, b = mx;
	if (a > b) { double t = a; a = b; b = t; }
	// Honour the caller's initial guess only if it lies strictly inside the
	// bracket; otherwise start from the midpoint.  (Seed does not affect the
	// result, only the order of evaluations.)
	double xstart = (vFrom > a && vFrom < b) ? vFrom : 0.5*(a + b);
	double xmin, fmin;
	int iflag1 = 0;
	BoundedBrent1D(fcn, a, b, xstart, xmin, fmin, ftol, maxiter, iflag1);  // (void)ok
	vmin = xmin;
	fret = fmin;
	iflag = iflag1;
	return iflag ? false : true;
}
}//Namespace endding

bool BoundedPowell(void (*fcn)(int *,double *, double*), int n, double *x, double *xlb, double *xub, double rhobeg, double rhoend,int maxfun,int &iflag)
{
	return NsCChart::BoundedPowell(fcn, n, x, xlb, xub, rhobeg, rhoend, maxfun, iflag);
}

bool ExecuteBrent(void (*fcn)(int *,double *, double*), double mx,double mn, double vFrom, double vTo,double &vmin, double &fret, double ftol, int maxiter, int &iflag)
{
	return NsCChart::ExecuteBrent(fcn, mx, mn, vFrom, vTo, vmin, fret, ftol, maxiter, iflag);
}
