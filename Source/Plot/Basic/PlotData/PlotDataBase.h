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
#include "../CChartNameSpace.h"
#include "../MyArchive.h"
#include "../MyString.h"

#include <vector>
#include <io.h>
#include <time.h>

#include "../../Accessary/Sqlite/sqlite.h"

using namespace std;

Declare_Namespace_CChart

template<class PlotDataT, typename DataT>
class	CPlotDataBase
{
public:
	CPlotDataBase();
	virtual ~CPlotDataBase();

	DECLARE_SETTING_FUNCS(CPlotDataBase);
	DECLARE_MYSERIAL(CPlotDataBase);

protected:
	bool	m_bVirtual;

protected:

	SQLite	m_SQLite;
	tstring	m_strDbName;
	tstring	m_strErr;

	bool	m_bOpen;
	bool	m_bKeepOpen;

	CRITICAL_SECTION m_csDB;

public:	
	inline	bool	IsVirtual(){return this->m_bVirtual;}
	inline	void	SetVirtual(bool virt)
	{
		PlotDataT *pT = static_cast<PlotDataT *>(this);
		this->m_bVirtual = virt; 
		CreateDB();
		PushToDBInit(pT->GetData());
	}

public:
	void	InitDbName(tstring strPlotName);
	bool	CreateDB();

	bool	Open();
	void	Close();
	tstring	GetFieldName(int iCol);
	int		GetRecCount();
	int		GetColCount();

public:
	bool	EmptyDB();
	bool	AddPointToDB(const DataT &dp);
	bool	PushToDB(const vector<DataT, AlignedAllocator<DataT> > &vData);
	bool	PushToDBInit(const vector<DataT, AlignedAllocator<DataT> > &vData);
	bool	PopFromDB(vector<DataT, AlignedAllocator<DataT> > &vData);
	bool	PopFromDBInit(vector<DataT, AlignedAllocator<DataT> > &vData);
	bool	PopFromDBInRange(vector<DataT, AlignedAllocator<DataT> > &vData, const double rng[2], int nWhichDim);
	bool	PopFromDBInRange(vector<DataT, AlignedAllocator<DataT> > &vData, const double **rng);
	bool	GetRangeDB(double rng[2], int nWhichDim);
	bool	GetRangeDB();
	bool	DelRecord(int nIndex);//nIndex start from 0;

public:
	bool	SwapDbData();
	void	ConfineCountDB(int nMaxPoints, bool bMaxPointsReset);
};

template<class PlotDataT, typename DataT>
CPlotDataBase<PlotDataT, DataT>::CPlotDataBase()
{
	this->m_bVirtual = false;

	InitDbName(_T("CChart"));

	this->m_strErr = _T("");

	this->m_bOpen = false;
	this->m_bKeepOpen = true;

	InitializeCriticalSection(&this->m_csDB);
}

template<class PlotDataT, typename DataT>
CPlotDataBase<PlotDataT, DataT>::~CPlotDataBase()
{
	Close();
	DeleteCriticalSection(&this->m_csDB);
}

template<class PlotDataT, typename DataT>
void	CPlotDataBase<PlotDataT, DataT>::CopySettings(const CPlotDataBase *src)
{
	DECLARE_MEMBER_SET(Virtual, b);
		
	DECLARE_MEMBER_SET(DbName, str);
	DECLARE_MEMBER_SET(Err, str);
		
	DECLARE_MEMBER_SET(Open, b);
	DECLARE_MEMBER_SET(KeepOpen, b);	
}

template<class PlotDataT, typename DataT>
void	CPlotDataBase<PlotDataT, DataT>::CopyAll(const CPlotDataBase *src)
{
	CopySettings(src);
	
	InitDbName(this->m_strDbName);
}

template<class PlotDataT, typename DataT>
void	CPlotDataBase<PlotDataT, DataT>::Serialize(CMyArchive &ar)
{

	DECLARE_SERIAL_HEADER(ForPlotDataBase);

	DECLARE_SERIAL_MEMBER(Virtual, b);
	
	DECLARE_SERIAL_MEMBER(DbName, str);
	DECLARE_SERIAL_MEMBER(Err, str);
	
	DECLARE_SERIAL_MEMBER(Open, b);
	DECLARE_SERIAL_MEMBER(KeepOpen, b);	
}

