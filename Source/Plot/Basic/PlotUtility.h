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

#pragma once

#include <windows.h>
#include "MyString.h"
#include "CChartNameSpace.h"
#include <vector>

#include "Renderring/RenderActions.h"
#include "Renderring/GdiBase.h"

using namespace std;

Declare_Namespace_CChart

enum
{
	kGradientL2R,
	kGradientT2B,
	kGradientLT2RB,
	kGradientLB2RT,
	kGradientCt2Bd,
	kGradientHCt2Bd,
	kGradientVCt2Bd,
	kGradientRadial,
	
	kGradientTypeCount
};

const	double fMaxVal	=	1e120;
const	double fMinVal	=	1e-120;

/* [FIX NT-1] axis tick calculation mode: 0=CChart(default) 1=float 2=nice.
   Process-wide runtime switch; deliberately NOT serialized and NOT exported. */
enum eTickCalcMode
{
	kTickCalcCChart = 0,
	kTickCalcFloat  = 1,
	kTickCalcNice   = 2
};
void			SetTickCalcMode(int mode);
int			GetTickCalcMode(void);

BOOL			__IsValidAddress(const void* lp, size_t nBytes, BOOL bReadWrite = TRUE );

bool			FloatEqual(double v1, double v2);
bool			IsInteger(double val);
double			MySign(double val);
double			Ipl_1D_Lin(double x, double x1, double x2, double v1, double v2);
double			Ipl_1D_Lin(double x, double *px, double *pv);
double			Ipl_FD(double t, double *y, int len);
double			Ipl_BD(double t, double *y, int len);
double			Ipl_Nl(double t, double *x, double *ya, int len);

template<typename T>
void		ConfineVal(T &val, T mn, T mx)
{
	if(val<mn)val=mn;
	if(val>mx)val=mx;
}

template<typename T>
int		GetGridIndex(T val, const vector<T> &vGrid)
{
	if(vGrid.size()==0)return -1;

	if(val<vGrid[0])
	{
		return -1;
	}
	if(val>=vGrid[vGrid.size()-1])
	{
		return (int)vGrid.size()-1;
	}
	for(int i=0; i<(int)vGrid.size()-1; ++i)
	{
		if(val>=vGrid[i] && val<vGrid[i+1])
		{
			return i;
		}
	}
	return -1;
}

template<typename T>
int		GetGridIndex(T val, T* pGrid, int nLen)
{
	if(!pGrid || nLen<=0)return -1;
	vector<T> vGrid(pGrid, pGrid+nLen);
	return GetGridIndex(val, vGrid);
}

double	Map1D(double fV, double *pGrid, double *pHeight, int nLen, bool bNonlin, int nOrder);
double	Map2D(double fX, double fY, double *pGx, int nLx, double *pGy, int nLy, double *pHeight, bool bXPrior=true, bool bNonlin=false, int nOrder=4);

template<typename T>
double			GetArrSum(T *pVal, int len)
{
	if(!pVal || len<=0)return 0.0;;

	double sum = 0;
	for(int i=0; i<len; ++i)
	{
		sum += pVal[i];
	}
	return sum;
}

// 等间隔数组微分
template<typename T>
void			GetEvenlyDiffential(T *pVal, int len, double *pDiff)
{
	if(!pVal || len<=0)return;

#if defined(_MSC_VER) && (_MSC_VER>=1400) && defined(_OPENMP)
#	pragma omp parallel for
#endif
	for(int i=0; i<len; ++i)
	{
		if(i==0)pDiff[i] = pVal[i+1]-pVal[i];
		else if(i==len-1)pDiff[i] = pVal[i]-pVal[i-1];
		else pDiff[i] = (pVal[i+1] - pVal[i-1])/2.0;
	}
}

//员浠籪=ax+b
template<typename T>
void			LinearTransformArr(T *pVal, int len, double a, double b)
{
	if(!pVal || len<=0)return;

#if defined(_MSC_VER) && (_MSC_VER>=1400) && defined(_OPENMP)
#	pragma omp parallel for
#endif
	for(int i=0; i<len; ++i)
	{
		pVal[i] = a*pVal[i] + b;
	}
}

