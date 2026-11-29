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

#ifndef __STEMPLOTIMPL_H_122333444455555__
#define __STEMPLOTIMPL_H_122333444455555__

#include "../../Basic/MyArchive.h"
#include "../../Basic/XYPlotImpl.h"
#include "../../Basic/XYHandler.h"
#include "StemPlot.h"
#include "StemHandler.h"

Declare_Namespace_CChart

typedef class CStemProp : public CBaseProp
{
public:
	CStemProp(){this->m_strPropName=_TEXT("StemProp"); SetDefaults();}
	virtual ~CStemProp(){}
	void	SetDefaults()
	{
		this->m_vfAlternateValOnTop.clear();
		this->m_vfSkippedValOnTop.clear();
		this->m_bShowValOnTop = false;
		this->m_bReplaceValOnTop = false;
		this->m_bSkipSomeValOnTop = false;
		this->m_bValOutOfBar = true;
		HFONT hfont=(HFONT)GetStockObject(DEFAULT_GUI_FONT);
		if (hfont!=NULL)
		{
			::GetObject(hfont, sizeof(LOGFONT), &this->m_lfLogFontValOnTop);
			::DeleteObject(hfont);
		}
		this->m_crStemCurveColor = RGB(128, 128, 128);

		this->m_bStemSparkleEffect = true;
		this->m_nStemSparkleType = kGradientVCt2Bd;

		this->m_bStemGradientEffect = false;

		this->m_crStemGradientColor0 = RGB(128, 128, 128);
	}
	
	void		CopySettings(const CStemProp *src)
	{
		this->m_vfAlternateValOnTop = src->m_vfAlternateValOnTop;
		this->m_vfSkippedValOnTop = src->m_vfSkippedValOnTop;
		DECLARE_MEMBER_SET(ShowValOnTop, b);
		DECLARE_MEMBER_SET(ReplaceValOnTop, b);
		DECLARE_MEMBER_SET(SkipSomeValOnTop, b);
		DECLARE_MEMBER_SET(ValOutOfBar, b);
		DECLARE_MEMBER_SET(LogFontValOnTop, lf);
		DECLARE_MEMBER_SET(StemCurveColor, cr);

		DECLARE_MEMBER_SET(StemSparkleEffect, b);
		DECLARE_MEMBER_SET(StemSparkleType, n);

		DECLARE_MEMBER_SET(StemGradientEffect, b);
	
		DECLARE_MEMBER_SET(StemGradientColor0, cr);
	}
	void		CopyAll(const CStemProp *src)
	{
		CopySettings(src);
	}

	void		Serialize(CMyArchive &ar)
	{
		DECLARE_SERIAL_HEADER(ForStemProp);

		int m_ptCnt;
		do 
		{
			m_ptCnt = (int)this->m_vfAlternateValOnTop.size();
			DECLARE_SERIAL_MEMBER(Cnt, pt);
			if(m_ptCnt<=0)break;
			if(!ar.IsStoreing())
			{
				this->m_vfAlternateValOnTop.resize(m_ptCnt);
			}
			for(size_t i=0; i<this->m_vfAlternateValOnTop.size(); ++i)
			{
				if(ar.IsStoreing())
				{
					ar<<this->m_vfAlternateValOnTop[i];
				}
				else
				{
					ar>>this->m_vfAlternateValOnTop[i];
				}
			}
		} while (false);

		do 
		{
			m_ptCnt = (int)this->m_vfSkippedValOnTop.size();
			DECLARE_SERIAL_MEMBER(Cnt, pt);
			if(m_ptCnt<=0)break;
			if(!ar.IsStoreing())
			{
				this->m_vfSkippedValOnTop.resize(m_ptCnt);
			}
			for(size_t i=0; i<this->m_vfSkippedValOnTop.size(); ++i)
			{
				if(ar.IsStoreing())
				{
					ar<<this->m_vfSkippedValOnTop[i];
				}
				else
				{
					ar>>this->m_vfSkippedValOnTop[i];
				}
			}
		} while (false);

		DECLARE_SERIAL_MEMBER(ShowValOnTop, b);
		DECLARE_SERIAL_MEMBER(ReplaceValOnTop, b);
		DECLARE_SERIAL_MEMBER(SkipSomeValOnTop, b);
		DECLARE_SERIAL_MEMBER(ValOutOfBar, b);
		DECLARE_SERIAL_MEMBER(LogFontValOnTop, lf);
		DECLARE_SERIAL_MEMBER(StemCurveColor, cr);

		DECLARE_SERIAL_MEMBER(StemSparkleEffect, b);
		DECLARE_SERIAL_MEMBER(StemSparkleType, n);

		DECLARE_SERIAL_MEMBER(StemGradientEffect, b);

		DECLARE_SERIAL_MEMBER(StemGradientColor0, cr);
	}
	
public:
	std::vector<double> m_vfAlternateValOnTop;
	std::vector<double> m_vfSkippedValOnTop;
	DECLARE_FIELD_BOOL_V(bool, ShowValOnTop, b);
	DECLARE_FIELD_BOOL_V(bool, ReplaceValOnTop, b);
	DECLARE_FIELD_BOOL_V(bool, SkipSomeValOnTop, b);
	DECLARE_FIELD_BOOL_V(bool, ValOutOfBar, b);
	DECLARE_FIELD_GENE_REFER(LOGFONT, LogFontValOnTop, lf);
	DECLARE_FIELD_GENE(COLORREF, StemCurveColor, cr);

	DECLARE_FIELD_BOOL_V(bool, StemSparkleEffect, b);
	DECLARE_FIELD_GENE(int, StemSparkleType, n);

	DECLARE_FIELD_BOOL_V(bool, StemGradientEffect, b);

	DECLARE_FIELD_GENE(COLORREF, StemGradientColor0, cr);

}StemProp, *pStemProp;

