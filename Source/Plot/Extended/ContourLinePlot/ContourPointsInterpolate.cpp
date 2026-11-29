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

#include "ContourPointsInterpolate.h"
#include "../../Basic/PlotUtility.h"

using namespace NsCChart;

CContourPointsInterpolate::CContourPointsInterpolate()
{
	SetDefaults();
}

CContourPointsInterpolate::~CContourPointsInterpolate()
{

}

void	CContourPointsInterpolate::SetDefaults()
{
	m_nSrcVersion = -1; //[FIX H12] force a first sync
}

void	CContourPointsInterpolate::CopySettings(const CContourPointsInterpolate *src)
{
	CContourPoints::CopySettings(src);
	CMyInterpolaters::CopySettings(src);
}

void	CContourPointsInterpolate::CopyAll(const CContourPointsInterpolate *src)
{
	CopySettings(src);
}

void	CContourPointsInterpolate::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForContourPointsInterpolate);

	CContourPoints::Serialize(ar);
	CMyInterpolaters::Serialize(ar);
}

bool	CContourPointsInterpolate::SyncCtrlPointsIfNeeded()
{
	vector<CtrlPoint> *pvPoints = GetCtrlPoints(this);
	if(!pvPoints)return false; //[FIX H12] registry lookup failed

	long long nVer = GetDataVersion(this);
	if(nVer == m_nSrcVersion)return true;

	SyncCtrlPointsData(pvPoints);
	m_nSrcVersion = nVer;
	return true;
}

double	CContourPointsInterpolate::GetContourHeight(double x, double y, void *pPara)
{
	//[FIX P4] pPara carries the owning plot instance (SetFieldFcn(GetContourHeight, (CContourPointsInterpolate*)this)),
	//[FIX P4] so every plot evaluates with its own per-plot interpolaters instead of process-wide statics
	CContourPointsInterpolate *pThis = (CContourPointsInterpolate *)pPara;
	CContourPoints *pCP = pThis ? pThis : m_pThisContourPoints; //[FIX P4] legacy fallback (no pPara): grid mode only
	if(!pCP)return MyNaN(); //[FIX P2]

	if(pCP->IsGrided())
	{
		if(pCP->m_vXGrids.size()<=1 || pCP->m_vYGrids.size()<=1 || pCP->m_vHeights.size()!=pCP->m_vXGrids.size()*pCP->m_vYGrids.size())
			return MyNaN(); //[FIX P2]
		return Map2D(x, y, &pCP->m_vXGrids[0], (int)pCP->m_vXGrids.size(), &pCP->m_vYGrids[0], (int)pCP->m_vYGrids.size(), &pCP->m_vHeights[0], true, false, pCP->GetOrder());
	}
	else
	{
		if(!pThis)return MyNaN(); //[FIX P4] arbitrary-points mode needs the owning plot's interpolaters
		vector<CtrlPoint> *pvPoints = GetCtrlPoints(pCP);
		if(!pvPoints)return MyNaN(); //[FIX P2]
		
		if(pvPoints->size()==0)return MyNaN(); //[FIX P2]
		if(pvPoints->size()==1)return (*pvPoints)[0].def.z;
				//[FIX H12] sync by registry data version, not by point count: same-count edits
		//(AddCtrlPoint in-place update, SetCtrlPoints, Reset, ReadPoints/ReadBuffer, or
		//direct vector edits followed by TouchCtrlPoints) must reach the interpolaters
		//and drop their delaunay / LU / IDW / trend caches
		if(!pThis->SyncCtrlPointsIfNeeded())return MyNaN(); //[FIX H12]
		
		switch(pThis->m_nInterpolateMethod)
		{
		case kInterpTP:
			return pThis->m_cTrendPlane.GetValue(x, y);
		case kInterpHTP:
			return pThis->m_cHarmonicTrendPlane.GetValue(x, y);
		case kInterpNNI:
			return pThis->m_cNNI.GetValue(x, y);
		case kInterpIDW:
			return pThis->m_cIDW.GetValue(x, y);
		case kInterpKrig:
			return pThis->m_cKriging.GetValue(x, y);
		default:
			return MyNaN(); //[FIX P2]
		}
	}
}
