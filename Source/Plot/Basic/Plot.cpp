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

#include "Global.h"
#include "Plot.h"
#include "ColorTable.h"
#include <time.h>

using namespace NsCChart;

int			CPlot::m_nColorsInTable = sizeof(crTableDef)/sizeof(crTableDef[0]);
COLORREF	*CPlot::m_pColorTable = (COLORREF *)crTableDef;

void	CPlot::SetColorTable(int nTableIndex)
{
	if(nTableIndex>=0 && nTableIndex<sizeof(ColorTables)/sizeof(ColorTables[0]))
	{
		m_nColorsInTable	=	ColorTables[nTableIndex].nColors;
		m_pColorTable		=	ColorTables[nTableIndex].pColorTable;
	}
	else
	{
		m_nColorsInTable	=	ColorTables[0].nColors;
		m_pColorTable		=	ColorTables[0].pColorTable;
	}
}

/////////////////////////////////////////////////////////////////////////
// Class CPlot

CPlot::CPlot()
{
	SetDefaults();

	InitPlotName();

	m_fcnDefScreen = 0;
	m_pParaDefScreen = 0;
	
	m_fcnUserDrawing = 0;
	m_pParaUserDrawing = 0;
	
	m_fcnUserUpdate = 0;
	m_pParaUserUpdate = 0;

	m_fcnUserTooltip = 0;
	m_pParaUserTooltip = 0;

	m_fcnUserAction = 0;
	m_pParaUserAction = 0;

#ifdef _DEBUG
	_TRACE(_T("The CPlot object is initilized.\n"));
#endif
}

CPlot::~CPlot()
{
#ifdef _DEBUG
	_TRACE(_T("The CPlot object is finalized.\n"));
#endif	
}

void	CPlot::SetDefaults()
{
	m_nMarginLeft	=	4;
	m_nMarginRight	=	4;
	m_nMarginBottom	=	4;
	m_nMarginTop	=	4;

	m_nMinMargin = 0;

	m_nReservedMarginLeft	=	0;
	m_nReservedMarginRight	=	0;
	m_nReservedMarginBottom	=	0;
	m_nReservedMarginTop	=	0;

	m_bLeftFixed	=	false;
	m_bRightFixed	=	false;
	m_bBottomFixed	=	false;
	m_bTopFixed		=	false;

	m_nFixLeft		=	0;
	m_nFixRight		=	0;
	m_nFixBottom	=	0;
	m_nFixTop		=	0;

	m_bLSLineExpand	=	true;
	m_crSelectColor =	RGB(192,64,128);
	m_crLightColor	=	RGB(168,128,224);
	m_nSelectLineSize=	2;
	m_nSelectLineStyle=	PS_SOLID;
	m_nLightLineSize=	2;
	m_nLightLineStyle=	PS_SOLID;

	m_nApperanceMode = kNormal;

	m_nPointDesType = kDesXYNearest;
	m_nPointDesAccuracy = 4;

	m_bPlotSelected = false;
	m_bPlotLighted = false;
	m_bNewDataComming = false;
	m_bFirstDraw = true;
	m_bNothingElse = false;
	m_bOptimalUpdateDataRegionOnly = false;
	m_bForceUpdateAllRegionOnce = false;
	
	m_bEqualXYAxis	= false;
	m_bEqualXYScale = false;

	m_bXOpposite	= false;
	m_bYOpposite	= false;

	m_bSwitchReverse	= false;
	m_bKeySel0Start		= false;
	m_bDrawBasicAnyway	= false;

	switch(CGlobal::m_nLangurage)
	{
	case kLangChinese:
		tstrset(m_strDefaultMain, _TEXT("CChart数据可视化库"));
		tstrset(m_strDefaultSub, _TEXT("版权所有。\n保留所有权利。\nwww.cchart.net"));
		tstrset(m_strWaterMarkString, _TEXT("版权所有,请联系作者\nQQ&微信:1541583\n邮件:baita00@aliyun.com"));
		break;
	case kLangEnglish:
	default:
		tstrset(m_strDefaultMain, _TEXT("CChart Library"));
		tstrset(m_strDefaultSub, _TEXT("Designed by Yang Guojun\nAll Right Reserved.\nwww.cchart.net"));
		tstrset(m_strWaterMarkString, _TEXT("Copyright(C) 2019\nPlease contact the author."));
		break;
	}
	m_bWaterMarking = false;
	m_nWaterMarkSize = 48;
	m_crWaterMarkColor = RGB(192, 64, 64);
	m_nWaterMarkAlpha = 10;
	m_strWaterMarkFontname = _T("新宋体");

	m_bDefFrameShow = true;

	m_bUserFlag = false;
	m_pUserPointer = NULL;

	m_sizeAdditionalCanvasOffset.cx = m_sizeAdditionalCanvasOffset.cy = 0;
	m_bDuiRepair = false;
}

