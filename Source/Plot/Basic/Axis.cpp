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

#pragma warning(disable:4786)
#include "Axis.h"
#include "Plot.h"
#include "Global.h"

using namespace NsCChart;

CAxis::CAxis() : m_hPattern(0)
{
	m_nApperanceMode = kNormal;
	SetDefaults();
}

CAxis::~CAxis()
{
	DeleteUsedHandles();
}

void	CAxis::SetDefaults()
{
	m_bVisible = true;
	m_bShowAxisLine = true;
	m_strTitle = _TEXT("");
	m_nLocation = kLocationBottom;

#ifdef DEFAULT_WHITE_BACKGROUND
	m_crAxisColor = RGB(0, 100, 0);
	m_crTitleColor = RGB(0, 0, 0);
#else
	m_crAxisColor = RGB(0, 255, 0);
	m_crTitleColor = RGB(255, 255, 255);
#endif
	m_bShowTitleRect = false;
	m_nTitleRectLineSize = 1;
	m_nTitleRectLineStyle = PS_SOLID;

	m_fTickLength = 10;
	m_fMinorTickLength = 5;
	m_nTickPosition = kTickPositionInner;
	m_nMinorTickPosition = kTickPositionInner;
	m_nTickSize = 1;
	m_nMinorTickSize = 1;
	m_crTickColor = m_crAxisColor;
	m_crMinorTickColor = m_crAxisColor;

	m_bTickLabelWithdraw = false;
	m_nTickLabelWithdrawLength = 0;
	m_bTickLabelSEOnly = false;

	m_bShowMajorTicks = true;
	m_bShowMinorTicks = true;

	m_nBrushType = kBrushNull;
	m_crBgColor = RGB(128, 128, 128);
	m_nHatchStyle = HS_CROSS;
	m_crHatchColor = RGB(128, 128, 128);
	if(m_hPattern)
	{
		DeleteObject(m_hPattern);
		m_hPattern = 0;
	}
	m_bBorderShow = false;
	m_nBorderSize = 1;

	m_bArrowStart = false;
	m_bArrowEnd = false;
	m_nArrowSize = 6;
	m_nArrowRatio = 4;
	m_bArrowFlatBottom = false;
	m_bArrowReverse = false;

	m_bShowTitle = true;
	m_crTickLabelColor = m_crAxisColor;
	m_bTickLabelShow = true;
	m_nTitleGap = 0;

	m_nLineSize = 1;
	m_nLineStyle = PS_SOLID;

	m_nMarginHorizontal = 0;
	m_nMarginVertical = 0;

	m_nAxisGap = 3;
	m_nLabelGap = 3;
	m_bDespiteLow = false;
	m_bDespiteHigh = false;

	m_bLighted = false;
	m_bSelected = false;

	m_nTitlePosition = 0;
	SIZE offset = {0, 0};
	m_sizeTitleOffset = offset;
	m_sizeLabelOffset = offset;
	m_strLabelSuffix = _TEXT("");
	m_strLabelPrefix = _TEXT("");
	m_strLabelFormat = _TEXT("%g");

	m_bSameColor = true;

	m_bManualLabel = false;
	m_vstrAlternateLabels.clear();

	m_bMapAlternateMode = false;
	m_fMapAlternateStartVal = 0.0;

	m_bManualLabelColor = false;
	m_vcrManualLabelColors.clear();

	HFONT hFont;

	hFont = CreateFont(30, 0, 0, 0, FW_NORMAL, FALSE, FALSE, 0, ANSI_CHARSET,
				OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS, PROOF_QUALITY,
				DEFAULT_PITCH | FF_SWISS, _TEXT("Arial"));
	GetObject(hFont, sizeof(LOGFONT), &m_lfTitleFont);
	DeleteObject(hFont);
	hFont = CreateFont(24, 0, 0, 0, FW_NORMAL, FALSE, FALSE, 0, ANSI_CHARSET,
				OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS, PROOF_QUALITY,
				DEFAULT_PITCH | FF_SWISS, _TEXT("Arial"));
	GetObject(hFont, sizeof(LOGFONT), &m_lfLabelFont);
	DeleteObject(hFont);
	
	m_bTime = false;
	tstrset(m_strTimeFormat, _TEXT("%Y/%m/%d\n%H:%M:%S"));
	m_bMixTime = false;
	m_timeBase = 0;
	tstrset(m_strDecimalTimeFormat, _TEXT("::%0.12f"));
	m_bOmitZeroDecimalTime = true;

	m_bReplaceFirstLabel = false;
	m_bReplaceLastLabel = false;
	tstrset(m_strAlternateFirstLabel, _TEXT("First"));
	tstrset(m_strAlternateLastLabel, _TEXT("Last"));

	m_bColorBar = false;
	m_nColorBarWidth = 20;
	m_crBarColor1 = RGB(255, 0, 0);
	m_crBarColor2 = RGB(0, 0, 255);
	m_nColorBarMarginOuter = 4;
	m_nColorBarMarginInner = 0;
	m_bColorBarUserDrawing = false;
	m_fcnUserBarDraw = 0;
	m_pUserBarDrawData = 0;

	//m_bIndependent = false;

	m_bMinusTicks = false;
	m_bTwoStoreyX = false;
	m_bSciNotation = false;
	m_fSnFontRatio = 0.75;

	m_bYTitleVertical = true;

	m_bXLabelRotate = false;
	m_nXLabelRotateMethod = kLabelRotateL;
	m_nXLabelRotateModification = 5;

	m_vRanges4LabelHiden.clear();

	SetApperanceMode(m_nApperanceMode);

	m_fScaleFactorA = 1.0;
	m_fScaleFactorB = 0.0;
}

