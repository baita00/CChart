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
#include <vector>
#include "../CChartNameSpace.h"
#include "../MyDeclares.h"

Declare_Namespace_CChart

#define WM_MOUSEWHEEL 0x020A
#define WHEEL_DELTA                     120
#define GET_WHEEL_DELTA_WPARAM(wParam)  ((short)HIWORD(wParam))
#define GET_KEYSTATE_WPARAM(wParam)     (LOWORD(wParam))

template<class HandlerT>
class	CRangeManageHandler
{
public:
	CRangeManageHandler();
	virtual	~CRangeManageHandler();

protected:
	std::vector<AxisStatus> m_vAS;
	//AxisStatus	*m_pAS;

	DECLARE_FIELD_BOOL_V(bool, MouseMoveDZOnly, b);

public:
	void		StoreAxisStatus();
	void		ResetAxisStatus();
	AxisStatus	GetAxisStatus(int nType);
	void		SetAxisStatus(const AxisStatus &as, int nType);
	bool		IsAxisStatusStored();
	//void		GetRZFactor(double &xFact, double &yFact);

public:
	bool		LButtonDown( HDC hDC, POINT point, UINT ctrlKey );
	bool		LButtonUp( HDC hDC, POINT point, UINT ctrlKey );
	bool		LButtonDblClk( HDC hDC, POINT point, UINT ctrlKey );
	bool		MouseMove( HDC hDC, POINT point, UINT ctrlKey );
	bool		MouseLeave( HDC hDC, POINT point, UINT ctrlKey );
	bool		MouseWheel( HDC hDC, POINT point, UINT ctrlKey );
	bool		ContextMenu( HMENU hMenu, HDC hDC, POINT point );
	bool		KeyDown( HDC hDC, UINT key );
};

template<class HandlerT>
CRangeManageHandler<HandlerT>::CRangeManageHandler()
{
	HandlerT* pT = static_cast<HandlerT*>(this);

	this->m_bMouseMoveDZOnly = false;
}

template<class HandlerT>
CRangeManageHandler<HandlerT>::~CRangeManageHandler()
{
	HandlerT* pT = static_cast<HandlerT*>(this);
}

template<class HandlerT>
AxisStatus	CRangeManageHandler<HandlerT>::GetAxisStatus(int nType)
{
	HandlerT* pT = static_cast<HandlerT*>(this);
	/* [FIX M9] full XY status is stored by design; SetAxisStatus restores the
	   requested axis.  Mark nType intentionally unused. */
	(void)nType;
	AxisStatus as;

	double xRange[2], yRange[2];
	pT->GetPlot()->GetXRange(xRange);
	pT->GetPlot()->GetYRange(yRange);

	// [FIX CM9] Store the STORED preference, not the log-gated view.
	as.bXFloat = pT->GetPlot()->IsXFloatTicksPref();
	as.fxLow = xRange[0];
	as.fxHigh = xRange[1];
	as.nXTicks = pT->GetPlot()->GetXTickCount();//pT->GetPlot()->GetXMainAxis()->GetTickCount();
	as.nXMinorTicks = pT->GetPlot()->GetXMinorTickCount();//GetXMainAxis()->GetMinorTickCount();
	as.fXTickMin = pT->GetPlot()->GetXTickMin();
	as.fXTickMax = pT->GetPlot()->GetXTickMax();
	as.bxAutoR = pT->GetPlot()->IsXAutoRange();
	as.bxSet = pT->GetPlot()->IsXRangeSet();

	// [FIX CM9] Same for Y: ResetAxisStatus()/zoom-history pop writes
	// this field back with SetYFloatTicks().
	as.bYFloat = pT->GetPlot()->IsYFloatTicksPref();
	as.fyLow = yRange[0];
	as.fyHigh = yRange[1];
	as.nYTicks = pT->GetPlot()->GetYTickCount();//GetYMainAxis()->GetTickCount();
	as.nYMinorTicks = pT->GetPlot()->GetYMinorTickCount();//GetYMainAxis()->GetMinorTickCount();
	as.fYTickMin = pT->GetPlot()->GetYTickMin();
	as.fYTickMax = pT->GetPlot()->GetYTickMax();
	as.byAutoR = pT->GetPlot()->IsYAutoRange();
	as.bySet = pT->GetPlot()->IsYRangeSet();

	return as;
}

