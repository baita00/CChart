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

#include "ContourPoints.h"
#include "../../Basic/PlotUtility.h"
#include "../../Accessary/Numerical/nn-c/nn.h"

using namespace NsCChart;

vector<CtrlPointsStruct> CContourPoints::m_vCtrlPointsStruct;
thread_local CContourPoints * CContourPoints::m_pThisContourPoints = 0;

CContourPoints::CContourPoints()
{	CtrlPointsStruct cps;
	cps.pThis = this;
	cps.nVersion = 0; //[FIX H12]
	m_vCtrlPointsStruct.push_back(cps);

	m_pThisContourPoints = this;

	SetDefaults();
}

CContourPoints::~CContourPoints()
{
	for(int i=(int)m_vCtrlPointsStruct.size()-1; i>=0; --i)
	{
		if(m_vCtrlPointsStruct[i].pThis == this)
		{
			m_vCtrlPointsStruct.erase(m_vCtrlPointsStruct.begin()+i);
			break;
		}
	}
}

void	CContourPoints::SetDefaults()
{
	m_bGrided = false;
	m_nOrder = 4;
}

void	CContourPoints::CopySettings(const CContourPoints *src)
{
	//vector<CtrlPoint> m_vTempCtrlPoints;
	m_vTempCtrlPoints.clear();
	m_vTempCtrlPoints.resize(src->m_vTempCtrlPoints.size());
	for(size_t i=0; i<m_vTempCtrlPoints.size(); ++i)
	{
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
		memcpy_s(m_vTempCtrlPoints[i].c, 3*sizeof(double), src->m_vTempCtrlPoints[i].c, 3*sizeof(double));
#else
		memcpy(m_vTempCtrlPoints[i].c, src->m_vTempCtrlPoints[i].c, 3*sizeof(double));
#endif
	}
	DECLARE_MEMBER_SET(Grided, b);
	DECLARE_MEMBER_SET(Order, n);
	DECLARE_MEMBER_SET(XGrids, v);
	DECLARE_MEMBER_SET(YGrids, v);
	DECLARE_MEMBER_SET(Heights, v);
}

void	CContourPoints::CopyAll(const CContourPoints *src)
{
	CopySettings(src);
}

void	CContourPoints::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForContourPoints);

	DECLARE_SERIAL_MEMBER(TempCtrlPoints, v);

	DECLARE_SERIAL_MEMBER(Grided, b);
	DECLARE_SERIAL_MEMBER(Order, n);

	int m_ptCnt;
	m_ptCnt = (int)m_vXGrids.size();
	DECLARE_SERIAL_MEMBER(Cnt, pt);
	if(m_ptCnt<=0)return;
	if(!ar.IsStoreing())
	{
		m_vXGrids.resize(m_ptCnt);
	}
	for(size_t i=0; i<m_vXGrids.size(); ++i)
	{
		if(ar.IsStoreing())
		{
			ar<<m_vXGrids[i];
		}
		else
		{
			ar>>m_vXGrids[i];
		}
	}

	m_ptCnt = (int)m_vYGrids.size();
	DECLARE_SERIAL_MEMBER(Cnt, pt);
	if(m_ptCnt<=0)return;
	if(!ar.IsStoreing())
	{
		m_vYGrids.resize(m_ptCnt);
	}
	for(size_t i=0; i<m_vYGrids.size(); ++i)
	{
		if(ar.IsStoreing())
		{
			ar<<m_vYGrids[i];
		}
		else
		{
			ar>>m_vYGrids[i];
		}
	}

	m_ptCnt = (int)m_vHeights.size();
	DECLARE_SERIAL_MEMBER(Cnt, pt);
	if(m_ptCnt<=0)return;
	if(!ar.IsStoreing())
	{
		m_vHeights.resize(m_ptCnt);
	}
	for(size_t i=0; i<m_vHeights.size(); ++i)
	{
		if(ar.IsStoreing())
		{
			ar<<m_vHeights[i];
		}
		else
		{
			ar>>m_vHeights[i];
		}
	}
}

