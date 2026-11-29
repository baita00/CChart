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
#include "../../Basic/Renderring/RenderActions.h"	/* [DX-P6B-include] */
using NsCChart::LineToGuarded;	/* [DX-P6B-include] */
using NsCChart::PolylineGuarded;	/* [DX-P6B-include] */
using NsCChart::PieGuarded;	/* [DX-P6B-include] */
#include "PiePlotImpl.h"
#include "../../Basic/MyConst.h"
#include "../../Basic/MyMemDC.h"

using namespace NsCChart;

CPiePlotImpl::CPiePlotImpl()
{
	m_sizeOffsetOrigin.cx = 0;
	m_sizeOffsetOrigin.cy = 0;
	ResetApperance();
	SetLegendColorRect(true);
	SetLegendShow(false);
}

CPiePlotImpl::~CPiePlotImpl()
{

}

void	CPiePlotImpl::CopySettings(const CPiePlotImpl *src)
{
	CPiePlot::CopySettings(src);
	CXYPlotImpl::CopySettings(src);
	m_sizeOffsetOrigin = src->m_sizeOffsetOrigin;
}

void	CPiePlotImpl::CopyAll(const CPiePlotImpl *src)
{
	CPiePlot::CopyAll(src);
	CXYPlotImpl::CopyAll(src);
	m_sizeOffsetOrigin = src->m_sizeOffsetOrigin;
}

void	CPiePlotImpl::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForPiePlotImpl);
	CPiePlot::Serialize(ar);
	CXYPlotImpl::Serialize(ar);
	DECLARE_SERIAL_MEMBER(OffsetOrigin, size);
}

void	CPiePlotImpl::ResetApperance()
{
	m_vpPlotData.clear();

	for(int i=0; i<GetAxesCount(); ++i)
	{
		CAxisImpl *axis=0;
		axis=GetAxis(i);
		if(axis)axis->SetVisible(false);
	}
}

int		CPiePlotImpl::AddPie(double val)
{
	tstring strTitle = CGlobal::GetStrUntitle();
	if(CGlobal::m_nLangurage == kLangEnglish)
	{
		replace_all(strTitle, _TEXT("Untitled"), _TEXT("Pie"));
	}
	else
	{
		replace_all(strTitle, _TEXT("未命名"), _TEXT("饼"));
	}
	int nIndex = GetPlotDataCount();
	tostringstream ostr;
	ostr<<nIndex+1;
	strTitle += ostr.str();

	return AddPie(val, CLR_INVALID, strTitle, 1.0); // [NOTE] CLR_INVALID keeps auto palette color
}

int		CPiePlotImpl::AddPie(double val, COLORREF color, const tstring &title, double scale)
{
	if(val <= 0.0) return -1;

	if(GetPlotDataCount() >= m_nMaxPies) return -1;

	if(scale<0.0 || scale>1.0)scale=1.0;
	
 	MyVData2D vData;
	DataPoint2D dp;
	dp.val[0] = 0.0;
	dp.val[1] = val;
	vData.push_back( dp );

	int dataID = AddData(vData);
	SetDataTitle(dataID, title);
	SetPieScale(scale, GetIndex(dataID));
	if(color != CLR_INVALID)
	{
		SetAutoColor(dataID, false);
		SetDataColor(dataID, color);
	}
	return dataID;
}

int		CPiePlotImpl::AddPies(double *val, int nLen)
{
	if(!val || nLen<=0)return -1;
	for(int i=0; i<nLen; ++i)
	{
		if(AddPie(val[i])<0)
		{
			return -1; // [FIX M4] fail-stop: keep the pies already added
		}
	}
	return nLen;
}

void	CPiePlotImpl::SetAbsPieTitle(int which, tstring title)
{
	if(which>=0 && which<GetPlotDataCount())
	{
		GetAbsPlotData(which)->SetTitle(title);
	}
}
void	CPiePlotImpl::SetPieTitle(int dataID, tstring title)
{
	int which = GetIndex(dataID);
	if(which<0)return;

	GetAbsPlotData(which)->SetTitle(title);
}
tstring	CPiePlotImpl::GetAbsPieTitle(int which)
{
	if(which>=0 && which<GetPlotDataCount())
		return GetAbsPlotData(which)->GetTitle();
	else
		return _TEXT("");
}
tstring	CPiePlotImpl::GetPieTitle(int dataID)
{
	int which = GetIndex(dataID);
	if(which<0)return _TEXT("");

	return GetAbsPlotData(which)->GetTitle();
}

void	CPiePlotImpl::SetAbsPieAppendix(int which, tstring appendix)
{
	if(which>=0 && which<GetPlotDataCount())
	{
		GetAbsPlotData(which)->SetYUnit(appendix);
	}
}
void	CPiePlotImpl::SetPieAppendix(int dataID, tstring appendix)
{
	int which = GetIndex(dataID);
	if(which<0)return;
	
	GetAbsPlotData(which)->SetYUnit(appendix);
}
tstring	CPiePlotImpl::GetAbsPieAppendix(int which)
{
	if(which>=0 && which<GetPlotDataCount())
		return GetAbsPlotData(which)->GetYUnit();
	else
		return _TEXT("");
}
tstring	CPiePlotImpl::GetPieAppendix(int dataID)
{
	int which = GetIndex(dataID);
	if(which<0)return _TEXT("");
	
	return GetAbsPlotData(which)->GetYUnit();
}

