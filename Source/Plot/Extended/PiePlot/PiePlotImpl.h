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

#ifndef __PIEPLOTIMPL_H_122333444455555__
#define __PIEPLOTIMPL_H_122333444455555__

#include "../../Basic/MyArchive.h"
#include "../../Basic/XYPlotImpl.h"
#include "../../Basic/XYHandler.h"
#include "PiePlot.h"
#include "PieHandler.h"

Declare_Namespace_CChart

typedef class CPieProp : public CBaseProp
{
public:
	CPieProp(){this->m_strPropName=_TEXT("PieProp");SetDefaults();}
	virtual ~CPieProp(){}

	void	SetDefaults()
	{
		memset(&this->m_sizeTitleOffset, 0, sizeof(SIZE));
		this->m_fScale = 1.0;
	}
	void	CopySettings(const CPieProp *src)
	{
		DECLARE_MEMBER_SET(TitleOffset, size);
		DECLARE_MEMBER_SET(Scale, f);
	}
	void	CopyAll(const CPieProp *src)
	{
		CopySettings(src);
	}

	void	Serialize(CMyArchive &ar)
	{
		DECLARE_SERIAL_HEADER(ForPieProp);

		DECLARE_SERIAL_MEMBER(TitleOffset, size);
		DECLARE_SERIAL_MEMBER(Scale, f);
	}
public:
	DECLARE_FIELD_GENE_PUB(SIZE, TitleOffset, size);
	DECLARE_FIELD_GENE_PUB(double, Scale, f);
}PieProp, *pPieProp;

class	CPiePlotImpl : public CPiePlot, public CXYPlotImpl
{
public:
	CPiePlotImpl();
	virtual ~CPiePlotImpl();

	DECLARE_SETTING_FUNCS_FULL(CPiePlotImpl);
	DECLARE_MYSERIAL(CPiePlotImpl);
	DECLARE_CHILD_CREATING_NOREACT(CPiePlotImpl);

	virtual	TCHAR*		GetTypeName(){return _TEXT("PiePlot");}
public:
public:
	inline	SIZE		&GetPieTitleOffset(int which)
	{
		if(which >=0 && which < GetPlotDataCount() )
			return ((PieProp *)GetAbsPlotData(which)->GetExtProp())->m_sizeTitleOffset;
		else
		{
			static SIZE size = {0,0}; return size;
		}
	}
	inline	void		SetPieTitleOffset(SIZE offset, int which)
	{
		if(which >=0 && which < GetPlotDataCount() )
			((PieProp *)GetAbsPlotData(which)->GetExtProp())->m_sizeTitleOffset=offset; 
	}
	inline	double		GetPieScale(int which)
	{
		double scale = 0.0;
		if(which >=0 && which < GetPlotDataCount() )
			scale = ((PieProp *)GetAbsPlotData(which)->GetExtProp())->m_fScale;
		
		if(scale<=0 || scale>1.0)scale = 1.0;

		return scale;
	}
	inline	void		SetPieScale(double scale, int which)
	{
		if(which >=0 && which < GetPlotDataCount() )
		{
			if(scale < 0.0 || scale >1.0)scale = 1.0; ((PieProp *)GetAbsPlotData(which)->GetExtProp())->m_fScale=scale;
		}
	}
	inline	void		SetPieScaleAll(double scale)
	{
		for(int i=0; i<GetPlotDataCount(); ++i)
		{
			SetPieScale(scale, i);
		}
	}
	
public:
	void	ResetApperance(); //[NOTE M9] legacy spelling kept on purpose (should be Appearance)
	int		AddPie(double val);
	int		AddPie(double val, COLORREF color, const tstring &title, double scale);
	int		AddPies(double *val, int nLen);

	void	SetAbsPieTitle(int which, tstring title);
	void	SetPieTitle(int dataID, tstring title);
	tstring	GetAbsPieTitle(int which);
	tstring	GetPieTitle(int dataID);
	void	SetAbsPieAppendix(int which, tstring appendix);
	void	SetPieAppendix(int dataID, tstring appendix);
	tstring	GetAbsPieAppendix(int which);
	tstring	GetPieAppendix(int dataID);

protected:
	void	DrawPiesBasic(HDC hDC, const RECT &plotRect, double ctx, double cty, double a, double b, double total);
	void	DrawSinglePie(HDC hDC, const RECT &plotRect, int i, double ctx, double cty, double a, double b, double total, double curr, double &ratio);
	void	DrawSingleTit(HDC hDC, const RECT &plotRect, int i, double ctx, double cty, double a, double b, double total, double curr, double &ratio);

public:
	virtual	void		FinalDraw( HDC hDC, const RECT &destRect );

public:
	void	GetPlotRange(double *xRange, double *yRange);
	int		GetNearestPlotData( HDC hDC, POINT point );

