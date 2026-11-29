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

// This is a templated class 

#ifndef __SPLITPLOT_H_122333444455555__
#define __SPLITPLOT_H_122333444455555__

#pragma warning(disable:4786)

#include <windows.h>
#include <vector>
using namespace std;

#include "../../Basic/XYHandler.h"
#include "../../Basic/PlotData/PlotData.h"
#include "../../Basic/ReactStatus.h"
#include "../../Basic/CChartNameSpace.h"

Declare_Namespace_CChart

class CXYPlotImpl;   // [FIX S8] forward decl; disambiguate Serialize at line 366

class CSplitPlotBase
{
public:
	CSplitPlotBase();
	virtual	~CSplitPlotBase();

	void			SetDefaults();

	DECLARE_SETTING_FUNCS(CSplitPlotBase);
	DECLARE_MYSERIAL(CSplitPlotBase);

public:
	int				m_nSplitMode;
	int				m_nRows;
	int				m_nCols;

	vector<int>		m_vnRowSpliter, m_vnColSpliter;
	vector<int>		m_vnRowOffset, m_vnColOffset;
	vector<double>	m_vfRowRatio, m_vfColRatio;

	bool	m_bDragRowSpliter, m_bDragColSpliter;
	
	DECLARE_FIELD_BOOL_V(bool, DragMode, b);
	DECLARE_FIELD_BOOL_V(bool, SingleMode, b);

protected:
	int		m_nTopIndex;

public:
	inline	int		GetSplitMode(){ return this->m_nSplitMode; }
	inline	int		GetRows(){ return this->m_nRows; }
	inline	int		GetCols(){ return this->m_nCols; }

	inline	int		GetTop(){return this->m_nTopIndex;}
	inline	void	SetTop(int top){this->m_nTopIndex = top;}

	inline	bool	IsReallySingle(){return this->m_bSingleMode && this->m_nTopIndex>=0 && this->m_nTopIndex<GetPlotCount();}

protected:
	void			InitSpliters(const RECT &plotRect);
public:
	virtual	void	SetSplitFramePlot(){};

	int				GetPlotIndex( POINT point );

public:
	int				GetPlotCount(int mode, int nRows, int nCols);
	int				GetPlotCount();
	int				GetSubPlotCount(){return GetPlotCount();}

public:
	virtual	RECT	&GetLastClientRect()=0;
	virtual	void	SetLastClientRect(const RECT &rect)=0;
	virtual	RECT	&GetLastPlotRect()=0;
	virtual	void	SetLastPlotRect(const RECT &rect)=0;

public:
	bool			HitRowSpliter(const POINT &point, int &index);
	bool			HitColSpliter(const POINT &point, int &index);
	void			CalcColOffsets(const RECT &plotRect);
	void			CalcRowOffsets(const RECT &plotRect);
	void			UseColOffsets();
	void			UseRowOffsets();

public:
	void			SetRowRatio(double ratio, int index);
	void			SetColRatio(double ratio, int index);

public:
	RECT			GetSubPlotRect(const RECT &clientRect,int nIndex);
};

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//Declaration of CSplitCommon

template<class SplitT>
class CSplitCommon
{
public:
	CSplitCommon();
	virtual ~CSplitCommon();

protected:
//	vector<CHandler *>			m_vpHandlers;
//	vector<CReactStatus *>		m_vpReactStatus;

public:
	CHandler		*GetHandler(int nIndex);
	CReactStatus	*GetReactStatus(int nIndex);

	bool			IsSubPlotSelected();
	int				GetIndexOfSelectedSubPlot();

	void			DeleteAll();

	void			ResizePlots(int mode, int nRows, int nCols);
};

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//Implementations of CSplitCommon
template<class SplitT>
CSplitCommon<SplitT>::CSplitCommon()
{

}

template<class SplitT>
CSplitCommon<SplitT>::~CSplitCommon()
{
	
}

template<class SplitT>
CHandler*	CSplitCommon<SplitT>::GetHandler(int nIndex)
{
	SplitT *pT = static_cast<SplitT*>(this);
	if(nIndex<0 || nIndex>=pT->GetPlotCount())return NULL;
	//return m_vpHandlers[nIndex];
	if(!pT->m_vpPlots[nIndex])return NULL; //[FIX S7] unset slot (CMultiPlot)
	return pT->m_vpPlots[nIndex]->GetChildHandler();
}

template<class SplitT>
CReactStatus *CSplitCommon<SplitT>::GetReactStatus(int nIndex)
{
	SplitT *pT = static_cast<SplitT*>(this);
	if(nIndex<0 || nIndex>=pT->GetPlotCount())return NULL;
	//return m_vpReactStatus[nIndex];
	if(!pT->m_vpPlots[nIndex])return NULL; //[FIX S7] unset slot (CMultiPlot)
	return pT->m_vpPlots[nIndex]->GetChildReactStatus();
}

