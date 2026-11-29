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

#include "Canvas.h"

#include "Plot.h"
using namespace NsCChart;

CCanvas::CCanvas() : m_hBkgndPattern(0), m_hBkgndImage(0), m_hDefScreenImage(0), m_hDataRegionPattern(0)
{
	SetDefaults();
}

CCanvas::~CCanvas()
{
	DeleteUsedHandles();
}

void	CCanvas::SetDefaults()
{
	m_bSimpleBkgnd = false;
#ifndef	DEFAULT_WHITE_BACKGROUND
	// Default is black background
	m_crBkgndColor = RGB( 0, 0, 0 );
	m_crBorderColor = RGB( 255, 255, 255 );
#else
	m_crBkgndColor = RGB( 255, 255, 255 );
	m_crBorderColor = RGB( 0, 0, 0 );
#endif
	m_crBkgndHatchColor = RGB(128, 128, 128);

	m_nBorderSize = 1;
	m_nBorderStyle = PS_SOLID;
	m_crBorderColor = RGB(224, 168, 168);
	m_bBorderShow = true;
	m_bRoundEdgeConor = false;
	m_nEdgeConorRadius = 20;
	
	m_nEdgeSize = 3;
	m_nEdgeStyle = PS_SOLID;
	m_crEdgeColor = RGB(128,0,0);
	m_bEdgeShow = false;
	m_bEdgeButton = true;
	m_nEdgeType = EDGE_SUNKEN;
	m_nEdgeFlag = BF_RECT;
	m_bEdgeBelowTitle = false;
	
	m_bEraseBkgnd = true;
	m_bBkgndFillBrush = true;
	m_nBkgndBrushType = kBrushSolid;
	m_nBkgndHatchStyle = HS_CROSS;
	if(m_hBkgndPattern)
	{
		DeleteObject(m_hBkgndPattern);
		m_hBkgndPattern = 0;
	}
	if(m_hBkgndImage)
	{
		DeleteObject(m_hBkgndImage);
		m_hBkgndImage = 0;
	}
	m_bBkgndImage = false;

	if(m_hDefScreenImage)
	{
		DeleteObject(m_hDefScreenImage);
		m_hDefScreenImage = 0;
	}

	m_bGradientBkgnd = false;
	m_nGradientType = kGradientT2B;
	m_crGradientColor1 = RGB(168,168,224);
	m_crGradientColor2 = RGB(255,255,255);

	m_nDataRegionBrushType = kBrushSolid;
	m_nDataRegionHatchStyle = HS_CROSS;
	m_crDataRegionHatchColor = RGB(128, 128, 0);
	if(m_hDataRegionPattern)
	{
		DeleteObject(m_hDataRegionPattern);
		m_hDataRegionPattern = 0;
	}
	m_bUseDataRegionBrush = false;
	m_crDataRegionColor = RGB( 250, 250, 250 );//m_crBkgndColor;
	
	m_bGradientDataRegion = false;
	m_nDataRegionGradientType = kGradientLB2RT;
	m_crDataRegionGradientColor1 = RGB(64,64,224);
	m_crDataRegionGradientColor2 = RGB(255,255,255);

	m_bDataRegionButton = false;
	m_nDataRegionEdgeType = EDGE_SUNKEN;
	m_nDataRegionEdgeFlag = BF_RECT;

	m_bLightDataRegion = false;

	m_bEraseReservePlotRect = false;

	m_bDefImageWithText = false;
}

void	CCanvas::DeleteUsedHandles()
{
	if(m_hBkgndPattern)
	{
		DeleteObject(m_hBkgndPattern);
		m_hBkgndPattern = 0;
	}
	if(m_hBkgndImage)
	{
		DeleteObject(m_hBkgndImage);
		m_hBkgndImage = 0;
	}
	if(m_hDataRegionPattern)
	{
		DeleteObject(m_hDataRegionPattern);
		m_hDataRegionPattern = 0;
	}
	if(m_hDefScreenImage)
	{
		DeleteObject(m_hDefScreenImage);
		m_hDefScreenImage = 0;
	}
}

