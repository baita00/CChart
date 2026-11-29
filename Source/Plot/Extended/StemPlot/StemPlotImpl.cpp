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

//#include "StdAfx.h"
#include "../../Basic/Renderring/RenderActions.h"	/* [DX-P6D-include] */
using NsCChart::DrawRectFullGuarded;	/* [DX-P6D-include] */
#include "StemPlotImpl.h"
#include "../../Basic/PlotUtility.h"
#include "../../Basic/MyConst.h"
#include "../../Basic/MyMemDC.h"

using namespace NsCChart;

CStemPlotImpl::CStemPlotImpl()
{
	m_nMaxSize = 1;
	
	SetLegendShow(false);
	SetLegendColorRect(true);

	SetDrawBasicFirst(false);
	SetYOptimalUExtend(true);
}

CStemPlotImpl::~CStemPlotImpl()
{
}

void	CStemPlotImpl::CopySettings(const CStemPlotImpl *src)
{
	CStemPlot::CopySettings(src);
	CXYPlotImpl::CopySettings(src);
	m_nMaxSize = src->m_nMaxSize;
}

void	CStemPlotImpl::CopyAll(const CStemPlotImpl *src)
{
	CStemPlot::CopyAll(src);
	CXYPlotImpl::CopyAll(src);
	m_nMaxSize = src->m_nMaxSize;
}

void	CStemPlotImpl::Serialize(CMyArchive &ar)
{
	CStemPlot::Serialize(ar);
	CXYPlotImpl::Serialize(ar);
	DECLARE_SERIAL_MEMBER(MaxSize, n);
}

int	CStemPlotImpl::AddStems(vector<double> &vData)
{
	if((int)vData.size() <= 0)return -1;
	if(GetPlotDataCount() >= m_nMaxSeries)return -1;
	
	CGlobal::MyLock();
	if(!m_bKeepFormer)DeleteAllData();
	
	int dataID;// = AddCurve(vData, m_nMaxSeriesLen);
	if((int)vData.size()<=m_nMaxSeriesLen)
	{
		dataID = CXYPlotImpl::AddCurve(vData);
	}
	else
	{
		vector<double> vD;
		vD.resize(m_nMaxSeriesLen);
		copy(vData.begin(), vData.begin()+m_nMaxSeriesLen, vD.begin());
		// [NOTE] 仅采纳前 m_nMaxSeriesLen 个点，超出部分被静默截断
		dataID = CXYPlotImpl::AddCurve(vD);
	}

	if(dataID<0)
	{
		CGlobal::MyUnlock();
		return -1;
	}

	CStemProp *pPP = new CStemProp;
	GetPlotData(dataID)->SetExtProp(pPP);
	GetPlotData(dataID)->m_fcnExtPropCopier = CExtPropCopier<CStemProp>::FcnCopier;

	m_bNewDataComming = true;
	
	CGlobal::MyUnlock();
	return dataID;
}

int		CStemPlotImpl::AddStems(double *pData, int nLen)
{
	if(nLen<0 || !pData)
		return -1;
	if(GetPlotDataCount() >= m_nMaxSeries)
		return -1;
	
	CGlobal::MyLock();
	vector<double> vData;
	int len = nLen>m_nMaxSeriesLen?m_nMaxSeriesLen:nLen; // [NOTE] 超出 m_nMaxSeriesLen 的长度被静默截断
	vData.resize(len);
	copy(pData, pData+len, vData.begin());
	int dataID = AddStems(vData);
	CGlobal::MyUnlock();
	return dataID;
}

int		CStemPlotImpl::AddSingleStem(double data, int which)
{
	if(which<0 || which>GetPlotDataCount())return -1;
	
	CGlobal::MyLock();
	if(which == GetPlotDataCount())AddCurve();

	if(GetAbsPlotData(which)->GetData().size()==0)
	{
		CStemProp *pPP = new CStemProp;
		GetAbsPlotData(which)->SetExtProp(pPP);
		GetAbsPlotData(which)->m_fcnExtPropCopier = CExtPropCopier<CStemProp>::FcnCopier;
	}
	DataPoint2D dp;
	dp.def.x = GetAbsPlotData(which)->GetData().size()+1;
	dp.def.y = data;
	GetAbsPlotData(which)->GetData().push_back(dp);
	GetAbsPlotData(which)->SetDataRangeSet(false);

	m_bNewDataComming = true;
	CGlobal::MyUnlock();
	return GetDataID(which);
}

void	CStemPlotImpl::SetXLabel(tstring label, int which)
{
	if(which < 0 || which >= (int)m_vstrLabels.size())return;

	m_vstrLabels[which] = label;
}

void	CStemPlotImpl::SetDrawCurve(bool bDraw, int whichData)
{
	if(whichData<0 || whichData>=GetPlotDataCount())return;
	GetAbsPlotData(whichData)->SetFlag(bDraw);
}

void	CStemPlotImpl::SetShowValOnTop(bool show, int which)
{
	if(which<0 || which>=GetPlotDataCount())return;
	((CStemProp *)GetAbsPlotData(which)->GetExtProp())->SetShowValOnTop(show);
}

void	CStemPlotImpl::SetReplaceValOnTop(bool replc, int which)
{
	if(which<0 || which>=GetPlotDataCount())return;
	((CStemProp *)GetAbsPlotData(which)->GetExtProp())->SetReplaceValOnTop(replc);
}

void	CStemPlotImpl::SetSkipSomeValOnTop(bool skip, int which)
{
	if(which<0 || which>=GetPlotDataCount())return;
	((CStemProp *)GetAbsPlotData(which)->GetExtProp())->SetSkipSomeValOnTop(skip);
}

void	CStemPlotImpl::SetAlternateValOnTop(const vector<double> vVal, int which)
{
	if(which<0 || which>=GetPlotDataCount())return;
	((CStemProp *)GetAbsPlotData(which)->GetExtProp())->m_vfAlternateValOnTop = vVal;
}