void	CPlot::CopySettings(const CPlot *src)
{
	DECLARE_MEMBER_SET(MarginLeft, n);
	DECLARE_MEMBER_SET(MarginRight, n);
	DECLARE_MEMBER_SET(MarginBottom, n);
	DECLARE_MEMBER_SET(MarginTop, n);
	DECLARE_MEMBER_SET(MinMargin, n);
	DECLARE_MEMBER_SET(ReservedMarginLeft, n);
	DECLARE_MEMBER_SET(ReservedMarginRight, n);
	DECLARE_MEMBER_SET(ReservedMarginBottom, n);
	DECLARE_MEMBER_SET(ReservedMarginTop, n);
	DECLARE_MEMBER_SET(LeftFixed, b);
	DECLARE_MEMBER_SET(RightFixed, b);
	DECLARE_MEMBER_SET(BottomFixed, b);
	DECLARE_MEMBER_SET(TopFixed, b);
	DECLARE_MEMBER_SET(FixLeft, n);
	DECLARE_MEMBER_SET(FixRight, n);
	DECLARE_MEMBER_SET(FixBottom, n);
	DECLARE_MEMBER_SET(FixTop, n);
	DECLARE_MEMBER_SET(LSLineExpand, b);
	DECLARE_MEMBER_SET(SelectColor, cr);
	DECLARE_MEMBER_SET(LightColor, cr);
	DECLARE_MEMBER_SET(SelectLineSize, n);
	DECLARE_MEMBER_SET(LightLineSize, n);
	DECLARE_MEMBER_SET(SelectLineStyle, n);
	DECLARE_MEMBER_SET(LightLineStyle, n);
	DECLARE_MEMBER_SET(PlotName, str);
	
	DECLARE_MEMBER_SET(DefFrameShow, b);
	DECLARE_MEMBER_SET(DefScreen, fcn);
	DECLARE_MEMBER_SET(UserDrawing, fcn);
	DECLARE_MEMBER_SET(UserUpdate, fcn);
	DECLARE_MEMBER_SET(UserTooltip, fcn);
	DECLARE_MEMBER_SET(UserAction, fcn);
	
	DECLARE_MEMBER_SET(FcnUserUpdate, v);
	
	DECLARE_MEMBER_SET(PointDesType, n);
	DECLARE_MEMBER_SET(PointDesAccuracy, n);
	
	DECLARE_MEMBER_SET(PlotSelected, b);
	DECLARE_MEMBER_SET(PlotLighted, b);
	DECLARE_MEMBER_SET(NewDataComming, b);
	DECLARE_MEMBER_SET(FirstDraw, b);
	DECLARE_MEMBER_SET(NothingElse, b);
	DECLARE_MEMBER_SET(OptimalUpdateDataRegionOnly, b);
	DECLARE_MEMBER_SET(ForceUpdateAllRegionOnce, b);
	
	DECLARE_MEMBER_SET(EqualXYAxis, b);
	DECLARE_MEMBER_SET(EqualXYScale, b);
	
	DECLARE_MEMBER_SET(XOpposite, b);
	DECLARE_MEMBER_SET(YOpposite, b);
	
	DECLARE_MEMBER_SET(SwitchReverse, b);
	DECLARE_MEMBER_SET(KeySel0Start, b);
	DECLARE_MEMBER_SET(DrawBasicAnyway, b);
	
	DECLARE_MEMBER_SET(DefaultMain, str);
	DECLARE_MEMBER_SET(DefaultSub, str);
	DECLARE_MEMBER_SET(WaterMarking, b);
	DECLARE_MEMBER_SET(WaterMarkString, str);
	DECLARE_MEMBER_SET(WaterMarkSize, n);
	DECLARE_MEMBER_SET(WaterMarkColor, cr);
	DECLARE_MEMBER_SET(WaterMarkAlpha, n);
	DECLARE_MEMBER_SET(WaterMarkFontname, str);
	DECLARE_MEMBER_SET(ApperanceMode, n);

	DECLARE_MEMBER_SET(ColorsInTable, n);

	DECLARE_MEMBER_SET(UserFlag, b);
	DECLARE_MEMBER_SET(UserPointer, p);

	DECLARE_MEMBER_SET(AdditionalCanvasOffset, size);
	DECLARE_MEMBER_SET(DuiRepair, b);
}

