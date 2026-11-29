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

#ifndef __GLOBAL_H_122333444455555__
#define __GLOBAL_H_122333444455555__

#include "MyString.h"
#include "CChartNameSpace.h"
#include <windows.h>
#include <prsht.h>
#include <commctrl.h>

/////////////////////////////////////////////////////////////////////////////////////
// For the additional dialogs
#include <vector>

Declare_Namespace_CChart

/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////

const int	nMaxString = 1024;

class CMyLocker;
class CErrHandler;

typedef	tstring	&(GetCustomString)(LPVOID pVoid);

class CGlobal
{
private:
	static	tstring		m_strBuff;
public:
	static	GetCustomString		*CustomStrMyVersion;
	static	LPVOID				m_pParaCustomMyVersion;
	static	GetCustomString		*CustomStrAuthorInfo;
	static	LPVOID				m_pParaCustomAuthorInfo;
	static	GetCustomString		*CustomStrCopyright;
	static	LPVOID				m_pParaCustomCopyright;
	static	GetCustomString		*CustomStrLicense;
	static	LPVOID				m_pParaCustomLicense;
	static	GetCustomString		*CustomStrStatement;
	static	LPVOID				m_pParaCustomStatement;
	static	GetCustomString		*CustomStrContact;
	static	LPVOID				m_pParaCustomContact;
	static	tstring		m_strMyVersion;
	static	tstring		m_strAuthorInfo;
	static	tstring		m_strCopyright;
	static	tstring		m_strLicense;
	static	tstring		m_strStatement;
	static	tstring		m_strContact;
	// Global information
	static	const	tstring		&GetStrMyVersion();
	static	const	tstring		&GetStrAuthorInfo();
	static	const	tstring		&GetStrCopyright();
	static	const	tstring		&GetStrLicense();
	static	const	tstring		&GetStrStatement();
	static	const	tstring		&GetStrContact();

	//
	static	const	tstring		&GetStrUntitle();
	
	// For the loading of prepositioned patterns
	static	bool		m_bLoadDefPatterns;

	// For default axes
	static	bool		m_bAddDefAxes;
	
	// For compilation of dll file
	static	bool		m_bInDll;
	static	tstring		m_strDllName;
	static	HMODULE		MyGetModuleHandle();
	
	// for the data processing menu
	static	bool		m_bShowDataProcessingMenu;

	// langurage choosing
	static	int			m_nLangurage;

	// user init gdi+
	static	void		SetAutoInitGdiPlus(bool bAuto);

	static	void		InitGdiPlus();
	static	void		FreeGdiPlus();
	static	bool		IsGdiPlusInitialized();
	static	long		GetGdiPlusInitCount();

	// tool tip
	static	bool			m_bEnableToolTip;

	// for CChartWnd
	static	bool			m_bContinuePaint, m_bContinueReact;

	// global context menu control
	static	bool			m_bImagePopupMenu;

	static	CMyLocker		m_Locker;
	static	void			MyLock();
	static	void			MyUnlock();
	static	bool			IsBlock();
	static	void			SetBlock(bool block);

	static	CErrHandler		m_ErrHandler;
	static	const	tstring		&GetLastError(bool bReset=false);
	static	void				SetLastError(const tstring &errstring);

	static	tstring			m_strNull;
	static	tstring			m_strAny;
};

class CMyLocker
{
public:
	CMyLocker();
	virtual ~CMyLocker();
	/** @brief enter critical section */
	void	Enter();
	/** @brief leave critical section */
	void	Leave();
protected:
	CRITICAL_SECTION m_criticalsection;
	bool	m_bBlock;
	long	m_nLockCount;
	bool	m_bValid;
public:
	long	GetLockCount();
	bool	IsBlock();
	void	SetBlock(bool block);
};

class CErrHandler
{
protected:
	tstring m_strLastError;
	tstring	m_strAny;
public:
	CErrHandler() { Reset(); }
	virtual	~CErrHandler() {}
	
	void		SetLastError(const tstring &errstring) { this->m_strLastError = errstring; }
	const	tstring&	GetErrString() { return this->m_strLastError; }
	
	const	tstring&	GetLastError(bool bReset=false) { this->m_strAny = this->m_strLastError; if(bReset)this->m_strLastError=_TEXT(""); return this->m_strAny; }
	
	bool	IsError(tstring errstr) { return errstr.length()>0; }
	bool	IsError() { return IsError(this->m_strLastError); }
	
	void	Reset() { this->m_strLastError=_TEXT(""); }
};

Declare_Namespace_End

#endif
