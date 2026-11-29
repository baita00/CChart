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

#include "../../Basic/PlotBasicImpl.h"
#include "../../Basic/Handler.h"

#include <gl/gl.h>
#include "TDQuat.h"   // [P1-E] quaternion view-orientation helpers

#define GET_WHEEL_DELTA_WPARAM(wParam)  ((short)HIWORD(wParam))
#define GET_KEYSTATE_WPARAM(wParam)     (LOWORD(wParam))

Declare_Namespace_CChart

//////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////
// Declaration of CTDHandler

template <typename TDPlotImplT>
class CTDHandler : public CHandler, public CHandlerInteractive<TDPlotImplT>
{
public:
	CTDHandler();
	virtual	~CTDHandler();

	void		CopySettings(const CTDHandler<TDPlotImplT> *src);
	void		CopyAll(const CTDHandler<TDPlotImplT> *src);

public:
	TDPlotImplT			*GetPlot();
public:
	virtual bool		OnLButtonDown( HWND hWnd, POINT point, UINT ctrlKey ){return CHandler::OnLButtonDown(hWnd, point, ctrlKey);}
	virtual bool		OnLButtonUp( HWND hWnd, POINT point, UINT ctrlKey ){return CHandler::OnLButtonUp(hWnd, point, ctrlKey);}
	virtual bool		OnLButtonDblClk( HWND hWnd, POINT point, UINT ctrlKey ){return CHandler::OnLButtonDblClk(hWnd, point, ctrlKey);}
	virtual bool		OnMouseMove( HWND hWnd, POINT point, UINT ctrlKey ){return CHandler::OnMouseMove(hWnd, point, ctrlKey);}
	virtual bool		OnMouseLeave( HWND hWnd, POINT point, UINT ctrlKey ){return CHandler::OnMouseLeave(hWnd, point, ctrlKey);}
	virtual bool		OnMouseWheel( HWND hWnd, POINT point, UINT ctrlKey ){return CHandler::OnMouseWheel(hWnd, point, ctrlKey);}
	virtual bool		OnContextMenu( HMENU hMenu, HWND hWnd, POINT point ){return CHandler::OnContextMenu(hMenu, hWnd, point);}
	virtual bool		OnKeyDown( HWND hWnd, UINT key ){return CHandler::OnKeyDown(hWnd, key);}

	virtual	bool		OnLButtonDown( HDC hDC, POINT point, UINT ctrlKey );
	virtual	bool		OnLButtonUp( HDC hDC, POINT point, UINT ctrlKey );
	virtual	bool		OnLButtonDblClk( HDC hDC, POINT point, UINT ctrlKey );
	virtual	bool		OnMouseMove( HDC hDC, POINT point, UINT ctrlKey );
	virtual	bool		OnMouseLeave( HDC hDC, POINT point, UINT ctrlKey );
	virtual	bool		OnMouseWheel( HDC hDC, POINT point, UINT ctrlKey );
	virtual	bool		OnContextMenu( HMENU hMenu, HDC hDC, POINT point );
	virtual bool		OnKeyDown( HDC hDC, UINT key );
	
protected:
	bool				m_bDragMode;
	POINT				m_ptOrigin,m_ptCurr;

	GLfloat				m_pfOffsetOrigin[3];

	DECLARE_FIELD_GENE(GLfloat, RotSpeed, f);
	DECLARE_FIELD_GENE(GLfloat, PanSpeed, f);
	DECLARE_FIELD_GENE(GLfloat, ZoomSpeed, f);
	
// 	double				m_fRotSpeed;
// 	double				m_fPanSpeed;
// public:
// 	double				GetRotSpeed(){return m_fRotSpeed;}
// 	void				SetRotSpeed(double speed){m_fRotSpeed = speed;}
// 	double				GetPanSpeed(){return m_fPanSpeed;}
// 	void				SetPanSpeed(double speed){m_fPanSpeed = speed;}
};

//////////////////////////////////////////////////////////////////////////////////////////////////////////
// Implementation of CTDHandler

template <typename TDPlotImplT>
CTDHandler<TDPlotImplT>::CTDHandler()
{
	this->m_bDragMode = false;

	this->m_fRotSpeed = 1.0f;
	this->m_fPanSpeed = 1.0f;
	this->m_fZoomSpeed = 1.0f;
}

template <typename TDPlotImplT>
CTDHandler<TDPlotImplT>::~CTDHandler()
{
}

template <typename TDPlotImplT>
TDPlotImplT	*CTDHandler<TDPlotImplT>::GetPlot()
{
	TDPlotImplT *pT=static_cast<TDPlotImplT*>(this);
	return pT;
}

