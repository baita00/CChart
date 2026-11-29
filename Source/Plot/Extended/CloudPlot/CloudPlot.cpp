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

#include "CloudPlot.h"
#include "../../Basic/Renderring/RenderActions.h"	/* [DX-P6C-include] */
using NsCChart::BitBltGuarded;	/* [DX-P6C-include] */
using NsCChart::StretchBltGuarded;	/* [DX-P6C-include] */
using NsCChart::AlphaBlendGuarded;	/* [DX-P6C-include] */
using NsCChart::PlgBltGuarded;	/* [DX-P6C-include] */
#include <math.h>
#include <algorithm>
#include "../../Basic/PlotUtility.h"
#include "../../Basic/Global.h"
#include "../ContourLinePlot/ListContour.h"

#if defined(_MSC_VER) && (_MSC_VER>=1400)
#	include <omp.h>
#endif

using namespace NsCChart;

// #ifdef _OPENMP
// 	#undef _OPENMP
// #endif

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
namespace NsCChart{
	extern double TestFunction(double x, double y);
/*
#ifndef _WIN64
	extern double FieldFcnStdCall(double, double, void *);
	extern double FieldFcnStdCallSimple(double, double, void *);
#endif
	extern double FieldFcnSimple(double, double, void *);*/
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Implementation


CCloudPlot::CCloudPlot() : m_hMemImageDC(0), m_hOldBmp(0)
{
	//SetFieldFcn(TestFunction);
	//SetFieldFcn(0);

	SetDefaults();
}

CCloudPlot::~CCloudPlot()
{
	//if(m_pLegend) delete m_pLegend;
	ReleaseMemDC();
}

void	CCloudPlot::SetDefaults()
{
	m_nMemImgWidth = 1024;//GetSystemMetrics(SM_CXSCREEN)/2;
	m_nMemImgHeight = 768;//GetSystemMetrics(SM_CYSCREEN)/2;
	m_bAutoContourSize = true;

	m_bContourChanged = true;

	m_hMemImageDC = 0;
	m_hOldBmp = 0;

	GetMapRange()[0] =  0.0;
	GetMapRange()[1] =  1.0;

	m_bRightAxisAsLegend = true;
	m_bTopAxisAsLegend = false;
	m_bLeftAxisAsLegend = false;
	m_bBottomAxisAsLegend = false;

	SetContourXRange(-5, 5);
	SetContourYRange(-5, 5);
	m_bContourXRangeSet = false;
	m_bContourYRangeSet = false;
}

void	CCloudPlot::CopySettings(const CCloudPlot *src)
{
	CContourBasicPlot::CopySettings(src);

	if(m_hMemImageDC)
	{
		ReleaseMemDC(); //[FIX H9] deletes the selected bitmap correctly (old code leaked the 1024x768 bitmap)
		m_hOldBmp = 0;
		m_bContourChanged = true; //[FIX M14] memory image discarded: force rebuild (clone used to stay blank)
	}
/*	if(m_hMemImageDC)DeleteDC(m_hMemImageDC);
	m_hMemImageDC = CreateCompatibleDC(src->m_hMemImageDC);
	SetStretchBltMode(m_hMemImageDC, HALFTONE);
	SetBrushOrgEx(m_hMemImageDC, 0, 0, NULL);
	StretchBlt(m_hMemImageDC, 0, 0, m_nMemImgWidth, m_nMemImgHeight, m_hMemImageDC, 0, 0, m_nMemImgWidth, m_nMemImgHeight, SRCCOPY);

	m_hOldBmp = CopyHBitmap(src->m_hOldBmp);*/
	
	DECLARE_MEMBER_SET(MemImgWidth, n);
	DECLARE_MEMBER_SET(MemImgHeight, n);
	
	DECLARE_MEMBER_SET(AutoContourSize, b);
	
	DECLARE_MEMBER_SET(RightAxisAsLegend, b);
	DECLARE_MEMBER_SET(TopAxisAsLegend, b);
	DECLARE_MEMBER_SET(LeftAxisAsLegend, b);
	DECLARE_MEMBER_SET(BottomAxisAsLegend, b);
}

void	CCloudPlot::CopyAll(const CCloudPlot *src)
{
	CopySettings(src);
}

void	CCloudPlot::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForCloudPlot);

	CContourBasicPlot::Serialize(ar);

	DECLARE_SERIAL_MEMBER(MemImgWidth, n);
	DECLARE_SERIAL_MEMBER(MemImgHeight, n);
	
	DECLARE_SERIAL_MEMBER(AutoContourSize, b);
	
	DECLARE_SERIAL_MEMBER(RightAxisAsLegend, b);
	DECLARE_SERIAL_MEMBER(TopAxisAsLegend, b);
	DECLARE_SERIAL_MEMBER(LeftAxisAsLegend, b);
	DECLARE_SERIAL_MEMBER(BottomAxisAsLegend, b);
}

