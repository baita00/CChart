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

#include "MyGdiPlus.h"
#include "MyDeclares.h"
#include "Global.h"
#include "../Resources/PlotResources.h"

using namespace NsCChart;

/////////////////////////////////////////////////////////////////////////
// Class CGlobal static members

bool	CGlobal::m_bInDll = false;
#ifdef _DEBUG
#	if defined(_UNICODE) || defined(UNICODE)
tstring	CGlobal::m_strDllName = _TEXT("CChartud.dll");
#	else
tstring	CGlobal::m_strDllName = _TEXT("CChartd.dll");
#	endif
#else
#	if defined(_UNICODE) || defined(UNICODE)
tstring	CGlobal::m_strDllName = _TEXT("CChartu.dll");
#	else
tstring	CGlobal::m_strDllName = _TEXT("CChart.dll");
#	endif
#endif

tstring CGlobal::m_strBuff = _T("");

GetCustomString	*CGlobal::CustomStrMyVersion = 0;
LPVOID	CGlobal::m_pParaCustomMyVersion = 0;
GetCustomString	*CGlobal::CustomStrAuthorInfo = 0;
LPVOID	CGlobal::m_pParaCustomAuthorInfo = 0;
GetCustomString	*CGlobal::CustomStrCopyright = 0;
LPVOID	CGlobal::m_pParaCustomCopyright = 0;
GetCustomString	*CGlobal::CustomStrLicense = 0;
LPVOID	CGlobal::m_pParaCustomLicense = 0;
GetCustomString	*CGlobal::CustomStrStatement = 0;
LPVOID	CGlobal::m_pParaCustomStatement = 0;
GetCustomString	*CGlobal::CustomStrContact = 0;
LPVOID	CGlobal::m_pParaCustomContact = 0;

tstring	CGlobal::m_strMyVersion = _T("");
tstring	CGlobal::m_strAuthorInfo = _T("");
tstring	CGlobal::m_strCopyright = _T("");
tstring	CGlobal::m_strLicense = _T("");
tstring	CGlobal::m_strStatement = _T("");
tstring	CGlobal::m_strContact = _T("");

bool	CGlobal::m_bLoadDefPatterns = true;
bool	CGlobal::m_bAddDefAxes = false;

bool	CGlobal::m_bShowDataProcessingMenu = false;

int		CGlobal::m_nLangurage = kLangChinese;

bool	CGlobal::m_bEnableToolTip = false;

bool	CGlobal::m_bContinuePaint = false;
bool	CGlobal::m_bContinueReact = true;

bool	CGlobal::m_bImagePopupMenu = true;

CMyLocker	CGlobal::m_Locker;
CErrHandler	CGlobal::m_ErrHandler;

tstring	CGlobal::m_strNull = _T("");
tstring	CGlobal::m_strAny = _T("");

/////////////////////////////////////////////////////////////////////////
// Class CGlobal static members functions

const	tstring	&CGlobal::GetStrMyVersion()
{
	if(CustomStrMyVersion)
	{
		return (*CustomStrMyVersion)(m_pParaCustomMyVersion);
	}
	else if(m_strMyVersion.length()>0)
	{
		return m_strMyVersion;
	}
	TCHAR str[nMaxString] = {0};
	switch(m_nLangurage)
	{
	case kLangEnglish:
		LoadString(MyGetModuleHandle(), IDS_STRING_VERSION, str, nMaxString);
		break;
	case kLangChinese:
		LoadString(MyGetModuleHandle(), IDS_STRING_VERSION_C, str, nMaxString);
		break;
	}
	m_strBuff = str;
	return m_strBuff;
}

const tstring	&CGlobal::GetStrAuthorInfo()
{
	if(CustomStrAuthorInfo)
	{
		return (*CustomStrAuthorInfo)(m_pParaCustomAuthorInfo);
	}
	else if(m_strAuthorInfo.length()>0)
	{
		return m_strAuthorInfo;
	}

	TCHAR str[nMaxString] = {0};
	switch(m_nLangurage)
	{
	case kLangEnglish:
		LoadString(MyGetModuleHandle(), IDS_STRING_AUTHOR, str, nMaxString);
		break;
	case kLangChinese:
		LoadString(MyGetModuleHandle(), IDS_STRING_AUTHOR_C, str, nMaxString);
		break;
	}
	m_strBuff = str;
	return m_strBuff;
}

const tstring	&CGlobal::GetStrCopyright()
{
	if(CustomStrCopyright)
	{
		return (*CustomStrCopyright)(m_pParaCustomCopyright);
	}
	else if(m_strCopyright.length()>0)
	{
		return m_strCopyright;
	}

	TCHAR str[nMaxString] = {0};
	switch(m_nLangurage)
	{
	case kLangEnglish:
		LoadString(MyGetModuleHandle(), IDS_STRING_COPYRIGHT, str, nMaxString);
		break;
	case kLangChinese:
		LoadString(MyGetModuleHandle(), IDS_STRING_COPYRIGHT_C, str, nMaxString);
		break;
	}
	m_strBuff = str;
	return m_strBuff;
}

