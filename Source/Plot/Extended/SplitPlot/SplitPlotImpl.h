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

#include "../../Basic/XYHandler.h"
#include "../../Basic/XYPlotImpl.h"
#include "../../Basic/DragStatus.h"
#include "../../Basic/MyMemDC.h"
#include "SplitPlot.h"
#include "SplitHandler.h"
#include "SplitReactStatus.h"

namespace NsCChart{
	extern void	MyDefScreen( void *plot, HDC hDC, const RECT &plotRect, void *pPara );
}

Declare_Namespace_CChart

// This templated class
template <typename PlotImplT>
class CSplitPlotImpl :	public CSplitPlot<PlotImplT>,
						public CPlotImpl
{
public:
	CSplitPlotImpl();
	virtual ~CSplitPlotImpl();

	DECLARE_SETTING_FUNCS_FULL(CSplitPlotImpl<PlotImplT>)
	DECLARE_MYSERIAL(CSplitPlotImpl<PlotImplT>);
	DECLARE_CHILD_CREATING_NOREACT(CSplitPlotImpl<PlotImplT>)

	virtual	void	FinalDraw( HDC hDC, const RECT &destRect );

	bool			DrawSplitBasic(HDC hDC, RECT destRect, RECT plotRect);

	virtual TCHAR*	GetTypeName(){return _TEXT("SplitPlot");}

public:
	// CPlotImpl is a pure virtual class, so the following functions should be defined
	CAxisImpl		*NewAxis(){ return 0; }
	bool			IsEmpty(){ for(int i=0; i<this->GetSubPlotCount(); ++i)if(!this->GetSubPlot(i)->IsEmpty())return false; return true; }
	void			GetDataRange1D( int whichDim, double *range ){}
	bool			IsDatalessPlot(){return false;}

	//add the following function since m_rctLastClientRect have inherited twice
	RECT			&GetLastClientRect(){return CPlotImpl::GetLastClientRect();}
	void			SetLastClientRect(const RECT &rect){CPlotImpl::SetLastClientRect(rect);}
	RECT			&GetLastPlotRect(){return CPlotImpl::GetLastPlotRect();}
	void			SetLastPlotRect(const RECT &rect){CPlotImpl::SetLastPlotRect(rect);}
public:
	int				AddCurve( double *pX, double *pY, int nLen, int nIndex );
	int				AddCurve( tstring *pStrTime, double *pY, int nLen, int nIndex );

public:
	bool			IsLegendShow(){return false;}//dummy function
	void			SetSplitFramePlot(){for(int i=0; i<this->GetSubPlotCount(); ++i)if(this->GetSubPlot(i))this->GetSubPlot(i)->SetFramePlot(this);}

};

template <typename PlotImplT>
class CSplitPlotImplI : public CSplitPlotImpl<PlotImplT>,
						public CSplitHandler<CSplitPlotImplI<PlotImplT> >,
						public CSplitReactStatus<CSplitPlotImplI<PlotImplT> >,
						public CDragStatus<CSplitPlotImplI<PlotImplT> >
{
public:
	CSplitPlotImplI();
	virtual	~CSplitPlotImplI();

	DECLARE_SETTING_FUNCS_FULL(CSplitPlotImplI<PlotImplT>);
	DECLARE_MYSERIAL(CSplitPlotImplI<PlotImplT>);
	DECLARE_CHILD_CREATING(CSplitPlotImplI<PlotImplT>);

	virtual	tstring	GetDescriptionByMousePos(HDC hDC, POINT point);

	bool	IsOscilloScopeMode(){return false;}
  
public:
	int		m_nSpliterIndex;
};

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//Implimentations of CSplitPlotImpl

template <typename PlotImplT>
CSplitPlotImpl<PlotImplT>::CSplitPlotImpl()
{
	this->m_bDragRowSpliter = false;
	this->m_bDragColSpliter = false;

	SetMargin(0, 0, 0, 0);
	SetMinMargin(2);

	DeleteAxes();

	this->m_fcnDefScreen = MyDefScreen;
}

template <typename PlotImplT>
CSplitPlotImpl<PlotImplT>::~CSplitPlotImpl()
{
}

template <typename PlotImplT>
void	CSplitPlotImpl<PlotImplT>::CopySettings(const CSplitPlotImpl *src)
{
	CSplitPlot<PlotImplT>::CopySettings(src);
	CPlotImpl::CopySettings(src);
}

template <typename PlotImplT>
void	CSplitPlotImpl<PlotImplT>::CopyAll(const CSplitPlotImpl *src)
{
	CSplitPlot<PlotImplT>::CopyAll(src);
	CPlotImpl::CopyAll(src);
}