void	CStemPlotImpl::SetAlternateValOnTop(double *pVal, int nLen, int which)
{
	if(which<0 || which>=GetPlotDataCount())return;
	if(nLen<=0)
	{
		((CStemProp *)GetAbsPlotData(which)->GetExtProp())->m_vfAlternateValOnTop.clear();
		return;
	}
	vector<double> vVal;
	vVal.resize(nLen);
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
	memcpy_s(&vVal[0], nLen*sizeof(double), pVal, nLen*sizeof(double));
#else
	memcpy(&vVal[0], pVal, nLen*sizeof(double));
#endif
	SetAlternateValOnTop(vVal, which);
}

void	CStemPlotImpl::SetSkippedValOnTop(vector<double> vVal, int which)
{
	if(which<0 || which>=GetPlotDataCount())return;
	((CStemProp *)GetAbsPlotData(which)->GetExtProp())->m_vfSkippedValOnTop = vVal;
}

void	CStemPlotImpl::SetSkippedValOnTop(double *pVal, int nLen, int which)
{
	if(which<0 || which>=GetPlotDataCount())return;
	if(nLen<=0)
	{
		((CStemProp *)GetAbsPlotData(which)->GetExtProp())->m_vfSkippedValOnTop.clear();
		return;
	}
	vector<double> vVal;
	vVal.resize(nLen);
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
	memcpy_s(&vVal[0], nLen*sizeof(double), pVal, nLen*sizeof(double));
#else
	memcpy(&vVal[0], pVal, nLen*sizeof(double));
#endif
	SetSkippedValOnTop(vVal, which);
}

void	CStemPlotImpl::AddSkippedValOnTop(double val, int which)
{
	if(which<0 || which>=GetPlotDataCount())return;

	if(ValInVector(val, ((CStemProp *)GetAbsPlotData(which)->GetExtProp())->m_vfSkippedValOnTop))return;

	((CStemProp *)GetAbsPlotData(which)->GetExtProp())->m_vfSkippedValOnTop.push_back(val);
}

void	CStemPlotImpl::SetValOutOfBar(bool out, int which)
{
	if(which<0 || which>=GetPlotDataCount())return;
	((CStemProp *)GetAbsPlotData(which)->GetExtProp())->SetValOutOfBar(out);
}

LOGFONT	&CStemPlotImpl::GetLogFontValOnTop(int which)
{
	static LOGFONT lf;
	if(which<0 || which>=GetPlotDataCount())return lf;
	return ((CStemProp *)GetAbsPlotData(which)->GetExtProp())->GetLogFontValOnTop();
}

void	CStemPlotImpl::SetLogFontValOnTop(const LOGFONT &lf, int which)
{
	if(which<0 || which>=GetPlotDataCount())return;
	((CStemProp *)GetAbsPlotData(which)->GetExtProp())->SetLogFontValOnTop(lf);
}

void	CStemPlotImpl::SetLfHeightValOnTop(int height, int which)
{
	if(which<0 || which>=GetPlotDataCount())return;
	((CStemProp *)GetAbsPlotData(which)->GetExtProp())->GetLogFontValOnTop().lfHeight = height;
}

void	CStemPlotImpl::SetSingleStemColor(COLORREF cr, int nWhichStem, int which)
{
	if(which<0 || which>=GetPlotDataCount())return;
	GetAbsPlotData(which)->SetSinglePointColor(nWhichStem, cr);
}

void	CStemPlotImpl::SetStemCurveColor(COLORREF cr, int which)
{
	if(which<0 || which>=GetPlotDataCount())return;
	((CStemProp *)GetAbsPlotData(which)->GetExtProp())->SetStemCurveColor(cr);
}

void	CStemPlotImpl::SetStemSparkleEffect(bool sparkle, int which)
{
	if(which<0 || which>=GetPlotDataCount())return;
	((CStemProp *)GetAbsPlotData(which)->GetExtProp())->SetStemSparkleEffect(sparkle);
}

void	CStemPlotImpl::SetStemSparkleType(int nType, int which)
{
	if(which<0 || which>=GetPlotDataCount())return;
	((CStemProp *)GetAbsPlotData(which)->GetExtProp())->SetStemSparkleType(nType);
}

void	CStemPlotImpl::SetStemGradientEffect(bool gradient, int which)
{
	if(which<0 || which>=GetPlotDataCount())return;
	((CStemProp *)GetAbsPlotData(which)->GetExtProp())->SetStemGradientEffect(gradient);
}

void	CStemPlotImpl::SetStemGradientColor0(COLORREF cr, int which)
{
	if(which<0 || which>=GetPlotDataCount())return;
	((CStemProp *)GetAbsPlotData(which)->GetExtProp())->SetStemGradientColor0(cr);
}

