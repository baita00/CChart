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
#include "DataSet.h"

//#include "../Accessary/grid_lib/grid_lib.h"
#include "PlotData/PlotDataInterConnectImpl.h"
#include "PlotData/PlotDataSequencyImpl.h"

//using namespace NsMyGrid;

#if defined(_MSC_VER) && (_MSC_VER>=1400)
#	include <omp.h>
#endif

Declare_Namespace_CChart

#define  AddSeries AddCurve

template<class PlotImplT>
class CDataSetImpl : public CDataSet<DataPoint2D>,
					 public CPlotDataInterConnectImpl<CDataSetImpl<PlotImplT> >,
					 public CPlotDataSequencyImpl<CDataSetImpl<PlotImplT> >
{
public:
	CDataSetImpl();
	virtual ~CDataSetImpl();
	DECLARE_SETTING_FUNCS(CDataSetImpl<PlotImplT>);
	DECLARE_MYSERIAL(CDataSetImpl<PlotImplT>);

public:
	virtual	void		GetRangeZoomFactor(double *fact);
	CPlotBasicImpl		*GetSafePlotBasicImpl(CPlotImpl *pPlotImpl){return (CPlotBasicImpl*)(PlotImplT*)pPlotImpl;}
	void				SetPlotPointorForData(int index){if(index<0 || index>=GetPlotDataCount())return; PlotImplT* pT = static_cast<PlotImplT*>(this); GetAbsPlotData(index)->SetPlot(pT);}
	PlotImplT			*GetPlotByData(){PlotImplT* pT = static_cast<PlotImplT*>(this); return pT;}

public:
	void				SetPlotColors();
	void				SetPlotLineStyles();
	void				SetPlotLineSizes();

public:
	void				DrawDataSet(HDC hDC, const double **ppfRange);
	virtual	void		DrawPlotDataEach(HDC hDC, const double **ppfRange);
	virtual	void		DrawSinglePlotData(int which, HDC hDC, const double **ppfRange);

public:
	void				SetDataDragMode( int dataID, bool bDrag, POINT pointStart );
	void				SetDataDragMode( int dataID, bool drag );

public:
	void				ResizePlotDatas( int nCount );
	int					AddEmpty();
	int					AddCurve()
	{
		return AddEmpty();
	}
	int					AddCurve( MyVData2D &vData );
	int					AddCurve( DataPoint2D *pData, int nLen)
	{
		CGlobal::MyLock();
		MyVData2D vData;
		vData.resize(nLen);
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
		memcpy_s(&vData[0], nLen*sizeof(DataPoint2D), pData, nLen*sizeof(DataPoint2D));
#else
		memcpy(&vData[0], pData, nLen*sizeof(DataPoint2D));
#endif
		int dataID = AddCurve(vData);
		CGlobal::MyUnlock();
		return dataID;
	}
	int					AddCurve( tstring *pStrTime, const tstring &fmt, double *pY, int nLen )
	{
		return AddCurveByStrTime(pStrTime, fmt, pY, nLen);
	}
	int					AddCurveByStrTime( tstring *pStrTime, const tstring &fmt, double *pY, int nLen );
	int					AddCurve(double *pX, double (*func)(double x), int nLen);
	int					AddCurve(double *pV, double (*funcx)(double v), double (*funcy)(double v),int nLen);
	int					AddCurve(double *pY, int nLen);
	int					AddCurve(vector<double> &vY);
	int					AddCurve(vector<double> &vY, int nMaxLen)
	{
		if((int)vY.size()<nMaxLen || nMaxLen<=0)
		{
			return AddCurve(vY);
		}
		else
		{
			vector<double> v1;
			v1.resize(nMaxLen);
			copy(vY.begin(), vY.begin()+nMaxLen, v1.begin());
			return AddCurve(v1);
		}
	}
	template<typename T1, typename T2>
	int					AddCurve( vector<T1> &vX, vector<T2> &vY )
	{
		if(vX.size()<=0 || vY.size()<=0 )
		{
			CGlobal::SetLastError(_TEXT("The input data vector length is zero."));
			return -1;
		}
		CGlobal::MyLock();
		MyVData2D vData;
		if(this->m_nReservedDataLength>0)
		{
			vData.reserve(this->m_nReservedDataLength);
		}
		
		int nLen = (int)min(vX.size(), vY.size());
		vData.resize(nLen);
#if defined(_MSC_VER) && (_MSC_VER>=1400) && defined(_OPENMP)
#	pragma omp parallel for
#endif
		for(int i=0;i<nLen;++i)
		{
			vData[i].def.x = vX[i];
			vData[i].def.y = vY[i];
		}
		int dataID = AddCurve(vData);
		CGlobal::MyUnlock();
		return dataID;
	}
	template<typename T1, typename T2>
	int					AddCurve( T1 *pX, T2 *pY, int nLen )
	{
		if(!pX || !pY || nLen<=0)
		{
			CGlobal::SetLastError(_TEXT("The input data array length is zero."));
			return -1;
		}

		CGlobal::MyLock();
		MyVData2D vData;
		if(this->m_nReservedDataLength>0)
		{
			vData.reserve(this->m_nReservedDataLength);
		}
		
		vData.resize(nLen);
#if defined(_MSC_VER) && (_MSC_VER>=1400) && defined(_OPENMP)
#	pragma omp parallel for
#endif
		for(int i=0;i<nLen;++i)
		{
			vData[i].def.x = pX[i];
			vData[i].def.y = pY[i];
		}
		int dataID = AddCurve(vData);
		CGlobal::MyUnlock();

		return dataID;
	}
	template<typename T1, typename T2>
	int					AddCurve( T1 *pX, T2 *pY, double *pErrLB, double *pErrUB, int nLen )
	{		
		if(!pX || !pY || nLen<=0)
		{
			CGlobal::SetLastError(_TEXT("The input data array length is zero."));
			return -1;
		}

		CGlobal::MyLock();
		
		MyVData2D vData;
		DataPoint2D dp;
		vector<double> vlb, vub;
		if(GetReservedDataLength()>0)
		{
			vData.reserve(GetReservedDataLength());
			vlb.reserve(GetReservedDataLength());
			vub.reserve(GetReservedDataLength());
		}
		vData.resize(nLen);
		vlb.resize(nLen);
		vub.resize(nLen);
#if defined(_MSC_VER) && (_MSC_VER>=1400) && defined(_OPENMP)
#	pragma omp parallel for
#endif
		for(int i=0;i<nLen;++i)
		{
			vData[i].def.x = pX[i];
			vData[i].def.y = pY[i];
			vlb[i] = pErrLB[i];
			vub[i] = pErrUB[i];
		}
		int dataID = AddCurve(vData);

		GetPlotData(dataID)->SetLBound(vlb);
		GetPlotData(dataID)->SetUBound(vub);
		GetPlotData(dataID)->SetErrorBarMode(true);
		
		GetPlotData(dataID)->SetDataRangeSet(false);
		GetDataRange(dataID);

		CGlobal::MyUnlock();
		
		return dataID;
	}
	template<typename T1, typename T2>
	int					AddCurve( T1 *pX, T2 *pY, double *pErrB, int nLen )
	{
		return AddCurve(pX, pY, pErrB, pErrB, nLen);
	}
	int					AddCurveMerged( double *pXY, int nLen )
	{
		//MyVData2D vData((DataPoint2D*)pXY, (DataPoint2D*)pXY+nLen);
		MyVData2D vData;
		if(this->m_nReservedDataLength>0)
		{
			vData.reserve(this->m_nReservedDataLength);
		}
		vData.resize(nLen);
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
		memcpy_s(&vData[0], nLen*sizeof(DataPoint2D), pXY, nLen*sizeof(DataPoint2D));
#else
		memcpy(&vData[0], pXY, nLen*sizeof(DataPoint2D));
#endif
		return AddCurve(vData);
	}
	template<typename T1, typename T2>
	int					UpdateCurve( int dataID, T1 *pX, T2 *pY, int nLen )
	{
		if(GetIndex(dataID)<0)
		{
			CGlobal::SetLastError(_TEXT("The dataID is invalid."));
			return -1;
		}
		if(!pX || !pY || nLen<=0)
		{
			CGlobal::SetLastError(_TEXT("The input data array length is zero."));
			return -1;
		}
		
		CGlobal::MyLock();
		MyVData2D vData;
		if(this->m_nReservedDataLength>0)
		{
			vData.reserve(this->m_nReservedDataLength);
		}
		
		vData.resize(nLen);
#if defined(_MSC_VER) && (_MSC_VER>=1400) && defined(_OPENMP)
#	pragma omp parallel for
#endif
		for(int i=0;i<nLen;++i)
		{
			vData[i].def.x = pX[i];
			vData[i].def.y = pY[i];
		}
		int ret = SetData(dataID, vData);
		CGlobal::MyUnlock();
		return ret;
	}
	int					UpdateCurveMerged( int dataID, double *pXY, int nLen )
	{
		if(GetIndex(dataID)<0)
		{
			CGlobal::SetLastError(_TEXT("The dataID is invalid."));
			return -1;
		}
		if(!pXY || nLen<=0)
		{
			CGlobal::SetLastError(_TEXT("The input data array length is zero."));
			return -1;
		}
		
		CGlobal::MyLock();
		MyVData2D vData((DataPoint2D*)pXY, (DataPoint2D*)pXY+nLen);
// 		MyVData2D vData;
// 		if(m_nReservedDataLength>0)
// 		{
// 			vData.reserve(m_nReservedDataLength);
// 		}
// 		vData.resize(nLen);
// 		memcpy(&vData[0], pXY, nLen*sizeof(DataPoint2D));
		int ret = SetData(dataID, vData);
		CGlobal::MyUnlock();
		return ret;
	}

	int					UpdateCurveMerged( int dataID, double *pXY, int nLen, double *xRange, double *yRange )
	{
		PlotImplT* pT = static_cast<PlotImplT*>(this);
		int index = GetIndex(dataID);
		if(index<0)
		{
			CGlobal::SetLastError(_TEXT("The dataID is invalid."));
			return -1;
		}
		if(!pXY || nLen<=0)
		{
			CGlobal::SetLastError(_TEXT("The input data array length is zero."));
			return -1;
		}
		
		CGlobal::MyLock();
		MyVData2D vData((DataPoint2D*)pXY, (DataPoint2D*)pXY+nLen);
// 		MyVData2D vData;
// 		if(m_nReservedDataLength>0)
// 		{
// 			vData.reserve(m_nReservedDataLength);
// 		}
// 		vData.resize(nLen);
// 		memcpy(&vData[0], pXY, nLen*sizeof(DataPoint2D));

		bool bSet = this->m_vpPlotData[index]->SetData( vData );
		if( bSet )
		{
			this->m_vpPlotData[index]->SetXDataRange(xRange);
			this->m_vpPlotData[index]->SetYDataRange(yRange);
			this->m_vpPlotData[index]->SetDataRangeSet(true);
			pT->SetNewDataComming(true);
			this->m_vpPlotData[index]->SetSorted(false);
			this->m_vpPlotData[index]->m_bForceUpdate = true;
			//m_bRangeChanged = true;
		}
		CGlobal::MyUnlock();
		return bSet ? dataID : -1; // [FIX GH6] report SetData failure
	}

	// no range update!!!
	template<typename T1, typename T2>
	int					ReplaceCurve( int dataID, T1 *pX, T2 *pY, int nLen )
	{
		int index = GetIndex(dataID);
		if(index<0)
		{
			CGlobal::SetLastError(_TEXT("The dataID is invalid."));
			return -1;
		}
		if(!pX || !pY || nLen<=0)
		{
			CGlobal::SetLastError(_TEXT("The input data array length is zero."));
			return -1;
		}
		
		CGlobal::MyLock();
		MyVData2D *pvData = new MyVData2D;
		if(this->m_nReservedDataLength>0)
		{
			pvData->reserve(this->m_nReservedDataLength);
		}
		
		pvData->resize(nLen);
#if defined(_MSC_VER) && (_MSC_VER>=1400) && defined(_OPENMP)
#	pragma omp parallel for
#endif
		for(int i=0;i<nLen;++i)
		{
			(*pvData)[i].def.x = pX[i];
			(*pvData)[i].def.y = pY[i];
		}

		if(GetPlotData(dataID)->SetData(pvData))
		{
//			m_vpPlotData[index]->SetXDataRange(xRange);
//			m_vpPlotData[index]->SetYDataRange(yRange);
//			m_vpPlotData[index]->SetDataRangeSet(true);
//			pT->SetNewDataComming(true);
//			m_vpPlotData[index]->SetSorted(false);
			this->m_vpPlotData[index]->m_bForceUpdate = true;
		}
		CGlobal::MyUnlock();
		return dataID;
	}
	
	int					ReplaceCurveMerged( int dataID, double *pXY, int nLen )
	{
		int index = GetIndex(dataID);
		if(index<0)
		{
			CGlobal::SetLastError(_TEXT("The dataID is invalid."));
			return -1;
		}
		if(!pXY || nLen<=0)
		{
			CGlobal::SetLastError(_TEXT("The input data array length is zero."));
			return -1;
		}
		
		CGlobal::MyLock();
		MyVData2D *pvData = new MyVData2D;
		if(this->m_nReservedDataLength>0)
		{
			pvData->reserve(this->m_nReservedDataLength);
		}
		pvData->resize(nLen);

#if	defined(_MSC_VER) && (_MSC_VER>=1300)
		memcpy_s(&((*pvData)[0]), nLen*sizeof(DataPoint2D), pXY, nLen*sizeof(DataPoint2D));
#else
		memcpy(&((*pvData)[0]), pXY, nLen*sizeof(DataPoint2D));
#endif
		
		if(GetPlotData(dataID)->SetData(pvData))
		{
			this->m_vpPlotData[index]->m_bForceUpdate = true;
		}
		CGlobal::MyUnlock();
		return dataID;
	}
	
	template<typename T1, typename T2>
	int					AddPoint(T1 x, T2 y, int nWhich = 0)
	{
		if(nWhich < 0 || nWhich > GetPlotDataCount())
		{
			CGlobal::SetLastError(_TEXT("The data index is invalid."));
			return -1;
		}

		CGlobal::MyLock();

		int dataID;
		
		DataPoint2D dp2d={x, y};
		dataID = AddPointFinal(dp2d, nWhich);
		
		CGlobal::MyUnlock();
		return dataID;
	}

// 	template<typename T1, typename T2>
// 	int					AddPoint(T1 x, T2 y)
// 	{
// 		CGlobal::MyLock();
// 		int dataID;
// 		dataID = AddPoint(x, y, 0);
// 		CGlobal::MyUnlock();
// 		return dataID;
// 	}
	
	template<typename T1>
	int					AddPoint( T1 y )
	{
		CGlobal::MyLock();
		int dataID;
		double x = (GetPlotDataCount() <= 0)?1.0:(GetAbsData(0).back().val[0] + 1);
		dataID = AddPoint(x, y);
		CGlobal::MyUnlock();
		return dataID;
	}
	int					AddPoint( const tstring &strTime, const tstring &fmt, double y, int nWhich )
	{
		return AddPointByStrTime(strTime, fmt, y, nWhich);
	}
	int					AddPointByStrTime( const tstring &strTime, const tstring &fmt, double y, int nWhich );
	int					AddPointByStrTime( const tstring &strTime, const tstring &fmt, double y)
	{
		return AddPointByStrTime(strTime, fmt, y, 0);
	}
	int					AddPointMerged(double *data, int nWhich=0)
	{
		if(nWhich < 0 || nWhich > GetPlotDataCount())
		{
			CGlobal::SetLastError(_TEXT("The data index is invalid."));
			return -1;
		}
		
		CGlobal::MyLock();
		
		int dataID;
		
		DataPoint2D dp2d={data[0], data[1]};
		dataID = AddPointFinal(dp2d, nWhich);
		
		CGlobal::MyUnlock();
		return dataID;
	}

	template<typename T1, typename T2>
	int					AddPointEquidistant (T1 x, T2 y, int nWhich)
	{
		CGlobal::MyLock();
		int dataID = AddPoint(x, y, nWhich); // [FIX GH1] point must target nWhich, not default curve 0		
		if(dataID>=0 && GetPlotData(dataID)->GetData().size()>2)
		{
			GetData(nWhich).back().def.y = GetData(nWhich)[GetData(nWhich).size()-2].def.y + GetData(nWhich)[1].def.y - GetData(nWhich)[0].def.y;
		}
		CGlobal::MyUnlock();
		return dataID;
	}

	template<typename T1, typename T2>
	int					AddPointStable(T1 x, T2 y, int nWhich)
	{
		if(nWhich<0 || nWhich>GetPlotDataCount())
		{
			CGlobal::SetLastError(_TEXT("The data index is invalid."));
			return -1;
		}
		if(nWhich==GetPlotDataCount())
		{
			return AddPoint(x, y, nWhich);
		}

		int nMaxPoints = GetAbsPlotData(nWhich)->GetMaxPoints();
		if(nMaxPoints<=0 || GetAbsPlotData(nWhich)->GetDataCount()<nMaxPoints)
		{
			return AddPoint(x, y, nWhich);
		}

		GetAbsPlotData(nWhich)->SetMaxPoints(-1);
		int dataID = CrowdOutFirstPoint(x, y, nWhich);
		GetAbsPlotData(nWhich)->SetMaxPoints(nMaxPoints);
		return dataID;
	}

	template<typename T1, typename T2>
	int					AddPoints(T1 *pX, T2 *pY, int nLen, int nWhich=0)
	{
		if(nWhich < 0 || nWhich > GetPlotDataCount())
		{
			CGlobal::SetLastError(_TEXT("The data index is invalid."));
			return -1;
		}
		if(nLen<=0)
		{
			CGlobal::SetLastError(_TEXT("The input array length is zero."));
			return -1;
		}

		CGlobal::MyLock();

		int dataID;
		
		MyVData2D vData;
		vData.resize(nLen);
#if defined(_MSC_VER) && (_MSC_VER>=1400) && defined(_OPENMP)
#	pragma omp parallel for
#endif
		for(int i=0; i<nLen; ++i)
		{
			vData[i].def.x = pX[i];
			vData[i].def.y = pY[i];
		}
		dataID = AddPointsFinal(vData, nWhich);
		CGlobal::MyUnlock();
		return dataID;
	}
	
// 	template<typename T1, typename T2>
// 	int					AddPoints(T1 *pX, T2 *pY, int nLen)
// 	{
// 		if(nLen<=0)
// 		{
// 			CGlobal::SetLastError(_TEXT("The input array length is zero."));
// 			return -1;
// 		}
// 		CGlobal::MyLock();
// 		int dataID = AddPoints(pX, pY, nLen, 0);
// 		CGlobal::MyUnlock();
// 		return dataID;
// 	}
	
	template<typename T1>
	int					AddPoints( T1 *pY, int nLen )
	{
		if(nLen<=0)
		{
			CGlobal::SetLastError(_TEXT("The input array length is zero."));
			return -1;
		}

		CGlobal::MyLock();

		int dataID;

		double *pX = new double[nLen];
#if defined(_MSC_VER) && (_MSC_VER>=1400) && defined(_OPENMP)
#	pragma omp parallel for
#endif
		for(int i=0; i<nLen; ++i)
		{
			pX[i] = ( (GetPlotDataCount() <= 0)?0:GetAbsData(0).back().val[0] ) + i+1;
		}
		dataID = AddPoints(pX, pY, nLen);
		delete []pX;
		CGlobal::MyUnlock();
		return dataID;
	}

	int					AddPointsMerged( double *pXY, int nLen, int nWhich )
	{
		if(nLen<=0)
		{
			CGlobal::SetLastError(_TEXT("The input array length is zero."));
			return -1;
		}
		
		MyVData2D vD((DataPoint2D*)pXY, (DataPoint2D*)pXY+nLen);
		
		return AddPointsFinal(vD, nWhich);
	}

	template<typename T1, typename T2>
	int					InsertPoint( T1 x, T2 y, int nPos, int nWhich )
	{
		double X = (double)x;
		double Y = (double)y;
		return InsertPoint(X, Y, nPos, nWhich);
	}
	int					InsertPoint( double x, double y, int nPos, int nWhich );

	int					RemovePoint( int dataID, int nPointIndex )
	{
		int nWhich = GetIndex(dataID);
		if(nWhich>=0)
			return RemovePointFinal(nPointIndex, nWhich);
		else
		{
			CGlobal::SetLastError(_TEXT("The dataID is invalid."));
			return -1;
		}
	}
	int					RemoveFirstPoint( int dataID);
	int					RemoveLastPoint( int dataID);
	int					RemovePointAndShift( int dataID, int nPointIndex );
	int					RemoveFirstPointAndShift( int dataID);
	int					ReplaceFirstPoint( DataPoint2D dp2d, int dataID );
	int					ReplaceFirstPoint( double x, double y, int dataID);
	int					ReplaceLastPoint( DataPoint2D dp2d, int dataID );
	int					ReplaceLastPoint( double x, double y, int dataID );
	int					ReplacePointOnly( DataPoint2D dp2d, int nPointIndex, int dataID );
	int					ReplacePointOnly( double x, double y, int nPointIndex, int dataID );

	int					CrowdOutPoint( double x, double y, int nPointIndex, int nWhich);
	int					CrowdOutFirstPoint( double x, double y, int nWhich);
	
	int					SlipXValue(int step, int dataID);
	int					SlipYValue(int step, int dataID);
	
	int					AddPointByID( double x, double y, int dataID );
	int					AddPointByID( const tstring &strTime, const tstring &fmt, double y, int dataID );
	int					AddPointByID( DataPoint2D dp2d, int dataID );

public:
	void				SwapXY(int dataID);
	void				SortData(int dataID, int nSortType);
	void				SwapAllPointors();

public:
	virtual	void		ShowDataInGrid(HWND hWndParent);
	virtual	void		ShowDataInGrid(int nWhich, HWND hWndParent);

public:
	virtual	bool		WriteToFile( const tstring &pathName );
	virtual	bool		WriteToFile( int which, const tstring &pathName );
	virtual	bool		WriteToBuff( tstring &buff );
	virtual	bool		ReadFromFile( const tstring &pathName );
	virtual	bool		ReadFromFile( int which, const tstring &pathName );
	virtual	bool		ReadFromBuff( tstring buff );
	int					GetNumsInStr( tstring buff);

public:
	virtual	int			AddPointFinal(DataPoint2D &dp2d, int nWhich);
	virtual	int			AddPointsFinal(MyVData2D &vData, int nWhich);
	virtual	int			InsertPointFinal( DataPoint2D &dp2d, int nPos, int nWhich );
	virtual	int			RemovePointFinal( int nPointIndex, int nWhich );

public:
	bool				RefreshDbData();

protected:
	int					AddData( MyVData2D &vData, int nMaxLen);
	virtual	int			AddData( MyVData2D &vData );
	virtual	int			SetData( int dataID, MyVData2D &vData );
	virtual	int			SetData( int dataID, MyVData2D *pvData );
};