template<class HandlerT>
void	CRangeManageHandler<HandlerT>::SetAxisStatus(const AxisStatus &as, int nType)
{
	HandlerT* pT = static_cast<HandlerT*>(this);
	if(nType == kRangeManageX || nType == kRangeManageXY)
	{
		pT->GetPlot()->SetXFloatTicks(as.bXFloat);
		pT->GetPlot()->SetXRange(as.fxLow, as.fxHigh);
		pT->GetPlot()->SetXTickCount(as.nXTicks);//GetXMainAxis()->SetTickCount(ars.nXTicks);
		pT->GetPlot()->SetXMinorTickCount(as.nXMinorTicks);//GetXMainAxis()->SetMinorTickCount(ars.nXMinorTicks);
		pT->GetPlot()->SetXTickMin(as.fXTickMin);
		pT->GetPlot()->SetXTickMax(as.fXTickMax);
		pT->GetPlot()->SetXAutoRange(as.bxAutoR);
		pT->GetPlot()->SetXRangeSet(as.bxSet);//GetXMainAxis()->SetRangeSet(ars.bxSet);
	}
	if(nType == kRangeManageY || nType == kRangeManageXY)
	{
		pT->GetPlot()->SetYFloatTicks(as.bYFloat);
		pT->GetPlot()->SetYRange(as.fyLow, as.fyHigh);
		pT->GetPlot()->SetYTickCount(as.nYTicks);//GetYMainAxis()->SetTickCount(ars.nYTicks);
		pT->GetPlot()->SetYMinorTickCount(as.nYMinorTicks);//GetYMainAxis()->SetMinorTickCount(ars.nYMinorTicks);
		pT->GetPlot()->SetYTickMin(as.fYTickMin);
		pT->GetPlot()->SetYTickMax(as.fYTickMax);
		pT->GetPlot()->SetYAutoRange(as.byAutoR);
		pT->GetPlot()->SetYRangeSet(as.bySet);//GetYMainAxis()->SetRangeSet(ars.bySet);
	}
}

template<class HandlerT>
void	CRangeManageHandler<HandlerT>::StoreAxisStatus()
{
	HandlerT* pT = static_cast<HandlerT*>(this);
	if(!pT->GetPlot()->m_pAS)pT->GetPlot()->m_pAS = new AxisStatus;
	*pT->GetPlot()->m_pAS = GetAxisStatus(kRangeManageXY);
}

template<class HandlerT>
void	CRangeManageHandler<HandlerT>::ResetAxisStatus()
{
	HandlerT* pT = static_cast<HandlerT*>(this);
	if(!pT->GetPlot()->m_pAS)return;
	SetAxisStatus(*pT->GetPlot()->m_pAS, kRangeManageXY);
	delete pT->GetPlot()->m_pAS;
	pT->GetPlot()->m_pAS = 0;
	this->m_vAS.clear();
}

template<class HandlerT>
bool	CRangeManageHandler<HandlerT>::IsAxisStatusStored()
{
	HandlerT* pT = static_cast<HandlerT*>(this);
	return pT->GetPlot()->m_pAS != 0;
}

