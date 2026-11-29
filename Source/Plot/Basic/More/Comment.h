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
#include "../PlotUtility.h"
#include "../CChartNameSpace.h"
#include "../MyArchive.h"

Declare_Namespace_CChart

enum
{
	kCommentDataRegion,
	
	kCommentLeftIn,
	kCommentRightIn,
	kCommentTopIn,
	kCommentBottomIn,
	kCommentTopLeftIn,
	kCommentLeftTopIn,
	kCommentBottomLeftIn,
	kCommentLeftBottomIn,
	kCommentTopRightIn,
	kCommentRightTopIn,
	kCommentBottomRightIn,
	kCommentRightBottomIn,
	
	kCommentLeftHighIn,
	kCommentLeftHigherIn,
	kCommentLeftLowIn,
	kCommentLeftLowerIn,
	kCommentRightHighIn,
	kCommentRightHigherIn,
	kCommentRightLowIn,
	kCommentRightLowerIn,
	
	kCommentCenter,
	kCommentCenterHigh,
	kCommentCenterHigher,
	kCommentCenterLow,
	kCommentCenterLower,

	kCommentPositionDraggable,

	kCommentClientRect = kCommentPositionDraggable,
	kCommentLeftOut,
	kCommentRightOut,
	kCommentTopOut,
	kCommentBottomOut,
	kCommentTopLeftOut,
	kCommentLeftTopOut,
	kCommentBottomLeftOut,
	kCommentLeftBottomOut,
	kCommentTopRightOut,
	kCommentRightTopOut,
	kCommentBottomRightOut,
	kCommentRightBottomOut,
	
	kCommentPositionCount
};

enum
{
	kCommentSetLeftTop,
	kCommentSetLeftBottom,
	kCommentSetRightTop,
	kCommentSetRightBottom,

	kCommentLeftCenter,
	kCommentBottomCenter,
	kCommentRightCenter,
	kCommentTopCenter,

	kCommentCenterCE,

	kCommentSetCount
};

class	CComment
{
public:
	CComment();
	virtual ~CComment();

protected:
	void		SetDefaults();
	void		DeleteUsedHandles();

	DECLARE_SETTING_FUNCS(CComment);
	DECLARE_MYSERIAL(CComment);

protected:
	DECLARE_FIELD_BOOL_V(bool, CommentShow, b);
	DECLARE_FIELD_GENE_CONSTREFER(tstring,	StrComment, str);
	DECLARE_FIELD_GENE(COLORREF, CommentColor, cr);
	DECLARE_FIELD_BOOL_V(bool, Transparent, b);
	DECLARE_FIELD_GENE(COLORREF, CommentBkColor, cr);
	DECLARE_FIELD_GENE(COLORREF, TransColorLow, cr);
	DECLARE_FIELD_GENE(COLORREF, TransColorHigh, cr);
	
	DECLARE_FIELD_BOOL_V(bool, BorderShow, b);
	DECLARE_FIELD_GENE(int, BorderSize, n);
	DECLARE_FIELD_GENE(int, BorderStyle, n);
	DECLARE_FIELD_GENE(COLORREF, BorderColor, cr);
	
	DECLARE_FIELD_GENE(int, CommentFormat, n);

protected:
	DECLARE_FIELD_PATTERN_REFER(CommentBitmap);
	DECLARE_FIELD_GENE(int, CommentRop, n);

protected:
	DECLARE_FIELD_BOOL_V(bool, PosByData, b);
	DECLARE_FIELD_BOOL_V(bool, PosRelative, b);
	DECLARE_FIELD_GENE(double, DataX, f);
	DECLARE_FIELD_GENE(double, DataY, f);
	DECLARE_FIELD_GENE_REFER(long, PosX, n);
	DECLARE_FIELD_GENE_REFER(long, PosY, n);
	
	DECLARE_FIELD_GENE(int, Position, n);
	DECLARE_FIELD_BOOL_V(bool, ExcludeTitle, b);
	DECLARE_FIELD_GENE_REFER(SIZE, Offset, size);

protected:
	DECLARE_FIELD_BOOL_V(bool, DragMode, b);
	DECLARE_FIELD_BOOL_V(bool, DragEnable, b);

protected:
	DECLARE_FIELD_GENE_CONSTREFER(tstring, CommentFlag, str);
	
	DECLARE_FIELD_BOOL_V(bool, TextComment, b);
	DECLARE_FIELD_GENE(int, CommentID, n);
	DECLARE_FIELD_GENE_REFER(LOGFONT, CommentFont, lf);

	DECLARE_FIELD_BOOL_V(bool, ColorText, b);

public:
	inline	void		SetDataXY(double x, double y){this->m_fDataX = x; this->m_fDataY = y;}
	inline	void		SetPosXY(long x, long y){this->m_nPosX = x; this->m_nPosY = y;}

	inline	void		SetOffsetX(int offset){this->m_sizeOffset.cx = offset;}
	inline	void		SetOffsetY(int offset){this->m_sizeOffset.cy = offset;}
	inline	void		SetOffset(int offsetx, int offsety){SetOffsetX(offsetx); SetOffsetY(offsety);}

	inline	bool		IsSubtitle(){return this->m_strCommentFlag == _TEXT("subtitle");}
	inline	void		SetSubtitle(bool bSt){this->m_strCommentFlag = bSt?_TEXT("subtitle"):_TEXT("");}

	inline	bool		IsConfined(){return (this->m_nPosition == kCommentDataRegion || this->m_nPosition >=kCommentLeftIn); }
};

Declare_Namespace_End