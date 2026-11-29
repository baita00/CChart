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
using namespace std;

#include "../CChartNameSpace.h"
#include "../MyArchive.h"

Declare_Namespace_CChart

class CPlotDataSegHide
{
public:
	CPlotDataSegHide();
	virtual ~CPlotDataSegHide();

	void	SetDefaults();

	DECLARE_SETTING_FUNCS(CPlotDataSegHide);
	DECLARE_MYSERIAL(CPlotDataSegHide);

protected:
	vector<int>		m_vSegHide;
	DECLARE_FIELD_BOOL_V(bool, SegHideMode, b);

public:
	inline	vector<int>				&GetSegHide(){return this->m_vSegHide;}
	inline	void					AddSegHide(int seg){this->m_vSegHide.push_back(seg);}
	inline	void					ClearSegHide(){this->m_vSegHide.clear();}
	inline	void					ClearFirstSegHide(){if(!this->m_vSegHide.empty())this->m_vSegHide.erase(this->m_vSegHide.begin());} /* [FIX PD-B-17] */
	inline	void					ClearLastSegHide(){if(!this->m_vSegHide.empty())this->m_vSegHide.pop_back();} /* [FIX PD-B-17] */

	//inline bool			IsSegHideMode(){return m_bSegHideMode;}
	//inline void			SetSegHideMode(bool seghide){m_bSegHideMode = seghide;}
};

Declare_Namespace_End