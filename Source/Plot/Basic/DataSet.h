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

#include "PlotData/PlotData.h"
#include "PlotImpl.h"
#include "CChartNameSpace.h"

#define Declare_Data_Func_BOOL(FunName)\
	inline	bool		Is##FunName(int dataID){ int i = GetIndex(dataID); if( i < 0 ) return false; else return this->m_vpPlotData[i]->Is##FunName(); }\
	inline	void		Set##FunName(int dataID, bool bV){ int i = GetIndex(dataID); if( i < 0 ) return; else this->m_vpPlotData[i]->Set##FunName(bV); }\

#define Declare_Data_Func_GENE(FunType, FunName)\
	inline	FunType		Get##FunName(int dataID){ int i = GetIndex(dataID); if( i < 0 ) return false; else return this->m_vpPlotData[i]->Get##FunName(); }\
	inline	void		Set##FunName(int dataID, FunType val){ int i = GetIndex(dataID); if( i < 0 ) return; else this->m_vpPlotData[i]->Set##FunName(val); }\

#define Declare_Data_Func_BOOL_Prefix(FunName)\
	inline	bool		IsData##FunName(int dataID){ int i = GetIndex(dataID); if( i < 0 ) return false; else return this->m_vpPlotData[i]->Is##FunName(); }\
	inline	void		SetData##FunName(int dataID, bool bV){ int i = GetIndex(dataID); if( i < 0 ) return; else this->m_vpPlotData[i]->Set##FunName(bV); }\
	
#define Declare_Data_Func_GENE_Prefix(FunType, FunName)\
	inline	FunType		GetData##FunName(int dataID){ int i = GetIndex(dataID); if( i < 0 ) return false; else return this->m_vpPlotData[i]->Get##FunName(); }\
	inline	void		SetData##FunName(int dataID, FunType val){ int i = GetIndex(dataID); if( i < 0 ) return; else this->m_vpPlotData[i]->Set##FunName(val); }\

typedef	double	(FcnXDealer)( int nX, void *pPara );

Declare_Namespace_CChart

double	DefXDeler(int nX, void *pPara);

template<typename DataT>
class CDataSet
{
public:
	CDataSet();
	virtual ~CDataSet();

protected:
	void	SetDefaults();

	void	CopyMySettings(const CDataSet *src);
	DECLARE_SETTING_FUNCS(CDataSet);
	DECLARE_MYSERIAL(CDataSet);

protected:
	std::vector<CPlotDataImpl<DataT>* >	m_vpPlotData;
	int					m_nCurDataID;

	DECLARE_FIELD_BOOL_V(bool, MultiSelect, b);

	DECLARE_FIELD_GENE(int, ReservedDataLength, n);

	DECLARE_FIELD_BOOL_V(bool, PointSelectionMode, b);
	DECLARE_FIELD_BOOL_V(bool, ExcludeDataWhenUniteColor, b);

	DECLARE_FIELD_BOOL_V(bool, OptimalCreateScreenPointsFast, b);
	DECLARE_FIELD_BOOL_V(bool, OptimizeDataDraw, b);
	DECLARE_FIELD_BOOL_V(bool, CaredDataDrawing, b);
	DECLARE_FIELD_BOOL_V(bool, RemainDrawed, b);
	bool	IsRemainNeedDraw();

protected:
	// For data save and load
	DECLARE_FIELD_BOOL_V(bool, Sequence, b);
	DECLARE_FIELD_BOOL_V(bool, ShareX, b);

	DECLARE_FIELD_GENE(int, ShowPlotDataInfoMode, n);
	DECLARE_FIELD_GENE(int, ShowPlotDataInfoNum, n);
	DECLARE_FIELD_GENE(int, ShowPlotDataInfoDataPointStep, n);

	DECLARE_FIELD_GENE_CONSTREFER(tstring, FileSeparator, str);
	DECLARE_FIELD_GENE_CONSTREFER(tstring, DataSeparator, str);

	DECLARE_FIELD_BOOL_V(bool, ReactData, b);
	DECLARE_FIELD_GENE(int, DealIndex, n);

	Declare_Plot_Func(FcnXDealer, XDealer);

protected:
	int					GetInvisibleCountBelow(int nIndex);
	int					GetHiddenCountBelow(int nIndex);

public:
	inline	int			GetPlotDataCount( void ) const { return (int)this->m_vpPlotData.size(); }
	inline	int			GetPlotDataLevels( void ) const { return GetPlotDataCount(); }
	
	int					GetIndexOfFirstVisiblePlotData();
	int					GetIndexOfLastVisiblePlotData();
	int					GetIndexOfNextVisiblePlotData(int idxCurr);
	int					GetIndexOfPrevVisiblePlotData(int idxCurr);
	int					GetVisiblePlotDataCount();//visible:defined by m_bVisible
	int					GetVisibleIndex(int nIndex);
	int					GetIndexFromVisible(int nVisibleIndex);

	int					GetShownPlotDataCount();//shown: visible && Not empty
	int					GetShownIndex(int nIndex);
	int					GetIndexFromShown(int nShownIndex);

	inline	int			GetPlotDataCountByLevel(int nLevel)
	{
		if(nLevel==0)return GetPlotDataCount();
		else if(nLevel==1)return GetVisiblePlotDataCount();
		else return GetShownPlotDataCount();
	}
	
public:
	virtual	bool		IsEmpty();
	int					GetMaxPlotDataLength();
	virtual	void		GetRangeZoomFactor(double *fact)=0;
	virtual	void		SetPlotPointorForData(int index)=0;
public:
	bool				DeleteData( int dataID );
	void				DeleteAllData( void );
	void				DeleteAllDataExcept( int dataID );
	bool				EmptyData( int dataID );
	void				EmptyAllData( void );
	
	bool				SetDataModified( int dataID );
	
public:
	int					GetDataID( int index) const;
	int					GetIndex( int dataID ) const;

	int					GetSelectedID();
	int					GetLightedID();
	int					GetSelectedPointIdx();
	int					GetLightedPointIdx();
	
	const	tstring		&GetDataTitle( int dataID );
	void				SetDataTitle( int dataID, tstring title );
	virtual	const	tstring		&GetAbsDataTitle( int which );
	void				SetAbsDataTitle( int which, tstring title );

	virtual const	tstring		&GetAbsDataAppendix( int which );

