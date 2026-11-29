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

#define WIN32_LEAN_AND_MEAN

#pragma warning(disable:4786)

#include "MyString.h"
#include <vector>
#include <windows.h>
#include "CChartNameSpace.h"
#include "MyDeclares.h"
#include "MyArchive.h"

Declare_Namespace_CChart

#define DEFAULT_WHITE_BACKGROUND 1

#define Declare_Plot_Func(FunType, FunName)\
	protected:\
		FunType *m_fcn##FunName;\
		void	*m_pPara##FunName;\
	public:\
		void	SetFcn##FunName(FunType func){this->m_fcn##FunName = func;}\
		void	SetFcn##FunName(FunType func, void *pVoid){this->m_fcn##FunName = func;this->m_pPara##FunName = pVoid;}\
		void	SetPara##FunName(void *pVoid){this->m_pPara##FunName = pVoid;}\

class CPlot
{
public:
	CPlot();
	virtual ~CPlot();

	void	SetDefaults();

	DECLARE_SETTING_FUNCS(CPlot);
	DECLARE_MYSERIAL(CPlot);

protected:
	DECLARE_FIELD_GENE(int, MarginLeft, n);
	DECLARE_FIELD_GENE(int, MarginRight, n);
	DECLARE_FIELD_GENE(int, MarginBottom, n);
	DECLARE_FIELD_GENE(int, MarginTop, n);
	DECLARE_FIELD_GENE(int, MinMargin, n);
	DECLARE_FIELD_GENE(int, ReservedMarginLeft, n);
	DECLARE_FIELD_GENE(int, ReservedMarginRight, n);
	DECLARE_FIELD_GENE(int, ReservedMarginBottom, n);
	DECLARE_FIELD_GENE(int, ReservedMarginTop, n);
	DECLARE_FIELD_BOOL_V(bool, LeftFixed, b);
	DECLARE_FIELD_BOOL_V(bool, RightFixed, b);
	DECLARE_FIELD_BOOL_V(bool, BottomFixed, b);
	DECLARE_FIELD_BOOL_V(bool, TopFixed, b);
	DECLARE_FIELD_GENE(int, FixLeft, n);
	DECLARE_FIELD_GENE(int, FixRight, n);
	DECLARE_FIELD_GENE(int, FixBottom, n);
	DECLARE_FIELD_GENE(int, FixTop, n);
	DECLARE_FIELD_BOOL_V(bool, LSLineExpand, b);
	DECLARE_FIELD_GENE(COLORREF, SelectColor, cr);
	DECLARE_FIELD_GENE(COLORREF, LightColor, cr);
	DECLARE_FIELD_GENE(int, SelectLineSize, n);
	DECLARE_FIELD_GENE(int, LightLineSize, n);
	DECLARE_FIELD_GENE(int, SelectLineStyle, n);
	DECLARE_FIELD_GENE(int, LightLineStyle, n);
	DECLARE_FIELD_GENE_CONSTREFER(tstring, PlotName, str);

//	int			m_nApperanceMode;

protected:
	DECLARE_FIELD_BOOL_V(bool, DefFrameShow, b);
	Declare_Plot_Func(FcnDefScreen, DefScreen);
	Declare_Plot_Func(FcnUserDrawing, UserDrawing);
	Declare_Plot_Func(FcnUserUpdate, UserUpdate);
	Declare_Plot_Func(FcnUserTooltip, UserTooltip);
	Declare_Plot_Func(FcnUserAction, UserAction);

protected:	
	vector<stFcnUserUpdate>	m_vFcnUserUpdate;
	
public:
	DECLARE_FIELD_GENE(int, PointDesType, n);
	DECLARE_FIELD_GENE(int, PointDesAccuracy, n);

protected:
	DECLARE_FIELD_BOOL_V(bool, PlotSelected, b);
	DECLARE_FIELD_BOOL_V(bool, PlotLighted, b);
	DECLARE_FIELD_BOOL_V(bool, NewDataComming, b);
	DECLARE_FIELD_BOOL_V(bool, FirstDraw, b);
	DECLARE_FIELD_BOOL_V(bool, NothingElse, b);
	DECLARE_FIELD_BOOL_V(bool, OptimalUpdateDataRegionOnly, b);
	DECLARE_FIELD_BOOL_V(bool, ForceUpdateAllRegionOnce, b);