template<class HandlerT>
bool	CRangeManageHandler<HandlerT>::LButtonDown( HDC hDC, POINT point, UINT ctrlKey )
{
	HandlerT* pT = static_cast<HandlerT*>(this);

	if(pT->IsMsgHandled())return false;

	bool needUpdate = false;

	int region = pT->GetPlot()->RegionIdentify(hDC, point);
	int legend = pT->GetPlot()->LegendRegionIdentify(hDC, point);

	RECT plotRect = pT->GetPlot()->GetLastPlotRect();

	bool dragmode = pT->GetPlot()->IsRangeDragMode();
	bool zoommode = pT->GetPlot()->IsRangeZoomMode();

	if(pT->GetPlot()->IsDuiRepair())
	{
		SIZE offset = pT->GetPlot()->GetAdditionalCanvasOffset();
		OffsetRect(&plotRect, offset.cx, offset.cy);

		OffsetPoint(&point, offset.cx, offset.cy);
	}

	if(region == kXYRegionData && legend < 0)
	{
		if(dragmode)
		{
			ClientToScreen(WindowFromDC(hDC), (LPPOINT)&plotRect);
			ClientToScreen(WindowFromDC(hDC), (LPPOINT)&plotRect+1);
			ClipCursor(&plotRect);
			pT->GetPlot()->SetRangeDragging(true);
			pT->GetPlot()->m_ptOrigin = point;
			pT->GetPlot()->m_ptCurr = point;
			//pT->GetPlot()->GetLastPlotRange(m_fXRange, m_fYRange);
			pT->GetPlot()->GetLastPlotRange(pT->GetPlot()->m_fXRange, pT->GetPlot()->m_fYRange);
			//pT->SetMsgHandled(true);
		}
		else if(zoommode)
		{
			ClientToScreen(WindowFromDC(hDC), (LPPOINT)&plotRect);
			ClientToScreen(WindowFromDC(hDC), (LPPOINT)&plotRect+1);
			ClipCursor(&plotRect);
			pT->GetPlot()->SetRangeZoomming(true);
			pT->GetPlot()->m_ptOrigin = point;
			pT->GetPlot()->m_ptCurr = point;
			//pT->SetMsgHandled(true);
		}
	}

	return needUpdate;
}