//员浠籪=a|x|+b
template<typename T>
void			LinearTransformAbsArr(T *pVal, int len, double a, double b)
{
	if(!pVal || len<=0)return;

#if defined(_MSC_VER) && (_MSC_VER>=1400) && defined(_OPENMP)
#	pragma omp parallel for
#endif
	for(int i=0; i<len; ++i)
	{
		pVal[i] = a*fabs(pVal[i]) + b;
	}
}


template<typename TypeT>
bool			ValInArray(TypeT val, TypeT *array, int len);

template<typename TypeT>
bool			ValInVector(TypeT val, vector<TypeT> &vect)
{
	return ValInArray<TypeT>(val, &vect[0], (int)vect.size());
}

template<typename TypeT>
bool			ValInArray(TypeT val, TypeT *array, int len)
{
	for(int i=0; i<len; ++i)
	{
		if(val == array[i])return true;
	}
	return false;
}

template<typename TypeT>
TypeT			GetMiddle(const TypeT *array, int len)
{
	if(len<=0)return 0.0;

	if(len%2==0)
	{
		return (array[len/2-1]+array[len/2])/2;
	}
	else
	{
		return array[len/2];
	}
}

template<typename TypeT>
TypeT			GetMedian(TypeT *array, int len)
{
//	TypeT *arr = new TypeT[len];
//	if(!arr)return 0;
//	memcpy(arr, array, len*sizeof(TypeT));
//	sort(arr, arr+len);
//	TypeT ret = GetMiddle<TypeT>(arr, len);
//	delete []arr;
//	return ret;

	if(!array || len<=0)return 0;
	vector<TypeT> vT(array, array+len);
	/* [FIX PP-F2] nth_element replaces the full sort: O(n) instead of O(n log n).
	   The resulting median is bit identical to the sorted order:
	     odd  len -> vT[len/2]                     == sorted[len/2]
	     even len -> (max(vT[0..len/2-1]) + vT[len/2]) / 2
	                 == (sorted[len/2-1] + sorted[len/2]) / 2  */
	if(len%2==0)
	{
		nth_element(vT.begin(), vT.begin()+len/2, vT.end());
		TypeT lo = *max_element(vT.begin(), vT.begin()+len/2);
		return (lo + vT[len/2])/2;
	}
	else
	{
		nth_element(vT.begin(), vT.begin()+len/2, vT.end());
		return vT[len/2];
	}
}

//值瞬
template<typename T>
void			AverageFilter(T *pVal, int len, int kernelSize)
{
	if(!pVal || len<=0)return;
	if(kernelSize<=1)return;

	if(kernelSize%2==0)kernelSize+=1;
	int h = (kernelSize - 1)/2;
	T *pV = new T[len];
	T *buff = new T[kernelSize];
	int index;

	for(int i=0; i<len; ++i)
	{
		if(i>=h && i<=len-1-h)
		{
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
			memcpy_s(buff, kernelSize*sizeof(T), pVal+i-h, kernelSize*sizeof(T));
#else
			memcpy(buff, pVal+i-h, kernelSize*sizeof(T));
#endif
		}
		else
		{
			for(int j=-h; j<=h; ++j)
			{
				index = i+j;
				if(index<0)index=0;
				if(index>len-1)index=len-1;
				buff[j+h] = pVal[index];
			}
		}
		pV[i] = GetArrSum<T>(buff, kernelSize)/(double)kernelSize;
	}

#if	defined(_MSC_VER) && (_MSC_VER>=1300)
	memcpy_s(pVal, len*sizeof(T), pV, len*sizeof(T));
#else
	memcpy(pVal, pV, len*sizeof(T));
#endif
	delete []buff;
	delete []pV;
}

