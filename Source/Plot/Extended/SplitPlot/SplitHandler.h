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
class	CSplitHandler :	public CHandler,
						public CHandlerInteractive<PlotImplT>,
						public CTitleHandler<CSplitHandler<PlotImplT> >
{
public:
	CSplitHandler();
	virtual	~CSplitHandler();

	void		CopySettings(const CSplitHandler<PlotImplT> *src);
	void		CopyAll(const CSplitHandler<PlotImplT> *src);
public:
	/* [FIX HD8] Use CHandler's single pair of hover-region fields. */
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
CSplitHandler<PlotImplT>::CSplitHandler()
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);

	this->m_nOldRegionLBD = -1;
	this->m_nOldRegionMM = -1;
}

template<class PlotImplT>
CSplitHandler<PlotImplT>::~CSplitHandler()
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
}

template<class PlotImplT>
void	CSplitHandler<PlotImplT>::CopySettings(const CSplitHandler<PlotImplT> *src)
{
	CHandler::CopySettings(src);
	DECLARE_MEMBER_SET(OldRegionLBD, n);
	DECLARE_MEMBER_SET(OldRegionMM, n);
}

template<class PlotImplT>
void	CSplitHandler<PlotImplT>::CopyAll(const CSplitHandler<PlotImplT> *src)
{
	CopySettings(src);
}

template<class PlotImplT>
PlotImplT	*CSplitHandler<PlotImplT>::GetPlot()
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
	return pT;
}

template<class PlotImplT>
bool	CSplitHandler<PlotImplT>::OnLButtonDown( HDC hDC, POINT point, UINT ctrlKey )
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
	if(!this->m_bReact)return false;
	if(!this->m_bReactLButtonDown)return false;

	if(pT->IsVirtualMode())point = pT->ScaleVirtualPoint(point);

	if(pT->IsSingleMode() && pT->GetTop()>=0 && pT->GetTop()<pT->GetPlotCount())
	{
		return pT->GetHandler(pT->GetTop())->OnLButtonDown(hDC, point, ctrlKey);
	}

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

	int rowspliter, colspliter;
	bool bcol = pT->HitColSpliter(point, colspliter);
	bool brow = pT->HitRowSpliter(point, rowspliter);
	if( bcol || brow )
	{
		RECT clientRect, clipRect;
		//GetClientRect(hWnd, &clientRect);
		clientRect = pT->GetLastClientRect();
		clipRect = clientRect;
		if(bcol && colspliter > 0)
		{
			pT->m_bDragColSpliter = true;
			pT->m_bDragRowSpliter = false;
			pT->m_nSpliterIndex = colspliter;
			pT->m_nPositionOrigin = pT->m_vnColSpliter[colspliter];
			
			clipRect.left = pT->m_vnColSpliter[colspliter-1]+40;
			clipRect.right = pT->m_vnColSpliter[colspliter+1]-40;
			ClientToScreen(hWnd,(LPPOINT)&clipRect);
			ClientToScreen(hWnd,(LPPOINT)&clipRect+1);
			ClipCursor(&clipRect);
			SetCursor(LoadCursor(NULL, IDC_SIZEWE));
		}
		else if(brow && rowspliter > 0)
		{
			pT->m_bDragColSpliter = false;
			pT->m_bDragRowSpliter = true;
			pT->m_nSpliterIndex = rowspliter;
			pT->m_nPositionOrigin = pT->m_vnRowSpliter[rowspliter];
			
			clipRect.top = pT->m_vnRowSpliter[rowspliter-1]+40;
			clipRect.bottom = pT->m_vnRowSpliter[rowspliter+1]-40;
			ClientToScreen(hWnd,(LPPOINT)&clipRect);
			ClientToScreen(hWnd,(LPPOINT)&clipRect+1);
			ClipCursor(&clipRect);
			SetCursor(LoadCursor(NULL, IDC_SIZENS));
		}
		pT->m_ptOrigin = pT->m_ptCurr = point;
		
		//ReleaseDC(hWnd, hDC);
		return true;
	}
	int idx = pT->GetPlotIndex( point );
	if( idx < 0 )
	{
		//ReleaseDC(hWnd, hDC);
		needUpdate = false;
	}
	else
	{
		bool bSel = pT->GetSubPlot(idx)->IsPlotSelected();
		pT->UnselectAll();
		pT->GetSubPlot(idx)->SetPlotSelected(!bSel);
		
		if(pT->GetHandler(idx))needUpdate = pT->GetHandler(idx)->OnLButtonDown(hDC, point, ctrlKey) || needUpdate;
		//pT->GetSubPlot(idx)->OnDraw(hDC, pT->GetSubPlot(idx)->GetLastClientRect());
		needUpdate = true;
	}

	needUpdate = pT->CTitleHandler<CSplitHandler>::LButtonDown(hDC, point, ctrlKey) || needUpdate;
	if(this->m_fcnPostLButtonDown)
	{
		needUpdate = (*this->m_fcnPostLButtonDown)(pT, hDC, point, ctrlKey, this->m_pParaPostLButtonDown, bContinue) || needUpdate;
		if(bContinue)SetMsgHandled(false);
	}

	return needUpdate;
}