void	CCloudPlot::CreateMemDC(HWND hWnd)
{
	CGlobal::MyLock();

	HDC hDC=GetDC(hWnd);
	HBITMAP hMemBmp;
	int	maxX=m_nMemImgWidth;//GetSystemMetrics(SM_CXSCREEN);
	int	maxY=m_nMemImgHeight;//GetSystemMetrics(SM_CYSCREEN);
	
	hMemBmp=CreateCompatibleBitmap(hDC,maxX,maxY);
	if(m_hMemImageDC)ReleaseMemDC();
	m_hMemImageDC=CreateCompatibleDC(hDC);
	ReleaseDC(hWnd,hDC);
	if(!m_hMemImageDC || !hMemBmp)	/* [FIX G-28] */
	{
		if(hMemBmp)DeleteObject(hMemBmp);
		CGlobal::MyUnlock();
		return;
	}
	m_hOldBmp = (HBITMAP)SelectObject(m_hMemImageDC,hMemBmp); 
	RECT rect; 
	SetRect(&rect,0,0,maxX,maxY);
	HBRUSH hBrush, hOldBrush;
	hBrush = CreateSolidBrush(RGB(255,255,255)); 
	hOldBrush = (HBRUSH)SelectObject(m_hMemImageDC,hBrush); 
	FillRect(m_hMemImageDC,&rect,hBrush);
	SelectObject(m_hMemImageDC, hOldBrush);
	DeleteObject(hBrush);

	CGlobal::MyUnlock();
}

void	CCloudPlot::ReleaseMemDC()
{
	CGlobal::MyLock();
	if(m_hMemImageDC)
	{
		HBITMAP hBmp = (HBITMAP)SelectObject(m_hMemImageDC, m_hOldBmp);
		if(hBmp)DeleteObject(hBmp);

		DeleteDC(m_hMemImageDC);
		m_hMemImageDC = 0;
	}
	CGlobal::MyUnlock();
}

