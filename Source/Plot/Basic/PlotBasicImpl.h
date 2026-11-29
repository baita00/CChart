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
#include "CChartNameSpace.h"
#include "MyString.h"
#include "MyArchive.h"
#include "Renderring/RenderBackend.h"	/* [FIX RB-1] */

Declare_Namespace_CChart

// class CPlotBasicImpl is a basement class
#define Declare_MemDC(hDCT, hdcT) \
	HDC hdcT;\
	CMyMemDC memdc;\
	if(!IsDoubleBuffer() || IsMemDC(hDCT))\
	{\
		hdcT = hDCT;\
	}\
	else\
	{\
		memdc->CreateMemDC(hDCT, NULL, &destRect);\
		hdcT = memdc;\
	}\


#define ParentDraw(ParentT, hDCT, hdcT) \
	Declare_MemDC(hDCT, hdcT);\
	bool bDB = IsDoubleBuffer();\
	SetDoubleBuffer(false);\
	ParentT::FinalDraw(hdcT, destRect);\
	SetDoubleBuffer(bDB);\

class CPlotBasicImpl
{
public:
	CPlotBasicImpl();
	virtual ~CPlotBasicImpl();

	DECLARE_SETTING_FUNCS(CPlotBasicImpl);
	DECLARE_MYSERIAL(CPlotBasicImpl);

public:
	void	OnDraw(  );
	void	OnDraw( HWND hWnd );
	void	OnDraw( HWND hWnd, const RECT &destRect );
	void	OnDraw( HDC hDC );
	void	OnDraw( HDC hDC, const RECT &destRect );

	virtual	void	FinalDraw( HDC hDC, const RECT &destRect ) = 0;
	
	void	Update( HDC hDC, const RECT &destRect);

	void	VirtualDraw( HWND hWnd );
	void	VirtualDraw( HWND hWnd, const RECT &destRect );
	void	VirtualDraw( HDC hDC );
	void	VirtualDraw( HDC hDC, const RECT &destRect );

	virtual	void	VirtualFinalDraw( HDC hDC, const RECT &destRect );

	void	OptionalDraw();
	void	OptionalDraw(HWND hWnd);
	void	OptionalDraw(HDC hDC);

protected:
	RECT	GetVirtualRect(const RECT &destRect);
	RECT	GetVirtualRect();

protected:
	DECLARE_FIELD_BOOL_V(bool, DoubleBuffer, b);

	DECLARE_FIELD_BOOL_V(bool, DirectRedraw, b);
	DECLARE_FIELD_GENE(HWND, Wnd, h);
	DECLARE_FIELD_BOOL_V(bool, RectConfined, b);
	DECLARE_FIELD_GENE(int, PlotID, n);
	DECLARE_FIELD_BOOL_V(bool, ForceUpdatePlotRect, b);
	DECLARE_FIELD_GENE_REFER(RECT, LastClientRect, rct);
	DECLARE_FIELD_GENE_REFER(RECT, LastPlotRect, rct);
	DECLARE_FIELD_GENE_REFER(RECT, LastOriginClientRect, rct);
	DECLARE_FIELD_GENE_REFER(RECT, LastOriginPlotRect, rct);
	DECLARE_FIELD_GENE_REFER(RECT, LastAnotherClientRect, rct);
	DECLARE_FIELD_GENE_REFER(RECT, LastAnotherPlotRect, rct);

	DECLARE_FIELD_GENE(int, VirtualWidth, n);
	DECLARE_FIELD_GENE(int, VirtualHeight, n);
	DECLARE_FIELD_BOOL_V(bool, VirtualShrink, b);
	DECLARE_FIELD_BOOL_V(bool, VirtualMode, b);
	int			m_nRenderBackend;	/* [FIX RB-2] non-virtual; not serialized in plot slots */

	RECT			m_rctConfined;

public:
	int			GetRenderBackend() const;	/* [FIX RB-2] */
	void			SetRenderBackend(int nBackend);	/* [FIX RB-2] */

	double			GetVirtualScale();
	POINT			ScaleVirtualPoint(const POINT &point);
	POINT			ScaleOriginPoint(const POINT &point);
	RECT			ScaleVirtualRect(const RECT &rect);
	RECT			ScaleOriginRect(const RECT &rect);

	RECT			GetConfineRect();
	void			SetConfineRect(const RECT &rect);

public:
	RECT			GetRealRect(const HWND &hWnd);
	RECT			GetRealRect();

	bool			PtInDataRegion(HDC hDC, const POINT &point);

	// [REFACTOR] Query surface for data objects. They hold a CPlotBasicImpl*
	// back-reference (the only common base of the 2D CPlotImpl and the 3D
	// CTDPlotImpl plots), so these virtuals let them read plot properties
	// without a CPlotImpl* downcast. CPlotImpl overrides the real values; the
	// defaults below give a safe fallback for the 3D path, which does not
	// inherit the 2D mixins and therefore cannot supply the real ones.
	virtual bool			IsXOpposite() const { return false; }
	virtual bool			IsYOpposite() const { return false; }
	virtual int				GetLightLineSize() const { return 0; }
	virtual const tstring&	GetPlotName() const { static tstring s; return s; }
	virtual COLORREF		GetBkgndColor() const { return 0; }
	virtual int				GetBorderSize() const { return 0; }
	virtual bool			IsLightDataRegion() const { return false; }
	virtual LOGFONT&	GetTitleFont() { static LOGFONT lf; return lf; }
	virtual bool			IsXLogarithm() { return false; }
	virtual bool			IsYLogarithm() { return false; }
	virtual bool			IsXTime() { return false; }
	virtual bool			IsYTime() { return false; }
	virtual tstring			GetXTimeFormat() { return tstring(); }
	virtual tstring			GetYTimeFormat() { return tstring(); }
};

Declare_Namespace_End