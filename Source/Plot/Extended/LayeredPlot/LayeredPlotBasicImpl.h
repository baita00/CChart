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

#include "../../Basic/XYPlotImpl.h"
#include "ShareXHandler.h"
#include "ShareXReactStatus.h"
#include "LayeredPlot.h"
#include "PlotLayerImpl.h"
#include "../../Basic/PlotUtility.h"
#include "../../Basic/MyMemDC.h"

namespace NsCChart{
	
	extern void	MyDefScreen( void *plot, HDC hDC, const RECT &plotRect, void *pPara );
	
}

Declare_Namespace_CChart

template<class PlotLayerImplIT>
class CLayeredPlotBasicImpl :	public CLayeredPlot<PlotLayerImplIT>,
								public CPlotImpl,
								public CLegendImpl<CLayeredPlotBasicImpl<PlotLayerImplIT> >
{
public:
	CLayeredPlotBasicImpl();
	virtual ~CLayeredPlotBasicImpl();

	//void		CopySettings(const CLayeredPlotBasicImpl<PlotLayerImplIT> *src);
	//void		CopyAll(const CLayeredPlotBasicImpl<PlotLayerImplIT> *src);
	DECLARE_SETTING_FUNCS(CLayeredPlotBasicImpl<PlotLayerImplIT>);
	DECLARE_MYSERIAL(CLayeredPlotBasicImpl<PlotLayerImplIT>);

	bool		IsEmpty();
	bool		NeedDrawing();

	int			AddCurve(double *pX, double *pY, int nLen, int nLayerIdx);
	int			AddPoint( double x, double y, int nWhich, int nLayerIdx );

	virtual	void	GetPlotRange( double xRange[2], double yRange[2] )=0;
	virtual	bool	IsRangeUpdateNeeded();
	virtual	void	GetDataRange1D( int whichDim, double *range );
	virtual	void	GetPlotRange1D( int whichDim, double *range );
	void		GetSubPlotRanges();

	int			GetPlotDataCount( void ) const;
	CPlotDataImpl<DataPoint2D>	*GetAbsPlotData( int which );
	int			GetVisiblePlotDataCount();
	int			GetShownPlotDataCount();
	CPlotDataImpl<DataPoint2D>	*GetAbsVisiblePlotData( int which );
	CPlotDataImpl<DataPoint2D>	*GetAbsShownPlotData( int which );

	inline	int			GetPlotDataCountByLevel(int nLevel)
	{
		if(nLevel==0)return GetPlotDataCount();
		else if(nLevel==1)return GetVisiblePlotDataCount();
		else return GetShownPlotDataCount();
	}
	CPlotDataImpl<DataPoint2D>	*GetAbsPlotDataByLevel(int nIndex, int nLevel)
	{
		if(nLevel==0)return GetAbsPlotData(nIndex);
		else if(nLevel==1)return GetAbsVisiblePlotData(nIndex);
		else return GetAbsShownPlotData(nIndex);
	}

	int				GetMaxPlotDataLength()
	{
		int nPlots = GetPlotCount();
		int maxlen=0, len;;
		for( int i=0; i<nPlots; ++i)
		{
			len = GetSubPlot(i)->GetMaxPlotDataLength();
			if(len>maxlen)maxlen = len;
		}
		return maxlen;
	}

	CAxisImpl	*AddAxis( int nLayerIdx, int location );
	CAxisImpl	*GetAxis( int nLayerIdx, int location );

public:
	virtual	void		FinalDraw( HDC hDC, const RECT &destRect );

protected:
	virtual	void		DrawBasic( HDC hDC, const RECT &destRect )=0;

public:
	virtual	CPlotData<DataPoint2D>	*GetPlotDataByTitle( tstring title );
	void		DeleteAllData();
	double		GetValueFromX(double x, int which, int nIndex);

	virtual const	tstring		&GetAbsDataTitle( int which );
	virtual const	tstring		&GetAbsDataAppendix( int which );

	virtual const	tstring		&GetAbsVisibleDataTitle( int which );
	virtual const	tstring		&GetAbsVisibleDataAppendix( int which );

	virtual const	tstring		&GetAbsShownDataTitle( int which );
	virtual const	tstring		&GetAbsShownDataAppendix( int which );

	virtual	bool		IsDatalessPlot(){return false;};
	inline	int			GetMaxMarkerSize(){return 0;}

public:	
	virtual	void		SetLRAxis();
	virtual	SIZE		GetAxisSize( HDC hDC, int location )=0;
	virtual	SIZE		GetAxisPaddingSize( HDC hDC , int location )=0;
//	virtual	RECT		GetPlotRect( HDC hDC, const RECT &clientRect)=0;

	RECT		AddtionalPlotRectAdjust(HDC hDC, const RECT &plotRect);

public:
	int			GetLocalIdx(int which, int &idxOfLayer, int &idxInLayer);
	int			GetLocalIdxVisible(int which, int &idxOfLayer, int &idxInLayer);
	int			GetLocalIdxShown(int which, int &idxOfLayer, int &idxInLayer);

	int			GetLocalIdxByLevel(int which, int &idxOfLayer, int &idxInLayer, int nLevel)
	{
		if(nLevel==0)return GetLocalIdx(which, idxOfLayer, idxInLayer);
		else if(nLevel==1)return GetLocalIdxVisible(which, idxOfLayer, idxInLayer);
		else return GetLocalIdxShown(which, idxOfLayer, idxInLayer);
	}

	virtual	int			RegionIdentify(HDC hDC,POINT point)=0;

public:
	bool		IsPlotDataLighted();
	bool		IsPlotDataSelected();
	void		UnlightAllPlotData();
	void		SelectAllPlotData(bool bSel);
	
	bool		IsAxisLighted();
	void		UnlightAllAxis();
	bool		IsAxisSelected();
	void		UnselectAllAxis();

	int			GetIndexOfLightedAxis(int &idxOfLayer, int &idxInLayer);
	int			GetIndexOfSelectedAxis(int &idxOfLayer, int &idxInLayer);
	int			GetIndexOfLightedPlotData(int &idxOfLayer, int &idxInLayer);
	int			GetIndexOfSelectedPlotData(int &idxOfLayer, int &idxInLayer);
	int			GetIndexOfFirstVisibleAxis(int &idxOfLayer, int &idxInLayer);
	int			GetIndexOfLastVisibleAxis(int &idxOfLayer, int &idxInLayer);
	int			GetIndexOfFirstVisiblePlotData(int &idxOfLayer, int &idxInLayer);
	int			GetIndexOfLastVisiblePlotData(int &idxOfLayer, int &idxInLayer);
	int			GetIndexOfNextVisibleAxis(int &idxOfLayer, int &idxInLayer);
	int			GetIndexOfPrevVisibleAxis(int &idxOfLayer, int &idxInLayer);
	int			GetIndexOfNextVisiblePlotData(int &idxOfLayer, int &idxInLayer);
	int			GetIndexOfPrevVisiblePlotData(int &idxOfLayer, int &idxInLayer);

	bool		SelectAxis(int &idxOfLayer, int &idxInLayer, bool bSel);
	bool		SelectPlotData(int &idxOfLayer, int &idxInLayer, bool bSel);
	
	int			LightByPoint( HDC hDC, POINT point, int &idxOfLayer, int &idxInLayer );
	int			SelectByPoint( HDC hDC, POINT point, int &idxOfLayer, int &idxInLayer );
	
	int			GetNearestPlotData( HDC hDC, POINT point, int &idxOfLayer, int &idxInLayer );
		
	virtual	RECT		GetLayerAxisRect( int idxOfLayer, int location, HDC hDC, const RECT &plotRect )=0;
	virtual	int			GetIdxOfLayerByPointInAxisRegion( HDC hDC, const RECT &plotRect, POINT point )=0;

	bool		IsReactData(){return this->m_bReactData;}
	void		SetReactData(bool react){this->m_bReactData = react;}

public:
	void		SetColor(tstring name, COLORREF color);
	void		SetLineStyle(tstring name, int style);
	void		SetLineSize(tstring name, int size);

public:
	bool		CheckLogSafety();
	bool		CheckLogSafety(bool bX);

	int			GetAxesCount( );
	int			GetVisibleAxisCount();
protected:
	int			m_nTopLayer;
	bool		m_bReactData;
public:
	int			GetTop(){return this->m_nTopLayer;}
	void		SetTop(int nToyLayer){this->m_nTopLayer = nToyLayer;}
};

