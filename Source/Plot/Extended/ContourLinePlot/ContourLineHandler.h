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
#include "../../Basic/XYHandler.h"

Declare_Namespace_CChart

template<class PlotImplT>
class	CContourLineHandler :	public CHandler,
								public CHandlerInteractive<PlotImplT>,
								public CTitleHandler<CContourLineHandler<PlotImplT> >,
								public CAxesHandler<CContourLineHandler<PlotImplT> >,
								public CDataHandler<CContourLineHandler<PlotImplT> >,
								public CLegendHandler<CContourLineHandler<PlotImplT> >,
								public CDefaultHandler<CContourLineHandler<PlotImplT> >
{
public:
	CContourLineHandler();
	virtual	~CContourLineHandler();

	void	CopySettings(const CContourLineHandler *src);
	void	CopyAll(const CContourLineHandler *src);
public:
	/* [FIX HD8] Do not redeclare m_nOldRegionLBD/MM: CHandler already
	   owns them.  Two copies made Copy/Serialize and drawing disagree. */
	PlotImplT			*GetPlot();

public:
	virtual bool		OnLButtonDown( HDC hDC, POINT point, UINT ctrlKey );
	virtual bool		OnLButtonUp( HDC hDC, POINT point, UINT ctrlKey );
	virtual bool		OnLButtonDblClk( HDC hDC, POINT point, UINT ctrlKey );
	virtual bool		OnMouseMove( HDC hDC, POINT point, UINT ctrlKey );
	virtual bool		OnMouseLeave( HDC hDC, POINT point, UINT ctrlKey );
	virtual bool		OnMouseWheel( HDC hDC, POINT point, UINT ctrlKey );
	virtual bool		OnContextMenu( HMENU hMenu, HDC hDC, POINT point );
	virtual bool		OnKeyDown( HDC hDC, UINT key );
};

template<class PlotImplT>
CContourLineHandler<PlotImplT>::CContourLineHandler()
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);

	this->m_nOldRegionLBD = -1;
	this->m_nOldRegionMM = -1;
}

template<class PlotImplT>
CContourLineHandler<PlotImplT>::~CContourLineHandler()
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
}

template<class PlotImplT>
void	CContourLineHandler<PlotImplT>::CopySettings(const CContourLineHandler *src)
{
	/* [FIX HD7] This custom override used to hide CHandler::CopySettings
	   entirely, so every React/ContextMenu/callback setting was lost. */
	CHandler::CopySettings(src);
	DECLARE_MEMBER_SET(OldRegionLBD, n);
	DECLARE_MEMBER_SET(OldRegionMM, n);
}

template<class PlotImplT>
void	CContourLineHandler<PlotImplT>::CopyAll(const CContourLineHandler *src)
{
	CopySettings(src);
}

template<class PlotImplT>
PlotImplT	*CContourLineHandler<PlotImplT>::GetPlot()
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
	return pT;
}

template<class PlotImplT>
bool	CContourLineHandler<PlotImplT>::OnLButtonDown( HDC hDC, POINT point, UINT ctrlKey )
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);

	if(pT->IsVirtualMode())point = pT->ScaleVirtualPoint(point);

	if(pT->IsEmpty()) return false;
	if(!PtInRect(&pT->GetLastClientRect(), point))return false;

	SetMsgHandled(false);
	
	HWND hWnd = WindowFromDC(hDC);
	
	if(hWnd)
	{
		SetMyCapture(hWnd);
	}
	
	bool needUpdate = false;
	
	DPtoLP( hDC, &point, 1);

	bool bContinue = true;
	if(this->m_fcnPreLButtonDown)
	{
		needUpdate = (*this->m_fcnPreLButtonDown)(pT, hDC, point, ctrlKey, this->m_pParaPreLButtonDown, bContinue) || needUpdate;
		//if(bContinue)SetMsgHandled(false);
		if(!bContinue)return needUpdate;
	}
	needUpdate = pT->CTitleHandler<CContourLineHandler>::LButtonDown(hDC, point, ctrlKey) || needUpdate;
	needUpdate = pT->CAxesHandler<CContourLineHandler>::LButtonDown(hDC, point, ctrlKey) || needUpdate;
	needUpdate = pT->CDataHandler<CContourLineHandler>::LButtonDown(hDC, point, ctrlKey) || needUpdate;
	needUpdate = pT->CDefaultHandler<CContourLineHandler>::LButtonDown(hDC, point, ctrlKey) || needUpdate;

	int dataID = pT->GetDataIDByPoint(hDC, point);
	if(pT->IsMouseAddContour() && dataID<0)
	{
		double data[2];
		pT->LPToData(&point, data);
		pT->AddPlane( (pT->GetFieldFcn())(data[0], data[1], pT->GetFieldPara()) );
		pT->CreateContour();
		needUpdate = true;
	}
	if(this->m_fcnPostLButtonDown)
	{
		needUpdate = (*this->m_fcnPostLButtonDown)(pT, hDC, point, ctrlKey, this->m_pParaPostLButtonDown, bContinue) || needUpdate;
		if(bContinue)SetMsgHandled(false);
	}

	return needUpdate;
}