template<class PlotImplT>
CDataSetImpl<PlotImplT>::CDataSetImpl()
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
}

template<class PlotImplT>
CDataSetImpl<PlotImplT>::~CDataSetImpl()
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
}

template<class PlotImplT>
void	CDataSetImpl<PlotImplT>::CopySettings(const CDataSetImpl<PlotImplT> *src)
{
	CDataSet<DataPoint2D>::CopySettings(src);
	CPlotDataInterConnectImpl<CDataSetImpl<PlotImplT> >::CopySettings(src);
	CPlotDataSequencyImpl<CDataSetImpl<PlotImplT> >::CopySettings(src);
}

template<class PlotImplT>
void	CDataSetImpl<PlotImplT>::CopyAll(const CDataSetImpl<PlotImplT> *src)
{
	CDataSet<DataPoint2D>::CopyAll(src);
	CPlotDataInterConnectImpl<CDataSetImpl<PlotImplT> >::CopyAll(src);
	CPlotDataSequencyImpl<CDataSetImpl<PlotImplT> >::CopyAll(src);
}

template<class PlotImplT>
void	CDataSetImpl<PlotImplT>::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForDataSetImpl);

	CDataSet<DataPoint2D>::Serialize(ar);
	CPlotDataInterConnectImpl<CDataSetImpl<PlotImplT> >::Serialize(ar);
	CPlotDataSequencyImpl<CDataSetImpl<PlotImplT> >::Serialize(ar);
}


