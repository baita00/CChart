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

#include "ContourPoints.h"
#include "PlaneInterpolators.h"

Declare_Namespace_CChart

class CContourPointsInterpolate : public CContourPoints, public CMyInterpolaters
{
public:
	CContourPointsInterpolate();
	virtual ~CContourPointsInterpolate();
	
	void	SetDefaults();
	
	DECLARE_SETTING_FUNCS(CContourPointsInterpolate);
	DECLARE_MYSERIAL(CContourPointsInterpolate);

public:
	static	double		GetContourHeight(double x, double y, void *pPara);

	//[FIX H12] sync registry points into every interpolater (and drop their caches)
	//when the registry data version changed; returns false when no registry entry exists
	bool	SyncCtrlPointsIfNeeded();

protected:
	long long	m_nSrcVersion; //[FIX H12] last-synced registry data version (-1 = never)
};

Declare_Namespace_End