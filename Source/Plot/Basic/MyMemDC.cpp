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

#include "MyMemDC.h"
#include "Renderring/RenderActions.h"	/* [DX-P6C-include] */
using NsCChart::BitBltGuarded;	/* [DX-P6C-include] */
using NsCChart::StretchBltGuarded;	/* [DX-P6C-include] */
using NsCChart::AlphaBlendGuarded;	/* [DX-P6C-include] */
using NsCChart::PlgBltGuarded;	/* [DX-P6C-include] */
#include <vector>
using namespace std;
using namespace NsCChart;

Declare_Namespace_CChart

//////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////

struct CMemoryDC::stParaMemoryDC
{
	RECT			m_rtRect;
	HBITMAP			m_hBmp;
	HBITMAP			m_hOldBmp;

	stParaMemoryDC()
	{
		m_hBmp = 0;
		m_hOldBmp = 0;
		SetRectEmpty(&m_rtRect);
	};
};

CMemoryDC::CMemoryDC() : m_hDC(0), m_hOriginDC(0), m_bAutoUpdate(true), m_pPara(new stParaMemoryDC)
{
}

CMemoryDC::CMemoryDC(HDC hDC, HBITMAP hBitmap, const RECT *lpRect) : m_hDC(0), m_hOriginDC(0), m_bAutoUpdate(true), m_pPara(new stParaMemoryDC)
{
	CreateMemDC(hDC, hBitmap, lpRect);
}

CMemoryDC::~CMemoryDC()
{
	if(m_bAutoUpdate)Update();

	if(m_hDC && m_pPara->m_hOldBmp)SelectObject(m_hDC, m_pPara->m_hOldBmp);
	if(m_pPara && m_pPara->m_hBmp)DeleteObject(m_pPara->m_hBmp);
	if(m_hDC)DeleteDC(m_hDC);

	if(m_pPara)
	{
		delete m_pPara;
		m_pPara = 0;
	}
}

CMemoryDC::operator HDC()
{
	return this->m_hDC;
}

CMemoryDC* CMemoryDC::operator->()
{
	return this;
}

CMemoryDC::operator CMemoryDC*()
{
	return this;
}

void		CMemoryDC::Update()
{
	if(m_hDC && m_hOriginDC)
	{
		if(!BitBltGuarded(m_hOriginDC, m_pPara->m_rtRect.left, m_pPara->m_rtRect.top, m_pPara->m_rtRect.right - m_pPara->m_rtRect.left, m_pPara->m_rtRect.bottom - m_pPara->m_rtRect.top, m_hDC, m_pPara->m_rtRect.left, m_pPara->m_rtRect.top, SRCCOPY)) BitBlt(m_hOriginDC, m_pPara->m_rtRect.left, m_pPara->m_rtRect.top, m_pPara->m_rtRect.right - m_pPara->m_rtRect.left, m_pPara->m_rtRect.bottom - m_pPara->m_rtRect.top, m_hDC, m_pPara->m_rtRect.left, m_pPara->m_rtRect.top, SRCCOPY) /* [DX-P6C-blt] */;
	}
}

bool		CMemoryDC::CheckCompatibility(HBITMAP hBitmap)
{
	BITMAP bm, bmMem;
	GetObject(hBitmap, sizeof(BITMAP), &bm);
	GetObject(m_pPara->m_hBmp, sizeof(BITMAP), &bmMem);

	return bm.bmWidth == bmMem.bmWidth && bm.bmHeight == bmMem.bmHeight;
}

void		CMemoryDC::CreateMemDC(HDC hDC, HBITMAP hBitmap, const RECT *lpRect)
{
	//Get rect
	if(!lpRect)
	{
		::GetClipBox(hDC, &m_pPara->m_rtRect);
	}
	else
	{
		m_pPara->m_rtRect = *lpRect;
	}
	
	// Create memory dc
	m_hDC = CreateCompatibleDC(hDC);
	//LPtoDP(hDC, (LPPOINT)&m_pPara->m_rtRect, 2);
	
	if(hBitmap)
	{
		m_pPara->m_hBmp = CopyHBitmap(hBitmap);
		m_pPara->m_hOldBmp = (HBITMAP)SelectObject(m_hDC, m_pPara->m_hBmp);
	}
	else
	{
		m_pPara->m_hBmp = CreateCompatibleBitmap(hDC, m_pPara->m_rtRect.right - m_pPara->m_rtRect.left, m_pPara->m_rtRect.bottom - m_pPara->m_rtRect.top);
		m_pPara->m_hOldBmp = (HBITMAP)SelectObject(m_hDC, m_pPara->m_hBmp);
		
		// Fill the memory dc with the contents of the original dc
		//BitBlt(m_hDC, m_pPara->m_rtRect.left, m_pPara->m_rtRect.top, m_pPara->m_rtRect.right - m_pPara->m_rtRect.left, m_pPara->m_rtRect.bottom - m_pPara->m_rtRect.top, 
		if(!BitBltGuarded(m_hDC, 0, 0, m_pPara->m_rtRect.right - m_pPara->m_rtRect.left, m_pPara->m_rtRect.bottom - m_pPara->m_rtRect.top, hDC, m_pPara->m_rtRect.left, m_pPara->m_rtRect.top, SRCCOPY)) BitBlt(m_hDC, 0, 0, m_pPara->m_rtRect.right - m_pPara->m_rtRect.left, m_pPara->m_rtRect.bottom - m_pPara->m_rtRect.top, hDC, m_pPara->m_rtRect.left, m_pPara->m_rtRect.top, SRCCOPY) /* [DX-P6C-blt] */;
	}
	
	// set window property
	SetMapMode(m_hDC, GetMapMode(hDC));
	
	SIZE someSize;
	GetWindowExtEx(hDC, &someSize);
	SetWindowExtEx(m_hDC, someSize.cx, someSize.cy, NULL);
	GetViewportExtEx(hDC, &someSize);
	SetViewportExtEx(m_hDC, someSize.cx, someSize.cy, NULL);
	
	//DPtoLP(hDC, (LPPOINT)&m_pPara->m_rtRect, 2);
	SetWindowOrgEx(m_hDC, m_pPara->m_rtRect.left, m_pPara->m_rtRect.top, NULL);
	//SetWindowOrgEx(m_hDC, 0, 0, NULL);

	SetBkMode(m_hDC, GetBkMode(hDC));//TRANSPARENT);
	
	// destination DC
	m_hOriginDC = hDC;
}