template<class PlotImplT>
bool	CContourLineHandler<PlotImplT>::OnLButtonUp( HDC hDC, POINT point, UINT ctrlKey )
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);

	SetMsgHandled(false);

	if(pT->IsVirtualMode())point = pT->ScaleVirtualPoint(point);

	bool	needUpdate = false;
	if(!PtInRect(&pT->GetLastClientRect(), point))
	{
		if(GetCapture())ReleaseCapture();
		ClipCursor(NULL);
		return false;
	}

	DPtoLP(hDC, &point, 1); //[FIX M10] hit test on device coords first (same as OnLButtonDown)

	bool bContinue = true;
	if(this->m_fcnPreLButtonUp)
	{
		needUpdate = (*this->m_fcnPreLButtonUp)(pT, hDC, point, ctrlKey, this->m_pParaPreLButtonUp, bContinue) || needUpdate;
		//if(bContinue)SetMsgHandled(false);
		if(!bContinue)
		{
			if(GetCapture())ReleaseCapture();
			ClipCursor(NULL);
			return needUpdate;
		}
	}
	needUpdate = pT->CTitleHandler<CContourLineHandler>::LButtonUp(hDC, point, ctrlKey) || needUpdate;
	needUpdate = pT->CAxesHandler<CContourLineHandler>::LButtonUp(hDC, point, ctrlKey) || needUpdate;
	needUpdate = pT->CDataHandler<CContourLineHandler>::LButtonUp(hDC, point, ctrlKey) || needUpdate;
	needUpdate = pT->CDefaultHandler<CContourLineHandler>::LButtonUp(hDC, point, ctrlKey) || needUpdate;
	if(this->m_fcnPostLButtonUp)
	{
		needUpdate = (*this->m_fcnPostLButtonUp)(pT, hDC, point, ctrlKey, this->m_pParaPostLButtonUp, bContinue) || needUpdate;
		if(bContinue)SetMsgHandled(false);
	}

	if(GetCapture())ReleaseCapture();
	ClipCursor(NULL);
	return needUpdate;
}

template<class PlotImplT>
bool	CContourLineHandler<PlotImplT>::OnLButtonDblClk( HDC hDC, POINT point, UINT ctrlKey )
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);

	SetMsgHandled(false);

	if(pT->IsVirtualMode())point = pT->ScaleVirtualPoint(point);

	bool needUpdate = false;
	if(!PtInRect(&pT->GetLastClientRect(), point))
	{
		//ReleaseDC(hWnd, hDC);
		if(GetCapture())ReleaseCapture();
		ClipCursor(NULL);
		return false;
	}

	DPtoLP(hDC, &point, 1); //[FIX M10] hit test on device coords first (same as OnLButtonDown)

	bool bContinue = true;;
	if(this->m_fcnPreLButtonDblClk)
	{
		needUpdate = (*this->m_fcnPreLButtonDblClk)(pT, hDC, point, ctrlKey, this->m_pParaPreLButtonDblClk, bContinue) || needUpdate;
		//if(bContinue)SetMsgHandled(false);
		if(!bContinue)
		{
			if(GetCapture())ReleaseCapture();
			ClipCursor(NULL);
			return needUpdate;
		}
	}
	needUpdate = pT->CTitleHandler<CContourLineHandler>::LButtonDblClk(hDC, point, ctrlKey) || needUpdate;
	needUpdate = pT->CAxesHandler<CContourLineHandler>::LButtonDblClk(hDC, point, ctrlKey) || needUpdate;
	needUpdate = pT->CDataHandler<CContourLineHandler>::LButtonDblClk(hDC, point, ctrlKey) || needUpdate;
	
	needUpdate = pT->CDefaultHandler<CContourLineHandler>::LButtonDblClk(hDC, point, ctrlKey) || needUpdate;
	if(false)needUpdate = DefPlotSettings(GetPlot(), hDC);
	//奇怪问题,不加这一句，前面一句会奔溃，貌似是模板函数中GetPlot获得的指针不对，有可能是模板函数实例化出问题
	//VC6存在此问题，高版本则无。
	if(this->m_fcnPostLButtonDblClk)
	{
		needUpdate = (*this->m_fcnPostLButtonDblClk)(pT, hDC, point, ctrlKey, this->m_pParaPostLButtonDblClk, bContinue) || needUpdate;
		if(bContinue)SetMsgHandled(false);
	}

	if(GetCapture())ReleaseCapture();
	ClipCursor(NULL);
	return needUpdate;
}