void	CContourPoints::SetXGrids(double *pX, int nLen)
{
	if(nLen<=1)return;

	m_vXGrids.resize(nLen);
	copy(pX, pX+nLen, m_vXGrids.begin());
}

void	CContourPoints::SetYGrids(double *pY, int nLen)
{
	if(nLen<=1)return;
	
	m_vYGrids.resize(nLen);
	copy(pY, pY+nLen, m_vYGrids.begin());
}

void	CContourPoints::InitGridsHeight()
{
	if(m_vXGrids.size()==0 || m_vYGrids.size()==0)
	{
		m_vHeights.clear();
		return;
	}
	m_vHeights.resize(m_vXGrids.size()*m_vYGrids.size());
}

bool	CContourPoints::CheckGrids()
{
	if(m_vXGrids.size()==0 || m_vYGrids.size()==0)return false;
	if(m_vHeights.size() != m_vXGrids.size()*m_vYGrids.size())return false;

	sort(m_vXGrids.begin(), m_vXGrids.end());
	sort(m_vYGrids.begin(), m_vYGrids.end());
	for(size_t i=0; i<m_vXGrids.size()-1; ++i)
	{
		if(FloatEqual(m_vXGrids[i], m_vXGrids[i+1]))return false;
	}
	for(size_t i=0; i<m_vYGrids.size()-1; ++i)
	{
		if(FloatEqual(m_vYGrids[i], m_vYGrids[i+1]))return false;
	}

	return true;
}

void	CContourPoints::SetAHeight(double height, int ix, int iy)
{
	if(!CheckGrids())return;

	if(ix<0 || ix>=(int)m_vXGrids.size())return;
	if(iy<0 || iy>=(int)m_vYGrids.size())return;

	m_vHeights[iy*m_vXGrids.size() + ix] = height;
}

void	CContourPoints::SetACol(double *pV, int nLen, int iCol)
{
	if(!CheckGrids())return;

	if(!pV || nLen != (int)m_vYGrids.size())return;
	if(iCol<0 || iCol>=(int)m_vXGrids.size())return;

	for(size_t i=0; i<m_vYGrids.size(); ++i)
	{
		m_vHeights[i*m_vXGrids.size()+iCol]=pV[i];
	}
}

void	CContourPoints::SetARow(double *pV, int nLen, int iRow)
{
	if(!CheckGrids())return;
	
	if(!pV || nLen != (int)m_vXGrids.size())return;
	if(iRow<0 || iRow>=(int)m_vYGrids.size())return;

	//vector<double>  v(pV, pV+nLen);
	//copy(v.begin(), v.begin()+nLen, &m_vHeights[iRow*m_vXGrids.size()]);
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
	memcpy_s(&m_vHeights[iRow*m_vXGrids.size()], nLen*sizeof(double), pV, nLen*sizeof(double));
#else
	memcpy(&m_vHeights[iRow*m_vXGrids.size()], pV, nLen*sizeof(double));
#endif
}

void	CContourPoints::SetHeights(double *pV, int nLen)
{
	if(m_vXGrids.size()==0 || m_vYGrids.size()==0)return;
	if(!pV || nLen != m_vXGrids.size()*m_vYGrids.size())return;

	m_vHeights.resize(nLen);
	copy(pV, pV+nLen, m_vHeights.begin());
}

bool	CContourPoints::SetGrids(const vector<double> &vXGrids, const vector<double> &vYGrids, const vector<double> &vHeights)
{
	if(vXGrids.size()==0 || vYGrids.size()==0 || vHeights.size()!=vXGrids.size()*vYGrids.size())return false;
	m_vXGrids.resize(vXGrids.size());
	m_vYGrids.resize(vYGrids.size());
	m_vHeights.resize(vHeights.size());

	copy(vXGrids.begin(), vXGrids.end(), m_vXGrids.begin());
	copy(vYGrids.begin(), vYGrids.end(), m_vYGrids.begin());
	copy(vHeights.begin(), vHeights.end(), m_vHeights.begin());
	return true;

}