template<class HandlerT>
bool	CRangeManageHandler<HandlerT>::LButtonUp( HDC hDC, POINT point, UINT ctrlKey )
{
	HandlerT* pT = static_cast<HandlerT*>(this);

	if(pT->IsMsgHandled())return false;
	
	bool needUpdate = false;

	bool dragmode = pT->GetPlot()->IsRangeDragMode();
	bool zoommode = pT->GetPlot()->IsRangeZoomMode();

	bool dragging = pT->GetPlot()->IsRangeDragging();
	bool zoomming = pT->GetPlot()->IsRangeZoomming();

	int	dragtype = pT->GetPlot()->GetRangeDragType();
	int	zoomtype = pT->GetPlot()->GetRangeZoomType();

	RECT plotRect = pT->GetPlot()->GetLastPlotRect();
	if(pT->GetPlot()->IsDuiRepair())
	{		
		SIZE offset = pT->GetPlot()->GetAdditionalCanvasOffset();
		OffsetPoint(&point, offset.cx, offset.cy);

		OffsetRect(&plotRect, offset.cx, offset.cy);
	}
	
	// Deal with range drag
	if(dragmode && dragging)
	{
		pT->GetPlot()->SetRangeDragging(false);
		pT->GetPlot()->m_ptCurr = point;

		double xRange[2], yRange[2];

#if	defined(_MSC_VER) && (_MSC_VER>=1300)	
		memcpy_s(xRange, 2*sizeof(double),pT->GetPlot()->m_fXRange, 2*sizeof(double));
		memcpy_s(yRange, 2*sizeof(double),pT->GetPlot()->m_fYRange, 2*sizeof(double));
#else
		memcpy(xRange,pT->GetPlot()->m_fXRange, 2*sizeof(double));
		memcpy(yRange,pT->GetPlot()->m_fYRange, 2*sizeof(double));
#endif

		double xrat, yrat;
		xrat = MyRange(xRange)/(Width(plotRect)!=0?Width(plotRect):1);
		yrat = MyRange(yRange)/(Height(plotRect)!=0?Height(plotRect):1);

		switch(dragtype)
		{
		case kRangeManageX:
			xRange[0] -= (pT->GetPlot()->m_ptCurr.x - pT->GetPlot()->m_ptOrigin.x)*xrat;
			xRange[1] -= (pT->GetPlot()->m_ptCurr.x - pT->GetPlot()->m_ptOrigin.x)*xrat;
			pT->GetPlot()->SetXAutoRange(false);
			pT->GetPlot()->SetXRange(xRange[0], xRange[1]);
			break;
		case kRangeManageY:
			yRange[0] += (pT->GetPlot()->m_ptCurr.y - pT->GetPlot()->m_ptOrigin.y)*yrat;
			yRange[1] += (pT->GetPlot()->m_ptCurr.y - pT->GetPlot()->m_ptOrigin.y)*yrat;
			pT->GetPlot()->SetYAutoRange(false);
			pT->GetPlot()->SetYRange(yRange[0], yRange[1]);
			break;
		default:
			xRange[0] -= (pT->GetPlot()->m_ptCurr.x - pT->GetPlot()->m_ptOrigin.x)*xrat;
			xRange[1] -= (pT->GetPlot()->m_ptCurr.x - pT->GetPlot()->m_ptOrigin.x)*xrat;
			pT->GetPlot()->SetXAutoRange(false);
			pT->GetPlot()->SetXRange(xRange[0], xRange[1]);
			yRange[0] += (pT->GetPlot()->m_ptCurr.y - pT->GetPlot()->m_ptOrigin.y)*yrat;
			yRange[1] += (pT->GetPlot()->m_ptCurr.y - pT->GetPlot()->m_ptOrigin.y)*yrat;
			pT->GetPlot()->SetYAutoRange(false);
			pT->GetPlot()->SetYRange(yRange[0], yRange[1]);
		}

		needUpdate = true;

		pT->SetMsgHandled(true);
	}
	else if(zoommode && zoomming)// Deal with range zoom
	{
		pT->GetPlot()->SetRangeZoomming(false);
		pT->GetPlot()->m_ptCurr = point;
		
		double dt0[2], dtn[2];
		if(pT->GetPlot()->IsDuiRepair())
		{		
			pT->GetPlot()->SetLastPlotRect(plotRect);
		}
		pT->GetPlot()->LPToData(&pT->GetPlot()->m_ptOrigin, dt0);
		pT->GetPlot()->LPToData(&pT->GetPlot()->m_ptCurr, dtn);
		if(pT->GetPlot()->IsDuiRepair())
		{		
			SIZE offset = pT->GetPlot()->GetAdditionalCanvasOffset();
			RECT rt = plotRect;
			OffsetRect(&rt, -offset.cx, -offset.cy);
			pT->GetPlot()->SetLastPlotRect(rt);
		}

		if(dt0[0] < dtn[0] && dt0[1] != dtn[1])
		{
			this->m_vAS.push_back(GetAxisStatus(zoomtype));
			if(zoomtype == kRangeManageX || zoomtype == kRangeManageXY)
			{
				/* [FIX CM9] A log axis ignores float ticks anyway; do not
				   overwrite the stored preference while zooming. */
				if(!pT->GetPlot()->IsXLogarithm())pT->GetPlot()->SetXFloatTicks(true);
				pT->GetPlot()->SetXAutoRange(false);
				pT->GetPlot()->SetXRange(dt0[0], dtn[0]);
			}
			if(zoomtype == kRangeManageY || zoomtype == kRangeManageXY)
			{
				/* [FIX CM9] A log axis ignores float ticks anyway; do not
				   overwrite the stored preference while zooming. */
				if(!pT->GetPlot()->IsYLogarithm())pT->GetPlot()->SetYFloatTicks(true);
				pT->GetPlot()->SetYAutoRange(false);
				pT->GetPlot()->SetYRange(min(dt0[1], dtn[1]), max(dt0[1], dtn[1]));
			}
		}
		else if(dt0[0] > dtn[0])
		{
			if(this->m_vAS.size()>0)
			{
				SetAxisStatus(this->m_vAS.back(), zoomtype);

				this->m_vAS.pop_back();
			}
		}
		
		needUpdate = true;

		pT->SetMsgHandled(true);
	}

	ClipCursor(NULL);

	return needUpdate;
}