template<class PlotImplT>
void	CDataSetImpl<PlotImplT>::GetRangeZoomFactor(double *fact)
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
	pT->GetRangeZoomFactor(fact[0], fact[1]);
}

template<class PlotImplT>
void	CDataSetImpl<PlotImplT>::SetPlotColors()
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);

	int nNum=GetPlotDataCount();
	short r,g,b;
	for( int i = 0; i < nNum; ++i )
	{
		//Set color and line size
		if(pT->IsAutoDataColorGeneral() && GetAbsPlotData(i)->IsAutoColor())
		{
			switch(pT->GetModeOfSetColors())
			{
			case kSetColorFromTwoColor:
				r= ( GetRValue(pT->GetLineColor1())*i + GetRValue(pT->GetLineColor2())*(nNum-i) )/nNum;
				g= ( GetGValue(pT->GetLineColor1())*i + GetGValue(pT->GetLineColor2())*(nNum-i) )/nNum;
				b= ( GetBValue(pT->GetLineColor1())*i + GetBValue(pT->GetLineColor2())*(nNum-i) )/nNum;
				GetAbsPlotData(i)->SetPlotColor(RGB(r,g,b));
				break;
			default:
				GetAbsPlotData(i)->SetPlotColor(CPlot::m_pColorTable[(i+pT->GetAutoColorStartIndex())%CPlot::m_nColorsInTable]);
				break;
			}
		}
		else
		{
			GetAbsPlotData(i)->SetPlotColor(GetAbsPlotData(i)->GetDataColor());
		}
		GetAbsPlotData(i)->SetPlotColor(CPlot::ChooseLineColor(GetAbsPlotData(i)->GetPlotColor(), GetAbsPlotData(i)->IsLighted(), GetAbsPlotData(i)->IsSelected()));
	}
}

template<class PlotImplT>
void	CDataSetImpl<PlotImplT>::SetPlotLineStyles()
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);

	for( int i = 0; i < GetPlotDataCount(); ++i )
	{
		if(pT->IsAutoLineStyleGeneral() && GetAbsPlotData(i)->IsAutoLineStyle())
			GetAbsPlotData(i)->SetPlotLineStyle(i%5);
		else
			GetAbsPlotData(i)->SetPlotLineStyle(GetAbsPlotData(i)->GetDataLineStyle());
	}
}

template<class PlotImplT>
void	CDataSetImpl<PlotImplT>::SetPlotLineSizes()
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);

	for( int i = 0; i < GetPlotDataCount(); ++i )
	{
		GetAbsPlotData(i)->SetPlotLineSize(CPlot::ChooseLineWidth(GetAbsPlotData(i)->GetDataLineSize(), GetAbsPlotData(i)->IsLighted(), GetAbsPlotData(i)->IsSelected(), (static_cast<PlotImplT*>(this))->IsLSLineExpand()));
	}
}

