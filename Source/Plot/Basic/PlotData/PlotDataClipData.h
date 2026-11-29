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

#include <vector>
using namespace std;

#include "../CChartNameSpace.h"
#include "../MyArchive.h"

Declare_Namespace_CChart

template<typename DataT>
class CPlotDataClipData
{
public:
	CPlotDataClipData()
	{
		SetDefaults();
	}
	virtual ~CPlotDataClipData()
	{
		
	}

	void				SetDefaults()
	{
		for(int i=0; i<sizeof(DataT)/sizeof(double); ++i)
		{
			this->m_pbClipData[i] = false;
		}

		this->m_pnClipRange[0] = this->m_pnClipRange[1] = -1;
	}

	void		CopySettings(const CPlotDataClipData *src)
	{
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
		memcpy_s(this->m_pbClipData, sizeof(DataT)/sizeof(double)*sizeof(bool), src->m_pbClipData, sizeof(DataT)/sizeof(double)*sizeof(bool));
		memcpy_s(this->m_pnClipRange, 2*sizeof(int), src->m_pnClipRange, 2*sizeof(int));
#else
		memcpy(this->m_pbClipData, src->m_pbClipData, sizeof(DataT)/sizeof(double)*sizeof(bool));
		memcpy(this->m_pnClipRange, src->m_pnClipRange, 2*sizeof(int));
#endif
	}
	void		CopyAll(const CPlotDataClipData *src)
	{
		CopySettings(src);
	}

	void		Serialize(CMyArchive &ar)
	{
		DECLARE_SERIAL_HEADER(ForPlotDataClipData);

		DECLARE_SERIAL_MEMBER(ClipRange[0], pn);
		DECLARE_SERIAL_MEMBER(ClipRange[1], pn);
		for(int i=0; i<sizeof(DataT)/sizeof(double); ++i)
		{
			DECLARE_SERIAL_MEMBER(ClipData[i], pb);
		}
	}

protected:
	bool		m_pbClipData[sizeof(DataT)/sizeof(double)];

public:
	int			m_pnClipRange[2];

public:
	inline	bool		*GetClipData(){ return this->m_pbClipData; }
	inline	bool		IsClipXData(){ return this->m_pbClipData[0]; }
	inline	void		SetClipXData(bool clip){ this->m_pbClipData[0] = clip; }
	inline	bool		IsClipYData(){ return this->m_pbClipData[1]; }
	inline	void		SetClipYData(bool clip){ this->m_pbClipData[1] = clip; }
	inline	bool		IsClipZData(){ return this->m_pbClipData[2]; }
	inline	void		SetClipZData(bool clip){ this->m_pbClipData[2] = clip; }
	inline	bool		IsClipData(){int i; for(i=0; i<sizeof(DataT)/sizeof(double); ++i){if(this->m_pbClipData[i])return true;} return false;}
};

Declare_Namespace_End