template<class PlotLayerImplIT>
CLayeredPlotBasicImpl<PlotLayerImplIT>::CLayeredPlotBasicImpl()
{
	CAxisImpl *axis;
	axis = CPlotImpl::AddAxis(kLocationBottom);

	this->m_nTopLayer = -1;
	this->m_bReactData = true;

	this->m_fcnDefScreen = MyDefScreen;
}

template<class PlotLayerImplIT>
CLayeredPlotBasicImpl<PlotLayerImplIT>::~CLayeredPlotBasicImpl()
{
	//ClearLayers();
}

template<class PlotLayerImplIT>
void	CLayeredPlotBasicImpl<PlotLayerImplIT>::CopySettings(const CLayeredPlotBasicImpl<PlotLayerImplIT> *src)
{
	CLayeredPlot<PlotLayerImplIT>::CopySettings(src);
	CPlotImpl::CopySettings(src);
	CLegendImpl<CLayeredPlotBasicImpl<PlotLayerImplIT> >::CopySettings(src);
	DECLARE_MEMBER_SET(TopLayer, n);
	DECLARE_MEMBER_SET(ReactData, b);
}

template<class PlotLayerImplIT>
void	CLayeredPlotBasicImpl<PlotLayerImplIT>::CopyAll(const CLayeredPlotBasicImpl<PlotLayerImplIT> *src)
{
	CLayeredPlot<PlotLayerImplIT>::CopyAll(src);
	CPlotImpl::CopyAll(src);
	CLegendImpl<CLayeredPlotBasicImpl<PlotLayerImplIT> >::CopyAll(src);
	DECLARE_MEMBER_SET(TopLayer, n);
	DECLARE_MEMBER_SET(ReactData, b);
}

template<class PlotLayerImplIT>
void	CLayeredPlotBasicImpl<PlotLayerImplIT>::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForLayerdPlotBasicImpl);

	CLayeredPlot<PlotLayerImplIT>::Serialize(ar);
	CPlotImpl::Serialize(ar);
	CLegendImpl<CLayeredPlotBasicImpl<PlotLayerImplIT> >::Serialize(ar);
	DECLARE_SERIAL_MEMBER(TopLayer, n);
	DECLARE_SERIAL_MEMBER(ReactData, b);
}

template<class PlotLayerImplIT>
bool	CLayeredPlotBasicImpl<PlotLayerImplIT>::IsEmpty()
{
	if(this->m_vpLayers.size()<=0)return true;
	for(int i=0;i<(int)this->m_vpLayers.size();++i)
	{
		if(!this->m_vpLayers[i]->IsEmpty())return false;
	}
	return true;
}

template<class PlotLayerImplIT>
bool	CLayeredPlotBasicImpl<PlotLayerImplIT>::NeedDrawing()
{
	if(IsEmpty())return false;
	for(int i=0;i<(int)this->m_vpLayers.size();++i)
	{
		if(this->m_vpLayers[i]->NeedDrawing())return true;
	}
	return false;
}

template<class PlotLayerImplIT>
CAxisImpl*	CLayeredPlotBasicImpl<PlotLayerImplIT>::AddAxis( int nLayerIdx, int location )
{
	if( nLayerIdx<0 || nLayerIdx>=this->GetLayerCount() )return NULL;
	return ((CPlotLayerImplI *)this->m_vpLayers[nLayerIdx])->AddAxis( location );
}

template<class PlotLayerImplIT>
CAxisImpl*	CLayeredPlotBasicImpl<PlotLayerImplIT>::GetAxis( int nLayerIdx, int location )
{
	if( nLayerIdx<0 || nLayerIdx>=this->GetLayerCount() )return NULL;
	return ((CPlotLayerImplI *)this->m_vpLayers[nLayerIdx])->GetAxis( location );
}

template<class PlotLayerImplIT>
int		CLayeredPlotBasicImpl<PlotLayerImplIT>::GetLocalIdx(int which, int &idxOfLayer, int &idxInLayer)
{
	if(which<0 || which>=GetPlotDataCount())
	{
		idxOfLayer=-1;
		idxInLayer=-1;
		return -1;
	}
	int count=0,cntOfLayer,dataID;
	for(int i=0;i<GetLayerCount();++i)
	{
		cntOfLayer=this->m_vpLayers[i]->GetPlotDataCount();
		if(count<=which && count+cntOfLayer>which)
		{
			idxOfLayer=i;
			idxInLayer=which-count;
			dataID=((CPlotLayerImplI *)this->m_vpLayers[idxOfLayer])->GetDataID(idxInLayer);
			return dataID;
		}
		count+=cntOfLayer;
	}
	return -1;
}

template<class PlotLayerImplIT>
int		CLayeredPlotBasicImpl<PlotLayerImplIT>::GetLocalIdxVisible(int which, int &idxOfLayer, int &idxInLayer)
{
	if(which<0 || which>=GetVisiblePlotDataCount())
	{
		idxOfLayer=-1;
		idxInLayer=-1;
		return -1;
	}
	int count=0,cntOfLayer,dataID;
	for(int i=0;i<GetLayerCount();++i)
	{
		cntOfLayer=this->m_vpLayers[i]->GetVisiblePlotDataCount();
		if(count<=which && count+cntOfLayer>which)
		{
			idxOfLayer=i;
			idxInLayer=which-count;
			idxInLayer = ((CPlotLayerImplI *)this->m_vpLayers[idxOfLayer])->GetIndexFromVisible(idxInLayer);
			dataID=((CPlotLayerImplI *)this->m_vpLayers[idxOfLayer])->GetDataID(idxInLayer);
			return dataID;
		}
		count+=cntOfLayer;
	}
	return -1;
}

template<class PlotLayerImplIT>
int		CLayeredPlotBasicImpl<PlotLayerImplIT>::GetLocalIdxShown(int which, int &idxOfLayer, int &idxInLayer)
{
	if(which<0 || which>=GetShownPlotDataCount())
	{
		idxOfLayer=-1;
		idxInLayer=-1;
		return -1;
	}
	int count=0,cntOfLayer,dataID;
	for(int i=0;i<GetLayerCount();++i)
	{
		cntOfLayer=this->m_vpLayers[i]->GetShownPlotDataCount();
		if(count<=which && count+cntOfLayer>which)
		{
			idxOfLayer=i;
			idxInLayer=which-count;
			idxInLayer = ((CPlotLayerImplI *)this->m_vpLayers[idxOfLayer])->GetIndexFromShown(idxInLayer);
			dataID=((CPlotLayerImplI *)this->m_vpLayers[idxOfLayer])->GetDataID(idxInLayer);
			return dataID;
		}
		count+=cntOfLayer;
	}
	return -1;
}

template<class PlotLayerImplIT>
int		CLayeredPlotBasicImpl<PlotLayerImplIT>::GetPlotDataCount( void ) const
{
	int count = 0;
	for(int i=0; i<(int)this->m_vpLayers.size(); ++i)
	{
		count+=this->m_vpLayers[i]->GetPlotDataCount();
	}
	return count;
}

template<class PlotLayerImplIT>
CPlotDataImpl<DataPoint2D>	*CLayeredPlotBasicImpl<PlotLayerImplIT>::GetAbsPlotData( int which )
{
	if(which<0 || which>=GetPlotDataCount())return NULL; //[FIX Y5]
	int count = 0, cnt0=0;
	for(int i=0; i<(int)this->m_vpLayers.size(); ++i)
	{
		count+=this->m_vpLayers[i]->GetPlotDataCount();
		if(which>=cnt0 && which<count)
		{
			return this->m_vpLayers[i]->GetAbsPlotData(which-cnt0);
		}
		cnt0+=this->m_vpLayers[i]->GetPlotDataCount();
	}
	return NULL;
}

template<class PlotLayerImplIT>
int		CLayeredPlotBasicImpl<PlotLayerImplIT>::GetVisiblePlotDataCount(  )
{
	int count = 0;
	for(int i=0; i<(int)this->m_vpLayers.size(); ++i)
	{
		count+=this->m_vpLayers[i]->GetVisiblePlotDataCount();
	}
	return count;
}

template<class PlotLayerImplIT>
int		CLayeredPlotBasicImpl<PlotLayerImplIT>::GetShownPlotDataCount(  )
{
	int count = 0;
	for(int i=0; i<(int)this->m_vpLayers.size(); ++i)
	{
		count+=this->m_vpLayers[i]->GetShownPlotDataCount();
	}
	return count;
}

