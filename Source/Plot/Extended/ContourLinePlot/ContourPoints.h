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

#include "../../Basic/CChartNameSpace.h"
#include "../../Basic/MyArchive.h"
#include "../../Basic/MyDeclares.h"

Declare_Namespace_CChart

class CContourPoints
{
public:
	CContourPoints();
	virtual ~CContourPoints();

	DECLARE_SETTING_FUNCS(CContourPoints);
	DECLARE_MYSERIAL(CContourPoints);

protected:
	static vector<CtrlPointsStruct> m_vCtrlPointsStruct;
	static	thread_local CContourPoints *m_pThisContourPoints;
	vector<CtrlPoint> m_vTempCtrlPoints;

	void	SetDefaults();
public:
	// for grid 
	DECLARE_FIELD_BOOL_V(bool, Grided, b);
	DECLARE_FIELD_GENE(int, Order, n);
public:
	vector<double> m_vXGrids, m_vYGrids;
	vector<double> m_vHeights;

	void	SetXGrids(double *pX, int nLen);
	void	SetYGrids(double *pY, int nLen);
	void	InitGridsHeight();
	bool	CheckGrids();
	void	SetAHeight(double height, int ix, int iy);
	void	SetACol(double *pV, int nLen, int iCol);
	void	SetARow(double *pV, int nLen, int iRow);
	void	SetHeights(double *pV, int nLen);
	bool	SetGrids(const vector<double> &vXGrids, const vector<double> &vYGrids, const vector<double> &vHeights);
	bool	SetGrids(double *pXGrids, int nxLen, double *pYGrids, int nyLen, double *pHeights, int nhLen);
	bool	SetGrids(double x1, double xstep, int xsteps, double y1, double ystep, int ysteps, double *pHeights, int nhLen);
	void	InitGrids(int nX, int nY);
	void	SetAXGrid(double val, int nIndex);
	void	SetAYGrid(double val, int nIndex);

	int		GetXGridsSize();
	int		GetYGridsSize();
	double	GetAHeight(int ix, int iy);

	bool	CheckGridedData(const vector<CtrlPoint> &vBuff, vector<double> &vXGrids, vector<double> &vYGrids, bool &bXFirst);
	bool	ReadGridedBuffer(const vector<CtrlPoint> &vBuff);
	bool	ReadGridedBuffer(double *pBuff, int nPoints);
	bool	ReadGridedBuffer(float *pBuff, int nPoints);

public:
	virtual void	Reset();

	void	AddCtrlPoint(double x, double y, double z);
	void	ClearCtrlPoints();
	void	SetCtrlPoints(const vector<CtrlPoint> &vPoints);
		static	vector<CtrlPoint> *GetCtrlPoints(CContourPoints *pThis);
	static	long long	GetDataVersion(CContourPoints *pThis); //[FIX H12] registry data version
	static	void	UpdateVersion(CContourPoints *pThis); //[FIX H12]
	void	TouchCtrlPoints(); //[FIX H12] call after editing the GetCtrlPoints() vector directly
	void	SetThis();
	vector<CtrlPoint> *GetTempCtrlPoints();

	void	GetTempCtrlPointsRange(double *range, int nWhichDim);

	bool	ReadPoints(const TCHAR* fname);
	bool	ReadBuffer(const vector<CtrlPoint> &vBuff);
	bool	ReadBuffer(double *pBuff, int nPoints);
	bool	ReadBuffer(float *pBuff, int nPoints);

	int		GetCtrlPointsCount();
	bool	GetCtrlPoint(int nIndex, double &x, double &y, double &v);
};

Declare_Namespace_End