template<class HandlerT>
bool	CRangeManageHandler<HandlerT>::LButtonDblClk( HDC hDC, POINT point, UINT ctrlKey )
{
	HandlerT* pT = static_cast<HandlerT*>(this);

	if(pT->IsMsgHandled())return false;
	
	bool needUpdate = false;
	
	return needUpdate;
}

template<class HandlerT>
bool	CRangeManageHandler<HandlerT>::MouseMove( HDC hDC, POINT point, UINT ctrlKey )
{
	HandlerT* pT = static_cast<HandlerT*>(this);

	if(pT->IsMsgHandled())return false;

	bool needUpdate = false;

	bool dragmode = pT->GetPlot()->IsRangeDragMode();
	bool zoommode = pT->GetPlot()->IsRangeZoomMode();
	
	bool dragging = pT->GetPlot()->IsRangeDragging();
	bool zoomming = pT->GetPlot()->IsRangeZoomming();
	
	int	dragtype = pT->GetPlot()->GetRangeDragType();
	int	zoomtype = pT->GetPlot()->GetRangeZoomType();

	if(pT->GetPlot()->IsDuiRepair())
	{
		SIZE offset = pT->GetPlot()->GetAdditionalCanvasOffset();
		OffsetPoint(&point, offset.cx, offset.cy);
	}
	
	if(dragmode && dragging)
	{
		POINT ptOld = pT->GetPlot()->m_ptCurr;
		pT->GetPlot()->m_ptCurr = point;
		
		double xRange[2], yRange[2];
		RECT plotRect;
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
		memcpy_s(xRange, 2*sizeof(double),pT->GetPlot()->m_fXRange, 2*sizeof(double));
		memcpy_s(yRange, 2*sizeof(double),pT->GetPlot()->m_fYRange, 2*sizeof(double));
#else
		memcpy(xRange,pT->GetPlot()->m_fXRange, 2*sizeof(double));
		memcpy(yRange,pT->GetPlot()->m_fYRange, 2*sizeof(double));
#endif
		plotRect = pT->GetPlot()->GetLastPlotRect();

		if(pT->GetPlot()->IsDuiRepair())
		{
			SIZE offset = pT->GetPlot()->GetAdditionalCanvasOffset();
			OffsetRect(&plotRect, offset.cx, offset.cy);
		}
		
		double xrat, yrat;
		xrat = (xRange[1] - xRange[0])/(plotRect.right!=plotRect.left?plotRect.right - plotRect.left:1);
		yrat = (yRange[1] - yRange[0])/(plotRect.bottom!=plotRect.top?plotRect.bottom - plotRect.top:1);
		
		switch(dragtype)
		{
		case kRangeManageX:
			xRange[0] -= (pT->GetPlot()->m_ptCurr.x - pT->GetPlot()->m_ptOrigin.x)*xrat;
			xRange[1] -= (pT->GetPlot()->m_ptCurr.x - pT->GetPlot()->m_ptOrigin.x)*xrat;
			pT->GetPlot()->SetXAutoRange(false);
			pT->GetPlot()->SetXRange(xRange[0], xRange[1]);
			break;
		case kRangeManageY:
			yRange[0] += (pT->GetPlot()->m_ptCurr.y - pT->GetPlot()->m_ptOrigin.y)*yrat;
			yRange[1] += (pT->GetPlot()->m_ptCurr.y - pT->GetPlot()->m_ptOrigin.y)*yrat;
			pT->GetPlot()->SetYAutoRange(false);
			pT->GetPlot()->SetYRange(yRange[0], yRange[1]);
			break;
		default:
			xRange[0] -= (pT->GetPlot()->m_ptCurr.x - pT->GetPlot()->m_ptOrigin.x)*xrat;
			xRange[1] -= (pT->GetPlot()->m_ptCurr.x - pT->GetPlot()->m_ptOrigin.x)*xrat;
			pT->GetPlot()->SetXAutoRange(false);
			pT->GetPlot()->SetXRange(xRange[0], xRange[1]);
			yRange[0] += (pT->GetPlot()->m_ptCurr.y - pT->GetPlot()->m_ptOrigin.y)*yrat;
			yRange[1] += (pT->GetPlot()->m_ptCurr.y - pT->GetPlot()->m_ptOrigin.y)*yrat;
			pT->GetPlot()->SetYAutoRange(false);
			pT->GetPlot()->SetYRange(yRange[0], yRange[1]);
		}
		if(pT->GetPlot()->IsUpdateDragImmediately())
		{
			needUpdate = true;
		}
		else
		{
			int nOldRop = SetROP2(hDC, R2_NOTXORPEN);
			HPEN hPen = CreatePen(PS_SOLID, 2, RGB(128, 128, 0));
			HPEN hOldPen = (HPEN) SelectObject(hDC, hPen);
			HBRUSH hBrush = (HBRUSH)GetStockObject(NULL_BRUSH);
			HBRUSH hOldBrush = (HBRUSH)SelectObject(hDC, hBrush);
		
			CGlobal::MyLock();
			MoveToEx(hDC, pT->GetPlot()->m_ptOrigin.x, pT->GetPlot()->m_ptOrigin.y, NULL);
			LineTo(hDC, ptOld.x, ptOld.y);
			MoveToEx(hDC, pT->GetPlot()->m_ptOrigin.x, pT->GetPlot()->m_ptOrigin.y, NULL);
			LineTo(hDC, pT->GetPlot()->m_ptCurr.x, pT->GetPlot()->m_ptCurr.y);
			CGlobal::MyUnlock();

			SelectObject(hDC, hOldPen);
			DeleteObject(hPen);
			SelectObject(hDC, hOldBrush);
			/* [FIX M4] NULL_BRUSH is a stock object - must not be deleted */
			
			SetROP2(hDC, nOldRop);
	
			needUpdate = false;
		}
		pT->SetMsgHandled(true);
	}
	else if(zoommode && zoomming)
	{
		int nOldRop = SetROP2(hDC, R2_NOTXORPEN);
		HPEN hPen = CreatePen(PS_SOLID, 2, RGB(128, 128, 0));
		HPEN hOldPen = (HPEN) SelectObject(hDC, hPen);
		HBRUSH hBrush = (HBRUSH)GetStockObject(NULL_BRUSH);
		HBRUSH hOldBrush = (HBRUSH)SelectObject(hDC, hBrush);
		
		CGlobal::MyLock();
		Rectangle(hDC, pT->GetPlot()->m_ptOrigin.x, pT->GetPlot()->m_ptOrigin.y, pT->GetPlot()->m_ptCurr.x+1, pT->GetPlot()->m_ptCurr.y+1);
		pT->GetPlot()->m_ptCurr = point;
		Rectangle(hDC, pT->GetPlot()->m_ptOrigin.x, pT->GetPlot()->m_ptOrigin.y, pT->GetPlot()->m_ptCurr.x+1, pT->GetPlot()->m_ptCurr.y+1);
		CGlobal::MyUnlock();
		
		SelectObject(hDC, hOldPen);
		DeleteObject(hPen);
		SelectObject(hDC, hOldBrush);
		/* [FIX M4b] NULL_BRUSH is a stock object - must not be deleted */
		
		SetROP2(hDC, nOldRop);
		
		needUpdate = false;
		pT->SetMsgHandled(true);
	}
	return needUpdate;
}