void	CStemPlotImpl::GetPlotRange( double *xRange, double *yRange )
{
	CAxisImpl *axis;
	CPlotData<DataPoint2D> *dataSet;
	int i;

	double outRange[2], rng[2];
	int nTicks, nMinor;

 	//bool bSet = IsXRangeSet() && IsYRangeSet();
	bool bXSet = IsXRangeSet() || IsXStaticRange();
	bool bYSet = IsYRangeSet() || IsYStaticRange();
//	if(!IsXRangeSet())
	if(!bXSet)
	{
		GetDataRange1D(0, xRange);
	}
	else
	{
		GetXRange(xRange);
	}

//	if(!IsYRangeSet())
	if(!bYSet)
	{
		GetDataRange1D(1, yRange);
	}
	else
	{
		GetYRange(yRange);
	}

//	if(bXSet && bYSet)return;

	m_nMaxSize = 0;
	for(i=0; i<GetPlotDataCount(); ++i)
	{
		if(GetAbsPlotData(i)->GetDataCount() > m_nMaxSize )
		{
			m_nMaxSize = GetAbsPlotData(i)->GetDataCount();
		}
	}
	if(m_nStemBase == kStemBaseBottom || m_nStemBase == kStemBaseTop)
	{
		//if(!bSet)
		if(!bXSet)
		{
			xRange[0] = 1.0;
			xRange[1] = m_nMaxSize+1;
			
			SetXRange(xRange[0], xRange[1]);
			
			axis = AddAxis(kLocationBottom);
			
			SetXTickCount(m_nMaxSize-1);
			SetXMinorTickCount(2);
			axis->GetAlternateLabels().resize(m_nMaxSize);

			axis = AddAxis(kLocationLeft);
			if(!m_bAddUpMode)
			{
				if(m_bForceYZeroStart)
				{
					yRange[0] = 0.0;
				}
				GetOptimalRange(yRange, outRange, &nTicks, &nMinor, true, true, m_bForceYZeroStart, false, m_bForceYZeroStart?false:IsYOptimalLExtend(), IsYOptimalUExtend());
				//SetYRange(yRange[0], yRange[1]);
				SetYRange(outRange[0], outRange[1]);
				SetYTickCount(nTicks);
				SetYMinorTickCount(nMinor);
			}
			else
			{
				yRange[0] = 0.0;
				yRange[1] = 0.0;
				for( i = 0; i < GetPlotDataCount(); ++i )
				{
					dataSet = GetAbsPlotData( i );
					
					yRange[1] += GetAbsPlotData(i)->GetYDataRangeHigh();//m_vpXYDataInfo[i]->fYDataMax;
				}
				yRange[0] = 0.0;
				//axis->SetRange( false, yRange[0], yRange[1] );
				GetOptimalRange(yRange, outRange, &nTicks, &nMinor, true, true, true, false, m_bForceYZeroStart?false:IsYOptimalLExtend(), IsYOptimalUExtend());
				//SetYRange( yRange[0], yRange[1] );
				SetYRange(outRange[0], outRange[1]);
				SetYTickCount(nTicks);
				SetYMinorTickCount(nMinor);
			}
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
			memcpy_s(yRange, 2*sizeof(double), outRange, 2*sizeof(double));
#else
			memcpy(yRange, outRange, 2*sizeof(double));
#endif
		}
		else
		{
			double lastX[2], lastY[2];
			GetLastPlotRange(lastX, lastY);
			if(m_bForceYZeroStart)
			{
				yRange[0] = 0.0;
			}
			if(memcmp(lastY, yRange, 2*sizeof(double))!=0)
			{
				GetOptimalRangeExact(yRange, outRange, &nTicks, &nMinor);
				SetYTickCount(nTicks);
				SetYMinorTickCount(nMinor);
			}
			SetYRange(yRange);
		}
	}
	else
	{
		//if(!bSet)
		if(!bYSet)
		{
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
			memcpy_s(rng, 2*sizeof(double), yRange, 2*sizeof(double));
#else
			memcpy(rng, yRange, 2*sizeof(double));
#endif
			yRange[0] = 1.0;
			yRange[1] = m_nMaxSize+1;
			
			SetYRange(yRange[0], yRange[1]);
			
			axis = AddAxis(kLocationLeft);
			
			SetYTickCount(m_nMaxSize-1);
			SetYMinorTickCount(2);
			axis->GetAlternateLabels().resize(m_nMaxSize);

#if	defined(_MSC_VER) && (_MSC_VER>=1300)
			memcpy_s(xRange, 2*sizeof(double), rng, 2*sizeof(double));
#else
			memcpy(xRange, rng, 2*sizeof(double));
#endif
			
			axis = AddAxis(kLocationBottom);
			if(!m_bAddUpMode)
			{
				if(m_bForceYZeroStart)
				{
					xRange[0] = 0.0;
				}
				GetOptimalRange(xRange, outRange, &nTicks, &nMinor, true, true, m_bForceYZeroStart, false, m_bForceYZeroStart?false:IsXOptimalLExtend(), IsXOptimalUExtend());
				//SetXRange(xRange[0], xRange[1]);
				SetXRange(outRange[0], outRange[1]);
				SetXTickCount(nTicks);
				SetXMinorTickCount(nMinor);
			}
			else
			{
				xRange[0] = 0.0;
				xRange[1] = 0.0;
				for( i = 0; i < GetPlotDataCount(); ++i )
				{
					dataSet = GetAbsPlotData( i );
					
					xRange[1] += GetAbsPlotData(i)->GetYDataRangeHigh();//m_vpXYDataInfo[i]->fXDataMax;
				}
				xRange[0] = 0.0;
				GetOptimalRange(xRange, outRange, &nTicks, &nMinor, true, true, true, false, m_bForceYZeroStart?false:IsXOptimalLExtend(), IsXOptimalUExtend());
				//SetXRange( xRange[0], xRange[1] );
				SetXRange(outRange[0], outRange[1]);
				SetXTickCount(nTicks);
				SetXMinorTickCount(nMinor);
			}
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
			memcpy_s(xRange, 2*sizeof(double), outRange, 2*sizeof(double));
#else
			memcpy(xRange, outRange, 2*sizeof(double));
#endif
		}
		else
		{
			double lastX[2], lastY[2];
			GetLastPlotRange(lastX, lastY);
			if(m_bForceYZeroStart)
			{
				xRange[0] = 0.0;
			}
			if(memcmp(lastX, xRange, 2*sizeof(double))!=0)
			{
				GetOptimalRangeExact(xRange, outRange, &nTicks, &nMinor);
				SetXTickCount(nTicks);
				SetXMinorTickCount(nMinor);
			}
			SetXRange(xRange);
		}
	}
}