	virtual	const	tstring		&GetAbsVisibleDataTitle( int which );
	void				SetAbsVisibleDataTitle( int which, tstring title );
	virtual	const	tstring		&GetAbsShownDataTitle( int which );
	void				SetAbsShownDataTitle( int which, tstring title );

	virtual const	tstring		&GetAbsVisibleDataAppendix( int which );
	virtual const	tstring		&GetAbsShownDataAppendix( int which );

	void				UpdateDataRange(double val, int nWhich, int nWhichDim);
	void				UpdateDataRanges(DataT dtVal, int nWhich);
	void				UpdateDataRanges(vector<DataT, AlignedAllocator<DataT> > vData, int nWhich);

	void				UpdateDataRangeByRemove(double val, int nWhich, int nWhichDim);
	void				UpdateDataRangesByRemove(DataT dtVal, int nWhich);

	void				GetDataRange( int dataID );

	void				ForceAllDataUpdate(bool bUpdate);

	void				SetFirstDataTitle(tstring title){if(GetPlotDataCount()>0)GetAbsPlotData(0)->SetTitle(title);}
	void				SetLastDataTitle(tstring title){if(GetPlotDataCount()>0)GetAbsPlotData(GetPlotDataCount()-1)->SetTitle(title);}

public:

	std::vector<CPlotDataImpl<DataT>* >	&GetVPlotData(){return this->m_vpPlotData;}
	CPlotDataImpl<DataT>	*GetPlotData(int dataID);
	CPlotDataImpl<DataT>	*GetAbsPlotData(int nIndex);
	CPlotDataImpl<DataT>	*GetAbsPlotDataConst(int nIndex)const;
	CPlotDataImpl<DataT>	*GetAbsVisiblePlotData(int nIndex);
	CPlotDataImpl<DataT>	*GetAbsShownPlotData(int nIndex);
	CPlotDataImpl<DataT>	*GetAbsPlotDataByLevel(int nIndex, int nLevel)
	{
		if(nLevel==0)return GetAbsPlotData(nIndex);
		else if(nLevel==1)return GetAbsVisiblePlotData(nIndex);
		else return GetAbsShownPlotData(nIndex);
	}

	bool					GetPlotDataP(int dataID, double *pX, double *pY, int &len);
	bool					GetAbsPlotDataP(int nIndex, double *pX, double *pY, int &len);

	const vector<DataT, AlignedAllocator<DataT> >		&GetData( int dataID ) const;
	const vector<DataT, AlignedAllocator<DataT> >		&GetAbsData( int which ) const;
	const vector<DataT, AlignedAllocator<DataT> >		&GetAbsVisibleData( int which ) const;
	const vector<DataT, AlignedAllocator<DataT> >		&GetAbsShownData( int which ) const;

	void				UnsetPlotDataDragMode();
	bool				SetPlotDataOffset(int dataID, double offsetX, double offsetY);
	double				GetPlotDataOffsetX(int dataID);
	double				GetPlotDataOffsetY(int dataID);
	double				GetMinOffsetX();
	double				GetMinOffsetY();
	double				GetMaxOffsetX();
	double				GetMaxOffsetY();

	void				ResetPlotDataOffset(int dataID);
	void				RessetAllPlotDataOffset();

	bool				MovePlotData( int dataID, double offsetx, double offsety);

	double				GetValueFromX(double x, int which);

	int					GetDataIDByTitle(tstring title);
	int					GetIndexByTitle(tstring title);
	CPlotDataImpl<DataT>	*GetPlotDataByTitle( tstring title );

	void				SetMaxPoints(int nPoints);
	void				SetMaxPointsReset(bool bReset);
public:
	inline	int			GetIdOfLighted(){for(int i=0;i<GetPlotDataCount();++i)if(this->m_vpPlotData[i]->IsLighted())return GetDataID(i);return -1;}
	inline	int			GetIndexOfLighted(){for(int i=0;i<GetPlotDataCount();++i)if(this->m_vpPlotData[i]->IsLighted())return i;return -1;}
	inline	bool		IsAnyPlotDataHiden(){for(int i=0;i<GetPlotDataCount();++i)if(!this->m_vpPlotData[i]->IsVisible())return true;return false;}
	inline	void		ShowAllPlotDatas(){for(int i=0;i<GetPlotDataCount();++i)SetVisible(GetDataID(i),true);}
	inline	int			GetIdOfSelected(){for(int i=0;i<GetPlotDataCount();++i)if(this->m_vpPlotData[i]->IsSelected())return GetDataID(i);return -1;}
	inline	int			GetIndexOfSelected(){for(int i=0;i<GetPlotDataCount();++i)if(this->m_vpPlotData[i]->IsSelected())return i;return -1;}
public:
	inline	bool		IsPlotDataSelected(){for(int i=0;i<GetPlotDataCount();++i)if(this->m_vpPlotData[i]->IsSelected())return true;return false;}
	inline	void		SelectAllPlotData(bool bSel){for(int i=0;i<GetPlotDataCount();++i)this->m_vpPlotData[i]->SetSelected(bSel);}
	inline	bool		IsPlotDataLighted(){for(int i=0;i<GetPlotDataCount();++i)if(this->m_vpPlotData[i]->IsLighted())return true;return false;}
	inline	void		UnlightAllPlotData(){for(int i=0;i<GetPlotDataCount();++i)this->m_vpPlotData[i]->SetLighted(false);}