bool	CCloudPlot::CreateImage()
{

	if(m_bIsCreating)
	{
		return false;
	}
	if(!GetFieldFcn())
	{
		return false;
	}
	if(!m_hMemImageDC)return false; //[FIX M15] BitBlt target missing: report not-ready instead of drawing blank

	InitThis();

// 	if(m_bAutoContourSize && GetFieldFcn() == GetContourHeight)
// 	{
// 		m_nMemImgWidth = GetSystemMetrics(SM_CXSCREEN)/8;
// 		m_nMemImgHeight = GetSystemMetrics(SM_CYSCREEN)/8;
// 	}

	double *pData = NULL;
	pData = new double[(size_t)m_nMemImgWidth*m_nMemImgHeight];	/* [FIX G-27] */
	if(!pData)
	{
		return false;
	}

	bool	*pFlag = NULL;
//	int i, j;
	if(m_bEnableHole)
	{
		pFlag = new bool[(size_t)m_nMemImgWidth*m_nMemImgHeight];	/* [FIX G-27] */
		if(!pFlag)
		{
			delete []pData;
			return false;
		}
		memset(pFlag, 0, m_nMemImgWidth*m_nMemImgHeight*sizeof(bool));
	}

	CGlobal::MyLock();

	m_bIsCreating = true;

	if(m_fcnPreInitAction)m_fcnPreInitAction(m_pParaPreInitAction);

	double dx,dy,x0,y0;
	double xRange[2], yRange[2];
	GetContourRange(xRange, yRange);
	x0 = xRange[0];
	y0 = yRange[0];
	dx = (xRange[1] - xRange[0])/m_nMemImgWidth;
	dy = (yRange[1] - yRange[0])/m_nMemImgHeight;


	// Firstly, calculate the value on the array
	// 极值搜寻开始,openmp优化
	double maxval,minval;
	maxval = -fMaxVal;
	minval = fMaxVal;
	double x, y;

	//[FIX H8d] batch NNI fill of the whole pixel grid via nnai (pixel centers = ox/oy = 0.5);
	//falls back to the per-pixel field calls below when not applicable
	bool bBatchFilled = false;
	if(GetFieldFcn() == GetContourHeight && m_nInterpolateMethod == kInterpNNI && !IsGrided())
	{
		//[FIX H12] version-based data sync before the batch fill: the per-pixel
		//GetContourHeight calls that used to sync the interpolaters are skipped
		//entirely when batching succeeds
		SyncCtrlPointsIfNeeded();
		bBatchFilled = m_cNNI.InterpolateGrid(x0, y0, dx, dy, m_nMemImgWidth, m_nMemImgHeight, pData, 0.5, 0.5);
	}

#if defined(_MSC_VER) && (_MSC_VER>=1400) && defined(_OPENMP)
 	int ncore = omp_get_num_procs(), nid;
	if(GetFieldFcn() == GetContourHeight)ncore = 1;//引用的库不支持openmp
 	double *mxv = new double[ncore];
 	double *mnv = new double[ncore]; 
 	for(int i=0; i<ncore; ++i)
 	{
 		mxv[i] = -fMaxVal;
 		mnv[i] = fMaxVal;
 	}
 	omp_set_num_threads(ncore);
#endif

#if defined(_MSC_VER) && (_MSC_VER>=1400) && defined(_OPENMP)
#	pragma omp parallel for private(x, y) if(!m_bEnableHole)
#endif
	for(int i=0; i<m_nMemImgHeight; ++i)
	{
		for(int j=0; j<m_nMemImgWidth; ++j)
		{
			x = x0 + (j+0.5)*dx;
			y = y0 + (i+0.5)*dy;

			if(!bBatchFilled)pData[j + i*m_nMemImgWidth] = GetFieldFcn()(x, y, m_pFieldPara); //[FIX H8d] already filled in batch
			if(m_bEnableHole && m_bHoleFlag)
			{
				pFlag[j + i*m_nMemImgWidth] = true;
				m_bHoleFlag = false;
			}
#if defined(_MSC_VER) && (_MSC_VER>=1400) && defined(_OPENMP)
 			nid = omp_get_thread_num();
 			if(pData[j + i*m_nMemImgWidth ] > mxv[nid])mxv[nid] = pData[j + i*m_nMemImgWidth ];
 			if(pData[j + i*m_nMemImgWidth ] < mnv[nid])mnv[nid] = pData[j + i*m_nMemImgWidth ];
#else
			if(pData[j + i*m_nMemImgWidth ] > maxval)maxval = pData[j + i*m_nMemImgWidth ];
			if(pData[j + i*m_nMemImgWidth ] < minval)minval = pData[j + i*m_nMemImgWidth ];
#endif

			if(m_fcnUserInitAction)m_fcnUserInitAction(m_pParaUserInitAction);
		}
	}
#if defined(_MSC_VER) && (_MSC_VER>=1400) && defined(_OPENMP)
 	for(int i=0; i<ncore; ++i)
 	{
 		if(mxv[i]>maxval)maxval=mxv[i];
 		if(mnv[i]<minval)minval=mnv[i];
 	}
 	delete []mxv;
 	delete []mnv;
#endif
	//极值搜寻完毕

	bool bExp = false;
	if(!m_bMapRangeSet && m_bAutoMapRange)OptimalMapRange(minval, maxval, GetMapRange(), bExp);
	m_bMapRangeSet = true;
	m_bMapRangeLog10 = bExp; //[FIX M17] remember the stored domain for legend labels
	if(bExp)
	{
#if defined(_MSC_VER) && (_MSC_VER>=1400) && defined(_OPENMP)
#	pragma omp parallel for
#endif
		for(int i=0; i<m_nMemImgWidth*m_nMemImgHeight; ++i)
		{
			pData[i] = log10(pData[i]);
		}
	}
	
	// now set the color at every point
	if(m_bMultiColor)
	{
		//[FIX H15] filter a local copy instead of erasing for good; keep anchors on the
		//[FIX H15] range boundary (closed interval) so widening the range restores them
		vector<MultiColorPoint> vMcp;
		vMcp.reserve(m_vMultiColorPoint.size());
		for(size_t k=0; k<m_vMultiColorPoint.size(); ++k)
		{
			double vMc = m_vMultiColorPoint[k].val;
			if(bExp && vMc>0.0)vMc = log10(vMc); //[FIX M16] stored range is log10 domain when bExp
			if(vMc>=GetMapRange()[0] && vMc<=GetMapRange()[1])vMcp.push_back(m_vMultiColorPoint[k]);
		}
		m_vMultiColorPoint.swap(vMcp);
		sort(m_vMultiColorPoint.begin(), m_vMultiColorPoint.end(), multiColorLess);
	}

	// 建立图像
	BYTE* g_pBits;
	HDC g_hMemDC;
	HBITMAP g_hBmp, g_hOldBmp;

	g_hMemDC = ::CreateCompatibleDC(m_hMemImageDC);

	BYTE bmibuf[sizeof(BITMAPINFO) + 256 * sizeof(RGBQUAD)];
	memset(bmibuf, 0, sizeof(bmibuf));
	BITMAPINFO* pbmi = (BITMAPINFO*)bmibuf;
	pbmi->bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
	pbmi->bmiHeader.biWidth = m_nMemImgWidth;
	pbmi->bmiHeader.biHeight = m_nMemImgHeight;
	pbmi->bmiHeader.biPlanes = 1;
	pbmi->bmiHeader.biBitCount = 24;
	pbmi->bmiHeader.biCompression = BI_RGB;

	g_hBmp = ::CreateDIBSection(g_hMemDC, pbmi, DIB_RGB_COLORS, (void **)&g_pBits, 0, 0);
	if(!g_hBmp || !g_pBits)	/* [FIX G-21] */
	{
		if(g_hMemDC)DeleteDC(g_hMemDC);
		delete []pData;
		if(m_bEnableHole)delete []pFlag;
		m_bIsCreating = false;
		CGlobal::MyUnlock();
		return false;
	}

	g_hOldBmp = (HBITMAP)::SelectObject(g_hMemDC, g_hBmp);
//	BitBlt(g_hMemDC,0,0,m_nMemImgWidth,m_nMemImgHeight,m_hMemImageDC,0,0,SRCCOPY);

	// 设置各点的颜色
	if(GetMapRange()[1] == GetMapRange()[0])
	{
		COLORREF cr = Ipl_Color(0.5, 0, 1, m_crColor1, m_crColor2);
		for(int i=0; i<m_nMemImgHeight; ++i)
		{
#if defined(_MSC_VER) && (_MSC_VER>=1400) && defined(_OPENMP)
#	pragma omp parallel for
#endif
			for(int j=0; j<m_nMemImgWidth; ++j)
			{
				COLORREF crReal = (m_bEnableHole && pFlag[j + i*m_nMemImgWidth])?m_crHoleColor:cr;
				//SetPixel(m_hMemImageDC, j, m_nMemImgHeight-1-i, crReal);
				g_pBits[(m_nMemImgHeight-1-i) * m_nMemImgWidth * 3  + j * 3 + 2] = GetRValue(crReal);
				g_pBits[(m_nMemImgHeight-1-i) * m_nMemImgWidth * 3  + j * 3 + 1] = GetGValue(crReal);
				g_pBits[(m_nMemImgHeight-1-i) * m_nMemImgWidth * 3  + j * 3]     = GetBValue(crReal);
			}
		}
	}
	else
	{
		for(int i=0; i<m_nMemImgHeight; ++i)
		{
#if defined(_MSC_VER) && (_MSC_VER>=1400) && defined(_OPENMP)
#	pragma omp parallel for
#endif
			for(int j=0; j<m_nMemImgWidth; ++j)
			{
				COLORREF cr;
				double val = pData[j + i*m_nMemImgWidth ];
				if(val<GetMapRange()[0])cr = m_crLowerColor;
				else if(val>GetMapRange()[1])cr = m_crUpperColor;
				else cr = (m_bEnableHole && pFlag[j + i*m_nMemImgWidth])?m_crHoleColor:GetMapColor(val);
				//SetPixel(m_hMemImageDC, j, m_nMemImgHeight-1-i, cr);
 				g_pBits[(m_nMemImgHeight-1-i) * m_nMemImgWidth * 3  + j * 3 + 2] = GetRValue(cr);
 				g_pBits[(m_nMemImgHeight-1-i) * m_nMemImgWidth * 3  + j * 3 + 1] = GetGValue(cr);
 				g_pBits[(m_nMemImgHeight-1-i) * m_nMemImgWidth * 3  + j * 3]     = GetBValue(cr);
			}
		}
	}

	if(!BitBltGuarded(m_hMemImageDC, 0, 0, m_nMemImgWidth, m_nMemImgHeight, g_hMemDC, 0, 0, SRCCOPY)) BitBlt(m_hMemImageDC, 0, 0, m_nMemImgWidth, m_nMemImgHeight, g_hMemDC, 0, 0, SRCCOPY) /* [DX-P6C-blt] */;
	SelectObject(g_hMemDC, g_hOldBmp);
	DeleteObject(g_hBmp);
	DeleteDC(g_hMemDC);

/*
	// 设置各点的颜色
	if(GetMapRange()[1] == GetMapRange()[0])
	{
		COLORREF cr = Ipl_Color(0.5, 0, 1, m_crColor1, m_crColor2);
		for(int i=0; i<m_nMemImgHeight; ++i)
		{
// #if defined(_MSC_VER) && (_MSC_VER>=1400) && defined(_OPENMP)
// #	pragma omp parallel for
// #endif
			for(int j=0; j<m_nMemImgWidth; ++j)
			{
				COLORREF crReal = (m_bEnableHole && pFlag[j + i*m_nMemImgWidth])?m_crHoleColor:cr;
				SetPixel(m_hMemImageDC, j, m_nMemImgHeight-1-i, crReal);
			}
		}
	}
	else
	{
		for(int i=0; i<m_nMemImgHeight; ++i)
		{
// #if defined(_MSC_VER) && (_MSC_VER>=1400) && defined(_OPENMP)
// #	pragma omp parallel for
// #endif
			for(int j=0; j<m_nMemImgWidth; ++j)
			{
				COLORREF cr;
				double val = pData[j + i*m_nMemImgWidth ];
				if(val<GetMapRange()[0])cr = m_crLowerColor;
				else if(val>GetMapRange()[1])cr = m_crUpperColor;
				else cr = (m_bEnableHole && pFlag[j + i*m_nMemImgWidth])?m_crHoleColor:GetMapColor(val);
				SetPixel(m_hMemImageDC, j, m_nMemImgHeight-1-i, cr);
			}
		}
	}
*/
	m_bIsCreating = false;
	//LeaveCriticalSection(&m_csContour);

	delete []pData;
	if(m_bEnableHole)delete []pFlag;

	
	m_bContourChanged = false;
	
	CGlobal::MyUnlock();
	return true;
}