bool	CContourPoints::SetGrids(double *pXGrids, int nxLen, double *pYGrids, int nyLen, double *pHeights, int nhLen)
{
	if(!pXGrids || !pYGrids || !pHeights)return false;
	if(nxLen<1 || nyLen<1 || nhLen != nxLen*nyLen)return false;

	vector<double> vXGrids(pXGrids, pXGrids+nxLen);
	vector<double> vYGrids(pYGrids, pYGrids+nyLen);
	vector<double> vHeights(pHeights, pHeights+nhLen);

	return SetGrids(vXGrids, vYGrids, vHeights);
}

bool	CContourPoints::SetGrids(double x1, double xstep, int xsteps, double y1, double ystep, int ysteps, double *pHeights, int nhLen)
{
	if(!pHeights)return false;
	if(xsteps<1 || ysteps<1 || nhLen != (xsteps+1)*(ysteps+1))return false;

	double *pXGrids = new double[xsteps+1];
	double *pYGrids = new double[ysteps+1];

	int i;
	for(i=0; i<=xsteps; ++i)
	{
		pXGrids[i] = x1 + i*xstep;
	}
	for(i=0; i<=ysteps; ++i)
	{
		pYGrids[i] = y1 + i*ystep;
	}

	bool ret = SetGrids(pXGrids, xsteps+1, pYGrids, ysteps+1, pHeights, nhLen);
	
	delete []pYGrids;
	delete []pXGrids;

	return ret;
}

void	CContourPoints::InitGrids(int nX, int nY)
{
	if(nX<1 || nY<1)return;

	m_vXGrids.resize(nX);
	m_vYGrids.resize(nY);
	m_vHeights.resize(nX*nY);
}

void	CContourPoints::SetAXGrid(double val, int nIndex)
{
	if(nIndex>=0 && nIndex<(int)m_vXGrids.size())
	{
		m_vXGrids[nIndex] = val;
	}
}

void	CContourPoints::SetAYGrid(double val, int nIndex)
{
	if(nIndex>=0 && nIndex<(int)m_vYGrids.size())
	{
		m_vYGrids[nIndex] = val;
	}
}

int		CContourPoints::GetXGridsSize()
{
	return (int)m_vXGrids.size();
}

int		CContourPoints::GetYGridsSize()
{
	return (int)m_vYGrids.size();
}

double	CContourPoints::GetAHeight(int ix, int iy)
{
	if(ix<0 || ix>=(int)m_vXGrids.size() || iy<0 || iy>=(int)m_vYGrids.size())return 0.0;
	int nIndex = iy*(int)m_vXGrids.size()+ix;
	if(nIndex >= (int)m_vHeights.size())return 0.0;
	return m_vHeights[nIndex];
}

