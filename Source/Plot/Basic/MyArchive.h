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

#pragma warning(disable:4786)

#include "CChartNameSpace.h"
#include "MyString.h"
#include "MyDeclares.h"
#include <windows.h>
#include <fstream>
#include <map>
using namespace std;

Declare_Namespace_CChart

#define DECLARE_SIMPLE_VECTOR_SERIALIZE(typeName)\
	CMyArchive	&operator>>(vector<typeName> &vV);\
	CMyArchive	&operator<<(const vector<typeName> &vV);

#define IMPLEMENT_SIMPLE_VECTOR_SERIALIZE(className, typeName)\
	CMyArchive	&className::operator>>(vector<typeName> &vV)\
	{\
		if(!m_fStream.is_open())return *this;\
		int cnt;\
		m_fStream>>cnt; if(cnt<0||cnt>(1<<24)){m_fStream.setstate(std::ios::failbit);cnt=0;} /* [FIX FE7] */\
		if(cnt>=0)vV.resize(cnt);\
		\
		for(int i=0; i<cnt; ++i)\
		{\
			(*this)>>vV[i];\
		}\
		return *this;\
	}\
	CMyArchive	&className::operator<<(const vector<typeName> &vV)\
	{\
		if(!m_fStream.is_open())return *this;\
		m_fStream<<vV.size()<<" ";\
		for(size_t i=0; i<vV.size(); ++i)\
		{\
			(*this)<<vV[i];\
		}\
		return *this;\
	}

class CMyArchive
{
public:
	CMyArchive();
	CMyArchive(const tstring &fileName, bool bStore);
	virtual ~CMyArchive();
	
protected:
	fstream m_fStream;
	DECLARE_FIELD_BOOL_V(bool, Storeing, b);
	DECLARE_FIELD_GENE_CONSTREFER(tstring, FileName, str);
	DECLARE_FIELD_GENE_CONSTREFER(tstring, CurName, str);
	static int m_nArchiveVersion; /* [FIX AV-2] static: zero object-layout / ABI change */
	
public:
	std::fstream::pos_type TellPos(){return this->m_fStream.tellg();} /* [FIX PD-ARCH] */
	void SeekPos(std::fstream::pos_type p){this->m_fStream.clear();this->m_fStream.seekg(p);} /* [FIX PD-ARCH] */
	static int GetArchiveVersion(){return m_nArchiveVersion;} /* [FIX AV-2] */
	static void SetArchiveVersion(int v){m_nArchiveVersion=v;} /* [FIX AV-2] */
	bool WriteArchiveHeader(); /* [FIX AV-2] */
	bool ReadArchiveHeader();  /* [FIX AV-2] */
	bool	IsOpen(); /* [FIX PD-ARCH] seek helpers added above */
	bool	Open();
	bool	Open(const tstring &fileName, bool bStore);
	void	Flush();	
	
	template<class T>
	CMyArchive	&operator>>(T &val)
	{
		if(!this->m_fStream.is_open())return *this;
		this->m_fStream>>val;
		return *this;
	}
	
	template<class T>
	CMyArchive	&operator<<(const T &val)
	{
		if(!this->m_fStream.is_open())return *this;
		this->m_fStream<<val<<" ";
		return *this;
	}
	
	CMyArchive	&operator>>(TCHAR *str);
	CMyArchive	&operator<<(const TCHAR *str);
	CMyArchive	&operator>>(tstring &str);
	CMyArchive	&operator<<(const tstring &str);
	CMyArchive	&operator>>(LOGFONT &logFont);
	CMyArchive	&operator<<(const LOGFONT &logFont);
	CMyArchive	&operator>>(HBITMAP &hb);
	CMyArchive	&operator<<(const HBITMAP &hb);
	CMyArchive	&operator>>(RECT &rect);
	CMyArchive	&operator<<(const RECT &rect);
	CMyArchive	&operator>>(POINT &pt);
	CMyArchive	&operator<<(const POINT &pt);
	CMyArchive	&operator>>(SIZE &sz);
	CMyArchive	&operator<<(const SIZE &sz);
	CMyArchive	&operator>>(DataPoint2D &dr);
	CMyArchive	&operator<<(const DataPoint2D &dr);
	// [FIX Z2] bit-exact floating-point serialization: explicit overloads beat the
	// generic template (which used the stream default 6 significant digits and lost
	// precision on round-trip). 17 sig digits guarantee binary64 round-trip; 9 for float.
	CMyArchive	&operator<<(double val);
	CMyArchive	&operator<<(float val);
	DECLARE_SIMPLE_VECTOR_SERIALIZE(int);
	DECLARE_SIMPLE_VECTOR_SERIALIZE(float);
	DECLARE_SIMPLE_VECTOR_SERIALIZE(double);
	DECLARE_SIMPLE_VECTOR_SERIALIZE(COLORREF);
	DECLARE_SIMPLE_VECTOR_SERIALIZE(tstring);
	CMyArchive	&operator>>(vector<DataRange> &vdr);
	CMyArchive	&operator<<(const vector<DataRange> &vdr);
	CMyArchive	&operator>>(vector<SegmentColor> &vdr);
	CMyArchive	&operator<<(const vector<SegmentColor> &vdr);
	CMyArchive	&operator>>(MyVData2D &vdr);
	CMyArchive	&operator<<(const MyVData2D &vdr);
	CMyArchive	&operator>>(map<int, tstring> &maps);
	CMyArchive	&operator<<(map<int, tstring> &maps);
	CMyArchive	&operator>>(map<int, COLORREF> &maps);
	CMyArchive	&operator<<(map<int, COLORREF> &maps);
	CMyArchive	&operator>>(PointComment &pc);
	CMyArchive	&operator<<(const PointComment &pc);
	CMyArchive	&operator>>(vector<PointComment> &vpc);
	CMyArchive	&operator<<(const vector<PointComment> &vpc);
	CMyArchive	&operator>>(vector<MultiColorPoint> &vpc);
	CMyArchive	&operator<<(const vector<MultiColorPoint> &vpc);
	CMyArchive	&operator>>(vector<CtrlPoint> &vpc);
	CMyArchive	&operator<<(const vector<CtrlPoint> &vpc);
	CMyArchive	&operator>>(vector<BendingSect> &vpc);
	CMyArchive	&operator<<(const vector<BendingSect> &vpc);
	CMyArchive	&operator>>(vector<MetaObject> &vpc);
	CMyArchive	&operator<<(const vector<MetaObject> &vpc);
	CMyArchive	&operator>>(vector<MetaGraph> &vmg);
	CMyArchive	&operator<<(const vector<MetaGraph> &vmg);
	CMyArchive	&operator>>(vector<AxisSegColors> &vpc);
	CMyArchive	&operator<<(const vector<AxisSegColors> &vpc);
	CMyArchive	&operator>>(vector<TrendPoint> &vpc);
	CMyArchive	&operator<<(const vector<TrendPoint> &vpc);
	CMyArchive	&operator>>(vector<BoxNode*> &vpc);
	CMyArchive	&operator<<(const vector<BoxNode*> &vpc);
};

Declare_Namespace_End