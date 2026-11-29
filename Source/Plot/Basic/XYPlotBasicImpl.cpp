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
#pragma warning(disable:4786)
#include "MyGdiPlus.h"
#include "Renderring/RenderActions.h"	/* [DX-P6C-include] */
using NsCChart::BitBltGuarded;	/* [DX-P6C-include] */
using NsCChart::StretchBltGuarded;	/* [DX-P6C-include] */
using NsCChart::AlphaBlendGuarded;	/* [DX-P6C-include] */
using NsCChart::PlgBltGuarded;	/* [DX-P6C-include] */
#include "XYPlotBasicImpl.h" 
#include "MyMemDC.h"
#include "PlotUtility.h"
#include "Handlers/Dialogs//ColorControl.h"

#include "More/RangeManageHandler.h"
#include "../Accessary/grid_lib/grid_lib.h"
using namespace NsMyGrid;

#pragma warning(disable:4786)

#include <iomanip>

using namespace NsCChart;

namespace NsCChart{

	void	MyDefScreen( void *plot, HDC hDC, const RECT &plotRect, void *pPara )
	{
		if(!plot)return;
		CPlotImpl *myPlot = (CPlotImpl *)plot;

		if(myPlot->GetDefScreenImage())
		{
			HDC	hdc = CreateCompatibleDC(hDC);
			HBITMAP hOldBm = (HBITMAP)SelectObject(hdc, myPlot->GetDefScreenImage());
			BITMAP bm;
			GetObject(myPlot->GetDefScreenImage(), sizeof(BITMAP), &bm);
			SetStretchBltMode(hDC, HALFTONE);
			SetBrushOrgEx(hDC, 0, 0, NULL);
			if(!StretchBltGuarded(hDC, plotRect.left, plotRect.top, Width(plotRect), Height(plotRect),
				hdc, 0, 0, bm.bmWidth, bm.bmHeight, SRCCOPY)) StretchBlt(hDC, plotRect.left, plotRect.top, Width(plotRect), Height(plotRect),
				hdc, 0, 0, bm.bmWidth, bm.bmHeight, SRCCOPY) /* [DX-P6C-blt] */;
			SelectObject(hdc, hOldBm);
			DeleteDC(hdc);
		}

		if(myPlot->GetDefScreenImage()==NULL)FillRct(hDC, plotRect, myPlot->GetBkgndColor());
		if(myPlot->GetDefScreenImage()==NULL || myPlot->IsDefImageWithText())
		{
			tstring title = myPlot->GetDefaultMain();
			tstring	subti = myPlot->GetDefaultSub();
			
			LOGFONT	lfTF = myPlot->GetTitleFont();
			LOGFONT lfSF = myPlot->GetSubTitleFont();
			lfSF.lfHeight = lfTF.lfHeight;
			COLORREF crTF = myPlot->GetTitleColor();
			COLORREF crSF = myPlot->GetSubTitleColor();//RGB(125, 225, 25);
			
			
			LOGFONT lfReal = lfTF;
			LOGFONT lfRealS = lfSF;
			lfReal.lfHeight*=3;
			lfRealS.lfItalic = 1;
			RECT rt1, rt2;
			rt1 = plotRect;
			rt1.top	= (long)(rt1.top*0.8 + rt1.bottom*0.2);
			
			double gapr = 0.4;
			
			SIZE sizeM;
			MyGetTextExtentPoint(hDC, &lfReal, title, DT_LEFT, &sizeM);
			while(rt1.top+sizeM.cy*(1.0+gapr) > plotRect.bottom*0.7+plotRect.top*0.3)
			{
				if(lfReal.lfHeight<=10)
				{
					if(gapr>0.2)
					{
						gapr-=0.1;
						continue;
					}
					break;
				}
				lfReal.lfHeight--;
				MyGetTextExtentPoint(hDC, &lfReal, title, DT_LEFT, &sizeM);
			}
			DrawTextInRect(hDC, rt1, title, &lfReal, TRANSPARENT, crTF, DT_CENTER | DT_BOTTOM, &lfReal);
			
			MyGetTextExtentPoint(hDC, &lfReal, title, DT_LEFT, &sizeM);
			rt2 = plotRect;
			rt2.top = rt1.top+sizeM.cy*(1.0+gapr);
			DrawTextInRect(hDC, rt2, subti, &lfRealS, TRANSPARENT, crSF);
		}
		

/*		else
		{
			FillRct(hDC, plotRect, myPlot->GetBkgndColor());

			tstring title = myPlot->GetDefaultMain();
			tstring	subti = myPlot->GetDefaultSub();
			
			LOGFONT	lfTF = myPlot->GetTitleFont();
			LOGFONT lfSF = myPlot->GetTitleFont();
			COLORREF crTF = myPlot->GetTitleColor();
			COLORREF crSF = RGB(25, 225, 125);
			
			
			LOGFONT lfReal = lfTF;
			LOGFONT lfRealS = lfSF;
			lfReal.lfHeight*=3;
			lfRealS.lfItalic = 1;
			RECT rt1, rt2;
			rt1 = plotRect;
			rt1.top	= (long)(rt1.top*0.8 + rt1.bottom*0.2);

			double gapr = 0.4;
			
			SIZE sizeM;
			MyGetTextExtentPoint(hDC, &lfReal, title, DT_LEFT, &sizeM);
			while(rt1.top+sizeM.cy*(1.0+gapr) > plotRect.bottom*0.7+plotRect.top*0.3)
			{
				if(lfReal.lfHeight<=10)
				{
					if(gapr>0.2)
					{
						gapr-=0.1;
						continue;
					}
					break;
				}
				lfReal.lfHeight--;
				MyGetTextExtentPoint(hDC, &lfReal, title, DT_LEFT, &sizeM);
			}
			DrawTextInRect(hDC, rt1, title, &lfReal, TRANSPARENT, crTF, DT_CENTER | DT_BOTTOM, &lfReal);

			MyGetTextExtentPoint(hDC, &lfReal, title, DT_LEFT, &sizeM);
			rt2 = plotRect;
			rt2.top = rt1.top+sizeM.cy*(1.0+gapr);
			DrawTextInRect(hDC, rt2, subti, &lfRealS, TRANSPARENT, crSF);
		}*/
	}

}
///////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////
//

