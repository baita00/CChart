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
#pragma warning(disable:4200)

//#include "../MyGdiPlus.h"
#include "../../Accessary/Deelx/deelx.h"
#include "../MyString.h"
#include "../Global.h"
#include "../CChartNameSpace.h"
#include "../MyArchive.h"
#include <vector>
#include <map>
#include <string>
#include <algorithm>
#include <functional>
#include "gl/gl.h"

#include "PlotDataPointComments.h"
#include "PlotDataMvsMixMode.h"
#include "PlotDataUnits.h"
//#include "PlotDataReadWrite.h"
#include "PlotDataSegHide.h"
#include "PlotDataRange.h"
#include "PlotDataClipData.h"
#include "PlotDataDrag.h"
#include "../PlotUtility.h"   // MyTime2Str used by GetDataLine (free function)
#include "PlotDataDraw.h"
#include "PlotDataBase.h"

Declare_Namespace_CChart

void ClearAdjoinCoincide(MyVData2D& vData);

template<typename DataT>
void GetDataPoint(tstring aline, DataT &result, int dim)
{
	tistringstream istr(aline);
	int i;
	for(i=0; i<dim; ++i)
	{
		istr>>result.val[i];
	}
}
template<typename DataT>
void GetDataLine(DataT datapoint, int dim, bool *pbTime, bool *pbSaveTime, tstring *pstrTimeFormat, tstring space, tstring &result)
{
	tostringstream ostr;
	tstring timeStr;
	for(int i=0; i<dim; ++i)
	{
		if(!pbSaveTime[i])
		{
			if(!pbTime[i])
			{
				ostr<<datapoint.val[i];
			}
			else
			{
				ostr<<time_t(datapoint.val[i]);
			}
		}
		else
		{
			timeStr = MyTime2Str(time_t(datapoint.val[i]), pstrTimeFormat[i]);
			ostr<<timeStr;
		}
		if(i<dim-1)	ostr<<space.c_str();
		else	ostr<<_TEXT("\n");
	}
	result = ostr.str();
}

template<typename DataT>
void ComputeDataRange(vector<DataT, AlignedAllocator<DataT> > vData, int nWhichDim, double *range)
{
	if(nWhichDim<0 || nWhichDim>=sizeof(DataT)/sizeof(double))return;
	if(vData.size()==0)return;

	range[0] = fMaxVal;
	range[1] = -fMaxVal;
	for(size_t i=0; i<vData.size(); ++i)
	{
		if(vData[i].val[nWhichDim]<range[0])range[0]=vData[i].val[nWhichDim];
		if(vData[i].val[nWhichDim]>range[1])range[1]=vData[i].val[nWhichDim];
	}
}

template<typename DataT>
void ReCalcDataRange4Add(vector<DataT, AlignedAllocator<DataT> > &vAdd, int nWhichDim, double *range)
{
	if(nWhichDim<0 || nWhichDim>=sizeof(DataT)/sizeof(double))return;
	int i;
	for(i=0; i<(int)vAdd.size(); ++i)
	{
		if(vAdd[i].val[nWhichDim]<range[0])range[0]=vAdd[i].val[nWhichDim];
		if(vAdd[i].val[nWhichDim]>range[1])range[1]=vAdd[i].val[nWhichDim];
	}
}

template<typename DataT>
void ReCalcDataRange4Rmv(vector<DataT, AlignedAllocator<DataT> > vData, vector<DataT, AlignedAllocator<DataT> > &vRmv, int nWhichDim, double *range)
{
	if(nWhichDim<0 || nWhichDim>=sizeof(DataT)/sizeof(double))return;
	int i;
	double rng[2];
	ComputeDataRange(vRmv, nWhichDim, rng);
	if(rng[0]<range[0] || rng[1]>range[1])
	{
		ComputeDataRange(vData, nWhichDim, range);
	}
}

static int nWhichDimCmp = 0;

template<typename DataT>
bool vLess(const DataT &d1, const DataT &d2)
{
	return d1.val[nWhichDimCmp] < d2.val[nWhichDimCmp];
}
template<typename DataT>
bool vGreat(const DataT &d1, const DataT &d2)
{
	return d1.val[nWhichDimCmp] > d2.val[nWhichDimCmp];
}

//void	InstanceTemplatedDataFunctions();
class CBaseProp;

typedef void (CopyExtPointor)(CBaseProp **ppDest, const CBaseProp *pSrc);

class CBaseProp
{
public:
	CBaseProp(){this->m_strPropName = _TEXT("");}
	virtual ~CBaseProp(){}

	virtual	void	Serialize(CMyArchive &ar)=0;
	
	static	CBaseProp *CreateProp(tstring name);
	static	CopyExtPointor *GetFcnCopier(tstring name);
	
	DECLARE_FIELD_GENE_CONSTREFER(tstring, PropName, str);
};


