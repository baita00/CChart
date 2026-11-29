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

#ifndef __CMYMEMDC_H__
#define __CMYMEMDC_H__

#include <windows.h>
#include "CChartNameSpace.h"

Declare_Namespace_CChart

class CMemoryDC
{
public:
	CMemoryDC();
	CMemoryDC(HDC hDC, HBITMAP hBitmap = NULL, const RECT *lpRect = NULL);
	virtual ~CMemoryDC();

public:
	void			Update();
	bool			CheckCompatibility(HBITMAP hBitmap);

public:
    // Allow usage as a Handle    
    operator HDC();
	// Allow usage as a pointer    
    CMemoryDC* operator->();  
    // Allow usage as a pointer    
    operator CMemoryDC*();

protected:
	struct			stParaMemoryDC;
	stParaMemoryDC	*m_pPara;

public:
	HDC				m_hOriginDC;
	HDC				m_hDC;
	// update when destruction
	bool			m_bAutoUpdate;

public:
	void			CreateMemDC(HDC hDC, HBITMAP hBitmap, const RECT *lpRect);

public:
	static	HBITMAP	CopyHBitmap(HBITMAP hSourceHbitmap);
};

class	CMyMemDC : public CMemoryDC
{
public:
	CMyMemDC();
	CMyMemDC(HDC hDC, HBITMAP hBitmap = NULL, const RECT *lpRect = NULL);
	virtual	~CMyMemDC();

public:
	static bool	IsDeepMode();
	static void	SetDeepMode(bool deep);
};

//Get original dc from the memdc
//Here the hMemDC is get from CMemoryDC, but cannot get back
HDC		RestoreFromMemDC(HDC hMemDC);
bool	IsMemDC(HDC hDC);

Declare_Namespace_End

#endif