template<class PlotLayerImplIT>
CPlotDataImpl<DataPoint2D>	*CLayeredPlotBasicImpl<PlotLayerImplIT>::GetAbsVisiblePlotData( int which )
{
	if(which<0 || which>=GetVisiblePlotDataCount())return NULL; //[FIX Y5]
	int count = 0, cnt0=0;
	for(int i=0; i<(int)this->m_vpLayers.size(); ++i)
	{
		count+=this->m_vpLayers[i]->GetVisiblePlotDataCount();
		if(which>=cnt0 && which<count)
		{
			return this->m_vpLayers[i]->GetAbsVisiblePlotData(which-cnt0);
		}
		cnt0+=this->m_vpLayers[i]->GetVisiblePlotDataCount();
	}
	return NULL;
}

template<class PlotLayerImplIT>
CPlotDataImpl<DataPoint2D>	*CLayeredPlotBasicImpl<PlotLayerImplIT>::GetAbsShownPlotData( int which )
{
	if(which<0 || which>=GetShownPlotDataCount())return NULL; //[FIX Y5]
	int count = 0, cnt0=0;
	for(int i=0; i<(int)this->m_vpLayers.size(); ++i)
	{
		count+=this->m_vpLayers[i]->GetShownPlotDataCount();
		if(which>=cnt0 && which<count)
		{
			return this->m_vpLayers[i]->GetAbsShownPlotData(which-cnt0);
		}
		cnt0+=this->m_vpLayers[i]->GetShownPlotDataCount();
	}
	return NULL;
}

template<class PlotLayerImplIT>
void	CLayeredPlotBasicImpl<PlotLayerImplIT>::SetColor(tstring name, COLORREF color)
{
	int i, j;
	for(j=0; j<GetLayerCount(); ++j)
	{
		for(i=0; i<GetLayer(j)->GetPlotDataCount(); ++i)
		{
			if(GetLayer(j)->GetAbsDataTitle(i)==name)
			{
				GetLayer(j)->SetDataColor(GetLayer(j)->GetDataID(i), color);
				return;
			}
		}
	}
}

template<class PlotLayerImplIT>
void	CLayeredPlotBasicImpl<PlotLayerImplIT>::SetLineStyle(tstring name, int style)
{
	int i, j;
	for(j=0; j<GetLayerCount(); ++j)
	{
		for(i=0; i<GetLayer(j)->GetPlotDataCount(); ++i)
		{
			if(GetLayer(j)->GetAbsDataTitle(i)==name)
			{
				GetLayer(j)->SetDataLineStyle(GetLayer(j)->GetDataID(i), style);
				return;
			}
		}
	}
}

template<class PlotLayerImplIT>
void	CLayeredPlotBasicImpl<PlotLayerImplIT>::SetLineSize(tstring name, int size)
{
	int i, j;
	for(j=0; j<GetLayerCount(); ++j)
	{
		for(i=0; i<GetLayer(j)->GetPlotDataCount(); ++i)
		{
			if(GetLayer(j)->GetAbsDataTitle(i)==name)
			{
				GetLayer(j)->SetDataLineSize(GetLayer(j)->GetDataID(i), size);
				return;
			}
		}
	}
}

template<class PlotLayerImplIT>
void	CLayeredPlotBasicImpl<PlotLayerImplIT>::GetSubPlotRanges()
{
	double xrng[2],yrng[2];
	
	int i;
	for(i=0;i<(int)this->m_vpLayers.size();++i)
	{
		if(!this->m_vpLayers[i]->NeedDrawing())continue;
		
		if(this->m_vpLayers[i]->IsRangeUpdateNeeded())
		{
			
			this->m_vpLayers[i]->GetPlotRange( xrng, yrng );
			this->m_vpLayers[i]->SetLastPlotRange( xrng, yrng );
		}
	}
}

template<class PlotLayerImplIT>
void	CLayeredPlotBasicImpl<PlotLayerImplIT>::GetDataRange1D( int whichDim, double *range )
{
	double rng[2];
	range[0] = fMaxVal;
	range[1] = -fMaxVal;

	bool bX=(whichDim==0)?true:false;
	
	int i;
	for(i=0;i<(int)this->m_vpLayers.size();++i)
	{
		if(!this->m_vpLayers[i]->NeedDrawing())continue;

		this->m_vpLayers[i]->GetDataRange1D( whichDim, rng );

		if(bX?IsXLogarithm():IsYLogarithm())
		{
			range[0] = min( range[0], log10(rng[0]) );
			range[1] = max( range[1], log10(rng[1]) );
		}
		else
		{
			range[0] = min( range[0], rng[0] );
			range[1] = max( range[1], rng[1] );
		}
	}
}

template<class PlotLayerImplIT>
void	CLayeredPlotBasicImpl<PlotLayerImplIT>::GetPlotRange1D( int whichDim, double *range )
{
	double rng[2];
	range[0] = fMaxVal;
	range[1] = -fMaxVal;
	
	bool bX=(whichDim==0)?true:false;
	
	int i;
	for(i=0;i<(int)this->m_vpLayers.size();++i)
	{
		if(!this->m_vpLayers[i]->NeedDrawing())continue;
		
		this->m_vpLayers[i]->GetPlotRange1D( whichDim, rng );
		
		if(bX?IsXLogarithm():IsYLogarithm())
		{
			range[0] = min( range[0], log10(rng[0]) );
			range[1] = max( range[1], log10(rng[1]) );
		}
		else
		{
			range[0] = min( range[0], rng[0] );
			range[1] = max( range[1], rng[1] );
		}
	}
}

template<class PlotLayerImplIT>
bool	CLayeredPlotBasicImpl<PlotLayerImplIT>::IsRangeUpdateNeeded()
{
	if(CPlotImpl::IsRangeUpdateNeeded())return true;

	int i;
	for(i=0; i<(int)this->m_vpLayers.size(); ++i)
	{
		if(this->m_vpLayers[i]->IsRangeUpdateNeeded())return true;
	}
	return false;
}

template<class PlotLayerImplIT>
int		CLayeredPlotBasicImpl<PlotLayerImplIT>::AddCurve(double *pX, double *pY, int nLen, int nLayerIdx)
{
	if(nLayerIdx < 0 || nLayerIdx >= GetLayerCount() )return -1;
	int dataID = ((CPlotLayerImplI*)this->m_vpLayers[nLayerIdx])->AddCurve(pX,pY,nLen);

	double xRange[2],yRange[2];
	GetPlotRange(xRange,yRange);
	SetLastPlotRange(xRange, yRange);

	return dataID;
}

template<class PlotLayerImplIT>
int		CLayeredPlotBasicImpl<PlotLayerImplIT>::AddPoint( double x, double y, int nWhich, int nLayerIdx )
{
	if(nLayerIdx<0 || nLayerIdx>=GetLayerCount())return -1;

	int dataID = GetLayer(nLayerIdx)->AddPoint(x, y, nWhich);

/*	CAxis *axis = CXYPlotImpl::GetXMainAxis();
	if(axis)
	{
		axis->SetRangeSet(false);
	}
*/
	SetXRangeSet(false);

	double xRange[2],yRange[2];
	GetPlotRange(xRange,yRange);

	return dataID;
}

