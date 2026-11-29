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
#include "../MyDeclares.h"
#include "../MyString.h"
#include <vector>

Declare_Namespace_CChart

template<class PlotDataT>
class CPlotDataPointComments
{
public:
	CPlotDataPointComments(){};
	virtual ~CPlotDataPointComments(){};

	void		CopySettings(const CPlotDataPointComments *src)
	{
		this->m_vPointComments = src->m_vPointComments;
	}
	void		CopyAll(const CPlotDataPointComments *src)
	{
		CopySettings(src);
	}
	void		Serialize(CMyArchive &ar)
	{
		DECLARE_SERIAL_HEADER(ForPlotDataPointComments);
		DECLARE_SERIAL_MEMBER(PointComments, v);
	}
protected:
	std::vector<PointComment>	m_vPointComments;
public:
	inline	vector<PointComment>	&GetPointComments(){return this->m_vPointComments;}
	inline	void					AddPointComment(PointComment pc){this->m_vPointComments.push_back(pc);}
	inline	void					AddPointComment(int nIndex, tstring comment){PointComment pc; pc.nIndex=nIndex; pc.strComment=comment; AddPointComment(pc);}
	inline	void					ClearPointComments(){this->m_vPointComments.clear();}
	inline	bool					IsPointCommentExist()
	{
		PlotDataT *pT = static_cast<PlotDataT *>(this);
		for(int i=0; i<(int)this->m_vPointComments.size(); ++i)
		{
			if(this->m_vPointComments[i].nIndex>=0 && this->m_vPointComments[i].nIndex<pT->GetDataCount())
				return true;
		}
		return false;
	}
	inline	const tstring			&GetPointComment(int nIndex)
	{
		for(int i=0; i<(int)this->m_vPointComments.size(); ++i)
		{
			if(this->m_vPointComments[i].nIndex == nIndex)
			{
				return this->m_vPointComments[i].strComment;
			}
		}
		return CGlobal::m_strNull;
	}
};

Declare_Namespace_End