bool	CCloudPlot::UpdateImage(RECT plotRect)
{
	int w = abs(Width(plotRect));
	int h = abs(Height(plotRect));

	if(w == 0 || h == 0)return false;
	if(w<64 && h<64)return false;
	if(w/(double)m_nMemImgWidth<1.28 && m_nMemImgWidth/(double)w<1.28 && h/(double)m_nMemImgHeight<1.28 && m_nMemImgHeight/(double)h<1.28)return false;

	m_nMemImgWidth = 8*((w-1)/8+1);
	m_nMemImgHeight = 8*((h-1)/8+1);

	return CreateImage();
}

//[FIX H8b] per-job parameter so a superseded (stale) async job can abort before doing any work
typedef struct tagCloudAsyncParam
{
	CCloudPlot *pThis;
	LONG nEpoch;
} CloudAsyncParam;

DWORD WINAPI CreateImageThreadProc(LPVOID lpParameter)
{
	CloudAsyncParam *pParam = (CloudAsyncParam *)lpParameter;
	CCloudPlot *pThis = pParam->pThis;
	LONG nEpoch = pParam->nEpoch;
	delete pParam;

	bool bOK = false;
	if(nEpoch == pThis->m_nAsyncEpoch) //[FIX H8b] superseded job: exit without duplicating the computation
	{
		bOK = pThis->CreateImage();
	}
	if(bOK && nEpoch == pThis->m_nAsyncEpoch)
	{
		InvalidateRect(pThis->m_hWndContour, NULL, FALSE);
	}

	return 1;
}