template <typename TDPlotImplT>
void	CTDHandler<TDPlotImplT>::CopySettings(const CTDHandler<TDPlotImplT> *src)
{
	CHandler::CopySettings(src);

	DECLARE_MEMBER_SET(DragMode, b);
	DECLARE_MEMBER_SET(Origin, pt);
	DECLARE_MEMBER_SET(Curr, pt);

#if	defined(_MSC_VER) && (_MSC_VER>=1300)
	memcpy_s(this->m_pfOffsetOrigin, 3*sizeof(GLfloat), src->m_pfOffsetOrigin, 3*sizeof(GLfloat));
#else
	memcpy(this->m_pfOffsetOrigin, src->m_pfOffsetOrigin, 3*sizeof(GLfloat));
#endif
	
	DECLARE_MEMBER_SET(RotSpeed, f);
	DECLARE_MEMBER_SET(PanSpeed, f);
	DECLARE_MEMBER_SET(ZoomSpeed, f);
}

template <typename TDPlotImplT>
void	CTDHandler<TDPlotImplT>::CopyAll(const CTDHandler<TDPlotImplT> *src)
{
	CHandler::CopyAll(src);
	
	DECLARE_MEMBER_SET(DragMode, b);
	DECLARE_MEMBER_SET(Origin, pt);
	DECLARE_MEMBER_SET(Curr, pt);
	
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
	memcpy_s(this->m_pfOffsetOrigin, 3*sizeof(GLfloat), src->m_pfOffsetOrigin, 3*sizeof(GLfloat));
#else
	memcpy(this->m_pfOffsetOrigin, src->m_pfOffsetOrigin, 3*sizeof(GLfloat));
#endif
	
	DECLARE_MEMBER_SET(RotSpeed, f);
	DECLARE_MEMBER_SET(PanSpeed, f);
	DECLARE_MEMBER_SET(ZoomSpeed, f);
}

template <typename TDPlotImplT>
bool	CTDHandler<TDPlotImplT>::OnLButtonDown( HDC hDC, POINT point, UINT ctrlKey )
{
	TDPlotImplT *pT=static_cast<TDPlotImplT*>(this);
	if(!this->m_bReact)return false;
	if(!PtInRect(&pT->GetLastClientRect(), point))return false;
	
	HWND hWnd = WindowFromDC(hDC);
	if(hWnd)SetCapture(hWnd);
	this->m_bDragMode = true;
	this->m_ptOrigin = point;
	if(GetKeyState(VK_CONTROL)<0)
	{
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
		memcpy_s(this->m_pfOffsetOrigin, 3*sizeof(GLfloat), pT->m_pfOffset, 3*sizeof(GLfloat));
#else
		memcpy(this->m_pfOffsetOrigin, pT->m_pfOffset, 3*sizeof(GLfloat));
#endif
	}
	return false;
}

template <typename TDPlotImplT>
bool	CTDHandler<TDPlotImplT>::OnLButtonUp( HDC hDC, POINT point, UINT ctrlKey )
{
	TDPlotImplT *pT=static_cast<TDPlotImplT*>(this);
	if(!this->m_bReact)return false;
	if(!PtInRect(&pT->GetLastClientRect(), point))return false;

	if(GetCapture())ReleaseCapture();
	this->m_bDragMode = false;
	return false;
}

template <typename TDPlotImplT>
bool	CTDHandler<TDPlotImplT>::OnLButtonDblClk( HDC hDC, POINT point, UINT ctrlKey )
{
	if(!this->m_bReact)return false;
	return false;
}

template <typename TDPlotImplT>
bool	CTDHandler<TDPlotImplT>::OnMouseMove( HDC hDC, POINT point, UINT ctrlKey )
{
	TDPlotImplT *pT=static_cast<TDPlotImplT*>(this);
	if(!this->m_bReact)return false;
	if(!PtInRect(&pT->GetLastClientRect(), point))return false;

	if(!this->m_bDragMode)
		return false;

	this->m_ptCurr = point;

	int dx, dy;
	dx = this->m_ptCurr.x - this->m_ptOrigin.x;
	dy = this->m_ptCurr.y - this->m_ptOrigin.y;

	RECT lastRt = pT->GetLastClientRect();

	int lastWidth = lastRt.right - lastRt.left;
	int lastHeight = lastRt.bottom - lastRt.top;
	double r1 = dx / double(lastWidth==0?1:lastWidth);
	double r2 = dy / double(lastHeight==0?1:lastHeight);

	if(GetKeyState(VK_CONTROL)>=0)
	{
		// [P1-E] Orbit as a gimbal-lock-free quaternion trackball.
		// Map horizontal drag -> azimuth about world Y, vertical drag -> elevation
		// about world X (same axes/sensitivity as the legacy Euler interaction),
		// then PRE-multiply into the orientation so rotations accumulate in the
		// fixed world/screen frame instead of hitting an Euler singularity.
		GLfloat dAz = GLfloat(r1*this->m_fRotSpeed*5);
		GLfloat dEl = GLfloat(r2*this->m_fRotSpeed*5);
		GLfloat qAz[4], qEl[4], dq[4];
		TDQuatFromAxisAngle(0.0f, 1.0f, 0.0f, dAz, qAz);
		TDQuatFromAxisAngle(1.0f, 0.0f, 0.0f, dEl, qEl);
		TDQuatMul(qAz, qEl, dq);
		TDQuatMul(dq, pT->m_qRot, pT->m_qRot);
		TDQuatNormalize(pT->m_qRot);
	}
	else
	{
		pT->m_pfOffset[0]=this->m_pfOffsetOrigin[0]+GLfloat(r1*this->m_fPanSpeed*8);
		pT->m_pfOffset[1]=this->m_pfOffsetOrigin[1]-GLfloat(r2*this->m_fPanSpeed*8);
	}
	

	return true;
}

