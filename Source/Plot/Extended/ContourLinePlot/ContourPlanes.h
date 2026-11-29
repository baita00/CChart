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

#pragma warning(disable:4786)

#include <windows.h>

#include <vector>
using namespace std;

#include "../../Basic/CChartNameSpace.h"
#include "../../Basic/MyArchive.h"

Declare_Namespace_CChart

class CPlanes
{
public:
	CPlanes();
	virtual ~CPlanes();
protected:
	void	SetDefaults();

	DECLARE_SETTING_FUNCS(CPlanes);
	DECLARE_MYSERIAL(CPlanes);
protected:
	
	vector<double> m_vPlanes;			// value of contour planes
	int		m_nContourLines;

	DECLARE_FIELD_BOOL_V(bool, Exponential, b);
	DECLARE_FIELD_BOOL_V(bool, PlanesReady, b);

public:
	size_t GetNPlanes()
	{
		return this->m_vPlanes.size();
	};
	vector<double>& GetPlanes()
	{
		return this->m_vPlanes;
	};
	double	GetPlane(size_t i)
	{
		if(i >= this->m_vPlanes.size())return 0.0;
		return this->m_vPlanes[i];
	};
	void	SetPlane(double height, size_t i)
	{
		if(i >= this->m_vPlanes.size())return;
		this->m_vPlanes[i] = height;
	};

public:
	void	ClrPlanes();
	void	AddPlane(double height);
};

template<class ContourT>
class CContourPlanes : public CPlanes
{
public:
	CContourPlanes();
	virtual ~CContourPlanes();

protected:
	void	SetDefaults();

public:
	// Set the isocurve values
	void	SetPlanes(const std::vector<double>& vPlanes);
	void	SetPlanes(double *planes, int num);
	void	SetPlanes(int nPlanes);
	void	SetPlanes(int nPlanes, bool bExponential);
};

template<class ContourT>
CContourPlanes<ContourT>::CContourPlanes()
{
	SetDefaults();
}

template<class ContourT>
CContourPlanes<ContourT>::~CContourPlanes()
{

}

template<class ContourT>
void	CContourPlanes<ContourT>::SetDefaults()
{
	this->m_vPlanes.resize(21);
	for (size_t i = 0; i < this->m_vPlanes.size(); ++i)
	{
		this->m_vPlanes[i] = -1 + i * 0.1;
	}
}

template<class ContourT>
void CContourPlanes<ContourT>::SetPlanes(const std::vector<double>& vPlanes)
{
	ContourT *pT = static_cast<ContourT*>(this);
	// cleaning memory
	pT->CleanMemory();

	this->m_vPlanes.clear();
	this->m_vPlanes = vPlanes;

	this->m_nContourLines = (int)vPlanes.size();
	this->m_bPlanesReady = true;
}

template<class ContourT>
void CContourPlanes<ContourT>::SetPlanes(double *planes, int num)
{
	if(num<=0)return; //[FIX M4] avoid &vPlanes[0] on empty vector / negative resize
	ContourT *pT = static_cast<ContourT*>(this);
	std::vector<double> vPlanes;
	vPlanes.resize(num);
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
	memcpy_s(&vPlanes[0], num*sizeof(double), planes, num*sizeof(double));
#else
	memcpy(&vPlanes[0], planes, num*sizeof(double));
#endif
	SetPlanes(vPlanes);
}

template<class ContourT>
void CContourPlanes<ContourT>::SetPlanes(int nPlanes)
{
	SetPlanes(nPlanes, false);
}

template<class ContourT>
void CContourPlanes<ContourT>::SetPlanes(int nPlanes, bool bExponential)
{
	ContourT *pT = static_cast<ContourT*>(this);
	//ASSERT(nPlanes > 2);
	if(nPlanes<=0)
	{
		pT->CleanMemory();
		this->m_vPlanes.clear();
		this->m_nContourLines = 0;
		return;
	}

	if( (this->m_vPlanes.size() == this->m_nContourLines) && (nPlanes == this->m_nContourLines) && (nPlanes>=1) && this->m_bPlanesReady)return; 

	_TRACE(_T("SetPlanes\n"));
	//
	double mn, mx, no, xo;

	if( !pT->IsMapRangeSet() && pT->IsAutoMapRange() )
	{
		pT->CalcMapRange(mn, mx, no, xo);

		pT->GetMapRange()[0] = mn;
		pT->GetMapRange()[1] = mx;
		pT->GetMapRange()[2] = no;
		pT->GetMapRange()[3] = xo;

		pT->SetMapRangeSet(true);
	}
	else
	{
		mn = pT->GetMapRange()[0];
		mx = pT->GetMapRange()[1];
		no = pT->GetMapRange()[2];
		xo = pT->GetMapRange()[3];
	}
 	mn = no;
 	mx = xo;

// 	if( !pT->IsMapRangeSet() && pT->IsAutoMapRange() )
// 	{
// 		pT->CalcMapRange(mn, mx);
// 
// 		pT->GetMapRange()[0] = mn;
// 		pT->GetMapRange()[1] = mx;
// 
// 		pT->SetMapRangeSet(true);
// 	}
// 	mn = pT->GetOriRange()[0];
// 	mx = pT->GetOriRange()[1];

	double mini, maxi, delta;

	std::vector<double> vPlanes;
	vPlanes.resize(nPlanes);
	if (!bExponential || mn <= 0.0)
	{
		mini = mn + (mx - mn) / (256.0 * nPlanes);
		maxi = mx - (mx - mn) / (256.0 * nPlanes);

		double inRange[2]={mini, maxi};
		double outRange[2];
		int nTicks, nMinor;
		GetOptimalRangeExact(inRange, outRange, &nTicks, &nMinor);
		maxi = outRange[1];
		mini = outRange[0];
	}
	else
	{
		mini = mn * pow(mx / mn, 1.0 / (256.0 * nPlanes));
		maxi = mx / pow(mx / mn, 1.0 / (256.0 * nPlanes));
	}

	if (!bExponential || mn <= 0.0)
	{
		delta = (maxi - mini) / ( (nPlanes<=1)?1:(nPlanes-1) );
	}
	else
	{
		delta = pow(maxi / mini, 1.0 / nPlanes);
	}
	for (int i = 0; i < nPlanes; ++i)
	{
		if (!bExponential || mn <= 0.0)
		{
			vPlanes[i] = maxi - i * delta;
		}
		else
		{
			vPlanes[i] = maxi / pow(delta, i);
		}
	}

	SetPlanes(vPlanes);
}
Declare_Namespace_End