template<class PlotImplT>
void	CDataSetImpl<PlotImplT>::DrawDataSet(HDC hDC, const double **ppfRange)
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);

	CGlobal::MyLock();

	RECT plotRect = pT->GetLastPlotRect();

	// Create a region for clipping
	int saveDC = SaveDC(hDC);
	
	//PlotRect.InflateRect( 1, -1, -1, 1 );
	//InflateRect(&plotRect,2,2);
	LPtoDP( hDC,(LPPOINT) &plotRect, 2); 
	
	HRGN hRgn;
	if(!pT->IsClipEllipse())
		hRgn=CreateRectRgn( plotRect.left, plotRect.top, plotRect.right, plotRect.bottom );
	else
		hRgn = CreateEllipticRgn(plotRect.left, plotRect.top, plotRect.right, plotRect.bottom);
	SelectClipRgn(hDC, hRgn);
	
	DPtoLP( hDC,(LPPOINT) &plotRect, 2);
	// Begin draw
	DrawPlotDataEach(hDC, ppfRange);
	if(this->m_bInterConnect)DrawInterConnection(hDC, plotRect, ppfRange);
	if(this->m_bSequencyConnect)DrawSequency(hDC, plotRect, ppfRange);

	SelectClipRgn(hDC, NULL);
	RestoreDC(hDC, saveDC );
	
	DeleteObject(hRgn);

	CGlobal::MyUnlock();
}

template<class PlotImplT>
void	CDataSetImpl<PlotImplT>::DrawPlotDataEach(HDC hDC, const double **ppfRange)
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);

	if(!IsOptimizeDataDraw())
	{
		for(int i=0; i<GetPlotDataCount(); ++i)
		{
			DrawSinglePlotData(i, hDC, ppfRange);
		}
	}
	else
	{
		for(int i=0; i<GetPlotDataCount(); ++i)
		{
			if(IsCaredDataDrawing())
			{
				if(GetAbsPlotData(i)->IsOptimizeUpdate())DrawSinglePlotData(i, hDC, ppfRange);
			}
			else
			{
				if(!GetAbsPlotData(i)->IsOptimizeUpdate())DrawSinglePlotData(i, hDC, ppfRange);
			}
		}
	}
}

template<class PlotImplT>
void	CDataSetImpl<PlotImplT>::DrawSinglePlotData(int which, HDC hDC, const double **ppfRange)
{
	if(which<0 || which>=GetPlotDataCount())
	{
		CGlobal::SetLastError(_TEXT("The data index is invalid."));
		return;
	}

	PlotImplT* pT = static_cast<PlotImplT*>(this);
	
	RECT plotRect = pT->GetLastPlotRect();

	this->m_vpPlotData[which]->DrawPlotData(hDC, plotRect, ppfRange);
}

template<class PlotImplT>
void	CDataSetImpl<PlotImplT>::SetDataDragMode( int dataID, bool bDrag, POINT pointStart )
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);

	int index = GetIndex(dataID);
	if(index < 0)
	{
		CGlobal::SetLastError(_TEXT("The dataID is invalid."));
		return;
	}
	
	this->m_vpPlotData[index]->m_bDragMode = bDrag;
	
	pT->m_ptOrigin = pointStart;
	pT->m_ptCurr = pointStart;
	
	pT->m_fOffsetXOrigin = this->m_vpPlotData[index]->m_fOffsetX;
	pT->m_fOffsetYOrigin = this->m_vpPlotData[index]->m_fOffsetY;
}

template<class PlotImplT>
void	CDataSetImpl<PlotImplT>::SetDataDragMode( int dataID, bool bDrag )
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
	
	int index = GetIndex(dataID);
	if(index < 0)
	{
		CGlobal::SetLastError(_TEXT("The dataID is invalid."));
		return;
	}
	
	this->m_vpPlotData[index]->m_bDragMode = bDrag;
}

template<class PlotImplT>
void	CDataSetImpl<PlotImplT>::ResizePlotDatas(int nCount)
{
	if(nCount<0)return;
	int nCnt0 = GetPlotDataCount();
	if(nCount<nCnt0)
	{
		while(nCnt0>nCount)
		{
			DeleteData(GetDataID(nCnt0-1));
			nCnt0 = GetPlotDataCount();
		}
	}
	else if(nCount>nCnt0)
	{
		for(int i=nCnt0; i<nCount; ++i)
		{
			AddEmpty();
		}
	}
}

template<class PlotImplT>
int		CDataSetImpl<PlotImplT>::AddEmpty()
{
	MyVData2D vd;
	return AddData(vd);
}

template<class PlotImplT>
int		CDataSetImpl<PlotImplT>::AddCurve(MyVData2D &vData)
{
	CGlobal::MyLock();
	int dataID = AddData(vData);
	if(dataID<0)
	{
		CGlobal::MyUnlock();
		return -1;
	}

	// [FIX TW2] defensive guard: never dereference a NULL plot-data pointer
	CPlotDataImpl<DataPoint2D> *pData = GetPlotData(dataID);
	if(pData)pData->SetPlotType(kXYPlotConnect);
	CGlobal::MyUnlock();
	return dataID;
}

template<class PlotImplT>
int		CDataSetImpl<PlotImplT>::AddCurve(double *pX, double (*func)(double x), int nLen)
{
	if(!pX || !func || nLen<=0)
	{
		CGlobal::SetLastError(_TEXT("The data length is zero."));
		return -1;
	}
	
	CGlobal::MyLock();
	double *pY = new double[nLen];
#if defined(_MSC_VER) && (_MSC_VER>=1400) && defined(_OPENMP)
#	pragma omp parallel for
#endif
	for(int i=0; i<nLen; ++i)
	{
		pY[i] = func(pX[i]);
	}
	int dataID = AddCurve(pX, pY, nLen);
	
	delete []pY;

	CGlobal::MyUnlock();
	return dataID;
}

template<class PlotImplT>
int		CDataSetImpl<PlotImplT>::AddCurve(double *pV, double (*funcx)(double v), double (*funcy)(double v),int nLen)
{
	if(!pV || !funcx || !funcy || nLen<=0)
	{
		CGlobal::SetLastError(_TEXT("The input data index is invalid."));
		return -1;
	}
	CGlobal::MyLock();

	double *pX = new double[nLen];
	double *pY = new double[nLen];
#if defined(_MSC_VER) && (_MSC_VER>=1400) && defined(_OPENMP)
#	pragma omp parallel for
#endif
	for(int i=0; i<nLen; ++i)
	{
		pX[i] = funcx(pV[i]);
		pY[i] = funcy(pV[i]);
	}
	int dataID = AddCurve(pX, pY, nLen);

	delete []pX;
	delete []pY;

	CGlobal::MyUnlock();
	return dataID;
}

template<class PlotImplT>
int		CDataSetImpl<PlotImplT>::AddCurveByStrTime(tstring *pStrTime, const tstring &fmt, double *pY, int nLen)
{
	if(!pStrTime || !pY || nLen<=0)
	{
		CGlobal::SetLastError(_TEXT("The input data length is zero."));
		return -1;
	}
	CGlobal::MyLock();
	int dataID;

	time_t tTime;
	double *pTime = new double[nLen];
	for(int i=0; i<nLen; ++i)
	{
		if(!MyStr2Time(pStrTime[i], fmt, tTime))
		{
			delete []pTime;
			CGlobal::MyUnlock();
			return -1;
		}
		pTime[i] = tTime;
	}
	
	dataID = AddCurve(pTime, pY, nLen);
	
	delete []pTime;
	CGlobal::MyUnlock();
	return dataID;
}

template<class PlotImplT>
int		CDataSetImpl<PlotImplT>::AddCurve( double *pY, int nLen )
{
	if(!pY || nLen<=0)
	{
		CGlobal::SetLastError(_TEXT("The input data length is zero."));
		return -1;
	}
	CGlobal::MyLock();
	vector<double> vY;
	vY.resize(nLen);
	copy(pY, pY+nLen, vY.begin());
	int dataID = AddCurve(vY);
	CGlobal::MyUnlock();
	return dataID;
}

template<class PlotImplT>
int		CDataSetImpl<PlotImplT>::AddCurve(vector<double> &vY)
{
	CGlobal::MyLock();
	if(vY.size()==0)
	{
		CGlobal::MyUnlock();
		return AddEmpty();
	}
	MyVData2D vData;
	vData.resize(vY.size());
#if defined(_MSC_VER) && (_MSC_VER>=1400) && defined(_OPENMP)
#	pragma omp parallel for
#endif
	for(int i=0; i<(int)vData.size(); ++i)
	{
		vData[i].def.x = this->m_fcnXDealer?this->m_fcnXDealer((int)i, this->m_pParaXDealer):(i+1.0);
		vData[i].def.y = vY[i];
	}
	int dataID = AddData(vData);
	CGlobal::MyUnlock();
	return dataID;
}


template<class PlotImplT>
int		CDataSetImpl<PlotImplT>::AddPointByStrTime( const tstring &strTime, const tstring &fmt, double y, int nWhich )
{
	time_t tTime;
	if(!MyStr2Time(strTime, fmt, tTime))
	{
		CGlobal::SetLastError(_TEXT("Convert string to time failed."));
		return -1;
	}
	
	return AddPoint(tTime, y, nWhich);
}

template<class PlotImplT>
int		CDataSetImpl<PlotImplT>::InsertPoint( double x, double y, int nPos, int nWhich )
{
	if(nWhich < 0 || nWhich >= GetPlotDataCount())
	{
		CGlobal::SetLastError(_TEXT("The data index is invalid."));
		return -1;
	}
	if(nPos<0 || nPos>=(int)GetAbsData(nWhich).size())return -1;
	CGlobal::MyLock();
	DataPoint2D dp2d;
	dp2d.val[0] = x;
	dp2d.val[1] = y;
	int dataID = InsertPointFinal(dp2d, nPos, nWhich);
	CGlobal::MyUnlock();
	return dataID;
}

