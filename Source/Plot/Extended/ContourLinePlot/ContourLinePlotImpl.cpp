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

#include "ContourLInePlotImpl.h"
#include "../../Basic/PlotData/PlotData.h"
#include "ListContour.h"
#include <sstream>

#if defined(_MSC_VER) && (_MSC_VER>=1400)
#	include <omp.h>
#endif

using namespace NsCChart;
namespace NsCChart{
	extern double TestFunction(double x, double y);
}
CContourLinePlotImpl::CContourLinePlotImpl()
{
	SetMajorHGrids(false);
	SetMajorVGrids(false);

	SetXAutoRange(false);
	SetYAutoRange(false);
	
	//SetLegendShow(false);
	
	//SetNContour(21);
	m_nContourLines = 21;
	SetDataInfoShow(false);
}

CContourLinePlotImpl::~CContourLinePlotImpl()
{
	
}

void	CContourLinePlotImpl::CopySettings(const CContourLinePlotImpl *src)
{
	CContourLinePlot::CopySettings(src);
	CXYPlotBasicImpl::CopySettings(src);
	DECLARE_MEMBER_SET(DataInfoShow, b);
}

void	CContourLinePlotImpl::CopyAll(const CContourLinePlotImpl *src)
{
	CContourLinePlot::CopyAll(src);
	CXYPlotBasicImpl::CopyAll(src);
	DECLARE_MEMBER_SET(DataInfoShow, b);
}

void	CContourLinePlotImpl::Serialize(CMyArchive &ar)
{
	CContourLinePlot::Serialize(ar);
	CXYPlotBasicImpl::Serialize(ar);
	DECLARE_SERIAL_MEMBER(DataInfoShow, b);
}

void	CContourLinePlotImpl::FinalDraw( HDC hDC, const RECT &destRect )
{
	if(!hDC)
	{
		CGlobal::SetLastError(_TEXT("Drawing HDC is null."));
		return;
	}

	if(IsCreating())
	{
		DrawDefScreen(hDC, destRect);
		CGlobal::SetLastError(_TEXT("The contour data is creating when drawing action occur."));
		return;
	}

	CGlobal::MyLock();
	int nOldMapmode = SetMapMode(hDC, MM_TEXT);

	m_pThisContour = this;
	if(GetFieldFcn() == GetContourHeight)
	{
		InitContourRangeByPoints();
	}

	if(!InitContourLines(hDC, destRect))
	{
		DrawDefScreen(hDC, destRect);
		CGlobal::MyUnlock();
		CGlobal::SetLastError(_TEXT("The contour data is not initialized for drawing."));
		return;
	}
	
	CXYPlotBasicImpl::FinalDraw(hDC, destRect);

	SetMapMode(hDC, nOldMapmode);
	CGlobal::MyUnlock();
}

bool CContourLinePlotImpl::IsDataInfoShow()
{
	return m_bDataInfoShow;
}

void CContourLinePlotImpl::SetDataInfoShow(bool bDraw)
{
	m_bDataInfoShow = bDraw;
	for(int i=0;i<GetPlotDataCount();i++)
	{
		GetPlotData(GetDataID(i))->SetInfoShow(bDraw);
	}
}

int CContourLinePlotImpl::GetPlotDataLevels()
{
	return (int)GetNPlanes();
}