template<class PlotLayerImplIT>
void	CLayeredPlotBasicImpl<PlotLayerImplIT>::SetLRAxis()
{
	this->ResizePlots(2);
	
	CAxisImpl *axis;
	this->GetLayer(0)->DeleteAxisByLocation(kLocationRight);
	axis = this->GetLayer(0)->AddAxis(kLocationLeft);
	
	this->GetLayer(1)->DeleteAxisByLocation(kLocationLeft);
	axis = this->GetLayer(1)->AddAxis(kLocationRight);
}
/*
template<class PlotLayerImplIT>
SIZE	CLayeredPlotBasicImpl<PlotLayerImplIT>::GetAxisSize( HDC hDC, int location )
{
	SIZE axisSize={0,0};
	SIZE dispSize,paddingSize,maxPaddingSize;
	int i;
	CAxisImpl *axis;
	switch(location)
	{
	case kLocationBottom:
	case kLocationTop:
		axis=GetAxisByLocation(location);
		if(axis)
		{
			dispSize = axis->GetMinDisplaySize( hDC );
			paddingSize = axis->GetPaddingSize( hDC );
			axisSize = dispSize;
			axisSize.cx += (paddingSize.cx+paddingSize.cy);
			axisSize.cy += axis->GetAxisGap();
		}
		break;
	case kLocationLeft:
	case kLocationRight:
		for(i=0;i<GetLayerCount();++i)
		{
			if(!this->m_vpLayers[i]->NeedDrawing())continue;
			SIZE tmp={0,0};
			maxPaddingSize=tmp;
			axis=this->m_vpLayers[i]->GetAxisByLocation(location);
			if(axis)
			{
				dispSize = axis->GetMinDisplaySize( hDC );
				paddingSize = axis->GetPaddingSize( hDC );
				axisSize.cx += dispSize.cx;
				if( dispSize.cy > axisSize.cy ) axisSize.cy = dispSize.cy;
				if( paddingSize.cx > maxPaddingSize.cx ) maxPaddingSize.cx = paddingSize.cx;
				if( paddingSize.cy > maxPaddingSize.cy ) maxPaddingSize.cy = paddingSize.cy;

				axisSize.cx += axis->GetAxisGap();
			}
		}
		axisSize.cy+=(maxPaddingSize.cx+maxPaddingSize.cy);
		break;
	default:
		break;
	}
	return axisSize;
}

template<class PlotLayerImplIT>
SIZE	CLayeredPlotBasicImpl<PlotLayerImplIT>::GetAxisPaddingSize( HDC hDC, int location )
{
	SIZE paddingSize,maxPaddingSize={0,0};
	int i;
	CAxisImpl *axis;
	switch(location)
	{
	case kLocationBottom:
	case kLocationTop:
		axis=GetAxisByLocation(location);
		if(axis)
		{
			maxPaddingSize = axis->GetPaddingSize( hDC );
		}
		break;
	case kLocationLeft:
	case kLocationRight:
		for(i=0;i<GetLayerCount();++i)
		{
			if(!this->m_vpLayers[i]->NeedDrawing())continue;
			axis=this->m_vpLayers[i]->GetAxisByLocation(location);
			if(axis)
			{
				paddingSize = axis->GetPaddingSize( hDC );

				if( paddingSize.cx > maxPaddingSize.cx ) maxPaddingSize.cx = paddingSize.cx;
				if( paddingSize.cy > maxPaddingSize.cy ) maxPaddingSize.cy = paddingSize.cy;
			}
		}
		break;
	default:
		break;
	}
	return maxPaddingSize;
}
*/
/*
template<class PlotLayerImplIT>
RECT	CLayeredPlotBasicImpl<PlotLayerImplIT>::GetPlotRect( HDC hDC, RECT clientRect)
{
	//////////////////////////////////////////////////////////////
	// Get Plot Rect
	int i;

	CAxisImpl *axis;
	
	RECT plotRect=clientRect;
	SIZE sizeRect={0,0},sizeTmp={0,0};
	
	// First title
	plotRect = AdjustByTitle(hDC, plotRect);
	
	// then top axis
	sizeRect = GetAxisSize( hDC, kLocationTop);
	plotRect.top+=sizeRect.cy;
	
	// then bottom axis
	sizeRect = GetAxisSize( hDC, kLocationBottom);
	plotRect.bottom-=sizeRect.cy;
	
	// then left axis
	sizeRect.cx = sizeRect.cy = 0;
	for(i=0;i<(int)this->m_vpLayers.size();++i)
	{
		if(!this->m_vpLayers[i]->NeedDrawing())continue;
		axis = this->m_vpLayers[i]->GetAxisByLocation(kLocationLeft);
		if(axis)
		{
			if(axis->IsVisible())
			{
				sizeTmp=this->m_vpLayers[i]->GetAxisSize( hDC, kLocationLeft );
				sizeRect.cx+=sizeTmp.cx;
			}
		}
		
	}
	plotRect.left+=sizeRect.cx;
	
	// then right axis
	sizeRect.cx = sizeRect.cy = 0;
	for(i=0;i<(int)this->m_vpLayers.size();++i)
	{
		if(!this->m_vpLayers[i]->NeedDrawing())continue;
		axis = this->m_vpLayers[i]->GetAxisByLocation(kLocationRight);
		
		if(axis)
		{
			if(axis->IsVisible())
			{
				sizeTmp=this->m_vpLayers[i]->GetAxisSize( hDC, kLocationRight );
				sizeRect.cx+=sizeTmp.cx;
			}
		}
	}
	plotRect.right-=sizeRect.cx;

	// the right padding size
	SIZE paddingSize;
	bool exist;
	exist = false;
	for(i=0;i<(int)this->m_vpLayers.size();++i)
	{
		if(!this->m_vpLayers[i]->NeedDrawing())continue;
		if( this->m_vpLayers[i]->GetAxisByLocation(kLocationRight) )
		{
			exist = true;
			break;
		}
	}
	if(!exist)
	{
		paddingSize = GetAxisPaddingSize( hDC, kLocationBottom);
		plotRect.right -= paddingSize.cy;
	}
	// the left padding size
	exist = false;
	for(i=0;i<(int)this->m_vpLayers.size();++i)
	{
		if(!this->m_vpLayers[i]->NeedDrawing())continue;
		if( this->m_vpLayers[i]->GetAxisByLocation(kLocationLeft) )
		{
			exist = true;
			break;
		}
	}
	if(!exist)
	{
		paddingSize = GetAxisPaddingSize( hDC, kLocationBottom);
		plotRect.left += paddingSize.cx;
	}
	
	// header and footnote
	plotRect = AdjustPlotSizeForHeadernote(hDC, plotRect);
	plotRect = AdjustPlotSizeForFootnote(hDC, plotRect);
	// legend
	plotRect = AddtionalPlotRectAdjust(hDC, plotRect);
	// Add spacing
	//InflateRect( &plotRect, -10, -10 );
	
	return plotRect;
}
*/
template<class PlotLayerImplIT>
RECT	CLayeredPlotBasicImpl<PlotLayerImplIT>::AddtionalPlotRectAdjust(HDC hDC, const RECT &plotRect)
{
	return CLegendImpl<CLayeredPlotBasicImpl>::AdjustByLegend(hDC, plotRect);
}

template<class PlotLayerImplIT>
void	CLayeredPlotBasicImpl<PlotLayerImplIT>::FinalDraw( HDC hDC, const RECT &destRect )
{
	if(!hDC)
	{
		CGlobal::SetLastError(_TEXT("Drawing HDC is null."));
		return;
	}

	Declare_MemDC(hDC, hdc);

	if(GetLayerCount()==0)
	{
		//DrawBkgnd( hdc);
		DrawDefScreen(hdc, destRect);
		CGlobal::SetLastError(_TEXT("There is no plot layers for drawing."));
		return;
	}
	int i;
	if(this->m_bUniteLayerColor)
	{
		for(i=0; i<GetLayerCount(); ++i)
		{
			this->m_vpLayers[i]->UniteToColor(this->m_pColorTable[i%this->m_nColorsInTable]);
		}
	}

	// Get number of left axis and right axis
	if(IsRangeUpdateNeeded())
	{
		double xRange[2], yRange[2];
		GetPlotRange(xRange,yRange);
		SetLastPlotRange(xRange, yRange);
	}

	DrawBasic(hdc, destRect);
	//if there is no data, doing nothing
	if(!NeedDrawing())
	{
		CGlobal::SetLastError(_TEXT("Do not need drawing now."));
		return;
	}

	// get plot rect
	RECT plotRect=GetPlotRect(hdc,destRect);

	
	// Draw each layer,only draw curve
	for(i=0;i<(int)this->m_vpLayers.size();++i)
	{
		if(!this->m_vpLayers[i]->NeedDrawing())continue;
		this->m_vpLayers[i]->FinalDraw( hdc, plotRect );
		this->m_vpLayers[i]->SetLastClientRect(destRect);
		this->m_vpLayers[i]->SetLastPlotRect(plotRect);
	}

	// Legend should be drawn after the datasets have drawn for the setting of line color etc
	// Draw Legend
	if(IsLegendShow())this->DrawLegend(hdc);

	// Header and footnote
	if(this->m_bHeadernoteShow)
	{
		DrawHeadernote(hdc);
	}
	if(this->m_bFootnoteShow)
	{
		DrawFootnote(hdc);
	}
	
	// User drawing actions
	if(this->m_fcnUserDrawing)
	{
		(*this->m_fcnUserDrawing)(this, hdc, destRect, plotRect, this->m_pParaUserDrawing);
	}

	// User update actions
	if(this->m_fcnUserUpdate)
	{
		(*this->m_fcnUserUpdate)(this, this->m_pParaUserUpdate);
	}
	for(i=0; i<(int)this->m_vFcnUserUpdate.size(); ++i)
	{
		if(this->m_vFcnUserUpdate[i].fcn)
		{
			(*this->m_vFcnUserUpdate[i].fcn)(this, this->m_vFcnUserUpdate[i].pPara);
		}
	}

	SetLastClientRect(destRect);
	SetLastPlotRect(plotRect);
}