	DECLARE_FIELD_BOOL_V(bool, EqualXYAxis, b);
	DECLARE_FIELD_BOOL_V(bool, EqualXYScale, b);

	DECLARE_FIELD_BOOL_V(bool, XOpposite, b);
	DECLARE_FIELD_BOOL_V(bool, YOpposite, b);

	DECLARE_FIELD_BOOL_V(bool, SwitchReverse, b);
	DECLARE_FIELD_BOOL_V(bool, KeySel0Start, b);
	DECLARE_FIELD_BOOL_V(bool, DrawBasicAnyway, b);

	DECLARE_FIELD_GENE_CONSTREFER(tstring, DefaultMain, str);
	DECLARE_FIELD_GENE_CONSTREFER(tstring, DefaultSub, str);
	DECLARE_FIELD_BOOL_V(bool, WaterMarking, b);
	DECLARE_FIELD_GENE_CONSTREFER(tstring, WaterMarkString, str);
	DECLARE_FIELD_GENE(size_t, WaterMarkSize, n);
	DECLARE_FIELD_GENE(COLORREF, WaterMarkColor, cr);
	DECLARE_FIELD_GENE(int, WaterMarkAlpha, n);
	DECLARE_FIELD_GENE_CONSTREFER(tstring, WaterMarkFontname, str);
	DECLARE_FIELD_GENE_SETVIRTUAL(int, ApperanceMode, n);

	DECLARE_FIELD_BOOL_V(bool, UserFlag, b);
	DECLARE_FIELD_GENE_POINTOR(void, UserPointer, p);

	//DirectUI模式下，当鼠标移出窗口时，修复ClipCursor的位置
	DECLARE_FIELD_GENE(SIZE, AdditionalCanvasOffset, size);
	DECLARE_FIELD_BOOL_V(bool, DuiRepair, b);

public:
	static	int			m_nColorsInTable;
	static	COLORREF	*m_pColorTable;
	static	void		SetColorTable(int nTableIndex);

protected:
	void	InitPlotName();

public:
	vector<stFcnUserUpdate>	&GetVFcnUserUpdate(){return this->m_vFcnUserUpdate;}

public:
	inline	void			GetMargin(int &left, int &right, int &top, int &bottom){ left = this->m_nMarginLeft; right = this->m_nMarginRight; top = this->m_nMarginTop; bottom = this->m_nMarginBottom; }
	inline	void			SetMargin(int left, int right, int top, int bottom){ this->m_nMarginLeft = left; this->m_nMarginRight = right; this->m_nMarginTop = top; this->m_nMarginBottom = bottom; }

	inline	void			GetReservedMargin(int &left, int &right, int &top, int &bottom){ left = this->m_nReservedMarginLeft; right = this->m_nReservedMarginRight; top = this->m_nReservedMarginTop; bottom = this->m_nReservedMarginBottom; }
	inline	void			SetReservedMargin(int left, int right, int top, int bottom){ this->m_nReservedMarginLeft = left; this->m_nReservedMarginRight = right; this->m_nReservedMarginTop = top; this->m_nReservedMarginBottom = bottom; }

	inline void				SetAdditionalCanvasOffset(long dx, long dy){SIZE sz={dx, dy}; SetAdditionalCanvasOffset(sz);}

public:
	static	int			ChooseLineWidth(int linewidth, bool bLighted, bool bSelected, bool bExpand);
	static	COLORREF	ChooseLineColor(COLORREF linecolor, bool bLighted, bool bSelected);	

public:
	virtual	bool		IsDatalessPlot() = 0;
	virtual TCHAR*		GetTypeName() = 0;
};

Declare_Namespace_End