void	CPiePlotImpl::GetPlotRange(double *xRange, double *yRange)
{
	if(xRange){xRange[0]=0.0;xRange[1]=1.0;} // [FIX M7] fill output params
	if(yRange){yRange[0]=0.0;yRange[1]=1.0;}
	SetXRange(0.0,1.0);
	SetXTickCount(3);
	SetYRange(0.0,1.0);
	SetYTickCount(3);

	int i;
	for(i=0; i<(int)m_vpAxis.size(); ++i)
	{
		m_vpAxis[i]->SetTickLabelShow(false);
	}
}

void	CPiePlotImpl::FinalDraw( HDC hDC, const RECT &destRect )
{
	if(!hDC)
	{
		CGlobal::SetLastError(_TEXT("Drawing HDC is null."));
		return;
	}

	//if there is no data, doing nothing
	if(GetPlotDataCount()<=0)
	{
		DrawDefScreen(hDC, destRect);
		return;
	}

	//int nOldMapmode = SetMapMode(hDC, MM_TEXT);
	CGlobal::MyLock();

	Declare_MemDC(hDC, hdc);

	double xRange[2], yRange[2];
	GetPlotRange(xRange, yRange);

	// Draw basics
	CPlotImpl::FinalDraw(hdc,destRect);
	// Draw Pies
	DrawPies( hdc );

	DrawLegend(hdc);

	//SetMapMode(hDC, nOldMapmode);

	CGlobal::MyUnlock();
}