// template<class T>
// class CExtPropReleaser
// {
// public:
// 	static void FcnReleaser(void **ppExt)
// 	{
// 		if(!ppExt || !*ppExt)return;
// 		
// 		delete (T *)(*ppExt);
// 		*ppExt = 0;
// 	}
// };

template<class T>
class CExtPropCopier
{
public:
	static	void FcnCopier(CBaseProp **ppDest, const CBaseProp *pSrc)
	{
		if(!ppDest || !pSrc)return;

		if(*ppDest)delete *ppDest;
		*ppDest = new T;

		((T*)*ppDest)->CopyAll((T*)pSrc);
	}
};


////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////

template<typename DataT>
class CPlotData : public CPlotDataPointComments<CPlotData<DataT> >,
				  public CPlotDataMvsMixMode<DataT>,
				  public CPlotDataUnits<DataT>,
				  //public CPlotDataReadWrite<CPlotData<DataT>, DataT>,
				  public CPlotDataSegHide,
				  public CPlotDataRange<DataT>,
				  public CPlotDataClipData<DataT>,
				  public CPlotDataDrag,
				  public CPlotDataDraw<DataT>,
				  public CPlotDataBase<CPlotData<DataT>, DataT>
{
public:
	CPlotData();
	virtual ~CPlotData();

	void		SetDefaults();
	void		DeleteUsedHandles();

	void		CopyMySettings(const CPlotData<DataT> *src);
	DECLARE_SETTING_FUNCS(CPlotData<DataT>);
	DECLARE_MYSERIAL(CPlotData<DataT>);

protected:
	std::vector<DataT, AlignedAllocator<DataT> >	*m_pvData;
	std::vector<DataT, AlignedAllocator<DataT> >	*m_pvDataSaved;

	tstring				m_strTitle;
	DECLARE_FIELD_GENE_CONSTREFER(tstring, Appendix, str);

	DECLARE_FIELD_GENE(int, DataLevel, n);

	DECLARE_FIELD_GENE(int, SortType, n);

	DECLARE_FIELD_GENE_CONSTREFER(tstring, SpaceSeparator, str);

	DECLARE_FIELD_GENE(int, MaxPoints, n);
	DECLARE_FIELD_BOOL_V(bool, MaxPointsReset, b);
	DECLARE_FIELD_BOOL_V(bool, AutoRemoveFirstPointSafeButSlow, b);

protected:
	DECLARE_FIELD_GENE(int, DataID, n);
	DECLARE_FIELD_GENE(int, PlotType, n);

	// for color
	DECLARE_FIELD_GENE(COLORREF, DataColor, cr);// An RGB value for initial color
	DECLARE_FIELD_GENE(COLORREF, PlotColor, cr);// An RGB value for really plotting
	DECLARE_FIELD_BOOL_V(bool, AutoColor, b);// Let the program choose color

	map<int, COLORREF> m_mapSinglePointColor;

	GLfloat		m_fvDataColor[4]; // 3D
	GLfloat		m_fvPlotColor[4]; // 3D, An RGB value

	// for the line property
	DECLARE_FIELD_BOOL_V(bool, DataLineShow, b);
	DECLARE_FIELD_GENE(int, DataLineSize, n);
	DECLARE_FIELD_GENE(int, PlotLineSize, n);
	DECLARE_FIELD_GENE(int, DataLineStyle, n);
	DECLARE_FIELD_GENE(int, PlotLineStyle, n);
	DECLARE_FIELD_BOOL_V(bool, AutoLineStyle, b);
	DECLARE_FIELD_GENE(int, LineCapStart, n);
	DECLARE_FIELD_GENE(int, LineCapEnd, n);
	DECLARE_FIELD_GENE(int, LineJoint, n);
	DECLARE_FIELD_GENE(int, BarMode, n);
	DECLARE_FIELD_BOOL_V(bool, BSpline, b);

	DECLARE_FIELD_BOOL_V(bool, Visible, b);
	DECLARE_FIELD_BOOL_V(bool, Selected, b);
	DECLARE_FIELD_BOOL_V(bool, Lighted, b);
	int			m_nIdxPtSelected;
	int			m_nIdxPtLighted;
	DECLARE_FIELD_BOOL_V(bool, React, b);
	DECLARE_FIELD_BOOL_V(bool, AutoSmooth, b);
	DECLARE_FIELD_BOOL_V(bool, ForceGdiPlus, b);

	DECLARE_FIELD_BOOL_V(bool, Sorted, b);
	DECLARE_FIELD_BOOL_V(bool, SortedIndeed, b);
	DECLARE_FIELD_GENE(int, WhichDimSorted, n);

	DECLARE_FIELD_BOOL_V(bool, Changed, b);
	DECLARE_FIELD_GENE(SIZE, PlotOffset, size);

	virtual	tstring	GetPlotName()=0;
public:
	// for extended properties
	CBaseProp		*m_pExtProp;
	CopyExtPointor	*m_fcnExtPropCopier;

public:
	bool		m_pbAltFlags[sizeof(DataT)/sizeof(double)];
	DECLARE_FIELD_GENE_PUB(int, SLMode, n);// for interaction

	DECLARE_FIELD_GENE_CONSTREFER(tstring, FlagString, str);
	DECLARE_FIELD_BOOL_PUB(bool, Flag, b);// for special use

protected:
	vector<bool>	m_vbSpFlags;//for special use
public:
	inline	void	AddSpFlag(bool flag){this->m_vbSpFlags.push_back(flag);}
	inline	void	SetSpFlag(bool flag, int nFlagIndex){if(nFlagIndex<0 || nFlagIndex>=this->m_vbSpFlags.size())return; this->m_vbSpFlags[nFlagIndex]=flag;} /* [FIX PD-B-13] */
	inline	bool	GetSpFlag(int nFlagIndex){if(nFlagIndex<0 || nFlagIndex>=this->m_vbSpFlags.size())return false; return this->m_vbSpFlags[nFlagIndex];} /* [FIX PD-B-13] */

public:
	inline	const vector<DataT, AlignedAllocator<DataT> >		&GetDataConst() const {return *this->m_pvData;}
	inline	vector<DataT, AlignedAllocator<DataT> >			&GetData() {return *this->m_pvData;}
	inline	vector<DataT, AlignedAllocator<DataT> >			*GetPData() {return this->m_pvData;}
	inline	vector<DataT, AlignedAllocator<DataT> >			&GetDataSaved() {return *this->m_pvDataSaved;}
	inline	vector<DataT, AlignedAllocator<DataT> >			*GetPDataSaved() {return this->m_pvDataSaved;}
	inline	int						GetDataCount() {return (int)this->m_pvData->size();}

	inline	void		SwapDataPointor(){swap(this->m_pvData, this->m_pvDataSaved);}

	inline	void		ReplacePoint(DataT data, int nPointIndex){
		if(nPointIndex<0 || nPointIndex>=GetDataCount())return;
		CGlobal::MyLock();
		(*this->m_pvData)[nPointIndex]=data;
		CGlobal::MyUnlock();
	}

	void				DeleteData();

	inline const tstring		&GetTitle(){if(this->m_strTitle==_TEXT("") )return CGlobal::GetStrUntitle();	else return this->m_strTitle;	};
	inline void			SetTitle(const tstring &title){this->m_strTitle=title;}

	inline	map<int, COLORREF> &GetMapSinglePointColor(){return this->m_mapSinglePointColor;}
	bool				FindSinglePointColor(int nPointIndex);
	COLORREF			GetSinglePointColor(int nPointIndex);
	void				SetSinglePointColor(int nPointIndex, COLORREF cr);

public:
	inline	GLfloat*	GetGlDataColor() {return this->m_fvDataColor;}
	inline	void		SetGlDataColor(GLfloat* cr)
	{
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
		memcpy_s(this->m_fvDataColor, 4*sizeof(GLfloat), cr, 4*sizeof(GLfloat));
#else
		memcpy(this->m_fvDataColor, cr, 4*sizeof(GLfloat));
#endif
	}
	inline	void		SetGlDataColor(COLORREF cr){GLfloat clr[4] = {GetRValue(cr)/255.0f, GetGValue(cr)/255.0f, GetBValue(cr)/255.0f, 0.0f}; SetGlDataColor(clr);}
	inline	GLfloat*	GetGlPlotColor() {return this->m_fvPlotColor;}
	inline	void		SetGlPlotColor(GLfloat* cr)
	{
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
		memcpy_s(this->m_fvPlotColor, 4*sizeof(GLfloat), cr, 4*sizeof(GLfloat));
#else
		memcpy(this->m_fvPlotColor, cr, 4*sizeof(GLfloat));
#endif
	}
	inline	void		SetGlPlotColor(COLORREF cr){GLfloat clr[4] = {GetRValue(cr)/255.0f, GetGValue(cr)/255.0f, GetBValue(cr)/255.0f, 0.0f}; SetGlPlotColor(clr);}
	
	inline	int			GetIdxPtSelected() {if(this->m_nIdxPtSelected>=0 && this->m_nIdxPtSelected<GetDataCount())return this->m_nIdxPtSelected; else return -1;}
	inline	void		SetIdxPtSelected(int idx) { if(idx>=0 && idx<GetDataCount())this->m_nIdxPtSelected = idx; else this->m_nIdxPtSelected = -1;}
	inline	int			GetIdxPtLighted() {return this->m_nIdxPtLighted;}
	inline	void		SetIdxPtLighted(int idx) { if(idx>=0 && idx<GetDataCount())this->m_nIdxPtLighted = idx; else this->m_nIdxPtLighted = -1;}

	inline	CBaseProp	*GetExtProp(){return this->m_pExtProp;}
	inline	void		SetExtProp(CBaseProp *pEP){this->m_pExtProp = pEP;}

public:
	inline	int			GetRealPlotType(){int nType=this->m_nPlotType; if(nType == kXYPlotBezier && GetDataCount() < 4)nType = kXYPlotConnect; return nType;}

public:

	bool				SetData( vector<DataT, AlignedAllocator<DataT> > &vData );
	bool				SetData( vector<DataT, AlignedAllocator<DataT> > *pvData );

	void				SortData(vector<DataT, AlignedAllocator<DataT> > &vData, int nSortType);
	void				SortData();

	void				ConfineCount(vector<DataT, AlignedAllocator<DataT> > &vData, int nMaxPoints, bool bMaxPointsReset);
	void				ConfineCount();

	void				SwapXY();
};