CXYPlotBasicImpl::CXYPlotBasicImpl()
{
	RegisterColorControl();
	InitGrid(CGlobal::MyGetModuleHandle());

	m_fcnDefScreen = MyDefScreen;

	m_pAS = 0;

#ifdef _DEBUG
	_TRACE(_T("The CXYPlotBasicImpl object is initilized.\n"));
#endif
}

CXYPlotBasicImpl::~CXYPlotBasicImpl()
{
	if(m_pAS)
	{
		delete m_pAS;
		m_pAS = 0;
	}
	
#ifdef _DEBUG
	_TRACE(_T("The CXYPlotBasicImpl object is finalized.\n"));
#endif
}

void	CXYPlotBasicImpl::CopySettings(const CXYPlotBasicImpl *src)
{
	CXYPlot::CopySettings(src);
	CPlotImpl::CopySettings(src);
	CDataSetImpl<CXYPlotBasicImpl>::CopySettings(src);
	CDragStatus<CXYPlotBasicImpl>::CopySettings(src);
}

void	CXYPlotBasicImpl::CopyAll(const CXYPlotBasicImpl *src)
{
	CXYPlot::CopyAll(src);
	CPlotImpl::CopyAll(src);
	CDataSetImpl<CXYPlotBasicImpl>::CopyAll(src);
	CDragStatus<CXYPlotBasicImpl>::CopyAll(src);
}

void	CXYPlotBasicImpl::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForXYPlotBasicImpl);

	CXYPlot::Serialize(ar);
	CPlotImpl::Serialize(ar);
	CDataSetImpl<CXYPlotBasicImpl>::Serialize(ar);
}