void	CPiePlotImpl::DrawPiesBasic(HDC hDC, const RECT &plotRect, double ctx, double cty, double a, double b, double total)
{
	HPEN hPen,hOldPen;
	HBRUSH hBrush,hOldBrush;
	hPen = CreatePen(m_nLineStyle, m_nLineSize, m_crLineColor);
	hOldPen = (HPEN)SelectObject(hDC, hPen);

	int i;
	double ratio;
	double a1,b1,s1;
	double curr;

	
	if(m_bShadowing || m_b3DStyle)
	{
		hBrush = CreateSolidBrush( m_crShadowColor );
		hOldBrush = (HBRUSH)SelectObject(hDC, hBrush);
		double ctx1,cty1,ctx2,cty2;
		ctx1 = ctx - 2 * m_n3DHalfLength * cos( m_f3DAngle * myPi /180.0);
		cty1 = cty + 2 * m_n3DHalfLength * sin( m_f3DAngle * myPi /180.0) * b / a;
		Ellipse(hDC, int(ctx1-a), int(cty1-b), int(ctx1+a), int(cty1+b));
		ctx2 = ctx;// + m_nShadowHalfLength * cos( m_fShadowAngle * myPi /180.0);
		cty2 = cty;// - m_nShadowHalfLength * sin( m_fShadowAngle * myPi /180.0) * b / a;
		Ellipse(hDC, int(ctx2-a), int(cty2-b), int(ctx2+a), int(cty2+b));
		SelectObject(hDC, hOldBrush);
		DeleteObject(hBrush);

		if(m_b3DStyle)
		{
			
			// Draw bottom pie
			curr= m_fStartAngle/360.0;
			for(i=0; i<GetPlotDataCount(); ++i)
			{
				hBrush = CreateSolidBrush(GetPlotColor(GetDataID(i)));
				hOldBrush = (HBRUSH)SelectObject(hDC, hBrush);

				s1 = GetPieScale(i);
				a1 = a * s1;
				b1 = b * s1;
				
				ratio = GetRatio2(i, total);
				if(ratio > 0.0)
				{
					if(!PieGuarded(hDC, int(ctx1-a1), int(cty1-b1), int(ctx1+a1), int(cty1+b1),
						int(ctx1+a1*cos(curr*2.0*myPi)), int(cty1-b1*sin(curr*2.0*myPi)),
						int(ctx1+a1*cos((curr+ratio)*2.0*myPi)), int(cty1-b1*sin((curr+ratio)*2.0*myPi)))) Pie(hDC, int(ctx1-a1), int(cty1-b1), int(ctx1+a1), int(cty1+b1),
						int(ctx1+a1*cos(curr*2.0*myPi)), int(cty1-b1*sin(curr*2.0*myPi)),
						int(ctx1+a1*cos((curr+ratio)*2.0*myPi)), int(cty1-b1*sin((curr+ratio)*2.0*myPi))) /* [DX-P6B-pie] */;
				}
				else
				{
					if(!PieGuarded(hDC, int(ctx1-a1), int(cty1-b1), int(ctx1+a1), int(cty1+b1),
						int(ctx1+a1*cos((curr+ratio)*2.0*myPi)), int(cty1-b1*sin((curr+ratio)*2.0*myPi)),
						int(ctx1+a1*cos(curr*2.0*myPi)), int(cty1-b1*sin(curr*2.0*myPi)))) Pie(hDC, int(ctx1-a1), int(cty1-b1), int(ctx1+a1), int(cty1+b1),
						int(ctx1+a1*cos((curr+ratio)*2.0*myPi)), int(cty1-b1*sin((curr+ratio)*2.0*myPi)),
						int(ctx1+a1*cos(curr*2.0*myPi)), int(cty1-b1*sin(curr*2.0*myPi))) /* [DX-P6B-pie] */;
				}
				
				SelectObject(hDC, hOldBrush);
				DeleteObject(hBrush);
				
				curr += ratio;
			}
			// repair the edge
			curr= m_fStartAngle/360.0;
			for(i=0; i<GetPlotDataCount(); ++i)
			{
				hBrush = CreateSolidBrush(GetPlotColor(GetDataID(i)));
				hOldBrush = (HBRUSH)SelectObject(hDC, hBrush);
				
				POINT	pt[4];
				
				s1 = GetPieScale(i);
				a1 = a * s1;
				b1 = b * s1;
				
				ratio = GetRatio2(i, total);
				if(ratio > 0.0)
				{
					pt[0].x = int(ctx1+a1*cos(curr*2.0*myPi));
					pt[0].y = int(cty1-b1*sin(curr*2.0*myPi));
					pt[1].x = int(ctx1+a1*cos((curr+ratio)*2.0*myPi));
					pt[1].y = int(cty1-b1*sin((curr+ratio)*2.0*myPi));
					pt[2].x = int(ctx2+a1*cos((curr+ratio)*2.0*myPi));
					pt[2].y = int(cty2-b1*sin((curr+ratio)*2.0*myPi));
					pt[3].x = int(ctx2+a1*cos(curr*2.0*myPi));
					pt[3].y = int(cty2-b1*sin(curr*2.0*myPi));
				}
				else
				{
					pt[0].x = int(ctx1+a1*cos((curr+ratio)*2.0*myPi));
					pt[0].y = int(cty1-b1*sin((curr+ratio)*2.0*myPi));
					pt[1].x = int(ctx1+a1*cos(curr*2.0*myPi));
					pt[1].y = int(cty1-b1*sin(curr*2.0*myPi));
					pt[2].x = int(ctx2+a1*cos(curr*2.0*myPi));
					pt[2].y = int(cty2-b1*sin(curr*2.0*myPi));
					pt[3].x = int(ctx2+a1*cos((curr+ratio)*2.0*myPi));
					pt[3].y = int(cty2-b1*sin((curr+ratio)*2.0*myPi));
				}

				BeginPath(hDC);
				MoveToEx(hDC, pt[0].x, pt[0].y, NULL);
				SetArcDirection(hDC, AD_COUNTERCLOCKWISE);
				ArcTo(hDC,int(ctx1-a1), int(cty1-b1), int(ctx1+a1), int(cty1+b1), 
					pt[0].x, pt[0].y, pt[1].x, pt[1].y);
				LineTo(hDC, pt[2].x, pt[2].y);
				SetArcDirection(hDC, AD_CLOCKWISE);
				ArcTo(hDC,int(ctx2-a1), int(cty2-b1), int(ctx2+a1), int(cty2+b1),
					pt[2].x, pt[2].y, pt[3].x, pt[3].y);
				EndPath(hDC);
				StrokeAndFillPath(hDC);
				
				//restore
				SetArcDirection(hDC, AD_COUNTERCLOCKWISE);
				
				SelectObject(hDC, hOldBrush);
				DeleteObject(hBrush);
				
				curr += ratio;
			}
		}
		else if(m_bShadowing)
		{
			BeginPath(hDC);
			double TAngle1,TAngle2;
			TAngle1 = (m_f3DAngle + 90.0) * myPi /180.0;
			TAngle2 = (m_f3DAngle + 270.0) * myPi /180.0;
			
			MoveToEx(hDC, int( ctx1 + a * cos( TAngle2 ) ), int( cty1 - b * sin( TAngle2 ) ), NULL );
			LineTo(hDC, int( ctx2 + a * cos( TAngle2 ) ), int( cty2 - b * sin( TAngle2 ) ) );
			ArcTo(hDC, int (ctx2-a ), int( cty2-b ), int( ctx2+a ), int( cty2+b ), int( ctx2 + a * cos( TAngle2 ) ), int(cty2 - b * sin( TAngle2 ) ), int( ctx2 + a * cos( TAngle1 ) ), int (cty2 - b * sin( TAngle1 ) ) );
			LineTo(hDC, int( ctx1 + a * cos( TAngle1 ) ), int( cty1 - b * sin( TAngle1 ) ) );
			ArcTo(hDC, int( ctx1-a ), int( cty1-b ), int( ctx1+a ), int( cty1+b ), int( ctx1 + a * cos( TAngle1 ) ), int( cty1 - b * sin( TAngle1 ) ), int( ctx1 + a * cos( TAngle2 ) ), int( cty1 - b * sin( TAngle2 ) ) );
			LineTo(hDC, int( ctx1 + a * cos( TAngle2 ) ), int( cty1 - b * sin( TAngle2 ) ) );
			
			EndPath(hDC);
			StrokeAndFillPath(hDC);
		}
	}
	else
	{
// 		hBrush = (HBRUSH)GetStockObject(NULL_BRUSH);
// 		hOldBrush = (HBRUSH)SelectObject(hDC, hBrush);
// 		Ellipse(hDC, int(ctx-a), int(cty-b), int(ctx+a), int(cty+b));
// 		
// 		SelectObject(hDC, hOldBrush);
// 		DeleteObject(hBrush);
	}

	SelectObject(hDC, hOldPen);
	DeleteObject(hPen);
}

