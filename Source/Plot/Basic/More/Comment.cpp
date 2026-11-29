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

#include "Comment.h"

using namespace NsCChart;

CComment::CComment() : m_hCommentBitmap(NULL)
{
	SetDefaults();
}

CComment::~CComment()
{
	DeleteUsedHandles();
}

void	CComment::SetDefaults()
{
	m_bTextComment = true;
	m_nCommentID = 0;

	m_bColorText = false;

	m_bCommentShow = true;

	m_strStrComment = _TEXT("comment");
	HFONT	hFont=CreateFont(36, 0, 0, 0, FW_NORMAL, FALSE, FALSE, 0,
		ANSI_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
		PROOF_QUALITY, DEFAULT_PITCH | FF_SWISS, _TEXT("Arial") );
	GetObject(hFont,sizeof(LOGFONT),&m_lfCommentFont);
	DeleteObject(hFont);
	m_crCommentColor = RGB(64, 64, 64);
	m_bTransparent = true;
	m_crCommentBkColor = RGB(228, 228, 228);
	m_crTransColorLow = RGB(255, 255, 255);
	m_crTransColorHigh = RGB(255, 255, 255);

	m_bBorderShow = false;;
	m_nBorderSize = 2;
	m_nBorderStyle = PS_SOLID;
	m_crBorderColor = RGB(128, 128, 128);
	
	m_nCommentFormat = DT_CENTER;

	m_hCommentBitmap = NULL;
	m_nCommentRop = SRCCOPY;

	m_bPosByData = false;
	m_bPosRelative = false;
	m_fDataX = 0.0;
	m_fDataY = 0.0;
	m_nPosX = 0;
	m_nPosY = 0;
	
	m_nPosition = kCommentCenterHigher;
	m_sizeOffset.cx = 0;
	m_sizeOffset.cy = 0;
	m_bExcludeTitle = true;

	//m_bSubtitle = false;
	m_strCommentFlag = _T("");

	m_bDragMode = false;
	m_bDragEnable = true;
}

void	CComment::DeleteUsedHandles()
{
	if(m_hCommentBitmap)
	{
		DeleteObject(m_hCommentBitmap);
		m_hCommentBitmap = NULL;
	}
}

void	CComment::CopySettings(const CComment *src)
{
	DECLARE_MEMBER_SET(CommentShow, b);
	DECLARE_MEMBER_SET(StrComment, str);
	DECLARE_MEMBER_SET(CommentColor, cr);
	DECLARE_MEMBER_SET(Transparent, b);
	DECLARE_MEMBER_SET(CommentBkColor, cr);
	DECLARE_MEMBER_SET(TransColorLow, cr);
	DECLARE_MEMBER_SET(TransColorHigh, cr);
	
	DECLARE_MEMBER_SET(BorderShow, b);
	DECLARE_MEMBER_SET(BorderSize, n);
	DECLARE_MEMBER_SET(BorderStyle, n);
	DECLARE_MEMBER_SET(BorderColor, cr);
	
	DECLARE_MEMBER_SET(CommentFormat, n);
	
	DECLARE_MEMBER_SET_HBITMAP(CommentBitmap, h);
	DECLARE_MEMBER_SET(CommentRop, n);
	
	DECLARE_MEMBER_SET(PosByData, b);
	DECLARE_MEMBER_SET(PosRelative, b);
	DECLARE_MEMBER_SET(DataX, f);
	DECLARE_MEMBER_SET(DataY, f);
	DECLARE_MEMBER_SET(PosX, n);
	DECLARE_MEMBER_SET(PosY, n);
	
	DECLARE_MEMBER_SET(Position, n);
	DECLARE_MEMBER_SET(ExcludeTitle, b);
	DECLARE_MEMBER_SET(Offset, size);
	
	DECLARE_MEMBER_SET(DragMode, b);
	DECLARE_MEMBER_SET(DragEnable, b);
	
	DECLARE_MEMBER_SET(CommentFlag, str);
	
	DECLARE_MEMBER_SET(TextComment, b);
	DECLARE_MEMBER_SET(CommentID, n);
	DECLARE_MEMBER_SET(CommentFont, lf);
	
	DECLARE_MEMBER_SET(ColorText, b);
}

void	CComment::CopyAll(const CComment *src)
{
	CopySettings(src);
}

void	CComment::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForComment);

	DECLARE_SERIAL_MEMBER(CommentShow, b);
	DECLARE_SERIAL_MEMBER(StrComment, str);
	DECLARE_SERIAL_MEMBER(CommentColor, cr);
	DECLARE_SERIAL_MEMBER(Transparent, b);
	DECLARE_SERIAL_MEMBER(CommentBkColor, cr);
	DECLARE_SERIAL_MEMBER(TransColorLow, cr);
	DECLARE_SERIAL_MEMBER(TransColorHigh, cr);
	
	DECLARE_SERIAL_MEMBER(BorderShow, b);
	DECLARE_SERIAL_MEMBER(BorderSize, n);
	DECLARE_SERIAL_MEMBER(BorderStyle, n);
	DECLARE_SERIAL_MEMBER(BorderColor, cr);
	
	DECLARE_SERIAL_MEMBER(CommentFormat, n);
	
	/* [FIX M2] advance the bitmap-name counter so multiple picture comments
	   no longer all write/read Comment_Bitmap_1.bmp.  Load reads the exact name
	   back from the archive stream, so the counter is advanced on STORE only. */
	static int cnt=1;
	tstring fileName;
	tostringstream ostr;
	ostr.str(_TEXT(""));
	ostr<<_TEXT("Comment_Bitmap_")<<cnt<<_TEXT(".bmp");
	fileName = ostr.str();
	ar.SetCurName(fileName);
	DECLARE_SERIAL_MEMBER(CommentBitmap, h);
	if(ar.IsStoreing())++cnt;
	DECLARE_SERIAL_MEMBER(CommentRop, n);
	
	DECLARE_SERIAL_MEMBER(PosByData, b);
	DECLARE_SERIAL_MEMBER(PosRelative, b);
	DECLARE_SERIAL_MEMBER(DataX, f);
	DECLARE_SERIAL_MEMBER(DataY, f);
	DECLARE_SERIAL_MEMBER(PosX, n);
	DECLARE_SERIAL_MEMBER(PosY, n);
	
	DECLARE_SERIAL_MEMBER(Position, n);
	DECLARE_SERIAL_MEMBER(ExcludeTitle, b);
	DECLARE_SERIAL_MEMBER(Offset, size);
	
	DECLARE_SERIAL_MEMBER(DragMode, b);
	DECLARE_SERIAL_MEMBER(DragEnable, b);
	
	DECLARE_SERIAL_MEMBER(CommentFlag, str);
	
	DECLARE_SERIAL_MEMBER(TextComment, b);
	DECLARE_SERIAL_MEMBER(CommentID, n);
	DECLARE_SERIAL_MEMBER(CommentFont, lf);
	
	DECLARE_SERIAL_MEMBER(ColorText, b);
}

