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

#include "../../Basic/CChartNameSpace.h"
#include "../../Basic/MyArchive.h"

#include <vector>

Declare_Namespace_CChart

//class CShareXLayerImplI;
template<class PlotLayerImplIT>
class CLayeredPlot
{
public:
	CLayeredPlot();
	virtual ~CLayeredPlot();

	void		SetDefaults();
	DECLARE_SETTING_FUNCS(CLayeredPlot<PlotLayerImplIT>);
	DECLARE_MYSERIAL(CLayeredPlot<PlotLayerImplIT>);
	
	PlotLayerImplIT*		GetLayer(int nIndex);
	PlotLayerImplIT*		GetSubPlot(int nIndex){return GetLayer(nIndex);}

	virtual	int	AddLayer() = 0;
	int			ResizePlots(int nLayers);
	
	void		ClearLayers(int nIndex);
	void		ClearLayers();

	int			GetLayerCount(){return (int)this->m_vpLayers.size();}
	int			GetPlotCount(){return GetLayerCount();}
	int			GetSubPlotCount(){return GetLayerCount();}
	virtual	int	SetLayerCount( int num ) = 0;

	void		DeleteAllData( void ){ClearLayers();}

protected:
	std::vector<PlotLayerImplIT*>	m_vpLayers;

	DECLARE_FIELD_BOOL_V(bool, ShowParentTitle, b);
	DECLARE_FIELD_BOOL_V(bool, UniteLayerColor, b);
	DECLARE_FIELD_GENE(int, GridBindLayer, n);
};

template<class PlotLayerImplIT>
CLayeredPlot<PlotLayerImplIT>::CLayeredPlot()
{
	SetDefaults();
}

template<class PlotLayerImplIT>
CLayeredPlot<PlotLayerImplIT>::~CLayeredPlot()
{

}

template<class PlotLayerImplIT>
void	CLayeredPlot<PlotLayerImplIT>::SetDefaults()
{
	this->m_bShowParentTitle = true;
	this->m_bUniteLayerColor = true;
	this->m_nGridBindLayer = 0;
}

template<class PlotLayerImplIT>
void	CLayeredPlot<PlotLayerImplIT>::CopySettings(const CLayeredPlot<PlotLayerImplIT> *src)
{
	DECLARE_MEMBER_SET(ShowParentTitle, b);
	DECLARE_MEMBER_SET(UniteLayerColor, b);
	DECLARE_MEMBER_SET(GridBindLayer, n);
	ResizePlots(((CLayeredPlot<PlotLayerImplIT>*)src)->GetLayerCount());
}

template<class PlotLayerImplIT>
void	CLayeredPlot<PlotLayerImplIT>::CopyAll(const CLayeredPlot<PlotLayerImplIT> *src)
{
	DECLARE_MEMBER_SET(ShowParentTitle, b);
	DECLARE_MEMBER_SET(UniteLayerColor, b);
	DECLARE_MEMBER_SET(GridBindLayer, n);
	ResizePlots(((CLayeredPlot<PlotLayerImplIT>*)src)->GetLayerCount());
	for(int i=0; i<GetLayerCount(); ++i)
	{
		if(GetLayer(i) && ((CLayeredPlot<PlotLayerImplIT>*)src)->GetLayer(i)) //[FIX Y3] skip unset layers
			GetLayer(i)->CopyAll(((CLayeredPlot<PlotLayerImplIT>*)src)->GetLayer(i));
	}
}

template<class PlotLayerImplIT>
void	CLayeredPlot<PlotLayerImplIT>::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForLayeredPlot);

	DECLARE_SERIAL_MEMBER(ShowParentTitle, b);
	DECLARE_SERIAL_MEMBER(UniteLayerColor, b);
	DECLARE_SERIAL_MEMBER(GridBindLayer, n);

	int m_nCount = GetPlotCount();
	DECLARE_SERIAL_MEMBER(Count, n);
	if(m_nCount<=0)return;

	if(!ar.IsStoreing())
	{
		ResizePlots(m_nCount);
	}

	for(int i=0; i<m_nCount; ++i)
	{
		GetSubPlot(i)->Serialize(ar);
	}
}

template<class PlotLayerImplIT>
PlotLayerImplIT*		CLayeredPlot<PlotLayerImplIT>::GetLayer(int nIndex)
{
	if(nIndex<0 || nIndex>=(int)this->m_vpLayers.size())return NULL;
	return this->m_vpLayers[nIndex];
}

template<class PlotLayerImplIT>
void	CLayeredPlot<PlotLayerImplIT>::ClearLayers(int nIndex)
{
	if(nIndex < 0 || nIndex >= GetLayerCount() )return;
	if(this->m_vpLayers[nIndex])delete this->m_vpLayers[nIndex];
	this->m_vpLayers.erase(this->m_vpLayers.begin()+nIndex);
}

template<class PlotLayerImplIT>
void	CLayeredPlot<PlotLayerImplIT>::ClearLayers()
{
	for(int i=(int)this->m_vpLayers.size()-1; i>=0; i--)
	{
		if(this->m_vpLayers[i])delete this->m_vpLayers[i];
		this->m_vpLayers.pop_back();
	}
}

template<class PlotLayerImplIT>
int		CLayeredPlot<PlotLayerImplIT>::ResizePlots(int nLayers)
{
	if(nLayers<=0)
		return -1;
	int i, nL = (int)this->m_vpLayers.size();
	if(nLayers > nL)
	{
		for(i=nL; i<nLayers; ++i)
		{
			AddLayer();
		}
	}
	else if(nLayers < nL)
	{
		for(i=nL-1; i>=nLayers; --i) //[FIX Y3] was for(i=nLayers-1; i>=nL; --i): never ran, shrinking was a no-op
		{
			delete this->m_vpLayers[i];
			this->m_vpLayers.pop_back();
		}
	}
	return nLayers;
}

Declare_Namespace_End