void	CPlot::CopyAll(const CPlot *src)
{
	CopySettings(src);
}

void	CPlot::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForPlot);

	DECLARE_SERIAL_MEMBER(MarginLeft, n);
	DECLARE_SERIAL_MEMBER(MarginRight, n);
	DECLARE_SERIAL_MEMBER(MarginBottom, n);
	DECLARE_SERIAL_MEMBER(MarginTop, n);
	DECLARE_SERIAL_MEMBER(MinMargin, n);
	DECLARE_SERIAL_MEMBER(ReservedMarginLeft, n);
	DECLARE_SERIAL_MEMBER(ReservedMarginRight, n);
	DECLARE_SERIAL_MEMBER(ReservedMarginBottom, n);
	DECLARE_SERIAL_MEMBER(ReservedMarginTop, n);
	DECLARE_SERIAL_MEMBER(LeftFixed, b);
	DECLARE_SERIAL_MEMBER(RightFixed, b);
	DECLARE_SERIAL_MEMBER(BottomFixed, b);
	DECLARE_SERIAL_MEMBER(TopFixed, b);
	DECLARE_SERIAL_MEMBER(FixLeft, n);
	DECLARE_SERIAL_MEMBER(FixRight, n);
	DECLARE_SERIAL_MEMBER(FixBottom, n);
	DECLARE_SERIAL_MEMBER(FixTop, n);
	DECLARE_SERIAL_MEMBER(LSLineExpand, b);
	DECLARE_SERIAL_MEMBER(SelectColor, cr);
	DECLARE_SERIAL_MEMBER(LightColor, cr);
	DECLARE_SERIAL_MEMBER(SelectLineSize, n);
	DECLARE_SERIAL_MEMBER(LightLineSize, n);
	DECLARE_SERIAL_MEMBER(SelectLineStyle, n);
	DECLARE_SERIAL_MEMBER(LightLineStyle, n);
	DECLARE_SERIAL_MEMBER(PlotName, str);
	
	DECLARE_SERIAL_MEMBER(DefFrameShow, b);