bool CContourLinePlotImpl::CreateContour()
{
	m_bIsCreating = true;
	//EnterCriticalSection(&m_csContour);
	CGlobal::MyLock();
	InitThis();
	Generate();

	if(m_fcnPreInitAction)m_fcnPreInitAction(m_pParaPreInitAction);

	DeleteAllData();

// #if defined(_MSC_VER) && (_MSC_VER>=1400) && defined(_OPENMP)
// #	pragma omp parallel for private(dataID)
// #endif
	for (int i=0; i<(int)GetNPlanes(); ++i)
	{
		if(m_fcnUserInitAction)m_fcnUserInitAction(m_pParaUserInitAction);
		CLineStripList* pStripList=GetLines((UINT)i);
		//ASSERT(pStripList);
		tostringstream ostr;
		tstring info = _TEXT("");
		
		for (CLineStripList::iterator pos=pStripList->begin(); pos != pStripList->end() ; ++pos)
		{
			CLineStrip* pStrip=(*pos);
			//ASSERT(pStrip);
			if (pStrip->empty())
				continue;

			MyVData2D vData;
			//vData.clear();
			//[FIX C2] Q1: prefer exact crossing coordinates from the registry
			std::vector<std::pair<double,double> > vPts;
			if (GetPreciseStripPoints((UINT)i, pStrip, vPts))
			{
				for (size_t k = 0; k < vPts.size(); ++k)
				{
					DataPoint2D datapoint;

					datapoint.val[0]=vPts[k].first;
					datapoint.val[1]=vPts[k].second;
					vData.push_back(datapoint);
				}
			}
			else
			{
				for (CLineStrip::iterator pos2=pStrip->begin(); pos2 != pStrip->end() ; ++pos2)
				{
					// retreiving index
					int index=*pos2;
					DataPoint2D datapoint;

					datapoint.val[0]=GetXi(index);
					datapoint.val[1]=GetYi(index);
					vData.push_back(datapoint);
				}
			}

			int dataID;
// #if defined(_MSC_VER) && (_MSC_VER>=1400) && defined(_OPENMP)
// #	pragma omp critical
// #endif
			{
				dataID=AddCurve(vData);
			}
			
			if(info == _TEXT(""))
			{
				ostr.precision(m_nContourInfoPrecision);
				ostr.str(_TEXT(""));
				//ostr<<GetValue(x,y);
				ostr<<GetPlane(i);
				info = ostr.str();
				//info.Format("%g",GetValue(x,y));
			}
			GetPlotData(dataID)->SetInfo(info);
			GetPlotData(dataID)->SetDataLevel((int)i);
			SetMarkerType(dataID, kXYMarkerNone);
			SetAutoColor(dataID,true);
			SetDataLineSize(dataID, 1);
			
			ostr.str(_TEXT(""));
			ostr.fill('0');
			ostr.width(3);
			ostr<<GetPlotDataCount();
			info = _TEXT("Contour line ") + ostr.str();
			SetDataTitle(dataID, info);
			SetPlotType(dataID,kXYPlotConnect);
			GetPlotData(dataID)->SetInfoShow(m_bDataInfoShow);
			GetPlotData(dataID)->SetTitleShow(false);
		}
		if(m_fcnUserFinalAction)m_fcnUserFinalAction(m_pParaUserFinalAction);
	}

	if(m_fcnPostFinalAction)m_fcnPostFinalAction(m_pParaPostFinalAction);

	if(m_bColorContour)
	{
		SetAutoDataColorGeneral(true);
		SetModeOfSetColors(kSetColorFromTwoColor);
		SetLineColor1(m_crColor1);
		SetLineColor2(m_crColor2);
	}
	else
	{
		SetAutoDataColorGeneral(false);
	}

	double limits[4];
	GetLimits(limits);
	if(m_bSameRange)
	{
		
		SetXRange(limits[0],limits[1]);
		SetYRange(limits[2],limits[3]);
	}
	
	m_bNewDataComming = false;

	m_bIsCreating = false;
	//LeaveCriticalSection(&m_csContour);
	CGlobal::MyUnlock();
	m_bContourChanged = false;

	return true;
}

bool CContourLinePlotImpl::CreateContour(int nPlanes)
{
	return CreateContour(nPlanes,false);
}

bool CContourLinePlotImpl::CreateContour(int nPlanes,bool bExponential)
{
	SetPlanes(nPlanes,bExponential);
	return CreateContour();
}

//[FIX H8b] per-job parameter so a superseded (stale) async job can abort before doing any work
typedef struct tagContourAsyncParam
{
	CContourLinePlotImpl *pThis;
	LONG nEpoch;
} ContourAsyncParam;

DWORD WINAPI CreateContourThreadProc(LPVOID lpParameter)
{
	ContourAsyncParam *pParam = (ContourAsyncParam *)lpParameter;
	CContourLinePlotImpl *pThis = pParam->pThis;
	LONG nEpoch = pParam->nEpoch;
	delete pParam;

	bool bOK = false;
	if(nEpoch == pThis->m_nAsyncEpoch) //[FIX H8b] superseded job: exit without duplicating the computation
	{
		bOK = pThis->CreateContour();
	}
	if(bOK && nEpoch == pThis->m_nAsyncEpoch)
	{
		InvalidateRect(pThis->m_hWndContour, NULL, FALSE);
	}

	return 1;
}