//void	CPlotData<DataPoint2D>::SortData(vector<DataPoint2D> &vdata, int nSortType);
//void	CPlotData<DataPoint3D>::SortData(vector<DataPoint3D> &vdata, int nSortType);

template<typename DataT>
CPlotData<DataT>::CPlotData() : m_pvData(new std::vector<DataT, AlignedAllocator<DataT> >), m_pvDataSaved(new std::vector<DataT, AlignedAllocator<DataT> >), m_pExtProp(0), m_fcnExtPropCopier(0)
{
	SetDefaults();
}

template<typename DataT>
CPlotData<DataT>::~CPlotData()
{
	DeleteData();

	DeleteUsedHandles();
}

template<typename DataT>
void CPlotData<DataT>::SetDefaults()
{
	this->m_strTitle = CGlobal::GetStrUntitle();
	this->m_nDataID = 0;
	this->m_strAppendix = _TEXT("");
	this->m_strSpaceSeparator = _TEXT("\t\t");
	
	this->m_nDataLevel = -1;
	
	this->m_nSortType = kSortXInc;


#ifdef DEFAULT_WHITE_BACKGROUND
	this->m_crDataColor = RGB(0,0,0);
	this->m_crPlotColor = RGB(0,0,0);
#else
	this->m_crDataColor = RGB(255,255,255);
	this->m_crPlotColor = RGB(255,255,255);
#endif
	this->m_fvDataColor[0] = this->m_fvDataColor[1] = this->m_fvDataColor[2] = this->m_fvDataColor[3] = 0; 
	this->m_fvPlotColor[0] = this->m_fvPlotColor[1] = this->m_fvPlotColor[2] = this->m_fvPlotColor[3] = 0;
	this->m_bAutoColor = true;
  
	this->m_bDataRangeSet = false;

	this->m_nPlotType = kXYPlotConnect;

	this->m_bDataLineShow = true;
	this->m_nDataLineSize = 1;
	this->m_nPlotLineSize = 1;
	this->m_nDataLineStyle = PS_SOLID;
	this->m_nPlotLineStyle = PS_SOLID;
	this->m_bAutoLineStyle = false;
	this->m_nLineCapStart = 2;//LineCapRound;
	this->m_nLineCapEnd = 2;//LineCapRound;
	this->m_nLineJoint = 2;//LineJoinRound;
	this->m_nBarMode	= kBarFromBottom;
	this->m_bBSpline = false;

	this->m_bVisible = true;
	this->m_bSelected = false;
	this->m_bLighted = false;
	this->m_nIdxPtSelected = -1;
	this->m_nIdxPtLighted = -1;

	this->m_bReact = true;

	this->m_bAutoSmooth = true;

	this->m_bForceGdiPlus = true;

	this->m_nMaxPoints = -1;
	this->m_bMaxPointsReset = false;
	this->m_bAutoRemoveFirstPointSafeButSlow = false;

	this->m_bChanged = true;

	this->m_bSorted = false;
	this->m_bSortedIndeed = false;
	this->m_nWhichDimSorted = 0;

	//memset(fOldXRange, 0, 2*sizeof(double));
	//memset(fOldYRange, 0, 2*sizeof(double));

	this->m_nSLMode = 0;
	this->m_strFlagString = _T("");
	this->m_bFlag = false;

	for(int i=0; i<sizeof(DataT)/sizeof(double); ++i)
	{
		this->m_pbAltFlags[i] = false;
	}

	this->m_sizePlotOffset.cx = this->m_sizePlotOffset.cy = 0;
}

