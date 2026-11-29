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

#include "PageNote.h"
using namespace NsCChart;

CPageNote::CPageNote()
{
	SetDefaults();
}

CPageNote::~CPageNote()
{

}

void	CPageNote::SetDefaults()
{
	m_bHeadernoteShow = false;
	m_bFootnoteShow= false;
	tstrset(m_strHeadernote, _TEXT("CChart header"));
	tstrset(m_strFootnote, _TEXT("CChart footnote"));
	m_crHeadernoteColor = RGB(128, 128, 128);
	m_crFootnoteColor = RGB(128, 128, 128);
	m_nHeadernoteFormat = DT_BOTTOM | DT_RIGHT;
	m_nFootnoteFormat = DT_BOTTOM | DT_RIGHT;

	HFONT	hFont=CreateFont(16, 0, 0, 0, FW_NORMAL, FALSE, FALSE, 0,
		ANSI_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
		PROOF_QUALITY, DEFAULT_PITCH | FF_SWISS, _TEXT("Arial") );
	GetObject(hFont,sizeof(LOGFONT),&m_lfHeadernoteFont);
	GetObject(hFont,sizeof(LOGFONT),&m_lfFootnoteFont);
	DeleteObject(hFont);
}

void	CPageNote::CopySettings(const CPageNote *src)
{
	DECLARE_MEMBER_SET(HeadernoteShow, b);
	DECLARE_MEMBER_SET(FootnoteShow, b);
	DECLARE_MEMBER_SET(Headernote, str);
	DECLARE_MEMBER_SET(Footnote, str);
	DECLARE_MEMBER_SET(HeadernoteFont, lf);
	DECLARE_MEMBER_SET(FootnoteFont, lf);
	DECLARE_MEMBER_SET(HeadernoteColor, cr);
	DECLARE_MEMBER_SET(FootnoteColor, cr);
	DECLARE_MEMBER_SET(HeadernoteFormat, n);
	DECLARE_MEMBER_SET(FootnoteFormat, n);
}

void	CPageNote::CopyAll(const CPageNote *src)
{
	CopySettings(src);
}

void	CPageNote::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForPageNote);

	DECLARE_SERIAL_MEMBER(HeadernoteShow, b);
	DECLARE_SERIAL_MEMBER(FootnoteShow, b);
	DECLARE_SERIAL_MEMBER(Headernote, str);
	DECLARE_SERIAL_MEMBER(Footnote, str);
	DECLARE_SERIAL_MEMBER(HeadernoteFont, lf);
	DECLARE_SERIAL_MEMBER(FootnoteFont, lf);
	DECLARE_SERIAL_MEMBER(HeadernoteColor, cr);
	DECLARE_SERIAL_MEMBER(FootnoteColor, cr);
	DECLARE_SERIAL_MEMBER(HeadernoteFormat, n);
	DECLARE_SERIAL_MEMBER(FootnoteFormat, n);
}
