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

#include "MmTimer.h"

#include <tchar.h>
 
#pragma comment(lib, "winmm.lib")

using namespace NsCChart;
 
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
 
CMmTimer::CMmTimer()
{
 
    m_nIDTimer = NULL;
 
}
 
CMmTimer::~CMmTimer()
{
    StopTimer();
}
 
bool CMmTimer::InitTimer(UINT nPeriod, UINT nRes, DWORD dwUser, MYTIMERCALLBACK pfnCallback)
{
	
    if(!pfnCallback)return false;
    if(nPeriod < 5)return false;
    if(nPeriod < nRes)return false;
	
    m_nPeriod = nPeriod;
    m_nRes = nRes;
    m_dwUser = dwUser;
    m_pfnCallback = pfnCallback;

	m_nIDTimer = NULL;
	
    return true;
} 
// Create
bool CMmTimer::StartTimer(UINT nPeriod, UINT nRes, DWORD dwUser, MYTIMERCALLBACK pfnCallback)
{
    if(!InitTimer(nPeriod, nRes, dwUser, pfnCallback))return false;
 
	return StartTimer();
}

bool	CMmTimer::StartTimer()
{
	if(!m_pfnCallback)return false;
    if(m_nPeriod < 5)return false;
    if(m_nPeriod < m_nRes)return false;
		
    if ((m_nIDTimer = timeSetEvent (m_nPeriod, m_nRes, TimeProc, reinterpret_cast<DWORD_PTR>(this), TIME_PERIODIC)) == NULL)
    {
		_TRACE(_T("多媒体定时器启动失败\n"));
        return false;
    }
	
	_TRACE(_T("多媒体定时器启动成功\n"));
    return true;
}

void	CMmTimer::StopTimer()
{
	if (m_nIDTimer)
    {
        timeKillEvent (m_nIDTimer);
		m_nIDTimer = NULL;

		_TRACE(_T("多媒体定时器停止\n"));
    }
}

bool	CMmTimer::IsRunning()
{
	return m_nIDTimer!=NULL;
}
 
 
// Timer proc for multimedia timer callback set with timeSetTime().
//
// Calls procedure specified when Timer object was created. The 
// dwUser parameter contains "this" pointer for associated Timer object.
// 
#ifndef _WIN64
void CALLBACK CMmTimer::TimeProc(UINT uID, UINT uMsg, DWORD dwUser, DWORD dw1, DWORD dw2)
#else
void CALLBACK CMmTimer::TimeProc(UINT uID, UINT uMsg, DWORD_PTR dwUser, DWORD_PTR dw1, DWORD_PTR dw2)
#endif
{
    // dwUser contains ptr to Timer object
	CMmTimer * pRecvTimer = reinterpret_cast<CMmTimer *>(dwUser);
 
    // Call user-specified callback and pass back user specified data
    (pRecvTimer->m_pfnCallback) (pRecvTimer->m_dwUser);
}