template<class PlotImplT>
int		CDataSetImpl<PlotImplT>::RemoveFirstPoint(int dataID)
{
	return RemovePoint(dataID, 0);
}

template<class PlotImplT>
int		CDataSetImpl<PlotImplT>::RemoveLastPoint(int dataID)
{
	int nIndex = GetIndex(dataID);
	if(nIndex < 0)return -1;
	
	return	RemovePoint(dataID, (int)GetAbsData(nIndex).size()-1);
}

template<class PlotImplT>
int		CDataSetImpl<PlotImplT>::RemovePointAndShift( int dataID, int nPointIndex )
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);

	int nIndex = GetIndex(dataID);
	if(nIndex < 0)
	{
		CGlobal::SetLastError(_TEXT("The data index is invalid."));
		return -1;
	}
	
	if(nPointIndex<0 || nPointIndex>= (int)GetAbsData(nIndex).size())
	{
		CGlobal::SetLastError(_TEXT("The point index is invalid."));
		return -1;
	}
	
	CGlobal::MyLock();
	for(size_t i=nPointIndex; i<GetAbsPlotData(nIndex)->GetData().size()-1; ++i)
	{
		GetAbsPlotData(nIndex)->GetData()[i].def.y = GetAbsPlotData(nIndex)->GetData()[i+1].def.y;
	}
	GetAbsPlotData(nIndex)->GetData().pop_back();

	GetAbsPlotData(nIndex)->SetDataRangeSet(false);
	GetDataRange(dataID);
	pT->SetNewDataComming(true);
	GetAbsPlotData(nIndex)->m_bForceUpdate = true;
	
	CGlobal::MyUnlock();
	
	return dataID;
}

template<class PlotImplT>
int		CDataSetImpl<PlotImplT>::RemoveFirstPointAndShift(int dataID)
{
	return RemovePointAndShift(dataID, 0);
}

template<class PlotImplT>
int		CDataSetImpl<PlotImplT>::ReplaceFirstPoint(DataPoint2D dp2d, int dataID)
{
	RemoveFirstPoint(dataID);
	return InsertPoint(dp2d.def.x, dp2d.def.y, 0, GetIndex(dataID));
}

template<class PlotImplT>
int		CDataSetImpl<PlotImplT>::ReplaceFirstPoint(double x, double y, int dataID)
{
	RemoveFirstPoint(dataID);
	return InsertPoint(x, y, 0, GetIndex(dataID));
}

template<class PlotImplT>
int		CDataSetImpl<PlotImplT>::ReplaceLastPoint(DataPoint2D dp2d, int dataID)
{
	RemoveLastPoint(dataID);
	return AddPoint(dp2d.def.x, dp2d.def.y, GetIndex(dataID));
}

template<class PlotImplT>
int		CDataSetImpl<PlotImplT>::ReplaceLastPoint(double x, double y, int dataID)
{
	RemoveLastPoint(dataID);
	return AddPoint(x, y, GetIndex(dataID));
}

template<class PlotImplT>
int		CDataSetImpl<PlotImplT>::ReplacePointOnly(DataPoint2D dp2d, int nPointIndex, int dataID)
{
	int nIndex = GetIndex(dataID);
	if(nIndex<0)
	{
		CGlobal::SetLastError(_TEXT("The dataID is invalid."));
		return -1;
	}
	CGlobal::MyLock();
	if(nPointIndex>=0 && nPointIndex < (int)this->m_vpPlotData[nIndex]->GetDataCount())
		this->m_vpPlotData[nIndex]->ReplacePoint(dp2d, nPointIndex);
	else { CGlobal::SetLastError(_TEXT("The point index is out of range.")); return -1; } // [FIX GH4]
	CGlobal::MyUnlock();
	return nIndex;
}

template<class PlotImplT>
int		CDataSetImpl<PlotImplT>::ReplacePointOnly(double x, double y, int nPointIndex, int dataID)
{
	DataPoint2D dp2d;
	dp2d.def.x = x;
	dp2d.def.y = y;
	return ReplacePointOnly(dp2d, nPointIndex, dataID);
}


template<class PlotImplT>
int		CDataSetImpl<PlotImplT>::CrowdOutPoint(double x, double y, int nPointIndex, int nWhich)
{
	int dataID;
	dataID = AddPoint(x, y, nWhich);
	if(dataID<0)return dataID;
	
	return RemovePointAndShift(dataID, nPointIndex);
}

template<class PlotImplT>
int		CDataSetImpl<PlotImplT>::CrowdOutFirstPoint(double x, double y, int nWhich)
{
	return CrowdOutPoint(x, y, 0, nWhich);
}

template<class PlotImplT>
int		CDataSetImpl<PlotImplT>::SlipXValue(int step, int dataID)
{
	int nIndex = GetIndex(dataID);
	if(nIndex < 0)return -1;
	
	if(step == 0)return -1;
	
	if((int)GetAbsData(nIndex).size()<=abs(step))return -1;

	CGlobal::MyLock();
	int id1, id2, nP;
	nP = (int)GetAbsPlotData(nIndex)->GetData().size();
	
//#if defined(_MSC_VER) && (_MSC_VER>=1400) && defined(_OPENMP)
//#	pragma omp parallel for private(id1, id2)
//#endif
	for(int i=0; i<nP-abs(step); ++i)
	{
		id1 = i;
		id2 = i+step;
		while(id2 < 0) id2 += nP;
		while(id2 >= nP)id2 -= nP;
		swap(GetAbsPlotData(nIndex)->GetData()[id1].val[0], GetAbsPlotData(nIndex)->GetData()[id2].val[0]);
	}
	CGlobal::MyUnlock();
	return dataID;
}

template<class PlotImplT>
int		CDataSetImpl<PlotImplT>::SlipYValue(int step, int dataID)
{
	int nIndex = GetIndex(dataID);
	if(nIndex < 0)
	{
		CGlobal::SetLastError(_TEXT("The dataID is invalid."));
		return -1;
	}
	
	if(step == 0)
	{
		CGlobal::SetLastError(_TEXT("The slip step is zero."));
		return -1;
	}
	
	if((int)GetAbsData(nIndex).size()<=abs(step))
	{
		CGlobal::SetLastError(_TEXT("The slip step is larger than data length."));
		return -1;
	}

	CGlobal::MyLock();
	int id1, id2, nP;
	nP = (int)GetAbsPlotData(nIndex)->GetData().size();
	
//#if defined(_MSC_VER) && (_MSC_VER>=1400) && defined(_OPENMP)
//#	pragma omp parallel for private(id1, id2)
//#endif
	for(int i=0; i<nP-abs(step); ++i)
	{
		id1 = i;
		id2 = i-step;
		while(id2 < 0) id2 += nP;
		while(id2 >= nP)id2 -= nP;
		swap(GetAbsPlotData(nIndex)->GetData()[id1].val[1], GetAbsPlotData(nIndex)->GetData()[id2].val[1]);
	}
	CGlobal::MyUnlock();
	return dataID;
}

template<class PlotImplT>
int		CDataSetImpl<PlotImplT>::AddPointByID( double x, double y, int dataID )
{
	return AddPoint(x, y, GetIndex(dataID));
}

template<class PlotImplT>
int		CDataSetImpl<PlotImplT>::AddPointByID( const tstring &strTime, const tstring &fmt, double y, int dataID )
{
	return AddPoint(strTime, fmt, y, GetIndex(dataID));
}

template<class PlotImplT>
int		CDataSetImpl<PlotImplT>::AddPointByID( DataPoint2D dp2d, int dataID )
{
	return AddPointFinal(dp2d, GetIndex(dataID));
}

template<class PlotImplT>
void		CDataSetImpl<PlotImplT>::SwapXY(int dataID)
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);

	int nIndex = GetIndex(dataID);
	if(nIndex<0)
	{
		CGlobal::SetLastError(_TEXT("The dataID is invalid."));
		return;
	}
	
	CGlobal::MyLock();
	GetAbsPlotData(nIndex)->SwapXY();
	
	this->m_vpPlotData[nIndex]->SetDataRangeSet(false);
	GetDataRange(dataID);
	pT->SetNewDataComming(true);
	
	CGlobal::MyUnlock();
}

template<class PlotImplT>
void		CDataSetImpl<PlotImplT>::SortData(int dataID, int nSortType)
{
	int nIndex = GetIndex(dataID);
	if(nIndex<0)
	{
		CGlobal::SetLastError(_TEXT("The dataID is invalid."));
		return;
	}
	
	CGlobal::MyLock();
	GetAbsPlotData(nIndex)->SetSortType(nSortType);
	GetAbsPlotData(nIndex)->SortData();
	this->m_vpPlotData[nIndex]->m_bForceUpdate = true;
	CGlobal::MyUnlock();
}

template<class PlotImplT>
void		CDataSetImpl<PlotImplT>::SwapAllPointors()
{
	CGlobal::MyLock();
	for(int i=0; i<GetPlotDataCount(); ++i)
	{
		GetAbsPlotData(i)->SwapDataPointor();
	}
	CGlobal::MyUnlock();
}