template<class PlotLayerImplIT>
CPlotData<DataPoint2D>	*CLayeredPlotBasicImpl<PlotLayerImplIT>::GetPlotDataByTitle( tstring title )
{
	CPlotData<DataPoint2D>	*pDataSet = 0;
	for(int i=0; i<GetLayerCount(); ++i)
	{
		pDataSet = this->GetLayer(i)->GetPlotDataByTitle(title);
		if(pDataSet)return pDataSet;
	}
	return 0;
}

template<class PlotLayerImplIT>
void	CLayeredPlotBasicImpl<PlotLayerImplIT>::DeleteAllData()
{
	for(int i=0; i<GetLayerCount(); ++i)
	{
		GetLayer(i)->DeleteAllData();
	}
}

template<class PlotLayerImplIT>
double	CLayeredPlotBasicImpl<PlotLayerImplIT>::GetValueFromX(double x, int which, int nIndex)
{
	CPlotLayerImplI *pLayer=GetLayer(nIndex);
	if(!pLayer)return 0.0;
	return pLayer->GetValueFromX(x, which);
}

template<class PlotLayerImplIT>
const	tstring		&CLayeredPlotBasicImpl<PlotLayerImplIT>::GetAbsDataTitle( int which )
{
	int dataID, idxOfLayer, idxInlayer;
	dataID = GetLocalIdx(which, idxOfLayer, idxInlayer);
	if(dataID<0)
	{
		return CGlobal::m_strNull;
	}
	else
	{
		return this->GetLayer(idxOfLayer)->GetAbsDataTitle(idxInlayer);
	}
}

template<class PlotLayerImplIT>
const	tstring		&CLayeredPlotBasicImpl<PlotLayerImplIT>::GetAbsDataAppendix( int which )
{
	int dataID, idxOfLayer, idxInlayer;
	dataID = GetLocalIdx(which, idxOfLayer, idxInlayer);
	if(dataID<0)
	{
		return CGlobal::m_strNull;
	}
	else
	{
		return this->GetLayer(idxOfLayer)->GetAbsDataAppendix(idxInlayer);
	}
}

template<class PlotLayerImplIT>
const	tstring		&CLayeredPlotBasicImpl<PlotLayerImplIT>::GetAbsVisibleDataTitle( int which )
{
	int dataID, idxOfLayer, idxInlayer;
	dataID = GetLocalIdxVisible(which, idxOfLayer, idxInlayer);
	if(dataID<0)
	{
		return CGlobal::m_strNull;
	}
	else
	{
		return this->GetLayer(idxOfLayer)->GetAbsDataTitle(idxInlayer);
	}
}

template<class PlotLayerImplIT>
const	tstring		&CLayeredPlotBasicImpl<PlotLayerImplIT>::GetAbsVisibleDataAppendix( int which )
{
	int dataID, idxOfLayer, idxInlayer;
	dataID = GetLocalIdxVisible(which, idxOfLayer, idxInlayer);
	if(dataID<0)
	{
		return CGlobal::m_strNull;
	}
	else
	{
		return this->GetLayer(idxOfLayer)->GetAbsDataAppendix(idxInlayer);
	}
}

template<class PlotLayerImplIT>
const	tstring		&CLayeredPlotBasicImpl<PlotLayerImplIT>::GetAbsShownDataTitle( int which )
{
	int dataID, idxOfLayer, idxInlayer;
	dataID = GetLocalIdxShown(which, idxOfLayer, idxInlayer);
	if(dataID<0)
	{
		return CGlobal::m_strNull;
	}
	else
	{
		return this->GetLayer(idxOfLayer)->GetAbsDataTitle(idxInlayer);
	}
}

template<class PlotLayerImplIT>
const	tstring		&CLayeredPlotBasicImpl<PlotLayerImplIT>::GetAbsShownDataAppendix( int which )
{
	int dataID, idxOfLayer, idxInlayer;
	dataID = GetLocalIdxShown(which, idxOfLayer, idxInlayer);
	if(dataID<0)
	{
		return CGlobal::m_strNull;
	}
	else
	{
		return this->GetLayer(idxOfLayer)->GetAbsDataAppendix(idxInlayer);
	}
}

template<class PlotLayerImplIT>
bool	CLayeredPlotBasicImpl<PlotLayerImplIT>::IsAxisLighted()
{
	if(CPlotImpl::IsAxisLighted())return true;
	
	for(int i=0;i<GetLayerCount();++i)
	{
		if(this->m_vpLayers[i]->IsAxisLighted())return true;
	}
	
	return false;
}

template<class PlotLayerImplIT>
void	CLayeredPlotBasicImpl<PlotLayerImplIT>::UnlightAllAxis()
{
	CPlotImpl::UnlightAllAxis();
	
	for(int i=0;i<GetLayerCount();++i)
	{
		this->m_vpLayers[i]->UnlightAllAxis();
	}
	
}

template<class PlotLayerImplIT>
bool	CLayeredPlotBasicImpl<PlotLayerImplIT>::IsAxisSelected()
{
	if(CPlotImpl::IsAxisSelected())return true;
	
	for(int i=0;i<GetLayerCount();++i)
	{
		if(this->m_vpLayers[i]->IsAxisSelected())return true;
	}
	
	return false;
}

template<class PlotLayerImplIT>
void	CLayeredPlotBasicImpl<PlotLayerImplIT>::UnselectAllAxis()
{
	CPlotImpl::UnselectAllAxis();
	
	for(int i=0;i<GetLayerCount();++i)
	{
		this->m_vpLayers[i]->UnselectAllAxis();
	}
	
}
/*
template<class PlotLayerImplIT>
int		CLayeredPlotBasicImpl<PlotLayerImplIT>::RegionIdentify(HDC hDC,POINT point)
{
	//CAxis *pAxis=0;
	RECT theRect;
	
	//data region
	theRect=GetLastPlotRect( );
	if( PtInRect(&theRect, point) )
		return kXYRegionData;
	//title region
	theRect=GetTitleRect(hDC);
	if( PtInRect(&theRect, point) )
		return kXYRegionTitle;
	//top and bottom axis region
	CAxisImpl *axis;
	for(int i=0;i<CPlotImpl::GetAxesCount();++i)
	{
		axis=CPlotImpl::GetAxis(i);
		theRect=axis->GetPlotRect(hDC);
		if( PtInRect(&theRect, point) )
		{
			if(axis->GetLocation()==kLocationBottom)return kXYRegionBottom;
			if(axis->GetLocation()==kLocationTop)return kXYRegionTop;
		}
	}
	
	//left and right axis region
	theRect=GetLastPlotRect( );
	SIZE axisSize,padddingSize;
	RECT axisRect;
	
	axisSize = GetAxisSize(hDC,kLocationLeft);
	padddingSize = GetAxisPaddingSize(hDC, kLocationLeft);
	axisRect.right = theRect.left;
	axisRect.left = axisRect.right - axisSize.cx;
	axisRect.top = theRect.top - padddingSize.cx;
	axisRect.bottom = theRect.bottom + padddingSize.cy;
	if( PtInRect(&axisRect, point) )
		return kXYRegionLeft;
	
	axisSize = GetAxisSize(hDC,kLocationRight);
	padddingSize = GetAxisPaddingSize(hDC, kLocationRight);
	axisRect.left = theRect.right;
	axisRect.right = axisRect.left + axisSize.cx;
	axisRect.top = theRect.top - padddingSize.cx;
	axisRect.bottom = theRect.bottom + padddingSize.cy;
	if( PtInRect(&axisRect, point) )
		return kXYRegionRight;
	
	return kXYRegionOut;
}
*/
template<class PlotLayerImplIT>
int		CLayeredPlotBasicImpl<PlotLayerImplIT>::LightByPoint( HDC hDC, POINT point, int &idxOfLayer, int &idxInLayer )
{
	if( RegionIdentify(hDC,point) != kXYRegionData )
	{
		idxOfLayer=-1;
		idxInLayer=-1;
		return -1;
	}
	
	int n=this->LegendRegionIdentify(hDC,point);
	int dataID;
	if(n>=0)
	{
		dataID=GetLocalIdx(n,idxOfLayer,idxInLayer);
		if(dataID<0)
		{
			return -1;
		}
		goto LightCurveByPoint;
	}
	
	dataID= GetNearestPlotData( hDC, point, idxOfLayer, idxInLayer );
LightCurveByPoint:
	if(dataID>=0)
	{
		((CPlotLayerImplI *)this->m_vpLayers[idxOfLayer])->SetLighted(dataID,true);
		return dataID;
	}
	else
	{
		idxOfLayer=-1;
		idxInLayer=-1;
		UnlightAllPlotData();
		return -1;
	}
}