template<typename DataT>
void CPlotData<DataT>::DeleteUsedHandles()
{
	if(this->m_pExtProp)
	{
		delete this->m_pExtProp;
		this->m_pExtProp = 0;
	}
	if(this->m_pvData)
	{
		delete this->m_pvData;
		this->m_pvData = 0;
	}
	if(this->m_pvDataSaved)
	{
		delete this->m_pvDataSaved;
		this->m_pvDataSaved = 0;
	}
	
	while(this->m_vpLineSegs.size()>0)
	{
		delete this->m_vpLineSegs.back();
		this->m_vpLineSegs.pop_back();
	}
}

template<typename DataT>
void CPlotData<DataT>::CopySettings(const CPlotData<DataT> *src)
{
	CPlotDataPointComments<CPlotData<DataT> >::CopySettings(src);
	CPlotDataMvsMixMode<DataT>::CopySettings(src);
	CPlotDataUnits<DataT>::CopySettings(src);
//	CPlotDataReadWrite<CPlotData<DataT>, DataT>::CopySettings(src);
	CPlotDataSegHide::CopySettings(src);
	CPlotDataRange<DataT>::CopySettings(src);
	CPlotDataClipData<DataT>::CopySettings(src);
	CPlotDataDrag::CopySettings(src);
	CPlotDataDraw<DataT>::CopySettings(src);
	CPlotDataBase<CPlotData<DataT>, DataT>::CopySettings(src);

	CopyMySettings(src);
}