template<class PlotDataT, typename DataT>
bool	CPlotDataBase<PlotDataT, DataT>::Open()
{
	if(this->m_bOpen)return true;
	if(this->m_strDbName.length()==0)return false;
	tstring fileName = this->m_strDbName + _T(".db");

	EnterCriticalSection(&this->m_csDB);
	if(!this->m_SQLite.Open(fileName.c_str()))
	{
		this->m_strErr = this->m_SQLite.GetLastErrorMsg();
		LeaveCriticalSection(&this->m_csDB); /* [FIX PD-B-04] single Leave */
		return false;
	}
	
	LeaveCriticalSection(&this->m_csDB);
	this->m_bOpen = true;
	return true;
}

template<class PlotDataT, typename DataT>
void	CPlotDataBase<PlotDataT, DataT>::Close()
{
	if(this->m_bOpen)
	{
		EnterCriticalSection(&this->m_csDB);
		this->m_SQLite.Close();
		this->m_bOpen = false;
		LeaveCriticalSection(&this->m_csDB);
	}
}

template<class PlotDataT, typename DataT>
void	CPlotDataBase<PlotDataT, DataT>::InitDbName(tstring strPlotName)
{
	PlotDataT *pT = static_cast<PlotDataT *>(this);

	TCHAR szTimeString[128];
	//memset(szTimeString, 0, 128);
	struct tm *today;
	time_t ltime;
	_tzset();
	time( &ltime );
#if defined(_MSC_VER) && (_MSC_VER>=1300)
	today = new struct tm;
	memset(today, 0, sizeof(struct tm)); /* [FIX PD-B-12] */
	if(localtime_s(today, &ltime) != 0){memset(today, 0, sizeof(struct tm));} /* [FIX PD-B-12] */
#else
	today = localtime( &ltime );
#endif
	if(!today){memset(szTimeString, 0, sizeof(szTimeString));} /* [FIX PD-B-12] */
	else _tcsftime( szTimeString, 128, _T("%Y%m%d%H%M%S"), today );

	this->m_strDbName = strPlotName;
	this->m_strDbName += szTimeString;
	tstring addition;
	tostringstream ostr;
	ostr<<_T("_ID")<<pT->GetDataID();
	addition = ostr.str();
	this->m_strDbName += addition;
	//m_strDbName += _T(".db");

#if defined(_MSC_VER) && (_MSC_VER>=1300)
	delete today;
#endif
}

template<class PlotDataT, typename DataT>
bool	CPlotDataBase<PlotDataT, DataT>::CreateDB()
{
	InitDbName(_T("CChart"));
	if(this->m_strDbName.length()==0)return false;

	tstring fileName = this->m_strDbName;
	int idx=0;
	TCHAR fix[16];
	do
	{
		idx++;
#if defined(_MSC_VER) && (_MSC_VER>=1300)
		_stprintf_s(fix, 16, _TEXT("_%d"),idx);
#else
		_stprintf(fix, _TEXT("_%d"),idx);
#endif
		fileName = this->m_strDbName;
		fileName += fix;
		fileName += _TEXT(".db");
		if(_taccess(fileName.c_str(),0)==0)continue;//文件已经存在
		this->m_strDbName += fix;
		break;
	}while(true);
	
	//::DeleteFile(m_strDbName.c_str());
	
	this->m_bOpen=false;
	if(!Open())return false;
	
	tstring sql;
	sql =  _T("CREATE TABLE PlotData (" );
	if(sizeof(DataT)/sizeof(double)==1)sql += _T("[X] REAL );");
	else if(sizeof(DataT)/sizeof(double)==2)sql += _T("[X] REAL, [Y] REAL );");
	else sql += _T("[X] REAL, [Y] REAL, [Z] REAL );");
	
	if(!this->m_SQLite.ExcuteNonQuery(sql.c_str()))
	{
		this->m_strErr = this->m_SQLite.GetLastErrorMsg();
		Close();
		return false;
	}
	if(!this->m_bKeepOpen)Close();
	return true;
}

