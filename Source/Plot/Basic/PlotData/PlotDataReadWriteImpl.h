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

#include "../MyString.h"
#include <vector>
#include "PlotDataReadWrite.h"
#include "PlotData.h"   // GetDataLine (free template) used below; also pulls PlotUtility.h for MyTime2Str

Declare_Namespace_CChart

template<class PlotDataT, typename DataT>
class CPlotDataReadWriteImpl : public CPlotDataReadWrite
{
public:
	CPlotDataReadWriteImpl();
	virtual ~CPlotDataReadWriteImpl();

public:
	bool				ReadFromBuff(tstring buff);
	bool				ReadFromFile(tstring filename);
	bool				WriteToFile(tofstream &ofs);
	bool				WriteToFile(tstring filename);
	bool				AppendToFile(tstring filename);
	bool				WriteToBuff(tstring &buff);
	bool				AppendToBuff(tstring &buff);
};

template<class PlotDataT, typename DataT>
CPlotDataReadWriteImpl<PlotDataT, DataT>::CPlotDataReadWriteImpl()
{
	
}

template<class PlotDataT, typename DataT>
CPlotDataReadWriteImpl<PlotDataT, DataT>::~CPlotDataReadWriteImpl()
{
	
}


template<class PlotDataT, typename DataT>
bool CPlotDataReadWriteImpl<PlotDataT, DataT>::ReadFromBuff(tstring buff)
{
	PlotDataT *pT = static_cast<PlotDataT *>(this);

	int	dim = sizeof(DataT)/sizeof(double);
	if(dim<=0 || dim>3)return false;
	
	tstring	pattern;
	if(dim==1)
	{
		pattern = _TEXT("^-?\\d+(\\.\\d*)?([eE][+-]?\\d*)?\\s*$");
	}
	else if(dim==2)
	{
		pattern = _TEXT("^(-?\\d+(\\.\\d*)?([eE][+-]?\\d*)?\\s*){2}$");
	}
	else if(dim==3)
	{
		pattern = _TEXT("^(-?\\d+(\\.\\d*)?([eE][+-]?\\d*)?\\s*){3}$");
	}

	tstring aline;
	CRegexpT <TCHAR> dataline(pattern.c_str());
	MatchResult rst1;
	int match1;
	
	DataT datapoint;

	vector<DataT, AlignedAllocator<DataT> > vData;
	tstring value;
	tstring::size_type curpos;
	
	curpos=0;
	do
	{
		aline=readline(buff,curpos);
		if(aline.length()==0)
			break;
		trimspace(aline);
		rst1=dataline.MatchExact(aline.c_str());
		match1=rst1.IsMatched();
		if(match1)
		{
			GetDataPoint(aline, datapoint, dim);
			vData.push_back(datapoint);
		}
	}while(curpos != tstring::npos);

	if(vData.size()<=0)
	{
		return false;
	}
	else
	{
		pT->GetPData()->clear();
		//*pT->m_pvData = vData;
		pT->GetData() = vData;
		return true;
	}
}

template<class PlotDataT, typename DataT>
bool CPlotDataReadWriteImpl<PlotDataT, DataT>::ReadFromFile(tstring filename)
{
	tifstream ifs;
#if defined(_UNICODE) || defined(UNICODE)
	string name;
	if(!mywcs2mbs(filename, name))return false;
	ifs.open(name.c_str());
#else
	ifs.open(filename.c_str());
#endif
	if(!ifs.is_open())return false;
	
	int filesize=get_file_size(filename.c_str());
	TCHAR *pBuff=new TCHAR[filesize+1];
	memset(pBuff,0,(filesize+1)*sizeof(TCHAR));
	ifs.read(pBuff,filesize);
	tstring content=pBuff;
	delete []pBuff;
	ifs.close();

	return ReadFromBuff(content);
}