bool	CContourPoints::CheckGridedData(const vector<CtrlPoint> &vBuff, vector<double> &vXGrids, vector<double> &vYGrids, bool &bXFirst)
{
	if(vBuff.size()<=1)return false;

	CtrlPoint pt1, pt2;
	pt1 = vBuff[0];
	pt2 = vBuff[1];

	int nxLen, nyLen, nTotal, pos;
	nTotal = (int)vBuff.size();

	if(FloatEqual(pt1.def.x, pt2.def.x) && FloatEqual(pt1.def.y, pt2.def.y))return false;
	if(!FloatEqual(pt1.def.x, pt2.def.x) && !FloatEqual(pt1.def.y, pt2.def.y))return false;

	if(FloatEqual(pt1.def.y, pt2.def.y))bXFirst = true;
	else bXFirst = false;

	if(bXFirst)//X先变
	{
		pos = 1;
		do
		{
			pt2 = vBuff[pos];
			if(!FloatEqual(pt2.def.y, pt1.def.y))break;
			pos++;
		}while(pos<nTotal);//找出第一行，标识为Y值增加

		if(pos == nTotal)
		{
			nxLen = nTotal;
			nyLen = 1;
		}
		else
		{
			nxLen = pos;
			if(nTotal%nxLen>0)return false;
			nyLen = nTotal/nxLen;

			for(int j=0; j<nyLen; ++j)//各行
			{
				pt1 = vBuff[j*nxLen];//该行第一个点
				for(int i=1; i<nxLen; ++i)//各列
				{
					pt2 = vBuff[j*nxLen + i];//该行任意点
					if(!FloatEqual(pt2.def.y, pt1.def.y))return false;//两点y值应该相同
				}
			}

			for(int i=0; i<nxLen; ++i)//各列
			{
				pt1 = vBuff[i];//该列第一个点
				for(int j=1; j<nyLen; ++j)//各行
				{
					pt2 = vBuff[j*nxLen + i];//该列任意点
					if(!FloatEqual(pt2.def.x, pt1.def.x))return false;//两点x值应该相同
				}
			}
		}
	}
	else//Y先变
	{
		pos = 1;
		do
		{
			pt2 = vBuff[pos];
			if(!FloatEqual(pt2.def.x, pt1.def.x))break;
			pos++;
		}while(pos<nTotal);//找出第一列，标识为X值增加

		if(pos == nTotal)
		{
			nyLen = nTotal;
			nxLen = 1;
		}
		else
		{
			nyLen = pos;
			if(nTotal%nyLen>0)return false;
			nxLen = nTotal/nyLen;

			for(int j=0; j<nxLen; ++j)
			{
				pt1 = vBuff[j*nyLen];//该列第一个点
				for(int i=1; i<nyLen; ++i)
				{
					pt2 = vBuff[j*nyLen + i];//该列任意点
					if(!FloatEqual(pt2.def.x, pt1.def.x))return false;//两点X值应相同
				}
			}

			for(int i=0; i<nyLen; ++i)
			{
				pt1 = vBuff[i];//该行第一个点
				for(int j=1; j<nxLen; ++j)
				{
					pt2 = vBuff[j*nyLen + i];//该行任意点
					if(!FloatEqual(pt2.def.y, pt1.def.y))return false;//两点Y值应相同
				}
			}
		}
	}

	vXGrids.resize(nxLen);
	vYGrids.resize(nyLen);

	for(int i=0; i<nxLen; ++i)
	{
		if(bXFirst)vXGrids[i] = vBuff[i].def.x;
		else vXGrids[i] = vBuff[i*nyLen].def.x;
	}
	for(int j=0; j<nyLen; ++j)
	{
		if(bXFirst)vYGrids[j] = vBuff[j*nxLen].def.y;
		else vYGrids[j] = vBuff[j].def.y;
	}

	return true;
}

bool	CContourPoints::ReadGridedBuffer(const vector<CtrlPoint> &vBuff)
{
	bool bXFirst;
	if(!CheckGridedData(vBuff, m_vXGrids, m_vYGrids, bXFirst))return false;

	m_vHeights.resize(vBuff.size());
	if(bXFirst)
	{
		for(int i=0; i<(int)vBuff.size(); ++i)
		{
			m_vHeights[i] = vBuff[i].def.z;
		}
	}
	else
	{
		int nxLen = (int)m_vXGrids.size();
		int nyLen = (int)m_vYGrids.size();
		for(int j=0; j<nyLen; ++j)
		{
			for(int i=0; i<nxLen; ++i)
			{
				m_vHeights[j*nxLen + i] = vBuff[i*nyLen + j].def.z;
			}
		}
	}
	return true;
}

bool	CContourPoints::ReadGridedBuffer(double *pBuff, int nPoints)
{
	if(!pBuff || nPoints<2)return false;
	CtrlPoint *pCtrlPoints = (CtrlPoint *)pBuff;
	vector<CtrlPoint> vBuff(pCtrlPoints, pCtrlPoints + nPoints);

	return ReadGridedBuffer(vBuff);
}

bool	CContourPoints::ReadGridedBuffer(float *pBuff, int nPoints)
{
	if(!pBuff || nPoints<2)return false;

	double *pBuff1 = new double[3*nPoints];

	for(int i=0; i<3*nPoints; ++i)
	{
		pBuff1[i] = pBuff[i];
	}

	bool ret = ReadGridedBuffer(pBuff1, nPoints);

	delete[] pBuff1;   // [FIX M2] 数组 new 必须数组 delete

	return ret;
}