template<class PlotImplT>
int		CDataSetImpl<PlotImplT>::AddPointFinal(DataPoint2D &dp2d, int nWhich)
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
	
	if(nWhich < 0 || nWhich > GetPlotDataCount())
	{
		CGlobal::SetLastError(_TEXT("The data index is invalid."));
		return -1;
	}
	
	if( nWhich == GetPlotDataCount() )
	{
		MyVData2D vData;
		vData.push_back(dp2d);
		return AddData(vData);
	}
	
	CGlobal::MyLock();

	if(!GetAbsPlotData(nWhich)->IsVirtual())
	{
		GetAbsPlotData(nWhich)->GetData().push_back(dp2d);
	}
	else
	{
		GetAbsPlotData(nWhich)->AddPointToDB(dp2d);
		GetAbsPlotData(nWhich)->SetChanged(true);
	}

	GetAbsPlotData(nWhich)->ConfineCount();

	UpdateDataRanges(dp2d, nWhich);
	pT->SetNewDataComming( true );
	GetAbsPlotData(nWhich)->SetSorted(false);
	GetAbsPlotData(nWhich)->m_bForceUpdate = true;
	pT->SetXRangeSet(false);
	pT->SetYRangeSet(false);
	
	CGlobal::MyUnlock();
	
	return GetDataID(nWhich);
}

template<class PlotImplT>
int		CDataSetImpl<PlotImplT>::AddPointsFinal(MyVData2D &vData, int nWhich)
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
	
	if(nWhich < 0 || nWhich > GetPlotDataCount())
	{
		CGlobal::SetLastError(_TEXT("The data index is invalid."));
		return -1;
	}
	if(vData.size() <= 0)
	{
		CGlobal::SetLastError(_TEXT("The input vector length is zero."));
		return -1;
	}

	CGlobal::MyLock();	
	if( nWhich == GetPlotDataCount() )
	{
		int dataID = AddData(vData);
		CGlobal::MyUnlock();
		return dataID;
	}

	if(!GetAbsPlotData(nWhich)->IsVirtual())
	{
// 		for(size_t i=0; i<vData.size(); ++i)
// 		{
// 			GetAbsPlotData(nWhich)->GetData().push_back(vData[i]);
// 			UpdateDataRanges(vData[i], nWhich);
// 		}
		GetAbsPlotData(nWhich)->GetData().insert(GetAbsPlotData(nWhich)->GetData().end(), vData.begin(), vData.end());
		UpdateDataRanges(vData, nWhich);
	}
	else
	{
		GetAbsPlotData(nWhich)->PushToDB(vData);
		GetAbsPlotData(nWhich)->GetRangeDB();
		GetAbsPlotData(nWhich)->SetChanged(true);
	}

	GetAbsPlotData(nWhich)->ConfineCount();
	
	pT->SetNewDataComming( true );
	GetAbsPlotData(nWhich)->SetSorted(false);
	GetAbsPlotData(nWhich)->m_bForceUpdate = true;
	pT->SetXRangeSet(false);
	pT->SetYRangeSet(false);
	
	CGlobal::MyUnlock();
	
	return GetDataID(nWhich);
}

template<class PlotImplT>
int		CDataSetImpl<PlotImplT>::InsertPointFinal( DataPoint2D &dp2d, int nPos, int nWhich )
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
	
	if(nWhich < 0 || nWhich > GetPlotDataCount())
	{
		CGlobal::SetLastError(_TEXT("The data index is invalid."));
		return -1;
	}
	if(nPos<0 || nPos>(int)GetAbsData(nWhich).size())
	{
		CGlobal::SetLastError(_TEXT("The data insert position is invalid."));
		return -1;
	}
	
	CGlobal::MyLock();
	
	GetAbsPlotData(nWhich)->ConfineCount();

	if(GetAbsPlotData(nWhich)->IsVirtual())
	{
		GetAbsPlotData(nWhich)->SwapDbData();
	}
	GetAbsPlotData(nWhich)->GetData().insert( GetAbsPlotData(nWhich)->GetData().begin()+nPos, dp2d );
	if(GetAbsPlotData(nWhich)->IsVirtual())
	{
		GetAbsPlotData(nWhich)->SwapDbData();
		GetAbsPlotData(nWhich)->SetChanged(true);
	}
	UpdateDataRanges(dp2d, nWhich);
	pT->SetNewDataComming(true);
	GetAbsPlotData(nWhich)->m_bForceUpdate = true;
	
	CGlobal::MyUnlock();
	
	return GetDataID(nWhich);
}

template<class PlotImplT>
int		CDataSetImpl<PlotImplT>::RemovePointFinal( int nPointIndex, int nWhich )
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
	
	int nIndex = nWhich;//GetIndex(dataID);
	if(nIndex < 0)
	{
		CGlobal::SetLastError(_TEXT("The data index is invalid."));
		return -1;
	}
	
	if(nPointIndex<0 || nPointIndex>= (int)GetAbsData(nIndex).size())
	{
		CGlobal::SetLastError(_TEXT("The point index is invalid."));
		return -1;
	}

	CGlobal::MyLock();
	DataPoint2D dt = GetAbsPlotData(nIndex)->GetData()[nPointIndex];

	if(GetAbsPlotData(nWhich)->IsVirtual())
	{
		GetAbsPlotData(nWhich)->SwapDbData();
	}
	GetAbsPlotData(nIndex)->GetData().erase(GetAbsPlotData(nIndex)->GetData().begin()+nPointIndex);
	if(GetAbsPlotData(nWhich)->IsVirtual())
	{
		GetAbsPlotData(nWhich)->SwapDbData();
		GetAbsPlotData(nWhich)->SetChanged(true);
	}
	
	GetAbsPlotData(nIndex)->SetDataRangeSet(false);
	//GetDataRange(dataID);
	UpdateDataRangesByRemove(dt, nIndex);
	pT->SetNewDataComming(true);
	GetAbsPlotData(nIndex)->m_bForceUpdate = true;
	
	CGlobal::MyUnlock();
	
	return GetDataID(nIndex);
}

template<class PlotImplT>
bool	CDataSetImpl<PlotImplT>::RefreshDbData()
{
	PlotImplT *pT = static_cast<PlotImplT *>(this);
	CGlobal::MyLock();
	for(int i=0; i<pT->GetPlotDataCount(); ++i)
	{
		if(GetAbsPlotData(i)->IsVirtual())
		{
			double rng0[2][2];
			pT->GetXRange(rng0[0]);
			pT->GetYRange(rng0[1]);
			double *myRng[2];
			myRng[0] = rng0[0];
			myRng[1] = rng0[1];
			if(!GetAbsPlotData(i)->PopFromDBInRange(GetAbsPlotData(i)->GetData(), (const double **)myRng))
			{
				CGlobal::MyUnlock();
				return false;
			}
		}
	}
	CGlobal::MyUnlock();
	return true;
}

template<class PlotImplT>
int	CDataSetImpl<PlotImplT>::AddData( MyVData2D &vData, int nMaxLen)
{
	if(vData.size()<=nMaxLen || nMaxLen<=0)
	{
		return AddData(vData);
	}
	else
	{
		MyVData2D vD;
		vD.resize(nMaxLen);
		copy(vData.begin(), vData.begin()+nMaxLen, vD.begin());
		return AddData(vD);
	}
}

template<class PlotImplT>
int	CDataSetImpl<PlotImplT>::AddData( MyVData2D &vData )
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);

	CGlobal::MyLock();
	CPlotDataImpl<DataPoint2D> *plotData = new CPlotDataImpl<DataPoint2D>(pT);

	if(pT->GetReservedDataLength()>0)
	{
		plotData->GetData().reserve(pT->GetReservedDataLength());
	}

//	int returnVal = plotData->SetData( vData );
	if( !plotData->SetData( vData ) )
	{
		CGlobal::MyUnlock();
		return -1;
	}
	
	if(!pT->IsKeepFormer())DeleteAllData();

	// Now add this to our typed pointer array
	// [FIX TW2] SetDefaults() resets m_nDataID to 0; it must run BEFORE
	// SetDataID(), otherwise AddCurve() -> GetPlotData(dataID) is NULL
	// (0xC0000005 at DataSetImpl.h:951). See _verify/fix_tw2.py.
	((CPlotData<DataPoint2D>*)plotData)->SetDefaults(  );
	plotData->SetDataID(this->m_nCurDataID);

	plotData->SetDataSet(this);
	
	this->m_vpPlotData.push_back(plotData);
	//GetDataRanges();
	plotData->GetDataRange();
	
	pT->SetNewDataComming(true);
	plotData->SetSorted(false);
	
	//Rename the data name seqencely
	tostringstream ostr;
	ostr.fill('0');
	ostr.width(3);
	ostr<<GetIndex( this->m_nCurDataID  );
	SetDataTitle(this->m_nCurDataID, GetDataTitle(this->m_nCurDataID)+ostr.str());
	
	this->m_nCurDataID++;
	
	CGlobal::MyUnlock();
	
	// Post action
	//	if(m_fcnPostAddData)
	//	{
	//		int dataID = m_nCurDataID - 1;
	//		(*m_fcnPostAddData)((CXYPlotImpl *)this, &dataID);
	//	}

#ifdef _DEBUG
	_TRACE(_T("A dataset is added.\n"));
	TCHAR str[64];
#	if	defined(_MSC_VER) && (_MSC_VER>=1300)
	_stprintf_s(str, 64, _T("Now there is/are %d datasets in this plot.\n"), GetPlotDataCount());
#	else
	_stprintf(str, _T("Now there is/are %d datasets in this plot.\n"), GetPlotDataCount());
#	endif
	_TRACE(str);
#endif
	
	return this->m_nCurDataID-1;
}