template<class PlotDataT, typename DataT>
tstring	CPlotDataBase<PlotDataT, DataT>::GetFieldName(int iCol)
{
	if(!Open())return _TEXT("");
	
	tstring sql = _T("Select * From PlotData;");
	SQLiteDataReader Reader = this->m_SQLite.ExcuteQuery(sql.c_str());
	this->m_strErr = this->m_SQLite.GetLastErrorMsg();
	
	tstring rst = Reader.GetName(iCol);
	
	Reader.Close();
	if(!this->m_bKeepOpen)Close();
	
	return rst;
}

template<class PlotDataT, typename DataT>
int		CPlotDataBase<PlotDataT, DataT>::GetRecCount()
{
	if(!Open())return 0;
	
	int cnt = 0;
	tstring sql = _T("select count(rowid) from PlotData");
	SQLiteDataReader Reader = this->m_SQLite.ExcuteQuery(sql.c_str());
	Reader.Read();
	cnt = Reader.GetIntValue(0);

	Reader.Close();
	if(!this->m_bKeepOpen)Close();
	return cnt;
}

template<class PlotDataT, typename DataT>
int		CPlotDataBase<PlotDataT, DataT>::GetColCount()
{
	if(!Open())return 0;

	int cnt = 0;
	tstring sql = _T("Select * From PlotData limit 0,1");
	SQLiteDataReader Reader = this->m_SQLite.ExcuteQuery(sql.c_str());
	cnt = Reader.ColumnCount();
	
	Reader.Close();
	if(!this->m_bKeepOpen)Close();
	return cnt;
}

template<class PlotDataT, typename DataT>
bool	CPlotDataBase<PlotDataT, DataT>::EmptyDB()
{
	if(!Open())return false;
	tstring sql = _T("delete from PlotData");
	if(!this->m_SQLite.ExcuteNonQuery(sql.c_str()))
	{
		this->m_strErr = this->m_SQLite.GetLastErrorMsg();
		if(!this->m_bKeepOpen)Close();
		return false;
	}
	if(!this->m_bKeepOpen)Close();
	return true;
}

template<class PlotDataT, typename DataT>
bool	CPlotDataBase<PlotDataT, DataT>::AddPointToDB(const DataT &dp)
{
	if(!Open())return false;
	
	TCHAR sql[256];
#if defined(_MSC_VER) && (_MSC_VER>=1300)
	if(sizeof(DataT)/sizeof(double)==2)
		_stprintf_s(sql, 256, _T("insert into PlotData(X, Y) values(%g, %g);"), dp.val[0], dp.val[1]);
	else if(sizeof(DataT)/sizeof(double)==3)
		_stprintf_s(sql, 256, _T("insert into PlotData(X, Y, Z) values(%g, %g, %g);"), dp.val[0], dp.val[1], dp.val[2]);
	else
		_stprintf_s(sql, 256, _T("insert into PlotData(X) values(%g);"), dp.val[0]);
#else
	if(sizeof(DataT)/sizeof(double)==2)
		_stprintf(sql, _T("insert into PlotData(X, Y) values(%g, %g);"), dp.val[0], dp.val[1]);
	else if(sizeof(DataT)/sizeof(double)==3)
		_stprintf(sql, _T("insert into PlotData(X, Y, Z) values(%g, %g, %g);"), dp.val[0], dp.val[1], dp.val[2]);
	else
		_stprintf(sql, _T("insert into PlotData(X) values(%g);"), dp.val[0]);
#endif
	if(!this->m_SQLite.ExcuteNonQuery(sql))
	{
		this->m_strErr = this->m_SQLite.GetLastErrorMsg();
		if(!this->m_bKeepOpen)Close();
		return false;
	}
	if(!this->m_bKeepOpen)Close();
	return true;
}