void	CAxis::DeleteUsedHandles()
{
	if(m_hPattern)
	{
		DeleteObject(m_hPattern);
		m_hPattern = 0;
	}
}

void	CAxis::CopySettings(const CAxis *src)
{
	DECLARE_MEMBER_SET(ApperanceMode, n);
	
	DECLARE_MEMBER_SET(Visible, b);
	DECLARE_MEMBER_SET(TickLength, f);
	DECLARE_MEMBER_SET(MinorTickLength, f);
	DECLARE_MEMBER_SET(TickPosition, n);
	DECLARE_MEMBER_SET(MinorTickPosition, n);
	DECLARE_MEMBER_SET(TickSize, n);
	DECLARE_MEMBER_SET(MinorTickSize, n);
	DECLARE_MEMBER_SET(TickColor, cr);
	DECLARE_MEMBER_SET(MinorTickColor, cr);

	DECLARE_MEMBER_SET(ShowAxisLine, b);
	DECLARE_MEMBER_SET(LineSize, n);
	DECLARE_MEMBER_SET(LineStyle, n);
	DECLARE_MEMBER_SET(AxisGap, n);
	DECLARE_MEMBER_SET(LabelGap, n);
	DECLARE_MEMBER_SET(DespiteLow, b);
	DECLARE_MEMBER_SET(DespiteHigh, b);

	DECLARE_MEMBER_SET(Title, str);
	DECLARE_MEMBER_SET(ShowTitle, b);
	DECLARE_MEMBER_SET(Location, n);
	DECLARE_MEMBER_SET(TitleGap, n);
	DECLARE_MEMBER_SET(TitleFont, lf);
	DECLARE_MEMBER_SET(LabelFont, lf);

	DECLARE_MEMBER_SET(AxisColor, cr);
	DECLARE_MEMBER_SET(TitleColor, cr);
	DECLARE_MEMBER_SET(ShowTitleRect, b);
	DECLARE_MEMBER_SET(TitleRectLineSize, n);
	DECLARE_MEMBER_SET(TitleRectLineStyle, n);
	
	DECLARE_MEMBER_SET(BrushType, n);
	DECLARE_MEMBER_SET(HatchStyle, n);
	DECLARE_MEMBER_SET(BgColor, cr);
	DECLARE_MEMBER_SET(HatchColor, cr);
	DECLARE_MEMBER_SET_HBITMAP(Pattern, h);
	DECLARE_MEMBER_SET(BorderShow, b);
	DECLARE_MEMBER_SET(BorderSize, n);
	
	DECLARE_MEMBER_SET(ArrowStart, b);
	DECLARE_MEMBER_SET(ArrowEnd, b);
	DECLARE_MEMBER_SET(ArrowSize, n);
	DECLARE_MEMBER_SET(ArrowRatio, n);
	DECLARE_MEMBER_SET(ArrowFlatBottom, b);
	DECLARE_MEMBER_SET(ArrowReverse, b);
	
	DECLARE_MEMBER_SET(ShowMajorTicks, b);
	DECLARE_MEMBER_SET(ShowMinorTicks, b);
	DECLARE_MEMBER_SET(TickLabelWithdraw, b);
	DECLARE_MEMBER_SET(TickLabelWithdrawLength, n);
	DECLARE_MEMBER_SET(TickLabelSEOnly, b);
	DECLARE_MEMBER_SET(TickLabelShow, b);
	DECLARE_MEMBER_SET(TickLabelColor, cr);

	DECLARE_MEMBER_SET(MarginHorizontal, n);
	DECLARE_MEMBER_SET(MarginVertical, n);
	
	DECLARE_MEMBER_SET(SameColor, b);
	
	DECLARE_MEMBER_SET(Lighted, b);
	DECLARE_MEMBER_SET(Selected, b);
	
	DECLARE_MEMBER_SET(TitlePosition, n);
	DECLARE_MEMBER_SET(TitleOffset, size);
	DECLARE_MEMBER_SET(LabelOffset, size);
	
	DECLARE_MEMBER_SET(ManualLabel, b);
	DECLARE_MEMBER_SET(MapAlternateMode, b);
	DECLARE_MEMBER_SET(MapAlternateStartVal, f);
	DECLARE_MEMBER_SET(AlternateLabels, vstr);
	DECLARE_MEMBER_SET(AlternateLabels, map);
	DECLARE_MEMBER_SET(LabelSuffix, str);
	DECLARE_MEMBER_SET(LabelPrefix, str);
	DECLARE_MEMBER_SET(LabelFormat, str);
	DECLARE_MEMBER_SET(ReplaceFirstLabel, b);
	DECLARE_MEMBER_SET(AlternateFirstLabel, str);
	DECLARE_MEMBER_SET(ReplaceLastLabel, b);
	DECLARE_MEMBER_SET(AlternateLastLabel, str);
	DECLARE_MEMBER_SET(ManualLabelColor, b);
	DECLARE_MEMBER_SET(ManualLabelColors, vcr);

	DECLARE_MEMBER_SET(ColorBar, b);
	DECLARE_MEMBER_SET(UserBarDraw, fcn);
	DECLARE_MEMBER_SET(ColorBarWidth, n);
	DECLARE_MEMBER_SET(BarColor1, cr);
	DECLARE_MEMBER_SET(BarColor2, cr);
	DECLARE_MEMBER_SET(ColorBarMarginOuter, n);
	DECLARE_MEMBER_SET(ColorBarMarginInner, n);
	DECLARE_MEMBER_SET(ColorBarUserDrawing, b);
	
	DECLARE_MEMBER_SET(Time, b);
	DECLARE_MEMBER_SET(TimeFormat, str);
	DECLARE_MEMBER_SET(MixTime, b);
	DECLARE_MEMBER_SET(Base, time);
	DECLARE_MEMBER_SET(DecimalTimeFormat, str);
	DECLARE_MEMBER_SET(OmitZeroDecimalTime, b);
	
	DECLARE_MEMBER_SET(MinusTicks, b);
	DECLARE_MEMBER_SET(TwoStoreyX, b);
	DECLARE_MEMBER_SET(SciNotation, b);
	DECLARE_MEMBER_SET(SnFontRatio, f);
	
	DECLARE_MEMBER_SET(YTitleVertical, b);

	DECLARE_MEMBER_SET(XLabelRotate, b);
	DECLARE_MEMBER_SET(XLabelRotateMethod, n);
	DECLARE_MEMBER_SET(XLabelRotateModification, n);
	
	DECLARE_MEMBER_SET(Ranges4LabelHiden, v);

	DECLARE_MEMBER_SET(ScaleFactorA, f);
	DECLARE_MEMBER_SET(ScaleFactorB, f);
}

