#ifndef __POWELL_32167_H__
#define __POWELL_32167_H__

//
//BOBYQA iflag返回值的含义：
//IFLAG=1, Return from BOBYQA because NPT is not in the required interval
//IFLAG=2, Return from BOBYQA because one of the differences XU(I)-XL(I)/6X is less than 2*RHOBEG.
//IFLAG=3, Return from BOBYQA because FCN has been called MAXFUN times.
//IFLAG=4, Return from BOBYQA because of much cancellation in a denominator.
//IFLAG=5, Return from BOBYQA because a trust region step has failed to reduce Q.
//

extern "C" void	__stdcall BOBYQA(void (__stdcall *fcn)(int *,double *, double*),int* n, int* npt, double* x, double* xlb, double* xub, double* rhtbeg, double* rhoend, int* iprint, int* maxfun, double* workspace, int *iflag);

bool BoundedPowell(void (__stdcall *fcn)(int *,double *, double*), int n, double *x, double *xlb, double *xub, double rhobeg, double rhoend,int maxfun,int &iflag);

bool ExecuteBrent(void (__stdcall *fcn)(int *,double *, double*), double mx,double mn, double vFrom, double vTo,double &vmin, double &fret, double ftol, int maxiter, int &iflag);

#endif