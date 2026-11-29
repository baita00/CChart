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

#pragma warning(disable:4786)
#include <windows.h>
#include "CloudLegend.h"
#include "../ContourLinePlot/ContourBasicPlot.h"

Declare_Namespace_CChart

class CCloudPlot : virtual public CContourBasicPlot
{
public:
	CCloudPlot();
	virtual ~CCloudPlot();
	void	SetDefaults();

	DECLARE_SETTING_FUNCS(CCloudPlot);
	DECLARE_MYSERIAL(CCloudPlot);

protected:
	HDC		m_hMemImageDC;
	HBITMAP	m_hOldBmp;

	DECLARE_FIELD_GENE(int, MemImgWidth, n);
	DECLARE_FIELD_GENE(int, MemImgHeight, n);

	DECLARE_FIELD_BOOL_V(bool, AutoContourSize, b);

	DECLARE_FIELD_BOOL_V(bool, RightAxisAsLegend, b);
	DECLARE_FIELD_BOOL_V(bool, TopAxisAsLegend, b);
	DECLARE_FIELD_BOOL_V(bool, LeftAxisAsLegend, b);
	DECLARE_FIELD_BOOL_V(bool, BottomAxisAsLegend, b);

public:
	inline	int		GetInitSteps(){return this->m_nMemImgWidth*this->m_nMemImgHeight;}
	inline	void	SetContourSize(int nWidth, int nHeight){SetMemImgWidth(nWidth); SetMemImgHeight(nHeight);}

public:
	void	CreateMemDC(HWND hWnd);
	void	ReleaseMemDC();
	bool	CreateImage();
	bool	UpdateImage(RECT plotRect);
	bool	CreateImageAsync();

	void	DrawCloud(HDC hDC, RECT plotRect, bool bXOpposite, bool bYOpposite);
};

Declare_Namespace_End

