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

#include <windows.h>
#include "../MyString.h"

#include "../CChartNameSpace.h"
#include "../MyArchive.h"

Declare_Namespace_CChart

class CPageNote
{
public:
	CPageNote();
	virtual ~CPageNote();
protected:
	void	SetDefaults();

	DECLARE_SETTING_FUNCS(CPageNote);
	DECLARE_MYSERIAL(CPageNote);

protected:

	DECLARE_FIELD_BOOL_V(bool, HeadernoteShow, b);
	DECLARE_FIELD_BOOL_V(bool, FootnoteShow, b);
	DECLARE_FIELD_GENE_CONSTREFER(tstring, Headernote, str);
	DECLARE_FIELD_GENE_CONSTREFER(tstring, Footnote, str);
	DECLARE_FIELD_GENE_REFER(LOGFONT, HeadernoteFont, lf);
	DECLARE_FIELD_GENE_REFER(LOGFONT, FootnoteFont, lf);
	DECLARE_FIELD_GENE(COLORREF, HeadernoteColor, cr);
	DECLARE_FIELD_GENE(COLORREF, FootnoteColor, cr);
	DECLARE_FIELD_GENE(int, HeadernoteFormat, n);
	DECLARE_FIELD_GENE(int, FootnoteFormat, n);
};

Declare_Namespace_End