void	CPiePlotImpl::DrawPies( HDC hDC )
{
	double ctx, cty, a, b, total;

	RECT plotRect = GetLastPlotRect();

	if(!GetFreqPara(plotRect, ctx, cty, a, b, total))
		return;

	DrawPiesBasic(hDC, plotRect, ctx, cty, a, b, total);

	SetPlotColors();
	DrawPieAreas(hDC, plotRect, ctx, cty, a, b, total);
	DrawPieTitles(hDC, plotRect, ctx, cty, a, b, total);

}

void	CPiePlotImpl::DrawPieAreas(HDC hDC, const RECT &plotRect, double ctx, double cty, double a, double b, double total )
{
	double curr;
	double ratio;
	// Draw top pie
	curr= m_fStartAngle/360.0;
	for(int i=0; i<GetPlotDataCount(); ++i)
	{
		DrawSinglePie(hDC, plotRect, i, ctx, cty, a, b, total, curr, ratio);
		curr += ratio;
	}
}

void	CPiePlotImpl::DrawPieTitles(HDC hDC, const RECT &plotRect, double ctx, double cty, double a, double b, double total )
{
	double curr= m_fStartAngle/360.0;
	double ratio;
	// Draw top pie
	if(m_bPieTitleShow || m_bPieInfoShow)
	{
		curr = m_fStartAngle/360.0;
		
		for(int i=0; i<GetPlotDataCount(); ++i)
		{
			DrawSingleTit(hDC, plotRect, i, ctx, cty, a, b, total, curr, ratio);
			curr += ratio;
		}
	}
}

void	CPiePlotImpl::DrawSinglePie(HDC hDC, const RECT &plotRect, int i, double ctx, double cty, double a, double b, double total, double curr, double &ratio)
{
	double a1,b1,s1;
	
	HBRUSH hBrush,hOldBrush;
	
	hBrush = CreateSolidBrush(GetPlotColor(GetDataID(i)));
	hOldBrush = (HBRUSH)SelectObject(hDC, hBrush);
	
	s1 = GetPieScale(i);
	a1 = a * s1;
	b1 = b * s1;
	
	ratio = GetRatio2(i, total);

	if(m_bSplit)
	{
		OffsetCenter(ctx, cty, a, b, s1, curr, ratio);
	}
	
	if(ratio > 0.0)
	{
		if(!PieGuarded(hDC, int(ctx-a1), int(cty-b1), int(ctx+a1), int(cty+b1),
			int(ctx+a1*cos(curr*2.0*myPi)), int(cty-b1*sin(curr*2.0*myPi)),
			int(ctx+a1*cos((curr+ratio)*2.0*myPi)), int(cty-b1*sin((curr+ratio)*2.0*myPi)))) Pie(hDC, int(ctx-a1), int(cty-b1), int(ctx+a1), int(cty+b1),
			int(ctx+a1*cos(curr*2.0*myPi)), int(cty-b1*sin(curr*2.0*myPi)),
			int(ctx+a1*cos((curr+ratio)*2.0*myPi)), int(cty-b1*sin((curr+ratio)*2.0*myPi))) /* [DX-P6B-pie] */;
	}
	else
	{
		if(!PieGuarded(hDC, int(ctx-a1), int(cty-b1), int(ctx+a1), int(cty+b1),
			int(ctx+a1*cos((curr+ratio)*2.0*myPi)), int(cty-b1*sin((curr+ratio)*2.0*myPi)),
			int(ctx+a1*cos(curr*2.0*myPi)), int(cty-b1*sin(curr*2.0*myPi)))) Pie(hDC, int(ctx-a1), int(cty-b1), int(ctx+a1), int(cty+b1),
			int(ctx+a1*cos((curr+ratio)*2.0*myPi)), int(cty-b1*sin((curr+ratio)*2.0*myPi)),
			int(ctx+a1*cos(curr*2.0*myPi)), int(cty-b1*sin(curr*2.0*myPi))) /* [DX-P6B-pie] */;
	}
	
	SelectObject(hDC, hOldBrush);
	DeleteObject(hBrush);
}