template<class PlotImplT>
int	CDataSetImpl<PlotImplT>::SetData( int dataID, MyVData2D &vData )
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);

	int index = GetIndex( dataID );
	if( index >= GetPlotDataCount() || index < 0 )
	{
		CGlobal::SetLastError(_TEXT("The dataID is invalid."));
		return -1;
	}
	
	CGlobal::MyLock();

	if(pT->GetReservedDataLength()>0)
	{
		if(!this->m_vpPlotData[index]->IsVirtual())this->m_vpPlotData[index]->GetData().reserve(pT->GetReservedDataLength());
	}

	if( this->m_vpPlotData[index]->SetData( vData ) )
	{
		this->m_vpPlotData[index]->SetDataRangeSet(false);
		this->m_vpPlotData[index]->GetDataRange();
		pT->SetNewDataComming(true);
		this->m_vpPlotData[index]->SetSorted(false);
		this->m_vpPlotData[index]->m_bForceUpdate = true;
		//m_bRangeChanged = true;
	}
	else
	{
		dataID = -1;
	}
	CGlobal::MyUnlock();
	return dataID;
}

template<class PlotImplT>
int	CDataSetImpl<PlotImplT>::SetData( int dataID, MyVData2D *pvData )
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
	
	int index = GetIndex( dataID );
	if( index >= GetPlotDataCount() || index < 0 )
	{
		CGlobal::SetLastError(_TEXT("The dataID is invalid."));
		return -1;
	}
	
	CGlobal::MyLock();
	if(pT->GetReservedDataLength()>0)
	{
		if(!this->m_vpPlotData[index]->IsVirtual())this->m_vpPlotData[index]->GetData().reserve(pT->GetReservedDataLength());
	}

	if( this->m_vpPlotData[index]->SetData( pvData ) )
	{
		this->m_vpPlotData[index]->SetDataRangeSet(false);
		this->m_vpPlotData[index]->GetDataRange();
		pT->SetNewDataComming(true);
		this->m_vpPlotData[index]->m_bForceUpdate = true;
		//m_bRangeChanged = true;
	}
	else
	{
		dataID = -1;
	}
	CGlobal::MyUnlock();
	return dataID;
}

template<class PlotImplT>
bool		CDataSetImpl<PlotImplT>::WriteToFile( const tstring &pathName )
{
	tofstream			ofs;
	
	if( GetPlotDataCount() <= 0 )
	{
		CGlobal::SetLastError(_TEXT("The dataset count is zero."));
		return false;
	}

	tstring buff;
	if(!WriteToBuff(buff))return false;
	
#if defined(_UNICODE) || defined(UNICODE)
	string name;
	if(!mywcs2mbs(pathName, name))return false;
	ofs.open(name.c_str(), tios::out);
#else
	ofs.open(pathName.c_str(),tios::out);
#endif
	
	if(!ofs.is_open())return false;
	ofs.write(buff.c_str(), buff.length());
	ofs.close();
	
	return true;
}

template<class PlotImplT>
bool		CDataSetImpl<PlotImplT>::WriteToFile( int which, const tstring &pathName )
{
	if( which < 0 || which >= GetPlotDataCount() )
	{
		CGlobal::SetLastError(_TEXT("The data index is invalid."));
		return false;
	}
	
	CPlotDataImpl<DataPoint2D>		*dataSet = GetAbsPlotData(which);
	
	if( dataSet == NULL )
	{
		CGlobal::SetLastError(_TEXT("The data pointor is invalid."));
		return false;
	}
	
	if(!dataSet->WriteToFile(pathName))return false;
	
	return true;
}

template<class PlotImplT>
bool		CDataSetImpl<PlotImplT>::WriteToBuff( tstring &buff )
{
	int					whichDataSet;
	CPlotDataImpl<DataPoint2D>		*dataSet;
	
	if( GetPlotDataCount() <= 0 )
	{
		CGlobal::SetLastError(_TEXT("The dataset count is zero."));
		return false;
	}
	int nCount = GetPlotDataCount();
	
	buff = _TEXT("");
	if(this->m_bSequence)
	{
		for( whichDataSet = 0; whichDataSet < nCount; whichDataSet++ )
		{
			dataSet = GetAbsPlotData(whichDataSet);
			
			if( dataSet == NULL ) continue;
			if(!dataSet->AppendToBuff(buff))
			{
				return false;
			}
			if( whichDataSet != nCount - 1 )
			{
				buff += _TEXT("\r\n");
				buff += this->m_strFileSeparator;
				buff += _TEXT("\r\n");
			}
		}
		return true;
	}
	else
	{
		tstring *buffs = new tstring[nCount];
		tstring::size_type *pPos = new tstring::size_type[nCount];
		int lines, maxlines = 0;

		for( whichDataSet = 0; whichDataSet < nCount; whichDataSet++ )
		{
			dataSet = GetAbsPlotData(whichDataSet);
			
			if( dataSet == NULL )
			{
				delete []buffs;
				delete []pPos;
				return false;
			}
			if(!dataSet->WriteToBuff(buffs[whichDataSet]))
			{
				delete []buffs;
				delete []pPos;
				return false;
			}
			lines = get_line_count(buffs[whichDataSet]);
			if(lines > maxlines)maxlines = lines;

			pPos[whichDataSet] = 0;
		}

		tostringstream ostr;
		tstring line, lbuf;
		double x, y;
		int i, j;
		for( i=0; i<maxlines; ++i)
		{
			line = _TEXT("");
			
			for(j=0; j<nCount; ++j)
			{
				lbuf = readline(buffs[j], pPos[j]);
				if(!this->m_bShareX)
				{
					if(lbuf.empty())
					{
						ostr.str(_TEXT(""));
						ostr<<0<<this->m_strDataSeparator.c_str()<<0<<_TEXT("\n");
						lbuf = ostr.str();
					}
					
					trimspace(lbuf);
					
					if(j > 0)
					{
						lbuf = this->m_strDataSeparator + lbuf;
					}
				}
				else
				{
					if(lbuf.empty())
					{
						x = 0.0;
						y = 0.0;
					}
					else
					{
						tistringstream istr(lbuf);
						istr>>x>>y;
					} 

					ostr.str(_TEXT(""));
					if(j == 0)
					{
						ostr << x << this->m_strDataSeparator.c_str() << y;
					}
					else
					{
						ostr << this->m_strDataSeparator.c_str() << y;
					}
					lbuf = ostr.str();
				}
				
				line += lbuf;
			}
			
			line += _TEXT("\n");
			buff += line;
		}

		delete []buffs;
		delete []pPos;
		return true;
	}
}

template<class PlotImplT>
bool		CDataSetImpl<PlotImplT>::ReadFromFile( const tstring &pathName )
{
	tifstream			ifs;
#if defined(_UNICODE) || defined(UNICODE)
	string name;
	if(!mywcs2mbs(pathName, name))
	{
		CGlobal::SetLastError(_TEXT("The file name is invalid."));
		return false;
	}
	ifs.open(name.c_str());
#else
	ifs.open(pathName.c_str());
#endif
	if(!ifs.is_open())
	{
		CGlobal::SetLastError(_TEXT("open data file failed."));
		return false;
	}
	
	tstring content;
	int filesize=get_file_size(pathName.c_str());
	TCHAR *pBuff=new TCHAR[filesize+1];
	memset(pBuff, 0, (filesize+1)*sizeof(TCHAR));
	ifs.read(pBuff, filesize);
	content=pBuff;
	delete []pBuff;
	ifs.close();
	
	return ReadFromBuff(content);
}

template<class PlotImplT>
bool		CDataSetImpl<PlotImplT>::ReadFromFile( int which, const tstring &pathName )
{
	if( which < 0 || which >= GetPlotDataCount() )
	{
		CGlobal::SetLastError(_TEXT("The data index is invalid."));
		return false;
	}
	
	CPlotDataImpl<DataPoint2D>	*dataSet = GetAbsPlotData(which);
	if( dataSet == NULL )
	{
		CGlobal::SetLastError(_TEXT("The data pointor is invalid."));
		return false;
	}
	
	if( !dataSet->ReadFromFile( pathName ) )return false;
	SetDataModified( GetDataID( which ) );
	
	return true;
}

template<class PlotImplT>
int		CDataSetImpl<PlotImplT>::GetNumsInStr(tstring buff)
{
	tstring	numpatt;
	numpatt = _TEXT("-?\\d+(\\.\\d*)?([eE][+-]?\\d*)?");

	CRegexpT <TCHAR> numReg(numpatt.c_str());
	MatchResult rstnum;
	int matchnum;
	int pos1, pos2;
	
	tstring aline;
	
	int count = 0;
	aline = buff;
	matchnum = 0;
	do
	{
		trimspace(aline);
		
		rstnum=numReg.Match(aline.c_str());
		matchnum=rstnum.IsMatched();
		if(matchnum)
		{
			pos1 = rstnum.GetStart();
			pos2 = rstnum.GetEnd();

			aline = aline.substr(pos2);
			
			count ++;
		}
	}while(matchnum);

	return count;
}

