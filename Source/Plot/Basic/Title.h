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
#include "MyString.h"
#include "PlotUtility.h"
#include "MyArchive.h"

Declare_Namespace_CChart

class CTitle
{
public:
	CTitle();
	virtual ~CTitle();

protected:
	void		SetDefaults();
	void		DeleteUsedHandles();

	DECLARE_SETTING_FUNCS(CTitle);
	DECLARE_MYSERIAL(CTitle);

protected:
	DECLARE_FIELD_BOOL_V(bool, TitleShow, b);
	DECLARE_FIELD_GENE_CONSTREFER(tstring, Title, str);
	DECLARE_FIELD_GENE(COLORREF, TitleColor, cr);

	//LOGFONT		m_lfTitleFont;
	DECLARE_FIELD_GENE_REFER(LOGFONT, TitleFont, lf);

	DECLARE_FIELD_GENE(int, TitlePosition, n);
	DECLARE_FIELD_GENE(int, TitleOrientation, n);

	DECLARE_FIELD_BOOL_V(bool, TitleRectShow, b);
	DECLARE_FIELD_GENE(int, TitleRectLineSize, n);
	DECLARE_FIELD_GENE(int, TitleRectLineStyle, n);

	DECLARE_FIELD_GENE(int, TitleBrushType, n);
	DECLARE_FIELD_GENE(COLORREF, TitleBgColor, cr);
	DECLARE_FIELD_GENE(int, TitleHatchStyle, n);
	DECLARE_FIELD_GENE(COLORREF, TitleHatchColor, cr);
	DECLARE_FIELD_PATTERN(TitlePattern);
	
	DECLARE_FIELD_BOOL_V(bool, TitleBorderShow, b);
	DECLARE_FIELD_GENE(COLORREF, TitleBorderColor, cr);
	DECLARE_FIELD_GENE(int, TitleBorderSize, n);
	DECLARE_FIELD_GENE(int, TitleBorderStyle, n);
	
	DECLARE_FIELD_GENE(int, TitleAlignment, n);
	DECLARE_FIELD_GENE(int, TitleGap, n);

	DECLARE_FIELD_BOOL_V(bool, LightTitle, b);
	DECLARE_FIELD_BOOL_V(bool, SelectTitle, b);
	DECLARE_FIELD_BOOL_V(bool, ReactTitle, b);
	DECLARE_FIELD_GENE(int, TitleSLShow, n);

	DECLARE_FIELD_BOOL_V(bool, ForceUpdateTitle, b);

public:
	inline		bool		IsTitleRealyShow( void ) { return this->m_bTitleShow && this->m_strTitle != _TEXT(""); }

	inline		int			GetTitleHeight(){ return this->m_lfTitleFont.lfHeight; }
	inline		void		SetTitleHeight(int height){ this->m_lfTitleFont.lfHeight = height; }
	inline		tstring		GetTitleFaceName(){ return this->m_lfTitleFont.lfFaceName; }
	inline		void		SetTitleFaceName(tstring facename)
	{
#if defined(_MSC_VER) && (_MSC_VER>=1300)
		_tcscpy_s(this->m_lfTitleFont.lfFaceName, 32, facename.c_str());
#else
		_tcscpy(this->m_lfTitleFont.lfFaceName, facename.c_str());
#endif
	}
};

Declare_Namespace_End