void	CPiePlotImpl::DrawSingleTit(HDC hDC, const RECT &plotRect, int i, double ctx, double cty, double a, double b, double total, double curr, double &ratio)
{
	int fontheight;
	int dataID = GetDataID(i);
	
	HPEN hPen,hOldPen;
	hPen = CreatePen(m_nLineStyle, m_nLineSize, m_crLineColor);
	hOldPen = (HPEN)SelectObject(hDC, hPen);
	
	double a1,b1,s1;
	
	s1 = GetPieScale(i);
	a1 = a * s1;
	b1 = b * s1;
	
	ratio = GetRatio2(i, total);

	if(m_bSplit)
	{
		OffsetCenter(ctx, cty, a, b, s1, curr, ratio);
	}
	
	RECT rect = GetPieTitleRect( hDC, plotRect, i, ctx, cty, a1, b1, curr, ratio, fontheight );
	if( IsRectEmpty(&rect) )
	{
		SelectObject(hDC, hOldPen);
		DeleteObject(hPen);
		return;
	}
	//if Lighted or selected
	if(IsLighted(dataID) || IsSelected(dataID))
	{
		SelectObject(hDC, hOldPen);
		DeleteObject(hPen);
		hPen = CreatePen(GetPlotLineStyle(dataID), GetPlotLineSize(dataID), GetPlotColor(dataID));
		hOldPen = (HPEN)SelectObject(hDC, hPen);
		if(!DrawRectFullGuarded(hDC, rect.left, rect.top, rect.right+1, rect.bottom+1)) Rectangle(hDC, rect.left, rect.top, rect.right+1, rect.bottom+1) /* [DX-P6D-rect] */;
	}
	//light or select ended
	
	// determine intersect
	LOGFONT logFont = m_lfPieTitleFont;
	logFont.lfHeight = fontheight;
	COLORREF fontColor = GetPlotColor(dataID);
	
	HRGN hRgnPie = GetPieRegion( i, hDC, plotRect, ctx, cty, a1, b1, curr, ratio );
	HRGN hRgnTitle = CreateRectRgn( rect.left, rect.top, rect.right, rect.bottom );
	HRGN hRgnIntersect = hRgnPie;
	
	int rgn_ret = CombineRgn(hRgnIntersect, hRgnPie, hRgnTitle, RGN_AND);
	
	DeleteObject(hRgnPie);
	DeleteObject(hRgnTitle);
	//DeleteObject(hRgnIntersect);
	if( rgn_ret == COMPLEXREGION || rgn_ret == SIMPLEREGION)
	{
		fontColor = RGB( 255-GetRValue(fontColor), 255-GetGValue(fontColor), 255-GetBValue(fontColor) );
	}
	// determine intersect ended
	
	DrawTextInRect( hDC, rect, GetRealTitle(i), &logFont, TRANSPARENT, fontColor );
	
	SelectObject(hDC, hOldPen);
	DeleteObject(hPen);	
}

bool	CPiePlotImpl::GetFreqPara( const RECT &plotRect, double &ctx, double &cty, double &a, double &b, double &total )
{
	total = GetPieTotal();
	if(total <= 0.0)return false;
	
	double scale = m_fScale;
	if(scale<=0.0 || scale>1.0)scale=1.0;
	
	double curr = m_fStartAngle/360.0;

	a = scale*abs(plotRect.right - plotRect.left)/2.0;
	b = scale*abs(plotRect.bottom - plotRect.top)/2.0;
	if(m_bCircleMode)a = b = min(a,b);
	if(a<=0.0 || b<=0.0)return false; // [FIX M5] guard degenerate plotRect
	ctx = (plotRect.right + plotRect.left)/2.0;
	cty = (plotRect.bottom + plotRect.top)/2.0;
	
	if(m_bShadowing || m_b3DStyle)
	{
		ctx += m_n3DHalfLength * cos( m_f3DAngle * myPi /180.0);
		cty -= m_n3DHalfLength * sin( m_f3DAngle * myPi /180.0) * b / a;
	}

	// add offset
	ctx += CPiePlot::m_sizeOffset.cx;
	cty += CPiePlot::m_sizeOffset.cy;
	if(ctx + a > plotRect.right)ctx = plotRect.right - a;
	if(ctx - a < plotRect.left)ctx = plotRect.left + a;
	if(cty + b > plotRect.bottom)cty = plotRect.bottom - b;
	if(cty - b < plotRect.top )cty = plotRect.top + b;
	if(m_bShadowing)
	{
		double ctx1, cty1;
		ctx1 = ctx - 2 * m_n3DHalfLength * cos( m_f3DAngle * myPi /180.0);
		cty1 = cty + 2 * m_n3DHalfLength * sin( m_f3DAngle * myPi /180.0) * b / a;
		if(ctx1 + a > plotRect.right)ctx -= ctx1 + a - plotRect.right;
		if(ctx1 - a < plotRect.left)ctx += plotRect.left -ctx1 + a;
		if(cty1 + b > plotRect.bottom)cty -= cty1 + b - plotRect.bottom;
		if(cty1 - b < plotRect.top )cty += plotRect.top -cty1 + b;
	}

	return true;
}

bool	CPiePlotImpl::GetFreqPara( const RECT &plotRect, int which, double &ctx, double &cty, double &a, double &b, double &a1, double &b1, double &curr, double &ratio, double &total )
{
	if(which < 0 || which >= GetPlotDataCount())return false;
	if(!GetFreqPara(plotRect, ctx, cty, a, b, total))return false;
	curr = m_fStartAngle/360.0;
	for( int i=0; i<which; ++i)
	{
		ratio = GetRatio2(i, total);
		curr += ratio;
	}

	ratio = GetRatio2(which, total);

	double s1 = GetPieScale(which);
	a1 = a * s1;
	b1 = b * s1;

	return true;
}