template<class PlotLayerImplIT>
int		CLayeredPlotBasicImpl<PlotLayerImplIT>::SelectByPoint( HDC hDC, POINT point, int &idxOfLayer, int &idxInLayer )
{
	if( RegionIdentify(hDC,point) != kXYRegionData )
	{
		idxOfLayer=-1;
		idxInLayer=-1;
		return -1;
	}
	
	int n=this->LegendRegionIdentify(hDC,point);
	int dataID;
	if(n>=0)
	{
		dataID=GetLocalIdx(n,idxOfLayer,idxInLayer);
		if(dataID<0)
		{
			return -1;
		}
		goto SelectCurveByPoint;
	}
	
	dataID = GetNearestPlotData( hDC, point, idxOfLayer, idxInLayer );
	
SelectCurveByPoint:
	if(dataID>=0)
	{
		((CPlotLayerImplI *)this->m_vpLayers[idxOfLayer])->SetSelected(dataID,!((CPlotLayerImplI *)this->m_vpLayers[idxOfLayer])->IsSelected(dataID));
		return dataID;
	}
	else
	{
		idxOfLayer=-1;
		idxInLayer=-1;
		SelectAllPlotData(false);
		return -1;
	}
}

template<class PlotLayerImplIT>
int		CLayeredPlotBasicImpl<PlotLayerImplIT>::GetNearestPlotData( HDC hDC, POINT point, int &idxOfLayer, int &idxInLayer )
{
	int dataID;
	for(int i=0;i<GetLayerCount();++i)
	{
		dataID=this->m_vpLayers[i]->GetNearestPlotData(hDC,point);
		if(dataID>=0)
		{
			idxOfLayer=i;
			idxInLayer=((CPlotLayerImplI *)this->m_vpLayers[idxOfLayer])->GetIndex(dataID);
			if(idxInLayer>=0)return dataID;
		}
	}
	idxOfLayer=-1;
	idxInLayer=-1;
	return -1;
}
/*
template<class PlotLayerImplIT>
RECT	CLayeredPlotBasicImpl<PlotLayerImplIT>::GetLayerAxisRect( int idxOfLayer, int location, HDC hDC, RECT plotRect )
{
	CAxisImpl *axis;
	SIZE axisSize,paddingSize;
	RECT axisRect={0,0,0,0};
	RECT newRect=plotRect;
	
	if(!this->m_vpLayers[idxOfLayer]->NeedDrawing())return axisRect;
	if(location==kLocationBottom || location==kLocationTop)return axisRect;
	
	for(int i=0;i<idxOfLayer;++i)
	{
		if(!this->m_vpLayers[i]->NeedDrawing())continue;
		
		axis=this->m_vpLayers[i]->GetAxisByLocation(kLocationLeft);
		{
			if(axis)
			{
				axisSize=this->m_vpLayers[i]->GetAxisSize( hDC, kLocationLeft );
				newRect.left-=axisSize.cx;
			}
		}
		axis=this->m_vpLayers[i]->GetAxisByLocation(kLocationRight);
		{
			if(axis)
			{
				axisSize=this->m_vpLayers[i]->GetAxisSize( hDC, kLocationRight );
				newRect.right+=axisSize.cx;
			}
		}
	}
	
	axis=this->m_vpLayers[idxOfLayer]->GetAxisByLocation(location);
	{
		if(axis)
		{
			axisSize = axis->GetMinDisplaySize( hDC );
			paddingSize = axis->GetPaddingSize( hDC );
			
			axisRect=newRect;
			if(location==kLocationLeft)
			{
				axisRect.right=newRect.left;
				axisRect.left=axisRect.right-axisSize.cx;
			}
			else
			{
				axisRect.left=newRect.right;
				axisRect.right=axisRect.left+axisSize.cx;
			}
			axisRect.bottom+=paddingSize.cy;
			axisRect.top-=paddingSize.cx;
		}
	}
	return axisRect;
}

template<class PlotLayerImplIT>
int		CLayeredPlotBasicImpl<PlotLayerImplIT>::GetIdxOfLayerByPointInAxisRegion(HDC hDC, RECT plotRect, POINT point)
{
	int i,region=RegionIdentify(hDC,point);
	RECT axisRect;
	if( region==kXYRegionLeft )
	{
		for(i=0;i<GetLayerCount();++i)
		{
			axisRect=GetLayerAxisRect(i,kLocationLeft,hDC,plotRect);
			if(IsRectEmpty(&axisRect))continue;
			if( PtInRect(&axisRect, point) )
			{
				return i;
			}
		}
	}
	else if( region==kXYRegionRight )
	{
		for(i=0;i<GetLayerCount();++i)
		{
			axisRect=GetLayerAxisRect(i,kLocationRight,hDC,plotRect);
			if(IsRectEmpty(&axisRect))continue;
			if( PtInRect(&axisRect, point) )
			{
				return i;
			}
		}
	}
	return -1;
}
*/
template<class PlotLayerImplIT>
bool	CLayeredPlotBasicImpl<PlotLayerImplIT>::IsPlotDataLighted()
{
	for(int i=0;i<GetLayerCount();++i)
		if(this->m_vpLayers[i]->IsPlotDataLighted())return true;
	return false;
}

template<class PlotLayerImplIT>
bool	CLayeredPlotBasicImpl<PlotLayerImplIT>::IsPlotDataSelected()
{
	for(int i=0;i<GetLayerCount();++i)
		if(this->m_vpLayers[i]->IsPlotDataSelected())return true;
	return false;
}

template<class PlotLayerImplIT>
void	CLayeredPlotBasicImpl<PlotLayerImplIT>::UnlightAllPlotData()
{
	for(int i=0;i<GetLayerCount();++i)
		this->m_vpLayers[i]->UnlightAllPlotData();
}

template<class PlotLayerImplIT>
void	CLayeredPlotBasicImpl<PlotLayerImplIT>::SelectAllPlotData(bool bSel)
{
	for(int i=0;i<GetLayerCount();++i)
		this->m_vpLayers[i]->SelectAllPlotData(bSel);
}

/*
bool	CLayeredPlotBasicImpl::IsLayerSelected()
{
	bool bSel = false;
	for(int i=0; i<GetLayersCount(); ++i)
	{
		if(GetLayer(i)->IsPlotSelected())
		{
			bSel = true;
			break;
		}
	}
	return bSel;
}

bool	CLayeredPlotBasicImpl::IsPlotSelected()
{
	return IsSelectTitle() || IsLayerSelected();
}
*/

template<class PlotLayerImplIT>
bool	CLayeredPlotBasicImpl<PlotLayerImplIT>::CheckLogSafety()
{
	if(!CheckLogSafety(true))return false;
	if(!CheckLogSafety(false))return false;
	return true;
}

template<class PlotLayerImplIT>
bool	CLayeredPlotBasicImpl<PlotLayerImplIT>::CheckLogSafety(bool bX)
{
	int i;
	if(bX)
	{
		for(i=0; i<GetLayerCount(); ++i)
		{
			if(this->GetLayer(i)->IsXLogarithm() != CPlotImpl::IsXLogarithm())return false;
			if(this->GetLayer(i)->IsXLogarithm() && !this->GetLayer(i)->CheckLogSafety(bX))return false;
		}
	}
	else
	{
		for(i=0; i<GetLayerCount(); ++i)
		{
			if(this->GetLayer(i)->IsYLogarithm() && !this->GetLayer(i)->CheckLogSafety(bX))return false;
		}
	}
	return true;
}

template<class PlotLayerImplIT>
int		CLayeredPlotBasicImpl<PlotLayerImplIT>::GetAxesCount( )
{
	CPlotImpl *pPlot;
	int location;
	int i, j, count = 0;
	for(i=0; i<=GetLayerCount(); ++i)
	{
		if(i == GetLayerCount())
		{
			pPlot = this;
			for(j=0; j<CPlotImpl::GetAxesCount(); ++j)
			{
				location = pPlot->GetAxis(j)->GetLocation();
				if(location == kLocationBottom || location == kLocationTop
					|| location == kLocationCenterHB || location == kLocationCenterHT)
				{
					count++;
				}
			}
		}
		else
		{
			pPlot = GetLayer(i);
			for(j=0; j<pPlot->GetAxesCount(); ++j)
			{
				location = pPlot->GetAxis(j)->GetLocation();
				if(location == kLocationLeft || location == kLocationRight
					|| location == kLocationCenterVL || location == kLocationCenterVR)
				{
					count++;
				}
			}
		}
	}
	
	return count;
}

