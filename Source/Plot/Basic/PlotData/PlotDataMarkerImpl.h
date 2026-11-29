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

#include "PlotDataMarker.h"
#include "../Renderring/RenderBackendD3D11P3.h"  /* [DX-FULLSWAP-P3-include] */

Declare_Namespace_CChart

template<class PlotDataT>
class CPlotDataMarkerImpl : public CPlotDataMarker
{
public:
	CPlotDataMarkerImpl();
	virtual ~CPlotDataMarkerImpl();
public:
	void	DrawMarkers(HDC hDC, const RECT &plotRect, const double **ppfRange);
	void	DrawSolelyMarker( HDC hDC, const RECT &plotRect, const double **ppfRange, int whichPoint );
	void	DrawSolelyMarker( HDC hDC, POINT point, bool bForce ){ DrawSingleMarker( hDC, point, 0 , bForce);}
	void	DrawSingleMarker( HDC hDC, POINT point, int whichPoint, bool bForce );
	void	DrawSingleMarkerEx( HDC hDC, POINT point, int whichPoint, HPEN hPen, HBRUSH hBrush ); /* [FIX PP-F1a] */
	void	DrawPointSelectionMode(HDC hDC, const RECT &plotRect, const double **ppfRange);
protected:
	bool	IsMarkerToDraw(int whichPoint); /* [FIX PP-F1a] */
	COLORREF	GetMarkerPenColor(int whichPoint); /* [FIX PP-F1a] */
	COLORREF	GetMarkerFillColor(int whichPoint); /* [FIX PP-F1a] */
	int		GetMarkerEdgeSize(); /* [FIX PP-F1a] */
};

template<class PlotDataT>
CPlotDataMarkerImpl<PlotDataT>::CPlotDataMarkerImpl()
{
	PlotDataT* pT = static_cast<PlotDataT*>(this);

}

template<class PlotDataT>
CPlotDataMarkerImpl<PlotDataT>::~CPlotDataMarkerImpl()
{
	PlotDataT* pT = static_cast<PlotDataT*>(this);
}

template<class PlotDataT>
void	CPlotDataMarkerImpl<PlotDataT>::DrawMarkers(HDC hDC, const RECT &plotRect, const double **ppfRange)
{
	PlotDataT* pT = static_cast<PlotDataT*>(this);

	int j;

	double		myX, myY;
	bool		bXLog, bYLog;
	bXLog = pT->GetPlot()->IsXLogarithm();
	bYLog = pT->GetPlot()->IsYLogarithm();

	POINT point;

	double		xScale = pT->m_xScale;
	double		yScale = pT->m_yScale;

	if(this->m_bMarkerShow && this->m_nMarkerType != kXYMarkerNone)
	{
		/* [FIX PP-F1b] the pen and the brush depend on the plot colour only
		   (unless every point carries its own colour), so they are created
		   once for the whole marker batch instead of once per point. */
		bool	bColorPtByPt = pT->IsColorPtByPt() && (pT->GetPointColors().size() == pT->GetData().size());
		HPEN	hPen = NULL;
		HBRUSH	hBrush = NULL;
		HGDIOBJ	hOldPen = NULL, hOldBrush = NULL;

		if(!bColorPtByPt)
		{
			hPen = CreatePen( PS_SOLID, GetMarkerEdgeSize(), GetMarkerPenColor(0) );
			hBrush = CreateSolidBrush( GetMarkerFillColor(0) );
			hOldPen = SelectObject( hDC, hPen );
			hOldBrush = SelectObject( hDC, hBrush );
		}

		for( j = 0; j < pT->GetDataCount(); ++j )
		{
			if(!bColorPtByPt && !IsMarkerToDraw(j))continue;
			/* [FIX PP-F6b] reuse the main curve screen point when safe */
			if(!F6GetCachedScreenPoint(pT, j, point))
			{
			myX = pT->GetData()[j].val[0];
			if(pT->IsEnableXBaseline())myX += pT->GetXBaseline();
			if(bXLog)myX = log10(myX);
			myY = pT->GetData()[j].val[1];
			if(pT->IsEnableYBaseline())myY += pT->GetYBaseline();
			if(bYLog)myY = log10(myY);
			
			point.x = GetPlotCord(myX, plotRect, ppfRange[0], pT->GetPlot()->IsXOpposite(), true, xScale);
			point.y = GetPlotCord(myY, plotRect, ppfRange[1], pT->GetPlot()->IsYOpposite(), false, yScale);
			point.x += pT->GetPlotOffset().cx;
			point.y += pT->GetPlotOffset().cy;
			}
			if(bColorPtByPt)DrawSingleMarker( hDC, point, j, false);
			else DrawSingleMarkerEx( hDC, point, j, hPen, hBrush );
		}

		if(hPen)
		{
			SelectObject( hDC, hOldPen );
			SelectObject( hDC, hOldBrush );
			DeleteObject(hPen);
			DeleteObject(hBrush);
		}
	}

	if(this->m_bMarkFirstPoint)
	{
		int nDataCount = pT->GetDataCount();
		if(nDataCount>0)
		{
			DrawSolelyMarker(hDC, plotRect, ppfRange, 0);
		}
	}
	if(this->m_bMarkLastPoint)
	{
		int nDataCount = pT->GetDataCount();
		if(nDataCount>0)
		{
			DrawSolelyMarker(hDC, plotRect, ppfRange, nDataCount-1);
		}
	}
	if(this->m_bMarkSinglePoint)
	{
		if(this->m_nMarkPointIndex>0 && this->m_nMarkPointIndex<pT->GetDataCount())
		{
			DrawSolelyMarker(hDC, plotRect, ppfRange, this->m_nMarkPointIndex);
		}
	}
}