	inline	void		UnselectDataPoints(){for(int i=0;i<GetPlotDataCount();++i)this->m_vpPlotData[i]->SetIdxPtSelected(-1);}
	inline	void		UnlightDataPoints(){for(int i=0;i<GetPlotDataCount();++i)this->m_vpPlotData[i]->SetIdxPtLighted(-1);}
	
public:
	Declare_Data_Func_BOOL(CompactDraw);
	Declare_Data_Func_BOOL(DrawDataChanged);
	Declare_Data_Func_GENE(int, PlotType);
	Declare_Data_Func_BOOL(DataLineShow);
	Declare_Data_Func_GENE(int, DataLineSize);
	Declare_Data_Func_GENE(int, PlotLineSize);
	Declare_Data_Func_GENE(int, DataLineStyle);
	Declare_Data_Func_GENE(int, PlotLineStyle);
	Declare_Data_Func_BOOL(AutoLineStyle);
	Declare_Data_Func_BOOL(Visible);
	Declare_Data_Func_BOOL(Selected);
	Declare_Data_Func_BOOL(Lighted);
	Declare_Data_Func_BOOL_Prefix(DragMode);
	Declare_Data_Func_GENE(COLORREF, DataColor);
	Declare_Data_Func_GENE(COLORREF, PlotColor);
	Declare_Data_Func_BOOL(AutoColor);
	Declare_Data_Func_BOOL(SegHideMode);
	inline void			AddSegHidden( int dataID, int nDataPointIndex ){int i = GetIndex(dataID); if( i < 0 ) return; else this->m_vpPlotData[i]->GetSegHide().push_back(nDataPointIndex);}
	Declare_Data_Func_BOOL_Prefix(TitleShow);
	Declare_Data_Func_BOOL(MarkerShow);
	Declare_Data_Func_GENE(int, MarkerType);
	Declare_Data_Func_GENE(int, MarkerSize);
	inline int			GetMaxMarkerSize(){ int markersize=0; for(int i=0; i<GetPlotDataCount(); ++i){if(this->m_vpPlotData[i]->GetMarkerSize()>markersize)markersize=this->m_vpPlotData[i]->GetMarkerSize();}return markersize;}
	Declare_Data_Func_BOOL(MarkerFill);
	Declare_Data_Func_GENE(int, MarkerFillAlpha);
	Declare_Data_Func_GENE(int, MarkerFrequency);
	Declare_Data_Func_GENE(int, MarkerStartIndex);
	Declare_Data_Func_GENE(HBITMAP, MarkerImage);
	Declare_Data_Func_BOOL(MarkerImageRound);
	Declare_Data_Func_BOOL(MarkerBarVertical);
	Declare_Data_Func_GENE(int, MarkerBarHWidth);
	Declare_Data_Func_GENE(int, MarkerBarHHeight);
	Declare_Data_Func_GENE(int, MarkerBarExtLen);
	Declare_Data_Func_BOOL(MarkerFillOtherColor);
	Declare_Data_Func_GENE(COLORREF, MarkerFillColor);
	Declare_Data_Func_GENE(int, DataFillMode);
	Declare_Data_Func_BOOL(DataFill);
	Declare_Data_Func_GENE(int, DataFillBrushType);
	Declare_Data_Func_GENE(COLORREF, DataFillColor);
	Declare_Data_Func_GENE(int, DataFillHatchType);
	Declare_Data_Func_GENE(HBITMAP, DataFillPattern);
	Declare_Data_Func_GENE(int, DataFillAlpha);
	Declare_Data_Func_GENE(bool, AutoRemoveFirstPointSafeButSlow);
public:
	inline void			SetDataID( int dataID, int newID){int i = GetIndex(dataID); if( i < 0 ) return; else this->m_vpPlotData[i]->SetDataID(newID);}

	void				SetScatter(int dataID);

	bool				IsAnyFlag();
	bool				IsAnyNFlag();

	void				SetOptimizeUpdateAll(bool bOptimize);

};

template<class DataT>
CDataSet<DataT>::CDataSet()
{
	SetDefaults();
}

template<class DataT>
CDataSet<DataT>::~CDataSet()
{
	DeleteAllData();
}

template<class DataT>
void	CDataSet<DataT>::SetDefaults()
{
	this->m_nCurDataID = 0;

	this->m_bMultiSelect = false;

	this->m_nReservedDataLength = 1024;
	this->m_vpPlotData.reserve(32);
	this->m_vpPlotData.clear();

	this->m_bPointSelectionMode = true;
	this->m_bExcludeDataWhenUniteColor = false;

	this->m_bOptimalCreateScreenPointsFast = false;
	this->m_bOptimizeDataDraw = false;
	this->m_bCaredDataDrawing = false;
	this->m_bRemainDrawed = false;

	this->m_bSequence = false;
	this->m_bShareX = false;

	this->m_nShowPlotDataInfoMode = kShowPlotDataInfoEveryN;
	this->m_nShowPlotDataInfoNum = 1;
	this->m_nShowPlotDataInfoDataPointStep = 32;
	tstrset(this->m_strFileSeparator, _TEXT("\r\n//##$$%%//\r\n"));
	tstrset(this->m_strDataSeparator, _TEXT("\t\t"));

	this->m_bReactData = true;

	this->m_nDealIndex = -1;

	this->m_fcnXDealer = DefXDeler;
}

template<class DataT>
void	CDataSet<DataT>::CopySettings(const CDataSet *src)
{
//	std::vector<CPlotDataImpl<DataT>* >	m_vpPlotData;
	CopyMySettings(src);

	DeleteAllData();
	this->m_vpPlotData.resize(src->GetPlotDataCount());
	for(size_t i=0; i<this->m_vpPlotData.size(); ++i)
	{
		this->m_vpPlotData[i] = new CPlotDataImpl<DataT>(0);
		this->m_vpPlotData[i]->CopySettings(src->GetAbsPlotDataConst((int)i));
		this->m_vpPlotData[i]->SetDataSet(this);
		SetPlotPointorForData((int)i);
	}
}

template<class DataT>
void	CDataSet<DataT>::CopyMySettings(const CDataSet *src)
{
	//	std::vector<CPlotDataImpl<DataT>* >	m_vpPlotData;
	DECLARE_MEMBER_SET(CurDataID, n);
	
	DECLARE_MEMBER_SET(MultiSelect, b);
	
	DECLARE_MEMBER_SET(ReservedDataLength, n);
	
	DECLARE_MEMBER_SET(PointSelectionMode, b);
	DECLARE_MEMBER_SET(ExcludeDataWhenUniteColor, b);

	DECLARE_MEMBER_SET(OptimalCreateScreenPointsFast, b);
	DECLARE_MEMBER_SET(OptimizeDataDraw, b);
	DECLARE_MEMBER_SET(CaredDataDrawing, b);
	DECLARE_MEMBER_SET(RemainDrawed, b);
	
	// For data save and load
	DECLARE_MEMBER_SET(Sequence, b);
	DECLARE_MEMBER_SET(ShareX, b);
	
	DECLARE_MEMBER_SET(ShowPlotDataInfoMode, n);
	DECLARE_MEMBER_SET(ShowPlotDataInfoNum, n);
	DECLARE_MEMBER_SET(ShowPlotDataInfoDataPointStep, n);
	
	DECLARE_MEMBER_SET(FileSeparator, str);
	DECLARE_MEMBER_SET(DataSeparator, str);
	
	DECLARE_MEMBER_SET(ReactData, b);
	DECLARE_MEMBER_SET(DealIndex, n);
}