template<class PlotLayerImplIT>
int		CLayeredPlotBasicImpl<PlotLayerImplIT>::GetVisibleAxisCount( )
{
	CPlotImpl *pPlot;
	int location;
	int i, j, count = 0;
	for(i=0; i<=GetLayerCount(); ++i)
	{
		if(i == GetLayerCount())
		{
			pPlot = this;
			for(j=0; j<CPlotImpl::GetAxesCount(); ++j)
			{
				if(!pPlot->GetAxis(j)->IsVisible())continue;
				
				location = pPlot->GetAxis(j)->GetLocation();
				if(location == kLocationBottom || location == kLocationTop
					|| location == kLocationCenterHB || location == kLocationCenterHT)
				{
					count++;
				}
			}
		}
		else
		{
			pPlot = this->GetLayer(i);
			for(j=0; j<pPlot->GetAxesCount(); ++j)
			{
				if(!pPlot->GetAxis(j)->IsVisible())continue;
				
				location = pPlot->GetAxis(j)->GetLocation();
				if(location == kLocationLeft || location == kLocationRight
					|| location == kLocationCenterVL || location == kLocationCenterVR)
				{
					count++;
				}
			}
		}
	}
	
	return count;
}

template<class PlotLayerImplIT>
int		CLayeredPlotBasicImpl<PlotLayerImplIT>::GetIndexOfLightedAxis(int &idxOfLayer, int &idxInLayer)
{
	idxOfLayer = -1;
	idxInLayer = -1;

	CPlotImpl *pPlot;
	int i, j;
	for(i=0; i<=GetLayerCount(); ++i)
	{
		if(i==GetLayerCount())
		{
			pPlot = this;
		}
		else
		{
			pPlot = GetLayer(i);
		}
		for(j=0; j<pPlot->GetAxesCount(); ++j)
		{
			if(pPlot->GetAxis(j)->IsLighted())
			{
				idxOfLayer = i;
				idxInLayer = j;
				return idxInLayer;
			}
		}
	}
	return idxInLayer;
}

template<class PlotLayerImplIT>
int		CLayeredPlotBasicImpl<PlotLayerImplIT>::GetIndexOfSelectedAxis(int &idxOfLayer, int &idxInLayer)
{
	idxOfLayer = -1;
	idxInLayer = -1;
	
	CPlotImpl *pPlot;
	int i, j;
	for(i=0; i<=GetLayerCount(); ++i)
	{
		if(i==GetLayerCount())
		{
			pPlot = this;
		}
		else
		{
			pPlot = this->GetLayer(i);
		}
		for(j=0; j<pPlot->GetAxesCount(); ++j)
		{
			if(pPlot->GetAxis(j)->IsSelected())
			{
				idxOfLayer = i;
				idxInLayer = j;
				return idxInLayer;
			}
		}
	}
	return idxInLayer;
}

template<class PlotLayerImplIT>
int		CLayeredPlotBasicImpl<PlotLayerImplIT>::GetIndexOfLightedPlotData(int &idxOfLayer, int &idxInLayer)
{
	idxOfLayer = -1;
	idxInLayer = -1;
	
	int i, j;
	for(i=0; i<GetLayerCount(); ++i)
	{
		for(j=0; j<this->GetLayer(i)->GetPlotDataCount(); ++j)
		{
			if(this->GetLayer(i)->IsLighted(j))
			{
				idxOfLayer = i;
				idxInLayer = j;
				return this->GetLayer(i)->GetDataID(j);
			}
		}
	}
	return -1;
}

template<class PlotLayerImplIT>
int		CLayeredPlotBasicImpl<PlotLayerImplIT>::GetIndexOfSelectedPlotData(int &idxOfLayer, int &idxInLayer)
{
	idxOfLayer = -1;
	idxInLayer = -1;
	
	int i, j;
	for(i=0; i<GetLayerCount(); ++i)
	{
		for(j=0; j<this->GetLayer(i)->GetPlotDataCount(); ++j)
		{
			if(this->GetLayer(i)->IsSelected(j))
			{
				idxOfLayer = i;
				idxInLayer = j;
				return this->GetLayer(i)->GetDataID(j);
			}
		}
	}
	return -1;
}

template<class PlotLayerImplIT>
int		CLayeredPlotBasicImpl<PlotLayerImplIT>::GetIndexOfFirstVisibleAxis(int &idxOfLayer, int &idxInLayer)
{
	idxOfLayer = -1;
	idxInLayer = -1;
	
	int i, j;
	int location;
	for(j=0; j<CPlotImpl::GetAxesCount(); ++j)
	{
		location = CPlotImpl::GetAxis(j)->GetLocation();
		if(CPlotImpl::GetAxis(j)->IsVisible())
		{
			if(location == kLocationBottom
				|| location == kLocationTop
				|| location == kLocationCenterHT
				|| location == kLocationCenterHB)
			{
				idxOfLayer = GetLayerCount();
				idxInLayer = j;
				return idxInLayer;
			}
		}
	}
	for(i=0; i<GetLayerCount(); ++i)
	{
		for(j=0; j<GetLayer(i)->GetAxesCount(); ++j)
		{
			location = GetLayer(i)->GetAxis(j)->GetLocation();
			if(GetLayer(i)->GetAxis(j)->IsVisible())
			{
				if(location == kLocationBottom
					|| location == kLocationTop
					|| location == kLocationCenterHT
					|| location == kLocationCenterHB)
				{
					idxOfLayer = i;
					idxInLayer = j;
					return idxInLayer;
				}
			}
		}
	}
	return idxInLayer;
}

template<class PlotLayerImplIT>
int		CLayeredPlotBasicImpl<PlotLayerImplIT>::GetIndexOfLastVisibleAxis(int &idxOfLayer, int &idxInLayer)
{
	idxOfLayer = -1;
	idxInLayer = -1;
	
	int i, j;
	int location;
	for(i=GetLayerCount()-1; i>=0; i--)
	{
		for(j=GetLayer(i)->GetAxesCount()-1; j>=0; j--)
		{
			location = GetLayer(i)->GetAxis(j)->GetLocation();
			if(GetLayer(i)->GetAxis(j)->IsVisible())
			{
				if(location == kLocationBottom
					|| location == kLocationTop
					|| location == kLocationCenterHT
					|| location == kLocationCenterHB)
				{
					idxOfLayer = i;
					idxInLayer = j;
					return idxInLayer;
				}
			}
		}
	}
	for(j=CPlotImpl::GetAxesCount()-1; j>=0; j--)
	{
		location = CPlotImpl::GetAxis(j)->GetLocation();
		if(CPlotImpl::GetAxis(j)->IsVisible())
		{
			if(location == kLocationBottom
				|| location == kLocationTop
				|| location == kLocationCenterHT
				|| location == kLocationCenterHB)
			{
				idxOfLayer = GetLayerCount();
				idxInLayer = j;
				return idxInLayer;
			}
		}
	}
	return idxInLayer;
}

template<class PlotLayerImplIT>
int		CLayeredPlotBasicImpl<PlotLayerImplIT>::GetIndexOfFirstVisiblePlotData(int &idxOfLayer, int &idxInLayer)
{
	idxOfLayer = -1;
	idxInLayer = -1;
	
	int i, j;
	for(i=0; i<GetLayerCount(); ++i)
	{
		for(j=0; j<GetLayer(i)->GetPlotDataCount(); ++j)
		{
			if(GetLayer(i)->IsVisible(GetLayer(i)->GetDataID(j)))
			{
				idxOfLayer = i;
				idxInLayer = j;
				return GetLayer(i)->GetDataID(j);
			}
		}
	}
	return -1;
}

template<class PlotLayerImplIT>
int		CLayeredPlotBasicImpl<PlotLayerImplIT>::GetIndexOfLastVisiblePlotData(int &idxOfLayer, int &idxInLayer)
{
	idxOfLayer = -1;
	idxInLayer = -1;
	
	int i, j;
	for(i=GetLayerCount()-1; i>=0; i--)
	{
		for(j=GetLayer(i)->GetPlotDataCount()-1; j>=0; j--)
		{
			if(GetLayer(i)->IsVisible(GetLayer(i)->GetDataID(j)))
			{
				idxOfLayer = i;
				idxInLayer = j;
				return GetLayer(i)->GetDataID(j);
			}
		}
	}
	return -1;
}