void	CStemPlotImpl::SetMaxSeriesLen(int len)
{
	CAxis *axis;
	if( len>0 )
	{
		m_nMaxSeriesLen = len;
		m_vstrLabels.resize(m_nMaxSeriesLen);

		if(m_nStemBase == kStemBaseBottom || m_nStemBase == kStemBaseTop)
		{
			axis = AddAxis(kLocationBottom);
			if(axis)
				axis->GetAlternateLabels().resize(m_nMaxSeriesLen);
			axis = GetAxisByLocation(kLocationTop);
			if(axis)
				axis->GetAlternateLabels().resize(m_nMaxSeriesLen);
		}
		else
		{
			axis = AddAxis(kLocationLeft);
			if(axis)
				axis->GetAlternateLabels().resize(m_nMaxSeriesLen);
			axis = GetAxisByLocation(kLocationRight);
			if(axis)
				axis->GetAlternateLabels().resize(m_nMaxSeriesLen);
		}
	}
}

void	CStemPlotImpl::FinalDraw( HDC hDC, const RECT &destRect )
{
	if(!hDC)
	{
		CGlobal::SetLastError(_TEXT("Drawing HDC is null."));
		return;
	}

	CGlobal::MyLock();
	int nOldMapmode = SetMapMode(hDC, MM_TEXT);

	RECT	plotRect = GetPlotRectCache(hDC, destRect);

	if(IsEmpty())
	{
		DrawDefScreen(hDC, destRect);
		CGlobal::SetLastError(_TEXT("There is nothing for drawing."));
		CGlobal::MyUnlock();
		return;
	}
	
	double xRange[2],yRange[2];
	if(IsRangeUpdateNeeded())
	{
		GetPlotRange( xRange, yRange );
		SetLastPlotRange(xRange, yRange);
	}
	ChangeAxisData(plotRect);

	if(m_nStemBase == kStemBaseRight)
	{
		m_bXOpposite = true;
	}
	else if(m_nStemBase == kStemBaseTop)
	{
		m_bYOpposite = true;
	}
	else
	{
		m_bXOpposite = m_bYOpposite = false;
	}

	Declare_MemDC(hDC, hdc);
	CXYPlotImpl::FinalDraw( hdc, destRect );

	SetMapMode(hDC, nOldMapmode);
	CGlobal::MyUnlock();
}

void	CStemPlotImpl::ChangeAxisData(const RECT &plotRect)
{
	CAxis *axis;
	double width, SegLen;
	double ratioOffset = (1.0 - m_fRatioOccupy)/2.0;
	if(m_nStemBase == kStemBaseLeft || m_nStemBase == kStemBaseRight)
	{
		SetYAutoRange(false);
		SetYTickCount((int)GetAbsData(0).size()-1);

		axis = AddAxis(kLocationLeft);
		//axis->SetShowTickLabel(false);
		axis->SetShowMajorTicks(false);
		axis->SetShowMinorTicks(false);
		axis->SetManualLabel(true);
//		axis->GetAlternateLabels().resize(m_nMaxSeriesLen);
		axis->SetLabelSuffix(_TEXT(""));
		axis->GetAlternateLabels() = m_vstrLabels;
		width = Height(plotRect);
		SegLen = width/(m_nMaxSize<=1?2:m_nMaxSize);
		SIZE offset = { 0, -long(SegLen*(m_fRatioOccupy*0.5+ratioOffset))};
		axis->SetLabelOffset(offset);
		
		axis = AddAxis(kLocationBottom);
		//axis->SetShowTickLabel(false);
		axis->SetShowMajorTicks(true);
		axis->SetShowMinorTicks(true);
		axis->SetManualLabel(false);
		axis->GetAlternateLabels().resize(0);
		axis->SetLabelSuffix(_TEXT(""));
	}
	else
	{
		axis = AddAxis(kLocationLeft);
		//axis->SetShowTickLabel(false);
		axis->SetShowMajorTicks(true);
		axis->SetShowMinorTicks(true);
		axis->SetManualLabel(false);
		axis->GetAlternateLabels().resize(0);
		axis->SetLabelSuffix(_TEXT(""));
		
		SetXAutoRange(false);
		SetXTickCount((int)GetAbsData(0).size()-1);
		axis = AddAxis(kLocationBottom);
		//axis->SetShowTickLabel(false);
		axis->SetShowMajorTicks(false);
		axis->SetShowMinorTicks(false);
		axis->SetManualLabel(true);
//		axis->GetAlternateLabels().resize(m_nMaxSeriesLen);
		axis->SetLabelSuffix(_TEXT(""));
		axis->GetAlternateLabels() = m_vstrLabels;
		width = Width(plotRect);
		SegLen = width/(m_nMaxSize<=1?2:m_nMaxSize);
		SIZE offset = { long(SegLen*(m_fRatioOccupy*0.5+ratioOffset)), 0};
		axis->SetLabelOffset(offset);
	}
}