template<class PlotImplT>
bool		CDataSetImpl<PlotImplT>::ReadFromBuff( tstring buff )
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);

	tstring strSep = this->m_strFileSeparator;
	tstring::size_type pos;
	
	if(this->m_bSequence)
	{
		trimspace(strSep);
		
		tstring buffUsed, buffLeft;
		
		//pos = buff.find_first_of(strSep);
		pos = find_first_matchstring(buff, strSep);
		if(pos == tstring::npos)
		{
			buffUsed = buff;
			buffLeft = _TEXT("");
		}
		else
		{
			buffUsed = buff.substr(0, pos);
			buffLeft = buff.substr(pos + this->m_strFileSeparator.length());
		}
		
		CPlotDataImpl<DataPoint2D> dataSet(pT);
		int count = 0;
		while(buffUsed != _TEXT(""))
		{
			if( !dataSet.ReadFromBuff( buffUsed ) )continue;
			int dataID = AddData(dataSet.GetData());
			if(!dataSet.GetTitle().empty() && dataSet.GetTitle()!=CGlobal::GetStrUntitle())
			{
				SetDataTitle( dataID, dataSet.GetTitle() );
			}
			count ++;
			
			//pos = buffLeft.find_first_of(strSep);
			pos = find_first_matchstring(buffLeft, strSep);
			if(pos == tstring::npos)
			{
				buffUsed = buffLeft;
				buffLeft = _TEXT("");
			}
			else
			{
				buffUsed = buffLeft.substr(0, pos);
				buffLeft = buffLeft.substr(pos + strSep.length());
			}
		}
		return count>0;
	}
	else
	{
		tstring	pattern;
		pattern = _TEXT("^(-?\\d+(\\.\\d*)?([eE][+-]?\\d*)?\\s*){2,}$");

		tstring aline, aline1, subline;
		CRegexpT <TCHAR> datalineReg(pattern.c_str());
		MatchResult rst1;
		int match1;
		int pos1, pos2;

		tstring	numpatt;
		numpatt = _TEXT("-?\\d+(\\.\\d*)?([eE][+-]?\\d*)?");
		CRegexpT <TCHAR> numReg(numpatt.c_str());
		MatchResult rstnum;
		int matchnum;

		tstring::size_type curpos;

		double x, y, val;
		int cols, fstCols;;
		bool bFirstLine = true;
		int nCurves, i;

		int *pIndex = 0;
		int dataID;

		curpos=0;
		do
		{
			aline=readline(buff,curpos);
			aline1 = aline;
			trimspace(aline1);

			rst1=datalineReg.MatchExact(aline1.c_str());
			match1=rst1.IsMatched();
			if(match1)
			{
				cols = GetNumsInStr(aline1);
				if(bFirstLine)
				{
					fstCols = cols;

					if(cols < 2)
					{
						return false;
					}

					if(this->m_bShareX)
					{
						nCurves = cols-1;
					}
					else
					{
						nCurves = cols/2;
					}

					pIndex = new int[nCurves];
					for(i=0; i<nCurves; ++i)
					{
						dataID = AddEmpty();
						pIndex[i] = GetIndex(dataID);
					}
					bFirstLine = false;
				}
				if(cols != fstCols)break;

				for(i=0; i<cols; ++i)
				{
					rstnum = numReg.Match(aline1.c_str());
					matchnum = rstnum.IsMatched();
					if(matchnum)
					{
						pos1 = rstnum.GetStart();
						pos2 = rstnum.GetEnd();
						subline = aline1.substr(pos1, pos2);
						aline1 = aline1.substr(pos2);
						
						tistringstream istr(subline);
						istr>>val;
					}
					if(this->m_bShareX)
					{
						if(i == 0)
						{
							x = val;
						}
						else
						{
							y = val;
							AddPoint(x, y, pIndex[i-1]);
						}
					}
					else
					{
						if(i%2 == 0)
						{
							x = val;
						}
						else
						{
							y = val;
							AddPoint(x, y, pIndex[i/2]);
						}
					}
				}
			}
		}while(curpos != tstring::npos);

		if(pIndex)delete []pIndex;
		return false;
	}
}

void		MyShowDataInGrid(HWND hWndParent, vector<CPlotDataImpl<DataPoint2D>*> vpPlotData, tstring title, int maxpoints);

template<class PlotImplT>
void		CDataSetImpl<PlotImplT>::ShowDataInGrid(HWND hWndParent)
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);

	
	if(IsEmpty())
	{
		CGlobal::SetLastError(_TEXT("The data to show is empty."));
		return;
	}
	int maxpoints = GetMaxPlotDataLength();
	vector<CPlotDataImpl<DataPoint2D>*> vpPlotData;
	for(int i=0; i<GetPlotDataCount(); ++i)
	{
		vpPlotData.push_back(GetAbsPlotData(i));
	}
	MyShowDataInGrid(hWndParent, vpPlotData, pT->GetTitle(), maxpoints);
	
/*	POINT lt={0, 0};
	if(IsWindow(hWndParent))
	{
		ClientToScreen(hWndParent, &lt);
	}
	
	HWND	hWndGrid = CreateGrid(hWndParent, CGlobal::MyGetModuleHandle(), WS_OVERLAPPEDWINDOW, lt.x, lt.y, CW_USEDEFAULT, 500);
	if(!IsWindow(hWndGrid))
	{
		CGlobal::SetLastError(_TEXT("Invalid hwnd."));
		return;
	}
	
	SetWindowText(hWndGrid, pT->GetTitle().c_str());
	
	CGrid *pGrid = GetGrid(hWndGrid);
	
	int datasetcount = GetPlotDataCount();
	int maxpoints = GetMaxPlotDataLength();
	int npoints;
	
	int i, j;
	CellID cid;
	
	pGrid->SetRows(maxpoints+1);
	pGrid->SetCols(2*datasetcount+1);
	//	pGrid->SetFixRowCount(2);
	
	for(i=0; i<datasetcount; ++i)
	{
		npoints = GetAbsPlotData(i)->GetDataCount();
		for(j=0; j<npoints; ++j)
		{
			cid.x = 2*i+1;
			cid.y = j+1;
			pGrid->SetCellDouble(cid, GetAbsData(i)[j].val[0]);
			cid.x = 2*i+2;
			cid.y = j+1;
			pGrid->SetCellDouble(cid, GetAbsData(i)[j].val[1]);
		}
	}
	
	SendMessage(hWndGrid, WM_SETICON, ICON_BIG, (WPARAM)LoadIcon(CGlobal::MyGetModuleHandle(), LPCTSTR(IDI_ICON_GRID_LIB)));
	ShowWindow(hWndGrid, SW_SHOW);*/
}

void		MyShowDataInGrid2(HWND hWndParent, CPlotDataImpl<DataPoint2D> *plotdata, tstring title);

template<class PlotImplT>
void		CDataSetImpl<PlotImplT>::ShowDataInGrid(int nWhich, HWND hWndParent)
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);
	
	if(nWhich<0 || nWhich>=GetPlotDataCount())
	{
		CGlobal::SetLastError(_TEXT("The data index is invalid."));
		return;
	}
	if(GetAbsData(nWhich).size()<=0)
	{
		CGlobal::SetLastError(_TEXT("The data length is zero."));
		return;
	}

	MyShowDataInGrid2(hWndParent, GetAbsPlotData(nWhich), GetDataTitle(GetDataID(nWhich)));
/*	POINT lt={0, 0};
	if(IsWindow(hWndParent))
	{
		ClientToScreen(hWndParent, &lt);
	}
	HWND	hWndGrid = CreateGrid(hWndParent, CGlobal::MyGetModuleHandle(), WS_OVERLAPPEDWINDOW, lt.x, lt.y, CW_USEDEFAULT, 500);
	if(!IsWindow(hWndGrid))
	{
		CGlobal::SetLastError(_TEXT("invalid hwnd."));
		return;
	}
	
	SetWindowText(hWndGrid, GetDataTitle(GetDataID(nWhich)).c_str());
	
	CGrid *pGrid = GetGrid(hWndGrid);
	
//	int datasetcount = GetPlotDataCount();
	int npoints;
	
	int j;
	CellID cid;
	
	npoints = (int)GetAbsData(nWhich).size();
	pGrid->SetRows(npoints+1);
	if(GetAbsPlotData(nWhich)->IsPointCommentExist())
		pGrid->SetCols(4);
	else
		pGrid->SetCols(3);
	//	pGrid->SetFixRowCount(2);
	
	for(j=0; j<npoints; ++j)
	{
		cid.x = 1;
		cid.y = j+1;
		pGrid->SetCellDouble(cid, GetAbsData(nWhich)[j].val[0]);
		cid.x = 2;
		cid.y = j+1;
		pGrid->SetCellDouble(cid, GetAbsData(nWhich)[j].val[1]);
	}
	if(GetAbsPlotData(nWhich)->IsPointCommentExist())
	{
		for(j=0; j<(int)GetAbsPlotData(nWhich)->GetPointComments().size(); ++j)
		{
			int np = GetAbsPlotData(nWhich)->GetPointComments()[j].nIndex;
			if(np>=0 && np<(int)GetAbsData(nWhich).size())
			{
				cid.x = 3;
				cid.y = np+1;
				pGrid->SetCellText(cid, (TCHAR *)GetAbsPlotData(nWhich)->GetPointComments()[j].strComment.c_str());
			}
		}
	}
	
	SendMessage(hWndGrid, WM_SETICON, ICON_BIG, (WPARAM)LoadIcon(CGlobal::MyGetModuleHandle(), LPCTSTR(IDI_ICON_GRID_LIB)));
	ShowWindow(hWndGrid, SW_SHOW);*/
}

Declare_Namespace_End