template<class PlotDataT>
void	CPlotDataMarkerImpl<PlotDataT>::DrawPointSelectionMode(HDC hDC, const RECT &plotRect, const double **ppfRange)
{
	PlotDataT* pT = static_cast<PlotDataT*>(this);
	
	if(pT->GetDataSet()->IsPointSelectionMode())
	{
		if(pT->GetIdxPtSelected()>=0)
		{
			int makerSize = this->m_nMarkerSize;
			this->m_nMarkerSize += 2;
			DrawSolelyMarker(hDC, plotRect, ppfRange, pT->GetIdxPtSelected());
			this->m_nMarkerSize = makerSize;
		}
		if(pT->GetIdxPtLighted()>=0)
		{
			int makerSize = this->m_nMarkerSize;
			this->m_nMarkerSize += 1;
			DrawSolelyMarker(hDC, plotRect, ppfRange, pT->GetIdxPtLighted());
			this->m_nMarkerSize = makerSize;
		}
	}
}

template<class PlotDataT>
void	CPlotDataMarkerImpl<PlotDataT>::DrawSolelyMarker( HDC hDC, const RECT &plotRect, const double **ppfRange, int whichPoint )
{
	PlotDataT* pT = static_cast<PlotDataT*>(this);
	if(!pT->IsVisible())return;
	if(whichPoint<0 || whichPoint>=pT->GetDataCount())return;

	double		myX, myY;
	bool		bXLog, bYLog;
	bXLog = pT->GetPlot()->IsXLogarithm();
	bYLog = pT->GetPlot()->IsYLogarithm();
	
	POINT point;
	
	//xScale = ((double)Width(plotRect))/(ppfRange[0][1] - ppfRange[0][0]);
	//yScale = ((double)Height(plotRect))/(ppfRange[1][1] - ppfRange[1][0]);
	double		xScale = pT->m_xScale;
	double		yScale = pT->m_yScale;
	
	/* [FIX PP-F6c] same cache as the marker batch above */
	bool bCachedPt = F6GetCachedScreenPoint(pT, whichPoint, point); /* [FIX PP-F6c] */
	if(!bCachedPt)
	{
	myX = pT->GetData()[whichPoint].val[0];
	if(pT->IsEnableXBaseline())myX += pT->GetXBaseline();
	if(bXLog)myX = log10(myX);
	myY =pT->GetData()[whichPoint].val[1];
	if(pT->IsEnableYBaseline())myY += pT->GetYBaseline();
	if(bYLog)myY = log10(myY);
	}
	
	
/*	if(!pT->GetPlot()->IsXOpposite())
		point.x = (long)(plotRect.left + xScale * (myX-ppfRange[0][0]) + 0.5);
	else
		point.x = (long)(plotRect.right - xScale * (myX-ppfRange[0][0]) + 0.5);
	if(!pT->GetPlot()->IsYOpposite())
		point.y = (long)(plotRect.bottom - yScale * (myY-ppfRange[1][0]) + 0.5);
	else
		point.y = (long)(plotRect.top + yScale * (myY-ppfRange[1][0]) + 0.5);*/
	/* [FIX PP-F6d] the fallback path above fills `point`; the cache path
	   has already filled it.  Only the fallback needs the plot offset. */
	if(!bCachedPt) /* [FIX PP-F6d] */
	{
	point.x = GetPlotCord(myX, plotRect, ppfRange[0], pT->GetPlot()->IsXOpposite(), true, xScale);
	point.y = GetPlotCord(myY, plotRect, ppfRange[1], pT->GetPlot()->IsYOpposite(), false, yScale);
	point.x += pT->GetPlotOffset().cx;
	point.y += pT->GetPlotOffset().cy;
	}
	DrawSingleMarker( hDC, point, whichPoint, true);
}

