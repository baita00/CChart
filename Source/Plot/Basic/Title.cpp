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

#include "Title.h"
#include "Plot.h"
#include "PlotUtility.h"

using namespace NsCChart;

CTitle::CTitle() : m_hTitlePattern(0)
{
	SetDefaults();
}

CTitle::~CTitle()
{
	DeleteUsedHandles();
}

void	CTitle::SetDefaults()
{
	m_bTitleShow		=	true;
	m_strTitle			=	_TEXT("");

	HFONT	hFont=CreateFont(36, 0, 0, 0, FW_NORMAL, FALSE, FALSE, 0,
		ANSI_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
		PROOF_QUALITY, DEFAULT_PITCH | FF_SWISS, _TEXT("Arial") );
	GetObject(hFont,sizeof(LOGFONT),&m_lfTitleFont);
	DeleteObject(hFont);
	
#ifndef	DEFAULT_WHITE_BACKGROUND
	// Default is black background
	m_crTitleColor		= RGB( 245, 245, 245 );
#else
	m_crTitleColor		= RGB( 10, 10, 10 );
#endif

	m_nTitlePosition	=	kPositionT;
	m_nTitleOrientation	=	kOrientationLR;

	m_nTitleBrushType = kBrushNull;
	m_crTitleBgColor = RGB(128, 128, 128);
	m_nTitleHatchStyle = HS_CROSS;
	m_crTitleHatchColor = RGB(128, 128, 128);
	if(m_hTitlePattern)
	{
		DeleteObject(m_hTitlePattern);
		m_hTitlePattern = 0;
	}
	m_bTitleBorderShow	=	false;
	m_crTitleBorderColor	=	RGB(64, 64, 64);
	m_nTitleBorderSize	=	2;
	m_nTitleBorderStyle	=	PS_SOLID;

	m_nTitleAlignment	=	0;
	m_nTitleGap			=	3;

	m_bTitleRectShow	=	false;
	m_nTitleRectLineSize	=	1;
	m_nTitleRectLineStyle	=PS_SOLID;

	m_bLightTitle		=	false;
	m_bSelectTitle		=	false;

	m_nTitleSLShow		=	kSLShowEdge;

	m_bReactTitle		=	true;

	m_bForceUpdateTitle =	true;
}

void	CTitle::DeleteUsedHandles()
{
	if(m_hTitlePattern)
	{
		DeleteObject(m_hTitlePattern);
		m_hTitlePattern = 0;
	}
}

void		CTitle::CopySettings(const CTitle *src)
{
	DECLARE_MEMBER_SET(TitleShow, b);
	DECLARE_MEMBER_SET(Title, str);
	DECLARE_MEMBER_SET(TitleFont, lf);

	DECLARE_MEMBER_SET(TitleColor, cr);
	DECLARE_MEMBER_SET(TitlePosition, n);
	DECLARE_MEMBER_SET(TitleOrientation, n);

	DECLARE_MEMBER_SET(TitleBrushType, n);
	DECLARE_MEMBER_SET(TitleBgColor, cr);
	DECLARE_MEMBER_SET(TitleHatchStyle, n);
	DECLARE_MEMBER_SET(TitleHatchColor, cr);

	DECLARE_MEMBER_SET_HBITMAP(TitlePattern, h);
	DECLARE_MEMBER_SET(TitleBorderShow, b);
	DECLARE_MEMBER_SET(TitleBorderColor, cr);
	DECLARE_MEMBER_SET(TitleBorderSize, n);
	DECLARE_MEMBER_SET(TitleBorderStyle, n);

	DECLARE_MEMBER_SET(TitleAlignment, n);
	DECLARE_MEMBER_SET(TitleGap, n);

	DECLARE_MEMBER_SET(TitleRectShow, b);
	DECLARE_MEMBER_SET(TitleRectLineSize, n);
	DECLARE_MEMBER_SET(TitleRectLineStyle, n);

	DECLARE_MEMBER_SET(LightTitle, b);
	DECLARE_MEMBER_SET(SelectTitle, b);

	DECLARE_MEMBER_SET(TitleSLShow, n);
	DECLARE_MEMBER_SET(ReactTitle, b);

	DECLARE_MEMBER_SET(ForceUpdateTitle, b);
}

void		CTitle::CopyAll(const CTitle *src)
{
	CopySettings(src);
}

void		CTitle::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForTitle);

	DECLARE_SERIAL_MEMBER(TitleShow, b);
	DECLARE_SERIAL_MEMBER(Title, str);
	DECLARE_SERIAL_MEMBER(TitleFont, lf);
	
	DECLARE_SERIAL_MEMBER(TitleColor, cr);
	DECLARE_SERIAL_MEMBER(TitlePosition, n);
	DECLARE_SERIAL_MEMBER(TitleOrientation, n);
	
	DECLARE_SERIAL_MEMBER(TitleBrushType, n);
	DECLARE_SERIAL_MEMBER(TitleBgColor, cr);
	DECLARE_SERIAL_MEMBER(TitleHatchStyle, n);
	DECLARE_SERIAL_MEMBER(TitleHatchColor, cr);
	
	ar.SetCurName(_TEXT("Title_Pattern_1.bmp"));
	DECLARE_SERIAL_MEMBER(TitlePattern, h);
	DECLARE_SERIAL_MEMBER(TitleBorderShow, b);
	DECLARE_SERIAL_MEMBER(TitleBorderColor, cr);
	DECLARE_SERIAL_MEMBER(TitleBorderSize, n);
	DECLARE_SERIAL_MEMBER(TitleBorderStyle, n);
	
	DECLARE_SERIAL_MEMBER(TitleAlignment, n);
	DECLARE_SERIAL_MEMBER(TitleGap, n);
	
	DECLARE_SERIAL_MEMBER(TitleRectShow, b);
	DECLARE_SERIAL_MEMBER(TitleRectLineSize, n);
	DECLARE_SERIAL_MEMBER(TitleRectLineStyle, n);
	
	DECLARE_SERIAL_MEMBER(LightTitle, b);
	DECLARE_SERIAL_MEMBER(SelectTitle, b);
	
	DECLARE_SERIAL_MEMBER(TitleSLShow, n);
	DECLARE_SERIAL_MEMBER(ReactTitle, b);

	DECLARE_SERIAL_MEMBER(ForceUpdateTitle, b);
}