template<typename DataT>
void CPlotData<DataT>::CopyMySettings(const CPlotData<DataT> *src)
{
	DECLARE_MEMBER_SET(Title, str);
	DECLARE_MEMBER_SET(Appendix, str);
	
	DECLARE_MEMBER_SET(DataLevel, n);
	
	DECLARE_MEMBER_SET(SortType, n);
	
	DECLARE_MEMBER_SET(SpaceSeparator, str);
	
	DECLARE_MEMBER_SET(MaxPoints, n);
	DECLARE_MEMBER_SET(MaxPointsReset, b);
	DECLARE_MEMBER_SET(AutoRemoveFirstPointSafeButSlow, b); /* [FIX PD-D-03] */
	
	DECLARE_MEMBER_SET(DataID, n);
	DECLARE_MEMBER_SET(PlotType, n);
	
	// for color
	DECLARE_MEMBER_SET(DataColor, cr);// An RGB value for initial color
	DECLARE_MEMBER_SET(PlotColor, cr);// An RGB value for really plotting
	DECLARE_MEMBER_SET(AutoColor, b);// Let the program choose color

	DECLARE_MEMBER_SET(SinglePointColor, map);

#if	defined(_MSC_VER) && (_MSC_VER>=1300)
	memcpy_s(this->m_fvDataColor, 4*sizeof(GLfloat), src->m_fvDataColor, 4*sizeof(GLfloat)); // 3D
	memcpy_s(this->m_fvPlotColor, 4*sizeof(GLfloat), src->m_fvPlotColor, 4*sizeof(GLfloat)); // 3D
#else
	memcpy(this->m_fvDataColor, src->m_fvDataColor, 4*sizeof(GLfloat)); // 3D
	memcpy(this->m_fvPlotColor, src->m_fvPlotColor, 4*sizeof(GLfloat)); // 3D
#endif
	
	// for the line property
	DECLARE_MEMBER_SET(DataLineShow, b);
	DECLARE_MEMBER_SET(DataLineSize, n);
	DECLARE_MEMBER_SET(PlotLineSize, n);
	DECLARE_MEMBER_SET(DataLineStyle, n);
	DECLARE_MEMBER_SET(PlotLineStyle, n);
	DECLARE_MEMBER_SET(AutoLineStyle, b);
	DECLARE_MEMBER_SET(LineCapStart, n);
	DECLARE_MEMBER_SET(LineCapEnd, n);
	DECLARE_MEMBER_SET(LineJoint, n);
	DECLARE_MEMBER_SET(BarMode, n);
	DECLARE_MEMBER_SET(BSpline, b);
	
	DECLARE_MEMBER_SET(Visible, b);
	DECLARE_MEMBER_SET(Selected, b);
	DECLARE_MEMBER_SET(Lighted, b);
	DECLARE_MEMBER_SET(IdxPtSelected, n);
	DECLARE_MEMBER_SET(IdxPtLighted, n);
	DECLARE_MEMBER_SET(React, b);
	DECLARE_MEMBER_SET(AutoSmooth, b);
	DECLARE_MEMBER_SET(ForceGdiPlus, b);
	
	DECLARE_MEMBER_SET(Sorted, b);
	DECLARE_MEMBER_SET(SortedIndeed, b);
	DECLARE_MEMBER_SET(WhichDimSorted, n);
	
	DECLARE_MEMBER_SET(Changed, b);
	
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
	memcpy_s(this->m_pbAltFlags, sizeof(DataT)/sizeof(double)*sizeof(bool), src->m_pbAltFlags, sizeof(DataT)/sizeof(double)*sizeof(bool));
#else
	memcpy(this->m_pbAltFlags, src->m_pbAltFlags, sizeof(DataT)/sizeof(double)*sizeof(bool));
#endif
	DECLARE_MEMBER_SET(SLMode, n);// for interaction
	DECLARE_MEMBER_SET(FlagString, str);
	DECLARE_MEMBER_SET(Flag, b);// for special use*/

	DECLARE_MEMBER_SET(ExtPropCopier, fcn);
	if(this->m_fcnExtPropCopier && src->m_pExtProp) /* [FIX PD-A-11] */
	{
		this->m_fcnExtPropCopier(&this->m_pExtProp, src->m_pExtProp);
	}
	else if(!src->m_pExtProp) /* [FIX PD-A-11] drop stale target prop */
	{
		if(this->m_pExtProp){delete this->m_pExtProp; this->m_pExtProp = 0;}
	}
	DECLARE_MEMBER_SET(PlotOffset, size);
}