template<class HandlerT>
bool	CRangeManageHandler<HandlerT>::MouseLeave( HDC hDC, POINT point, UINT ctrlKey )
{
	HandlerT* pT = static_cast<HandlerT*>(this);

	return false;
}

template<class HandlerT>
bool	CRangeManageHandler<HandlerT>::MouseWheel( HDC hDC, POINT point, UINT ctrlKey )
{
	HandlerT* pT = static_cast<HandlerT*>(this);

	if(pT->IsMsgHandled())return false;
	
	bool needUpdate = false;
	bool directRet = false;

	if(pT->GetPlot()->IsDuiRepair())
	{
		SIZE offset = pT->GetPlot()->GetAdditionalCanvasOffset();
		OffsetPoint(&point, offset.cx, offset.cy);
	}
	
	int region = pT->GetPlot()->RegionIdentify(hDC, point);
	int legend = pT->GetPlot()->LegendRegionIdentify(hDC, point);
	
	bool dragmode = pT->GetPlot()->IsRangeDragMode();
	bool zoommode = pT->GetPlot()->IsRangeZoomMode();
	
	if(region == kXYRegionData && legend < 0)
	{
		if(zoommode && !pT->GetPlot()->IsRangeZoomming() && pT->GetPlot()->IsZoomScrollMode())
		{
			int		fwKeys = GET_KEYSTATE_WPARAM(ctrlKey);
			short	zDelta = GET_WHEEL_DELTA_WPARAM(ctrlKey);
			double	rat, center, width;
			if(pT->GetPlot()->GetRangeZoomType()==kRangeManageX || pT->GetPlot()->GetRangeZoomType()==kRangeManageXY)
			{
				double xRange[2];
				
				if(pT->GetPlot()->GetXScrollRatio()>0.0 && pT->GetPlot()->GetXScrollRatio()!=1.0)
				{
					rat = zDelta<0?pT->GetPlot()->GetXScrollRatio():1.0/pT->GetPlot()->GetXScrollRatio();
					//memcpy(xRange,pT->GetPlot()->m_fXRange, 2*sizeof(double));
					pT->GetPlot()->GetXRange(xRange);
					switch(pT->GetPlot()->GetXScrollCenterType())
					{
					case kZoomCenterLow:						
						xRange[1] = xRange[0] + MyRange(xRange)*rat;
						break;
					case kZoomCenterHigh:						
						xRange[0] = xRange[1] - MyRange(xRange)*rat;
						break;
					case kZoomCenterMiddle:
						center = (xRange[0] + xRange[1])/2.0;
						width = MyRange(xRange);
						xRange[0] = center - rat*width/2.0;
						xRange[1] = center + rat*width/2.0;
						break;
					case kZoomCenterMouse:
						pT->GetPlot()->LPToDataX(point.x, center);
						xRange[0] = center - (center - xRange[0])*rat;
						xRange[1] = center + (xRange[1] - center)*rat;
						break;
					case kZoomCenterData:
						center = pT->GetPlot()->GetXScrollCenterPos();
						xRange[0] = center - (center - xRange[0])*rat;
						xRange[1] = center + (xRange[1] - center)*rat;
						break;
					default:
						directRet = true;
					}

					if(!pT->GetPlot()->m_pAS)pT->GetPlot()->StoreAxisStatus();
					if(pT->GetPlot()->IsNoShrinkScroll() && pT->GetPlot()->m_pAS)
					{
						if(xRange[0]<pT->GetPlot()->m_pAS->fxLow)xRange[0]=pT->GetPlot()->m_pAS->fxLow;
						if(xRange[1]>pT->GetPlot()->m_pAS->fxHigh)xRange[1]=pT->GetPlot()->m_pAS->fxHigh;
					}
					/* [FIX CM9] A log axis ignores float ticks anyway; do not
					   overwrite the stored preference while zooming. */
					if(!pT->GetPlot()->IsXLogarithm())pT->GetPlot()->SetXFloatTicks(true);
					pT->GetPlot()->SetXAutoRange(false);
					pT->GetPlot()->SetXRange(xRange[0], xRange[1]);
					needUpdate = true;
				}
			}

			if(pT->GetPlot()->GetRangeZoomType()==kRangeManageY || pT->GetPlot()->GetRangeZoomType()==kRangeManageXY)
			{
				double yRange[2];
				
				if(pT->GetPlot()->GetYScrollRatio()>0.0 && pT->GetPlot()->GetYScrollRatio()!=1.0)
				{
					rat = zDelta<0?pT->GetPlot()->GetYScrollRatio():1.0/pT->GetPlot()->GetYScrollRatio();
					//memcpy(yRange,pT->GetPlot()->m_fYRange, 2*sizeof(double));
					pT->GetPlot()->GetYRange(yRange);
					switch(pT->GetPlot()->GetYScrollCenterType())
					{
					case kZoomCenterLow:						
						yRange[1] = yRange[0] + MyRange(yRange)*rat;
						break;
					case kZoomCenterHigh:						
						yRange[0] = yRange[1] - MyRange(yRange)*rat;
						break;
					case kZoomCenterMiddle:
						center = (yRange[0] + yRange[1])/2.0;
						width = MyRange(yRange);
						yRange[0] = center - rat*width/2.0;
						yRange[1] = center + rat*width/2.0;
						break;
					case kZoomCenterMouse:
						pT->GetPlot()->LPToDataY(point.y, center);
						yRange[0] = center - (center - yRange[0])*rat;
						yRange[1] = center + (yRange[1] - center)*rat;
						break;
					case kZoomCenterData:
						center = pT->GetPlot()->GetYScrollCenterPos();
						yRange[0] = center - (center - yRange[0])*rat;
						yRange[1] = center + (yRange[1] - center)*rat;
						break;
					default:
						directRet = true;
					}
					if(pT->GetPlot()->IsNoShrinkScroll() && pT->GetPlot()->m_pAS)
					{
						if(yRange[0]<pT->GetPlot()->m_pAS->fyLow)yRange[0]=pT->GetPlot()->m_pAS->fyLow;
						if(yRange[1]>pT->GetPlot()->m_pAS->fyHigh)yRange[1]=pT->GetPlot()->m_pAS->fyHigh;
					}
					/* [FIX CM9] A log axis ignores float ticks anyway; do not
					   overwrite the stored preference while zooming. */
					if(!pT->GetPlot()->IsYLogarithm())pT->GetPlot()->SetYFloatTicks(true);
					pT->GetPlot()->SetYAutoRange(false);
					pT->GetPlot()->SetYRange(yRange[0], yRange[1]);
					needUpdate = true;
				}
			}
		}
	}
	
	if(directRet)return false;
	return needUpdate;
}