template<class SplitT>
bool	CSplitCommon<SplitT>::IsSubPlotSelected()
{
	SplitT *pT = static_cast<SplitT*>(this);
	for(int i=0; i<pT->GetPlotCount(); ++i)
	{
		if(pT->GetSubPlot(i) && pT->GetSubPlot(i)->IsPlotSelected())return true; //[FIX S7]
	}
	return false;
}

template<class SplitT>
int	CSplitCommon<SplitT>::GetIndexOfSelectedSubPlot()
{
	SplitT *pT = static_cast<SplitT*>(this);
	for(int i=0; i<pT->GetPlotCount(); ++i)
	{
		if(pT->GetSubPlot(i))
			if(pT->GetSubPlot(i)->IsPlotSelected())return i;
	}
	return -1;
}

template<class SplitT>
void	CSplitCommon<SplitT>::DeleteAll()
{
	SplitT *pT = static_cast<SplitT*>(this);
	if(pT->m_vpPlots.size()>0)
	{
		while(pT->m_vpPlots.size()>0)
		{
			if(pT->m_vpPlots.back())
			{
				delete pT->m_vpPlots.back();
				pT->m_vpPlots.back() = NULL;
			}
			pT->m_vpPlots.pop_back();
		}
	}
//	m_vpHandlers.clear();
//	m_vpReactStatus.clear();
}