template<class PlotImplT>
bool	CSplitHandler<PlotImplT>::OnLButtonUp( HDC hDC, POINT point, UINT ctrlKey )
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
	if(!this->m_bReact)return false;
	if(!this->m_bReactLButtonUp)return false;

	if(pT->IsVirtualMode())point = pT->ScaleVirtualPoint(point);

	if(pT->IsSingleMode() && pT->GetTop()>=0 && pT->GetTop()<pT->GetPlotCount())
	{
		return pT->GetHandler(pT->GetTop())->OnLButtonUp(hDC, point, ctrlKey);
	}

	SetMsgHandled(false);

	DPtoLP(hDC, &point, 1);
		
	bool	needUpdate = false;
	if(!PtInRect(&pT->GetLastClientRect(), point))
	{
		if(GetCapture())ReleaseCapture();
		ClipCursor(NULL);
		return false;
	}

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

	pT->m_bDragColSpliter = false;
	pT->m_bDragRowSpliter = false;
	
	int idx = pT->GetPlotIndex( point );
	if( idx < 0 )
	{
		//ReleaseDC(hWnd, hDC);
		needUpdate = false;
	}
	else
	{
		if(pT->GetHandler(idx))needUpdate = pT->GetHandler(idx)->OnLButtonUp(hDC, point, ctrlKey) || needUpdate;
	}

	needUpdate = pT->CTitleHandler<CSplitHandler>::LButtonUp(hDC, point, ctrlKey) || needUpdate;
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
bool	CSplitHandler<PlotImplT>::OnLButtonDblClk( HDC hDC, POINT point, UINT ctrlKey )
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
	if(!this->m_bReact)return false;
	if(!this->m_bReactLButtonDblClk)return false;

	if(pT->IsVirtualMode())point = pT->ScaleVirtualPoint(point);

	if(pT->IsSingleMode() && pT->GetTop()>=0 && pT->GetTop()<pT->GetPlotCount())
	{
		if(::GetKeyState(VK_CONTROL) < 0)
		{
			pT->SetSingleMode(false);
			pT->SetTop(-1);
			return true;
		}
		return pT->GetHandler(pT->GetTop())->OnLButtonDblClk(hDC, point, ctrlKey);
	}
	if(::GetKeyState(VK_CONTROL) < 0)
	{
		pT->SetSingleMode(true);
		pT->SetTop(pT->GetPlotIndex(point));
		return true;
	}

	SetMsgHandled(false);

	DPtoLP(hDC, &point, 1);
		
	bool needUpdate = false;
	if(!PtInRect(&pT->GetLastClientRect(), point))
	{
		//ReleaseDC(hWnd, hDC);
		if(GetCapture())ReleaseCapture();
		ClipCursor(NULL);
		return false;
	}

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

	pT->m_bDragColSpliter = false;
	pT->m_bDragRowSpliter = false;
	
	int idx = pT->GetPlotIndex( point );
	if( idx < 0 )
	{
		//ReleaseDC(hWnd, hDC);
		needUpdate = false;
	}
	else
	{
		if(pT->GetHandler(idx))needUpdate = pT->GetHandler(idx)->OnLButtonDblClk(hDC, point, ctrlKey) || needUpdate;
	}

	needUpdate = pT->CTitleHandler<CSplitHandler>::LButtonDblClk(hDC, point, ctrlKey) || needUpdate;
	if(false)needUpdate = DefPlotSettings(GetPlot(), hDC);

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
bool	CSplitHandler<PlotImplT>::OnMouseMove( HDC hDC, POINT point, UINT ctrlKey )
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
	if(!this->m_bReact)return false;
	if(!this->m_bReactMouseMove)return false;

	if(pT->IsVirtualMode())point = pT->ScaleVirtualPoint(point);

	if(pT->IsSingleMode() && pT->GetTop()>=0 && pT->GetTop()<pT->GetPlotCount())
	{
		return pT->GetHandler(pT->GetTop())->OnMouseMove(hDC, point, ctrlKey);
	}

	SetMsgHandled(false);

	DPtoLP( hDC, &point,1);
	
	if(!PtInRect(&pT->GetLastClientRect(), point) || pT->IsEmpty())
	{
		return false;
	}

	bool needUpdate = false;

	bool bContinue = true;;
	if(this->m_fcnPreMouseMove)
	{
		needUpdate = (*this->m_fcnPreMouseMove)(pT, hDC, point, ctrlKey, this->m_pParaPreMouseMove, bContinue) || needUpdate;
		//if(bContinue)SetMsgHandled(false);
		if(!bContinue)return needUpdate;
	}
	
	// deal with title rect
	if(pT->IsReactTitle() && pT->IsTitleShow())
	{
		RECT titleRect = pT->GetTitleRect(hDC);
		
		if(PtInRect(&titleRect, point))
		{
			pT->UnlightAll();
			pT->SetLightTitle(true);
			//ReleaseDC(hWnd, hDC);
			return true;
		}
		else
		{
			pT->SetLightTitle(false);
		}
	}
	
	
	// Drag the edge
	if(pT->m_bDragColSpliter)
	{
		pT->m_ptCurr = point;
		
		int pos = pT->m_nPositionOrigin;
		pos+=(pT->m_ptCurr.x-pT->m_ptOrigin.x)/pT->GetVirtualScale();
		pT->m_vnColSpliter[pT->m_nSpliterIndex] = pos;
		
		pT->CalcColOffsets(pT->GetLastPlotRect());
		
		return true;
	}
	else if(pT->m_bDragRowSpliter)
	{
		pT->m_ptCurr = point;
		
		int pos = pT->m_nPositionOrigin;
		pos+=(pT->m_ptCurr.y-pT->m_ptOrigin.y)/pT->GetVirtualScale();
		pT->m_vnRowSpliter[pT->m_nSpliterIndex] = pos;
		
		pT->CalcRowOffsets(pT->GetLastPlotRect());
		//ReleaseDC(hWnd, hDC);
		return true;
	}
	
	// SetCursor
	int spliter;
	if( pT->HitColSpliter(point, spliter) )
	{
		SetCursor(LoadCursor(NULL, IDC_SIZEWE));
	}
	else if( pT->HitRowSpliter(point, spliter) )
	{
		SetCursor(LoadCursor(NULL, IDC_SIZENS));
	}
	int idx = pT->GetPlotIndex( point );
	if( idx < 0 )
	{
		//ReleaseDC(hWnd, hDC);
		needUpdate = false;
	}
	else
	{
		if(pT->GetHandler(idx))needUpdate = pT->GetHandler(idx)->OnMouseMove(hDC, point, ctrlKey) || needUpdate;
	}

	needUpdate = pT->CTitleHandler<CSplitHandler>::MouseMove(hDC, point, ctrlKey) || needUpdate;
	if(this->m_fcnPostMouseMove)
	{
		needUpdate = (*this->m_fcnPostMouseMove)(pT, hDC, point, ctrlKey, this->m_pParaPostMouseMove, bContinue) || needUpdate;
		if(bContinue)SetMsgHandled(false);
	}

	return needUpdate;
}

