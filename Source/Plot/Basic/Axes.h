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

#include "AxisImpl.h"

Declare_Namespace_CChart

const int kMaxAxes = 8;

class CAxes
{
public:
	CAxes();
	virtual ~CAxes();
protected:
	void	SetDefaults();

protected:
	std::vector<CAxisImpl *>	m_vpAxis;
	bool						m_bReactAxes;

	DECLARE_SETTING_FUNCS(CAxes);
	DECLARE_MYSERIAL(CAxes);

	DECLARE_FIELD_BOOL_V(bool, ForceUpdateAxes, b);
	DECLARE_FIELD_BOOL_V(bool, ForceUpdateXAxesOnce, b);
	DECLARE_FIELD_BOOL_V(bool, ForceUpdateYAxesOnce, b);

public:
	inline	bool		IsReactAxes() {return this->m_bReactAxes;}
	inline	void		SetReactAxes(bool react) { this->m_bReactAxes = react; }
	inline	int			GetAxesCount( )const{ return (int)this->m_vpAxis.size(); }
	inline	CAxisImpl	*GetAxis( int which ) { if( which >= 0 && which < (int)this->m_vpAxis.size() ) return this->m_vpAxis[which]; else return NULL; }
	inline	CAxisImpl	*GetAxisConst( int which ) const { if( which >= 0 && which < (int)this->m_vpAxis.size() ) return this->m_vpAxis[which]; else return NULL; }

	virtual	CAxisImpl	*AddAxis( int location );
	virtual	CAxisImpl	*NewAxis()=0;
	CAxisImpl			*GetAxisByLocation( int location );
	CAxisImpl			*GetAxisByTitle( tstring title );
	CAxisImpl			*GetAxisByRegion( int region );
	int					GetAxisIndex( int location );
	bool				IsAxesVisible();
	int					GetVisibleAxisCount();
	//	void				RejectAxisByLocation(int location);
	void				DeleteAxis( int which );
	//	void				RejectAllAxes();
	void				DeleteAxes();
	void				DeletaAxesExcept(vector<int> locations);
	void				DeleteAxisByLocation(int location);
	//void				DeleteAddtionalAxes();
	int					GetXAxesCount();
	int					GetVisibleXAxesCount();
	int					GetYAxesCount();
	int					GetVisibleYAxesCount();
	int					GetIndexOfFirstVisibleAxis();
	int					GetIndexOfLastVisibleAxis();
	int					GetIndexOfNextVisibleAxis(int idxCurr);
	int					GetIndexOfPrevVisibleAxis(int idxCurr);
	bool				IsXTime();
	void				SetXToTime(bool set);
	tstring				GetXTimeFormat();
	bool				IsYTime();
	void				SetYToTime(bool set);
	tstring				GetYTimeFormat();
	vector<CAxisImpl *>		GetXAxes();
	vector<CAxisImpl *>		GetYAxes();
	vector<CAxisImpl *>		GetAxes();
	virtual	void		AddLRAxis();
	virtual	void		AddTBAxis();
	virtual void		AddNormalAxis();
	virtual	void		AddBLAxis();
	virtual	void		AddBRAxis();
	virtual	void		AddTLAxis();
	virtual	void		AddTRAxis();
	void				SetAxesCompact();
	virtual	void		SetLRAxis();
	virtual	void		SetTBAxis();
	virtual void		SetNormalAxis();
	virtual	void		SetBLAxis();
	virtual	void		SetBRAxis();
	virtual	void		SetTLAxis();
	virtual	void		SetTRAxis();
	
	virtual	bool		IsAxisLighted();
	virtual	void		UnlightAllAxis();
	virtual	bool		IsAxisSelected();
	virtual	void		UnselectAllAxis();
	int					GetIndexOfLightedAxis();
	int					GetIndexOfSelectedAxis();
	
	void				SetAxesGap(bool bGap, int nGap=5);
};

Declare_Namespace_End