RECT	CPiePlotImpl::GetPieTitleRect( HDC hDC, const RECT &plotRect, int which, double ctx, double cty, double a1, double b1, double curr, double ratio, int &fontheight )
{
	RECT rect={0,0,0,0};
	if( which < 0 || which >= GetPlotDataCount() )
		return rect;

	POINT ptStart;
	double dx,dy;
	dx = a1*cos((curr+ratio/2.0)*2.0*myPi); // [FIX M1]
	dy = b1*sin((curr+ratio/2.0)*2.0*myPi);
	ptStart.x = long(ctx + dx);
	ptStart.y = long(cty - dy);

//	HFONT		hOldFont, hFont;
	LOGFONT		logFont = m_lfPieTitleFont;

	SIZE	tmSize = {0,0};
	bool	keepGoing = true;
	if( GetRealTitle(which).length()>0 )
	{
		// if the rect is too large, change the font size
		while( keepGoing == true )
		{
			MyGetTextExtentPoint( hDC, &logFont, GetRealTitle(which), DT_LEFT, &tmSize );
			if( (tmSize.cx > abs(plotRect.right - plotRect.left ) || tmSize.cy > abs(plotRect.bottom - plotRect.top)) && abs(logFont.lfHeight) > 4 )
			{
				if(logFont.lfHeight<0)logFont.lfHeight++; else logFont.lfHeight--; // [FIX M8] negative lfHeight = char height
			}
			else
			{
				keepGoing = false;
			}
		}

		// the initial position
		if( dx > 0.0 && dy > 0.0 )
		{
			rect.left = ptStart.x;
			rect.right = ptStart.x + tmSize.cx;
			rect.top = ptStart.y - tmSize.cy;
			rect.bottom = ptStart.y;
		}
		else if( dx <= 0.0 && dy > 0.0 )
		{
			rect.left = ptStart.x - tmSize.cx;
			rect.right = ptStart.x;
			rect.top = ptStart.y - tmSize.cy;
			rect.bottom = ptStart.y;
		}
		else if( dx <= 0.0 && dy <= 0.0 )
		{
			rect.left = ptStart.x - tmSize.cx;
			rect.right = ptStart.x;
			rect.top = ptStart.y;
			rect.bottom = ptStart.y + tmSize.cy;
		}
		else
		{
			rect.left = ptStart.x;
			rect.right = ptStart.x + tmSize.cx;
			rect.top = ptStart.y;
			rect.bottom = ptStart.y + tmSize.cy;
		}

		// Adding the offset
		OffsetRect(&rect, GetPieTitleOffset(which).cx, GetPieTitleOffset(which).cy);

		// Adjust the position
		if( rect.left < plotRect.left )
			OffsetRect(&rect, plotRect.left - rect.left, 0);
		if( rect.right > plotRect.right )
			OffsetRect(&rect, plotRect.right - rect.right, 0);
		if( rect.top < plotRect.top )
			OffsetRect(&rect, 0, plotRect.top - rect.top );
		if( rect.bottom > plotRect.bottom )
			OffsetRect(&rect, 0, plotRect.bottom - rect.bottom );
	}

	fontheight = logFont.lfHeight;

	return rect;
}


tstring	CPiePlotImpl::GetRealTitle(int which)
{
	tstring title = _TEXT("");
	if(which<0 || which>=GetPlotDataCount())return title;

	if(m_bPieTitleShow)
	{
		title += GetAbsDataTitle(which);
	}
	double ratio;
	tostringstream ostr;
	if(m_bPieInfoShow)
	{
		switch(m_nPieInfoType)
		{
		case kPieInfoRatio:
			ratio = GetRatio(which);
			ostr.precision(m_nPieTitleRatioPrecision);
			ostr<<_TEXT(" ")<<fabs(ratio)*100<<_TEXT("%");
			title += ostr.str();
			break;
		case kPieInfoValue:
			ostr<<_TEXT(" ")<<GetAbsData(which)[0].val[1];
			title += ostr.str();
			title += GetAbsPlotData(which)->GetYUnit();
			break;
		case kPieInfoValueAndRatio:
			ostr<<_TEXT(" ")<<GetAbsData(which)[0].val[1];
			ratio = GetRatio(which);
			ostr.precision(m_nPieTitleRatioPrecision);
			ostr<<_TEXT(", ")<<fabs(ratio)*100<<_TEXT("%");
			title += ostr.str();
			title += GetAbsPlotData(which)->GetYUnit();
			break;
		default:
			break;
		}
	}
	return title;
}

double CPiePlotImpl::GetPieTotal()
{
	double total = 0.0;
	for(int i=0; i<GetPlotDataCount(); ++i)
	{
		if(GetAbsData(i)[0].val[1] <= 0)return -1.0;
		total += GetAbsData(i)[0].val[1];
	}
	return total;
}

double	CPiePlotImpl::GetRatio(int which)
{
	double total = GetPieTotal();
	if(total <= 0.0)return -1.0;

	return GetAbsData(which)[0].val[1]/total;
}

double	CPiePlotImpl::GetRatio(int which, double total)
{
	if(total<=0.0)return -1.0;
	return GetAbsData(which)[0].val[1]/total;
}

double	CPiePlotImpl::GetRatio2(int which)
{
	double ratio = GetRatio(which);
	return m_bClockWise?(-ratio):ratio;
}

