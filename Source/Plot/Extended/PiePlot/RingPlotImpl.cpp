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

#include "RingPlotImpl.h"

using namespace NsCChart;

CRingPlotImpl::CRingPlotImpl()
{
	m_bShadowing = false;
	m_b3DStyle = false;
}

CRingPlotImpl::~CRingPlotImpl()
{

}

void	CRingPlotImpl::CopySettings(const CRingPlotImpl *src)
{
	CRingPlot::CopySettings(src);
	CPiePlotImpl::CopySettings(src);
}

void	CRingPlotImpl::CopyAll(const CRingPlotImpl *src)
{
	CRingPlot::CopyAll(src);
	CPiePlotImpl::CopyAll(src);
}

void	CRingPlotImpl::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForRingPlotImpl);

	CRingPlot::Serialize(ar);
	CPiePlotImpl::Serialize(ar);
}

void	CRingPlotImpl::DrawPieAreas( HDC hDC, const RECT &plotRect, double ctx, double cty, double a, double b, double total )
{
	int saveDC = SaveDC(hDC);
	
	HRGN hRgn, hR1, hR2;
	hRgn = CreateEllipticRgn(0, 0, 1, 1);
	hR1 = CreateRectRgn( plotRect.left, plotRect.top, plotRect.right, plotRect.bottom );
	hR2 = CreateEllipticRgn(int(ctx-a*m_fInnerRatio), int(cty-b*m_fInnerRatio), int(ctx+a*m_fInnerRatio), int(cty+b*m_fInnerRatio));
	CombineRgn(hRgn, hR1, hR2, RGN_DIFF);
	
	SelectObject(hDC,hRgn);
	
	CPiePlotImpl::DrawPieAreas(hDC, plotRect, ctx, cty, a, b, total);

	RestoreDC(hDC, saveDC );
	
	DeleteObject(hRgn);
	DeleteObject(hR1);
	DeleteObject(hR2);
}

HRGN	CRingPlotImpl::GetPieRegion( int which, HDC hDC, const RECT &plotRect, double ctx, double cty, double a1, double b1, double curr, double ratio )
{
	HRGN hRgn = CPiePlotImpl::GetPieRegion(which, hDC, plotRect, ctx, cty, a1, b1, curr, ratio);
	if(!hRgn)return hRgn;

	// [FIX] Exclude the inner hole so hit-testing matches DrawPieAreas.
	// DrawPieAreas uses the unscaled a,b; recover them from the per-pie scaled a1,b1.
	double s1 = GetPieScale(which);
	if(s1 <= 0.0 || s1 > 1.0)s1 = 1.0;
	double a = a1 / s1;
	double b = b1 / s1;

	POINT pt = {(long)ctx, (long)cty};
	DPtoLP(hDC, &pt, 1);

	HRGN hInner = CreateEllipticRgn(int(pt.x - a*m_fInnerRatio), int(pt.y - b*m_fInnerRatio),
									int(pt.x + a*m_fInnerRatio), int(pt.y + b*m_fInnerRatio));
	CombineRgn(hRgn, hRgn, hInner, RGN_DIFF);
	DeleteObject(hInner);
	return hRgn;
}

CRingPlotImplI::CRingPlotImplI()
{

}

CRingPlotImplI::~CRingPlotImplI()
{

}

void	CRingPlotImplI::CopySettings(const CRingPlotImplI *src)
{
	CRingPlotImpl::CopySettings(src);
	CPieHandler<CRingPlotImplI>::CopySettings(src);
}

void	CRingPlotImplI::CopyAll(const CRingPlotImplI *src)
{
	CRingPlotImpl::CopyAll(src);
	CPieHandler<CRingPlotImplI>::CopyAll(src);
}
