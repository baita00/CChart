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

#include <vector>
#include <windows.h>

#include <algorithm>

#include "../CChartNameSpace.h"
#include "../MyArchive.h"
#include "../MyDeclares.h"
#include "../PlotUtility.h"

Declare_Namespace_CChart

bool segcolor_less(const SegmentColor &s1, const SegmentColor &s2);
bool segcolor_great(const SegmentColor &s1, const SegmentColor &s2);

class CPlotDataComplexColor
{
public:
	CPlotDataComplexColor();
	virtual	~CPlotDataComplexColor();
protected:
	void	SetDefaults();

	DECLARE_SETTING_FUNCS(CPlotDataComplexColor);
	DECLARE_MYSERIAL(CPlotDataComplexColor);

protected:
	DECLARE_FIELD_GENE(COLORREF, DataColor2, cr);
	DECLARE_FIELD_BOOL_V(bool, BiColorMode, b);
	DECLARE_FIELD_BOOL_V(bool, MultiColorMode, b);
	DECLARE_FIELD_GENE(int, MultiColorInputType, n);
	DECLARE_FIELD_BOOL_V(bool, ColorPtByPt, b);
	std::vector<SegmentColor>	m_vSegColors;
	std::vector<COLORREF>	m_vPointColors;

public:
	inline	std::vector<SegmentColor>	&GetSegColors(){return this->m_vSegColors;}
	inline	void						SetSegColors(const std::vector<SegmentColor> vsc){this->m_vSegColors.clear(); this->m_vSegColors=vsc;}
	inline	std::vector<COLORREF>		&GetPointColors(){return this->m_vPointColors;}
	inline	void						SetPointColors(const std::vector<COLORREF> vpc){this->m_vPointColors.clear(); this->m_vPointColors=vpc;}
	inline	void						SetPointColors(COLORREF *pColor, int nLen){if(!pColor || nLen<=0)return; this->m_vPointColors.resize(nLen); copy(pColor, pColor+nLen, this->m_vPointColors.begin());}

	inline void			AddSegColor(double ratio, COLORREF color)
	{
		int i = FindFirstSegVal(ratio);
		if(i<0)
		{
			SegmentColor sc;
			sc.val = ratio;
			sc.color = color;
			this->m_vSegColors.push_back(sc);
		}
		else
		{
			this->m_vSegColors[i].color = color;
		}
	}
	inline void			SortSegColors(int dataID)
	{
		std::sort(this->m_vSegColors.begin(), this->m_vSegColors.end(), segcolor_less);
	}
	inline void			AddPointColor(COLORREF color)
	{
		this->m_vPointColors.push_back(color);
	}
	inline void			SetPointColor(int nPointIndex, COLORREF color)
	{
		if(nPointIndex < 0 || nPointIndex > (int)this->m_vPointColors.size()-1)return;
		this->m_vPointColors[nPointIndex] = color;
	}

protected:
	inline	int			FindFirstSegVal(double val)
	{
		for(int i=0; i<(int)this->m_vSegColors.size(); ++i)
		{
			if(FloatEqual(this->m_vSegColors[i].val, val))
			{
				return i;
			}
		}
		return -1;
	}
};

Declare_Namespace_End