double	CPiePlotImpl::GetRatio2(int which, double total)
{
	double ratio = GetRatio(which, total);
	return m_bClockWise?(-ratio):ratio;
}

void	CPiePlotImpl::OffsetCenter(double &ctx, double &cty, double a, double b, double s1, double curr, double ratio)
{
	double angle = (curr+ratio/2.0)*2.0*myPi;

	double dx, dy;

	dx = (1.0-s1)*a*cos(angle);
	dy = (1.0-s1)*b*sin(angle);

	ctx += dx;
	cty -= dy;
}

RECT	CPiePlotImpl::GetPieTitleRect( HDC hDC, const RECT &plotRect, int which )
{
	RECT rect={0,0,0,0};
	if( which < 0 || which >= GetPlotDataCount() )
		return rect;

	double ctx, cty, a, b, a1, b1, curr, ratio, total;
	if(!GetFreqPara(plotRect, which, ctx, cty, a, b, a1, b1, curr, ratio, total))
		return rect;

	if(m_bSplit)
	{
		double s1 = GetPieScale(which);
		OffsetCenter(ctx, cty, a, b, s1, curr, ratio);
	}

	int fontheight;
	return GetPieTitleRect(hDC, plotRect,which, ctx, cty, a1, b1, curr, ratio, fontheight );
}

HRGN	CPiePlotImpl::GetPieRegion( int which, HDC hDC, const RECT &plotRect, double ctx, double cty, double a1, double b1, double curr, double ratio )
{
	// Pie region
	HBRUSH hBrush = (HBRUSH)GetStockObject(NULL_BRUSH),hOldBrush;
	hOldBrush = (HBRUSH)SelectObject(hDC, hBrush);
	HPEN hPen = (HPEN)GetStockObject(NULL_PEN), hOldPen;
	hOldPen = (HPEN)SelectObject(hDC, hPen);

	POINT pt={(long)ctx, (long)cty};
	DPtoLP(hDC, &pt, 1);
	ctx = pt.x;
	cty = pt.y;
		
	BeginPath(hDC);
	if(ratio > 0.0)
	{
		Pie( hDC, int(ctx-a1), int(cty-b1), int(ctx+a1), int(cty+b1),
			int(ctx+a1*cos(curr*2.0*myPi)), int(cty-b1*sin(curr*2.0*myPi)),
			int(ctx+a1*cos((curr+ratio)*2.0*myPi)),int( cty-b1*sin((curr+ratio)*2.0*myPi)));
	}
	else
	{
		Pie( hDC, int(ctx-a1), int(cty-b1), int(ctx+a1), int(cty+b1),
			int(ctx+a1*cos((curr+ratio)*2.0*myPi)), int(cty-b1*sin((curr+ratio)*2.0*myPi)),
			int(ctx+a1*cos(curr*2.0*myPi)), int(cty-b1*sin(curr*2.0*myPi) ));
	}
	EndPath(hDC);
	
	SelectObject(hDC, hOldBrush);
	SelectObject(hDC, hOldPen);
	// [FIX M3] NULL_BRUSH/NULL_PEN are stock objects: DeleteObject not needed (and not allowed)
	
	HRGN hRgn = PathToRegion(hDC);

	return hRgn;
}

bool	CPiePlotImpl::PtInPieArea( HDC hDC, POINT point, const RECT &plotRect )
{
	double scale = m_fScale;
	if(scale<=0.0 || scale>1.0)scale=1.0;

	double a,b,ctx,cty;
	double total;
	if(!GetFreqPara(plotRect, ctx, cty, a, b, total))return false;

	HRGN hRgn = CreateEllipticRgn(int(ctx-a), int(cty-b), int(ctx+a), int(cty+b));
	if( PtInRegion(hRgn, point.x, point.y) )
	{
		DeleteObject(hRgn);
		return true;
	}

	DeleteObject(hRgn);

	return false;
}

bool	CPiePlotImpl::PtInPieArea( int which, HDC hDC, POINT point, const RECT &plotRect, bool withTitle )
{
	double ctx, cty, a, b, a1, b1, curr, ratio, total;
	if(!GetFreqPara(plotRect, which, ctx, cty, a, b, a1, b1, curr, ratio, total))return false;

	if(m_bSplit)
	{
		double s1 = GetPieScale(which);
		OffsetCenter(ctx, cty, a, b, s1, curr, ratio);
	}

	if(PtInPieArea(which, hDC, point, plotRect, withTitle, ctx, cty, a1, b1, curr, ratio ))
		return true;
	return false;
}

bool	CPiePlotImpl::PtInPieArea( int which, HDC hDC, POINT point, const RECT &plotRect, bool withTitle, double ctx, double cty, double a1, double b1, double curr, double ratio )
{
	// Pie region
	HRGN hRgn = GetPieRegion( which, hDC, plotRect, ctx, cty, a1, b1, curr, ratio );
	
	if( PtInRegion(hRgn, point.x, point.y) )
	{
		DeleteObject(hRgn);
		return true;
	}

	DeleteObject(hRgn);

	// Title region
	if(withTitle)
	{
		int fontheight;
		RECT PieTitleRect = GetPieTitleRect( hDC, plotRect, which, ctx, cty, a1, b1, curr, ratio, fontheight );
		if( PtInRect( & PieTitleRect, point ) )
		{
			return true;
		}
	}
	
	return false;
}