extern void	MyDrawFill(HDC hDC, COLORREF color, int alpha);

// Draws a marker at the current point, if a marker should be drawn there
template<class PlotDataT>
void	CPlotDataMarkerImpl<PlotDataT>::DrawSingleMarker( HDC hDC, POINT point, int whichPoint, bool bForce )
{
	if( this->m_nMarkerType == kXYMarkerNone ) return;

	if(!bForce && !IsMarkerToDraw(whichPoint))return; /* [FIX PP-F1c] */

	DrawSingleMarkerEx(hDC, point, whichPoint, NULL, NULL); /* [FIX PP-F1c] */
}

/* [FIX PP-F1c] the marker frequency rule, extracted so that the batch loop can
   skip the points that are not drawn without creating any GDI object. */
template<class PlotDataT>
bool	CPlotDataMarkerImpl<PlotDataT>::IsMarkerToDraw(int whichPoint)
{
	PlotDataT* pT = static_cast<PlotDataT*>(this);

	// Check to see if we want to draw this marker
	if( this->m_nMarkerFrequency > 0 )
	{
		// positive means every nth data point
		if( (whichPoint - this->m_nMarkerStartIndex) % this->m_nMarkerFrequency != 0 ) return false;
	}
	else if( this->m_nMarkerFrequency < 0 )
	{
		// negative means n number of times
		int			n_elements = pT->GetDataCount();
		int			n_markers = abs(this->m_nMarkerFrequency);
		if(n_markers==1)
		{
			if(whichPoint!=this->m_nMarkerStartIndex)
				return false;
		}
		else
		{
			// it is not easy to find an expression, so i use a loop
			for(int i=0;i<n_markers;++i)
			{
				if(whichPoint==this->m_nMarkerStartIndex+i*(n_elements-1)/(n_markers-1))
					return true;
			}
			return false;
		}
	}
	else
	{
		return false; // == 0 means no marker
	}
	return true;
}

/* [FIX PP-F1c] pen colour of a marker (per point colour or the plot colour). */
template<class PlotDataT>
COLORREF	CPlotDataMarkerImpl<PlotDataT>::GetMarkerPenColor(int whichPoint)
{
	PlotDataT* pT = static_cast<PlotDataT*>(this);
	if(pT->IsColorPtByPt() && pT->GetPointColors().size() == pT->GetData().size())
		return pT->GetPointColors()[whichPoint];
	return pT->GetPlotColor();
}

/* [FIX PP-F1c] fill colour of a marker. */
template<class PlotDataT>
COLORREF	CPlotDataMarkerImpl<PlotDataT>::GetMarkerFillColor(int whichPoint)
{
	PlotDataT* pT = static_cast<PlotDataT*>(this);
	if(pT->IsColorPtByPt() && pT->GetPointColors().size() == pT->GetData().size())
		return pT->GetPointColors()[whichPoint];
	if(this->m_bMarkerFillOtherColor)
		return this->m_crMarkerFillColor;
	if(this->m_bMarkerFillBkgndColor)
		return pT->GetPlot()->GetBkgndColor();
	COLORREF markerfillcolor = pT->GetPlotColor();
	if(this->m_bMarkerFillOptimalColor)
		markerfillcolor = ReverseColor(markerfillcolor);
	return markerfillcolor;
}

/* [FIX PP-F1c] the edge width used by the marker pen. */
template<class PlotDataT>
int	CPlotDataMarkerImpl<PlotDataT>::GetMarkerEdgeSize()
{
	int edgeSize = this->m_nMarkerEdgeSize;
	if(this->m_nMarkerType == kXYMarkerStar || this->m_nMarkerType == kXYMarkerX || this->m_nMarkerType == kXYMarkerCross)
		edgeSize = 1;
	return edgeSize;
}