template <typename PlotImplT>
void	CSplitPlotImpl<PlotImplT>::Serialize(CMyArchive &ar)
{
	CSplitPlot<PlotImplT>::Serialize(ar);
	CPlotImpl::Serialize(ar);
}

template <class XYPlotImplT>
int		CSplitPlotImpl<XYPlotImplT>::AddCurve( double *pX, double *pY, int nLen, int nIndex )
{
	if(nIndex<0 || nIndex>=this->GetPlotCount(this->m_nSplitMode, this->m_nRows, this->m_nCols))
		return -1;
	if(!this->m_vpPlots[nIndex])return -1; //[FIX S7] unset slot
	return this->m_vpPlots[nIndex]->AddCurve(pX, pY, nLen);
}

template <class XYPlotImplT>
int		CSplitPlotImpl<XYPlotImplT>::AddCurve( tstring *pStrTime, double *pY, int nLen, int nIndex )
{
	if(nIndex<0 || nIndex>=GetPlotCount(this->m_nSplitMode, this->m_nRows, this->m_nCols))
		return -1;
	if(!this->m_vpPlots[nIndex])return -1; //[FIX S7] unset slot
	this->m_vpPlots[nIndex]->SetXToTime();
	return this->m_vpPlots[nIndex]->AddCurve(pStrTime, pY, nLen);
}

template <typename PlotImplT>
void	CSplitPlotImpl<PlotImplT>::FinalDraw( HDC hDC, const RECT &destRect )
{
	if(!hDC)
	{
		CGlobal::SetLastError(_TEXT("Drawing HDC is null."));
		return;
	}

	Declare_MemDC(hDC, hdc);

	if(IsEmpty())
	{
		DrawDefScreen(hdc, destRect);
		CGlobal::SetLastError(_TEXT("There is nothing for drawing."));
		return;
	}

	RECT plotRect = GetPlotRectCache(hDC, destRect);
	if(!DrawSplitBasic(hdc, destRect, plotRect))
	{
		CGlobal::SetLastError(_TEXT("Draw split basic failed.")); //[FIX S2] was dead code after return
		return;
	}

	for(int i=0; i<this->GetPlotCount(this->m_nSplitMode, this->m_nRows, this->m_nCols); i++)
	{
		if(this->m_vpPlots[i])
		{
			COLORREF bkCr;
			COLORREF crOwn = this->m_vpPlots[i]->GetBkgndColor(); //[FIX S1] remember own color before tinting
			if(this->m_vpPlots[i]->IsPlotSelected())
			{
				bool bSet=false;
				for(int j=0; j<this->GetPlotCount(this->m_nSplitMode, this->m_nRows, this->m_nCols); ++j)
				{
					if(!this->m_vpPlots[j]->IsPlotSelected())
					{
						bkCr = this->m_vpPlots[j]->GetBkgndColor();
						bSet=true;
						break;
					}
				}
				if(!bSet)bkCr = this->m_vpPlots[i]->GetBkgndColor();
				
				unsigned char r, g, b;
				r = GetRValue(bkCr)>=10?GetRValue(bkCr)-10:GetRValue(bkCr)+10;
				g = GetGValue(bkCr)>=10?GetGValue(bkCr)-10:GetGValue(bkCr)+10;
				b = GetBValue(bkCr)>=10?GetBValue(bkCr)-10:GetBValue(bkCr)+10;
				this->m_vpPlots[i]->SetBkgndColor(RGB(r, g, b));
			}
			this->m_vpPlots[i]->FinalDraw(hdc, this->GetSubPlotRect(plotRect,i) );
			if(this->m_vpPlots[i]->IsPlotSelected())
			{
				this->m_vpPlots[i]->SetBkgndColor(crOwn); //[FIX S1] restore own color (old code restored the sibling's color)
			}
		}
	}
}

template <typename PlotImplT>
bool	CSplitPlotImpl<PlotImplT>::DrawSplitBasic(HDC hDC, RECT destRect, RECT plotRect)
{
	if(GetPlotCount()<=0)
	{
		DrawDefScreen(hDC, destRect);
		CGlobal::SetLastError(_TEXT("There is no sub-plots for drawing."));
		return false;
	}
	
	// Single Mode implementation
	if(this->m_bSingleMode && this->m_nTopIndex>=0 && this->m_nTopIndex<GetPlotCount())
	{
		this->GetSubPlot(this->m_nTopIndex)->FinalDraw(hDC, destRect);
		
		this->GetSubPlot(this->m_nTopIndex)->SetLastClientRect(destRect);
		SetLastClientRect(destRect);
		
		return false;
	}
	
	SetLastClientRect(destRect);
	SetLastPlotRect(plotRect);
	
	this->InitSpliters(plotRect);
	UseColOffsets();
	UseRowOffsets();
	
	FillRct(hDC, destRect, this->m_crBkgndColor);
	
	if(this->m_bTitleShow)
	{
		DrawTitle( hDC );
	}
	
	return true;
}