template<class PlotImplT>
bool	CSplitHandler<PlotImplT>::OnMouseLeave( HDC hDC, POINT point, UINT ctrlKey )
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
	if(!this->m_bReact)return false;
	if(!this->m_bReactMouseLeave)return false;

	if(pT->IsVirtualMode())point = pT->ScaleVirtualPoint(point);

	bool needUpdate = false;

	bool bContinue = true;
	if(this->m_fcnPreMouseLeave)
	{
		needUpdate = (*this->m_fcnPreMouseLeave)(pT, hDC, point, ctrlKey, this->m_pParaPreMouseLeave, bContinue) || needUpdate;
		//if(bContinue)SetMsgHandled(false);
		if(!bContinue)return needUpdate;
	}

	if(pT->IsSingleMode() && pT->GetTop()>=0 && pT->GetTop()<pT->GetPlotCount())
	{
		needUpdate =  pT->GetHandler(pT->GetTop())->OnMouseLeave(hDC, point, ctrlKey) || needUpdate;
	}

	if(this->m_fcnPostMouseLeave)
	{
		needUpdate = (*this->m_fcnPostMouseLeave)(pT, hDC, point, ctrlKey, this->m_pParaPostMouseLeave, bContinue) || needUpdate;
		if(bContinue)SetMsgHandled(false);
	}

	return needUpdate;
}

