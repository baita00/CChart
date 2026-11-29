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

#include "Plot.h"
#include "PlotBasicImpl.h"
#include "TitleImpl.h"
#include "SubtitleImpl.h"
#include "CanvasImpl.h"
#include "RangesImpl.h"
#include "GridsImpl.h"
#include "AxesImpl.h"
#include "MetaGraphImpl.h"
#include "DataConvert.h"
#include "PlotData/PlotDataImpl.h"
#include "More/PageNoteImpl.h"
#include "More/CommentsImpl.h"

Declare_Namespace_CChart

class CHandler;
class CReactStatus;

typedef CPlotImpl		*(fcnCreatePlotImpl)(tstring plotName);

class CPlotImpl	:	public CPlot,
					public CPlotBasicImpl,
					public CRangesImpl<CPlotImpl>,
					public CTitleImpl<CPlotImpl>,
					public CSubtitleImpl<CPlotImpl>,
					public CCanvasImpl<CPlotImpl>,
					public CAxesImpl<CPlotImpl>,
					public CGridsImpl<CPlotImpl>,
					public CDataConvert<CPlotImpl>,
					public CPageNoteImpl<CPlotImpl>,
					public CCommentsImpl<CPlotImpl>,
					public CMetaGraphImpl<CPlotImpl>
					
{
public:
	CPlotImpl();
	virtual ~CPlotImpl();

	DECLARE_SETTING_FUNCS(CPlotImpl);
	//DECLARE_MYSERIAL(CPlotImpl);
	virtual	void	Serialize(CMyArchive &ar);

protected:
	virtual	RECT	GetPlotRect( HDC hDC, const RECT &clientRect );
	RECT			GetPlotRectCache( HDC hDC, const RECT &clientRect );
	virtual	RECT	AddtionalPlotRectAdjust(HDC hDC, const RECT &plotRect){return plotRect;}
public:
	RECT	AdjustTitleRect(HDC hDC, const RECT &titleRect);
	RECT	AdjustByReservedMargin(HDC hDC, const RECT &destRect, const RECT &plotRect);

protected:
	DECLARE_FIELD_GENE_POINTOR(CPlotImpl, FramePlot, p);

public:
	virtual	void		FinalDraw( HDC hDC, const RECT &destRect );
	void				DrawDefScreen(HDC hDC, const RECT &destRect);

	virtual	void		SomeSet(){};
	void				SetLastRects( HDC hDC, const RECT &destRect);
	void				SetLastAnotherRects( HDC hDC, const RECT &destRect);

public:	
	virtual int		RegionIdentify(HDC hDC,POINT point);

	virtual	void	SetApperanceMode(const int &mode);
	void			ResetApperance();

	void			SetBrisk();

public:
	virtual	CPlotImpl		*ClonePlotImpl()=0;
	virtual	CHandler		*GetChildHandler()=0;
	virtual	CReactStatus	*GetChildReactStatus()=0;

	// [REFACTOR] Delegation overrides for the CPlotBasicImpl query surface so
	// that data objects reaching this object through a CPlotBasicImpl* back-
	// reference can read the real property values held by the mixin / basement
	// subobjects (no CPlotImpl* downcast). CPlotBasicImpl is the common base of
	// the 2D (CPlotImpl) and 3D (CTDPlotImpl) plots, so the back-reference type
	// is CPlotBasicImpl*, not CPlot*.
	COLORREF	GetBkgndColor() const override { return CCanvasImpl::GetBkgndColor(); }
	int			GetBorderSize() const override { return CCanvasImpl::GetBorderSize(); }
	bool		IsLightDataRegion() const override { return CCanvasImpl::IsLightDataRegion(); }
	LOGFONT&	GetTitleFont() override { return CTitleImpl::GetTitleFont(); }
	bool		IsXLogarithm() override { return CRangesImpl<CPlotImpl>::IsXLogarithm(); }
	bool		IsYLogarithm() override { return CRangesImpl<CPlotImpl>::IsYLogarithm(); }
	bool		IsXTime() override { return CAxesImpl::IsXTime(); }
	bool		IsYTime() override { return CAxesImpl::IsYTime(); }
	tstring		GetXTimeFormat() override { return CAxesImpl::GetXTimeFormat(); }
	tstring		GetYTimeFormat() override { return CAxesImpl::GetYTimeFormat(); }
	bool		IsXOpposite() const override { return CPlot::IsXOpposite(); }
	bool		IsYOpposite() const override { return CPlot::IsYOpposite(); }
	int			GetLightLineSize() const override { return CPlot::GetLightLineSize(); }
	const tstring&	GetPlotName() const override { return CPlot::GetPlotName(); }

	static	CPlotImpl		*CreatePlotImpl(tstring plotName);

	static	vector<fcnCreatePlotImpl*>	m_vFcnCreatePlotImpl;

	// [FIX R2] per-instance cache (was a function-local static inside FinalDraw) used for
	// incremental-redraw region detection; member scope fixes cross-instance / re-entrant sharing.
	RECT	m_dRectCache;
};

Declare_Namespace_End