HBITMAP	CMemoryDC::CopyHBitmap(HBITMAP hSourceHbitmap)
{
	HDC sourceDC; 
	HDC destDC; 
	sourceDC = CreateCompatibleDC(NULL); 
	destDC = CreateCompatibleDC(NULL); 
	//The bitmap information. 
	BITMAP bm = {0}; 
	//Get the bitmap information. 
	::GetObject(hSourceHbitmap, sizeof(bm), &bm); 
	// Create a bitmap to hold the result 
	HBITMAP hbmResult = ::CreateCompatibleBitmap(destDC, bm.bmWidth, bm.bmHeight); 
	
	HBITMAP hbmOldSource = (HBITMAP)SelectObject(sourceDC, hSourceHbitmap); 
	HBITMAP hbmOldDest = (HBITMAP)SelectObject(destDC, hbmResult); 
	if(!BitBltGuarded(destDC, 0, 0, bm.bmWidth, bm.bmHeight, sourceDC, 0, 0, SRCCOPY )) BitBlt(destDC, 0, 0, bm.bmWidth, bm.bmHeight, sourceDC, 0, 0, SRCCOPY ) /* [DX-P6C-blt] */; 
	
	// Restore DCs 
	SelectObject(sourceDC, hbmOldSource); 
	SelectObject(destDC, hbmOldDest); 
	DeleteDC(sourceDC);   // [FIX G2] HDC 必须用 DeleteDC 释放；原 DeleteObject 对 HDC 是空操作，导致内存 DC 泄漏
	DeleteDC(destDC); 
	
	return hbmResult; 
}

//////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////

static	vector<CMyMemDC *> vpMemDC;
static	bool	bDeepMode = false;

int FindMemDC(CMyMemDC *pMemDC)
{
	for(int i=0; i<(int)vpMemDC.size(); ++i)
	{
		if(vpMemDC[i] == pMemDC)
		{
			return i;
		}
	}
	return -1;
}

int	FindMemDC(HDC hMemDC)
{
	for(int i=0; i<(int)vpMemDC.size(); ++i)
	{
		if(vpMemDC[i]->m_hDC == hMemDC)
		{
			return i;
		}
	}
	return -1;
}

CMyMemDC::CMyMemDC()
{
	vpMemDC.push_back(this);
}

CMyMemDC::CMyMemDC(HDC hDC, HBITMAP hBitmap, const RECT *lpRect) :  CMemoryDC(bDeepMode?hDC:RestoreFromMemDC(hDC), hBitmap, lpRect)
{
	/* [FIX BG-1] A sample-level memory DC must start from the system window
	   colour. Some legacy samples suppress WM_ERASEBKGND and rely on this DC
	   to clear the client area; without it, stale pixels/desktop bleed through
	   around the individual instrument rectangles. */
	if(m_hDC && m_pPara && hBitmap == NULL &&
		m_pPara->m_rtRect.right > m_pPara->m_rtRect.left &&
		m_pPara->m_rtRect.bottom > m_pPara->m_rtRect.top)
	{
		HBRUSH hBgBrush = GetSysColorBrush(COLOR_WINDOW);
		if(hBgBrush)FillRect(m_hDC, &m_pPara->m_rtRect, hBgBrush);
	}
	vpMemDC.push_back(this);
}

CMyMemDC::~CMyMemDC()
{
	int idx = FindMemDC(this);
	if(idx>=0)
	{
		vpMemDC.erase(vpMemDC.begin()+idx);
	}
}

bool	CMyMemDC::IsDeepMode()
{
	return bDeepMode;
}

void	CMyMemDC::SetDeepMode(bool deep)
{
	bDeepMode = deep;
}

//////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////

HDC	RestoreHDC(HDC hMemDC)
{
	int idx = FindMemDC(hMemDC);
	if(idx>=0)
	{
		return vpMemDC[idx]->m_hOriginDC;
	}
	else
	{
		return hMemDC;
	}
}


HDC	RestoreFromMemDC(HDC hMemDC)
{
	bool bMem;
	HDC hOri, hMem;
	hMem = hMemDC;
	do 
	{
		hOri = RestoreHDC(hMem);
		bMem = (hOri != hMem);
		
		hMem = hOri;
	} while (bMem);
	return hOri;
}

bool	IsMemDC(HDC hDC)
{
	return FindMemDC(hDC)>=0;
}

Declare_Namespace_End
