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
#include <map>

Declare_Namespace_CChart

// how to show datapoint infomation
enum
{
	kShowDataPointInfoX = 0,
	kShowDataPointInfoY = 1,
	kShowDataPointInfoXY = 2,
	
	kShowDataPointInfoTypeCount
};

class CPlotDataPointInfo
{
public:
	CPlotDataPointInfo();
	virtual	~CPlotDataPointInfo();
protected:
	void	SetDefaults();

	DECLARE_SETTING_FUNCS(CPlotDataPointInfo);
	DECLARE_MYSERIAL(CPlotDataPointInfo);

protected:
	DECLARE_FIELD_BOOL_V(bool, DataPointInfoShow, b);
	DECLARE_FIELD_GENE(int, DataPointInfoType, n);
	DECLARE_FIELD_GENE(int, DataPointInfoFrequency, n);
	DECLARE_FIELD_GENE(int, DataPointInfoStartIndex, n);

protected:
	std::map<int, tstring> m_mapDataPointInfomation;

public:
	void	AddDataPointInfomation(int nPointIndex, const tstring &comment);
	void	EraseDataPointInfomation(int nPointIndex);
	bool	GetDataPointInfomation(int nPointIndex, tstring &comment);

};

Declare_Namespace_End