void	CXYPlotBasicImpl::GetRangeZoomFactor(double &xFact, double &yFact)
{
	if(!m_pAS)
	{
		xFact = yFact = 1.0;
		return;
	}
	double xRange[2], yRange[2];
	GetXRange(xRange);
	GetYRange(yRange);
	if(m_pAS->fxHigh-m_pAS->fxLow==0.0)
	{
		xFact = 1.0;
	}
	else
	{
		xFact = MyRange(xRange)/(m_pAS->fxHigh-m_pAS->fxLow);
	}
	if(m_pAS->fyHigh-m_pAS->fyLow==0.0)
	{
		yFact = 1.0;
	}
	else
	{
		yFact = MyRange(yRange)/(m_pAS->fyHigh-m_pAS->fyLow);
	}
}

int		CXYPlotBasicImpl::GetDataIDByPoint( HDC hDC, POINT point )
{
	if( RegionIdentify(hDC,point) != kXYRegionData )return -1;
		
	return GetNearestPlotData(hDC,point);
}

int		CXYPlotBasicImpl::LightByPoint( HDC hDC, POINT point )
{
	int dataID = GetDataIDByPoint(hDC, point);
	if(dataID>=0)
	{
		SetLighted(dataID,true);
		return dataID;
	}
	else
	{
		UnlightAllPlotData();
		return -1;
	}
}

int		CXYPlotBasicImpl::SelectByPoint( HDC hDC, POINT point )
{
	int dataID = GetDataIDByPoint(hDC, point);
	if(dataID>=0)
	{
		bool bSel = IsSelected(dataID);
		SelectAllPlotData(false);
		SetSelected(dataID,!bSel);
		if(!bSel)return dataID;
		else return -1;
	}
	else
	{
		SelectAllPlotData(false);
		return -1;
	}
}

int		CXYPlotBasicImpl::GetNearestPlotData( HDC hDC, POINT point )
{
	if(m_vpPlotData.size()<=0)return -1;

	CPlotDataImpl<DataPoint2D>			*dataSet;

	int					i, j, lo, up;
	double				mydata[2], data[2], range[2];
	
	int					nIdx;
	double				dlM,dl0;
	
	LPToData( &point, mydata );

	GetYRange(range);
	dlM=(range[1]-range[0])/m_fHitPrecision;

	double xMin, xMax;
	double xm,x1;

	nIdx=-1;
	for(i=0;i<GetPlotDataCount();++i)
	{
		//dataSet = GetPlotData( GetDataID( i ) );
		dataSet = GetAbsPlotData( i );

		if( dataSet->GetDataCount()<=1 ) continue;

#if	defined(_MSC_VER) && (_MSC_VER>=1300)
		memcpy_s(data, 2*sizeof(double), mydata, 2*sizeof(double));
#else
		memcpy(data, mydata, 2*sizeof(double));
#endif
		for(int k=0; k<=1; ++k)
		{
			//if(GetPlotData(i)->GetEnableBaseline()[k])data[k]-=GetPlotData(i)->GetBaseline()[k];
			if(dataSet->GetEnableBaseline()[k])data[k]-=dataSet->GetBaseline()[k];
		}

		switch(m_vpPlotData[i]->m_nSLMode)
		{
		case kSLByFillArea:
			POINT *myPoints;
			int nPts4Fill;
			//myPoints = m_vpPlotData[i]->pPointsGdi;
			myPoints = m_vpPlotData[i]->m_lnSeg.m_pPoints;
			nPts4Fill = m_vpPlotData[i]->m_lnSeg.m_nPts4Fill;

			if(!myPoints)break;
			
			BeginPath(hDC);
			Polyline(hDC, myPoints, nPts4Fill);
			EndPath( hDC );

			{
				HRGN hRgn = PathToRegion(hDC);
				if(!hRgn)break;
				
				Region rgn(hRgn);
				
				if(PtInRegion(hRgn, point.x, point.y))
				{
					nIdx = i;
				}
				DeleteObject(hRgn);
			}

			if(nIdx>=0)
			{
				return GetDataID(nIdx);
			}

			break;
		default:
			lo=-1;
			up=-1;
			
			m_vpPlotData[i]->GetDataRange(  );
			
			if(IsXLogarithm())
			{
				xMin = log10(m_vpPlotData[i]->GetXDataRange()[0]);
				xMax = log10(m_vpPlotData[i]->GetXDataRange()[1]);
			}
			else
			{
				xMin = m_vpPlotData[i]->GetXDataRange()[0];
				xMax = m_vpPlotData[i]->GetXDataRange()[1];
			}
			
			if(data[0]<xMin || data[0]>xMax)
			{
				continue;
			}
			else
			{
				for(j=1;j<dataSet->GetDataCount();++j)
				{
					if(IsXLogarithm())
					{
						xm = log10(dataSet->GetData()[j-1].val[0]);
						x1 = log10(dataSet->GetData()[j].val[0]);
					}
					else
					{
						xm = dataSet->GetData()[j-1].val[0];
						x1 = dataSet->GetData()[j].val[0];
					}
					if( (data[0]-xm)*(x1-data[0])>=0.0 )
					{
						lo=j-1;
						up=j;
						ApproachNearestIdx(i,nIdx,data,lo,up,dlM,dl0);
						if(nIdx>=0)break;
					}
				}
			}
		}
		
	}

	if(nIdx==-1)
		return -1;
	else
		return GetDataID(nIdx);
}

