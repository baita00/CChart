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
#include "Comments.h"

Declare_Namespace_CChart

template<class PlotImplT>
class	CCommentsImpl : public CComments
{
public:
	CCommentsImpl();
	virtual	~CCommentsImpl();

// 	DECLARE_SETTING_FUNCS(CCommentsImpl);

	CPlotImpl			*GetCommentPlot()
	{
		PlotImplT* pT = static_cast<PlotImplT*>(this);
		return pT;
	}

public:
	int					AddComment(const tstring &comment, int x, int y, LOGFONT logFont, COLORREF color, bool bBorderShow, int nBorderSize, int nBorderStyle, COLORREF crBorder, int pos);
	int					AddComment(const tstring &comment, int x, int y);
	int					AddComment(const tstring &comment, int x, int y, int pos);
	int					AddComment(const tstring &comment);
	int					AddComment(const tstring &comment, int pos);
	int					AddComment(const tstring &comment, tstring flag);
	int					AddComment(const tstring &comment, double x, double y);
	
	int					AddPictureComment(HBITMAP hBitmap);
	int					AddPictureComment(HBITMAP hBitmap, int x, int y);
	int					AddPictureComment(HBITMAP hBitmap, int pos);
	int					AddPictureComment(HBITMAP hBitmap, int x, int y, int pos);

public:
	void				DrawComments(HDC hDC);

public:
	int					GetCommentIdByPoint( HDC hDC, POINT point );

public:
	int					FindSubtitle();
	int					AddSubtitle(const tstring &subtitle);

protected:
	void				CalcPosByData();
};

template<class PlotImplT>
CCommentsImpl<PlotImplT>::CCommentsImpl()
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
}

template<class PlotImplT>
CCommentsImpl<PlotImplT>::~CCommentsImpl()
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
}

// template<class PlotImplT>
// void	CCommentsImpl<PlotImplT>::CopySettings(const CCommentsImpl *src)
// {
// 	PlotImplT* pT = static_cast<PlotImplT*>(this);
// 	CComments::CopySettings(src);
// 	for(size_t i=0; i<m_vpComment.size(); ++i)
// 	{
// 		m_vpComment[i]->SetPlot(pT);
// 	}
// }
// 
// template<class PlotImplT>
// void	CCommentsImpl<PlotImplT>::CopyAll(const CCommentsImpl *src)
// {
// 	PlotImplT* pT = static_cast<PlotImplT*>(this);
// 	CComments::CopyAll(src);
// 	for(size_t i=0; i<m_vpComment.size(); ++i)
// 	{
// 		m_vpComment[i]->SetPlot(pT);
// 	}
// }

template<class PlotImplT>
int	CCommentsImpl<PlotImplT>::AddComment(const tstring &comment, int x, int y, LOGFONT logFont, COLORREF color, bool bBorderShow, int nBorderSize, int nBorderStyle, COLORREF crBorder, int pos)
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
	CCommentImpl *pc = new CCommentImpl(pT);
	pc->SetStrComment(comment);
	pc->SetPosX(x);
	pc->SetPosY(y);
	pc->SetCommentFont(logFont);
	pc->SetCommentColor(color);
	pc->SetBorderShow(bBorderShow);
	pc->SetBorderSize(nBorderSize);
	pc->SetBorderStyle(nBorderStyle);
	pc->SetBorderColor(crBorder);
	pc->SetPosition(pos);
	SIZE zsize = {0, 0};
	pc->SetOffset(zsize);
	pc->SetExcludeTitle(true);
	pc->SetCommentFormat(DT_LEFT | DT_TOP);
	
	pc->SetTextComment(true);
	pc->SetCommentID(this->m_nCurCommentID);
	this->m_vpComment.push_back(pc);

	this->m_nCurCommentID++;

#ifdef _DEBUG
	_TRACE(_T("A comment is added.\n"));
	TCHAR str[64];
#	if defined(_MSC_VER) && (_MSC_VER>=1300)
	_stprintf_s(str, 64, _T("Now there is/are %d comments in this plot.\n"), GetCommentsCount());
