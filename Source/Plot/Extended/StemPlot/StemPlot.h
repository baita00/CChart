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

#ifndef __STEMPLOT_H_122333444455555__
#define __STEMPLOT_H_122333444455555__

#include <windows.h>
#include "../../Basic/MyString.h"
#include "../../Basic/CChartNameSpace.h"
#include "../../Basic/MyArchive.h"
#include "../../Basic/MyDeclares.h"
#include <vector>
#include <map>
using namespace std;

Declare_Namespace_CChart

class	CStemPlot
{
public:
	CStemPlot();
	virtual ~CStemPlot();

	void	SetDefaults();

	DECLARE_SETTING_FUNCS(CStemPlot);
	DECLARE_MYSERIAL(CStemPlot);

protected:
	DECLARE_FIELD_GENE(int, StemBase, n);
	DECLARE_FIELD_GENE(int, MaxSeries, n);
	int			m_nMaxSeriesLen;
	double		m_fRatioOccupy;
	DECLARE_FIELD_BOOL_V(bool, AddUpMode, b);
	DECLARE_FIELD_BOOL_V(bool, 3DStem, b);
	DECLARE_FIELD_GENE(double, 3DStemThick, f);
	DECLARE_FIELD_GENE(double, 3DStemAngle, f);
	DECLARE_FIELD_BOOL_V(bool, ForceYZeroStart, b);
	DECLARE_FIELD_GENE(COLORREF, StemEdgeColor, cr);
	vector<tstring> m_vstrLabels;

	DECLARE_FIELD_BOOL_V(bool, DeltaMode, b);
	DECLARE_FIELD_BOOL_V(bool, DeltaModeLastBack, b);
	
public:
	inline	int		GetMaxSeriesLen() { return this->m_nMaxSeriesLen; }
	inline	virtual	void	SetMaxSeriesLen(int len) { if( len>0 )this->m_nMaxSeriesLen = len; }
	inline	double	GetRatioOccupy() { return this->m_fRatioOccupy; }
	inline	void	SetRatioOccupy( double ratio ) { if(ratio<=0 || ratio>1)return; this->m_fRatioOccupy = ratio;}
	inline	bool	IsNormalDirect(){return this->m_nStemBase==kStemBaseBottom || this->m_nStemBase==kStemBaseTop;}
};

Declare_Namespace_End

#endif