template<typename DataT>
void CPlotData<DataT>::CopyAll(const CPlotData<DataT> *src)
{
	CPlotDataPointComments<CPlotData<DataT> >::CopyAll(src);
	CPlotDataMvsMixMode<DataT>::CopyAll(src);
	CPlotDataUnits<DataT>::CopyAll(src);
//	CPlotDataReadWrite<CPlotData<DataT>, DataT>::CopyAll(src);
	CPlotDataSegHide::CopyAll(src);
	CPlotDataRange<DataT>::CopyAll(src);
	CPlotDataClipData<DataT>::CopyAll(src);
	CPlotDataDrag::CopyAll(src);
	CPlotDataDraw<DataT>::CopyAll(src);
	CPlotDataBase<CPlotData<DataT>, DataT>::CopyAll(src);

	CopyMySettings(src);

	this->m_pvData->clear();
	this->m_pvData->resize(src->m_pvData->size());
	if(src->m_pvData->size()>0) /* [FIX PD-A-06] guard empty-vector &(*v)[0] */
	{
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
	memcpy_s(&(*this->m_pvData)[0], src->m_pvData->size()*sizeof(DataT), &(*src->m_pvData)[0], src->m_pvData->size()*sizeof(DataT));
#else
	memcpy(&(*this->m_pvData)[0], &(*src->m_pvData)[0], src->m_pvData->size()*sizeof(DataT));
#endif
	}

	this->m_pvDataSaved->clear();
	this->m_pvDataSaved->resize(src->m_pvDataSaved->size());
	if(src->m_pvDataSaved->size()>0)
	{
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
		memcpy_s(&(*this->m_pvDataSaved)[0], src->m_pvDataSaved->size()*sizeof(DataT), &(*src->m_pvDataSaved)[0], src->m_pvDataSaved->size()*sizeof(DataT));
#else
		memcpy(&(*this->m_pvDataSaved)[0], &(*src->m_pvDataSaved)[0], src->m_pvDataSaved->size()*sizeof(DataT));
#endif
	}
}

