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

#include "MyGdiPlus.h"
#include "XYPlotImpl.h" 
#include "MyMemDC.h"
#include "Handlers/Dialogs//ColorControl.h"

#include <iomanip>

using namespace NsCChart;

CXYPlotImpl::CXYPlotImpl()
{
#ifdef _DEBUG
	_TRACE(_T("The CXYPlotImpl object is initilized.\n"));
#endif
}

CXYPlotImpl::~CXYPlotImpl()
{
#ifdef _DEBUG
	_TRACE(_T("The CXYPlotImpl object is finalized.\n"));
#endif
}

void	CXYPlotImpl::CopySettings(const CXYPlotImpl *src)
{
	CXYPlotBasicImpl::CopySettings(src);
	CLegendImpl<CXYPlotImpl>::CopySettings(src);
}

void	CXYPlotImpl::CopyAll(const CXYPlotImpl *src)
{
	CXYPlotBasicImpl::CopyAll(src);
	CLegendImpl<CXYPlotImpl>::CopyAll(src);
}

void	CXYPlotImpl::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForXYPlotImpl);

	CXYPlotBasicImpl::Serialize(ar);
	CLegendImpl<CXYPlotImpl>::Serialize(ar);
}

RECT	CXYPlotImpl::AddtionalPlotRectAdjust(HDC hDC, const RECT &plotRect)
{
	if(GetPlotDataCount()<=0)return plotRect;
	
	return CLegendImpl<CXYPlotImpl>::AdjustByLegend(hDC, plotRect);
}

int		CXYPlotImpl::GetDataIDByPoint( HDC hDC, POINT point )
{
	if( RegionIdentify(hDC,point) != kXYRegionData )return -1;
	
	
	if(m_bLegendShow)
	{
		int n= LegendRegionIdentify(hDC,point);
		if(n>=0 && n<GetPlotDataCount())
		{
			return GetDataID(n);
		}
	}
	
	return GetNearestPlotData(hDC,point);
}

void	CXYPlotImpl::FinalDraw( HDC hDC, const RECT &destRect )
{
	if(!hDC)
	{
		CGlobal::SetLastError(_TEXT("Drawing HDC is null."));
		return;
	}

	if(IsDefDraw())
	{
		DrawDefScreen(hDC, destRect);
		CGlobal::SetLastError(_TEXT("There is nothing for drawing."));
		return;
	}
	CGlobal::MyLock();
	ParentDraw(CXYPlotBasicImpl, hDC, hdc);	
	if(GetPlotDataCount()>0)DrawLegend(hdc);
	CGlobal::MyUnlock();
}


int		CXYPlotImpl::RegionIdentifyEx(HDC hDC, POINT point, bool &legendRegion, int &centerAxisRegion)
{
	int region = CXYPlotBasicImpl::RegionIdentifyEx(hDC, point, legendRegion, centerAxisRegion);

	int which = LegendRegionIdentify(hDC,point);
	if(which>=0)
	{
		legendRegion = true;
	}
	else
	{
		legendRegion = false;
	}

	return region;
}

void	CXYPlotImpl::UniteToColor( COLORREF color )
{
	CXYPlotBasicImpl::UniteToColor(color);
	SetLegendBorderColor(color);
}


void	CXYPlotImpl::SetApperanceMode(const int &mode)
{
	CPlotImpl::SetApperanceMode(mode);
	
	switch(mode)
	{
	case kExtraSmall:
		SetLegendFontHeight(8);
		GetLegendFont().lfWeight = FW_THIN;
		break;
	case kSmall:
		SetLegendFontHeight(10);
		GetLegendFont().lfWeight = FW_LIGHT;
		break;
	case kNormal:
		SetLegendFontHeight(12);
		GetLegendFont().lfWeight = FW_NORMAL;
		break;
	case kLarge:
		SetLegendFontHeight(16);
		GetLegendFont().lfWeight = FW_BOLD;
		break;
	case kExtraLarge:
		SetLegendFontHeight(24);
		GetLegendFont().lfWeight = FW_ULTRABOLD;
		break;
	default:
		break;
	}
}


CXYPlotImplI::CXYPlotImplI()
{
#ifdef _DEBUG
	_TRACE(_T("The CXYPlotImplI object is initilized.\n"));
#endif
}

CXYPlotImplI::~CXYPlotImplI()
{
#ifdef _DEBUG
	_TRACE(_T("The CXYPlotImplI object is finalized.\n"));
#endif
}

void		CXYPlotImplI::CopySettings(const CXYPlotImplI *src)
{
	CXYPlotImpl::CopySettings(src);
	CTooltipImpl<CXYPlotImplI>::CopySettings(src);
	CXYHandler<CXYPlotImplI>::CopySettings(src);
	//CXYReactStatus<CXYPlotImplI>::CopySettings(src);		
	CRangeManageImpl<CXYPlotImplI>::CopySettings(src);
	COscilloScopeImpl<CXYPlotImplI>::CopySettings(src);
}

