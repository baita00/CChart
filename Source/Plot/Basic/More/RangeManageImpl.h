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

#include "RangeManage.h"
#include "../MyString.h"

Declare_Namespace_CChart

template<class PlotImplT>
class	CRangeManageImpl : public CRangeManage
{
public:
	CRangeManageImpl();
	virtual ~CRangeManageImpl();

	//void	CopySettings(const CRangeManageImpl<PlotImplT> *src);
	//void	CopyAll(const CRangeManageImpl<PlotImplT> *src);
	DECLARE_SETTING_FUNCS(CRangeManageImpl<PlotImplT>);
	DECLARE_MYSERIAL(CRangeManageImpl<PlotImplT>);

protected:
	bool				m_bRangeZoomMode;
	bool				m_bRangeDragMode;

	bool				m_bDZMode;

public:
	bool		IsRangeZoomMode();
	void		SetRangeZoomMode(bool zoom);
	
	bool		IsRangeDragMode();
	void		SetRangeDragMode(bool drag);

	bool		IsDZMode();
	void		SetDZMode(bool mode);

	void		EnterDZMode();
	void		LeaveDZMode();

protected:
	void		SetRangeManageIndicatorShow(bool bShow, tstring strInfo=_T(""));
	void		RangeManageOptions();
};

template<class PlotImplT>
CRangeManageImpl<PlotImplT>::CRangeManageImpl()
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);

	this->m_bRangeZoomMode = false;
	this->m_bRangeDragMode = false;

	this->m_bDZMode = false;

	int commentID = pT->AddComment(_T("any"), _T("dragzoom"));
	pT->GetComment(commentID)->SetPosition(kCommentLeftTopIn);
	pT->GetComment(commentID)->GetCommentFont().lfHeight = 15;
	pT->GetComment(commentID)->SetDragEnable(false);
}

template<class PlotImplT>
CRangeManageImpl<PlotImplT>::~CRangeManageImpl()
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
}

template<class PlotImplT>
void	CRangeManageImpl<PlotImplT>::CopySettings(const CRangeManageImpl<PlotImplT> *src)
{
	CRangeManage::CopySettings(src);
	DECLARE_MEMBER_SET(RangeZoomMode, b);
	DECLARE_MEMBER_SET(RangeDragMode, b);
	
	DECLARE_MEMBER_SET(DZMode, b);
}

template<class PlotImplT>
void	CRangeManageImpl<PlotImplT>::CopyAll(const CRangeManageImpl<PlotImplT> *src)
{
	CopySettings(src);
}

template<class PlotImplT>
void	CRangeManageImpl<PlotImplT>::Serialize(CMyArchive &ar)
{
	CRangeManage::Serialize(ar);
	DECLARE_SERIAL_MEMBER(RangeZoomMode, b);
	DECLARE_SERIAL_MEMBER(RangeDragMode, b);
	
	DECLARE_SERIAL_MEMBER(DZMode, b);
}

template<class PlotImplT>
bool	CRangeManageImpl<PlotImplT>::IsRangeZoomMode()
{
	return this->m_bRangeZoomMode;
}

template<class PlotImplT>
void	CRangeManageImpl<PlotImplT>::SetRangeZoomMode(bool zoom)
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);

	this->m_bRangeZoomMode = zoom; 
	if(zoom)
	{
		this->m_bRangeDragging = false;
		if(this->m_bRangeDragMode)
		{
			if(!this->m_bDZMode)pT->ResetAxisStatus();
			this->m_bRangeDragMode = false;
		}
		if(!this->m_bDZMode)pT->StoreAxisStatus();
	}
	else
	{
		if(!this->m_bDZMode)pT->ResetAxisStatus();
	}
}

template<class PlotImplT>
bool	CRangeManageImpl<PlotImplT>::IsRangeDragMode()
{
	return this->m_bRangeDragMode;
}