template<class DataT>
void	CDataSet<DataT>::CopyAll(const CDataSet *src)
{
	CopyMySettings(src);

	DeleteAllData();
	this->m_vpPlotData.resize(src->GetPlotDataCount());
	for(size_t i=0; i<this->m_vpPlotData.size(); ++i)
	{
		this->m_vpPlotData[i] = new CPlotDataImpl<DataT>(0);
		this->m_vpPlotData[i]->CopyAll(src->GetAbsPlotDataConst((int)i));
		this->m_vpPlotData[i]->SetDataSet(this);
		SetPlotPointorForData((int)i);
	}
}

template<class DataT>
void	CDataSet<DataT>::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForDataSet);


	DECLARE_SERIAL_MEMBER(CurDataID, n);
	DECLARE_SERIAL_MEMBER(MultiSelect, b);
	DECLARE_SERIAL_MEMBER(ReservedDataLength, n);
	DECLARE_SERIAL_MEMBER(PointSelectionMode, b);
	DECLARE_SERIAL_MEMBER(ExcludeDataWhenUniteColor, b);

	DECLARE_SERIAL_MEMBER(OptimalCreateScreenPointsFast, b);
	DECLARE_SERIAL_MEMBER(OptimizeDataDraw, b);
	DECLARE_SERIAL_MEMBER(CaredDataDrawing, b);
	DECLARE_SERIAL_MEMBER(RemainDrawed, b);
	// For data save and load
	DECLARE_SERIAL_MEMBER(Sequence, b);
	DECLARE_SERIAL_MEMBER(ShareX, b);
	DECLARE_SERIAL_MEMBER(ShowPlotDataInfoMode, n);
	DECLARE_SERIAL_MEMBER(ShowPlotDataInfoNum, n);
	DECLARE_SERIAL_MEMBER(ShowPlotDataInfoDataPointStep, n);
	DECLARE_SERIAL_MEMBER(FileSeparator, str);
	DECLARE_SERIAL_MEMBER(DataSeparator, str);
	DECLARE_SERIAL_MEMBER(ReactData, b);
	DECLARE_SERIAL_MEMBER(DealIndex, n);

	int m_nCount = GetPlotDataCount();
	DECLARE_SERIAL_MEMBER(Count, n);
	if(m_nCount<=0)return;
	if(!ar.IsStoreing())
	{
		DeleteAllData();
		this->m_vpPlotData.resize(m_nCount);
		for(size_t i=0; i<this->m_vpPlotData.size(); ++i)
		{
			this->m_vpPlotData[i] = new CPlotDataImpl<DataT>(0);
			this->m_vpPlotData[i]->SetDataSet(this);
			SetPlotPointorForData((int)i);
		}
	}
	for(size_t i=0; i<this->m_vpPlotData.size(); ++i)
	{
		this->m_vpPlotData[i]->Serialize(ar);
	}
}


// Deletes a data set, and moves all the settings
// around in their arrays
template<class DataT>
bool	CDataSet<DataT>::DeleteData( int dataID )
{
	CGlobal::MyLock();

	bool bRet = false;

	int nIndex = GetIndex(dataID);
	if(nIndex>=0)
	{
		this->m_vpPlotData[nIndex]->DeleteData();
		this->m_vpPlotData[nIndex]->m_lnSeg.Free();
		// Delete this XYDataInfo
		delete this->m_vpPlotData[nIndex];
		this->m_vpPlotData.erase(this->m_vpPlotData.begin()+nIndex);
		bRet = true;

#ifdef _DEBUG
	_TRACE(_T("A dataset is deleted.\n"));
	TCHAR str[64];
#	if	defined(_MSC_VER) && (_MSC_VER>=1300)
	_stprintf_s(str, 64, _T("Now there is/are %d datasets in this plot.\n"), GetPlotDataCount());
#	else
	_stprintf(str, _T("Now there is/are %d datasets in this plot.\n"), GetPlotDataCount());
#	endif
	_TRACE(str);
#endif
	}
	CGlobal::MyUnlock();
	
	return bRet;
}

template<class DataT>
bool	CDataSet<DataT>::EmptyData( int dataID )
{
	int nIndex = GetIndex(dataID);
	if(nIndex<0)return false;
	CGlobal::MyLock();
	this->m_vpPlotData[nIndex]->DeleteData();
	CGlobal::MyUnlock();
	return true;
}

// Deletes every data set
template<class DataT>
void	CDataSet<DataT>::DeleteAllData( void )
{
	CGlobal::MyLock();
	bool		keepGoing = true;
	
	while( keepGoing == true && GetPlotDataCount() > 0 )
	{
		keepGoing = DeleteData( GetDataID(0) );
	}
	CGlobal::MyUnlock();
	//SetXAutoRange();
	//SetYAutoRange();
}

template<class DataT>
void	CDataSet<DataT>::DeleteAllDataExcept( int dataID )
{
	CGlobal::MyLock();

	int count = GetPlotDataCount();
	for(int i=count-1; i>=0; --i)
	{
		if(GetAbsPlotData(i)->GetDataID() != dataID) DeleteData(GetDataID(i));
	}
	CGlobal::MyUnlock();
	//SetXAutoRange();
	//SetYAutoRange();
}

template<class DataT>
void	CDataSet<DataT>::EmptyAllData( void )
{
	CGlobal::MyLock();
	for(int i=0; i<GetPlotDataCount(); ++i)
	{
		EmptyData( GetDataID(i) );
	}
	CGlobal::MyUnlock();
}

template<class DataT>
bool	CDataSet<DataT>::IsRemainNeedDraw()
{
	for(int i=0; i<GetPlotDataCount(); ++i)
	{
		if(!GetAbsPlotData(i)->IsOptimizeUpdate())
		{
			if(GetAbsPlotData(i)->IsForceUpdate())return true;
		}
	}
	return false;
}


template<class DataT>
bool	CDataSet<DataT>::SetDataModified( int dataID )
{
	int index;
	if( dataID < 0 )
	{
		for(index=0; index<(int)this->m_vpPlotData.size(); index++)
		{
			this->m_vpPlotData[index]->SetDataRangeSet(false);
			this->m_vpPlotData[index]->GetDataRange( );
		}
		// all have been modified
	}
	else
	{
		index = GetIndex(dataID);
		if(index<0)return false;
		
		this->m_vpPlotData[index]->SetDataRangeSet(false);
		this->m_vpPlotData[index]->GetDataRange( );
		// one has been modified
	}
	
	return true;
}

