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

#include "../CChartNameSpace.h"
#include "../MyArchive.h"
#include "../MyString.h"

Declare_Namespace_CChart

// how to show dataset infomation
enum
{
	kShowPlotDataInfoNot = 0,
	kShowPlotDataInfoEveryN = 1,
	kShowPlotDataInfoTotalN = 2,
		
	kShowPlotDataInfoModeCount
};

class CPlotDataInfo
{
public:
	CPlotDataInfo();
	virtual ~CPlotDataInfo();

	void	SetDefaults();

	DECLARE_SETTING_FUNCS(CPlotDataInfo);
	DECLARE_MYSERIAL(CPlotDataInfo);

protected:
	DECLARE_FIELD_GENE_CONSTREFER(tstring, Info, str);//Draw at the first point
	DECLARE_FIELD_BOOL_V(bool, InfoShow, b);
	int m_nInfoFontsize;
	DECLARE_FIELD_GENE(SIZE, InfoOffset, size);
	DECLARE_FIELD_BOOL_V(bool, TitleShow, b);
	int m_nTitleFontsize;
	DECLARE_FIELD_GENE(SIZE, TitleOffset, size);
	DECLARE_FIELD_GENE(int, InfoAlignment, n);
	DECLARE_FIELD_GENE(int, TitleAlignment, n);

public:
	inline int			GetInfoFontsize(){return this->m_nInfoFontsize;}
	inline void			SetInfoFontsize(int fontsize){if(fontsize>4)this->m_nInfoFontsize=fontsize;else this->m_nInfoFontsize=4;}
	
	inline int			GetTitleFontsize(){return this->m_nTitleFontsize;}
	inline void			SetTitleFontsize(int fontsize){if(fontsize>4)this->m_nTitleFontsize=fontsize;else this->m_nTitleFontsize=4;}
};


Declare_Namespace_End