//值瞬
template<typename T>
void			MedianFilter(T *pVal, int len, int kernelSize)
{
	if(!pVal || len<=0)return;
	if(kernelSize<=1)return;

	if(kernelSize%2==0)kernelSize+=1;
	int h = (kernelSize - 1)/2;
	T *pV = new T[len];
	T *buff = new T[kernelSize];
	int index;
	for(int i=0; i<len; ++i)
	{
		if(i>=h && i<=len-1-h)
		{
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
			memcpy_s(buff, kernelSize*sizeof(T), pVal+i-h, kernelSize*sizeof(T));
#else
			memcpy(buff, pVal+i-h, kernelSize*sizeof(T));
#endif
		}
		else
		{
			for(int j=-h; j<=h; ++j)
			{
				index = i+j;
				if(index<0)index=0;
				if(index>len-1)index=len-1;
				buff[j+h] = pVal[index];
			}
		}
		pV[i] = GetMedian<T>(buff, kernelSize);
	}

#if	defined(_MSC_VER) && (_MSC_VER>=1300)
	memcpy_s(pVal, len*sizeof(T), pV, len*sizeof(T));
#else
	memcpy(pVal, pV, len*sizeof(T));
#endif
	delete []buff;
	delete []pV;
}

template<typename TypeT>
TypeT			GetMax(TypeT *array, int len)
{
	if(!array || len<=0)return 0;

	// method 1
//	TypeT *arr = new TypeT[len];
//	if(!arr)return 0;
//	memcpy(arr, array, len*sizeof(TypeT));
//	sort(arr, arr+len);
//	TypeT ret = arr[len-1];
//	delete []arr;
//	return ret;

	// method 2
//	if(!array || len<=0)return;
//	vector<TypeT> vT(array, array+len);
//	sort(vT, vT+len);
//	return vT[len-1];

	// mehtod 3
	TypeT mx = array[0];
	for(int i=1; i<len; ++i)
	{
		if(array[i]>mx)mx=array[i];
	}
	return mx;
}

template<typename TypeT>
TypeT			GetMin(TypeT *array, int len)
{
	if(!array || len<=0)return 0;

	//method 1
//	TypeT *arr = new TypeT[len];
//	if(!arr)return 0;
//	memcpy(arr, array, len*sizeof(TypeT));
//	sort(arr, arr+len);
//	TypeT ret = arr[0];
//	delete []arr;
//	return ret;

	// method 2
//	if(!array || len<=0)return;
//	vector<TypeT> vT(array, array+len);
//	sort(vT, vT+len);
//	return vT[0];

	// mehtod 3
	TypeT mn = array[0];
	for(int i=1; i<len; ++i)
	{
		if(array[i]<mn)mn=array[i];
	}
	return mn;
}

template<typename TypeT>
void			GetArrRange(TypeT *pVal, int len, TypeT &mn, TypeT &mx)
{
	if(!pVal || len<=0)return;
	
	mn = GetMin<TypeT>(pVal, len);
	mx = GetMax<TypeT>(pVal, len);
}

template<typename TypeT>
TypeT			GetAbsMax(TypeT *array, int len)
{
	if(!array || len<=0)return 0;

	size_t idx = 0;
	TypeT cur = fabs(array[0]); /* [FIX PD-C-04] seed with magnitude */
	if(fabs(array[0])==0)idx = 0;
	for(int i=1; i<len; ++i)
	{
		if(fabs(array[i])>=cur) /* [FIX PD-C-04] compare magnitudes */
		{
			cur=fabs(array[i]);
			idx = i;
		}
	}
	return array[idx];
}

template<typename TypeT>
TypeT			GetAbsMin(TypeT *array, int len)
{
	if(!array || len<=0)return 0;

	size_t idx = 0;
	TypeT cur = fabs(array[0]); /* [FIX PD-C-04] seed with magnitude */
	if(fabs(array[0])==0)idx = 0;
	for(int i=1; i<len; ++i)
	{
		if(fabs(array[i])<=cur) /* [FIX PD-C-04] compare magnitudes */
		{
			cur=fabs(array[i]);
			idx = i;
		}
	}
	return array[idx];
}