void	CStemPlotImpl::DrawSinglePlotData( int which, HDC hDC, const double **ppfRange )
{
	if(!GetAbsPlotData(which)->IsVisible())return;

	RECT plotRect = GetLastPlotRect();
	
	HPEN		hPen, hOldPen;
	HBRUSH		hBrush, hOldBrush;
	
	CPlotData<DataPoint2D>	*dataSet = GetAbsPlotData( which );
	if( dataSet->GetDataCount()<=0 ) return;

	COLORREF linecolor = m_crStemEdgeColor;
	if( GetAbsPlotData(which)->IsLighted() || GetAbsPlotData(which)->IsSelected() )
	{
		linecolor = RGB(128 + GetRValue(linecolor), 255 - GetGValue(linecolor), 255 - GetBValue(linecolor));
	}
	COLORREF stemColor = GetAbsPlotData(which)->GetPlotColor();
	
	// We now have a rect and an xRange and a yRange, just some
	// simple transformations should get us our plot

	hPen = CreatePen( GetAbsPlotData(which)->GetPlotLineStyle(), GetAbsPlotData(which)->GetPlotLineSize(), linecolor );
	hOldPen = (HPEN)SelectObject(hDC, hPen );
	hBrush	= CreateSolidBrush( stemColor );
	hOldBrush = (HBRUSH)SelectObject(hDC, hBrush);
	
	RECT frontFace;
	if(m_b3DStem)
	{
		Draw3DFaceAdded(which, hDC, plotRect, ppfRange);
	}

	for(int i=0; i<GetAbsPlotData(which)->GetDataCount(); ++i)
	{	
		GetFrontFace(which, i, plotRect, ppfRange[0], ppfRange[1], frontFace);
		if(((CStemProp*)GetAbsPlotData(which)->GetExtProp())->IsStemGradientEffect() && !m_b3DStem)
		{
			COLORREF scr = stemColor;
			if(GetAbsPlotData(which)->FindSinglePointColor(i))
			{
				scr = GetAbsPlotData(which)->GetSinglePointColor(i);
			}
			
			COLORREF cr0 = ((CStemProp*)GetAbsPlotData(which)->GetExtProp())->GetStemGradientColor0();

			int gtype=0;
			if(m_nStemBase == kStemBaseBottom)
			{
				gtype = kGradientT2B;
				swap(scr, cr0);
			}
			else if(m_nStemBase == kStemBaseTop)
			{
				gtype = kGradientT2B;
			}
			else if(m_nStemBase == kStemBaseLeft)
			{
				gtype = kGradientL2R;
			}
			else if(m_nStemBase == kStemBaseRight)
			{
				gtype = kGradientL2R;
				swap(scr, cr0);
			}
			GradientRect(hDC, frontFace, gtype, cr0, scr);
			DrawRectEdge(hDC, frontFace, scr, GetAbsPlotData(which)->GetDataLineSize(), GetAbsPlotData(which)->GetDataLineStyle());
		}
		else if(((CStemProp*)GetAbsPlotData(which)->GetExtProp())->IsStemSparkleEffect() && !m_b3DStem)
		{
			COLORREF scr = stemColor;
			if(GetAbsPlotData(which)->FindSinglePointColor(i))
			{
				scr = GetAbsPlotData(which)->GetSinglePointColor(i);
			}

			COLORREF cr2 = RGB(GetRValue(scr)*0.6, GetGValue(scr)*0.6, GetBValue(scr)*0.6);
			int gtype = ((CStemProp*)GetAbsPlotData(which)->GetExtProp())->GetStemSparkleType();
			if(gtype<0)
			{
				if(m_nStemBase == kStemBaseLeft || m_nStemBase == kStemBaseRight)
					gtype = kGradientHCt2Bd;
				else
					gtype = kGradientVCt2Bd;
			}
			GradientRect(hDC, frontFace, gtype, scr, cr2);
			DrawRectEdge(hDC, frontFace, scr, GetAbsPlotData(which)->GetDataLineSize(), GetAbsPlotData(which)->GetDataLineStyle());
		}
		else
		{
			HBRUSH hSingleBrush=0;
			if(GetAbsPlotData(which)->FindSinglePointColor(i))
			{
				hSingleBrush = CreateSolidBrush(GetAbsPlotData(which)->GetSinglePointColor(i));
				SelectObject(hDC, hSingleBrush);
			}

			RECT stemMixRect = {frontFace.left, frontFace.top, frontFace.right, frontFace.bottom};
			if(!DrawRectMixedGuarded(hDC, stemMixRect))	/* [DX-FULLSWAP-P4L-stemcall] */
				if(!DrawRectFullGuarded(hDC, frontFace.left, frontFace.top, frontFace.right, frontFace.bottom)) Rectangle(hDC, frontFace.left, frontFace.top, frontFace.right, frontFace.bottom) /* [DX-P6D-rect] */;

			if(hSingleBrush)
			{
				SelectObject(hDC, hBrush);
				DeleteObject(hSingleBrush);   // [FIX G5] 用完即删，避免每个带单点颜色的柱子泄漏一支画刷
			}			
		}
		if(((CStemProp*)GetAbsPlotData(which)->GetExtProp())->IsShowValOnTop())
		{
			double val;
			if(!((CStemProp*)GetAbsPlotData(which)->GetExtProp())->IsReplaceValOnTop())
			{
				val = GetAbsPlotData(which)->GetData()[i].def.y;
			}
			else
			{
				if(i<(int)((CStemProp*)GetAbsPlotData(which)->GetExtProp())->m_vfAlternateValOnTop.size())
				{
					val = ((CStemProp*)GetAbsPlotData(which)->GetExtProp())->m_vfAlternateValOnTop[i];
				}
				else
				{
					val = GetAbsPlotData(which)->GetData()[i].def.y;
				}
			}

			if(ValInVector<double>(val, ((CStemProp*)GetAbsPlotData(which)->GetExtProp())->m_vfSkippedValOnTop))continue;//????

			tstring str;
			tostringstream ostr;
			ostr<<val;
			str = ostr.str();

			RECT valRect = GetValueRect(hDC, str, frontFace, which);
			DrawTextInRect(hDC, valRect, str, &((CStemProp*)GetAbsPlotData(which)->GetExtProp())->GetLogFontValOnTop(), TRANSPARENT, ((CStemProp*)GetAbsPlotData(which)->GetExtProp())->IsValOutOfBar()?stemColor:RGB(128+GetRValue(stemColor), 255-GetGValue(stemColor), 255-GetBValue(stemColor)));
		}
	}

	SelectObject(hDC, hOldPen);
	SelectObject(hDC, hOldBrush);
	DeleteObject(hPen);
	DeleteObject(hBrush);

	if(GetAbsPlotData(which)->IsFlag())//draw Curve
	{
		RECT face0, facen;
		GetFrontFace(0, 0, plotRect, ppfRange[0], ppfRange[1], face0);
		GetFrontFace(which, 0, plotRect, ppfRange[0], ppfRange[1], facen);
		SIZE offset;
		if(IsNormalDirect())
		{
			offset.cx = GetCenterX(facen)-face0.left;
			offset.cy = 0;
		}
		else
		{
			offset.cx = 0;
			offset.cy = GetCenterY(facen) - face0.bottom;
		}
		
		GetAbsPlotData(which)->SetPlotOffset(offset);

		COLORREF oldCr = GetAbsPlotData(which)->GetPlotColor();
		GetAbsPlotData(which)->SetPlotColor(((CStemProp*)GetAbsPlotData(which)->GetExtProp())->GetStemCurveColor());
		GetAbsPlotData(which)->SetMarkerFillOtherColor(true);
		GetAbsPlotData(which)->SetMarkerFillColor(GetAbsPlotData(which)->GetPlotColor());

		if(!IsNormalDirect())
		{
			GetAbsPlotData(which)->SwapXY();
		}
		CXYPlotImpl::DrawSinglePlotData(which, hDC, ppfRange);
		if(!IsNormalDirect())
		{
			GetAbsPlotData(which)->SwapXY();
		}
		
		GetAbsPlotData(which)->SetPlotColor(oldCr);
	}
}

