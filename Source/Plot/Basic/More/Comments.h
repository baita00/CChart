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

#include "CommentImpl.h"
#include <vector>

Declare_Namespace_CChart

class CPlotImpl;

class	CComments
{
public:
	CComments();
	virtual	~CComments();

	DECLARE_MYSERIAL(CComments);
protected:
	void	SetDefaults();

	DECLARE_SETTING_FUNCS(CComments);

	void	DeleteComments();
	void	DeleteComment(int commentIndex);
	virtual	CPlotImpl	*GetCommentPlot()=0;

protected:
	std::vector<CCommentImpl *>	m_vpComment;
	int		m_nCurCommentID;

	DECLARE_FIELD_BOOL_V(bool, CommentsDraw, b);

public:
	int		GetCommentIndex(int commentID);
	int		GetCommentID(int index);

	int		FindCommentIDByFlag(tstring flag);
	CCommentImpl*	GetCommentByFlag(tstring flag);

public:
	void				UnsetCommentsDragMode();
	int					GetCommentDragModeID();
	inline bool			IsCommentDragMode( int commentID ) { int i = GetCommentIndex(commentID); if( i < 0 ) return 0; else return this->m_vpComment[i]->IsDragMode(); }
	inline void			SetCommentDragMode( int commentID, bool drag ) { int i = GetCommentIndex(commentID); if( i < 0 ) return; else this->m_vpComment[i]->SetDragMode(drag); }

public:
	inline	int				GetCommentsCount( )const{ return (int)this->m_vpComment.size(); }
	inline	CCommentImpl	*GetAbsComment( int which ) { if( which >= 0 && which < (int)this->m_vpComment.size() ) return this->m_vpComment[which]; else return NULL; }
	inline	CCommentImpl	*GetAbsCommentConst( int which )const { if( which >= 0 && which < (int)this->m_vpComment.size() ) return this->m_vpComment[which]; else return NULL; }
	inline	CCommentImpl	*GetComment(int commentID) {int index = GetCommentIndex(commentID); if(index>=0)return this->m_vpComment[index]; else return 0; }
	inline	std::vector<CCommentImpl *>	&GetComments(){return this->m_vpComment;}
	inline	SIZE			&GetCommentOffset(int commentID){int index = GetCommentIndex(commentID); if(index>=0)return this->m_vpComment[index]->GetOffset(); else {static SIZE zs = {0, 0}; return zs; } }

};

Declare_Namespace_End
