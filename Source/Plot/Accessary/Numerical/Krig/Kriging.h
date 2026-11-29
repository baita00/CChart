// Kriging.h: interface for the Kriging class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_KRIGING_H__2D4FB688_334E_464E_9E9F_55D489A8E5FC__INCLUDED_)
#define AFX_KRIGING_H__2D4FB688_334E_464E_9E9F_55D489A8E5FC__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "Interpolater.h"
#include "Matrix.h"
#include "Numeric.h"
#include <string>
#include <vector>
#include <tchar.h>
#include <iostream>
using namespace std;

//[FIX P5-long] variogram model selector for TKriging
enum KrigingVariogramModel
{
	kKrigVarAuto = -1,		//auto-select the best of the models below from the data
	kKrigVarLinear = 0,		//gamma(h) = nugget + slope*h  (historical behavior)
	kKrigVarSpherical = 1,
	kKrigVarExponential = 2,
	kKrigVarGaussian = 3
};

template<class ForwardIterator>
double GetDistance(const ForwardIterator start, int i, int j)
{
	return ::sqrt(::pow(((*(start+i)).x - (*(start+j)).x), 2) + ::pow(((*(start+i)).y - (*(start+j)).y), 2));
}

template<class ForwardIterator>
double GetDistance(double xpos, double ypos, const ForwardIterator start, int i)
{
	return ::sqrt(::pow(((*(start+i)).x - xpos), 2) + ::pow(((*(start+i)).y - ypos), 2));
}

template<class T, class ForwardIterator>
class TKriging : public TInterpolater<ForwardIterator>
{
public:
	TKriging(const ForwardIterator first, const ForwardIterator last, double dSemivariance,
			 int nModel = kKrigVarLinear, double dNugget = 0.0, double dSill = 0.0, double dRange = 0.0)
			 : m_dSemivariance(dSemivariance), m_nModel(nModel), m_dNugget(dNugget), m_dSill(dSill), m_dRange(dRange)
	{
		//[FIX P5-long] normalize: a stationary model without sill/range degenerates, fall back to linear
		if(m_nModel != kKrigVarLinear && (m_dSill <= 0 || m_dRange <= 0))m_nModel = kKrigVarLinear;
		m_nSize = 0;
		ForwardIterator start = first;
		while(start != last)
		{
			++m_nSize;
			++start;
		}

		m_matA.SetDimension(m_nSize, m_nSize);

		for(int j=0; j<m_nSize; j++)
		{
			for(int i=0; i<m_nSize; i++)
			{
				if(i == m_nSize-1 || j == m_nSize-1)
				{
					m_matA(i, j) = 1;
					if(i == m_nSize-1 && j == m_nSize-1)
						m_matA(i, j) = 0;
					continue;
				}
				m_matA(i, j) = GetSemivariogram(::GetDistance(first, i, j)); //[FIX P5-long]
			}
		}
		int nD;
		LUDecompose(m_matA, m_Permutation, nD);
	}
	double GetInterpolatedZ(double xpos, double ypos, ForwardIterator first, ForwardIterator last) throw(InterpolaterException)
	{
		int i;
		std::vector<double> vecB(m_nSize);
		for(i=0; i<m_nSize; i++)
		{
			double dist = ::GetDistance(xpos, ypos, first, i);
			vecB[i] = GetSemivariogram(dist); //[FIX P5-long]
		}
		vecB[m_nSize-1] = 1;

		LUBackSub(m_matA, m_Permutation, vecB);

		double z = 0;
		for(i=0; i<m_nSize-1; i++)
		{
			double inputz = (*(first+i)).z;
			z += vecB[i] * inputz;
		}
		//if(z < 0)z = 0;
		return z;
	}
private:
	//[FIX P5-long] general variogram gamma(h); linear+nugget=0 reproduces the historical slope*h exactly
	double	GetSemivariogram(double h)
	{
		if(h <= 0)return 0;
		switch(m_nModel)
		{
		case kKrigVarSpherical:
			{
				if(h >= m_dRange)return m_dNugget + m_dSill;
				double r = h / m_dRange;
				return m_dNugget + m_dSill * (1.5 * r - 0.5 * r * r * r);
			}
		case kKrigVarExponential:
			return m_dNugget + m_dSill * (1.0 - ::exp(-3.0 * h / m_dRange));
		case kKrigVarGaussian:
			return m_dNugget + m_dSill * (1.0 - ::exp(-3.0 * h * h / (m_dRange * m_dRange)));
		default://linear
			return m_dNugget + m_dSemivariance * h;
		}
	}
private:
	TMatrix<T> m_matA;
	vector<int> m_Permutation;
	int m_nSize;
	double m_dSemivariance;
	//[FIX P5-long] variogram parameters
	int		m_nModel;
	double	m_dNugget;
	double	m_dSill;
	double	m_dRange;
};

typedef TKriging<double, Point3D*> Kriging;

#endif // !defined(AFX_KRIGING_H__2D4FB688_334E_464E_9E9F_55D489A8E5FC__INCLUDED_)
