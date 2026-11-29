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
#include "MyArchive.h"

Declare_Namespace_CChart

class CCanvas
{
public:
	CCanvas();
	virtual ~CCanvas();

protected:
	void		SetDefaults();

	void		DeleteUsedHandles();

	DECLARE_SETTING_FUNCS(CCanvas);
	DECLARE_MYSERIAL(CCanvas);

protected:
	DECLARE_FIELD_BOOL_V(bool, SimpleBkgnd, b);
	DECLARE_FIELD_GENE(COLORREF, BorderColor, cr);
	DECLARE_FIELD_GENE(int, BorderSize, n);
	DECLARE_FIELD_GENE(int, BorderStyle, n);
	DECLARE_FIELD_BOOL_V(bool, BorderShow, b);

	DECLARE_FIELD_BOOL_V(bool, RoundEdgeConor, b);
	DECLARE_FIELD_GENE(int, EdgeConorRadius, n);
	DECLARE_FIELD_GENE(COLORREF, EdgeColor, cr);
	DECLARE_FIELD_GENE(int, EdgeSize, n);
	DECLARE_FIELD_GENE(int, EdgeStyle, n);
	DECLARE_FIELD_BOOL_V(bool, EdgeShow, b);
	DECLARE_FIELD_BOOL_V(bool, EdgeButton, b);
	DECLARE_FIELD_GENE(int, EdgeType, n);
	DECLARE_FIELD_GENE(int, EdgeFlag, n);
	DECLARE_FIELD_BOOL_V(bool, EdgeBelowTitle, b);
	
	DECLARE_FIELD_BOOL_V(bool, EraseBkgnd, b);
	DECLARE_FIELD_BOOL_V(bool, BkgndFillBrush, b);
	DECLARE_FIELD_GENE(int, BkgndBrushType, n);
	DECLARE_FIELD_GENE(COLORREF, BkgndColor, cr);
	DECLARE_FIELD_GENE(int, BkgndHatchStyle, n);
	DECLARE_FIELD_GENE(COLORREF, BkgndHatchColor, cr);

	DECLARE_FIELD_BOOL_V(bool, GradientBkgnd, b);
	DECLARE_FIELD_GENE(int, GradientType, n);
	DECLARE_FIELD_GENE(COLORREF, GradientColor1, cr);
	DECLARE_FIELD_GENE(COLORREF, GradientColor2, cr);
	DECLARE_FIELD_BOOL_V(bool, BkgndImage, b);

	DECLARE_FIELD_BOOL_V(bool, UseDataRegionBrush, b);
	DECLARE_FIELD_GENE(int, DataRegionBrushType, n);
	DECLARE_FIELD_GENE(COLORREF, DataRegionColor, cr);
	DECLARE_FIELD_GENE(int, DataRegionHatchStyle, n);
	DECLARE_FIELD_GENE(COLORREF, DataRegionHatchColor, cr);
	DECLARE_FIELD_BOOL_V(bool, GradientDataRegion, b);
	DECLARE_FIELD_GENE(int, DataRegionGradientType, n);
	DECLARE_FIELD_GENE(COLORREF, DataRegionGradientColor1, cr);
	DECLARE_FIELD_GENE(COLORREF, DataRegionGradientColor2, cr);
	DECLARE_FIELD_BOOL_V(bool, DataRegionButton, b);
	DECLARE_FIELD_GENE(int, DataRegionEdgeType, n);
	DECLARE_FIELD_GENE(int, DataRegionEdgeFlag, n);

	DECLARE_FIELD_BOOL_V(bool, LightDataRegion, b);
	DECLARE_FIELD_BOOL_V(bool, EraseReservePlotRect, b);

	DECLARE_FIELD_BOOL_V(bool, DefImageWithText, b);
	DECLARE_FIELD_PATTERN(DefScreenImage);
	DECLARE_FIELD_PATTERN(BkgndPattern);
	DECLARE_FIELD_PATTERN(BkgndImage);
	DECLARE_FIELD_PATTERN(DataRegionPattern);
};

Declare_Namespace_End