template<class PlotDataT, typename DataT>
bool	CPlotDataBase<PlotDataT, DataT>::PushToDB(const vector<DataT, AlignedAllocator<DataT> > &vData)
{
	if(!Open())return false;

	for(size_t i=0; i<vData.size(); ++i)
	{
		if(!AddPointToDB(vData[i]))
		{
			if(!this->m_bKeepOpen)Close();
			return false;
		}
	}

	if(!this->m_bKeepOpen)Close();
	return true;
}

template<class PlotDataT, typename DataT>
bool	CPlotDataBase<PlotDataT, DataT>::PushToDBInit(const vector<DataT, AlignedAllocator<DataT> > &vData)
{
	if(!Open())return false;
	
	if(!EmptyDB())return false;
	
	return PushToDB(vData);
}

template<class PlotDataT, typename DataT>
bool	CPlotDataBase<PlotDataT, DataT>::PopFromDB(vector<DataT, AlignedAllocator<DataT> > &vData)
{
	if(!Open())return false;

	DataT dt;
	tstring sql = _T("select * from PlotData");
	SQLiteDataReader Reader = this->m_SQLite.ExcuteQuery(sql.c_str());
	while(Reader.Read())
	{
		for(int i=0; i<sizeof(DataT)/sizeof(double); ++i)
		{
			dt.val[i] = Reader.GetFloatValue(i);
		}
		vData.push_back(dt);
	}
	
	Reader.Close();
	if(!this->m_bKeepOpen)Close();
	return true;
}

template<class PlotDataT, typename DataT>
bool	CPlotDataBase<PlotDataT, DataT>::PopFromDBInit(vector<DataT, AlignedAllocator<DataT> > &vData)
{
	if(!Open())return false;
	
	vData.clear();
	
	return PopFromDB(vData);
}

template<class PlotDataT, typename DataT>
bool	CPlotDataBase<PlotDataT, DataT>::PopFromDBInRange(vector<DataT, AlignedAllocator<DataT> > &vData, const double rng[2], int nWhichDim)
{
	if(!Open())return false;

	if(nWhichDim<0 || nWhichDim>=sizeof(DataT)/sizeof(double))return false;

	vData.clear();
	
	DataT dt;
	tstring sql = _T("select * from PlotData");
	SQLiteDataReader Reader = this->m_SQLite.ExcuteQuery(sql.c_str());
	while(Reader.Read())
	{
		for(int i=0; i<sizeof(DataT)/sizeof(double); ++i)
		{
			dt.val[i]  = Reader.GetFloatValue(i);
		}
		if(InRange(dt.val[nWhichDim], rng))vData.push_back(dt);
	}
	
	Reader.Close();
	if(!this->m_bKeepOpen)Close();
	return true;
}

template<class PlotDataT, typename DataT>
bool	CPlotDataBase<PlotDataT, DataT>::PopFromDBInRange(vector<DataT, AlignedAllocator<DataT> > &vData, const double **rng)
{
	if(!Open())return false;

	vData.clear();
		
	DataT dt;
	tstring sql = _T("select * from PlotData");
	SQLiteDataReader Reader = this->m_SQLite.ExcuteQuery(sql.c_str());
	while(Reader.Read())
	{
		bool inrng = true;
		for(int i=0; i<sizeof(DataT)/sizeof(double); ++i)
		{
			dt.val[i]  = Reader.GetFloatValue(i);
			if(!InRange(dt.val[i], (double *)rng[i]))inrng = false;
		}
		if(inrng)vData.push_back(dt);
	}
	
	Reader.Close();
	if(!this->m_bKeepOpen)Close();
	return true;
}

