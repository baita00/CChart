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

#include <windows.h>

#include <vector>
using namespace std;

#include "../../Basic/CChartNameSpace.h"
#include "../../Basic/MyArchive.h"
#include "../../Basic/MyDeclares.h"

Declare_Namespace_CChart

bool multiColorLess(const MultiColorPoint &m1, const MultiColorPoint &m2);

template<class PlotT>
class CMapColor
{
public:
	CMapColor()
	{
		SetDefaults();
	}
	virtual	~CMapColor()
	{
	}
	void	SetDefaults();

	DECLARE_SETTING_FUNCS(CMapColor<PlotT>);
	DECLARE_MYSERIAL(CMapColor<PlotT>);

protected:	
	DECLARE_FIELD_GENE(COLORREF, Color1, cr);
	DECLARE_FIELD_GENE(COLORREF, Color2, cr);
	DECLARE_FIELD_GENE(COLORREF, HoleColor, cr);
	DECLARE_FIELD_GENE(COLORREF, LowerColor, cr);
	DECLARE_FIELD_GENE(COLORREF, UpperColor, cr);
	DECLARE_FIELD_GENE_CONSTREFER(vector<MultiColorPoint>, MultiColorPoint, v);

	DECLARE_FIELD_BOOL_V(bool, EnableHole, b);
	DECLARE_FIELD_BOOL_V(bool, HoleFlag, b);
	DECLARE_FIELD_BOOL_V(bool, MultiColor, b);
	DECLARE_FIELD_BOOL_V(bool, ColorLayering, b);;

protected:
	void	NormalizeHeight(double &h);

public:
	vector<MultiColorPoint> m_vMultiColorPointAbs, m_vMultiColorPointRel;

public:	
	inline	int		GetMultiColorCount(){return (int)this->m_vMultiColorPoint.size();}
	inline	void	ResetMultiColorPoint(){this->m_vMultiColorPoint.clear();}
	inline	void	AddMultiColorPointAbs(double val, COLORREF cr){MultiColorPoint mcp = {val, cr}; this->m_vMultiColorPointAbs.push_back(mcp); DeduceMultiColorPoints();}
	inline	void	AddMultiColorPointRel(double val, COLORREF cr){MultiColorPoint mcp = {val, cr}; this->m_vMultiColorPointRel.push_back(mcp); DeduceMultiColorPoints();}

public:
	void		DeduceMultiColorPoints();
	COLORREF	GetMapColor(double height);
};

template<class PlotT>
void	CMapColor<PlotT>::SetDefaults()
{
	this->m_crColor1 = RGB(0, 128, 255);
	this->m_crColor2 = RGB(255, 0, 0);
	this->m_crHoleColor = RGB(0, 0, 0);
	this->m_crLowerColor = RGB(0, 0, 0);
	this->m_crUpperColor = RGB(0, 0, 0);
	this->m_bEnableHole = false;
	this->m_bHoleFlag = false;
	
	this->m_bMultiColor = false;

	this->m_bColorLayering = false;
}

template<class PlotT>
void	CMapColor<PlotT>::CopySettings(const CMapColor<PlotT> *src)
{
	DECLARE_MEMBER_SET(Color1, cr)
	DECLARE_MEMBER_SET(Color2, cr)
	DECLARE_MEMBER_SET(HoleColor, cr)
	DECLARE_MEMBER_SET(LowerColor, cr)
	DECLARE_MEMBER_SET(UpperColor, cr)
	DECLARE_MEMBER_SET(MultiColorPoint, v)
	
	DECLARE_MEMBER_SET(EnableHole, b)
	DECLARE_MEMBER_SET(HoleFlag, b)
	DECLARE_MEMBER_SET(MultiColor, b)
	DECLARE_MEMBER_SET(ColorLayering, b);
}

template<class PlotT>
void	CMapColor<PlotT>::CopyAll(const CMapColor<PlotT> *src)
{
	CopySettings(src);
}

template<class PlotT>
void	CMapColor<PlotT>::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForMapColor);

	DECLARE_SERIAL_MEMBER(Color1, cr)
	DECLARE_SERIAL_MEMBER(Color2, cr)
	DECLARE_SERIAL_MEMBER(HoleColor, cr)
	DECLARE_SERIAL_MEMBER(LowerColor, cr)
	DECLARE_SERIAL_MEMBER(UpperColor, cr)
	DECLARE_SERIAL_MEMBER(MultiColorPoint, v)
	
	DECLARE_SERIAL_MEMBER(EnableHole, b)
	DECLARE_SERIAL_MEMBER(HoleFlag, b)
	DECLARE_SERIAL_MEMBER(MultiColor, b)
	DECLARE_SERIAL_MEMBER(ColorLayering, b);
}