int		CXYPlotBasicImpl::GetNeareastDataPoint( int dataID, HDC hDC, POINT point, double data[2])
{
	CPlotDataImpl<DataPoint2D> *pDataSet=GetPlotData(dataID);
	if(!pDataSet)return -1;
	if(pDataSet->GetDataCount()<=0)return -1;

	int idx = GetIndex(dataID);

	double xMin, xMax;
	if(IsXLogarithm())
	{
		xMin = log10(m_vpPlotData[idx]->GetXDataRange()[0]);
		xMax = log10(m_vpPlotData[idx]->GetXDataRange()[1]);
	}
	else
	{
		xMin = m_vpPlotData[idx]->GetXDataRange()[0];
		xMax = m_vpPlotData[idx]->GetXDataRange()[1];
	}
	double xm, x1;

	LPToData( &point, data );
	//transform for baseline
	for(int i=0; i<=1; ++i)
	{
		if(GetPlotData(dataID)->GetEnableBaseline()[i])data[i]-=GetPlotData(dataID)->GetBaseline()[i];
	}
	if(data[0]<xMin || data[0]>xMax)return -1;

	int lo = -1, up = -1;
	bool set = false;
	double x0=data[0],y0=data[1];
	double y1, dist = 1.0e90;
	double xlo, xup, ylo, yup;

	for(int i=1; i<pDataSet->GetDataCount(); ++i)
	{
		if(IsXLogarithm())
		{
			xm = log10(pDataSet->GetData()[i-1].val[0]);
			x1 = log10(pDataSet->GetData()[i].val[0]);
		}
		else
		{
			xm = pDataSet->GetData()[i-1].val[0];
			x1 = pDataSet->GetData()[i].val[0];
		}
		if( (data[0]-xm)*(x1-data[0])>=0.0 )
		{
			lo=i-1;
			up=i;
			set=true;
			
			if(IsXLogarithm())
			{
				xlo = log10(pDataSet->GetData()[lo].val[0]);
				xup = log10(pDataSet->GetData()[up].val[0]);
			}
			else
			{
				xlo = pDataSet->GetData()[lo].val[0];
				xup = pDataSet->GetData()[up].val[0];
			}
			
			if(IsYLogarithm())
			{
				ylo = log10(pDataSet->GetData()[lo].val[1]);
				yup = log10(pDataSet->GetData()[up].val[1]);
			}
			else
			{
				ylo = pDataSet->GetData()[lo].val[1];
				yup = pDataSet->GetData()[up].val[1];
			}

			if( xup - xlo != 0.0 )
				y1=ylo + ( yup - ylo )/(xup - xlo ) * (x0 - xlo);
			else
				y1=y0;
			
			if( fabs(y1-y0)<dist )
			{
				dist=fabs(y1-y0);
				data[1]=y1;
			}
		}
	}

	if(set)return lo;
	else return -1;
}

