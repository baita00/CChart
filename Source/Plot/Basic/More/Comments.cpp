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

#include "Comments.h"

using namespace NsCChart;

CComments::CComments()
{
	SetDefaults();
}

CComments::~CComments()
{
	DeleteComments();
}

void	CComments::SetDefaults()
{
	m_nCurCommentID = 0;
	m_bCommentsDraw = true;
}

void	CComments::CopySettings(const CComments *src)
{
	//std::vector<CAxisImpl *>	m_vpAxis;
	DeleteComments();
	size_t nComments = src->GetCommentsCount();
	m_vpComment.resize(nComments);
	for(size_t i=0; i<nComments; ++i)
	{
		m_vpComment[i] = new CCommentImpl(0);
		m_vpComment[i]->SetPlot(GetCommentPlot());
		m_vpComment[i]->CopySettings(src->GetAbsCommentConst((int)i));
	}
	
	DECLARE_MEMBER_SET(CurCommentID, n);
	DECLARE_MEMBER_SET(CommentsDraw, b);
}

void	CComments::CopyAll(const CComments *src)
{
	CopySettings(src);
}

void	CComments::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForComments);

	DECLARE_SERIAL_MEMBER(CurCommentID, n);
	DECLARE_SERIAL_MEMBER(CommentsDraw, b);

	int m_nComments = GetCommentsCount();
	DECLARE_SERIAL_MEMBER(Comments, n);
	if(!ar.IsStoreing())
	{
		DeleteComments();
		m_vpComment.resize(m_nComments);
		for(int i=0; i<m_nComments; ++i)
		{
			m_vpComment[i] = new CCommentImpl(0);
			m_vpComment[i]->SetPlot(GetCommentPlot());
		}
	}
	for(int i=0; i<m_nComments; ++i)
	{
		m_vpComment[i]->Serialize(ar);
	}
}

void	CComments::DeleteComments()
{
	while( GetCommentsCount() >0 )
	{
		DeleteComment(0);
	}
}

void	CComments::DeleteComment(int commentIndex)
{
	if(commentIndex<0 || commentIndex>=GetCommentsCount())return;
	delete m_vpComment[commentIndex];
	m_vpComment.erase(m_vpComment.begin() + commentIndex);

#ifdef _DEBUG
	_TRACE(_T("A comment is deleted.\n"));
	TCHAR str[64];
#	if defined(_MSC_VER) && (_MSC_VER>=1300)
	_stprintf_s(str, 64, _T("Now there is/are %d comments in this plot.\n"), GetCommentsCount());
#	else
	_stprintf(str, _T("Now there is/are %d comments in this plot.\n"), GetCommentsCount());
#	endif
	_TRACE(str);
#endif
}

int		CComments::GetCommentIndex(int commentID)
{
	int i;
	for(i=0; i<(int)m_vpComment.size(); ++i)
	{
		if(m_vpComment[i]->GetCommentID() == commentID)return i;
	}
	return -1;
}

int		CComments::GetCommentID(int index)
{
	if(index>=0 && index<(int)m_vpComment.size())
	{
		return m_vpComment[index]->GetCommentID();
	}
	else
	{
		return -1;
	}
}

int		CComments::FindCommentIDByFlag(tstring flag)
{
	int i;
	for(i=0; i<(int)m_vpComment.size(); ++i)
	{
		if(m_vpComment[i]->GetCommentFlag() == flag)
			return GetCommentID(i);
	}
	return -1;
}

CCommentImpl*	CComments::GetCommentByFlag(tstring flag)
{
	int commentID = FindCommentIDByFlag(flag);
	if(commentID<0)return 0;
	else return GetComment(commentID);
}

void		CComments::UnsetCommentsDragMode()
{
	unsigned int i;
	for(i=0; i<m_vpComment.size(); ++i)
	{
		m_vpComment[i]->SetDragMode(false);
	}
}

int			CComments::GetCommentDragModeID()
{
	unsigned int i;
	for(i=0; i<m_vpComment.size(); ++i)
	{
		if(m_vpComment[i]->IsDragMode())
		{
			return m_vpComment[i]->GetCommentID();
		}
	}
	return -1;
}