/* [FIX PP-F1c] the actual marker drawing.  When hPen/hBrush are supplied they
   are already selected into hDC and they belong to the caller. */
template<class PlotDataT>
void	CPlotDataMarkerImpl<PlotDataT>::DrawSingleMarkerEx( HDC hDC, POINT point, int whichPoint, HPEN hPenIn, HBRUSH hBrushIn )
{
	PlotDataT* pT = static_cast<PlotDataT*>(this);

	HBRUSH		hBrush, hOldBrush;
	RECT		rect;
	HPEN		hPen, hOldPen;
	POINT		startPoint, startLocation;

	bool	bOwnGDI = (hPenIn == NULL); /* [FIX PP-F1c] */

	if(this->m_nMarkerType == kXYMarkerImage)
	{
		if(!this->m_hMarkerImage)return;

		SIZE bitmapSize = GetBitmapSize(this->m_hMarkerImage);
		RECT bitmapRect;
		bitmapRect.left = point.x - bitmapSize.cx/2;
		bitmapRect.right = bitmapRect.left + bitmapSize.cx;
		bitmapRect.top = point.y - bitmapSize.cy/2;
		bitmapRect.bottom = bitmapRect.top + bitmapSize.cy;

		HRGN hImgRgn = 0;
		if(this->m_bMarkerImageRound)
		{
			hImgRgn = CreateEllipticRgn(bitmapRect.left, bitmapRect.top, bitmapRect.right, bitmapRect.bottom);
			SelectClipRgn(hDC, hImgRgn);
		}

		HDC hMemDC = CreateCompatibleDC(hDC);
		HGDIOBJ hOldBm = SelectObject(hMemDC, this->m_hMarkerImage); /* [FIX PD-A-09] */
		if(RBD3D11P3BlitBitmap(hDC, bitmapRect.left, bitmapRect.top, this->m_hMarkerImage))return;  /* [DX-FULLSWAP-P3-probe] */
		BitBlt(hDC, bitmapRect.left, bitmapRect.top, bitmapSize.cx, bitmapSize.cy, hMemDC, 0, 0, SRCCOPY);
		SelectObject(hMemDC, hOldBm); /* [FIX PD-A-09] restore before DeleteDC */
		DeleteDC(hMemDC);

		if(this->m_bMarkerImageRound)
		{
			SelectClipRgn(hDC, 0);
			DeleteObject(hImgRgn);
		}
		
		return;
	}

	GetCurrentPositionEx(hDC,&startLocation);
	
	int edgeSize = GetMarkerEdgeSize(); /* [FIX PP-F1d] */

	if(bOwnGDI)
	{
		hPen=CreatePen( PS_SOLID, edgeSize, GetMarkerPenColor(whichPoint) ); /* [FIX PP-F1d] */
		hOldPen = (HPEN)SelectObject( hDC,hPen );
	}
	else
	{
		hPen = hPenIn;
		hOldPen = NULL;
	}

	SetRect( &rect, point.x - this->m_nMarkerSize, point.y -this->m_nMarkerSize,	point.x + this->m_nMarkerSize, point.y + this->m_nMarkerSize );

	COLORREF markerfillcolor = GetMarkerFillColor(whichPoint); /* [FIX PP-F1d] */

	if(bOwnGDI)
	{
		//hBrush=CreateSolidBrush( m_vpXYDataInfo[whichDataSet]->crPlotColor );
		hBrush=CreateSolidBrush( markerfillcolor );
		hOldBrush = (HBRUSH)SelectObject( hDC,hBrush );
	}
	else
	{
		hBrush = hBrushIn;
		hOldBrush = NULL;
	}

	BeginPath(hDC);

	double s2=sqrt(2.0);
	double offset;
	switch( this->m_nMarkerType )
	{
	case kXYMarkerNone:
		break; /* [FIX PD-A-03] fall through to GDI cleanup instead of return */
	case kXYMarkerCircle:
		// the size is the radius
		Arc( hDC, rect.left,rect.top,rect.right,rect.bottom, point.x, point.y, point.x, point.y );
		break;
	case kXYMarkerSquareUpright:
		//MyFrameRect( pDC, rect );
		MoveToEx(hDC,rect.left,rect.top,NULL);
		LineTo(hDC,rect.right,rect.top);
		LineTo(hDC,rect.right,rect.bottom);
		LineTo(hDC,rect.left,rect.bottom);
		LineTo(hDC,rect.left,rect.top);
		break;
	case kXYMarkerSquareOblique:
		offset=ceil(this->m_nMarkerSize*s2);
		startPoint.x = point.x - (long)offset;
		startPoint.y = point.y;
		MoveToEx( hDC, startPoint.x, startPoint.y, NULL );
		startPoint.x += (long)offset;
		startPoint.y += (long)offset;
		LineTo( hDC, startPoint.x, startPoint.y );
		startPoint.x += (long)offset;
		startPoint.y -= (long)offset;
		LineTo( hDC, startPoint.x, startPoint.y );
		startPoint.x -= (long)offset;
		startPoint.y -= (long)offset;
		LineTo( hDC, startPoint.x, startPoint.y );
		startPoint.x -= (long)offset;
		startPoint.y += (long)offset;
		LineTo( hDC, startPoint.x, startPoint.y );
		MoveToEx( hDC, point.x, point.y, NULL );
		break;
	case kXYMarkerTriangleLeft:
		// Need to update this to actually center correctly using
		// the triangle's geometry
		offset=this->m_nMarkerSize;
		startPoint.x = point.x;// - (long)offset;
		startPoint.y = point.y ;
		MoveToEx( hDC, startPoint.x, startPoint.y, NULL );
		//startPoint.Offset( 2 *offset,  offset );
		startPoint.x += 2*(long)offset;
		startPoint.y -= (long)offset;
		LineTo( hDC, startPoint.x, startPoint.y );
		//startPoint.Offset( 0, -2*offset );
		startPoint.y += 2*(long)offset;
		LineTo( hDC, startPoint.x, startPoint.y );
		//startPoint.Offset( -2 *offset,  offset );
		startPoint.x -= 2*(long)offset;
		startPoint.y -= (long)offset;
		LineTo( hDC, startPoint.x, startPoint.y );
		MoveToEx( hDC, point.x, point.y, NULL );
		break;
	case kXYMarkerTriangleRight:
		// Need to update this to actually center correctly using
		// the triangle's geometry
		offset=this->m_nMarkerSize;
		startPoint.x = point.x;// + (long)offset;
		startPoint.y = point.y ;
		MoveToEx( hDC, startPoint.x, startPoint.y, NULL );
		//startPoint.Offset( -2 *offset,  offset );
		startPoint.x -= 2*(long)offset;
		startPoint.y -= (long)offset;
		LineTo( hDC, startPoint.x, startPoint.y );
		//startPoint.Offset( 0, -2*offset );
		startPoint.y += 2*(long)offset;
		LineTo( hDC, startPoint.x, startPoint.y );
		//startPoint.Offset( 2 *offset,  offset );
		startPoint.x += 2*(long)offset;
		startPoint.y -= (long)offset;
		LineTo( hDC, startPoint.x, startPoint.y );
		MoveToEx( hDC, point.x, point.y, NULL );
		break;
	case kXYMarkerTriangleUp:
		// Need to update this to actually center correctly using
		// the triangle's geometry
		offset=this->m_nMarkerSize;
		startPoint.x = point.x;
		startPoint.y = point.y;// - (long)offset;
		MoveToEx( hDC, startPoint.x, startPoint.y, NULL );
		//startPoint.Offset( offset, -2 * offset );
		startPoint.x += (long)offset;
		startPoint.y += 2*(long)offset;
		LineTo( hDC, startPoint.x, startPoint.y );
		//startPoint.Offset( -2*offset, 0 );
		startPoint.x -= 2*(long)offset;
		LineTo( hDC, startPoint.x, startPoint.y );
		//startPoint.Offset( offset, 2 * offset );
		startPoint.x += (long)offset;
		startPoint.y -= 2*(long)offset;
		LineTo( hDC, startPoint.x, startPoint.y );
		MoveToEx( hDC, point.x, point.y, NULL );
		break;
	case kXYMarkerTriangleDown:
		// Need to update this to actually center correctly using
		// the triangle's geometry
		offset=this->m_nMarkerSize;
		startPoint.x = point.x;
		startPoint.y = point.y;// + (long)offset;
		MoveToEx( hDC, startPoint.x, startPoint.y, NULL );
		//startPoint.Offset( offset, 2 * offset );
		startPoint.x += (long)offset;
		startPoint.y -= 2*(long)offset;
		LineTo( hDC, startPoint.x, startPoint.y );
		//startPoint.Offset( -2*offset, 0 );
		startPoint.x -= 2*(long)offset;
		LineTo( hDC, startPoint.x, startPoint.y );
		//startPoint.Offset( offset, -2 * offset );
		startPoint.x += (long)offset;
		startPoint.y += 2*(long)offset;
		LineTo( hDC, startPoint.x, startPoint.y );
		MoveToEx( hDC, point.x, point.y, NULL );
		break;
	case kXYMarkerX:
		offset=this->m_nMarkerSize;
		startPoint.x = point.x - (long)offset;
		startPoint.y = point.y + (long)offset;
		MoveToEx( hDC, startPoint.x, startPoint.y, NULL );
		//startPoint.Offset( 2*offset, 2*offset );
		startPoint.x += 2*(long)offset;
		startPoint.y -= 2*(long)offset;
		LineTo( hDC, startPoint.x, startPoint.y );
		//startPoint.Offset( -2*offset, 0 );
		startPoint.x -= 2*(long)offset;
		MoveToEx( hDC, startPoint.x, startPoint.y, NULL );
		//startPoint.Offset( 2*offset, -2*offset );
		startPoint.x += 2*(long)offset;
		startPoint.y += 2*(long)offset;
		LineTo( hDC, startPoint.x, startPoint.y );
		// Move back to beginning
		MoveToEx( hDC, point.x, point.y, NULL );
		break;
	case kXYMarkerCross:
		offset=this->m_nMarkerSize;
		startPoint.x = point.x - (long)offset;
		startPoint.y = point.y;
		MoveToEx( hDC, startPoint.x, startPoint.y, NULL );
		//startPoint.Offset( 2*offset, 2*offset );
		startPoint.x += 2*(long)offset;
		LineTo( hDC, startPoint.x, startPoint.y );
		//startPoint.Offset( -2*offset, 0 );
		startPoint.x = point.x;
		startPoint.y = point.y - (long)offset;
		MoveToEx( hDC, startPoint.x, startPoint.y, NULL );
		//startPoint.Offset( 2*offset, -2*offset );
		startPoint.y += 2*(long)offset;
		LineTo( hDC, startPoint.x, startPoint.y );
		// Move back to beginning
		MoveToEx( hDC, point.x, point.y, NULL );
		break;
	case kXYMarkerBar:
		int dx, dy, de;
		if(this->m_bMarkerBarVertical)
		{
			dx = this->m_nMarkerBarHWidth*this->m_nMarkerSize;
			dy = this->m_nMarkerBarHHeight*this->m_nMarkerSize;
			de = this->m_nMarkerBarExtLen*this->m_nMarkerSize;
			MoveToEx(hDC, point.x - dx, point.y - dy - de, NULL);
			LineTo(hDC, point.x + dx, point.y - dy - de);
			MoveToEx(hDC, point.x, point.y - dy - de, NULL);
			LineTo(hDC, point.x, point.y -dy);
			MoveToEx(hDC, point.x - dx, point.y + dy + de, NULL);
			LineTo(hDC, point.x + dx, point.y + dy + de);
			MoveToEx(hDC, point.x, point.y + dy + de, NULL);
			LineTo(hDC, point.x, point.y + dy);
			
			MoveToEx(hDC, point.x - dx, point.y - dy, NULL);
			LineTo(hDC, point.x + dx, point.y - dy);
			LineTo(hDC, point.x + dx, point.y + dy);
			LineTo(hDC, point.x - dx, point.y + dy);
			LineTo(hDC, point.x - dx, point.y - dy);
		}
		else
		{
			dx = this->m_nMarkerBarHHeight*this->m_nMarkerSize;
			dy = this->m_nMarkerBarHWidth*this->m_nMarkerSize;
			de = this->m_nMarkerBarExtLen*this->m_nMarkerSize;
			MoveToEx(hDC, point.x - dx - de, point.y - dy, NULL);
			LineTo(hDC, point.x - dx - de , point.y + dy);
			MoveToEx(hDC, point.x - dx - de, point.y, NULL);
			LineTo(hDC, point.x - dx, point.y);
			MoveToEx(hDC, point.x + dx + de, point.y - dy, NULL);
			LineTo(hDC, point.x + dx + de, point.y + dy);
			MoveToEx(hDC, point.x + dx + de, point.y, NULL);
			LineTo(hDC, point.x + dx, point.y);
			
			MoveToEx(hDC, point.x - dx, point.y - dy, NULL);
			LineTo(hDC, point.x + dx, point.y - dy);
			LineTo(hDC, point.x + dx, point.y + dy);
			LineTo(hDC, point.x - dx, point.y + dy);
			LineTo(hDC, point.x - dx, point.y - dy);
		}
		break;
	case kXYMarkerDot:
		offset=this->m_nMarkerSize/5;
		startPoint.x = point.x - (long)offset;
		startPoint.y = point.y;
		MoveToEx( hDC, startPoint.x, startPoint.y, NULL );
		//startPoint.Offset(offset,offset);
		startPoint.x += (long)offset;
		startPoint.y -= (long)offset;
		LineTo( hDC, startPoint.x, startPoint.y );
		//startPoint.Offset(offset,-offset);
		startPoint.x += (long)offset;
		startPoint.y += (long)offset;
		LineTo( hDC, startPoint.x, startPoint.y );
		//startPoint.Offset(-offset,-offset);
		startPoint.x -= (long)offset;
		startPoint.y += (long)offset;
		LineTo( hDC, startPoint.x, startPoint.y );
		//startPoint.Offset(-offset,+offset);
		startPoint.x -= (long)offset;
		startPoint.y -= (long)offset;
		LineTo( hDC, startPoint.x, startPoint.y );
		// Move back to beginning
		MoveToEx( hDC, point.x, point.y, NULL );
		break;
	case kXYMarkerStar:
		offset=this->m_nMarkerSize/1.4;
		startPoint.x = point.x - (long)offset;
		startPoint.y = point.y + (long)offset;
		MoveToEx( hDC, startPoint.x, startPoint.y, NULL );
		//startPoint.Offset( 2*offset, 2*offset );
		startPoint.x += 2*(long)offset;
		startPoint.y -= 2*(long)offset;
		LineTo( hDC, startPoint.x, startPoint.y );
		//startPoint.Offset( -2*offset, 0 );
		startPoint.x -= 2*(long)offset;
		MoveToEx( hDC, startPoint.x, startPoint.y, NULL );
		//startPoint.Offset( 2*offset, -2*offset );
		startPoint.x += 2*(long)offset;
		startPoint.y += 2*(long)offset;
		LineTo( hDC, startPoint.x, startPoint.y );
		// Move back to beginning
		MoveToEx( hDC, point.x, point.y, NULL );

		offset=this->m_nMarkerSize;
		startPoint.x = point.x - (long)offset;
		startPoint.y = point.y;
		MoveToEx( hDC, startPoint.x, startPoint.y, NULL );
		//startPoint.Offset( 2*offset, 2*offset );
		startPoint.x += 2*(long)offset;
		LineTo( hDC, startPoint.x, startPoint.y );
		//startPoint.Offset( -2*offset, 0 );
		startPoint.x = point.x;
		startPoint.y = point.y - (long)offset;
		MoveToEx( hDC, startPoint.x, startPoint.y, NULL );
		//startPoint.Offset( 2*offset, -2*offset );
		startPoint.y += 2*(long)offset;
		LineTo( hDC, startPoint.x, startPoint.y );
		// Move back to beginning
		MoveToEx( hDC, point.x, point.y, NULL );

		break;
	}

	EndPath(hDC);

	if( this->m_bMarkerFill )
	{
// 		HRGN hFillRgn = PathToRegion(hDC);
// 		MyDrawFill(hDC, hFillRgn, markerfillcolor, m_nMarkerFillAlpha);
// 		DeleteObject(hFillRgn);

		if(this->m_nMarkerFillAlpha == 255)
		{
			// GDI+ not needed
			StrokeAndFillPath(hDC);
		}
		else
		{
			MyDrawFill(hDC, markerfillcolor, this->m_nMarkerFillAlpha);
		}

	}
	else
	{
		StrokePath(hDC);
	}

	MoveToEx( hDC, startLocation.x, startLocation.y, NULL );
	if(bOwnGDI) /* [FIX PP-F1e] a shared pen/brush belongs to the caller */
	{
		SelectObject( hDC,hOldPen );
		DeleteObject(hPen);
		SelectObject( hDC,hOldBrush );
		DeleteObject(hBrush);
	}
}

Declare_Namespace_End