template<class PlotT>
void	CMapColor<PlotT>::NormalizeHeight(double &h)
{
	PlotT *pT = static_cast<PlotT*>(this);

	if(!this->m_bColorLayering)return;
	if(pT->GetNPlanes()<=1)return;

	vector<double> vPlane = pT->GetPlanes();
	sort(vPlane.begin(), vPlane.end());

// 	double range[2];
// 	pT->GetMapRange(range, 1);

	for(size_t i=0; i+1<vPlane.size(); ++i)   // [FIX L4] 改用 i+1<size() 防止 size()==0 时无符号下溢成极大值
	{
		if(h>=vPlane[i] && h<=vPlane[i+1])
		{
			h = (vPlane[i] + vPlane[i+1])/2;
			break;
		}
	}
}

template<class PlotT>
void	CMapColor<PlotT>::DeduceMultiColorPoints()
{
	if(this->m_vMultiColorPointAbs.size()==0 && this->m_vMultiColorPointRel.size()==0)return;
	PlotT *pP = static_cast<PlotT*>(this);

	this->m_vMultiColorPoint.clear();
	if(this->m_vMultiColorPointAbs.size()>0)
	{
		for(size_t i=0; i<this->m_vMultiColorPointAbs.size(); ++i)
		{
			this->m_vMultiColorPoint.push_back(this->m_vMultiColorPointAbs[i]);
		}
	}
	if(this->m_vMultiColorPointRel.size()>0)
	{
		double absval;
		for(size_t i=0; i<this->m_vMultiColorPointRel.size(); ++i)
		{
			if(this->m_vMultiColorPointRel[i].val<=0.0 || this->m_vMultiColorPointRel[i].val>=1.0)continue; //[FIX M2] skip invalid point, keep the rest
			absval = pP->GetMapRange()[0] + (pP->GetMapRange()[1] - pP->GetMapRange()[0])*this->m_vMultiColorPointRel[i].val;
			bool exist = false;
			for(size_t j=0; j<this->m_vMultiColorPoint.size(); ++j)
			{
				if(FloatEqual(absval, this->m_vMultiColorPoint[j].val))
				{
					exist = true;
					break;
				}
			}
			MultiColorPoint mcp = {absval, this->m_vMultiColorPointRel[i].color};
			if(!exist)this->m_vMultiColorPoint.push_back(mcp);
		}
	}
	sort(this->m_vMultiColorPoint.begin(), this->m_vMultiColorPoint.end(), multiColorLess);
}

template<class PlotT>
COLORREF	CMapColor<PlotT>::GetMapColor(double height)
{
	PlotT *pP = static_cast<PlotT*>(this);

	//首先处理一下高度值，如果颜色需要显示边界，高度值会变。
	NormalizeHeight(height);

	COLORREF cr;
	if(FloatEqual(pP->GetMapRange()[0], pP->GetMapRange()[1]))
		cr = this->m_crColor1; //[FIX M3] degenerate range: avoid Ipl_Color division by zero
	else
		cr = Ipl_Color(height, pP->GetMapRange()[0], pP->GetMapRange()[1], this->m_crColor1, this->m_crColor2);


	if(this->m_bMultiColor && this->m_vMultiColorPoint.size()>=1)
	{
		if(height<pP->GetMapRange()[0])
		{
			cr = this->m_crLowerColor;
		}
		else if(height<=this->m_vMultiColorPoint.front().val)
		{
			//[FIX M3] endpoints coincide: avoid division by zero
			if(FloatEqual(pP->GetMapRange()[0], this->m_vMultiColorPoint.front().val))
				cr = this->m_vMultiColorPoint.front().color;
			else
				cr = Ipl_Color(height, pP->GetMapRange()[0], this->m_vMultiColorPoint.front().val, this->m_crColor1, this->m_vMultiColorPoint.front().color);
		}
		else if(height>pP->GetMapRange()[1])
		{
			cr = this->m_crUpperColor;
		}
		else if(height>=this->m_vMultiColorPoint.back().val)
		{
			//[FIX M3] endpoints coincide: avoid division by zero
			if(FloatEqual(this->m_vMultiColorPoint.back().val, pP->GetMapRange()[1]))
				cr = this->m_crColor2;
			else
				cr = Ipl_Color(height, this->m_vMultiColorPoint.back().val, pP->GetMapRange()[1], this->m_vMultiColorPoint.back().color, this->m_crColor2);
		}
		else
		{
			for(int i=0; i<(int)this->m_vMultiColorPoint.size()-1; ++i)
			{
				if(height>=this->m_vMultiColorPoint[i].val && height<this->m_vMultiColorPoint[i+1].val)
				{
					cr = Ipl_Color(height, this->m_vMultiColorPoint[i].val, this->m_vMultiColorPoint[i+1].val, this->m_vMultiColorPoint[i].color, this->m_vMultiColorPoint[i+1].color);
					break;
				}
			}
		}
	}
	
	return cr;
}

Declare_Namespace_End