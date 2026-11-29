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
#pragma warning(disable:4786)
#include <vector>
#include <map>
#include "PlotUtility.h"
#include "MyString.h"
#include "MyDeclares.h"
#include "MyArchive.h"
using namespace std;

Declare_Namespace_CChart

class CAxis
{
public:
	CAxis();
	virtual ~CAxis();

protected:
	void	SetDefaults();
	void	DeleteUsedHandles();

	DECLARE_SETTING_FUNCS(CAxis);
	DECLARE_MYSERIAL(CAxis);
	
protected:
	int			m_nApperanceMode;
	
	DECLARE_FIELD_BOOL_V(bool, Visible, b);
	DECLARE_FIELD_GENE(float, TickLength, f);
	DECLARE_FIELD_GENE(float, MinorTickLength, f);
	DECLARE_FIELD_GENE(int, TickPosition, n);
	DECLARE_FIELD_GENE(int, MinorTickPosition, n);
	DECLARE_FIELD_GENE(int, TickSize, n);
	DECLARE_FIELD_GENE(int, MinorTickSize, n);
	DECLARE_FIELD_GENE(COLORREF, TickColor, cr);
	DECLARE_FIELD_GENE(COLORREF, MinorTickColor, cr);

	DECLARE_FIELD_BOOL_V(bool, ShowAxisLine, b);
	DECLARE_FIELD_GENE(int, LineSize, n);
	DECLARE_FIELD_GENE(int, LineStyle, n);
	DECLARE_FIELD_GENE(int, AxisGap, n);
	DECLARE_FIELD_GENE(int, LabelGap, n);
	DECLARE_FIELD_BOOL_V(bool, DespiteLow, b);
	DECLARE_FIELD_BOOL_V(bool, DespiteHigh, b);

	DECLARE_FIELD_GENE_CONSTREFER(tstring, Title, str);
	DECLARE_FIELD_BOOL_V(bool, ShowTitle, b);
	DECLARE_FIELD_GENE(int, Location, n);
	DECLARE_FIELD_GENE(int, TitleGap, n);
	DECLARE_FIELD_GENE_REFER(LOGFONT, TitleFont, lf);
	DECLARE_FIELD_GENE_REFER(LOGFONT, LabelFont, lf);

	DECLARE_FIELD_GENE(COLORREF, AxisColor, cr);
	DECLARE_FIELD_GENE(COLORREF, TitleColor, cr);
	DECLARE_FIELD_BOOL_V(bool, ShowTitleRect, b);
	DECLARE_FIELD_GENE(int, TitleRectLineSize, n);
	DECLARE_FIELD_GENE(int, TitleRectLineStyle, n);
	
	DECLARE_FIELD_GENE(int, BrushType, n);
	DECLARE_FIELD_GENE(int, HatchStyle, n);
	DECLARE_FIELD_GENE(COLORREF, BgColor, cr);
	DECLARE_FIELD_GENE(COLORREF, HatchColor, cr);
	DECLARE_FIELD_PATTERN(Pattern);
	DECLARE_FIELD_BOOL_V(bool, BorderShow, b);
	DECLARE_FIELD_GENE(int, BorderSize, n);
	
	DECLARE_FIELD_BOOL_V(bool, ArrowStart, b);
	DECLARE_FIELD_BOOL_V(bool, ArrowEnd, b);
	DECLARE_FIELD_GENE(int, ArrowSize, n);
	DECLARE_FIELD_GENE(int, ArrowRatio, n);
	DECLARE_FIELD_BOOL_V(bool, ArrowFlatBottom, b);
	DECLARE_FIELD_BOOL_V(bool, ArrowReverse, b);
	
	DECLARE_FIELD_BOOL_V(bool, ShowMajorTicks, b);
	DECLARE_FIELD_BOOL_V(bool, ShowMinorTicks, b);
	DECLARE_FIELD_BOOL_V(bool, TickLabelWithdraw, b);
	DECLARE_FIELD_GENE(int, TickLabelWithdrawLength, n);
	DECLARE_FIELD_BOOL_V(bool, TickLabelSEOnly, b);
	DECLARE_FIELD_BOOL_V(bool, TickLabelShow, b);
	DECLARE_FIELD_GENE(COLORREF, TickLabelColor, cr);

	DECLARE_FIELD_GENE(int, MarginHorizontal, n);
	DECLARE_FIELD_GENE(int, MarginVertical, n);
	
	DECLARE_FIELD_BOOL_V(bool, SameColor, b);
	
	DECLARE_FIELD_BOOL_V(bool, Lighted, b);
	DECLARE_FIELD_BOOL_V(bool, Selected, b);
	