void	CAxis::CopyAll(const CAxis *src)
{
	CopySettings(src);
}

void	CAxis::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForAxis);

	DECLARE_SERIAL_MEMBER(ApperanceMode, n);
	
	DECLARE_SERIAL_MEMBER(Visible, b);
	DECLARE_SERIAL_MEMBER(TickLength, f);
	DECLARE_SERIAL_MEMBER(MinorTickLength, f);
	DECLARE_SERIAL_MEMBER(TickPosition, n);
	DECLARE_SERIAL_MEMBER(MinorTickPosition, n);
	DECLARE_SERIAL_MEMBER(TickSize, n);
	DECLARE_SERIAL_MEMBER(MinorTickSize, n);
	DECLARE_SERIAL_MEMBER(TickColor, cr);
	DECLARE_SERIAL_MEMBER(MinorTickColor, cr);

	DECLARE_SERIAL_MEMBER(ShowAxisLine, b);
	DECLARE_SERIAL_MEMBER(LineSize, n);
	DECLARE_SERIAL_MEMBER(LineStyle, n);
	DECLARE_SERIAL_MEMBER(AxisGap, n);
	DECLARE_SERIAL_MEMBER(LabelGap, n);
	DECLARE_SERIAL_MEMBER(DespiteLow, b);
	DECLARE_SERIAL_MEMBER(DespiteHigh, b);

	DECLARE_SERIAL_MEMBER(Title, str);
	DECLARE_SERIAL_MEMBER(ShowTitle, b);
	DECLARE_SERIAL_MEMBER(Location, n);
	DECLARE_SERIAL_MEMBER(TitleGap, n);
	DECLARE_SERIAL_MEMBER(TitleFont, lf);
	DECLARE_SERIAL_MEMBER(LabelFont, lf);

	DECLARE_SERIAL_MEMBER(AxisColor, cr);
	DECLARE_SERIAL_MEMBER(TitleColor, cr);
	DECLARE_SERIAL_MEMBER(ShowTitleRect, b);
	DECLARE_SERIAL_MEMBER(TitleRectLineSize, n);
	DECLARE_SERIAL_MEMBER(TitleRectLineStyle, n);
	
	DECLARE_SERIAL_MEMBER(BrushType, n);
	DECLARE_SERIAL_MEMBER(HatchStyle, n);
	DECLARE_SERIAL_MEMBER(BgColor, cr);
	DECLARE_SERIAL_MEMBER(HatchColor, cr);
	static int cnt=1;
	tstring fileName;
	tostringstream ostr;
	ostr.str(_TEXT(""));
	ostr<<_TEXT("Axis_Pattern_")<<cnt<<_TEXT(".bmp");
	fileName = ostr.str();
	ar.SetCurName(fileName);
	DECLARE_SERIAL_MEMBER(Pattern, h);
	DECLARE_SERIAL_MEMBER(BorderShow, b);
	DECLARE_SERIAL_MEMBER(BorderSize, n);
	
	DECLARE_SERIAL_MEMBER(ArrowStart, b);
	DECLARE_SERIAL_MEMBER(ArrowEnd, b);
	DECLARE_SERIAL_MEMBER(ArrowSize, n);
	DECLARE_SERIAL_MEMBER(ArrowRatio, n);
	DECLARE_SERIAL_MEMBER(ArrowFlatBottom, b);
	DECLARE_SERIAL_MEMBER(ArrowReverse, b);
	
	DECLARE_SERIAL_MEMBER(ShowMajorTicks, b);
	DECLARE_SERIAL_MEMBER(ShowMinorTicks, b);
	DECLARE_SERIAL_MEMBER(TickLabelWithdraw, b);
	DECLARE_SERIAL_MEMBER(TickLabelWithdrawLength, n);
	DECLARE_SERIAL_MEMBER(TickLabelSEOnly, b);
	DECLARE_SERIAL_MEMBER(TickLabelShow, b);
	DECLARE_SERIAL_MEMBER(TickLabelColor, cr);

	DECLARE_SERIAL_MEMBER(MarginHorizontal, n);
	DECLARE_SERIAL_MEMBER(MarginVertical, n);
	
	DECLARE_SERIAL_MEMBER(SameColor, b);
	
	DECLARE_SERIAL_MEMBER(Lighted, b);
	DECLARE_SERIAL_MEMBER(Selected, b);
	
	DECLARE_SERIAL_MEMBER(TitlePosition, n);
	DECLARE_SERIAL_MEMBER(TitleOffset, size);
	DECLARE_SERIAL_MEMBER(LabelOffset, size);
	
	DECLARE_SERIAL_MEMBER(ManualLabel, b);
	DECLARE_SERIAL_MEMBER(MapAlternateMode, b);
	DECLARE_SERIAL_MEMBER(MapAlternateStartVal, f);
	DECLARE_SERIAL_MEMBER(AlternateLabels, vstr);
	DECLARE_SERIAL_MEMBER(AlternateLabels, map);
	DECLARE_SERIAL_MEMBER(LabelSuffix, str);
	DECLARE_SERIAL_MEMBER(LabelPrefix, str);
	DECLARE_SERIAL_MEMBER(LabelFormat, str);
	DECLARE_SERIAL_MEMBER(ReplaceFirstLabel, b);
	DECLARE_SERIAL_MEMBER(AlternateFirstLabel, str);
	DECLARE_SERIAL_MEMBER(ReplaceLastLabel, b);
	DECLARE_SERIAL_MEMBER(AlternateLastLabel, str);
	DECLARE_SERIAL_MEMBER(ManualLabelColor, b);
	DECLARE_SERIAL_MEMBER(ManualLabelColors, vcr);

	DECLARE_SERIAL_MEMBER(ColorBar, b);
