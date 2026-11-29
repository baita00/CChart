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
#include <windows.h>
#include "PlotUtility.h"
#include "Plot.h"

Declare_Namespace_CChart

class CLegend
{
public:
	CLegend();
	virtual	~CLegend();
protected:
	void	SetDefaults();
	void		DeleteUsedHandles();

	DECLARE_SETTING_FUNCS(CLegend);
	DECLARE_MYSERIAL(CLegend);

protected:
	DECLARE_FIELD_BOOL_V(bool, LegendShow, b);
	DECLARE_FIELD_GENE(int, LegendLevel, n);// 0: show all, 1: hide invisible, 2: hide invisible and empty
	DECLARE_FIELD_GENE(int, LegendPosition, n);
	DECLARE_FIELD_GENE_REFER(SIZE, LegendOffset, size);
	DECLARE_FIELD_GENE(int, MaxNumOfLegends, n);
	DECLARE_FIELD_GENE(int, HorizontalNumOfLegend, n);
	DECLARE_FIELD_GENE(int, MaxVerticalNumOfLegend, n);
	DECLARE_FIELD_GENE(COLORREF, LegendBorderColor, cr);
	DECLARE_FIELD_GENE(int, LegendBorderLineSize, n);
	DECLARE_FIELD_GENE(int, LegendBorderLineStyle, n);
	DECLARE_FIELD_BOOL_V(bool, LegendBorderShow, b);
	DECLARE_FIELD_BOOL_V(bool, LegendShadow, b);
	DECLARE_FIELD_GENE(COLORREF, LegendShadowColor, cr);
	DECLARE_FIELD_GENE(SIZE, LegendShadowOffset, size);

	DECLARE_FIELD_BOOL_V(bool, LegendLineShow, b);
	DECLARE_FIELD_BOOL_V(bool, LegendMarkerShow, b);
	DECLARE_FIELD_GENE(int, LegendLineLength, n);
	DECLARE_FIELD_BOOL_V(bool, LegendTransparent, b);
	DECLARE_FIELD_GENE(int, LegendMarginSizeXOuter, n);
	DECLARE_FIELD_GENE(int, LegendMarginSizeYOuter, n);
	DECLARE_FIELD_GENE(int, LegendMarginSizeXInner, n);
	DECLARE_FIELD_GENE(int, LegendMarginSizeYInner, n);
	DECLARE_FIELD_BOOL_V(bool, LegendDragMarginShow, b);
	DECLARE_FIELD_GENE(int, LegendDragMarginSize, n);
	
	DECLARE_FIELD_BOOL_V(bool, LegendConfined, b);
	DECLARE_FIELD_BOOL_V(bool, LegendLighted, b);
	
	DECLARE_FIELD_GENE_REFER(LOGFONT, LegendFont, lf);
	
	DECLARE_FIELD_GENE(COLORREF, LegendBkgndColor, cr);
	DECLARE_FIELD_GENE(int, LegendBkgndBrushType, n);
	DECLARE_FIELD_GENE(int, LegendBkgndHatchStyle, n);
	DECLARE_FIELD_GENE(COLORREF, LegendBkgndHatchColor, cr);
	DECLARE_FIELD_PATTERN(LegendBkgndPattern);
	
	DECLARE_FIELD_BOOL_V(bool, LegendDragMode, b);

	DECLARE_FIELD_BOOL_V(bool, LegendColorRect, b);
	DECLARE_FIELD_GENE(int, LegendColorRectShrink, n);
	DECLARE_FIELD_GENE(int, LegendGap, n);
	DECLARE_FIELD_BOOL_V(bool, LegendRound, b);
	DECLARE_FIELD_GENE(int, LegendRoundRadius, n);

	int					m_nRightMarginAdded;

	DECLARE_FIELD_GENE(int, Legends, n);
	DECLARE_FIELD_BOOL_V(bool, ReactLegend, b);
	DECLARE_FIELD_BOOL_V(bool, LegendFlag, b);

	DECLARE_FIELD_BOOL_V(bool, LegendCheckBox, b);
	DECLARE_FIELD_GENE(RECT, LastLegendRect, rct);

	DECLARE_FIELD_BOOL_V(bool, ForceUpdateLegend, b);

public:
	inline int		GetRealLegends(){return min(this->m_nLegends, this->m_nMaxVerticalNumOfLegend*this->m_nHorizontalNumOfLegend);}
	
	inline void		SetLegendFontHeight(int height){if(height>0)this->m_lfLegendFont.lfHeight = height;}

	inline bool		IsCheckBoxShow(){ return this->m_bLegendCheckBox && this->m_nLegendLevel==0 && !this->m_bLegendColorRect; }
};

Declare_Namespace_End