int		CXYPlotBasicImpl::GetNeareastDP(int dataID, HDC hDC, POINT point)
{
	if(dataID<0)return -1;
	int index = GetIndex(dataID);
	if(index<0)return -1;

	double range[2];
	GetXRange(range);
	double dlMx=(range[1]-range[0])/m_fHitPrecision;
	GetYRange(range);
	double dlMy=(range[1]-range[0])/m_fHitPrecision;

	int i;
	double data[2];
	LPToData(&point, data);
	//transform for baseline
	for(i=0; i<=1; ++i)
	{
		if(GetPlotData(dataID)->GetEnableBaseline()[i])data[i]-=GetPlotData(dataID)->GetBaseline()[i];
	}
	for(i=0; i<GetAbsPlotData(index)->GetDataCount(); ++i)
	{
		if(fabs(GetAbsData(index)[i].def.x-data[0])<dlMx && fabs(GetAbsData(index)[i].def.y-data[1])<dlMy)
		{
			return i;
		}
	}

	return -1;
}

void	CXYPlotBasicImpl::ApproachNearestIdx(int curIdx,int &nIdx,double *data,int lo,int up,double dlM,double &dl0)
{
	ApproachNearestIdxByY(curIdx, nIdx, data, lo, up, dlM, dl0);
}

void	CXYPlotBasicImpl::ApproachNearestIdxByY(int curIdx,int &nIdx,double *data,int lo,int up,double dlM,double &dl0)
{
	double dlt;
	double x0,y0;
	double xlo,xup,ylo,yup;

	x0 = data[0];
	if(IsXLogarithm())
	{
		xlo = log10(GetAbsData( curIdx )[lo].val[0]);
		xup = log10(GetAbsData( curIdx )[up].val[0]);
	}
	else
	{
		xlo = GetAbsData( curIdx )[lo].val[0];
		xup = GetAbsData( curIdx )[up].val[0];
	}
	
	if(IsYLogarithm())
	{
		ylo = log10(GetAbsData( curIdx )[lo].val[1]);
		yup = log10(GetAbsData( curIdx )[up].val[1]);
	}
	else
	{
		ylo = GetAbsData( curIdx )[lo].val[1];
		yup = GetAbsData( curIdx )[up].val[1];
	}
	
	if( xup - xlo != 0.0 )
	{
		int plottype = m_vpPlotData[curIdx]->GetPlotType();
		switch(plottype)
		{
		case kXYPlotConnect:
			y0 = ylo + ( yup - ylo )/(xup - xlo ) * (x0 - xlo);
			break;
		case kXYPlotStepHV:
			y0 = ylo;
			break;
		case kXYPlotStepVH:
			y0 = yup;
			break;
		case kXYPlotStepHVH:
			if(data[0] < (xlo + xup)/2)
				y0 = ylo;
			else
				y0 = yup;
			break;
		case kXYPlotStepVHV:
			y0 = (ylo + yup)/2;
			break;
		default:
			y0 = ylo + ( yup - ylo )/(xup - xlo ) * (x0 - xlo);
		}
		// determine y hit
		dlt = fabs(y0-data[1]);
		if(dlt<dlM)
		{
			goto HitTheCurve;
		}
		// determine x hit
		switch(plottype)
		{
		case kXYPlotStepHV:
			dlt = fabs(xup - data[0]);
			if(dlt<dlM && (yup-data[1])*(data[1]-ylo)>=0.0)
				goto HitTheCurve;
			break;
		case kXYPlotStepVH:
			dlt = fabs(xlo - data[0]);
			if(dlt<dlM && (yup-data[1])*(data[1]-ylo)>=0.0)
				goto HitTheCurve;
			break;
		case kXYPlotStepHVH:
			dlt = fabs( (xlo + xup)/2 - data[0]);
			if(dlt<dlM && (yup-data[1])*(data[1]-ylo)>=0.0)
				goto HitTheCurve;
			break;
		case kXYPlotStepVHV:
			if( data[0] < (xlo+xup)/2 )
			{
			dlt = fabs(xlo - data[0]);
			if(dlt<dlM && ((ylo+yup)/2-data[1])*(data[1]-ylo)>=0.0)   // [FIX L1] 修正括号：整体 >=0
				goto HitTheCurve;
			}
			else
			{
			dlt = fabs(xup - data[0]);
			if(dlt<dlM && (data[1]-(ylo+yup)/2)*(yup-data[1])>=0.0)   // [FIX L1] 修正括号：整体 >=0
				goto HitTheCurve;
			}
			break;
		default:
			break;
		}
		
	}
	else
	{
		dlt = fabs(data[0]-xlo);
		if(dlt<dlM && (yup-data[1])*(data[1]-ylo)>=0.0)
		{
			goto HitTheCurve;
		}
	}
	return;

HitTheCurve:
	if(nIdx==-1)
	{
		nIdx=curIdx;
		dl0=dlt;
	}
	else
	{
		if(dlt<dl0)
		{
			nIdx=curIdx;
			dl0=dlt;
		}
	}
}