template <typename TDPlotImplT>
bool	CTDHandler<TDPlotImplT>::OnMouseLeave( HDC hDC, POINT point, UINT ctrlKey )
{
	if(!this->m_bReact)return false;
	return false;
}

template <typename TDPlotImplT>
bool	CTDHandler<TDPlotImplT>::OnMouseWheel( HDC hDC, POINT point, UINT ctrlKey )
{
	TDPlotImplT *pT=static_cast<TDPlotImplT*>(this);
	if(!this->m_bReact)return false;
// 	if(!PtInRect(&pT->GetLastClientRect(), point))return false;
// 	
// 	HWND hWnd = WindowFromDC(hDC);
// 	if(!hWnd)return false;
	
	bool needUpdate = false;
	
	int		fwKeys = GET_KEYSTATE_WPARAM(ctrlKey);
	short	zDelta = GET_WHEEL_DELTA_WPARAM(ctrlKey);
	if(zDelta > 0)
	{
		if(pT->IsPerspective())
			pT->SetProjectionRange(pT->GetProjectionRange()+1.0f*this->m_fZoomSpeed);
		else
			pT->SetZoomFactor(pT->GetZoomFactor()/1.024f/this->m_fZoomSpeed);
		needUpdate = true;
	}
	else
	{
		if(pT->IsPerspective())
			pT->SetProjectionRange(pT->GetProjectionRange()-1.0f*this->m_fZoomSpeed);
		else
			pT->SetZoomFactor(pT->GetZoomFactor()*1.024f*this->m_fZoomSpeed);
		needUpdate = true;
	}
	
	return needUpdate;
}

template <typename TDPlotImplT>
bool	CTDHandler<TDPlotImplT>::OnContextMenu( HMENU hMenu, HDC hDC, POINT point )
{
	if(!this->m_bReact)return false;
	return false;
}

template <typename TDPlotImplT>
bool	CTDHandler<TDPlotImplT>::OnKeyDown( HDC hDC, UINT key )
{
	TDPlotImplT *pT=static_cast<TDPlotImplT*>(this);
	if(!this->m_bReact)return false;

	switch(key)
	{
	case VK_RETURN:
	case VK_ESCAPE:
		pT->ResetTransform();
		return true;
	case VK_UP:
		if(GetKeyState(VK_CONTROL)>=0)
		{
			pT->m_pfOffset[1]+=0.4f*this->m_fPanSpeed;
		}
		else
		{
			if(pT->IsPerspective())
				pT->SetProjectionRange(pT->GetProjectionRange()+1.0f*this->m_fZoomSpeed);
			else
				pT->SetZoomFactor(pT->GetZoomFactor()/1.024f/this->m_fZoomSpeed);
		}
		return true;
	case VK_DOWN:
		if(GetKeyState(VK_CONTROL)>=0)
		{
			pT->m_pfOffset[1]-=0.4f*this->m_fPanSpeed;
		}
		else
		{
			if(pT->IsPerspective())
				pT->SetProjectionRange(pT->GetProjectionRange()-1.0f*this->m_fZoomSpeed);
			else
				pT->SetZoomFactor(pT->GetZoomFactor()*1.024f*this->m_fZoomSpeed);
		}
		return true;
	case VK_LEFT:
		pT->m_pfOffset[0]-=0.4f*this->m_fPanSpeed;
		return true;
	case VK_RIGHT:
		pT->m_pfOffset[0]+=0.4f*this->m_fPanSpeed;
		return true;
	case 'T':
		pT->SetPerspective(!pT->IsPerspective());
		return true;
	}
	return false;
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////

Declare_Namespace_End