template<class DataT>
int		CDataSet<DataT>::GetMaxPlotDataLength()
{
	int len = 0;
	for(int i = 0; i < GetPlotDataCount(); ++i)
	{
		if((int)GetAbsData(i).size()>len)len = (int)GetAbsData(i).size();
	}
	return len;
}

template<class DataT>
bool	CDataSet<DataT>::IsEmpty()
{
	if(this->m_vpPlotData.size()<=0)return true;
	//if(GetMaxPlotDataLength()<=0)return true;
	
	return false;
}

template<class DataT>
int		CDataSet<DataT>::GetDataID( int index) const
{
	if(index<0 || index>=GetPlotDataCount())
	{
		return -1;
	}
	else
	{
		return this->m_vpPlotData[index]->GetDataID();
	}
}

template<class DataT>
int		CDataSet<DataT>::GetIndex( int dataID ) const
{
	int			i;
	
	for( i = 0; i < GetPlotDataCount(); ++i )
	{
		if( this->m_vpPlotData[i]->GetDataID() == dataID )
		{
			return i;
		}
	}
	
	return -1;
}

template<class DataT>
int		CDataSet<DataT>::GetSelectedID()
{
	int			i;
	
	for( i = 0; i < GetPlotDataCount(); ++i )
	{
		if( this->m_vpPlotData[i]->IsSelected() )
		{
			return this->m_vpPlotData[i]->GetDataID();
		}
	}
	
	return -1;
}

template<class DataT>
int		CDataSet<DataT>::GetLightedID()
{
	int			i;
	
	for( i = 0; i < GetPlotDataCount(); ++i )
	{
		if( this->m_vpPlotData[i]->IsLighted() )
		{
			return this->m_vpPlotData[i]->GetDataID();
		}
	}
	
	return -1;
}

template<class DataT>
int		CDataSet<DataT>::GetSelectedPointIdx()
{
	int dataID = GetSelectedID();
	if(dataID<0)return -1;

	return GetPlotData(dataID)->GetIdxPtSelected();
}

template<class DataT>
int		CDataSet<DataT>::GetLightedPointIdx()
{
	int dataID = GetLightedID();
	if(dataID<0)return -1;
	
	return GetPlotData(dataID)->GetIdxPtLighted();
}

template<class DataT>
const	tstring		&CDataSet<DataT>::GetDataTitle( int dataID )
{
	int i = GetIndex(dataID);
	if( i < 0 ) return CGlobal::m_strNull;
	else return this->m_vpPlotData[i]->GetTitle();
}

template<class DataT>
void		CDataSet<DataT>::SetDataTitle( int dataID, tstring title )
{
	int index = GetIndex( dataID );
	if( index < 0 || index >= GetPlotDataCount() ) return;
	this->m_vpPlotData[index]->SetTitle( title );
}

template<class DataT>
const	tstring		&CDataSet<DataT>::GetAbsDataTitle( int which )
{
	if(which<0 || which>=GetPlotDataCount()) return CGlobal::m_strNull;
	else return this->m_vpPlotData[which]->GetTitle();
}

template<class DataT>
void		CDataSet<DataT>::SetAbsDataTitle( int which, tstring title )
{
	if(which<0 || which>=GetPlotDataCount()) return;
	else this->m_vpPlotData[which]->SetTitle( title );
}

template<class DataT>
const	tstring		&CDataSet<DataT>::GetAbsDataAppendix( int which )
{
	if(which<0 || which>=GetPlotDataCount()) return CGlobal::m_strNull;
	else return this->m_vpPlotData[which]->GetAppendix();
}

template<class DataT>
const	tstring		&CDataSet<DataT>::GetAbsVisibleDataTitle( int which )
{
	int nIndex = GetIndexFromVisible(which);
	if(nIndex>=0)
		return this->m_vpPlotData[nIndex]->GetTitle();
	else
		return CGlobal::m_strNull;;
}

template<class DataT>
void		CDataSet<DataT>::SetAbsVisibleDataTitle( int which, tstring title )
{
	int nIndex = GetIndexFromVisible(which);
	if(nIndex>=0)
		this->m_vpPlotData[nIndex]->SetTitle(title);
}

template<class DataT>
const	tstring		&CDataSet<DataT>::GetAbsShownDataTitle( int which )
{
	int nIndex = GetIndexFromShown(which);
	if(nIndex>=0)
		return this->m_vpPlotData[nIndex]->GetTitle();
	else
		return CGlobal::m_strNull;;
}

template<class DataT>
void		CDataSet<DataT>::SetAbsShownDataTitle( int which, tstring title )
{
	int nIndex = GetIndexFromShown(which);
	if(nIndex>=0)
		this->m_vpPlotData[nIndex]->SetTitle(title);
}

template<class DataT>
const	tstring		&CDataSet<DataT>::GetAbsVisibleDataAppendix( int which )
{
	int nIndex = GetIndexFromVisible(which);
	if(nIndex>=0)
		return this->m_vpPlotData[nIndex]->GetAppendix();
	else
		return CGlobal::m_strNull;;
}

template<class DataT>
const	tstring		&CDataSet<DataT>::GetAbsShownDataAppendix( int which )
{
	int nIndex = GetIndexFromShown(which);
	if(nIndex>=0)
		return this->m_vpPlotData[nIndex]->GetAppendix();
	else
		return CGlobal::m_strNull;;
}

template<class DataT>
CPlotDataImpl<DataT>	*CDataSet<DataT>::GetPlotData(int dataID)
{
	int index = GetIndex(dataID);
	if( index < 0 || index >= GetPlotDataCount() ) return NULL;
	return this->m_vpPlotData[index];
}

template<class DataT>
CPlotDataImpl<DataT>	*CDataSet<DataT>::GetAbsPlotData(int nIndex)
{
	if( nIndex < 0 || nIndex >= GetPlotDataCount() ) return NULL;
	return this->m_vpPlotData[nIndex];
}

template<class DataT>
CPlotDataImpl<DataT>	*CDataSet<DataT>::GetAbsPlotDataConst(int nIndex)const
{
	if( nIndex < 0 || nIndex >= GetPlotDataCount() ) return NULL;
	return this->m_vpPlotData[nIndex];
}