bool		CXYPlotBasicImpl::CheckLogSafety()
{
	bool bXLog = IsXLogarithm();
	bool bYLog = IsYLogarithm();
	
	if(!bXLog && !bYLog)
		return true;
	else if( (bXLog && !CheckLogSafety(true)) || (bYLog && !CheckLogSafety(false)) )
		return false;
	else
		return true;
}

bool		CXYPlotBasicImpl::CheckLogSafety(bool bX)
{
	int i;
	for(i=0; i<GetPlotDataCount(); ++i)
	{
		if( (bX?GetAbsPlotData(i)->GetXDataRange()[0]:GetAbsPlotData(i)->GetYDataRange()[0]) <=0.0 )return false;
		// [FIX CM8] Value-range calculation uses m_vpPlotData (post
		// baseline), so check the SAME object; otherwise IsDefDraw()
		// could accept data whose plotted range is non-finite.
		if( (bX?m_vpPlotData[i]->GetXDataRange()[0]:m_vpPlotData[i]->GetYDataRange()[0]) <=0.0 )return false;
	}
	return true;
}

void	CXYPlotBasicImpl::FinalDraw( HDC hDC, const RECT &destRect )
{
	if(!hDC)
	{
		CGlobal::SetLastError(_TEXT("Drawing HDC is null."));
		return;
	}

	
	//if there is no data, doing nothing
	if(IsDefDraw())
	{
		DrawDefScreen(hDC, destRect);
		CGlobal::SetLastError(_TEXT("There is nothing for drawing."));
		return;
	}

	CGlobal::MyLock();
	
	Declare_MemDC(hDC, hdc);

	//double xRange[2], yRange[2];
	//GetPlotRange(xRange, yRange);
	bool bPop = IsRangeUpdateNeeded();
	double ppfRange[2][2];
	GetPlotRange(ppfRange[0], ppfRange[1]);
	if(bPop)RefreshDbData();

	SetPlotColors();
	SetPlotLineStyles();
	SetPlotLineSizes();

	int saveDC = SaveDC(hDC);
	HRGN hRgn = CreateRectRgn( destRect.left, destRect.top, destRect.right, destRect.bottom );
	//HRGN hRgn=CreateRectRgn( 4, 4, destRect.right-destRect.left/2, destRect.bottom-destRect.top/2 );
	SelectClipRgn(hDC, hRgn);


	double *myRng[2];
	myRng[0] = ppfRange[0];
	myRng[1] = ppfRange[1];
	if(m_bDrawBasicFirst)
	{
		if(!RectEqual(destRect, GetLastClientRect()))
		{
			ForceAllDataUpdate(true);
			SetRemainDrawed(false);
		}

		if(!m_bOptimizeDataDraw)
		{
			CPlotImpl::FinalDraw(hdc, destRect);
			// the following option is only used in some simple environment, otherwise the image is ugly
			if(m_bOptimalUpdateDataRegionOnly)
			{
				RECT plotRect = GetLastPlotRect();
				DrawBkgndInRectRgn(hdc, plotRect);
				DrawFrame(hdc);
			}
			DrawDataSet(hdc, (const double **)myRng);
		}
		else
		{
			static HBITMAP hBm=0;

			if(!IsRemainDrawed() || IsRemainNeedDraw() || IsForceUpdateXAxesOnce() || IsForceUpdateYAxesOnce() || !hBm)
			{
				CPlotImpl::FinalDraw(hdc, destRect);
				if(m_bOptimalUpdateDataRegionOnly)
				{
					RECT plotRect = GetLastPlotRect();
					DrawBkgndInRectRgn(hdc, plotRect);
					DrawFrame(hdc);
				}
				SetCaredDataDrawing(false);
				DrawDataSet(hdc, (const double **)myRng);
				if(hBm) DeleteObject(hBm);   // [FIX G3] 释放上一次的位图，避免 static 缓存无上限增长（跨实例共享问题见 T1）
				hBm = HBitmapFromDC(hdc);
				SetRemainDrawed(true);
				ForceAllDataUpdate(false);
				goto optdraw;
			}
			if(hBm)
			{
				HBitmapToDC(hBm, hdc);
			}
optdraw:
			SetCaredDataDrawing(true);
			DrawDataSet(hdc, (const double **)myRng);
		}
	}
	else
	{
		SetLastRects(hDC, destRect);
		DrawBkgnd(hdc);
		DrawDataSet(hdc, (const double **)myRng);
		bool bReserve = IsEraseReservePlotRect();
		SetEraseReservePlotRect(true);
		CPlotImpl::FinalDraw(hdc, destRect);
		SetEraseReservePlotRect(bReserve);
	}
	
	SelectClipRgn(hDC, NULL);
	RestoreDC(hDC, saveDC );
	DeleteObject(hRgn);

	CGlobal::MyUnlock();
}