void	CStemPlotImpl::Draw3DFaceAdded(int which, HDC hDC, const RECT &plotRect, const double **ppfRange)
{
	HRGN hRgn = 0;
	
	COLORREF stemColor = GetAbsPlotData(which)->GetPlotColor();

	POINT pt[4];
	RECT frontFace;
	
	COLORREF shadowColor;
	
	shadowColor = GetShadowColorYAdded(stemColor);
	HBRUSH hBrush = CreateSolidBrush(shadowColor);
	for(int i=0; i<GetAbsPlotData(which)->GetDataCount(); ++i)
	{
		GetFrontFace(which, i, plotRect, ppfRange[0], ppfRange[1], frontFace);
		Get3DYFaceAdded(frontFace, pt);

		HBRUSH hSingleBrush=0;
		if(GetAbsPlotData(which)->FindSinglePointColor(i))
		{
			hSingleBrush = CreateSolidBrush(GetShadowColorYAdded(GetAbsPlotData(which)->GetSinglePointColor(i)));
		}
		
		if(hRgn)DeleteObject(hRgn);
		hRgn = CreatePolygonRgn(pt,4, ALTERNATE);
		if(!FillPolygonSolid(hDC, pt, 4, hSingleBrush?hSingleBrush:hBrush))	/* [DX-FULLSWAP-P4J-ycall] */
			FillRgn(hDC, hRgn, hSingleBrush?hSingleBrush:hBrush);
		if(hSingleBrush)DeleteObject(hSingleBrush);
	}

	shadowColor = GetShadowColorXAdded(stemColor);
	DeleteObject(hBrush);
	hBrush = CreateSolidBrush(shadowColor);
	for(int i=0; i<GetAbsPlotData(which)->GetDataCount(); ++i)
	{
		GetFrontFace(which, i, plotRect, ppfRange[1], ppfRange[1], frontFace);
		Get3DXFaceAdded(frontFace, pt);

		HBRUSH hSingleBrush=0;
		if(GetAbsPlotData(which)->FindSinglePointColor(i))
		{
			hSingleBrush = CreateSolidBrush(GetShadowColorXAdded(GetAbsPlotData(which)->GetSinglePointColor(i)));
		}

		if(hRgn)DeleteObject(hRgn);
		hRgn = CreatePolygonRgn(pt,4, ALTERNATE);
		if(!FillPolygonSolid(hDC, pt, 4, hSingleBrush?hSingleBrush:hBrush))	/* [DX-FULLSWAP-P4J-xcall] */
			FillRgn(hDC, hRgn, hSingleBrush?hSingleBrush:hBrush);
		if(hSingleBrush)DeleteObject(hSingleBrush);
	}
	if(hRgn)DeleteObject(hRgn);
	DeleteObject(hBrush);
}

COLORREF	CStemPlotImpl::GetShadowColorYAdded(COLORREF crFace)
{
	int r, g, b;
	r = GetRValue(crFace);
	g = GetGValue(crFace);
	b = GetBValue(crFace);

	return RGB(r+50>255?255:r+50, g+50>255?255:g+50, b+50>255?255:b+50);
}

COLORREF	CStemPlotImpl::GetShadowColorXAdded(COLORREF crFace)
{
	int r, g, b;
	r = GetRValue(crFace);
	g = GetGValue(crFace);
	b = GetBValue(crFace);

	return RGB(r/2, g/2, b/2);	
}

RECT	CStemPlotImpl::GetValueRect(HDC hDC, tstring text, const RECT &faceRect, int which)
{
	SIZE textSize;
	MyGetTextExtentPoint(hDC, &((CStemProp*)GetAbsPlotData(which)->GetExtProp())->GetLogFontValOnTop(), text, DT_LEFT, &textSize);

	RECT valRect;
	valRect = faceRect;
	switch(m_nStemBase)
	{
	case kStemBaseBottom:
		if(((CStemProp*)GetAbsPlotData(which)->GetExtProp())->IsValOutOfBar())
		{
			valRect.bottom = faceRect.top;
			valRect.top = valRect.bottom - textSize.cy;
		}
		else
		{
			valRect.top = faceRect.top;
			valRect.bottom = valRect.top + textSize.cy;
		}
		break;
	case kStemBaseTop:
		if(((CStemProp*)GetAbsPlotData(which)->GetExtProp())->IsValOutOfBar())
		{
			valRect.top = faceRect.bottom;
			valRect.bottom = valRect.top + textSize.cy;
		}
		else
		{
			valRect.bottom = faceRect.bottom;
			valRect.top = valRect.bottom - textSize.cy;
		}
		break;
	case kStemBaseLeft:
		if(((CStemProp*)GetAbsPlotData(which)->GetExtProp())->IsValOutOfBar())
		{
			valRect.left = faceRect.right;
			valRect.right = valRect.left + textSize.cx;
		}
		else
		{
			valRect.right = faceRect.right;
			valRect.left = valRect.right - textSize.cx;
		}
		break;
	case kStemBaseRight:
		if(((CStemProp*)GetAbsPlotData(which)->GetExtProp())->IsValOutOfBar())
		{
			valRect.right = faceRect.left;
			valRect.left = valRect.right - textSize.cx;
		}
		else
		{
			valRect.left = faceRect.left;
			valRect.right = valRect.left + textSize.cx;
		}
		break;
	}
	return valRect;
}