template<class DataT>
CPlotDataImpl<DataT>	*CDataSet<DataT>::GetAbsVisiblePlotData(int nIndex)
{
	int nWhich = GetIndexFromVisible(nIndex);
	if(nWhich>=0)
		return this->m_vpPlotData[nWhich];
	else
		return 0;
}

template<class DataT>
CPlotDataImpl<DataT>	*CDataSet<DataT>::GetAbsShownPlotData(int nIndex)
{
	int nWhich = GetIndexFromShown(nIndex);
	if(nWhich>=0)
		return this->m_vpPlotData[nWhich];
	else
		return 0;
}

template<class DataT>
bool	CDataSet<DataT>::GetPlotDataP(int dataID, double *pX, double *pY, int &len)
{
	int index=GetIndex(dataID);
	if(index<0)return false;
	return GetAbsPlotData(index, pX, pY, len);
}

template<class DataT>
bool	CDataSet<DataT>::GetAbsPlotDataP(int nIndex, double *pX, double *pY, int &len)
{
	if(nIndex<0 || nIndex>=GetPlotDataCount())return false;
	int i, datalen=(int)GetAbsData(nIndex).size();
	for(i=0; i<min(len, datalen); ++i)
	{
		pX[i] = GetAbsData(nIndex)[i].val[0];
		pY[i] = GetAbsData(nIndex)[i].val[1];
	}
	if(datalen<len)
	{
		len=datalen;
	}
	return true;
}

template<class DataT>
const vector<DataT, AlignedAllocator<DataT> > &CDataSet<DataT>::GetData( int dataID ) const
{
	int index=GetIndex(dataID);
	if(index<0)index=0;
	return this->m_vpPlotData[index]->GetDataConst();
}

template<class DataT>
const vector<DataT, AlignedAllocator<DataT> > &CDataSet<DataT>::GetAbsData( int which ) const
{
	if(which<0 || which>=GetPlotDataCount())which=0;
	return this->m_vpPlotData[which]->GetDataConst();
}

template<class DataT>
const vector<DataT, AlignedAllocator<DataT> > &CDataSet<DataT>::GetAbsVisibleData( int which ) const
{
	int nIndex = GetIndexFromVisible(which);
	if(nIndex<0)nIndex=0;
	return this->m_vpPlotData[nIndex]->GetDataConst();
}

template<class DataT>
const vector<DataT, AlignedAllocator<DataT> > &CDataSet<DataT>::GetAbsShownData( int which ) const
{
	int nIndex = GetIndexFromShown(which);
	if(nIndex<0)nIndex=0;
	return this->m_vpPlotData[nIndex]->GetDataConst();
}

template<class DataT>
void	CDataSet<DataT>::UpdateDataRange(double val, int nWhich, int nWhichDim)
{
	if(nWhich<0 || nWhich>=GetPlotDataCount())return;
	if(nWhichDim<0 || nWhichDim>=sizeof(DataT)/sizeof(double))return;
	if(!this->m_vpPlotData[nWhich]->IsDataRangeSet())
	{
		this->m_vpPlotData[nWhich]->GetDataRange();
		this->m_vpPlotData[nWhich]->SetDataRangeSet(true);
	}
	this->m_vpPlotData[nWhich]->UpdateRange(val, nWhichDim);
}

template<class DataT>
void	CDataSet<DataT>::UpdateDataRanges(DataT dtVal, int nWhich)
{
	if(nWhich<0 || nWhich>=GetPlotDataCount())return;
	if(GetAbsData(nWhich).size()<=1)
	{
		this->m_vpPlotData[nWhich]->SetDataRangeSet(false);
	}
//	UpdateXDataRange(dtVal.val[0], nWhich);
//	UpdateYDataRange(dtVal.val[1], nWhich);
	this->m_vpPlotData[nWhich]->UpdateRange(dtVal);
}

template<class DataT>
void	CDataSet<DataT>::UpdateDataRanges(vector<DataT, AlignedAllocator<DataT> > vData, int nWhich)
{
	if(nWhich<0 || nWhich>=GetPlotDataCount())return;
	if(vData.size()==0)return;
	DataT dMin, dMax;
	size_t i, j;
	for(j=0; j<sizeof(DataT)/sizeof(double); ++j)
	{
		dMin.val[j] = fMaxVal;
		dMax.val[j] = -fMaxVal;
	}
	for(i=0; i<vData.size(); ++i)
	{
		for(j=0; j<sizeof(DataT)/sizeof(double); ++j)
		{
			if(vData[i].val[j]<dMin.val[j])dMin.val[j]=vData[i].val[j];
			if(vData[i].val[j]>dMax.val[j])dMax.val[j]=vData[i].val[j];
		}
	}
	GetAbsPlotData(nWhich)->UpdateRange(dMin);
	GetAbsPlotData(nWhich)->UpdateRange(dMax);
}

template<class DataT>
void	CDataSet<DataT>::UpdateDataRangeByRemove(double val, int nWhich, int nWhichDim)
{
	if(nWhich<0 || nWhich>=GetPlotDataCount())return;
	if(nWhichDim<0 || nWhichDim>=sizeof(DataT)/sizeof(double))return;
	if(!this->m_vpPlotData[nWhich]->IsDataRangeSet())
	{
		this->m_vpPlotData[nWhich]->GetDataRange();
		this->m_vpPlotData[nWhich]->SetDataRangeSet(true);
	}
	if(val==this->m_vpPlotData[nWhich]->GetDataRange1D(nWhichDim)[0] || val==this->m_vpPlotData[nWhich]->GetDataRange1D(nWhichDim)[1])
	{
		this->m_vpPlotData[nWhich]->GetDataRange(nWhichDim);
	}
}

template<class DataT>
void	CDataSet<DataT>::UpdateDataRangesByRemove(DataT dtVal, int nWhich)
{
	if(nWhich<0 || nWhich>=GetPlotDataCount())return;
	if(GetAbsData(nWhich).size()<=1)
	{
		this->m_vpPlotData[nWhich]->SetDataRangeSet(false);
	}
	//UpdateXDataRangeByRemove(dtVal.val[0], nWhich);
	//UpdateYDataRangeByRemove(dtVal.val[1], nWhich);
	UpdateDataRangeByRemove(dtVal.val[0], nWhich, 0);
	UpdateDataRangeByRemove(dtVal.val[1], nWhich, 1);
}