template<class HandlerT>
bool	CRangeManageHandler<HandlerT>::ContextMenu( HMENU hMenu, HDC hDC, POINT point )
{
	HandlerT* pT = static_cast<HandlerT*>(this);

	return false;
}

template<class HandlerT>
bool	CRangeManageHandler<HandlerT>::KeyDown( HDC hDC, UINT key )
{
	HandlerT* pT = static_cast<HandlerT*>(this);

	bool needUpdate = false;
	switch(key)
	{
	case VK_F1:
		if(::GetKeyState(VK_CONTROL)<0)
		{
			pT->GetPlot()->SetRangeZoomMode(!pT->GetPlot()->IsRangeZoomMode());
		}
		needUpdate = true;
		break;
	case VK_F2:
		if(::GetKeyState(VK_CONTROL)<0)
		{
			pT->GetPlot()->SetRangeDragMode(!pT->GetPlot()->IsRangeDragMode());
		}
		needUpdate = true;
		break;
	case VK_F3:
		if(::GetKeyState(VK_CONTROL)<0)
		{
			pT->GetPlot()->SetDZMode(!pT->GetPlot()->IsDZMode());
		}
		needUpdate = true;
		break;
	case VK_ESCAPE:
		if(pT->GetPlot()->IsRangeZoomMode())
		{
			pT->GetPlot()->SetRangeZoomMode(false);
			needUpdate = true;
		}
		if(pT->GetPlot()->IsRangeDragMode())
		{
			pT->GetPlot()->SetRangeDragMode(false);
			needUpdate = true;
		}
		break;
	default:
		needUpdate = false;
	}
	
	return needUpdate;
	/* [FIX M5] removed unreachable `return false` */
}

Declare_Namespace_End