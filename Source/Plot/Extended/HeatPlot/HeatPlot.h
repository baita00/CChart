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

#include "../../Basic/CChartNameSpace.h"
#include "../../Basic/MyArchive.h"
#include "../ContourLinePlot/MapColor.h"
#include "../ContourLinePlot/MapRange.h"
#include "../ContourLinePlot/ContourPlanes.h"

Declare_Namespace_CChart

class CHeatPlot :	public CMapColor<CHeatPlot>,
					public CMapRange,
					public CPlanes
{
public:
	CHeatPlot();
	virtual ~CHeatPlot();

	void	SetDefaults();

	DECLARE_SETTING_FUNCS(CHeatPlot);
	DECLARE_MYSERIAL(CHeatPlot);

protected:
	double	*m_pHeatData;
	DECLARE_FIELD_GENE(int, HeatWidth, n);
	DECLARE_FIELD_GENE(int, HeatHeight, n);

	DECLARE_FIELD_BOOL_V(bool, LeftAxisAsLegend, b);
	DECLARE_FIELD_BOOL_V(bool, RightAxisAsLegend, b);
	DECLARE_FIELD_BOOL_V(bool, BottomAxisAsLegend, b);
	DECLARE_FIELD_BOOL_V(bool, TopAxisAsLegend, b);

public:
	void	AllocBuf(int width, int height);
	void	AllocBuf();
	void	FreeBuf();

	void	GetRowData(int iRow, double *pData);
	void	SetRowData(int iRow, double *pData);
	void	GetColData(int iCol, double *pData);
	void	SetColData(int iCol, double *pData);
public:
	inline	void	SetHeatDimension(int width, int height){AllocBuf(width, height);}

	inline	bool	CheckRowIndex(int iRow){return iRow>=0 && iRow<this->m_nHeatHeight && this->m_nHeatHeight>0;}
	inline	bool	CheckColIndex(int iCol){return iCol>=0 && iCol<this->m_nHeatWidth && this->m_nHeatWidth>0;}
	inline	bool	CheckHeatIndex(int iRow, int iCol){return CheckRowIndex(iRow) && CheckColIndex(iCol);}

	inline	double	*GetHeatData(){return this->m_pHeatData;}
	inline	double	GetHeatData(int iRow, int iCol){if(CheckHeatIndex(iRow, iCol))return this->m_pHeatData[(size_t)iRow*this->m_nHeatWidth+iCol]; else return -1e100;} //[FIX H18] 64-bit index
	inline	void	SetHeatData(double val, int iRow, int iCol){if(CheckHeatIndex(iRow, iCol)){this->m_pHeatData[(size_t)iRow*this->m_nHeatWidth+iCol]=val; if(this->m_bAutoMapRange)this->SetMapRangeSet(false);} } //[FIX H16][FIX H18]

protected:
	void	CalcMapRange();
};

Declare_Namespace_End