template<class DataT>
void	CDataSet<DataT>::GetDataRange( int dataID )
{
	int index = GetIndex(dataID);
	if(index<0)return;

	this->m_vpPlotData[index]->GetDataRange();
}

template<class DataT>
void	CDataSet<DataT>::ForceAllDataUpdate(bool bUpdate)
{
	for(int i=0; i<GetPlotDataCount(); ++i)
	{
		if(GetAbsPlotData(i))GetAbsPlotData(i)->SetForceUpdate(bUpdate);
	}
}

template<class DataT>
void	CDataSet<DataT>::UnsetPlotDataDragMode()
{
	unsigned int i;
	for(i=0; i<this->m_vpPlotData.size(); ++i)
	{
		this->m_vpPlotData[i]->m_bDragMode = false;
	}
}

template<class DataT>
bool	CDataSet<DataT>::SetPlotDataOffset(int dataID, double offsetx, double offsety)
{
	int index = GetIndex(dataID);
	if(index < 0)return false;
	
	double dx0, dy0;
	dx0 = this->m_vpPlotData[index]->m_fOffsetX;
	dy0 = this->m_vpPlotData[index]->m_fOffsetY;
	
	double dx, dy;
	dx = offsetx - dx0;
	dy = offsety - dy0;
	
	CPlotDataImpl<DataT> *pDataSet = GetAbsPlotData(index);
	for(int i=0; i<(int)pDataSet->GetDataCount(); ++i)
	{
		pDataSet->GetData()[i].val[0] += dx;
		pDataSet->GetData()[i].val[1] += dy;
	}
	this->m_vpPlotData[index]->m_fOffsetX = offsetx;
	this->m_vpPlotData[index]->m_fOffsetY = offsety;
	
	if(fabs(dx)>fMinVal || fabs(dy)>fMinVal)
	{
		this->m_vpPlotData[index]->m_bDragMoved = true;
	}
	
	return true;
}

template<class DataT>
double	CDataSet<DataT>::GetPlotDataOffsetX(int dataID)
{
	int index = GetIndex(dataID);
	if(index < 0)return 0;
	
	return this->m_vpPlotData[index]->m_fOffsetX;
}

template<class DataT>
double	CDataSet<DataT>::GetPlotDataOffsetY(int dataID)
{
	int index = GetIndex(dataID);
	if(index < 0)return 0;
	
	return this->m_vpPlotData[index]->m_fOffsetY;
}

template<class DataT>
double	CDataSet<DataT>::GetMinOffsetX()
{
	double offset = fMaxVal;
	int i;
	for(i=0; i<GetPlotDataCount(); ++i)
	{
		if(this->m_vpPlotData[i]->m_fOffsetX<offset)offset = this->m_vpPlotData[i]->m_fOffsetX;
	}
	return offset;
}

template<class DataT>
double	CDataSet<DataT>::GetMinOffsetY()
{
	double offset = fMaxVal;
	int i;
	for(i=0; i<GetPlotDataCount(); ++i)
	{
		if(this->m_vpPlotData[i]->m_fOffsetY<offset)offset = this->m_vpPlotData[i]->m_fOffsetY;
	}
	return offset;
}

template<class DataT>
double	CDataSet<DataT>::GetMaxOffsetX()
{
	double offset = -fMaxVal;
	int i;
	for(i=0; i<GetPlotDataCount(); ++i)
	{
		if(this->m_vpPlotData[i]->m_fOffsetX>offset)offset = this->m_vpPlotData[i]->m_fOffsetX;
	}
	return offset;
}

template<class DataT>
double	CDataSet<DataT>::GetMaxOffsetY()
{
	double offset = -fMaxVal;
	int i;
	for(i=0; i<GetPlotDataCount(); ++i)
	{
		if(this->m_vpPlotData[i]->m_fOffsetY>offset)offset = this->m_vpPlotData[i]->m_fOffsetY;
	}
	return offset;
}

template<class DataT>
void	CDataSet<DataT>::ResetPlotDataOffset(int dataID)
{
	SetPlotDataOffset(dataID, 0.0, 0.0);
}

template<class DataT>
void	CDataSet<DataT>::RessetAllPlotDataOffset()
{
	for(int i=0; i<GetPlotDataCount(); ++i)
	{
		SetPlotDataOffset(GetDataID(i), 0.0, 0.0);
	}
}

template<class DataT>
bool	CDataSet<DataT>::MovePlotData(int dataID, double offsetx, double offsety)
{
	int index = GetIndex(dataID);
	if(index < 0)return false;
	
	for(int i=0; i<(int)GetAbsData(index).size(); ++i)
	{
		GetAbsPlotData(index)->GetData()[i].val[0] += offsetx;
		GetAbsPlotData(index)->GetData()[i].val[1] += offsety;
	}
	return true;
}

template<class DataT>
double		CDataSet<DataT>::GetValueFromX(double x, int which)
{
	if(which<0 || which>=GetPlotDataCount())return 0.0;
	
	if(x < GetAbsData(which)[0].val[0])return GetAbsData(which)[0].val[1];
	for(int i=0; i<(int)GetAbsData(which).size(); ++i)
	{
		if(x>=GetAbsData(which)[i].val[0] && x<=GetAbsData(which)[i+1].val[0])
		{
			double x1, x2, y1, y2;
			x1 = GetAbsData(which)[i].val[0];
			x2 = GetAbsData(which)[i+1].val[0];
			y1 = GetAbsData(which)[i].val[1];
			y2 = GetAbsData(which)[i+1].val[1];
			if(x1==x2)return y1;
			return y1+(x-x1)*(y2-y1)/(x2-x1);
		}
	}
	return GetAbsData(which).back().val[1];
}

template<class DataT>
int		CDataSet<DataT>::GetInvisibleCountBelow(int nIndex)
{
	if(nIndex<0 || nIndex>=GetPlotDataCount())return 0;

	int count=0;
	for(int i=0; i<nIndex; ++i)
	{
		if(!GetAbsPlotData(i)->IsVisible())count++;
	}
	return count;
}

template<class DataT>
int		CDataSet<DataT>::GetHiddenCountBelow(int nIndex)
{
	if(nIndex<0 || nIndex>=GetPlotDataCount())return 0;
	
	int count=0;
	for(int i=0; i<nIndex; ++i)
	{
		if(!GetAbsPlotData(i)->IsVisible() || GetAbsPlotData(i)->GetDataCount()==0)count++;
	}
	return count;
}