#	else
	_stprintf(str, _T("Now there is/are %d comments in this plot.\n"), GetCommentsCount());
#	endif
	_TRACE(str);
#endif

	return this->m_nCurCommentID-1;
}

template<class PlotImplT>
int	CCommentsImpl<PlotImplT>::AddComment(const tstring &comment, int x, int y)
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);

	LOGFONT logFont;
	HFONT	hFont=CreateFont(36, 0, 0, 0, FW_NORMAL, FALSE, FALSE, 0,
		ANSI_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
		PROOF_QUALITY, DEFAULT_PITCH | FF_SWISS, _TEXT("Arial") );
	GetObject(hFont,sizeof(LOGFONT),&logFont);
	DeleteObject(hFont);
	logFont.lfHeight = 16;

	COLORREF crText, crBorder;
#ifndef	DEFAULT_WHITE_BACKGROUND
	// Default is black background
	crText	= RGB( 255, 255, 255 );
#else
	crText	= RGB( 0, 0, 0 );
#endif
	crBorder = crText;
	return	AddComment(comment, x, y, logFont, crText, false, 1, PS_SOLID, crBorder, kCommentRightTopIn);
}

template<class PlotImplT>
int	CCommentsImpl<PlotImplT>::AddComment(const tstring &comment, int x, int y, int pos)
{
	int commentID = AddComment(comment, x, y);
	GetComment(commentID)->SetPosition(pos);
	return commentID;
}

template<class PlotImplT>
int	CCommentsImpl<PlotImplT>::AddComment(const tstring &comment)
{
	return	AddComment(comment, 0, 0);
}

template<class PlotImplT>
int	CCommentsImpl<PlotImplT>::AddComment(const tstring &comment, int pos)
{
	return	AddComment(comment, 0, 0, pos);
}

template<class PlotImplT>
int	CCommentsImpl<PlotImplT>::AddComment(const tstring &comment, tstring flag)
{
	if(flag == _TEXT(""))
	{
		return	AddComment(comment, 0, 0);
	}
	int commentID = FindCommentIDByFlag(flag);
	if(commentID<0)
	{
		commentID = AddComment(comment, 0, 0);
		GetComment(commentID)->SetCommentFlag(flag);
	}
	else
	{
		if(!GetComment(commentID)->IsTextComment())return -1;
		GetComment(commentID)->SetStrComment(comment);
	}
	return commentID;
}

template<class PlotImplT>
int	CCommentsImpl<PlotImplT>::AddComment(const tstring &comment, double x, double y)
{
	int commentID = AddComment(comment, 0, 0);
	GetComment(commentID)->SetDataX(x);
	GetComment(commentID)->SetDataY(y);
	GetComment(commentID)->SetPosByData(true);
	GetComment(commentID)->SetPosition(kCommentDataRegion);
	return commentID;
}

template<class PlotImplT>
int	CCommentsImpl<PlotImplT>::AddPictureComment(HBITMAP hBitmap, int x, int y, int pos)
{
	if(!hBitmap)return -1;
//	if(!IsHandle(hBitmap))return -1;
	
	PlotImplT* pT = static_cast<PlotImplT*>(this);
	CCommentImpl *pc = new CCommentImpl(pT);
	pc->SetCommentBitmap(hBitmap);
	pc->SetPosX(x);
	pc->SetPosY(y);
	pc->SetPosition(pos);
	pc->SetOffset(0, 0);
	pc->SetExcludeTitle(false);
	pc->SetCommentRop(SRCCOPY);

	pc->SetTransparent(false);
	
	pc->SetTextComment(false);
	pc->SetCommentID(this->m_nCurCommentID);
	this->m_vpComment.push_back(pc);
	
	this->m_nCurCommentID++;

#ifdef _DEBUG
	_TRACE(_T("A comment is added.\n"));
	TCHAR str[64];
#	if defined(_MSC_VER) && (_MSC_VER>=1300)
		_stprintf_s(str, 64, _T("Now there is/are %d comments in this plot.\n"), GetCommentsCount());
#else
		_stprintf(str, _T("Now there is/are %d comments in this plot.\n"), GetCommentsCount());
#endif
	_TRACE(str);
#endif

	return this->m_nCurCommentID-1;
}