template<class PlotDataT, typename DataT>
bool	CPlotDataBase<PlotDataT, DataT>::GetRangeDB(double rng[2], int nWhichDim)
{
	if(!Open())return false;
	if(nWhichDim<0 || nWhichDim>=sizeof(DataT)/sizeof(double))return false;
	
	int nRecCount = GetRecCount();
	if(nRecCount<=0)
	{
		return false;
	}
	
	tstring sql;
	if(0==nWhichDim)
	{
		sql = _T("select X from PlotData order by X");
	}
	else if(1==nWhichDim)
	{
		sql = _T("select Y from PlotData order by Y");
	}
	else
	{
		sql = _T("select Z from PlotData order by Z");
	}
	SQLiteDataReader Reader = this->m_SQLite.ExcuteQuery(sql.c_str());

	int cnt=0;
	while(Reader.Read())
	{
		if(0 == cnt)rng[0] = Reader.GetFloatValue(0);
		if(nRecCount-1 == cnt)rng[1] = Reader.GetFloatValue(0);
		cnt++;
	}
	
	Reader.Close();
	if(!this->m_bKeepOpen)Close();
	return true;
}

template<class PlotDataT, typename DataT>
bool	CPlotDataBase<PlotDataT, DataT>::GetRangeDB()
{
	PlotDataT *pT = static_cast<PlotDataT *>(this);

	for(int i=0; i<sizeof(DataT)/sizeof(double); ++i)
	{
		if(!GetRangeDB(pT->GetDataRange1D(i), i))return false;
	}
	return true;
}

template<class PlotDataT, typename DataT>
bool	CPlotDataBase<PlotDataT, DataT>::DelRecord(int nIndex)
{
	if(!Open())return false;

	int nRec = GetRecCount();
	if(nIndex<0 || nIndex>=nRec)return false;

	TCHAR sql[256];
#if defined(_MSC_VER) && (_MSC_VER>=1300)
	_stprintf_s(sql, 256, _T("select rowid from PlotData;"));
#else
	_stprintf(sql, _T("select rowid from PlotData;"));
#endif

	int nRowID = -1;
	int cnt = 0;

	SQLiteDataReader Reader = this->m_SQLite.ExcuteQuery(sql);

	while(Reader.Read())
	{
		if(cnt == nIndex)
		{
			nRowID = Reader.GetIntValue(0);
			break;
		}
		cnt++;
	}
	if(nRowID<0)
	{
		Reader.Close();
		if(!this->m_bKeepOpen)Close();
		return false;
	}

#if defined(_MSC_VER) && (_MSC_VER>=1300)
	_stprintf_s(sql, 256, _T("delete from PlotData where rowid=%d;"), nRowID);
#else
	_stprintf(sql, _T("delete from PlotData where rowid=%d;"), nRowID);
#endif

	Reader = this->m_SQLite.ExcuteQuery(sql);
	
	Reader.Close();
	if(!this->m_bKeepOpen)Close();
	return true;
}

template<class PlotDataT, typename DataT>
bool	CPlotDataBase<PlotDataT, DataT>::SwapDbData()
{
	PlotDataT *pT = static_cast<PlotDataT *>(this);

	vector<DataT, AlignedAllocator<DataT> > vData;
	swap(vData, pT->GetData());

	if(!PopFromDBInit(pT->GetData()))
	{
		swap(vData, pT->GetData());
		return false;
	}
	if(!PushToDB(vData))
	{
		return false;
	}
	return true;
}

template<class PlotDataT, typename DataT>
void	CPlotDataBase<PlotDataT, DataT>::ConfineCountDB(int nMaxPoints, bool bMaxPointsReset)
{
	PlotDataT *pT = static_cast<PlotDataT *>(this);

	if(nMaxPoints<=0)return;
	
	int nRec = GetRecCount();
	bool bOccur = (nRec>nMaxPoints)?true:false;
	if(!bOccur)return;
	
	if(bMaxPointsReset)
	{
		if(nRec>=nMaxPoints)
		{
			EmptyDB();
		}
	}
	else
	{
		while(GetRecCount()>nMaxPoints)
		{
			DelRecord(0);
		}
		if(bOccur)
		{
			for(int i=0; i<sizeof(DataT)/sizeof(double); ++i)
			{
				GetRangeDB(pT->GetDataRange1D(i), i);
			}
		}
	}
}

Declare_Namespace_End