//	DECLARE_SERIAL_MEMBER(UserBarDraw, fcn);
	DECLARE_SERIAL_MEMBER(ColorBarWidth, n);
	DECLARE_SERIAL_MEMBER(BarColor1, cr);
	DECLARE_SERIAL_MEMBER(BarColor2, cr);
	DECLARE_SERIAL_MEMBER(ColorBarMarginOuter, n);
	DECLARE_SERIAL_MEMBER(ColorBarMarginInner, n);
	DECLARE_SERIAL_MEMBER(ColorBarUserDrawing, b);
	
	DECLARE_SERIAL_MEMBER(Time, b);
	DECLARE_SERIAL_MEMBER(TimeFormat, str);
	DECLARE_SERIAL_MEMBER(MixTime, b);
	DECLARE_SERIAL_MEMBER(Base, time);
	DECLARE_SERIAL_MEMBER(DecimalTimeFormat, str);
	DECLARE_SERIAL_MEMBER(OmitZeroDecimalTime, b);
	
	DECLARE_SERIAL_MEMBER(MinusTicks, b);
	DECLARE_SERIAL_MEMBER(TwoStoreyX, b);
	DECLARE_SERIAL_MEMBER(SciNotation, b);
	DECLARE_SERIAL_MEMBER(SnFontRatio, f);
	
	DECLARE_SERIAL_MEMBER(YTitleVertical, b);

	DECLARE_SERIAL_MEMBER(XLabelRotate, b);
	DECLARE_SERIAL_MEMBER(XLabelRotateMethod, n);
	DECLARE_SERIAL_MEMBER(XLabelRotateModification, n);
	
	DECLARE_SERIAL_MEMBER(Ranges4LabelHiden, v);

	DECLARE_SERIAL_MEMBER(ScaleFactorA, f);
	DECLARE_SERIAL_MEMBER(ScaleFactorB, f);
}