	DECLARE_FIELD_GENE(int, TitlePosition, n);
	DECLARE_FIELD_GENE(SIZE, TitleOffset, size);
	DECLARE_FIELD_GENE(SIZE, LabelOffset, size);
	
	DECLARE_FIELD_BOOL_V(bool, ManualLabel, b);
	DECLARE_FIELD_BOOL_V(bool, MapAlternateMode, b);
	DECLARE_FIELD_GENE(double, MapAlternateStartVal, f);
	vector<tstring>		m_vstrAlternateLabels;
	map<int, tstring>	m_mapAlternateLabels;
	DECLARE_FIELD_GENE_CONSTREFER(tstring, LabelSuffix, str);
	DECLARE_FIELD_GENE_CONSTREFER(tstring, LabelPrefix, str);
	DECLARE_FIELD_GENE_CONSTREFER(tstring, LabelFormat, str);
	DECLARE_FIELD_BOOL_V(bool, ReplaceFirstLabel, b);
	DECLARE_FIELD_GENE_CONSTREFER(tstring, AlternateFirstLabel, str);
	DECLARE_FIELD_BOOL_V(bool, ReplaceLastLabel, b);
	DECLARE_FIELD_GENE_CONSTREFER(tstring, AlternateLastLabel, str);
	DECLARE_FIELD_BOOL_V(bool, ManualLabelColor, b);
	vector<COLORREF>	m_vcrManualLabelColors;

	bool		m_bColorBar;
	FcnUserBarDraw	*m_fcnUserBarDraw;
	void		*m_pUserBarDrawData;
	DECLARE_FIELD_GENE(int, ColorBarWidth, n);
	DECLARE_FIELD_GENE(COLORREF, BarColor1, cr);
	DECLARE_FIELD_GENE(COLORREF, BarColor2, cr);
	DECLARE_FIELD_GENE(int, ColorBarMarginOuter, n);
	DECLARE_FIELD_GENE(int, ColorBarMarginInner, n);
	DECLARE_FIELD_BOOL_V(bool, ColorBarUserDrawing, b);
	
	DECLARE_FIELD_BOOL_V(bool, Time, b);
	DECLARE_FIELD_GENE_CONSTREFER(tstring, TimeFormat, str);
	DECLARE_FIELD_BOOL_V(bool, MixTime, b);
	DECLARE_FIELD_GENE(time_t, Base, time);
	DECLARE_FIELD_GENE_CONSTREFER(tstring, DecimalTimeFormat, str);
	DECLARE_FIELD_BOOL_V(bool, OmitZeroDecimalTime, b);
	
	DECLARE_FIELD_BOOL_V(bool, MinusTicks, b);
	DECLARE_FIELD_BOOL_V(bool, TwoStoreyX, b);
	DECLARE_FIELD_BOOL_V(bool, SciNotation, b);
	DECLARE_FIELD_GENE(double, SnFontRatio, f);
	
	DECLARE_FIELD_BOOL_V(bool, YTitleVertical, b);

	DECLARE_FIELD_BOOL_V(bool, XLabelRotate, b);
	DECLARE_FIELD_GENE(int, XLabelRotateMethod, n);
	DECLARE_FIELD_GENE(int, XLabelRotateModification, n);
	
	DECLARE_FIELD_GENE_REFER(vector<DataRange>, Ranges4LabelHiden, v);

	DECLARE_FIELD_GENE(double, ScaleFactorA, f);
	DECLARE_FIELD_GENE(double, ScaleFactorB, f);

public:
	void		SetAlternateMap(int nVal, tstring strVal);
	tstring		GetAlternateMap(int nVal);
	
	void			SetTimeBase(tstring strTime, tstring strFmt);

	inline bool		IsShowColorBar(){return this->m_bColorBar;}
	inline void		SetShowColorBar( bool crBar ){this->m_bColorBar = crBar;if(crBar){SetTickPosition(kTickPositionInner); SetMinorTickPosition(kTickPositionInner);} /*else{SetTickPosition(kTickPositionOuter); SetMinorTickPosition(kTickPositionOuter);}*/}
	inline void		SetFcnUserBarDraw(FcnUserBarDraw func, void *pData = NULL){this->m_fcnUserBarDraw = func; this->m_pUserBarDrawData = pData;}

	inline vector<tstring>		&GetAlternateLabels() { return this->m_vstrAlternateLabels; }
	inline map<int, tstring>	&GetMapAlternateLabels() { return this->m_mapAlternateLabels; }
	inline vector<COLORREF>		&GetManualLabelColors() {return this->m_vcrManualLabelColors;}

	bool			IsXAxis();

	int				GetApperanceMode();
	void			SetApperanceMode(const int &mode);

public:
	tstring			GetDescription();
	static bool		IsXAxis(int location);
};

Declare_Namespace_End