int		CStemPlotImpl::GetNearestPlotData( HDC hDC, POINT point )
{
	if(GetPlotDataCount()<=0)return -1;

	int			i, nIdx;

	double		xRange[] = {fMaxVal, -fMaxVal}, yRange[]={fMaxVal,-fMaxVal};
	GetLastPlotRange( xRange, yRange );
	RECT plotRect = GetLastPlotRect( );

	nIdx = -1;
	for(i=0;i<GetPlotDataCount();++i)
	{
		if( PtInDataArea( i, hDC, point, plotRect, xRange, yRange) )
		{
			nIdx = i;
			break;
		}
	}
	if(nIdx==-1)
		return -1;
	else
		return GetDataID(nIdx);
}

bool	CStemPlotImpl::PtInDataArea( int which, HDC hDC, POINT point, const RECT &plotRect, const double *xRange, const double *yRange )
{
	if(which<0 || which>=GetPlotDataCount())return false;
	if(!GetAbsPlotData( which )->IsVisible())return false;
		
	CPlotData<DataPoint2D>	*dataSet = GetAbsPlotData( which );
	if( dataSet->GetDataCount()<=0 ) return false;
		
	RECT rt;
	for(int i=0; i<GetAbsPlotData( which )->GetDataCount(); ++i)
	{
		GetFrontFace(which, i, plotRect, xRange, yRange, rt);
		if( PtInRect(&rt, point) )return true;
	}
	
	return false;
}

void	CStemPlotImpl::GetFrontFace(int which, int iPoint, const RECT &plotRect, const double *xRange, const double *yRange, RECT &faceRect)
{
	if(which<0 || which>=GetPlotDataCount())return;
	if(!GetAbsPlotData( which )->IsVisible())return;
	
	CPlotData<DataPoint2D>	*dataSet = GetAbsPlotData( which );
	if( dataSet->GetDataCount()<=0 ) return;
	
	int			y;

	double width;
	double SegLen;
	double step;
	int	y0;
	
	int	bl, br;

	double ratioOffset = (1.0 - m_fRatioOccupy)/2.0;
	
	double lowerdata = 0.0;
	if(m_bAddUpMode)
	{
		int j;
		for(j=0; j<which; ++j)
		{
			if(iPoint < GetAbsPlotData( j )->GetDataCount())
				lowerdata += GetAbsPlotData( j )->GetData()[iPoint].val[1];
		}
	}
	switch(m_nStemBase)
	{
	case kStemBaseLeft:
	case kStemBaseRight:
		width = plotRect.bottom - plotRect.top;
		SegLen = width / m_nMaxSize;
		step = SegLen*m_fRatioOccupy/GetPlotDataCount();
		
		y0 = GetPlotCord(m_bAddUpMode?lowerdata:xRange[0], plotRect, xRange, IsXOpposite(), true, -1);
		
		bl = int(plotRect.bottom - SegLen*(iPoint+ratioOffset) - (m_bAddUpMode?0:(which*step)));
		br = int(plotRect.bottom - SegLen*(iPoint+ratioOffset) - (m_bAddUpMode?(SegLen*m_fRatioOccupy):((which+1)*step)));
		
		if(!m_bAddUpMode && m_bDeltaMode)
		{
			if(iPoint>0)
			{
				y0 = GetPlotCord(lowerdata + dataSet->GetData()[iPoint-1].val[1], plotRect, xRange, IsXOpposite(), true, -1);
			}
		}
		
		y = GetPlotCord(lowerdata + dataSet->GetData()[iPoint].val[1], plotRect, xRange, IsXOpposite(), true, -1);
		if(m_bDeltaMode && m_bDeltaModeLastBack)
		{
			if(iPoint == dataSet->GetDataCount()-1)y=GetPlotCord(xRange[0], plotRect, xRange, IsXOpposite(), true, -1);
		}
		
		faceRect.left = min(y, y0);
		faceRect.right = max(y, y0);
		faceRect.top = br;
		faceRect.bottom = bl;
		break;
	case kStemBaseTop:
	case kStemBaseBottom:
	default:		
		width = plotRect.right - plotRect.left;
		SegLen = width / m_nMaxSize;
		step = SegLen*m_fRatioOccupy/GetPlotDataCount();
		y0 = GetPlotCord(m_bAddUpMode?lowerdata:yRange[0], plotRect, yRange, IsYOpposite(), false, -1);
		
		bl = int(plotRect.left + SegLen*(iPoint+ratioOffset) + (m_bAddUpMode?0:(which*step)));
		br = int(plotRect.left + SegLen*(iPoint+ratioOffset) + (m_bAddUpMode?(SegLen*m_fRatioOccupy):((which+1)*step)));
		if(!m_bAddUpMode&&m_bDeltaMode)
		{
			if(iPoint>0)
			{
				y0 = GetPlotCord(lowerdata + dataSet->GetData()[iPoint-1].val[1], plotRect, yRange, IsYOpposite(), false, -1);
			}
		}
		
		y = GetPlotCord(lowerdata + dataSet->GetData()[iPoint].val[1], plotRect, yRange, IsYOpposite(), false, -1);
		if(m_bDeltaMode && m_bDeltaModeLastBack)
		{
			if(iPoint == dataSet->GetDataCount()-1)y=GetPlotCord(yRange[0], plotRect, yRange, IsYOpposite(), false, -1);
		}
		faceRect.left = bl;
		faceRect.right = br;
		faceRect.top = min(y, y0);
		faceRect.bottom = max(y, y0);
		break;
	}
}