int		CAxis::GetApperanceMode()
{
	return m_nApperanceMode;
}

void	CAxis::SetApperanceMode(const int &mode)
{
	m_nApperanceMode = mode;

	switch(mode)
	{
	case kExtraSmall:
		m_lfTitleFont.lfHeight = 10;
		m_lfLabelFont.lfHeight = 8;

		m_lfTitleFont.lfWeight = FW_THIN;
		m_lfLabelFont.lfWeight = FW_THIN;

		m_fTickLength = 4;
		m_fMinorTickLength = 2;
		break;
	case kSmall:
		m_lfTitleFont.lfHeight = 14;
		m_lfLabelFont.lfHeight = 12;

		m_lfTitleFont.lfWeight = FW_LIGHT;
		m_lfLabelFont.lfWeight = FW_LIGHT;

		m_fTickLength = 6;
		m_fMinorTickLength = 3;
		break;
	case kNormal:
		m_lfTitleFont.lfHeight = 18;
		m_lfLabelFont.lfHeight = 15;

		m_lfTitleFont.lfWeight = FW_NORMAL;
		m_lfLabelFont.lfWeight = FW_NORMAL;

		m_fTickLength = 8;
		m_fMinorTickLength = 4;
		break;
	case kLarge:
		m_lfTitleFont.lfHeight = 30;
		m_lfLabelFont.lfHeight = 24;

		m_lfTitleFont.lfWeight = FW_BOLD;
		m_lfLabelFont.lfWeight = FW_BOLD;

		m_fTickLength = 10;
		m_fMinorTickLength = 5;
		break;
	case kExtraLarge:
		m_lfTitleFont.lfHeight = 36;
		m_lfLabelFont.lfHeight = 28;

		m_lfTitleFont.lfWeight = FW_ULTRABOLD;
		m_lfLabelFont.lfWeight = FW_ULTRABOLD;

		m_fTickLength = 14;
		m_fMinorTickLength = 7;
		break;
	default:
		break;
	}
}