template<typename DataT>
void CPlotData<DataT>::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForPlotData);

	CPlotDataPointComments<CPlotData<DataT> >::Serialize(ar);
	CPlotDataMvsMixMode<DataT>::Serialize(ar);
	CPlotDataUnits<DataT>::Serialize(ar);
	CPlotDataSegHide::Serialize(ar);
	CPlotDataRange<DataT>::Serialize(ar);
	CPlotDataClipData<DataT>::Serialize(ar);
	CPlotDataDrag::Serialize(ar);
	CPlotDataDraw<DataT>::Serialize(ar);
	CPlotDataBase<CPlotData<DataT>, DataT>::Serialize(ar);

	DECLARE_SERIAL_MEMBER(Title, str);
	DECLARE_SERIAL_MEMBER(Appendix, str);
	
	DECLARE_SERIAL_MEMBER(DataLevel, n);
	
	DECLARE_SERIAL_MEMBER(SortType, n);
	
	DECLARE_SERIAL_MEMBER(SpaceSeparator, str);
	
	DECLARE_SERIAL_MEMBER(MaxPoints, n);
	DECLARE_SERIAL_MEMBER(MaxPointsReset, b);
	
	DECLARE_SERIAL_MEMBER(DataID, n);
	DECLARE_SERIAL_MEMBER(PlotType, n);
	
	// for color
	DECLARE_SERIAL_MEMBER(DataColor, cr);// An RGB value for initial color
	DECLARE_SERIAL_MEMBER(PlotColor, cr);// An RGB value for really plotting
	DECLARE_SERIAL_MEMBER(AutoColor, b);// Let the program choose color
	
	DECLARE_SERIAL_MEMBER(SinglePointColor, map);
	
	for(int i=0; i<4; ++i)
	{
		DECLARE_SERIAL_MEMBER(DataColor[i], fv);
		DECLARE_SERIAL_MEMBER(PlotColor[i], fv);
	}
	
	// for the line property
	DECLARE_SERIAL_MEMBER(DataLineShow, b);
	DECLARE_SERIAL_MEMBER(DataLineSize, n);
	DECLARE_SERIAL_MEMBER(PlotLineSize, n);
	DECLARE_SERIAL_MEMBER(DataLineStyle, n);
	DECLARE_SERIAL_MEMBER(PlotLineStyle, n);
	DECLARE_SERIAL_MEMBER(AutoLineStyle, b);
	DECLARE_SERIAL_MEMBER(LineCapStart, n);
	DECLARE_SERIAL_MEMBER(LineCapEnd, n);
	DECLARE_SERIAL_MEMBER(LineJoint, n);
	DECLARE_SERIAL_MEMBER(BarMode, n);
	DECLARE_SERIAL_MEMBER(BSpline, b);
	
	DECLARE_SERIAL_MEMBER(Visible, b);
	DECLARE_SERIAL_MEMBER(Selected, b);
	DECLARE_SERIAL_MEMBER(Lighted, b);
	DECLARE_SERIAL_MEMBER(IdxPtSelected, n);
	DECLARE_SERIAL_MEMBER(IdxPtLighted, n);
	DECLARE_SERIAL_MEMBER(React, b);
	DECLARE_SERIAL_MEMBER(AutoSmooth, b);
	DECLARE_SERIAL_MEMBER(ForceGdiPlus, b);
	
	DECLARE_SERIAL_MEMBER(Sorted, b);
	DECLARE_SERIAL_MEMBER(SortedIndeed, b);
	DECLARE_SERIAL_MEMBER(WhichDimSorted, n);
	
	DECLARE_SERIAL_MEMBER(Changed, b);

	DECLARE_SERIAL_MEMBER(PlotOffset, size);
	
	//memcpy(m_pbAltFlags, src->m_pbAltFlags, sizeof(DataT)/sizeof(double)*sizeof(bool));
	for(int i=0; i<sizeof(DataT)/sizeof(double); ++i)
	{
		DECLARE_SERIAL_MEMBER(AltFlags[i], pb);
	}
	DECLARE_SERIAL_MEMBER(SLMode, n);// for interaction
	DECLARE_SERIAL_MEMBER(FlagString, str);
	DECLARE_SERIAL_MEMBER(Flag, b);// for special use*/

	bool m_bExt = (this->m_pExtProp!=NULL);
	DECLARE_SERIAL_MEMBER(Ext, b);

	if(m_bExt)
	{
		tstring m_propName;
		if(ar.IsStoreing())m_propName = this->m_pExtProp->GetPropName();
		DECLARE_SERIAL_MEMBER(Name, prop);
		if(!ar.IsStoreing())
		{
			if(this->m_pExtProp)delete this->m_pExtProp;
			this->m_pExtProp = CBaseProp::CreateProp(m_propName);
			this->m_fcnExtPropCopier = CBaseProp::GetFcnCopier(m_propName);
		}
		if(this->m_pExtProp)this->m_pExtProp->Serialize(ar); /* [FIX PD-A-04] guard NULL */
	}

	// data

	int m_ptCnt = (int)this->m_pvData->size();
	DECLARE_SERIAL_MEMBER(Cnt, pt);
	if(m_ptCnt<=0)return;

	if(!ar.IsStoreing())
	{
		this->m_pvData->resize(m_ptCnt);
	}
	for(size_t i=0; i<this->m_pvData->size(); ++i)
	{
		for(size_t j=0; j<sizeof(DataT)/sizeof(double); ++j)
		{
			if(ar.IsStoreing())
			{
				ar<<(*this->m_pvData)[i].val[j];
			}
			else
			{
				ar>>(*this->m_pvData)[i].val[j];
			}
		}
	}
	
}

// Delete the data set
template<typename DataT>
void CPlotData<DataT>::DeleteData(void)
{
	if(!this->m_bVirtual)
	{
		if(this->m_pvData)this->m_pvData->clear();
		if(this->m_pvDataSaved)this->m_pvDataSaved->clear();
	}
	else
	{
		this->m_bChanged = true;
		//EmptyDB();
	}
}

template<typename DataT>
bool CPlotData<DataT>::SetData(vector<DataT, AlignedAllocator<DataT> > &vData)
{
	if(!this->m_bVirtual)
	{
		this->m_pvData->clear();
		//*m_pvData = vData;
		vData.swap(*this->m_pvData);
		if((int)(*this->m_pvData).size()>this->m_nMaxPoints && this->m_nMaxPoints>0)(*this->m_pvData).resize(this->m_nMaxPoints);
		return true;
	}
	else
	{
		this->m_bChanged = true;
		return this->PushToDBInit(vData);
	}
}

template<typename DataT>
bool CPlotData<DataT>::SetData(vector<DataT, AlignedAllocator<DataT> > *pvData)
{
	if(!this->m_bVirtual)
	{
		if(pvData == this->m_pvData)return true; /* [FIX PD-A-10] self-assignment */
		this->m_pvData->clear();
		delete this->m_pvData;
		this->m_pvData = pvData;
		if((int)(*this->m_pvData).size()>this->m_nMaxPoints && this->m_nMaxPoints>0)(*this->m_pvData).resize(this->m_nMaxPoints);
		return true;
	}
	else
	{
		this->m_bChanged = true;
		bool bRet = this->PushToDBInit(*pvData);
		delete pvData;
		return bRet;
	}
}