template<typename T>
void			GetMaxIndex(T *pVal, int len, T &mx, int &nIndex)
{
	if(!pVal || len<=0)return;
	
	mx = pVal[0];
	nIndex = 0;
	for(int i=1; i<len; ++i)
	{
		if(pVal[i]>mx)
		{
			mx = pVal[i];
			nIndex = i;
		}
	}
}

template<typename T>
void			GetMinIndex(T *pVal, int len, T &mn, int &nIndex)
{
	if(!pVal || len<=0)return;
	
	mn = pVal[0];
	nIndex = 0;
	for(int i=1; i<len; ++i)
	{
		if(pVal[i]<mn)
		{
			mn = pVal[i];
			nIndex = i;
		}
	}
}

template<typename T>
void			GetCrossPos(T *pVal, int len, T dest, vector<int> &vPos)
{
	if(!pVal || len<=0)return;
	
	vPos.clear();
	for(int i=0; i<len-1; ++i)
	{
		if((dest-pVal[i])*(dest-pVal[i+1]) <= 0.0)vPos.push_back(i);
	}
}

template<typename T>
void			GetAbsCrossPos(T *pVal, int len, T dest, vector<int> &vPos)
{
	if(!pVal || len<=0)return;
	
	vPos.clear();
	for(int i=0; i<len-1; ++i)
	{
		if((dest-fabs(pVal[i]))*(dest-fabs(pVal[i+1])) <= 0.0 && pVal[i]*pVal[i+1] >= 0.0)vPos.push_back(i);
	}
}

template<typename TypeT>
bool			IsAlternate(TypeT *array, int len)
{
	int c1, c2, c3;
	c1 = c2 = c3 = 0;
	for(int i=0; i<len; ++i)
	{
		if(array[i]<0)c1++;
		else if(array[i]==0)c2++;
		else c3++;
	}
	if(c1==0 || c3==0)return false;
	else return true;
}

template<typename TypeT>
void			CopyArray(TypeT *pDest, double *pSrc, int nLen, int nWhichDim)
{
	int dim = sizeof(TypeT)/sizeof(double);
	if(nWhichDim<0 || nWhichDim>=dim)return;

#if defined(_MSC_VER) && (_MSC_VER>=1400) && defined(_OPENMP)
#	pragma omp parallel for
#endif
	for(size_t i=0; i<nLen; ++i)
	{
		pDest[i]->val[nWhichDim] = pSrc[i];
	}
/*
#ifdef _WIN64
	for(size_t i=0; i<nLen; ++i)
	{
		pDest[i]->val[nWhichDim] = pSrc[i];
	}
#else
	int StepEDI = sizeof(double)*dim;
	int	StepESI = sizeof(double);
	
	int nOffset = sizeof(double)*nWhichDim;
	
	__asm
	{
		push esi
		push edi
		
		mov esi, pSrc
		mov edi, pDest
		add edi, nOffset
		mov ecx, nLen
			
_cploop1:
		movq mm0, [esi]
		movq [edi], mm0
		
		add esi, StepESI
		add edi, StepEDI
		
		dec ecx
		jnz _cploop1
		
		emms
		
		pop edi
		pop esi
	}	
#endif
	*/
}

template<typename TypeT>
void			CopyArray(double *pDest, TypeT *pSrc, int nLen, int nWhichDim)
{
	int dim = sizeof(TypeT)/sizeof(double);
	if(nWhichDim<0 || nWhichDim>=dim)return;

#if defined(_MSC_VER) && (_MSC_VER>=1400) && defined(_OPENMP)
#	pragma omp parallel for
#endif
	for(size_t i=0; i<nLen; ++i)
	{
		pDest[i] = pSrc[i]->val[nWhichDim];
	}
/*
#ifdef _WIN64
	for(size_t i=0; i<nLen; ++i)
	{
		pDest[i] = pSrc[i]->val[nWhichDim];
	}
#else
	int StepEDI = sizeof(double);
	int	StepESI = sizeof(double)*dim;
	
	int nOffset = sizeof(double)*nWhichDim;
	
	__asm
	{
		push esi
		push edi
		
		mov esi, pSrc
		mov edi, pDest
		add esi, nOffset
		mov ecx, nLen
			
_cploop2:
		movq mm0, [esi]
		movq [edi], mm0
		
		add esi, StepESI
		add edi, StepEDI
		
		dec ecx
		jnz _cploop2
		
		emms
		
		pop edi
		pop esi
	}
#endif
	*/
}