void	CStemPlotImpl::Get3DXFaceAdded(const RECT &faceRect, POINT pt[4])
{
	double dx, dy;
	dx = m_f3DStemThick * cos(m_f3DStemAngle * myPi/180.0);
	dy = m_f3DStemThick * sin(m_f3DStemAngle * myPi/180.0);

	switch(m_nStemBase)
	{
	case kStemBaseRight:
		pt[0].x = faceRect.left;
		pt[0].y = faceRect.bottom;
		pt[1].x = faceRect.left;
		pt[1].y = faceRect.top;
		pt[2].x = int(faceRect.left - dx);
		pt[2].y = int(faceRect.top - dy);
		pt[3].x = int(faceRect.left - dx);
		pt[3].y = int(faceRect.bottom - dy);
		break;
	case kStemBaseLeft:
		pt[0].x = faceRect.right;
		pt[0].y = faceRect.bottom;
		pt[1].x = faceRect.right;
		pt[1].y = faceRect.top;
		pt[2].x = int(faceRect.right + dx);
		pt[2].y = int(faceRect.top - dy);
		pt[3].x = int(faceRect.right + dx);
		pt[3].y = int(faceRect.bottom - dy);
		break;
	case kStemBaseTop:
		pt[0].x = faceRect.right;
		pt[0].y = faceRect.bottom;
		pt[1].x = faceRect.right;
		pt[1].y = faceRect.top;
		pt[2].x = int(faceRect.right + dx);
		pt[2].y = int(faceRect.top + dy);
		pt[3].x = int(faceRect.right + dx);
		pt[3].y = int(faceRect.bottom + dy);
		break;
	case kStemBaseBottom:
	default:
		pt[0].x = faceRect.right;
		pt[0].y = faceRect.bottom;
		pt[1].x = faceRect.right;
		pt[1].y = faceRect.top;
		pt[2].x = int(faceRect.right + dx);
		pt[2].y = int(faceRect.top - dy);
		pt[3].x = int(faceRect.right + dx);
		pt[3].y = int(faceRect.bottom - dy);
	}
}

void	CStemPlotImpl::Get3DYFaceAdded(const RECT &faceRect, POINT pt[4])
{	
	double dx, dy;
	dx = m_f3DStemThick * cos(m_f3DStemAngle * myPi/180.0);
	dy = m_f3DStemThick * sin(m_f3DStemAngle * myPi/180.0);

	switch(m_nStemBase)
	{
	case kStemBaseRight:
		pt[0].x = faceRect.right;
		pt[0].y = faceRect.top;
		pt[1].x = faceRect.left;
		pt[1].y = faceRect.top;
		pt[2].x = int(faceRect.left - dx);
		pt[2].y = int(faceRect.top - dy);
		pt[3].x = int(faceRect.right - dx);
		pt[3].y = int(faceRect.top - dy);
		break;
	case kStemBaseLeft:
		pt[0].x = faceRect.right;
		pt[0].y = faceRect.top;
		pt[1].x = faceRect.left;
		pt[1].y = faceRect.top;
		pt[2].x = int(faceRect.left + dx);
		pt[2].y = int(faceRect.top - dy);
		pt[3].x = int(faceRect.right + dx);
		pt[3].y = int(faceRect.top - dy);
		break;
	case kStemBaseTop:
		pt[0].x = faceRect.right;
		pt[0].y = faceRect.bottom;
		pt[1].x = faceRect.left;
		pt[1].y = faceRect.bottom;
		pt[2].x = int(faceRect.left + dx);
		pt[2].y = int(faceRect.bottom + dy);
		pt[3].x = int(faceRect.right + dx);
		pt[3].y = int(faceRect.bottom + dy);
		break;
	case kStemBaseBottom:
	default:
		pt[0].x = faceRect.right;
		pt[0].y = faceRect.top;
		pt[1].x = faceRect.left;
		pt[1].y = faceRect.top;
		pt[2].x = int(faceRect.left + dx);
		pt[2].y = int(faceRect.top - dy);
		pt[3].x = int(faceRect.right + dx);
		pt[3].y = int(faceRect.top - dy);
	}
}

void	CStemPlotImpl::UpdateStemValue(double value, int nWhichStem, int nWhichSeries)
{
	if(nWhichSeries<0 || nWhichSeries>=GetPlotDataCount())return;
	if(nWhichStem<0 || nWhichStem>=(int)GetAbsPlotData(nWhichSeries)->GetData().size())return;
	GetAbsPlotData(nWhichSeries)->GetData()[nWhichStem].def.y = value;
	SetNewDataComming(true);
	SetYRangeSet(false);
	GetAbsPlotData(nWhichSeries)->SetDataRangeSet(false);
}

CStemPlotImplI::CStemPlotImplI()
{

}

CStemPlotImplI::~CStemPlotImplI()
{

}

void	CStemPlotImplI::CopySettings(const CStemPlotImplI *src)
{
	CStemPlotImpl::CopySettings(src);
	CStemHandler<CStemPlotImplI>::CopySettings(src);
}

void	CStemPlotImplI::CopyAll(const CStemPlotImplI *src)
{
	CStemPlotImpl::CopyAll(src);
	CStemHandler<CStemPlotImplI>::CopyAll(src);
}

void	CStemPlotImplI::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForStemPlotImplI);

	CStemPlotImpl::Serialize(ar);
	CStemHandler<CStemPlotImplI>::Serialize(ar);
}