void	CContourPoints::Reset()
{
	m_pThisContourPoints = this;
	vector<CtrlPoint> *pvPoints = GetCtrlPoints(this);
	if(pvPoints)pvPoints->clear();
	UpdateVersion(this); //[FIX H12]
}

void	CContourPoints::UpdateVersion(CContourPoints *pThis)
{
	for(size_t i=0; i<m_vCtrlPointsStruct.size(); ++i)
	{
		if(m_vCtrlPointsStruct[i].pThis == pThis)
		{
			m_vCtrlPointsStruct[i].nVersion++;
			return;
		}
	}
}

long long	CContourPoints::GetDataVersion(CContourPoints *pThis)
{
	for(size_t i=0; i<m_vCtrlPointsStruct.size(); ++i)
	{
		if(m_vCtrlPointsStruct[i].pThis == pThis)
			return m_vCtrlPointsStruct[i].nVersion;
	}
	return 0;
}

void	CContourPoints::TouchCtrlPoints()
{
	UpdateVersion(this);
}

void	CContourPoints::AddCtrlPoint(double x, double y, double z)
{
	m_pThisContourPoints = this;
	vector<CtrlPoint> *pvPoints = GetCtrlPoints(this);
	if(!pvPoints)return;

	CtrlPoint cp = {x, y, z};
	for(int i=0; i<(int)pvPoints->size(); ++i)
	{
		if(x==(*pvPoints)[i].c[0] && y==(*pvPoints)[i].c[1] && z==(*pvPoints)[i].c[2])
		{			(*pvPoints)[i] = cp;
			UpdateVersion(this); //[FIX H12] same-count in-place edit must re-sync
			return;
		}
	}	pvPoints->push_back(cp);
	UpdateVersion(this); //[FIX H12]
}

void	CContourPoints::ClearCtrlPoints()
{
	m_pThisContourPoints = this;
	vector<CtrlPoint> *pvPoints = GetCtrlPoints(this);
	if(pvPoints)pvPoints->clear();
	UpdateVersion(this); //[FIX H12]
}

void	CContourPoints::SetCtrlPoints(const vector<CtrlPoint> &vPoints)
{
	m_pThisContourPoints = this;
	vector<CtrlPoint> *pvPoints = GetCtrlPoints(this);	if(pvPoints)*pvPoints = vPoints;
	UpdateVersion(this); //[FIX H12]
}

vector<CtrlPoint>	*CContourPoints::GetCtrlPoints(CContourPoints *pThis)
{
	//return &m_vCtrlPoints;
	for(size_t i=0; i<m_vCtrlPointsStruct.size(); ++i)
	{
		if(m_vCtrlPointsStruct[i].pThis == pThis)
		{
			return &m_vCtrlPointsStruct[i].vCtrlPoints;
		}
	}
	return 0;
}

void	CContourPoints::SetThis()
{
	m_pThisContourPoints = this;
}

vector<CtrlPoint>	*CContourPoints::GetTempCtrlPoints()
{
	return &m_vTempCtrlPoints;
}

void	CContourPoints::GetTempCtrlPointsRange(double *range, int nWhichDim)
{
	if(m_vTempCtrlPoints.size()==0 || nWhichDim<0 || nWhichDim>=3)return;
	double fmn=fMaxVal, fmx=-fMaxVal;
	for(size_t i=0; i<m_vTempCtrlPoints.size(); ++i)
	{
		if(m_vTempCtrlPoints[i].c[nWhichDim]<fmn)fmn=m_vTempCtrlPoints[i].c[nWhichDim];
		if(m_vTempCtrlPoints[i].c[nWhichDim]>fmx)fmx=m_vTempCtrlPoints[i].c[nWhichDim];
	}
	range[0] = fmn;
	range[1] = fmx;
}