bool	CContourLinePlotImpl::CreateContourAsync()
{
	if(!m_hWndContour)return CreateContour();
	
	if(m_hThreadContour)
	{
		//[FIX H8] reap if finished; otherwise retire the handle (joined in destructor) - never close a live thread
		if(WaitForSingleObject(m_hThreadContour, 0) == WAIT_OBJECT_0)
		{
			CloseHandle(m_hThreadContour);
		}
		else
		{
			m_vRetiredThread.push_back(m_hThreadContour);
		}
		m_hThreadContour = 0;
	}
	//[FIX H8b] opportunistically harvest retired handles so they cannot accumulate
	{
		std::vector<HANDLE> vAlive;
		for(size_t i=0; i<m_vRetiredThread.size(); ++i)
		{
			if(WaitForSingleObject(m_vRetiredThread[i], 0) == WAIT_OBJECT_0)
				CloseHandle(m_vRetiredThread[i]);
			else
				vAlive.push_back(m_vRetiredThread[i]);
		}
		m_vRetiredThread.swap(vAlive);
	}
	//[FIX H8b] bump the generation so any superseded job aborts in its thread proc
	m_nAsyncEpoch++;
	ContourAsyncParam *pParam = new ContourAsyncParam;
	pParam->pThis = this;
	pParam->nEpoch = m_nAsyncEpoch;
	HANDLE hThread = CreateThread(NULL,0,CreateContourThreadProc,(LPVOID)pParam,0,NULL);
	if(!hThread)delete pParam; //[FIX H8b] no leak if thread creation failed
	m_hThreadContour = hThread;
	
	return false;
}
/*
void CContourLinePlotImpl::AddPlane(double height)
{
	CListContour::AddPlane(height);
}
*/
bool	CContourLinePlotImpl::IsContourCreated()
{
	return GetLineCounts()>0;
}

void	CContourLinePlotImpl::AddContourPointsDisplayOptimal()
{
	CContourPoints::SetThis();
	vector<CtrlPoint> *pvPoints = GetCtrlPoints(this);
	if(!pvPoints)return;

	if(GetFieldFcn()==GetContourHeight && m_bShowContourPoints && GetDataIDByTitle(m_strTitleOfContourPoints)<0)
	{
		vector<double> vX, vY;
		for(size_t i=0; i<pvPoints->size(); ++i)
		{
			vX.push_back((*pvPoints)[i].c[0]);
			vY.push_back((*pvPoints)[i].c[1]);
		}
		int dataID = AddCurve(vX, vY);
		SetPlotType(dataID, kXYPlotScatter);
		SetMarkerShow(dataID, true);
		SetMarkerFrequency(dataID, 1);
		SetDataTitle(dataID,m_strTitleOfContourPoints);
	}
}

bool	CContourLinePlotImpl::InitContourLines( HDC hDC, RECT destRect )
{
	if( GetNContour()!=GetNPlanes() || !m_bPlanesReady)
	{
		SetPlanes(GetNContour());
	}
	if(!IsContourCreated() || m_bContourChanged)
	{
		m_hWndContour = WindowFromDC(hDC);
		if(!m_hWndContour)m_hWndContour = m_hWnd;
		if(m_bInitContourAsync)
		{
			if(!CreateContourAsync())return false;
		}
		else
		{
			if(!CreateContour())return false;
		}
		m_bContourChanged = false;
	}
	//[FIX M11] run for both sync and async paths (async early-return used to skip them forever)
	AddContourPointsDisplayOptimal();
	SetExactRange(true);
	m_bContourChanged = false;//
	return true;
}

//////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////
//

CContourLinePlotImplI::CContourLinePlotImplI()
{

}

CContourLinePlotImplI::~CContourLinePlotImplI()
{

}

void	CContourLinePlotImplI::CopySettings(const CContourLinePlotImplI *src)
{
	CContourLinePlotImpl::CopySettings(src);
	CContourLineHandler<CContourLinePlotImplI>::CopySettings(src);
}

void	CContourLinePlotImplI::CopyAll(const CContourLinePlotImplI *src)
{
	CContourLinePlotImpl::CopyAll(src);
	CContourLineHandler<CContourLinePlotImplI>::CopyAll(src);
}

void	CContourLinePlotImplI::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForContourLinePlotImplI);

	CContourLinePlotImpl::Serialize(ar);
	CContourLineHandler<CContourLinePlotImplI>::Serialize(ar);


}