template<class PlotImplT>
int	CCommentsImpl<PlotImplT>::AddPictureComment(HBITMAP hBitmap, int pos)
{
	return	AddPictureComment(hBitmap, 0, 0, pos);
}

template<class PlotImplT>
int	CCommentsImpl<PlotImplT>::AddPictureComment(HBITMAP hBitmap, int x, int y)
{
	return	AddPictureComment(hBitmap, x, y, kCommentDataRegion);
}

template<class PlotImplT>
int	CCommentsImpl<PlotImplT>::AddPictureComment(HBITMAP hBitmap)
{
	return	AddPictureComment(hBitmap, 0, 0);
}

template<class PlotImplT>
void	CCommentsImpl<PlotImplT>::DrawComments(HDC hDC)
{
	if(!this->m_bCommentsDraw)return;

	CalcPosByData();
	for(unsigned int i=0; i<this->m_vpComment.size(); ++i)
	{
		this->m_vpComment[i]->OnDraw(hDC);
	}
}

template<class PlotImplT>
int		CCommentsImpl<PlotImplT>::GetCommentIdByPoint( HDC hDC, POINT point )
{
	RECT rect;
	unsigned int i;
	for(i=0; i<this->m_vpComment.size(); ++i)
	{
		rect = this->m_vpComment[i]->GetCommentRect(hDC);
		if(PtInRect(&rect, point))
		{
			return this->m_vpComment[i]->GetCommentID();
		}
	}
	return -1;
}

template<class PlotImplT>
int		CCommentsImpl<PlotImplT>::FindSubtitle()
{
	int i, commentID = -1;;
	for(i=0; i<(int)this->m_vpComment.size(); ++i)
	{
		if(!this->m_vpComment[i]->IsTextComment())continue;
		if(this->m_vpComment[i]->IsSubtitle())
		{
			commentID = this->m_vpComment[i]->GetCommentID();
			break;
		}
	}
	return commentID;
}

template<class PlotImplT>
int		CCommentsImpl<PlotImplT>::AddSubtitle(const tstring &subtitle)
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);

	int commentid;
	commentid = FindSubtitle();
	if(commentid<0)
	{
		commentid = AddComment(subtitle);
	}
	CCommentImpl* pCmm = GetComment(commentid);
	if(!pCmm)return -1;
	pCmm->SetPosition(kCommentCenterHigher);
	
	pCmm->SetCommentFont(pT->GetTitleFont());
	pCmm->GetCommentFont().lfHeight *= 0.75;
	
	pCmm->SetCommentColor(RGB(128, 0, 0));
	pCmm->SetBorderShow(false);
	
	pCmm->SetSubtitle(true);
	return commentid;
}

template<class PlotImplT>
void		CCommentsImpl<PlotImplT>::CalcPosByData()
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
	for(int i=0; i<GetCommentsCount(); ++i)
	{
		if(GetAbsComment(i)->IsPosByData())
		{
			if(!GetAbsComment(i)->IsPosRelative())
			{
				pT->DataToLPX(GetAbsComment(i)->GetDataX(), GetAbsComment(i)->GetPosX());
				pT->DataToLPY(GetAbsComment(i)->GetDataY(), GetAbsComment(i)->GetPosY());
			}
			else
			{
				double xRange[2], yRange[2];
				pT->GetLastPlotRange(xRange, yRange);
				pT->DataToLPX(GetAbsComment(i)->GetDataX()+xRange[0], GetAbsComment(i)->GetPosX());
				pT->DataToLPY(GetAbsComment(i)->GetDataY()+yRange[0], GetAbsComment(i)->GetPosY());
			}
		}
	}
}

Declare_Namespace_End