template<class PlotImplT>
bool	CContourLineHandler<PlotImplT>::OnMouseMove( HDC hDC, POINT point, UINT ctrlKey )
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);

	SetMsgHandled(false);

	if(pT->IsVirtualMode())point = pT->ScaleVirtualPoint(point);

	if(!PtInRect(&pT->GetLastClientRect(), point) || pT->IsEmpty())
	{
		return false;
	}

	DPtoLP( hDC, &point,1); //[FIX M10] hit test on device coords first (same as OnLButtonDown)

	bool needUpdate = false;

	bool bContinue = true;;
	if(this->m_fcnPreMouseMove)
	{
		needUpdate = (*this->m_fcnPreMouseMove)(pT, hDC, point, ctrlKey, this->m_pParaPreMouseMove, bContinue) || needUpdate;
		//if(bContinue)SetMsgHandled(false);
		if(!bContinue)return needUpdate;
	}
	needUpdate = pT->CTitleHandler<CContourLineHandler>::MouseMove(hDC, point, ctrlKey) || needUpdate;
	needUpdate = pT->CAxesHandler<CContourLineHandler>::MouseMove(hDC, point, ctrlKey) || needUpdate;
	needUpdate = pT->CDataHandler<CContourLineHandler>::MouseMove(hDC, point, ctrlKey) || needUpdate;
	needUpdate = pT->CDefaultHandler<CContourLineHandler>::MouseMove(hDC, point, ctrlKey) || needUpdate;
	if(this->m_fcnPostMouseMove)
	{
		needUpdate = (*this->m_fcnPostMouseMove)(pT, hDC, point, ctrlKey, this->m_pParaPostMouseMove, bContinue) || needUpdate;
		//if(bContinue)SetMsgHandled(false);
		if(!bContinue)return needUpdate;
	}

	return needUpdate;
}

template<class PlotImplT>
bool	CContourLineHandler<PlotImplT>::OnMouseLeave( HDC hDC, POINT point, UINT ctrlKey )
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);

	bool needUpdate = false;

	bool bContinue = true;;
	if(this->m_fcnPreMouseLeave)
	{
		needUpdate = (*this->m_fcnPreMouseLeave)(pT, hDC, point, ctrlKey, this->m_pParaPreMouseLeave, bContinue) || needUpdate;
		//if(bContinue)SetMsgHandled(false);
		if(!bContinue)return needUpdate;
	}
	if(this->m_fcnPostMouseLeave)
	{
		needUpdate = (*this->m_fcnPostMouseLeave)(pT, hDC, point, ctrlKey, this->m_pParaPostMouseLeave, bContinue) || needUpdate;
		//if(bContinue)SetMsgHandled(false);
		if(!bContinue)return needUpdate;
	}

	return needUpdate;
}

template<class PlotImplT>
bool	CContourLineHandler<PlotImplT>::OnMouseWheel( HDC hDC, POINT point, UINT ctrlKey )
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
	
	bool needUpdate = false;

	bool bContinue = true;;
	if(this->m_fcnPreMouseWheel)
	{
		needUpdate = (*this->m_fcnPreMouseWheel)(pT, hDC, point, ctrlKey, this->m_pParaPreMouseWheel, bContinue) || needUpdate;
		//if(bContinue)SetMsgHandled(false);
		if(!bContinue)return needUpdate;
	}
	if(this->m_fcnPostMouseWheel)
	{
		needUpdate = (*this->m_fcnPostMouseWheel)(pT, hDC, point, ctrlKey, this->m_pParaPostMouseWheel, bContinue) || needUpdate;
		//if(bContinue)SetMsgHandled(false);
		if(!bContinue)return needUpdate;
	}
	
	return needUpdate;
}

template<class PlotImplT>
bool	CContourLineHandler<PlotImplT>::OnContextMenu( HMENU hMenu, HDC hDC, POINT point )
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);

	SetMsgHandled(false);
	
	//HWND hWnd = WindowFromDC(hDC);
	//if(hWnd)ScreenToClient(hWnd, &point);
	
	if(!PtInRect(&pT->GetLastClientRect(), point)) //[FIX M10] hit test on device coords first
	{
		return false;
	}
	DPtoLP(hDC, &point, 1);
	
	bool needUpdate = false;
	needUpdate = pT->CDefaultHandler<CContourLineHandler>::ContextMenu(hMenu, hDC, point) || needUpdate;

	return needUpdate;
}

template<class PlotImplT>
bool	CContourLineHandler<PlotImplT>::OnKeyDown( HDC hDC, UINT key )
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);

	SetMsgHandled(false);

	bool needUpdate = false;

	bool bContinue = true;;
	if(this->m_fcnPreKeyDown)
	{
		needUpdate = (*this->m_fcnPreKeyDown)(pT, hDC, key, this->m_pParaPreKeyDown, bContinue) || needUpdate;
		if(bContinue)SetMsgHandled(false);
	}
	needUpdate = pT->CDefaultHandler<CContourLineHandler>::KeyDown(hDC, key) || needUpdate;
	if(this->m_fcnPostKeyDown)
	{
		needUpdate = (*this->m_fcnPostKeyDown)(pT, hDC, key, this->m_pParaPostKeyDown, bContinue) || needUpdate;
		if(bContinue)SetMsgHandled(false);
	}
	
	return needUpdate;
}

Declare_Namespace_End