template<class PlotImplT>
bool	CSplitHandler<PlotImplT>::OnMouseWheel( HDC hDC, POINT point, UINT ctrlKey )
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
	if(!this->m_bReact)return false;
	if(!this->m_bReactMouseWheel)return false;

	if(pT->IsVirtualMode())point = pT->ScaleVirtualPoint(point);
	
	bool needUpdate = false;

	bool bContinue = true;
	if(this->m_fcnPreMouseWheel)
	{
		needUpdate = (*this->m_fcnPreMouseWheel)(pT, hDC, point, ctrlKey, this->m_pParaPreMouseWheel, bContinue) || needUpdate;
		//if(bContinue)SetMsgHandled(false);
		if(!bContinue)return needUpdate;
	}
	
	if(pT->IsSingleMode() && pT->GetTop()>=0 && pT->GetTop()<pT->GetPlotCount())
	{
		needUpdate = pT->GetHandler(pT->GetTop())->OnMouseWheel(hDC, point, ctrlKey) || needUpdate;
		goto wheelret;
	}

	int idx;
	idx = pT->GetIndexOfSelectedSubPlot();
	if( idx < 0 ) idx = 0;
	if(pT->GetHandler(idx))needUpdate = pT->GetHandler(idx)->OnMouseWheel(hDC, point, ctrlKey) || needUpdate;

wheelret:
	if(this->m_fcnPostMouseWheel)
	{
		needUpdate = (*this->m_fcnPostMouseWheel)(pT, hDC, point, ctrlKey, this->m_pParaPostMouseWheel, bContinue) || needUpdate;
		if(bContinue)SetMsgHandled(false);
	}
	
	return needUpdate;
}

