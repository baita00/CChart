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
#include "PageNote.h"

Declare_Namespace_CChart

template<class PlotImplT>
class CPageNoteImpl : public CPageNote
{
public:
	CPageNoteImpl();
	virtual	~CPageNoteImpl();

protected:
	RECT				AdjustPlotSizeForHeadernote( HDC hDC, const RECT &plotRect );
	RECT				AdjustPlotSizeForFootnote( HDC hDC, const RECT &plotRect );

	RECT				GetHeadernoteRect( HDC hDC );
	RECT				GetFootnoteRect( HDC hDC );
	void				DrawHeadernote( HDC hDC);
	void				DrawFootnote( HDC hDC);

public:
	void				DrawPageNotes( HDC hDC );
};

template<class PlotImplT>
CPageNoteImpl<PlotImplT>::CPageNoteImpl()
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
}

template<class PlotImplT>
CPageNoteImpl<PlotImplT>::~CPageNoteImpl()
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
}

template<class PlotImplT>
RECT	CPageNoteImpl<PlotImplT>::AdjustPlotSizeForHeadernote( HDC hDC, const RECT &plotRect )
{
	RECT pltRect = plotRect;
	if( this->m_strHeadernote != _TEXT("") && this->m_bHeadernoteShow )
	{
		SIZE		tmSize={0,0};
		MyGetTextExtentPoint(hDC, &this->m_lfHeadernoteFont, this->m_strHeadernote, DT_LEFT, &tmSize);
		pltRect.top += tmSize.cy;
	}
	
	return pltRect;
}

template<class PlotImplT>
RECT	CPageNoteImpl<PlotImplT>::AdjustPlotSizeForFootnote( HDC hDC, const RECT &plotRect )
{
	RECT pltRect = plotRect;
	if( this->m_strFootnote != _TEXT("") && this->m_bFootnoteShow )
	{
		SIZE		tmSize={0,0};
		MyGetTextExtentPoint(hDC, &this->m_lfFootnoteFont, this->m_strFootnote, DT_LEFT, &tmSize);
		pltRect.bottom -= tmSize.cy;
	}
	
	return pltRect;
}

template<class PlotImplT>
RECT	CPageNoteImpl<PlotImplT>::GetHeadernoteRect( HDC hDC )
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
	RECT clientRect = pT->GetLastClientRect();

	RECT	headerRect;
	SIZE	tmSize={0,0};
	if( this->m_strHeadernote != _TEXT("") && this->m_bHeadernoteShow )
	{
		MyGetTextExtentPoint(hDC,&this->m_lfHeadernoteFont, this->m_strHeadernote, DT_LEFT, &tmSize);
	}
	headerRect.left = clientRect.left + pT->GetMarginLeft();
	headerRect.right = clientRect.right - pT->GetMarginRight();
	headerRect.top = clientRect.top + pT->GetMarginTop();
	headerRect.bottom = headerRect.top + tmSize.cy;
	
	return headerRect;
}

template<class PlotImplT>
RECT	CPageNoteImpl<PlotImplT>::GetFootnoteRect( HDC hDC )
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
	RECT clientRect = pT->GetLastClientRect();

	RECT	footnoteRect;
	SIZE	tmSize={0,0};
	if( this->m_strFootnote != _TEXT("") && this->m_bFootnoteShow )
	{
		MyGetTextExtentPoint(hDC, &this->m_lfFootnoteFont, this->m_strFootnote, DT_LEFT, &tmSize);
	}
	footnoteRect.left = clientRect.left + pT->GetMarginLeft();
	footnoteRect.right = clientRect.right - pT->GetMarginRight();
	footnoteRect.bottom = clientRect.bottom - pT->GetMarginBottom();
	footnoteRect.top = footnoteRect.bottom - tmSize.cy;
	
	return footnoteRect;
}

template<class PlotImplT>
void	CPageNoteImpl<PlotImplT>::DrawHeadernote( HDC hDC )
{
	if(this->m_bHeadernoteShow)
	{
		RECT headerRect = GetHeadernoteRect(hDC);
		if(this->m_strHeadernote.length()>0)
			DrawTextInRect(hDC, headerRect, this->m_strHeadernote, &this->m_lfHeadernoteFont, TRANSPARENT, this->m_crHeadernoteColor, this->m_nHeadernoteFormat);
	}
}

template<class PlotImplT>
void	CPageNoteImpl<PlotImplT>::DrawFootnote( HDC hDC )
{
	if(this->m_bFootnoteShow)
	{
		RECT footnoteRect = GetFootnoteRect(hDC);
		if(this->m_strFootnote.length()>0)
			DrawTextInRect(hDC, footnoteRect, this->m_strFootnote, &this->m_lfFootnoteFont, TRANSPARENT, this->m_crFootnoteColor, this->m_nFootnoteFormat);
	}
}

template<class PlotImplT>
void	CPageNoteImpl<PlotImplT>::DrawPageNotes( HDC hDC )
{
	
	DrawHeadernote(hDC);
	DrawFootnote(hDC);
	
}

Declare_Namespace_End