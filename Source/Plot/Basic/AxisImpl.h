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
#include "Axis.h"

#include "Global.h"
#include "../Resources/PlotResources.h"
#include <time.h>

Declare_Namespace_CChart

class CPlotImpl;

class	CAxisImpl : public CAxis
{
public:
	CAxisImpl(CPlotImpl	*plot);
	~CAxisImpl();

	DECLARE_SETTING_FUNCS(CAxisImpl);
	DECLARE_MYSERIAL(CAxisImpl);

protected:
	int			m_nRealTitleHeight, m_nRealTickLabelHeight;

	bool		m_bIndependent;
	CPlotImpl	*m_pPlotDep, *m_pPlotIndep;
	DECLARE_FIELD_GENE_POINTOR(CPlotImpl, Plot, p);

public:
	bool		IsIndependent();
	void		SetIndependent(bool indep);
	
public:
	CPlotImpl	*GetPlotIndep(){return this->m_pPlotIndep;}
	
	void		OnDraw( HDC hDC, const RECT &clientRect, const RECT &chartRect );
		
	tstring		GetMajorTickLabel( int whichTick );
	
	RECT		GetPlotRect( HDC hDC, const RECT &clientRect, const RECT &chartRect );
	RECT		GetPlotRectCache( HDC hDC, const RECT &clientRect, const RECT &chartRect );
	RECT		GetPlotRectWithoutBar( HDC hDC, const RECT &clientRect, const RECT &chartRect );
	RECT		GetBarRect( HDC hDC, const RECT &clientRect, const RECT &chartRect );
	RECT		GetPlotRectQuick( HDC hDC, const RECT &clientRect, const RECT &chartRect );
	RECT		GetPlotRectWithoutBarQuick( HDC hDC, const RECT &clientRect, const RECT &chartRect );
	
	SIZE		GetMinDisplaySize( HDC hDC );
	SIZE		GetPaddingSize( HDC hDC, const RECT &chartRect );
	SIZE		GetPaddingSize( HDC hDC );
	SIZE		GetPaddingSizeForFloatTicks( HDC hDC, const RECT &chartRect );
	SIZE		GetSize( HDC hDC);
	
	bool		CheckLabelHiden(double val);

	void		ApplyMapAlternated();

	void		EraseAxis(HDC hDC, COLORREF cr, const RECT &clientRect, const RECT &chartRect );
	
protected:
	float		GetMaxTickLength();
	SIZE		GetRealTickLabelDimension(HDC hDC, const RECT &chartRect);
	SIZE		GetRealTickLabelDimensionCache(HDC hDC, const RECT &chartRect);
	int			GetRealTitleHeight(HDC hDC, const RECT &clientRect, const RECT &chartRect);
	int			GetRealTitleHeightCache(HDC hDC, const RECT &clientRect, const RECT &chartRect);
	RECT		GetTitleRect(HDC hDC, const RECT &clientRect, const RECT &chartRect);
	RECT		GetTitleRectCache(HDC hDC, const RECT &clientRect, const RECT &chartRect);
	RECT		GetPseudoChartRect(const RECT &chartRect);
	RECT		GetLabelRect(int whichTick, tstring &tickLabel, HDC hDC, const RECT &clientRect, const RECT &chartRect, LOGFONT &logFont, bool bX, bool bFloat, double *pfRange, int sign, double position, int tickMarkLength);
	
	void		DrawFrame(HDC hDC, const RECT &clientRect, const RECT &chartRect);
	void		DrawTitle(HDC hDC, const RECT &clientRect, const RECT &chartRect);
	void		DrawAxisLine(HDC hDC, const RECT &clientRect, const RECT &chartRect);
	void		DrawAxisArrows(HDC hDC, const RECT &clientRect, const RECT &chartRect);
	void		DrawMajorTicks(HDC hDC, const RECT &clientRect, const RECT &chartRect);
	void		DrawMinorTicks(HDC hDC, const RECT &clientRect, const RECT &chartRect);
	void		DrawTickLabels(HDC hDC, const RECT &clientRect, const RECT &chartRect);
	void		DrawColorBar(HDC hDC, const RECT &clientRect, const RECT &chartRect);
	void		DrawArrow(HDC hDC, POINT point, bool bHor, HPEN hPen, HBRUSH hBrush, bool bEnd);
	void		DrawSNPower(HDC hDC, const RECT &clientRect, const RECT &chartRect);
	
	//tstring		GetTimeString(time_t theTime);
	SIZE		GetSizeAntilog(HDC hDC);
	SIZE		GetSizePower(HDC hDC);
	SIZE		GetSizeSN(HDC hDC);
	int			GetPowerMag();
	RECT		GetSNRect(HDC hDC, const RECT &clientRect, const RECT &chartRect);

	bool		IsAxisLower();
};

Declare_Namespace_End