	bool	IsPieDragMode(int dataID) { return IsDataDragMode(dataID);  }
	bool	IsPieDragMode(){ for(int i=0; i<GetPlotDataCount(); ++i)if(GetAbsPlotData(i)->m_bDragMode)return true; return false; }
	int		GetPieDragMode(){ for(int i=0; i<GetPlotDataCount(); ++i)if(GetAbsPlotData(i)->m_bDragMode)return i; return -1; }
	void	SetPieDragMode(int dataID, bool drag) { SetDataDragMode(dataID, drag); }
	void	UnsetPieDragMode(){ for(int i=0; i<GetPlotDataCount(); ++i)GetAbsPlotData(i)->m_bDragMode = false; }

public:
	void	DrawPies( HDC hDC );

	virtual void	DrawPieAreas( HDC hDC, const RECT &plotRect, double ctx, double cty, double a, double b, double total );
	void	DrawPieTitles( HDC hDC, const RECT &plotRect, double ctx, double cty, double a, double b, double total );


	RECT	GetPieTitleRect( HDC hDC, const RECT &plotRect, int which, double ctx, double cty, double a1, double b1, double curr, double ratio, int &fontheight );
	RECT	GetPieTitleRect( HDC hDC, const RECT &plotRect, int which );

protected:
	tstring	GetRealTitle(int which);

	double	GetPieTotal();
	double	GetRatio(int which);
	double	GetRatio(int which, double total);
	double	GetRatio2(int which);
	double	GetRatio2(int which, double total);

	void	OffsetCenter(double &ctx, double &cty, double a, double b, double s1, double curr, double ratio);

public:
	bool	PtInPieArea( HDC hDC, POINT point, const RECT &plotRect );
	bool	PtInPieArea( int which, HDC hDC, POINT point, const RECT &plotRect, bool withTitle );
	bool	PtInPieArea( int which, HDC hDC, POINT point, const RECT &plotRect, bool withTitle, double ctx, double cty, double a1, double b1, double curr, double ratio);
	bool	PtInPieTitleArea(  int which, HDC hDC, POINT point, const RECT &plotRect );
	virtual HRGN	GetPieRegion( int which, HDC hDC, const RECT &plotRect, double ctx, double cty, double a1, double b1, double curr, double ratio );

protected:
	bool	GetFreqPara( const RECT &plotRect, double &ctx, double &cty, double &a, double &b, double &total );
	bool	GetFreqPara( const RECT &plotRect, int which, double &ctx, double &cty, double &a, double &b, double &a1, double &b1, double &curr, double &ratio, double &total );

public:
	virtual	bool		WriteToFile( tstring pathName );
	virtual	bool		WriteToFile( int which, tstring pathName );
	virtual	bool		WriteToBuff( tstring &buff );
	virtual	bool		ReadFromBuff( tstring buff );

	int		AddEmpty(){return -1;};
private:
	int		AddData( MyVData2D &vData );
};

class CPiePlotImplI :	public CPiePlotImpl,
						public CPieHandler<CPiePlotImplI>,
						public CXYReactStatus<CPiePlotImplI>
{
public:
	CPiePlotImplI();
	virtual ~CPiePlotImplI();

	DECLARE_SETTING_FUNCS_FULL(CPiePlotImplI);
	DECLARE_MYSERIAL(CPiePlotImplI);
	DECLARE_CHILD_CREATING(CPiePlotImplI);

public:
//	bool	ShowDlgBySelection(HDC hDC);
};

void	InitPageParaSpecial(CPiePlotImplI *plot, vPagePara &vPP);
void	CreateOscilloPopup(CPiePlotImplI *plot, HMENU menu);
int		InterpretOscilloPopupItem( CPiePlotImplI *plot, HWND hWnd, int result );
void	CreateExtraFunctionPopup(CPiePlotImplI *plot, HMENU subMenu);
void	CreateTooltipPopup(CPiePlotImplI *plot, HMENU subMenu);
int		InterpretExtraFunctionPopupItem( CPiePlotImplI *plot, HWND hWnd, int result );
int		InterpretTooltipPopupItem( CPiePlotImplI *plot, HWND hWnd, int result );

void	CreateDataPopup(CPiePlotImplI *plot, HMENU menu);
int		InterpretDataPopupItem( CPiePlotImplI *plot, HWND hWnd, int result );
void	CreateStatusPopup(CPiePlotImplI *plot, HMENU menu);
int		InterpretStatusPopupItem( CPiePlotImplI *plot, HWND hWnd, int result );

//void	CreateTitlePopup(CPiePlotImplI *plot, HMENU menu);
//int		InterpretTitlePopupItem( CPiePlotImplI *plot, HWND hWnd, int result );
void	AddGridPopup(CPiePlotImplI *plot, HMENU addMenu, tstring titleString, int startVal);

void	InitPageParaAutoSetting(CPiePlotImplI *plot, vPagePara &vPP);
void	InitPageParaRanges(CPiePlotImplI *plot, vPagePara &vPP);
void	InitPageParaMajorGrids(CPiePlotImplI *plot, vPagePara &vPP);
void	InitPageParaMinorGrids(CPiePlotImplI *plot, vPagePara &vPP);

Declare_Namespace_End

#endif




