class	CStemPlotImpl : public CStemPlot,
						public CXYPlotImpl
{
public:
	CStemPlotImpl();
	virtual ~CStemPlotImpl();

	DECLARE_SETTING_FUNCS_FULL(CStemPlotImpl);
	DECLARE_MYSERIAL(CStemPlotImpl);
	DECLARE_CHILD_CREATING_NOREACT(CStemPlotImpl);

protected:
	int		m_nMaxSize;

public:
	virtual	TCHAR*		GetTypeName(){return _TEXT("StemPlot");}
	virtual	void		FinalDraw( HDC hDC, const RECT &destRect );

public:
	int		AddStems(vector<double> &vData);
	int		AddStems(double *pData, int nLen);
	int		AddSingleStem(double data, int which);

	void	SetXLabel(tstring label, int which);
	void	SetDrawCurve(bool bDraw, int whichData);

public:
	void	SetShowValOnTop(bool show, int which);
	void	SetReplaceValOnTop(bool replc, int which);
	void	SetSkipSomeValOnTop(bool skip, int which);
	void	SetAlternateValOnTop(const vector<double> vVal, int which);
	void	SetAlternateValOnTop(double *pVal, int nLen, int which);
	void	SetSkippedValOnTop(vector<double> vVal, int which);
	void	SetSkippedValOnTop(double *pVal, int nLen, int which);
	void	AddSkippedValOnTop(double val, int which);
	void	SetValOutOfBar(bool out, int which);
	LOGFONT	&GetLogFontValOnTop(int which);
	void	SetLogFontValOnTop(const LOGFONT &lf, int which);
	void	SetLfHeightValOnTop(int height, int which);
	void	SetSingleStemColor(COLORREF cr, int nWhichStem, int which);
	void	SetStemCurveColor(COLORREF cr, int which);
	void	SetStemSparkleEffect(bool sparkle, int which);
	void	SetStemSparkleType(int nType, int which);
	void	SetStemGradientEffect(bool gradient, int which);
	void	SetStemGradientColor0(COLORREF cr, int which);

protected:
	void	DrawSinglePlotData( int which, HDC hDC, const double **ppfRange );
	void	Draw3DFaceAdded(int which, HDC hDC, const RECT &plotRect, const double **ppfRange);
	COLORREF	GetShadowColorYAdded(COLORREF crFace);
	COLORREF	GetShadowColorXAdded(COLORREF crFace);

	void	GetFrontFace(int which, int iPoint, const RECT &plotRect, const double *xRange, const double *yRange, RECT &faceRect);
	void	Get3DXFaceAdded(const RECT &faceRect, POINT pt[4]);
	void	Get3DYFaceAdded(const RECT &faceRect, POINT pt[4]);

	void	ChangeAxisData(const RECT &plotRect);

	RECT	GetValueRect(HDC hDC, tstring text, const RECT &faceRect, int which);

public:
	void	GetPlotRange( double *xRange, double *yRange );
	int		GetNearestPlotData( HDC hDC, POINT point );

public:
	bool	PtInDataArea( int which, HDC hDC, POINT point, const RECT &plotRect, const double *xRange, const double *yRange );
	void	SetMaxSeriesLen(int len);
	void	UpdateStemValue(double value, int nWhichStem, int nWhichSeries);
};

class CStemPlotImplI :	public CStemPlotImpl,
						public CStemHandler<CStemPlotImplI>,
						public CXYReactStatus<CStemPlotImplI>
{
public:
	CStemPlotImplI();
	virtual ~CStemPlotImplI();

	DECLARE_SETTING_FUNCS_FULL(CStemPlotImplI);
	DECLARE_MYSERIAL(CStemPlotImplI);
	DECLARE_CHILD_CREATING(CStemPlotImplI);
//	bool	ShowDlgBySelection(HDC hDC);
};

void	InitPageParaSpecial(CStemPlotImplI *plot, vPagePara &vPP);
void	CreateOscilloPopup(CStemPlotImplI *plot, HMENU menu);
int		InterpretOscilloPopupItem( CStemPlotImplI *plot, HWND hWnd, int result );
void	CreateExtraFunctionPopup(CStemPlotImplI *plot, HMENU subMenu);
void	CreateTooltipPopup(CStemPlotImplI *plot, HMENU subMenu);
int		InterpretExtraFunctionPopupItem( CStemPlotImplI *plot, HWND hWnd, int result );
int		InterpretTooltipPopupItem( CStemPlotImplI *plot, HWND hWnd, int result );

Declare_Namespace_End

#endif