template<class DataT>
int		CDataSet<DataT>::GetIndexOfFirstVisiblePlotData()
{
	int index = -1;
	for(int i=0; i<GetPlotDataCount(); ++i)
	{
		if(this->m_vpPlotData[i]->IsVisible())
		{
			index = i;
			break;
		}
	}
	return index;
}

template<class DataT>
int		CDataSet<DataT>::GetIndexOfLastVisiblePlotData()
{
	int index = -1;
	for(int i=GetPlotDataCount()-1; i>=0; i--)
	{
		if(this->m_vpPlotData[i]->IsVisible())
		{
			index = i;
			break;
		}
	}
	return index;
}

template<class DataT>
int		CDataSet<DataT>::GetIndexOfNextVisiblePlotData(int idxCurr)
{
	int index = -1;
	if(idxCurr >= GetPlotDataCount())
	{
		return -1;
	}
	index = (idxCurr<0)?0:idxCurr+1;
	while(!IsVisible(GetDataID(index)))
	{
		index++;
		if(index >= GetPlotDataCount())
		{
			index = -1;
			break;
		}
	}
	return index;	
}

template<class DataT>
int		CDataSet<DataT>::GetIndexOfPrevVisiblePlotData(int idxCurr)
{
	int index = -1;
	if(idxCurr >= GetPlotDataCount())
	{
		return -1;
	}
	index = (idxCurr<0)?GetPlotDataCount()-1:idxCurr-1;
	while(!IsVisible(GetDataID(index)))
	{
		index--;
		if(index <0)
		{
			index = -1;
			break;
		}
	}
	return index;
}

template<class DataT>
int		CDataSet<DataT>::GetVisiblePlotDataCount()
{
	int count = 0;
	for(int i=0; i<GetPlotDataCount(); ++i)
	{
		if(this->m_vpPlotData[i]->IsVisible())
			count++;
	}
	return count;
}

template<class DataT>
int		CDataSet<DataT>::GetVisibleIndex(int nIndex)
{
	if(nIndex<0 || nIndex>=GetPlotDataCount())return -1;

	if(!this->m_vpPlotData[nIndex]->IsVisible())return -1;

	return nIndex - GetInvisibleCountBelow(nIndex);
}

template<class DataT>
int		CDataSet<DataT>::GetIndexFromVisible(int nVisibleIndex)
{
	if(nVisibleIndex<0 || nVisibleIndex>=GetVisiblePlotDataCount())return -1;

	for(int i=0; i<GetPlotDataCount(); ++i)
	{
		if(GetVisibleIndex(i) == nVisibleIndex)return i;
	}
	return -1;
}

template<class DataT>
int		CDataSet<DataT>::GetShownPlotDataCount()
{
	int count = 0;
	for(int i=0; i<GetPlotDataCount(); ++i)
	{
		if(this->m_vpPlotData[i]->IsVisible() && this->m_vpPlotData[i]->GetDataCount()>0)
			count++;
	}
	return count;
}

template<class DataT>
int		CDataSet<DataT>::GetShownIndex(int nIndex)
{
	if(nIndex<0 || nIndex>=GetPlotDataCount())return -1;

	if(!this->m_vpPlotData[nIndex]->IsVisible() || this->m_vpPlotData[nIndex]->GetDataCount()<=0)return -1;
	
	return nIndex - GetHiddenCountBelow(nIndex);
}

template<class DataT>
int		CDataSet<DataT>::GetIndexFromShown(int nShownIndex)
{
	if(nShownIndex<0 || nShownIndex>=GetShownPlotDataCount())return -1;
	
	for(int i=0; i<GetPlotDataCount(); ++i)
	{
		if(GetShownIndex(i) == nShownIndex)return i;
	}
	return -1;
}

template<class DataT>
int		CDataSet<DataT>::GetDataIDByTitle(tstring title)
{
	if(title.length()<=0)return -1;
	int index = GetIndexByTitle(title);
	return GetDataID(index);
}

template<class DataT>
int		CDataSet<DataT>::GetIndexByTitle(tstring title)
{
	if(title.length()<=0)return -1;
	for(int i=0; i<GetPlotDataCount(); ++i)
	{
		if(GetAbsDataTitle(i) == title)
		{
			return i;
		}
	}
	return -1;
}

template<class DataT>
CPlotDataImpl<DataT>	*CDataSet<DataT>::GetPlotDataByTitle( tstring title )
{
	if(title.length()<=0)return 0;
	
	int index = GetIndexByTitle(title);
	if(index<0)return 0;
	return GetAbsPlotData(index);
}

template<class DataT>
void	CDataSet<DataT>::SetMaxPoints(int nPoints)
{
	for(int i=0; i<GetPlotDataCount(); ++i)
	{
		GetAbsPlotData(i)->SetMaxPoints(nPoints);
	}
}

template<class DataT>
void	CDataSet<DataT>::SetMaxPointsReset(bool bReset)
{
	for(int i=0; i<GetPlotDataCount(); ++i)
	{
		GetAbsPlotData(i)->SetMaxPointsReset(bReset);
	}
}

template<class DataT>
void	CDataSet<DataT>::SetScatter(int dataID)
{
	int nIndex = GetIndex(dataID); 
	if( nIndex < 0 ) return;
	
	SetPlotType(dataID, kXYPlotScatter);
	SetMarkerShow(dataID, true);
	SetMarkerFrequency(dataID, 1);
	if(GetMarkerType(dataID)==kXYMarkerNone)SetMarkerType(dataID, kXYMarkerCircle);
}

template<class DataT>
bool	CDataSet<DataT>::IsAnyFlag()
{
	for(int i=0; i<GetPlotDataCount(); ++i)
	{
		if(GetAbsPlotData(i)->IsFlag())return true;
	}
	return false;
}

template<class DataT>
bool	CDataSet<DataT>::IsAnyNFlag()
{
	for(int i=0; i<GetPlotDataCount(); ++i)
	{
		if(!GetAbsPlotData(i)->IsFlag())return true;
	}
	return false;
}

template<class DataT>
void	CDataSet<DataT>::SetOptimizeUpdateAll(bool bOptimize)
{
	for(int i=0; i<GetPlotDataCount(); ++i)
	{
		GetAbsPlotData(i)->SetOptimizeUpdate(bOptimize);
	}
}

Declare_Namespace_End