template<class SplitT>
void	CSplitCommon<SplitT>::ResizePlots(int mode, int nRows, int nCols)
{
	SplitT *pT = static_cast<SplitT*>(this);

	int i;
	
	if(nRows<=0)nRows=1;
	if(nCols<=0)nCols=1;

	DeleteAll();

	int count = pT->GetPlotCount(mode, nRows, nCols);
	pT->InitPlots(count);//virtual function

	pT->m_nSplitMode = mode;
	switch(mode)
	{
	case kSplitNot:
		pT->m_nRows =1;
		pT->m_nCols =1;
		break;
	case kSplitNM:
		pT->m_nRows = nRows;
		pT->m_nCols = nCols;
		break;
	case kSplit3L1R2:
	case kSplit3L2R1:
	case kSplit3T1B2:
	case kSplit3T2B1:
		pT->m_nRows = 2;
		pT->m_nCols = 2;
		break;
	default:
		pT->m_nRows = 1;
		pT->m_nCols = 1;
		break;
	}
	pT->m_vnRowSpliter.resize(pT->m_nRows+1);
	pT->m_vnColSpliter.resize(pT->m_nCols+1);
	pT->m_vnRowOffset.resize(pT->m_nRows+1);
	pT->m_vnColOffset.resize(pT->m_nCols+1);
	pT->m_vfColRatio.resize(pT->m_nCols+1);
	pT->m_vfRowRatio.resize(pT->m_nRows+1);
	for( i=0; i<pT->m_nCols+1; ++i)
	{
		pT->m_vnColOffset[i] = 0;
		pT->m_vfColRatio[i] = i/(double)pT->m_nCols;
	}
	for( i=0; i<pT->m_nRows+1; ++i)
	{
		pT->m_vnRowOffset[i] = 0;
		pT->m_vfRowRatio[i] = i/(double)pT->m_nRows;
	}

	pT->SetSplitFramePlot();//
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//Declaration of CSplitPlot
// This is a templated class
template <class PlotImplIT>
class CSplitPlot : public CSplitPlotBase, public CSplitCommon<CSplitPlot<PlotImplIT> >
{
public:
	CSplitPlot();
	virtual ~CSplitPlot();

	void			SetDefaults();
	DECLARE_SETTING_FUNCS(CSplitPlot<PlotImplIT>);
	DECLARE_MYSERIAL(CSplitPlot<PlotImplIT>);

public:
	vector<PlotImplIT *>		m_vpPlots;

public:
	void			InitPlots(int nCount);
	
public:
	int				GetPlotDataCount();
	int				GetMaxPlotDataLength();
	PlotImplIT		*GetSubPlot(int nIndex);//{return GetPlot(nIndex);}

public:
	virtual	CPlotData<DataPoint2D>	*GetPlotDataByTitle( tstring title );
};


//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//Implementations of CSplitPlot

template <class PlotImplIT>
CSplitPlot<PlotImplIT>::CSplitPlot()
{

	this->m_nSplitMode = kSplitNot;
	this->m_nRows = 1;
	this->m_nCols = 1;

	this->ResizePlots( this->m_nSplitMode, this->m_nRows, this->m_nCols );
}

template <class PlotImplIT>
CSplitPlot<PlotImplIT>::~CSplitPlot()
{
	DeleteAll();
}

template <class PlotImplIT>
void	CSplitPlot<PlotImplIT>::SetDefaults()
{
	ResizePlots( kSplitNot, 1, 1 );
}

template <class PlotImplIT>
void	CSplitPlot<PlotImplIT>::CopySettings(const CSplitPlot *src)
{
	CSplitPlotBase::CopySettings(src);
	ResizePlots(GetSplitMode(), GetRows(), GetCols());
}

template <class PlotImplIT>
void	CSplitPlot<PlotImplIT>::CopyAll(const CSplitPlot *src)
{
	CSplitPlotBase::CopyAll(src);
	this->ResizePlots(GetSplitMode(), GetRows(), GetCols());
	for(int i=0; i<GetPlotCount(); ++i)
	{
		if(GetSubPlot(i) && ((CSplitPlot*)src)->GetSubPlot(i)) //[FIX S7] skip unset slots
			GetSubPlot(i)->CopyAll(((CSplitPlot*)src)->GetSubPlot(i));
	}
}

template <class PlotImplIT>
void	CSplitPlot<PlotImplIT>::Serialize(CMyArchive &ar)
{
	CSplitPlotBase::Serialize(ar);
	if(!ar.IsStoreing())
	{
		this->ResizePlots(GetSplitMode(), GetRows(), GetCols());
	}

	int m_nCount = GetPlotCount();
	if(m_nCount<=0)return;
	DECLARE_SERIAL_MEMBER(Count, n);

	for(int i=0; i<m_nCount; ++i)
	{
		//[FIX S6] sub-plot content is now serialized (the loop body was commented out).
		//[FIX S6] NOTE: archive format change - archives saved by older versions
		//[FIX S6] without sub-plot content cannot be loaded by this build.
		if(i>=(int)this->m_vpPlots.size())break; //[FIX S6] archive/grid mismatch guard
		if(!this->m_vpPlots[i])continue; //[FIX S7]
		// [FIX S8] CKCandlePlotImplI inherits Serialize from CXYPlotImpl (plot) and
		// CHandler (handler); serialize the plot side to resolve the ambiguity.
		static_cast<CXYPlotImpl*>(this->m_vpPlots[i])->Serialize(ar);
	}

}

template <class PlotImplIT>
void		CSplitPlot<PlotImplIT>::InitPlots(int nCount)
{
	this->m_vpPlots.resize(nCount);
//	m_vpHandlers.resize(nCount);
//	m_vpReactStatus.resize(nCount);
	for(int i=0; i<nCount; ++i)
	{
		this->m_vpPlots[i] = new PlotImplIT;
		this->m_vpPlots[i]->AddBLAxis();
		this->m_vpPlots[i]->SetMargin(4, 4, 4, 4);
		this->m_vpPlots[i]->SetEdgeShow(true);
		
		this->m_vpPlots[i]->SetDoubleBuffer(false);
		
//		m_vpHandlers[i] = m_vpPlots[i];
//		m_vpReactStatus[i] = m_vpPlots[i];
	}
}

template <class PlotImplIT>
int		CSplitPlot<PlotImplIT>::GetPlotDataCount()
{
	int nPlots = GetPlotCount();
	int counts=0;
	for( int i=0; i<nPlots; ++i)
	{
		if(this->m_vpPlots[i])counts+=this->m_vpPlots[i]->GetPlotDataCount();
	}
	return counts;
}

template <class PlotImplIT>
int		CSplitPlot<PlotImplIT>::GetMaxPlotDataLength()
{
	int nPlots = GetPlotCount();
	int maxlen=0, len;;
	for( int i=0; i<nPlots; ++i)
	{
		if(!this->m_vpPlots[i])continue; //[FIX S7] unset slot
		len = this->m_vpPlots[i]->GetMaxPlotDataLength();
		if(len>maxlen)maxlen = len;
	}
	return maxlen;
}

template <class PlotImplIT>
PlotImplIT*	CSplitPlot<PlotImplIT>::GetSubPlot(int nIndex)
{
	if(nIndex<0 || nIndex>=GetPlotCount())return NULL;
	return this->m_vpPlots[nIndex];
}

template <class PlotImplIT>
CPlotData<DataPoint2D>	*CSplitPlot<PlotImplIT>::GetPlotDataByTitle( tstring title )
{
	CPlotData<DataPoint2D>	*pDataSet = 0;
	for(int i=0; i<GetPlotCount(); ++i)
	{
		if(!GetSubPlot(i))continue; //[FIX S7] unset slot
		pDataSet = GetSubPlot(i)->GetPlotDataByTitle(title);
		if(pDataSet)return pDataSet;
	}
	return 0;
}

Declare_Namespace_End

#endif