//////////////////////////////////////////////////////////////////////////////////////////////////
//

template <typename PlotImplT>
CSplitPlotImplI<PlotImplT>::CSplitPlotImplI()
{

}

template <typename PlotImplT>
CSplitPlotImplI<PlotImplT>::~CSplitPlotImplI()
{
	
}

template <typename PlotImplT>
void	CSplitPlotImplI<PlotImplT>::CopySettings(const CSplitPlotImplI<PlotImplT> *src)
{
	CSplitPlotImpl<PlotImplT>::CopySettings(src);
	CSplitHandler<CSplitPlotImplI<PlotImplT> >::CopySettings(src);
	CDragStatus<CSplitPlotImplI<PlotImplT> >::CopySettings(src);
}

template <typename PlotImplT>
void	CSplitPlotImplI<PlotImplT>::CopyAll(const CSplitPlotImplI<PlotImplT> *src)
{
	CSplitPlotImpl<PlotImplT>::CopyAll(src);
	CSplitHandler<CSplitPlotImplI<PlotImplT> >::CopyAll(src);
	CDragStatus<CSplitPlotImplI<PlotImplT> >::CopyAll(src);
}

template <typename PlotImplT>
void	CSplitPlotImplI<PlotImplT>::Serialize(CMyArchive &ar)
{
	CSplitPlotImpl<PlotImplT>::Serialize(ar);
	//CSplitHandler<CSplitPlotImplI<PlotImplT> >::CopyAll(src);
	CDragStatus<CSplitPlotImplI<PlotImplT> >::Serialize(ar);
}

template <typename PlotImplT>
tstring	CSplitPlotImplI<PlotImplT>::GetDescriptionByMousePos(HDC hDC, POINT point)
{
	RECT titleRect = this->GetTitleRect(hDC);
	
	if(PtInRect(&titleRect, point))
	{
		switch(CGlobal::m_nLangurage)
		{
		case kLangEnglish:
			return _TEXT("Main title region");
		case kLangChinese:
			return _TEXT("总标题区域");
		}
	}
	else
	{
		int idx = this->GetPlotIndex( point );
		if( idx < 0 )
		{
			return _TEXT("");
		}
		else
		{
			return this->GetSubPlot(idx)->GetDescriptionByMousePos(hDC, point);
		}
	}
	return _TEXT("");
}

///////////////////////////////////////////////////////////////////////////////////////////
// dummy functions

HMENU	CreateContextMenu(CSplitPlotImplI<CXYPlotImpl> *plot);
bool DefPlotSettings( CSplitPlotImplI<CXYPlotImpl> *plot, HDC hDC );
bool DefAxisSettings( CSplitPlotImplI<CXYPlotImpl> *plot, HDC hDC, int location );
bool DefDataSettings( CSplitPlotImplI<CXYPlotImpl> *plot, HDC hDC, int whichDataSet );

HMENU	CreateContextMenu(CSplitPlotImplI<CXYPlotImplI> *plot);
bool DefPlotSettings( CSplitPlotImplI<CXYPlotImplI> *plot, HDC hDC );
bool DefAxisSettings( CSplitPlotImplI<CXYPlotImplI> *plot, HDC hDC, int location );
bool DefDataSettings( CSplitPlotImplI<CXYPlotImplI> *plot, HDC hDC, int whichDataSet );

class CShareXPlotImplI;
HMENU	CreateContextMenu(CSplitPlotImplI<CShareXPlotImplI> *plot);
bool DefPlotSettings( CSplitPlotImplI<CShareXPlotImplI> *plot, HDC hDC );
bool DefAxisSettings( CSplitPlotImplI<CShareXPlotImplI> *plot, HDC hDC, int location );
bool DefDataSettings( CSplitPlotImplI<CShareXPlotImplI> *plot, HDC hDC, int whichDataSet );

class CKCandlePlotImplI;
HMENU	CreateContextMenu(CSplitPlotImplI<CKCandlePlotImplI> *plot);
bool DefPlotSettings( CSplitPlotImplI<CKCandlePlotImplI> *plot, HDC hDC );
bool DefAxisSettings( CSplitPlotImplI<CKCandlePlotImplI> *plot, HDC hDC, int location );
bool DefDataSettings( CSplitPlotImplI<CKCandlePlotImplI> *plot, HDC hDC, int whichDataSet );


Declare_Namespace_End