template<class PlotImplT>
bool	CSplitHandler<PlotImplT>::OnContextMenu( HMENU hMenu, HDC hDC, POINT point )
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
	if(!this->m_bReact)return false;
	if(!this->m_bReactContextMenu)return false;

	if(pT->IsSingleMode() && pT->GetTop()>=0 && pT->GetTop()<pT->GetPlotCount())
	{
		return pT->GetHandler(pT->GetTop())->OnContextMenu(hMenu, hDC, point);
	}
	
	SetMsgHandled(false);
	
	HWND hWnd = WindowFromDC(hDC);
	if(hWnd)ScreenToClient(hWnd, &point);
	
	DPtoLP(hDC, &point, 1);

	if(pT->IsVirtualMode())point = pT->ScaleVirtualPoint(point);
	
	if(!PtInRect(&pT->GetLastClientRect(), point))
	{
		return false;
	}

	if(pT->IsReactTitle() && pT->IsTitleShow())
	{
		RECT titleRect = pT->GetTitleRect(hDC);
		
		if(PtInRect(&titleRect, point))
		{
			int result;
			HMENU hMenu = CreatePopupMenu();
			CreateImagePopup(pT, hMenu);
			ClientToScreen(hWnd, &point);
			result = TrackPopupMenu(hMenu, TPM_LEFTALIGN | TPM_RIGHTBUTTON | TPM_RETURNCMD, point.x, point.y, 0, hWnd, NULL);
			DestroyMenu(hMenu);
			
			if(InterpretImagePopupItem( pT, hWnd, result ) == kPopupUpdate)return true;
			else return false;
		}
	}
	
	bool needUpdate = false;
	int idx = pT->GetPlotIndex( point );
	if( idx < 0 ) return false;

	if(pT->IsVirtualMode())point = pT->ScaleOriginPoint(point);

	if(hWnd)ClientToScreen(hWnd, &point);
	LPtoDP(hDC, &point, 1);
	if(pT->GetHandler(idx))needUpdate = pT->GetHandler(idx)->OnContextMenu(hMenu, hDC, point) || needUpdate;

	return needUpdate;
}

template<class PlotImplT>
bool	CSplitHandler<PlotImplT>::OnKeyDown( HDC hDC, UINT key )
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
	if(!this->m_bReact)return false;
	if(!this->m_bReactKeyDown)return false;

	if(pT->IsSingleMode() && pT->GetTop()>=0 && pT->GetTop()<pT->GetPlotCount())
	{
		switch(key)
		{
		case 'S':
		case 's':
		case VK_ESCAPE:
			pT->SetSingleMode(false);
			pT->SetTop(-1);
			return true;
		}
		return pT->GetHandler(pT->GetTop())->OnKeyDown(hDC, key);
	}

	SetMsgHandled(false);

	bool needUpdate = false;

	bool bContinue = true;;
	if(this->m_fcnPreKeyDown)
	{
		needUpdate = (*this->m_fcnPreKeyDown)(pT, hDC, key, this->m_pParaPreKeyDown, bContinue) || needUpdate;
		//if(bContinue)SetMsgHandled(false);
		if(!bContinue)return needUpdate;
	}
	int idx;
	switch(key)
	{
	case VK_TAB:
		pT->SwitchSelection();
		needUpdate = true;
		break;
	case VK_SPACE:
	case VK_RETURN:
		idx = pT->GetIndexOfSelectedSubPlot();
		if( idx < 0 ) idx = 0;
		if(pT->GetHandler(idx))needUpdate = pT->GetHandler(idx)->OnKeyDown(hDC, key);
		break;
	case 'S':
	case 's':
		pT->SetSingleMode(true);
		pT->SetTop(pT->GetIndexOfSelectedSubPlot()>=0?pT->GetIndexOfSelectedSubPlot():0);
		needUpdate = true;
		break;
	default:
		idx = pT->GetIndexOfSelectedSubPlot();
		if( idx < 0 ) idx = 0;
		if(pT->GetHandler(idx))needUpdate = pT->GetHandler(idx)->OnKeyDown(hDC, key);
		break;
	}
	if(this->m_fcnPostKeyDown)
	{
		needUpdate = (*this->m_fcnPostKeyDown)(pT, hDC, key, this->m_pParaPostKeyDown, bContinue) || needUpdate;
		if(bContinue)SetMsgHandled(false);
	}
	
	return needUpdate;
}

Declare_Namespace_End