const tstring	&CGlobal::GetStrLicense()
{
	if(CustomStrLicense)
	{
		return (*CustomStrLicense)(m_pParaCustomLicense);
	}
	else if(m_strLicense.length()>0)
	{
		return m_strLicense;
	}

	TCHAR str[nMaxString] = {0};
	switch(m_nLangurage)
	{
	case kLangEnglish:
		LoadString(MyGetModuleHandle(), IDS_STRING_LICENSE, str, nMaxString);
		break;
	case kLangChinese:
		LoadString(MyGetModuleHandle(), IDS_STRING_LICENSE_C, str, nMaxString);
		break;
	}
	m_strBuff = str;
	return m_strBuff;
}

const tstring	&CGlobal::GetStrStatement()
{
	if(CustomStrStatement)
	{
		return (*CustomStrStatement)(m_pParaCustomStatement);
	}
	else if(m_strStatement.length()>0)
	{
		return m_strStatement;
	}

	TCHAR str[nMaxString] = {0};
	switch(m_nLangurage)
	{
	case kLangEnglish:
		LoadString(MyGetModuleHandle(), IDS_STRING_STATEMENT, str, nMaxString);
		break;
	case kLangChinese:
		LoadString(MyGetModuleHandle(), IDS_STRING_STATEMENT_C, str, nMaxString);
		break;
	}
	m_strBuff = str;
	return m_strBuff;
}

const tstring	&CGlobal::GetStrContact()
{
	if(CustomStrContact)
	{
		return (*CustomStrContact)(m_pParaCustomContact);
	}
	else if(m_strContact.length()>0)
	{
		return m_strContact;
	}

	TCHAR str[nMaxString] = {0};
	switch(m_nLangurage)
	{
	case kLangEnglish:
		LoadString(MyGetModuleHandle(), IDS_STRING_CONTACT, str, nMaxString);
		break;
	case kLangChinese:
		LoadString(MyGetModuleHandle(), IDS_STRING_CONTACT_C, str, nMaxString);
		break;
	}
	m_strBuff = str;
	return m_strBuff;
}

const tstring	&CGlobal::GetStrUntitle()
{
	switch(m_nLangurage)
	{
	case kLangEnglish:
		m_strBuff = _TEXT("Untitled");
		break;
	case kLangChinese:
		m_strBuff = _TEXT("未命名");
		break;
	default:
		m_strBuff = _TEXT("");
		break;
	}
	return m_strBuff;
}

HMODULE	CGlobal::MyGetModuleHandle()
{
	if(!m_bInDll)
	{
		return GetModuleHandle(NULL);
	}
	else
	{
		return GetModuleHandle(m_strDllName.c_str());
	}
}

bool	bInitGP = true;

void	CGlobal::SetAutoInitGdiPlus(bool bAuto)
{
	bInitGP = bAuto;
}

static CInitGDIPlus InitGDIPlus_Controller(bInitGP);

void	CGlobal::InitGdiPlus()
{
	InitGDIPlus_Controller.Initialize();
}

void	CGlobal::FreeGdiPlus()
{
	InitGDIPlus_Controller.Deinitialize();
}

bool	CGlobal::IsGdiPlusInitialized()
{
	return InitGDIPlus_Controller.IsInitialized();
}

long	CGlobal::GetGdiPlusInitCount()
{
	return InitGDIPlus_Controller.GetInitCount();
}

void	CGlobal::MyLock()
{
	m_Locker.Enter();
}

void	CGlobal::MyUnlock()
{
	m_Locker.Leave();
}

bool	CGlobal::IsBlock()
{
	return m_Locker.IsBlock();
}

void	CGlobal::SetBlock(bool block)
{
	m_Locker.SetBlock(block);
}

const	tstring	&CGlobal::GetLastError(bool bReset)
{
	return m_ErrHandler.GetLastError(bReset);
}
void	CGlobal::SetLastError(const tstring &errstring)
{
	m_ErrHandler.SetLastError(errstring);
}


/////////////////////////////////////////////////////////////////////////

CMyLocker::CMyLocker()
{
	InitializeCriticalSection(&m_criticalsection);
	m_nLockCount = 0;
	m_bBlock = true;
	m_bValid = true;
}

CMyLocker::~CMyLocker()
{
	DeleteCriticalSection(&m_criticalsection);
	m_bValid = false;
}

void CMyLocker::Enter()
{
	if(m_bBlock && m_bValid)
	{
		EnterCriticalSection(&m_criticalsection);
		InterlockedIncrement(&m_nLockCount);
	}
}

void CMyLocker::Leave()
{
	/* [FIX HD2] Decide from the ACTUAL acquisition, not from the live
	   m_bBlock flag: Enter() may have taken the critical section just
	   before a callback called CGlobal::SetBlock(false).  Enter() is
	   mutually exclusive, so a positive lock count always means this
	   thread owns one acquisition that still has to be released. */
	if(m_bValid && m_nLockCount > 0)
	{
		InterlockedDecrement(&m_nLockCount);
		LeaveCriticalSection(&m_criticalsection);
	}
}

long CMyLocker::GetLockCount()
{
	return m_nLockCount;
}

bool CMyLocker::IsBlock()
{
	return m_bBlock;
}

void CMyLocker::SetBlock(bool block)
{
	m_bBlock = block;
}

/////////////////////////////////////////////////////////////////////////