bool	CXYPlotBasicImpl::IsDefDraw()
{
	if(IsEmpty() || GetMaxPlotDataLength()<=0)
	{
		return true;
	}
	if(IsXLogarithm() || IsYLogarithm())
	{
		if(!CheckLogSafety())
		{
			return true;
		}
	}
	return false;
}

void	CXYPlotBasicImpl::GetDataRange1D( int whichDim, double *range )
{
	int i;
	range[0] = fMaxVal;
	range[1] = -fMaxVal;
	for(i = 0; i<GetPlotDataCount(); ++i)
	{
		m_vpPlotData[i]->GetDataRange();
	}

	bool bX = (whichDim==0)?true:false;

	int count = 0;
	for( i = 0; i < GetPlotDataCount(); ++i )
	{
		if(m_vpPlotData[i]->GetData().size()<=0)continue;
		count++;
		
		if(bX?IsXLogarithm():IsYLogarithm())
		{
			double lo = bX?m_vpPlotData[i]->GetXDataRange()[0]:m_vpPlotData[i]->GetYDataRange()[0];
			double hi = bX?m_vpPlotData[i]->GetXDataRange()[1]:m_vpPlotData[i]->GetYDataRange()[1];
			// [FIX CM8] Skip non-positive / non-finite data instead of
			// injecting -INF or NaN. IsDefDraw() is not the only caller:
			// export, data tips and LPToData bypass its safety check.
			if(!(lo > 0.0) || !(hi > 0.0) || fabs(lo) > 1.0e300 || fabs(hi) > 1.0e300)continue;
			range[0] = min( range[0], log10(lo) );
			range[1] = max( range[1], log10(hi) );
		}
		else
		{
			range[0] = min( range[0], bX?m_vpPlotData[i]->GetXDataRange()[0]:m_vpPlotData[i]->GetYDataRange()[0] );
			range[1] = max( range[1], bX?m_vpPlotData[i]->GetXDataRange()[1]:m_vpPlotData[i]->GetYDataRange()[1] );
		}
		if( FloatEqual(range[0], range[1]) )
		{
			if( FloatEqual(range[0], 0.0) )
			{
				range[0]-=0.5;
				range[1]+=0.5;
			}
			else
			{
				double dMag = (bX?IsXLogarithm():IsYLogarithm())?0.5:pow(10.0, floor(log10(fabs(range[0])))); // [FIX CM3] fixed 0.5 decade in log space   // [FIX L2] 用同一量纲对称扩展上下界
				range[0]-=dMag;
				range[1]+=dMag;
			}
		}
	}
	// [FIX CM8] all-invalid log data leaves the range inverted; fall back too.
	if(count <= 0 || range[0] > range[1])
	{
		range[0] = 0;
		range[1] = 10;
	}

}