template<class PlotImplT>
void	CRangeManageImpl<PlotImplT>::SetRangeDragMode(bool drag)
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);

	this->m_bRangeDragMode = drag;

	if(drag)
	{
		this->m_bRangeZoomming = false;
		if(this->m_bRangeZoomMode)
		{
			if(!this->m_bDZMode)pT->ResetAxisStatus();
			this->m_bRangeZoomMode = false;
		}
		if(!this->m_bDZMode)pT->StoreAxisStatus();
	}
	else
	{
		if(!this->m_bDZMode)pT->ResetAxisStatus();
	}
}

template<class PlotImplT>
bool	CRangeManageImpl<PlotImplT>::IsDZMode()
{
	return this->m_bDZMode;
}

template<class PlotImplT>
void	CRangeManageImpl<PlotImplT>::SetDZMode(bool mode)
{
	if(!mode && this->m_bDZMode)LeaveDZMode();
	this->m_bDZMode = mode;
}

template<class PlotImplT>
void	CRangeManageImpl<PlotImplT>::EnterDZMode()
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);

	if(!this->m_bDZMode)return;

	if(::GetKeyState(VK_SHIFT)<0 || ::GetKeyState(VK_CONTROL)<0 || ::GetKeyState(VK_MENU)<0)//drag
	{
		if(this->m_bRangeZoomming)return;
		if(this->m_bRangeDragMode)return;
		SetRangeDragMode(true);
	}
	else//zoom
	{
		if(this->m_bRangeDragging)return;
		if(this->m_bRangeZoomMode)return;
		SetRangeZoomMode(true);
	}
	if(!pT->IsAxisStatusStored())pT->StoreAxisStatus();
}

template<class PlotImplT>
void	CRangeManageImpl<PlotImplT>::LeaveDZMode()
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);

	if(!this->m_bDZMode)return;

	if(this->m_bRangeDragMode)SetRangeDragMode(false);
	if(this->m_bRangeZoomMode)SetRangeZoomMode(false);

	pT->ResetAxisStatus();
}

template<class PlotImplT>
void	CRangeManageImpl<PlotImplT>::SetRangeManageIndicatorShow(bool bShow, tstring strInfo)
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);

	if(pT->GetCommentByFlag(_T("dragzoom")))
	{
		if(strInfo.length()>0)pT->GetCommentByFlag(_T("dragzoom"))->SetStrComment(strInfo);
		pT->GetCommentByFlag(_T("dragzoom"))->SetCommentShow(bShow);
	}
}

template<class PlotImplT>
void	CRangeManageImpl<PlotImplT>::RangeManageOptions()
{
	tstring info;
	if(this->m_bRangeDragMode)
	{
		info = CGlobal::m_nLangurage==kLangEnglish?_T("Dragging"):_T("隙");
		if(this->m_nRangeDragType == kRangeManageX)
			info += CGlobal::m_nLangurage==kLangEnglish?_T(" X"):_T("X");
		else if(this->m_nRangeDragType == kRangeManageY)
			info += CGlobal::m_nLangurage==kLangEnglish?_T(" Y"):_T("Y");
		else
			info += CGlobal::m_nLangurage==kLangEnglish?_T(" XY"):_T("XY");
		SetRangeManageIndicatorShow(true, info);
	}
	else if(this->m_bRangeZoomMode)
	{
		info = CGlobal::m_nLangurage==kLangEnglish?_T("Zomming"):_T("");
		if(this->m_nRangeZoomType == kRangeManageX)
			info += CGlobal::m_nLangurage==kLangEnglish?_T(" X"):_T("X");
		else if(this->m_nRangeZoomType == kRangeManageY)
			info += CGlobal::m_nLangurage==kLangEnglish?_T(" Y"):_T("Y");
		else
			info += CGlobal::m_nLangurage==kLangEnglish?_T(" XY"):_T("XY");
		SetRangeManageIndicatorShow(true, info);
	}
	else
	{
		SetRangeManageIndicatorShow(false);
	}
}

Declare_Namespace_End
