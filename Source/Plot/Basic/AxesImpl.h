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

#include "Axes.h"
#include "AxisImpl.h"

Declare_Namespace_CChart

template<class PlotImplT>
class CAxesImpl : public CAxes
{
public:
	CAxesImpl();
	virtual ~CAxesImpl();

protected:
	CAxisImpl	*NewAxis( );
	RECT		AdjustByAxes(HDC hDC, const RECT &destRect, const RECT &plotRect);
	RECT		AdjustByPadding(HDC hDC, const RECT &destRect, const RECT &plotRect);

public:
	virtual	void	DrawAxes(HDC hDC, const RECT &destRect, const RECT &plotRect);

public:
	SIZE		GetAxisSize( HDC hDC, int location );
	bool		IsMapAlternateMode();
	void		ApplyMapAlternated();
};

template<class PlotImplT>
CAxesImpl<PlotImplT>::CAxesImpl()
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
}

template<class PlotImplT>
CAxesImpl<PlotImplT>::~CAxesImpl()
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
}

template<class PlotImplT>
CAxisImpl *CAxesImpl<PlotImplT>::NewAxis()
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
	CAxisImpl *axis = new CAxisImpl(pT);
	return axis;
}

template<class PlotImplT>
RECT	CAxesImpl<PlotImplT>::AdjustByAxes(HDC hDC, const RECT &destRect, const RECT &plotRect)
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
	CAxisImpl *axis;

	RECT pltRect = plotRect;

	SIZE minSize;
	for(size_t i=0; i<this->m_vpAxis.size(); ++i)
	{
		axis = (this->m_vpAxis[i]);
		if(!axis->IsVisible())continue;
		
		minSize = axis->GetMinDisplaySize(hDC);
		switch(axis->GetLocation())
		{
		case kLocationLeft:
			pltRect.left += minSize.cx + axis->GetAxisGap();
			break;
		case kLocationRight:
			pltRect.right -= minSize.cx + axis->GetAxisGap();
			break;
		case kLocationTop:
			pltRect.top += minSize.cy + axis->GetAxisGap();
			break;
		case kLocationBottom:
			pltRect.bottom -= minSize.cy + axis->GetAxisGap();
			break;
		}
	}

	pltRect = AdjustByPadding(hDC, destRect, pltRect);

	return pltRect;
}

template<class PlotImplT>
RECT	CAxesImpl<PlotImplT>::AdjustByPadding(HDC hDC, const RECT &destRect, const RECT &plotRect)
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
	CAxisImpl *axis;
	SIZE paddingDims;

	RECT pltRect = plotRect;

	bool bX;
	int nL, nR, nT, nB;
	nL = nR = nT = nB = 0;
	for( int i = 0; i < GetAxesCount(); ++i )
	{
		axis = this->m_vpAxis[i];
		if( !axis->IsVisible() )continue;
		bX = axis->IsXAxis();

		if( !( bX?( pT->IsXFloatTicks() ):( pT->IsYFloatTicks() ) ) )
			paddingDims = axis->GetPaddingSize( hDC, pltRect );
		else
			paddingDims = axis->GetPaddingSizeForFloatTicks( hDC, pltRect );
		if( (bX && pT->IsXOpposite()) || (!bX && pT->IsYOpposite()) )
		{
			std::swap(paddingDims.cx, paddingDims.cy);
		}
		
		if(bX)
		{
			if(paddingDims.cx > nL && !axis->IsDespiteLow())nL = paddingDims.cx;
			if(paddingDims.cy > nR && !axis->IsDespiteHigh())nR = paddingDims.cy;
		}
		else
		{
			if(paddingDims.cx > nB  && !axis->IsDespiteLow())nB = paddingDims.cx;
			if(paddingDims.cy > nT  && !axis->IsDespiteHigh())nT = paddingDims.cy;
		}
	}
	int ml, mr, mt, mb;
	pT->GetMargin(ml, mr, mt, mb);
	if(pltRect.left - nL < destRect.left + ml) pltRect.left += (nL + destRect.left + ml - pltRect.left);
	if(pltRect.right + nR > destRect.right - mr) pltRect.right -= (nR - destRect.right + mr + pltRect.right);
	if(pltRect.top - nT < destRect.top + mt) pltRect.top += (nT + destRect.top + mt - pltRect.top);
	if(pltRect.bottom + nB > destRect.bottom - mb) pltRect.bottom -= (nB - destRect.bottom + mb + pltRect.bottom);

	return pltRect;
}

template<class PlotImplT>
void	CAxesImpl<PlotImplT>::DrawAxes(HDC hDC, const RECT &destRect, const RECT &plotRect)
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
	for(size_t i=0; i<this->m_vpAxis.size(); ++i)
	{
		if((IsForceUpdateXAxesOnce() && this->m_vpAxis[i]->IsXAxis() ) || (IsForceUpdateYAxesOnce() && !this->m_vpAxis[i]->IsXAxis() ) || IsForceUpdateAxes())
		{
			this->m_vpAxis[i]->EraseAxis(hDC, pT->GetBkgndColor(), destRect, plotRect);
			SetForceUpdateXAxesOnce(false);
			SetForceUpdateYAxesOnce(false);
		}
		this->m_vpAxis[i]->OnDraw(hDC, destRect, plotRect);
	}
	
}

template<class PlotImplT>
SIZE	CAxesImpl<PlotImplT>::GetAxisSize(HDC hDC, int location)
{
	SIZE axisSize = {0, 0};
	CAxisImpl *axis = GetAxisByLocation(location);
	if(axis)
	{
		axisSize = axis->GetSize(hDC);
	}
	return axisSize;
}

template<class PlotImplT>
bool	CAxesImpl<PlotImplT>::IsMapAlternateMode()
{
	for(size_t i=0; i<this->m_vpAxis.size(); ++i)
	{
		if(this->m_vpAxis[i]->IsMapAlternateMode())return true;
	}
	return false;
}

template<class PlotImplT>
void	CAxesImpl<PlotImplT>::ApplyMapAlternated()
{
	for(size_t i=0; i<this->m_vpAxis.size(); ++i)
	{
		if(this->m_vpAxis[i]->IsMapAlternateMode())this->m_vpAxis[i]->ApplyMapAlternated();
	}
}

Declare_Namespace_End