void	CAxis::SetTimeBase(tstring strTime, tstring strFmt)
{
	time_t mytm = 0;
	MyStr2Time(strTime, strFmt, mytm);
	m_timeBase = mytm;
}

bool	CAxis::IsXAxis()
{
/*	if(m_nLocation == kLocationBottom
		|| m_nLocation == kLocationTop
		|| m_nLocation == kLocationCenterHB
		|| m_nLocation == kLocationCenterHT)
		return true;
	else return false;*/
	return IsXAxis(m_nLocation);
}

tstring		CAxis::GetDescription()
{
	switch(GetLocation())
	{
	case kLocationLeft:
		switch(CGlobal::m_nLangurage)
		{
		case kLangEnglish:
			return _TEXT("Left axis");
		case kLangChinese:
			return _TEXT("左轴");
		}
		break;
	case kLocationRight:
		switch(CGlobal::m_nLangurage)
		{
		case kLangEnglish:
			return _TEXT("Right axis");
		case kLangChinese:
			return _TEXT("右轴");
		}
		break;
	case kLocationBottom:
		switch(CGlobal::m_nLangurage)
		{
		case kLangEnglish:
			return _TEXT("Bottom axis");
		case kLangChinese:
			return _TEXT("底轴");
		}
		break;
	case kLocationTop:
		switch(CGlobal::m_nLangurage)
		{
		case kLangEnglish:
			return _TEXT("Top axis");
		case kLangChinese:
			return _TEXT("顶轴");
		}
		break;
	case kLocationCenterVL:
		switch(CGlobal::m_nLangurage)
		{
		case kLangEnglish:
			return _TEXT("Center vertical axis, left side");
		case kLangChinese:
			return _TEXT("中央垂直轴，左侧");
		}
		break;
	case kLocationCenterVR:
		switch(CGlobal::m_nLangurage)
		{
		case kLangEnglish:
			return _TEXT("Center vertical axis, right side");
		case kLangChinese:
			return _TEXT("中央垂直轴，右侧");
		}
		break;
	case kLocationCenterHB:
		switch(CGlobal::m_nLangurage)
		{
		case kLangEnglish:
			return _TEXT("Center horizontal axis, bottom side");
		case kLangChinese:
			return _TEXT("中央水平轴，下方");
		}
		break;
	case kLocationCenterHT:
		switch(CGlobal::m_nLangurage)
		{
		case kLangEnglish:
			return _TEXT("Center horizontal axis, top side");
		case kLangChinese:
			return _TEXT("中央水平轴，上方");
		}
		break;
	}
	return _TEXT("");
}

bool	CAxis::IsXAxis(int location)
{
	if(location == kLocationBottom ||
		location == kLocationTop ||
		location == kLocationCenterHB ||
		location == kLocationCenterHT ||
		location == kLocationHZero)
	{
		return true;
	}
	else
	{
		return false;
	}
}

void	CAxis::SetAlternateMap(int nVal, tstring strVal)
{
	if(nVal<0)return;
	map<int, tstring>::iterator iter;
	iter = m_mapAlternateLabels.find(nVal);
	if(iter != m_mapAlternateLabels.end() )
	{
		iter->second = strVal;
	}
	else
	{
		m_mapAlternateLabels.insert(pair<int, tstring>(nVal, strVal));
	}
}

tstring	CAxis::GetAlternateMap(int nVal)
{
	if(nVal<0)return _TEXT("");
	map<int, tstring>::iterator iter;
	iter = m_mapAlternateLabels.find(nVal);
	if(iter != m_mapAlternateLabels.end() )
	{
		return iter->second;
	}
	else
	{
		return _TEXT("");
	}
}