bool	CCloudPlot::CreateImageAsync()
{
	if(!m_hWndContour)return CreateImage();
	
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
	CloudAsyncParam *pParam = new CloudAsyncParam;
	pParam->pThis = this;
	pParam->nEpoch = m_nAsyncEpoch;
	HANDLE hThread = CreateThread(NULL,0,CreateImageThreadProc,(LPVOID)pParam,0,NULL);
	if(!hThread)delete pParam; //[FIX H8b] no leak if thread creation failed
	m_hThreadContour = hThread;
	
	return false;
}


void	CCloudPlot::DrawCloud(HDC hDC, RECT plotRect, bool bXOpposite, bool bYOpposite)
{
	//RECT plotRect = GetLastPlotRect();
	
	int l, t, w, h;
	if(!bXOpposite)
	{
		l = plotRect.left;
		w = abs(Width(plotRect));
	}
	else
	{
		l = plotRect.right;
		w = -abs(Width(plotRect));
	}
	if(!bYOpposite)
	{
		t = plotRect.top;
		h = abs(Height(plotRect));
	}
	else
	{
		t = plotRect.bottom;
		h = -abs(Height(plotRect));
	}
	SetStretchBltMode(hDC, HALFTONE);
	SetBrushOrgEx(hDC, 0, 0, NULL);
	HBITMAP hCloudBmp = (HBITMAP)GetCurrentObject(m_hMemImageDC, OBJ_BITMAP);	/* [DX-P5B-call] */
	if(!StretchBitmapHalftone(hDC, l, t, w, h, hCloudBmp, m_nMemImgWidth, m_nMemImgHeight))
		if(!StretchBltGuarded(hDC, l, t, w, h, m_hMemImageDC, 0, 0, m_nMemImgWidth, m_nMemImgHeight, SRCCOPY)) StretchBlt(hDC, l, t, w, h, m_hMemImageDC, 0, 0, m_nMemImgWidth, m_nMemImgHeight, SRCCOPY) /* [DX-P6C-blt] */;
}