bool	CPiePlotImpl::PtInPieTitleArea(  int which, HDC hDC, POINT point, const RECT &plotRect )
{
	RECT PieTitleRect = GetPieTitleRect( hDC, plotRect, which );
	if( PtInRect(&PieTitleRect, point) )return true;
	return false;
}

int		CPiePlotImpl::GetNearestPlotData( HDC hDC, POINT point )
{
	if(GetPlotDataCount()<=0)return -1;

	RECT plotRect = GetLastPlotRect( );

	int			i, nIdx=-1;

	// prepare begin
	double ratio;
	
	double scale = m_fScale;
	if(scale<=0.0 || scale>1.0)scale=1.0;
	
	double curr = m_fStartAngle/360.0;
	double a,b,ctx,cty;
	double total;
	if(!GetFreqPara(plotRect, ctx, cty, a, b, total))return -1;
	
	double a1,b1,s1;
	// prepare end
	double ctx1, cty1;

	// determine
	for(i=0; i<GetPlotDataCount(); ++i)
	{
		ctx1 = ctx;
		cty1 = cty;
		ratio = GetRatio2(i, total);

		// prepare begin
		s1 = GetPieScale(i);
		a1 = a * s1;
		b1 = b * s1;

		// prepare end

		if(m_bSplit)
		{
			OffsetCenter(ctx1, cty1, a, b, s1, curr, ratio);
		}

		if( PtInPieArea( i, hDC, point, plotRect, true, ctx1, cty1, a1, b1, curr, ratio ) )
		{
			nIdx = i;
			break;
		}

		curr += ratio;
	}

	if(nIdx==-1)
		return -1;
	else
		return GetDataID(nIdx);
}

bool	CPiePlotImpl::WriteToFile( tstring pathName )
{
	return CXYPlotImpl::WriteToFile(pathName);
}

bool	CPiePlotImpl::WriteToFile( int which, tstring pathName )
{
	return CXYPlotImpl::WriteToFile(which, pathName);
}

bool	CPiePlotImpl::WriteToBuff( tstring &buff )
{
	int i;
	tostringstream ostr;
	tstring str;

	buff = _TEXT("");
	for(i=0; i<GetPlotDataCount(); ++i)
	{
		if(GetAbsData(i).size()>0)
		{
			ostr.str(_TEXT(""));
			ostr<<i<<GetDataSeparator().c_str()<<GetAbsData(i)[0].val[1];
			str = ostr.str();
			buff += str;
			buff += _TEXT("\r\n");
		}
	}
	return true;
}

bool	CPiePlotImpl::ReadFromBuff( tstring buff )
{
	tstring sep = GetDataSeparator();
	if(sep.empty())sep = _TEXT(" ");

	tstring::size_type pos = 0;
	int nAdded = 0;
	while(pos < buff.length())
	{
		tstring::size_type eol = buff.find_first_of(_TEXT("\r\n"), pos);
		tstring line;
		if(eol == tstring::npos)
		{
			line = buff.substr(pos);
			pos = buff.length();
		}
		else
		{
			line = buff.substr(pos, eol - pos);
			pos = eol + 1;
			while(pos < buff.length() && (buff[pos] == _TEXT('\r') || buff[pos] == _TEXT('\n')))++pos;
		}
		if(line.empty())continue;

		tstring strVal = line;
		tstring::size_type p = line.find(sep);
		if(p != tstring::npos)strVal = line.substr(p + sep.length());

		double val = 0.0;
		tistringstream istr(strVal);
		if(!(istr >> val))continue;
		if(val <= 0.0)continue;
		if(AddPie(val) < 0)return false;
		++nAdded;
	}
	return nAdded > 0;
}

int		CPiePlotImpl::AddData( MyVData2D &vData )
{
	int dataID = CXYPlotImpl::AddData(vData);
	if(dataID>=0)
	{
		CPlotData<DataPoint2D> *plotdata = GetPlotData(dataID);
		if(!plotdata)return -1;
		CPieProp *pPP = new CPieProp;
		plotdata->SetExtProp(pPP);
		plotdata->m_fcnExtPropCopier = CExtPropCopier<CPieProp>::FcnCopier;
	}
	return dataID;
}


CPiePlotImplI::CPiePlotImplI()
{
	
}

CPiePlotImplI::~CPiePlotImplI()
{
	
}

void	CPiePlotImplI::CopySettings(const CPiePlotImplI *src)
{
	CPiePlotImpl::CopySettings(src);
	CPieHandler<CPiePlotImplI>::CopySettings(src);
}

void	CPiePlotImplI::CopyAll(const CPiePlotImplI *src)
{
	CPiePlotImpl::CopyAll(src);
	CPieHandler<CPiePlotImplI>::CopyAll(src);
}

void	CPiePlotImplI::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForPiePlotImplI);

	CPiePlotImpl::Serialize(ar);
	CPieHandler<CPiePlotImplI>::Serialize(ar);
}