template<class PlotLayerImplIT>
int		CLayeredPlotBasicImpl<PlotLayerImplIT>::GetIndexOfNextVisibleAxis(int &idxOfLayer, int &idxInLayer)
{
	if(idxOfLayer > GetLayerCount())
	{
		idxOfLayer = -1;
		idxInLayer = -1;
		return idxInLayer;
	}
	else if(GetLayerCount()>0 && idxOfLayer == GetLayerCount()-1 && idxInLayer == this->GetLayer(idxOfLayer)->GetIndexOfLastVisibleAxis()) //[FIX Y1]
	{
		idxOfLayer = -1;
		idxInLayer = -1;
		return idxInLayer;
	}
	else
	{
		int location;
		int i, j;
		if(idxOfLayer == GetLayerCount())
		{
			j = idxInLayer<0?0:idxInLayer+1;
			while(j<CPlotImpl::GetAxesCount())
			{
				location = CPlotImpl::GetAxis(j)->GetLocation();
				if(location == kLocationBottom
					|| location == kLocationTop
					|| location == kLocationCenterHB
					|| location == kLocationCenterHT)
				{
					if(CPlotImpl::GetAxis(j)->IsVisible())
					{
						//idxOfLayer = i;
						idxInLayer = j;
						return idxInLayer;
					}
					
				}
				++j;
			}
		}
		i = ( idxOfLayer<0 || idxOfLayer == GetLayerCount() )?0:idxOfLayer;
		j = (idxOfLayer == GetLayerCount())?0:(idxInLayer<0?0:idxInLayer+1);
		while(i<GetLayerCount())
		{
			while(j < this->GetLayer(i)->GetAxesCount())
			{
				location = this->GetLayer(i)->GetAxis(j)->GetLocation();
				if(location == kLocationLeft
					|| location == kLocationRight
					|| location == kLocationCenterVL
					|| location == kLocationCenterVR)
				{
					if(this->GetLayer(i)->GetAxis(j)->IsVisible())
					{
						idxOfLayer = i;
						idxInLayer = j;
						return idxInLayer;
					}
				}
				++j;
			}
			++i;
			j=0;
		}
		idxOfLayer = -1;
		idxInLayer = -1;
		return idxInLayer;
	}
}

template<class PlotLayerImplIT>
int		CLayeredPlotBasicImpl<PlotLayerImplIT>::GetIndexOfPrevVisibleAxis(int &idxOfLayer, int &idxInLayer)
{
	if(idxOfLayer >= GetLayerCount())
	{
		idxOfLayer = -1;
		idxInLayer = -1;
		return idxInLayer;
	}
	else if(GetLayerCount()>0 && idxOfLayer == 0 && idxInLayer == this->GetLayer(idxOfLayer)->GetIndexOfFirstVisibleAxis()) //[FIX Y1]
	{
		idxOfLayer = -1;
		idxInLayer = -1;
		return idxInLayer;
	}
	else
	{
		int location;
		int i, j;
		
		if(idxOfLayer != GetLayerCount())
		{
			i = idxOfLayer<0 ?0:idxOfLayer;
			j = idxInLayer<0?this->GetLayer(i)->GetAxesCount()-1:idxInLayer-1; //[FIX Y1] was GetLayer(idxOfLayer) (NULL when idxOfLayer<0)
			while(i>=0)
			{
				while(j>=0)
				{
					location = this->GetLayer(i)->GetAxis(j)->GetLocation();
					if(location == kLocationLeft
						|| location == kLocationRight
						|| location == kLocationCenterVL
						|| location == kLocationCenterVR)
					{
						if(this->GetLayer(i)->GetAxis(j)->IsVisible())
						{
							idxOfLayer = i;
							idxInLayer = j;
							return idxInLayer;
						}
					}
					j--;
				}
				i--;
				if(i>=0)
					j = this->GetLayer(i)->GetAxesCount()-1;
			}
		}
		
		j = idxInLayer<0?CPlotImpl::GetAxesCount()-1:idxInLayer-1;
		while(j>=0)
		{
			location = CPlotImpl::GetAxis(j)->GetLocation();
			if(location == kLocationBottom
				|| location == kLocationTop
				|| location == kLocationCenterHB
				|| location == kLocationCenterHT)
			{
				if(CPlotImpl::GetAxis(j)->IsVisible())
				{
					idxOfLayer = GetLayerCount();
					idxInLayer = j;
					return idxInLayer;
				}
			}
			j--;
		}
		idxOfLayer = -1;
		idxInLayer = -1;
		return idxInLayer;
	}
}

template<class PlotLayerImplIT>
int		CLayeredPlotBasicImpl<PlotLayerImplIT>::GetIndexOfNextVisiblePlotData(int &idxOfLayer, int &idxInLayer)
{
	if(idxOfLayer >= GetLayerCount()) //[FIX Y1] was GetPlotDataCount() (wrong dimension)
	{
		idxOfLayer = -1;
		idxInLayer = -1;
		return idxInLayer;
	}
	else
	{
		int i, j;
		i = idxOfLayer<0?0:idxOfLayer;
		j = idxInLayer<0?0:idxInLayer+1;
		while(i<GetLayerCount())
		{
			while(j<this->GetLayer(i)->GetPlotDataCount()) //[FIX Y1] was GetLayerCount()
			{
				if(this->GetLayer(i)->IsVisible(this->GetLayer(i)->GetDataID(j))) //[FIX Y1] was IsVisible(j)
				{
					idxOfLayer = i;
					idxInLayer = j;
					return idxInLayer;
				}
				++j;
			}
			++i;
			j=0;
		}
		idxOfLayer = -1;
		idxInLayer = -1;
		return idxInLayer;
	}
}

template<class PlotLayerImplIT>
int		CLayeredPlotBasicImpl<PlotLayerImplIT>::GetIndexOfPrevVisiblePlotData(int &idxOfLayer, int &idxInLayer)
{
	if(idxOfLayer >= GetLayerCount()) //[FIX Y1] was GetPlotDataCount() (wrong dimension)
	{
		idxOfLayer = -1;
		idxInLayer = -1;
		return idxInLayer;
	}
	else
	{
		int i, j;
		i = idxOfLayer<0?GetLayerCount()-1:idxOfLayer;
		j = idxInLayer<0?this->GetLayer(i)->GetPlotDataCount()-1:idxInLayer-1;
		while(i>=0) //[FIX Y1] was while(i<GetLayerCount()): never ended for negative i
		{
			while(j>=0) //[FIX Y1] was while(j<GetLayerCount()): unbounded below -> hang
			{
				if(this->GetLayer(i)->IsVisible(this->GetLayer(i)->GetDataID(j))) //[FIX Y1] was IsVisible(j)
				{
					idxOfLayer = i;
					idxInLayer = j;
					return idxInLayer;
				}
				j--;
			}
			i--;
			if(i>=0)
				j = this->GetLayer(i)->GetPlotDataCount()-1;
		}
		idxOfLayer = -1;
		idxInLayer = -1;
		return idxInLayer;
	}
}

template<class PlotLayerImplIT>
bool	CLayeredPlotBasicImpl<PlotLayerImplIT>::SelectAxis(int &idxOfLayer, int &idxInLayer, bool bSel)
{
	if(idxOfLayer == GetLayerCount())
	{
		if(idxInLayer>=0 && idxInLayer<CPlotImpl::GetAxesCount())
		{
			CPlotImpl::GetAxis(idxInLayer)->SetSelected(bSel);
			return true;
		}
		return false;
	}
	else if(idxOfLayer<0 || idxOfLayer>GetLayerCount())
	{
		return false;
	}
	else
	{
		if(idxInLayer>=0 && idxInLayer<this->GetLayer(idxOfLayer)->GetAxesCount())
		{
			this->GetLayer(idxOfLayer)->GetAxis(idxInLayer)->SetSelected(bSel);
			return true;
		}
		return false;
	}
}

template<class PlotLayerImplIT>
bool	CLayeredPlotBasicImpl<PlotLayerImplIT>::SelectPlotData(int &idxOfLayer, int &idxInLayer, bool bSel)
{
	if(idxOfLayer<0 || idxOfLayer>=GetLayerCount()) //[FIX Y1] was >GetLayerCount(): GetLayer(count) is NULL
	{
		return false;
	}
	else
	{
		if(idxInLayer>=0 && idxInLayer<this->GetLayer(idxOfLayer)->GetPlotDataCount())
		{
			this->GetLayer(idxOfLayer)->SetSelected(this->GetLayer(idxOfLayer)->GetDataID(idxInLayer),bSel);
			return true;
		}
		return false;
	}
}

Declare_Namespace_End