bool	CContourPoints::ReadPoints(const TCHAR* fname)
{
	vector<CtrlPoint> *pvPoints = GetTempCtrlPoints();
	if(!pvPoints)return false;
	
	point *buf;
	int count;
	string filename;
#if defined(_UNICODE) || defined(UNICODE)
	filename = mywcs2mbs(fname);
#else
	filename = fname;
#endif
	//[FIX] nn-c points_read calls nn_quit()->exit(1) if the file cannot be opened, which kills the host GUI process
	//[FIX] pre-check existence here and fail gracefully instead
	{
		FILE* fpCheck = fopen((char *)filename.c_str(), "r");
		if(!fpCheck)return false;
		fclose(fpCheck);
	}
	points_read((char *)filename.c_str(), 3, &count, &buf);
	
	if(count<=0)return false;
	pvPoints->resize(count);
	for(int i=0; i<count; ++i)
	{
		(*pvPoints)[i].def.x = buf[i].x;
		(*pvPoints)[i].def.y = buf[i].y;
		(*pvPoints)[i].def.z = buf[i].z;
	}
	free(buf);
	
	if(!GetCtrlPoints(this))return false;
		GetCtrlPoints(this)->resize(count);
	copy(pvPoints->begin(), pvPoints->end(), GetCtrlPoints(this)->begin());
	UpdateVersion(this); //[FIX H12]
	return true;
}

bool	CContourPoints::ReadBuffer(const vector<CtrlPoint> &vBuff)
{
	if(!GetTempCtrlPoints())return false;

	GetTempCtrlPoints()->resize(vBuff.size());
	copy(vBuff.begin(), vBuff.end(), GetTempCtrlPoints()->begin());

	if(!GetCtrlPoints(this))return false;
	GetCtrlPoints(this)->resize(vBuff.size());
	copy(vBuff.begin(), vBuff.end(), GetCtrlPoints(this)->begin());
	UpdateVersion(this); //[FIX H12]
	return true;
}

bool	CContourPoints::ReadBuffer(double *pBuff, int nPoints)
{
	if(!pBuff)return false;
	if(nPoints<=0)return false;

	vector<CtrlPoint> *pvPoints = GetTempCtrlPoints();
	if(!pvPoints)return false;

	pvPoints->resize(nPoints);
	for(int i=0; i<nPoints; ++i)
	{
		(*pvPoints)[i].def.x = pBuff[3*i];
		(*pvPoints)[i].def.y = pBuff[3*i+1];
		(*pvPoints)[i].def.z = pBuff[3*i+2];
	}
	
	if(!GetCtrlPoints(this))return false;
	GetCtrlPoints(this)->resize(nPoints);
	copy(pvPoints->begin(), pvPoints->end(), GetCtrlPoints(this)->begin());
	UpdateVersion(this); //[FIX H12]
	return true;
}

bool	CContourPoints::ReadBuffer(float *pBuff, int nPoints)
{
	if(!pBuff)return false;
	if(nPoints<=0)return false;

	vector<CtrlPoint> *pvPoints = GetTempCtrlPoints();
	if(!pvPoints)return false;

	pvPoints->resize(nPoints);
	for(int i=0; i<nPoints; ++i)
	{
		(*pvPoints)[i].def.x = pBuff[3*i];
		(*pvPoints)[i].def.y = pBuff[3*i+1];
		(*pvPoints)[i].def.z = pBuff[3*i+2];
	}

	if(!GetCtrlPoints(this))return false;
	GetCtrlPoints(this)->resize(nPoints);
	copy(pvPoints->begin(), pvPoints->end(), GetCtrlPoints(this)->begin());
	UpdateVersion(this); //[FIX H12]
	return true;
}

int		CContourPoints::GetCtrlPointsCount()
{
	vector<CtrlPoint> *pvPoints = GetCtrlPoints(this);
	if(!pvPoints)return 0; //[FIX M6] registry lookup may return NULL
	return (int)pvPoints->size();
}

bool	CContourPoints::GetCtrlPoint(int nIndex, double &x, double &y, double &v)
{
	if(!GetCtrlPoints(this))return false; //[FIX M6] check first: GetCtrlPointsCount() dereferences the same pointer
	if(nIndex<0 || nIndex>=GetCtrlPointsCount())return false;

	x = (*GetCtrlPoints(this))[nIndex].def.x;
	y = (*GetCtrlPoints(this))[nIndex].def.y;
	v = (*GetCtrlPoints(this))[nIndex].def.z;

	return true;
}