void	CXYPlotBasicImpl::GetPlotRange1D( int whichDim, double *range )
{
	if(whichDim==0)GetXRange(range);
	else if(whichDim==1)GetYRange(range);
}

int		CXYPlotBasicImpl::RegionIdentifyEx(HDC hDC, POINT point, bool &legendRegion, int &centerAxisRegion)
{
	int region = RegionIdentify(hDC, point);

	legendRegion = false;

	if(region == kXYRegionData )
	{
		RECT theRect;
		CAxis *axis;
		centerAxisRegion = -1;
		for(int i=0; i<GetAxesCount(); ++i)
		{
			axis=GetAxis(i);
			theRect=((CAxisImpl*)axis)->GetPlotRectCache(hDC, GetLastClientRect(), GetLastPlotRect( ));
			//if( (theRect.right-point.x)*(point.x-theRect.left)>=0 && (theRect.top-point.y)*(point.y-theRect.bottom)>=0 )
			if( PtInRect(&theRect,point) )
			{
				if(axis->GetLocation()==kLocationCenterHB)centerAxisRegion = kLocationCenterHB;
				else if(axis->GetLocation()==kLocationCenterHT)centerAxisRegion = kLocationCenterHT;
				else if(axis->GetLocation()==kLocationCenterVL)centerAxisRegion = kLocationCenterVL;
				else if(axis->GetLocation()==kLocationCenterVR)centerAxisRegion = kLocationCenterVR;
				else centerAxisRegion = -1;
			}
		}
	}
	else
	{
		centerAxisRegion = -1;
	}

	return region;
}

void	CXYPlotBasicImpl::UniteToColor( COLORREF color )
{
	int i;
	SetTitleColor(color);
	SetBorderColor(color);
	
	for(i=0; i<GetAxesCount(); ++i)
	{
		GetAxis(i)->SetAxisColor(color);
	}

	if(!m_bExcludeDataWhenUniteColor)
	{
		SetAutoDataColorGeneral(false);
		for(i=0; i<GetPlotDataCount(); ++i)
		{
			SetAutoColor(GetDataID(i), false);
			SetDataColor(GetDataID(i), color);
		}
	}
	
	SetFootnoteColor(color);
	SetHeadernoteColor(color);
	for(i=0; i<GetCommentsCount(); ++i)
	{
		GetAbsComment(i)->SetBorderColor(color);
		GetAbsComment(i)->SetCommentColor(color);
	}
}


