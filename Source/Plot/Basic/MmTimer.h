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

//多媒体计时器，用于最低间隔至5ms，误差不大于1ms的高精度计时
//CPU占用极低，可忽略不计
 
#pragma once

#include "CChartNameSpace.h"
#include <windows.h>
#include <mmsystem.h>

Declare_Namespace_CChart
 
typedef BOOL (*MYTIMERCALLBACK)(DWORD); 
 
class CMmTimer  
{
public:
	CMmTimer();
	virtual ~CMmTimer();

public:
	bool InitTimer(UINT nPeriod, UINT nRes, DWORD dwUser,  MYTIMERCALLBACK pfnCallback);
    bool StartTimer(UINT nPeriod, UINT nRes, DWORD dwUser,  MYTIMERCALLBACK pfnCallback);

	bool StartTimer();
	void StopTimer();

	bool IsRunning();

protected:
#ifndef _WIN64
    static void CALLBACK TimeProc(UINT uID, UINT uMsg, DWORD dwUser, DWORD dw1, DWORD dw2);
#else
	static void CALLBACK TimeProc(UINT uID, UINT uMsg, DWORD_PTR dwUser, DWORD_PTR dw1, DWORD_PTR dw2);
#endif

    MYTIMERCALLBACK m_pfnCallback;

	DECLARE_FIELD_GENE(DWORD, User, dw);
	DECLARE_FIELD_GENE(UINT, Period, n);
	DECLARE_FIELD_GENE(UINT, Res, n);
	DECLARE_FIELD_GENE(UINT, IDTimer, n);
};

Declare_Namespace_End