COLORREF		Ipl_Color(double x, double x1, double x2, COLORREF cr1, COLORREF cr2);

bool			Xor(bool a, bool b);

double			RoundToRange( double value, double range );
int				GetMagnitude( double value );
double			GetRemain( double value);
bool			IsSameMag( double v1, double v2 );
double			RoundToInt( double value );
double			Round( double value, int level );

int				GetRemainLength(double value);

double			MyRange(const double *range);
bool			InRange(double val, const double *range);
bool			InRange(const double *data, const double *xRange, const double *yRange);
void			MoveRange(double *range, double dx);
bool			CompareRange(const double *range1, const double *range2);
void			ResetTicks(const double *range, int &ticks);
void			GetOptimalRange( double *inRange, double *outRange, bool closeRange, 
								bool optimalExact, bool optimalZeroRepair, bool optimalSymetryRepair, bool optimalExtendL, bool optimalExtendU);
void			GetOptimalRange( double *inRange, double *outRange,	int *nTicks, int *nMinor, bool closeRange,
								bool optimalExact, bool optimalZeroRepair, bool optimalSymetryRepair, bool optimalExtendL, bool optimalExtendU );
void			GetOptimalRangePrivate( double *inRange, double *outRange,	int *nTicks, int *nMinor, double margin, double wasted,
									   bool optimalExact, bool optimalZeroRepair, bool optimalSymetryRepair, bool optimalExtendL, bool optimalExtendU );
void			GetOptimalRangeExact( double *inRange, double *outRange,int *nTicks, int *nMinor, int nSegsPrefer=5 );
void			GetOptimalRangeByInterval( double *inRange, double *outRange, double interval, int *nTicks, int *nMinor);
double			GetTickOptimalTickInterval( double lower, double upper );
void			GetLogValue(double val, int &ev, double &rv);
void			RegulateTicks(double dMin, double dMax, int &nTicks, int &nMinorTicks, double &tickMin, double &tickMax);
void			ComputeTicksWithGap(double dMin, double dMax, double gap, int &nTicks, int &nMinorTicks, double &tickMin, double &tickMax);
/* [FIX NT-2] standard nice-number ticks; target = current expected tick count */
double			NiceTickStep(double dMin, double dMax, int nTargetTicks);
void			ComputeNiceTicks(double dMin, double dMax, int nTargetTicks, int &nTicks, int &nMinorTicks, double &tickMin, double &tickMax);


bool			MyStr2Time(const tstring &strTime, const tstring &fmt, time_t &tmTime);
time_t			MyStr2Time(const tstring &strTime, const tstring &fmt);
bool			MyTime2Str(time_t tmTime, tstring &strTime, const tstring &fmt);
tstring			MyTime2Str(time_t tmTime, const tstring &fmt);

tstring			GetFileName(const tstring &pathName);
tstring			GetFileExt(const tstring &pathName);
bool			CheckFileExt(const tstring &pathName, const tstring &ext, bool caseSensitive);

bool			ValInInterval(double val, double low, double high);
void			SetMyCapture(HWND hWnd);

bool			IsHandle(HANDLE handle);

FIXED			FloatToFixed(double fval);

COLORREF		MixColor(COLORREF cr1, COLORREF cr2, double rat);
COLORREF		ReverseColor(COLORREF cr);



Declare_Namespace_End