template<class PlotDataT, typename DataT>
bool	CPlotDataReadWriteImpl<PlotDataT, DataT>::WriteToFile(tofstream &ofs)
{
	PlotDataT *pT = static_cast<PlotDataT *>(this);

	if(!ofs.is_open() || pT->GetData().size()<=0)
		return false;
	
	tstring content;
	if(!WriteToBuff(content))
		return false;

	ofs.write(content.c_str(), content.length());
	return true;
}

template<class PlotDataT, typename DataT>
bool	CPlotDataReadWriteImpl<PlotDataT, DataT>::WriteToFile(tstring filename)
{
	PlotDataT *pT = static_cast<PlotDataT *>(this);

	if(pT->GetData().size()<=0)
		return false;
	tofstream ofs;
#if defined(_UNICODE) || defined(UNICODE)
	string name;
	if(!mywcs2mbs(filename, name))return false;
	ofs.open(name.c_str());
#else
	ofs.open(filename.c_str());
#endif
	if(!ofs.is_open())return false;
	bool ret = WriteToFile(ofs);
	ofs.close();

	return ret;
}

template<class PlotDataT, typename DataT>
bool	CPlotDataReadWriteImpl<PlotDataT, DataT>::AppendToFile(tstring filename)
{
	PlotDataT *pT = static_cast<PlotDataT *>(this);

	if(pT->GetData().size()<=0)
		return false;

	tofstream ofs;
#if defined(_UNICODE) || defined(UNICODE)
	string name;
	if(!mywcs2mbs(filename, name))return false;
	ofs.open(name.c_str(), tios::app);
#else
	ofs.open(filename.c_str(),tios::app);
#endif
	if(!ofs.is_open())return false;
	bool ret = WriteToFile(ofs);
	ofs.close();
	return ret;
}

template<class PlotDataT, typename DataT>
bool	CPlotDataReadWriteImpl<PlotDataT, DataT>::WriteToBuff(tstring &buff)
{
	PlotDataT *pT = static_cast<PlotDataT *>(this);

	if(pT->GetData().size()<=0)
		return false;
	
	buff = _TEXT("");
	return AppendToBuff(buff);
}

template<class PlotDataT, typename DataT>
bool	CPlotDataReadWriteImpl<PlotDataT, DataT>::AppendToBuff(tstring &buff)
{
	PlotDataT *pT = static_cast<PlotDataT *>(this);

	int	dim = sizeof(DataT)/sizeof(double);
	if(dim<=0 || dim>3)return false;

	if(pT->GetData().size()<=0)
		return false;

	bool *pbTime = new bool[dim];
	bool *pbSaveTime = new bool[dim];
	tstring *pstrTimeFormat = new tstring[dim];
	for(int i=0; i<dim; ++i)
	{
		pbTime[i] = false;
		pbSaveTime[i] = false;
		pstrTimeFormat[i] =  _TEXT("%Y/%m/%d-%H:%M:%S");
		
		if( (i==0 && pT->GetPlot()->IsXTime()) || (i==1 && pT->GetPlot()->IsYTime()) )
		{
			pbTime[i] = true;
			if(this->m_bSaveTimeFormat)
			{
				pbSaveTime[i] = true;
				
				if(i==0)pstrTimeFormat[i] = pT->GetPlot()->GetXTimeFormat();
				else pstrTimeFormat[i] = pT->GetPlot()->GetYTimeFormat();
				
				replace_all(pstrTimeFormat[i], _T("\n"), _T("-"));
			}
			
		}
	}
	
	tstring aline;
	for(int i=0; i<(int)pT->GetData().size(); ++i)
	{
		GetDataLine(pT->GetData()[i], dim, pbTime, pbSaveTime, pstrTimeFormat, pT->GetSpaceSeparator(), aline);
		buff += aline;
	}

	delete []pbTime;
	delete []pbSaveTime;
	delete []pstrTimeFormat;
	
	return true;
}

Declare_Namespace_End