// 	DECLARE_SERIAL_MEMBER(DefScreen, fcn);
// 	DECLARE_SERIAL_MEMBER(UserDrawing, fcn);
// 	DECLARE_SERIAL_MEMBER(UserUpdate, fcn);
// 	DECLARE_SERIAL_MEMBER(UserTooltip, fcn);
// 	DECLARE_SERIAL_MEMBER(UserAction, fcn);
// 	
// 	DECLARE_SERIAL_MEMBER(FcnUserUpdate, v);
	
	DECLARE_SERIAL_MEMBER(PointDesType, n);
	DECLARE_SERIAL_MEMBER(PointDesAccuracy, n);
	
	DECLARE_SERIAL_MEMBER(PlotSelected, b);
	DECLARE_SERIAL_MEMBER(PlotLighted, b);
	DECLARE_SERIAL_MEMBER(NewDataComming, b);
	DECLARE_SERIAL_MEMBER(FirstDraw, b);
	DECLARE_SERIAL_MEMBER(NothingElse, b);
	DECLARE_SERIAL_MEMBER(OptimalUpdateDataRegionOnly, b);
	DECLARE_SERIAL_MEMBER(ForceUpdateAllRegionOnce, b);
	
	DECLARE_SERIAL_MEMBER(EqualXYAxis, b);
	DECLARE_SERIAL_MEMBER(EqualXYScale, b);
	
	DECLARE_SERIAL_MEMBER(XOpposite, b);
	DECLARE_SERIAL_MEMBER(YOpposite, b);
	
	DECLARE_SERIAL_MEMBER(SwitchReverse, b);
	DECLARE_SERIAL_MEMBER(KeySel0Start, b);
	DECLARE_SERIAL_MEMBER(DrawBasicAnyway, b);
	
	DECLARE_SERIAL_MEMBER(DefaultMain, str);
	DECLARE_SERIAL_MEMBER(DefaultSub, str);
	DECLARE_SERIAL_MEMBER(WaterMarking, b);
	DECLARE_SERIAL_MEMBER(WaterMarkString, str);
	DECLARE_SERIAL_MEMBER(WaterMarkSize, n);
	DECLARE_SERIAL_MEMBER(WaterMarkColor, cr);
	DECLARE_SERIAL_MEMBER(WaterMarkAlpha, n);
	DECLARE_SERIAL_MEMBER(WaterMarkFontname, str);
	DECLARE_SERIAL_MEMBER(ApperanceMode, n);
	
	DECLARE_SERIAL_MEMBER(ColorsInTable, n);

	DECLARE_SERIAL_MEMBER(UserFlag, b);
	//DECLARE_SERIAL_MEMBER(UserPointer, p);

	DECLARE_SERIAL_MEMBER(AdditionalCanvasOffset, size);
	DECLARE_SERIAL_MEMBER(DuiRepair, b);
}

void	CPlot::InitPlotName()
{
	tstring str=_TEXT("Plot");
	TCHAR szTimeString[128];
	//memset(szTimeString, 0, 128);
	
	time_t ltime;
	_tzset();
	time( &ltime );
	struct tm *today;
#if defined(_MSC_VER) && (_MSC_VER>=1300)
	today = new struct tm;
	localtime_s( today, &ltime );
	_tcsftime( szTimeString, 128, _T("%Y%m%d%H%M%S"), today );
	delete today;
#else
	today = localtime( &ltime );
	_tcsftime( szTimeString, 128, _T("%Y%m%d%H%M%S"), today );
#endif

	str+=szTimeString;

	//m_strPlotName = str;
	tstrset(m_strPlotName, str);
}

int		CPlot::ChooseLineWidth(int linewidth, bool bLighted, bool bSelected, bool bExpand)
{
	if(linewidth <= 0)linewidth =1;

	if(!bExpand)return linewidth;

	if(bSelected)
		return linewidth + 2;
	else if(bLighted)
		return linewidth + 1;
	else
		return linewidth;
}

int	ColorSet(int ori)
{
	if(ori<128)return int(ori*1.5);
	else return int((ori+255)/2.5);
}

COLORREF	CPlot::ChooseLineColor(COLORREF linecolor, bool bLighted, bool bSelected)
{
	if(bSelected)
	{
		return RGB(ColorSet(GetRValue(linecolor)),ColorSet(GetGValue(linecolor)),ColorSet(GetBValue(linecolor)));
	}
	else if(bLighted)
	{
		return RGB(ColorSet(GetRValue(linecolor))*3/4,ColorSet(GetGValue(linecolor))*3/4,ColorSet(GetBValue(linecolor))*3/4);
	}
	else
	{
		return linecolor;
	}
}