void	CCanvas::CopySettings(const CCanvas *src)
{
	DECLARE_MEMBER_SET(SimpleBkgnd, b);

	DECLARE_MEMBER_SET(BorderColor, cr);
	DECLARE_MEMBER_SET(BorderSize, n);
	DECLARE_MEMBER_SET(BorderStyle, n);
	DECLARE_MEMBER_SET(BorderShow, b);
	
	DECLARE_MEMBER_SET(RoundEdgeConor, b);
	DECLARE_MEMBER_SET(EdgeConorRadius, n);
	DECLARE_MEMBER_SET(EdgeColor, cr);
	DECLARE_MEMBER_SET(EdgeSize, n);
	DECLARE_MEMBER_SET(EdgeStyle, n);
	DECLARE_MEMBER_SET(EdgeShow, b);
	DECLARE_MEMBER_SET(EdgeButton, b);
	DECLARE_MEMBER_SET(EdgeType, n);
	DECLARE_MEMBER_SET(EdgeFlag, n);
	DECLARE_MEMBER_SET(EdgeBelowTitle, b);
	
	DECLARE_MEMBER_SET(EraseBkgnd, b);
	DECLARE_MEMBER_SET(BkgndFillBrush, b);
	DECLARE_MEMBER_SET(BkgndBrushType, n);
	DECLARE_MEMBER_SET(BkgndColor, cr);
	DECLARE_MEMBER_SET(BkgndHatchStyle, n);
	DECLARE_MEMBER_SET(BkgndHatchColor, cr);
	
	DECLARE_MEMBER_SET(GradientBkgnd, b);
	DECLARE_MEMBER_SET(GradientType, n);
	DECLARE_MEMBER_SET(GradientColor1, cr);
	DECLARE_MEMBER_SET(GradientColor2, cr);
	DECLARE_MEMBER_SET(BkgndImage, b);
	
	DECLARE_MEMBER_SET(UseDataRegionBrush, b);
	DECLARE_MEMBER_SET(DataRegionBrushType, n);
	DECLARE_MEMBER_SET(DataRegionColor, cr);
	DECLARE_MEMBER_SET(DataRegionHatchStyle, n);
	DECLARE_MEMBER_SET(DataRegionHatchColor, cr);
	DECLARE_MEMBER_SET(GradientDataRegion, b);
	DECLARE_MEMBER_SET(DataRegionGradientType, n);
	DECLARE_MEMBER_SET(DataRegionGradientColor1, cr);
	DECLARE_MEMBER_SET(DataRegionGradientColor2, cr);
	DECLARE_MEMBER_SET(DataRegionButton, b);
	DECLARE_MEMBER_SET(DataRegionEdgeType, n);
	DECLARE_MEMBER_SET(DataRegionEdgeFlag, n);
	
	DECLARE_MEMBER_SET(LightDataRegion, b);
	DECLARE_MEMBER_SET(EraseReservePlotRect, b);
	
	DECLARE_MEMBER_SET(DefImageWithText, b);
	DECLARE_MEMBER_SET_HBITMAP(DefScreenImage, h);
	DECLARE_MEMBER_SET_HBITMAP(BkgndPattern, h);
	DECLARE_MEMBER_SET_HBITMAP(BkgndImage, h);
	DECLARE_MEMBER_SET_HBITMAP(DataRegionPattern, h);
}

void	CCanvas::CopyAll(const CCanvas *src)
{
	CopySettings(src);
}

void	CCanvas::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForCanvas);

	DECLARE_SERIAL_MEMBER(SimpleBkgnd, b);

	DECLARE_SERIAL_MEMBER(BorderColor, cr);
	DECLARE_SERIAL_MEMBER(BorderSize, n);
	DECLARE_SERIAL_MEMBER(BorderStyle, n);
	DECLARE_SERIAL_MEMBER(BorderShow, b);
	
	DECLARE_SERIAL_MEMBER(RoundEdgeConor, b);
	DECLARE_SERIAL_MEMBER(EdgeConorRadius, n);
	DECLARE_SERIAL_MEMBER(EdgeColor, cr);
	DECLARE_SERIAL_MEMBER(EdgeSize, n);
	DECLARE_SERIAL_MEMBER(EdgeStyle, n);
	DECLARE_SERIAL_MEMBER(EdgeShow, b);
	DECLARE_SERIAL_MEMBER(EdgeButton, b);
	DECLARE_SERIAL_MEMBER(EdgeType, n);
	DECLARE_SERIAL_MEMBER(EdgeFlag, n);
	DECLARE_SERIAL_MEMBER(EdgeBelowTitle, b);
	
	DECLARE_SERIAL_MEMBER(EraseBkgnd, b);
	DECLARE_SERIAL_MEMBER(BkgndFillBrush, b);
	DECLARE_SERIAL_MEMBER(BkgndBrushType, n);
	DECLARE_SERIAL_MEMBER(BkgndColor, cr);
	DECLARE_SERIAL_MEMBER(BkgndHatchStyle, n);
	DECLARE_SERIAL_MEMBER(BkgndHatchColor, cr);
	
	DECLARE_SERIAL_MEMBER(GradientBkgnd, b);
	DECLARE_SERIAL_MEMBER(GradientType, n);
	DECLARE_SERIAL_MEMBER(GradientColor1, cr);
	DECLARE_SERIAL_MEMBER(GradientColor2, cr);
	DECLARE_SERIAL_MEMBER(BkgndImage, b);
	
	DECLARE_SERIAL_MEMBER(UseDataRegionBrush, b);
	DECLARE_SERIAL_MEMBER(DataRegionBrushType, n);
	DECLARE_SERIAL_MEMBER(DataRegionColor, cr);
	DECLARE_SERIAL_MEMBER(DataRegionHatchStyle, n);
	DECLARE_SERIAL_MEMBER(DataRegionHatchColor, cr);
	DECLARE_SERIAL_MEMBER(GradientDataRegion, b);
	DECLARE_SERIAL_MEMBER(DataRegionGradientType, n);
	DECLARE_SERIAL_MEMBER(DataRegionGradientColor1, cr);
	DECLARE_SERIAL_MEMBER(DataRegionGradientColor2, cr);
	DECLARE_SERIAL_MEMBER(DataRegionButton, b);
	DECLARE_SERIAL_MEMBER(DataRegionEdgeType, n);
	DECLARE_SERIAL_MEMBER(DataRegionEdgeFlag, n);
	
	DECLARE_SERIAL_MEMBER(LightDataRegion, b);
	DECLARE_SERIAL_MEMBER(EraseReservePlotRect, b);

	DECLARE_SERIAL_MEMBER(DefImageWithText, b);
	ar.SetCurName(_TEXT("Canvas_DefScreenImage_1.bmp"));
	DECLARE_SERIAL_MEMBER(DefScreenImage, h);
	ar.SetCurName(_TEXT("Canvas_BkgndPattern_1.bmp"));
	DECLARE_SERIAL_MEMBER(BkgndPattern, h);
	ar.SetCurName(_TEXT("Canvas_BkgndImage_1.bmp"));
	DECLARE_SERIAL_MEMBER(BkgndImage, h);
	ar.SetCurName(_TEXT("Canvas_DataReginPattern_1.bmp"));
	DECLARE_SERIAL_MEMBER(DataRegionPattern, h);
}