template<typename DataT>
void CPlotData<DataT>::SortData(vector<DataT, AlignedAllocator<DataT> > &vData, int nSortType)
{
	// sort failed now
	if (vData.size() <= 0)
		return;
	switch(nSortType)
	{
	case kSortXInc:
		nWhichDimCmp = 0;
		sort(vData.begin(), vData.end(), vLess<DataT>);
		break;
	case kSortXDec:
		nWhichDimCmp = 0;
		sort(vData.begin(), vData.end(), vGreat<DataT>);
		break;
	case kSortYInc:
		nWhichDimCmp = 1;
		sort(vData.begin(), vData.end(), vLess<DataT>);
		break;
	case kSortYDec:
		nWhichDimCmp = 1;
		sort(vData.begin(), vData.end(), vGreat<DataT>);
		break;
	case kSortZInc:
		nWhichDimCmp = 2;
		sort(vData.begin(), vData.end(), vLess<DataT>);
		break;
	case kSortZDec:
		nWhichDimCmp = 2;
		sort(vData.begin(), vData.end(), vGreat<DataT>);
		break;
	}
}

template<typename DataT>
void CPlotData<DataT>::SortData()
{
	if(this->m_bVirtual)
	{
		SwapDbData();
	}
	SortData(*this->m_pvData, this->m_nSortType);
	if(this->m_bVirtual)
	{
		SwapDbData();
	}
}

template<typename DataT>
bool CPlotData<DataT>::FindSinglePointColor(int nPointIndex)
{
	if(nPointIndex<0)return false;
	map<int, COLORREF>::iterator iter;
	iter = this->m_mapSinglePointColor.find(nPointIndex);
	if(iter != this->m_mapSinglePointColor.end() )
	{
		return true;
	}
	else
	{
		return false;
	}
}

template<typename DataT>
COLORREF CPlotData<DataT>::GetSinglePointColor(int nPointIndex)
{
	if(nPointIndex<0)return RGB(0, 0, 0);
	map<int, COLORREF>::iterator iter;
	iter = this->m_mapSinglePointColor.find(nPointIndex);
	if(iter != this->m_mapSinglePointColor.end() )
	{
		return iter->second;
	}
	else
	{
		return RGB(0, 0, 0);
	}
}

template<typename DataT>
void CPlotData<DataT>::SetSinglePointColor(int nPointIndex, COLORREF cr)
{
	if(nPointIndex<0)return;
	map<int, COLORREF>::iterator iter;
	iter = this->m_mapSinglePointColor.find(nPointIndex);
	if(iter != this->m_mapSinglePointColor.end() )
	{
		iter->second = cr;
	}
	else
	{
		this->m_mapSinglePointColor.insert(pair<int, COLORREF>(nPointIndex, cr));
	}
}

template<typename DataT>
void CPlotData<DataT>::ConfineCount(vector<DataT, AlignedAllocator<DataT> > &vData, int nMaxPoints, bool bMaxPointsReset)
{
	if(nMaxPoints<=0)return;

	bool bOccur = ((int)vData.size()>nMaxPoints)?true:false;
	if(!bOccur)return;

	if(bMaxPointsReset)
	{
		if((int)vData.size()>=nMaxPoints)
		{
			vData.clear();
		}
	}
	else
	{
		while((int)vData.size()>nMaxPoints)
		{
			if(!this->m_bAutoRemoveFirstPointSafeButSlow)
			{
				vData.erase(vData.begin());
			}
else//这样可以避免vector重新分配内存，但会降低速度
			{
				copy(vData.begin()+1, vData.end(), vData.begin());
				vData.pop_back();
			}
		}
		if(bOccur)
		{
			for(int i=0; i<sizeof(DataT)/sizeof(double); ++i)
			{
				ComputeDataRange(*this->m_pvData, i, this->m_ppfDataRange[i]);
			}
		}
	}
}

template<typename DataT>
void CPlotData<DataT>::ConfineCount()
{
	if(!this->m_bVirtual)
	{
		if(!this->m_pvData)return;
		ConfineCount(*this->m_pvData, this->m_nMaxPoints, this->m_bMaxPointsReset);
	}
	else
	{
		this->ConfineCountDB(this->m_nMaxPoints, this->m_bMaxPointsReset);
	}
}

template<typename DataT>
void CPlotData<DataT>::SwapXY()
{
	for(int i=0; i<GetDataCount(); ++i)
	{
		swap(GetData()[i].val[0], GetData()[i].val[1]);
	}
}

Declare_Namespace_End