void		CXYPlotImplI::CopyAll(const CXYPlotImplI *src)
{
	CXYPlotImpl::CopyAll(src);
	CTooltipImpl<CXYPlotImplI>::CopyAll(src);
	CXYHandler<CXYPlotImplI>::CopyAll(src);
	//CXYReactStatus<CXYPlotImplI>::CopyAll(src);		
	CRangeManageImpl<CXYPlotImplI>::CopyAll(src);
	COscilloScopeImpl<CXYPlotImplI>::CopyAll(src);
}

void		CXYPlotImplI::Serialize(CMyArchive &ar)
{
	CXYPlotImpl::Serialize(ar);
	CTooltipImpl<CXYPlotImplI>::Serialize(ar);
	/* [FIX HD4] Interaction settings were silently lost on every store
	   /load round trip.  HD6 now guarantees no transient state leaks. */
	CXYHandler<CXYPlotImplI>::Serialize(ar);
	//CXYReactStatus<CXYPlotImplI>::Serialize(ar);		
	CRangeManageImpl<CXYPlotImplI>::Serialize(ar);
	COscilloScopeImpl<CXYPlotImplI>::Serialize(ar);
}

tstring		CXYPlotImplI::GetDescriptionByMousePos(HDC hDC, POINT point)
{
	int i;
	double data[2];
	double xRange[2], yRange[2];
	
	RECT plotRect = GetLastPlotRect();

	tostringstream ostr;
	tstring str = _TEXT("");
	switch(m_nPointDesType)
	{
	case kDesCoords:
		ostr.str(_TEXT(""));
		if(!PtInRect(&plotRect, point))
		{
			goto Elements;
		}
		else
		{
			switch(CGlobal::m_nLangurage)
			{
			case kLangEnglish:
				ostr<<_TEXT("Mouse point coords: (")<<point.x<<_TEXT(", ")<<point.y<<_TEXT(")");
				break;
			case kLangChinese:
				ostr<<_TEXT("鼠标点坐标: (")<<point.x<<_TEXT(", ")<<point.y<<_TEXT(")");
				break;
			}
		}
		str = ostr.str();
		break;
	case kDesXY:
		ostr.str(_TEXT(""));
		if(!PtInRect(&plotRect, point))
		{
			goto Elements;
		}
		else
		{
			LPToData(&point, data);
			switch(CGlobal::m_nLangurage)
			{
			case kLangEnglish:
				ostr<<_TEXT("Mouse point data: (")<<data[0]<<_TEXT(", ")<<data[1]<<_TEXT(")");
				break;
			case kLangChinese:
				ostr<<_TEXT("鼠标点数据: (")<<data[0]<<_TEXT(", ")<<data[1]<<_TEXT(")");
				break;
			}
		}
		str = ostr.str();
		break;
	case kDesXAndYAll:
		if(GetPlotDataCount()<=0)
		{
			switch(CGlobal::m_nLangurage)
			{
			case kLangEnglish:
				return _TEXT("No data");
			case kLangChinese:
				return _TEXT("无数据");
			}
		}
		if(!PtInRect(&plotRect, point))
		{
			goto Elements;
		}
		LPToData(&point, data);
		GetXDataRange(xRange);
		if(data[0]-GetMinOffsetX()<xRange[0] || data[0]-GetMaxOffsetX()>xRange[1])
		{
			switch(CGlobal::m_nLangurage)
			{
			case kLangEnglish:
				return _TEXT("Exceed data range");
			case kLangChinese:
				return _TEXT("超过数据范围");
			}
		}
		switch(CGlobal::m_nLangurage)
		{
		case kLangEnglish:
			ostr.str(_TEXT(""));
			ostr<<_TEXT("At mouse row");
			ostr<<_TEXT("\r\nX Coord:");
			str = ostr.str();
			break;
		case kLangChinese:
			ostr.str(_TEXT(""));
			ostr<<_TEXT("鼠标所在列");
			ostr<<_TEXT(" \nX坐标:");
			str = ostr.str();
			break;
		}
		for(i=0; i<GetPlotDataCount(); ++i)
		{
			if(GetAbsData(i).size()==0)continue;
			ostr.str(_TEXT(""));
			ostr<<fixed<<setprecision(2)<<data[0]-m_vpPlotData[i]->m_fOffsetX;
			str += ostr.str();
			if(i!=GetPlotDataCount()-1)
			{
				ostr.str(_TEXT(""));
				ostr<<_TEXT(",");
				str += ostr.str();
			}
		}
		switch(CGlobal::m_nLangurage)
		{
		case kLangEnglish:
			ostr.str(_TEXT(""));
			ostr<<_TEXT(" \nY Coord:");
			str += ostr.str();
			break;
		case kLangChinese:
			ostr.str(_TEXT(""));
			ostr<<_TEXT(" \nY坐标:");
			str += ostr.str();
			break;
		}
		for(i=0; i<GetPlotDataCount(); ++i)
		{
			if(GetAbsData(i).size()==0)continue;
			ostr.str(_TEXT(""));
			ostr<<fixed<<setprecision(2)<<GetValueFromX(data[0], i)-m_vpPlotData[i]->m_fOffsetY;
			str += ostr.str();
			if(i!=GetPlotDataCount()-1)
			{
				ostr.str(_TEXT(""));
				ostr<<_TEXT(",");
				str += ostr.str();
			}
		}
		break;
	case kDesXYNearest:
		for(i=0; i<GetPlotDataCount(); ++i)
		{
			bool handled = false;
			if(GetAbsData(i).size()==0)continue;
			for(int j=0; j<(int)GetAbsData(i).size(); ++j)
			{
				POINT scnPt;
				DataToLP((double *)(GetAbsData(i)[j].val), &scnPt);

				if(abs(point.x - scnPt.x)<=m_nPointDesAccuracy && abs(point.y - scnPt.y)<=m_nPointDesAccuracy)
				{
					ostr.str(_TEXT(""));
					switch(CGlobal::m_nLangurage)
					{
					case kLangEnglish:
						//ostr<<fixed<<setprecision(6)<<_TEXT("Curve No:")<<i+1<<_TEXT("\nData point: ")<<GetAbsData(i)[j].def.x<<__TEXT(",")<<GetAbsData(i)[j].def.y;
						ostr<<_TEXT("Curve No: ")<<i<<_TEXT(". \nData Title: ")<<GetDataTitle(GetIndex(i))<<_TEXT(". \nPoint No: ")<<j<<_TEXT(". \nData point: ");
						break;
					case kLangChinese:
						//ostr<<fixed<<setprecision(6)<<_TEXT("曲线序号:")<<i+1<<_TEXT("\n数据点: ")<<GetAbsData(i)[j].def.x<<_TEXT(",")<<GetAbsData(i)[j].def.y;
						ostr<<_TEXT("曲线序号: ")<<i<<_TEXT(". \n曲线名称: ")<<GetDataTitle(GetIndex(i))<<_TEXT(". \n数据点序号: ")<<j<<_TEXT(". \n数据点: ");
						break;
					}
					ostr<<_T("(");
					if(!IsXTime())
					{
						ostr<<GetAbsData(i)[j].def.x<<_T(", ");
					}
					else
					{
						tstring info;
						MyTime2Str(GetAbsData(i)[j].def.x, info, m_strTooltipTimeFmt);
						ostr<<_T("\n")<<info.c_str()<<_T(", ");
					}
					if(!IsYTime())
					{
						ostr<<GetAbsData(i)[j].def.y;
					}
					else
					{
						tstring info;
						MyTime2Str(GetAbsData(i)[j].def.y, info, m_strTooltipTimeFmt);
						ostr<<_T("\n")<<info.c_str();
					}
					ostr<<_T(")");
					str += ostr.str();
					if(GetAbsPlotData(i)->GetPointComment(j).length()>0)
					{
						str += __TEXT("\n");
						str += GetAbsPlotData(i)->GetPointComment(j);
					}
					handled = true;
					break;
				}
			}
			if(handled)break;
		}
		break;
	case kDesElements:
Elements:
		int centerAxis;
		bool bLegend;
		int region;
		region = RegionIdentifyEx(hDC, point, bLegend, centerAxis);
		if(bLegend)
		{
			switch(CGlobal::m_nLangurage)
			{
			case kLangEnglish:
				str = _TEXT("Legend region");
				break;
			case kLangChinese:
				str = _TEXT("图例区域");
				break;
			}
		}
		else if(centerAxis>=0)
		{
			str = GetAxisByLocation(centerAxis)->GetDescription();
		}
		else
		{
			switch(region)
			{
			case kXYRegionTitle:
				switch(CGlobal::m_nLangurage)
				{
				case kLangEnglish:
					str = _TEXT("Title region");
					break;
				case kLangChinese:
					str = _TEXT("标题区域");
					break;
				}
				break;
			case kXYRegionLeft:
			case kXYRegionRight:
			case kXYRegionBottom:
			case kXYRegionTop:
				CAxis *axis;
				axis = GetAxisByRegion(region);
				if(axis)
				{
					str = axis->GetDescription();
				}
				break;
			case kXYRegionData:
				int dataID;
				dataID = GetDataIDByPoint(hDC, point);
				if(dataID>=0)
				{
					ostr.str(_TEXT(""));
					switch(CGlobal::m_nLangurage)
					{
					case kLangEnglish:
						ostr<<_TEXT("Curve ")<<GetIndex(dataID)+1<<_TEXT(": ")<<GetDataTitle(dataID);
						break;
					case kLangChinese:
						ostr<<_TEXT("第")<<GetIndex(dataID)+1<<_TEXT("条曲线: ")<<GetDataTitle(dataID);
						break;
					}					
					str = ostr.str();
					if(fabs(GetPlotData(dataID)->m_fOffsetX)>fMinVal || fabs(GetPlotData(dataID)->m_fOffsetY)>fMinVal)
					{
						ostr.str(_TEXT(""));
						switch(CGlobal::m_nLangurage)
						{
						case kLangEnglish:
							ostr<<_TEXT("\r\nOffset: (")<<GetPlotData(dataID)->m_fOffsetX<<_TEXT(", ")<<GetPlotData(dataID)->m_fOffsetY<<_TEXT(")");
							break;
						case kLangChinese:
							ostr<<_TEXT("\r\n偏移: (")<<GetPlotData(dataID)->m_fOffsetX<<_TEXT(", ")<<GetPlotData(dataID)->m_fOffsetY<<_TEXT(")");
							break;
						}
						str += ostr.str();
					}
					break;
				}
				else
				{
					switch(CGlobal::m_nLangurage)
					{
					case kLangEnglish:
						str = _TEXT("Data region");
						break;
					case kLangChinese:
						str = _TEXT("数据区域");
						break;
					}
				}
				break;
			case kXYRegionOut:
				switch(CGlobal::m_nLangurage)
				{
				case kLangEnglish:
					str = _TEXT("Outer region");
					break;
				case kLangChinese:
					str = _TEXT("外部区域");
					break;
				}
				break;
			}
		}
		break;
	case kDesCustom:
		if(m_fcnUserTooltip)
		{
			GetRange(xRange, yRange);
			int dataIndex=-1, pointIndex=-1;
			dataIndex = GetIndexOfSelected();
			if(dataIndex<0)
			{
				dataIndex = GetIndexOfLighted();
			}
			if(dataIndex>=0)
			{
				pointIndex = GetAbsPlotData(dataIndex)->GetIdxPtSelected();
				if(pointIndex<0)
				{
					pointIndex = GetAbsPlotData(dataIndex)->GetIdxPtLighted();
				}
			}
			LPToData(&point, data);
			str = (*m_fcnUserTooltip)(this, GetLastClientRect(), plotRect, point, data, xRange, yRange, dataIndex, pointIndex, m_pParaUserTooltip);
		}
		else
		{
			str = _TEXT("");
		}
		break;
	}
	if(IsOscilloScopeMode())
	{
		if(m_bEnableXZone)
		{
			ostr.str(_TEXT(""));
			switch(CGlobal::m_nLangurage)
			{
			case kLangEnglish:
				ostr<<__TEXT("\r\nX zone range:(")<<GetXZoneLower()<<__TEXT(", ")<<GetXZoneUpper()<<_TEXT(")\r\nX zone gap: ")<<GetXZoneGap();
				break;
			case kLangChinese:
				ostr<<__TEXT("\r\nX区间范围:(")<<GetXZoneLower()<<__TEXT(", ")<<GetXZoneUpper()<<_TEXT(")\r\nX区间间距: ")<<GetXZoneGap();
				break;
			}
			str += ostr.str();
		}
		if(m_bEnableYZone)
		{
			ostr.str(_TEXT(""));
			switch(CGlobal::m_nLangurage)
			{
			case kLangEnglish:
				ostr<<__TEXT("\r\nY zone range:(")<<GetYZoneLower()<<__TEXT(", ")<<GetYZoneUpper()<<_TEXT(")\r\nY zone gap: ")<<GetYZoneGap();
				break;
			case kLangChinese:
				ostr<<__TEXT("\r\nY区间范围:(")<<GetYZoneLower()<<__TEXT(", ")<<GetYZoneUpper()<<_TEXT(")\r\nY区间间距: ")<<GetYZoneGap();
				break;
			}
			str += ostr.str();
		}
	}
	return str;
}

void	CXYPlotImplI::FinalDraw( HDC hDC, const RECT &destRect )
{
	if(!hDC)
	{
		CGlobal::SetLastError(_TEXT("Drawing HDC is null."));
		return;
	}

	if(IsDefDraw())
	{
		DrawDefScreen(hDC, destRect);
		CGlobal::SetLastError(_TEXT("There is nothing for drawing."));
		return;
	}

	CGlobal::MyLock();
	RangeManageOptions();
	ParentDraw(CXYPlotImpl, hDC, hdc);
	
	if(CGlobal::m_bEnableToolTip)
	{
		DrawTooltip(hdc, GetLastPlotRect());
	}

	DrawOscilloScope(hdc);
	CGlobal::MyUnlock();
}

