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

#include "MyArchive.h"
#include "PlotUtility.h"
#include <iomanip>

using namespace NsCChart;

CMyArchive::CMyArchive() : m_strFileName(_T("")), m_bStoreing(false), m_strCurName(_T(""))
{

}

CMyArchive::CMyArchive(const tstring &fileName, bool bStore) : m_strFileName(fileName), m_bStoreing(bStore), m_strCurName(_T(""))
{
	Open();
}

CMyArchive::~CMyArchive()
{
	if(m_fStream.is_open())
	{
		m_fStream.close();
	}
}

/* [FIX AV-3] centralized archive version header.
   Write: magic token + version, before the legacy ForCChart header.
   Read : sniff the first token; on a legacy archive (no magic) rewind via
          TellPos/SeekPos so every old slot is consumed at its original offset.
   Static state keeps CMyArchive object layout and the exported ABI untouched. */
int CMyArchive::m_nArchiveVersion = CCHART_ARCHIVE_VERSION_V0;

bool CMyArchive::WriteArchiveHeader()
{
	if(!m_fStream.is_open() || !m_bStoreing)return false;
	const tstring magic = CCHART_ARCHIVE_MAGIC;
	(*this) << magic;
	int ver = CCHART_ARCHIVE_VERSION_CUR;
	(*this) << ver;
	m_nArchiveVersion = ver;
	return true;
}

bool CMyArchive::ReadArchiveHeader()
{
	m_nArchiveVersion = CCHART_ARCHIVE_VERSION_V0;
	if(!m_fStream.is_open() || m_bStoreing)return false;
	std::fstream::pos_type saved = TellPos();
	tstring probe; (*this) >> probe;
	if(probe != CCHART_ARCHIVE_MAGIC)
	{
		SeekPos(saved); /* legacy v0 archive: rewind, no header consumed */
		return true;
	}
	int ver = CCHART_ARCHIVE_VERSION_V0;
	(*this) >> ver;
	if(ver < CCHART_ARCHIVE_VERSION_V0 || ver > CCHART_ARCHIVE_VERSION_CUR)
	{
		m_nArchiveVersion = -1; /* unsupported/future version */
		SeekPos(saved);
		return false;
	}
	m_nArchiveVersion = ver;
	return true;
}

bool	CMyArchive::IsOpen()
{
	return m_fStream.is_open();
}

bool	CMyArchive::Open()
{
	return Open(m_strFileName, m_bStoreing);
}

bool	CMyArchive::Open(const tstring &fileName, bool bStore)
{
	if(fileName.length()==0)return false;
	m_strFileName = fileName;
	m_bStoreing = bStore;

#if defined(_UNICODE) || defined(UNICODE)
	string name;
	if(!mywcs2mbs(fileName, name))return false;
	m_fStream.open(name.c_str(), bStore?ios::out:ios::in);
#else
	m_fStream.open(fileName.c_str(), bStore?ios::out:ios::in);
#endif
	return true;
}

void	CMyArchive::Flush()
{
	if(m_fStream.is_open())m_fStream.flush();
}

CMyArchive	&CMyArchive::operator>>(TCHAR *str)
{
	tstring buf;
	(*this)>>buf;
	size_t n = buf.size();
	if(n > 1023) n = 1023; // [FIX FE7] cap to destination bound
	_tcsncpy(str, buf.c_str(), n);
	str[n] = _T('\0');
	return *this;
}

CMyArchive	&CMyArchive::operator<<(const TCHAR *str)
{
	tstring buf = str;
	(*this)<<buf;
	return *this;
}

// CMyArchive	&CMyArchive::operator>>(tstring &str)
// {
// 	if(!m_fStream.is_open())return *this;
// 	
// 	char *buf = new char[1024];
// 	m_fStream>>buf;
// #if defined(_UNICODE) || defined(UNICODE)
// 	str = mymbs2wcs(buf);
// #else
// 	str = buf;
// #endif
// 	if(_TEXT("EmptyStr32167") == str)str.resize(0);
// 	
// 	return *this;
// }
// 
// CMyArchive	&CMyArchive::operator<<(const tstring &str)
// {
// 	if(!m_fStream.is_open())return *this;
// 	
// 	tstring buf = str;
// 	trimpattern(buf, _TEXT(" "));
// 	trimpattern(buf, _TEXT("\r"));
// 	trimpattern(buf, _TEXT("\n"));
// 	trimpattern(buf, _TEXT("\t"));
// 
// 	if(buf.empty())buf = _TEXT("EmptyStr32167");
// 	
// #if defined(_UNICODE) || defined(UNICODE)
// 	m_fStream<<mywcs2mbs(buf)<<" ";
// #else
// 	m_fStream<<buf<<" ";
// #endif
// 	
// 	return *this;
// }

CMyArchive	&CMyArchive::operator>>(tstring &str)
{
	if(!m_fStream.is_open())return *this;

	size_t len;
	m_fStream>>len;
	if(!m_fStream || len==0 || len>((size_t)1<<24))  // [FIX Y7] failed extraction leaves len unset; cap 16MB
	{
		str=_TEXT("");
		return *this;
	}
	char *buf = new char[len+2];
	memset(buf, 0, (len+2)*sizeof(char));
	m_fStream.read(buf, len+1);
	string sbuf;
	sbuf.resize(len+1);
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
	memcpy_s((void*)sbuf.c_str(), len+1, buf+1, len+1);
#else
	memcpy((void*)sbuf.c_str(), buf+1, len+1);
#endif
	delete []buf;

#if defined(_UNICODE) || defined(UNICODE)
	str = mymbs2wcs(sbuf);
#else
	str = sbuf;
#endif

	return *this;
}

CMyArchive	&CMyArchive::operator<<(const tstring &str)
{
	if(!m_fStream.is_open())return *this;

	string buf;
#if defined(_UNICODE) || defined(UNICODE)
	buf = mywcs2mbs(str);
#else
	buf = str;
#endif

	size_t len = buf.length();
	m_fStream<<len<<" ";
	if(len==0)return *this;

	m_fStream<<buf<<" ";

	return *this;
}

CMyArchive	&CMyArchive::operator>>(LOGFONT &logFont)
{
	if(!m_fStream.is_open())return *this;

	m_fStream>>logFont.lfHeight;
	m_fStream>>logFont.lfWidth;
	m_fStream>>logFont.lfEscapement;
	m_fStream>>logFont.lfOrientation;
	m_fStream>>logFont.lfWeight;
	LONG buf;
	m_fStream>>buf; logFont.lfItalic=(BYTE)buf;
	m_fStream>>buf; logFont.lfUnderline=(BYTE)buf;
	m_fStream>>buf; logFont.lfStrikeOut=(BYTE)buf;
	m_fStream>>buf; logFont.lfCharSet=(BYTE)buf;
	m_fStream>>buf; logFont.lfOutPrecision=(BYTE)buf;
	m_fStream>>buf; logFont.lfClipPrecision=(BYTE)buf;
	m_fStream>>buf; logFont.lfQuality=(BYTE)buf;
	m_fStream>>buf; logFont.lfPitchAndFamily=(BYTE)buf;
	tstring face;                       // [FIX Y8] read via tstring then bounded copy:
	(*this)>>face;                      // _tcscpy_s(str,1024,...) with destsize lie triggers debug 0xFE fill of
	_tcsncpy_s(logFont.lfFaceName, 32, face.c_str(), _TRUNCATE);  // 2048 bytes out of the real 32-wchar buffer

	return *this;
}

CMyArchive	&CMyArchive::operator<<(const LOGFONT &logFont)
{
	if(!m_fStream.is_open())return *this;

	m_fStream<<logFont.lfHeight<<" ";
	m_fStream<<logFont.lfWidth<<" ";
	m_fStream<<logFont.lfEscapement<<" ";
	m_fStream<<logFont.lfOrientation<<" ";
	m_fStream<<logFont.lfWeight<<" ";
	m_fStream<<(LONG)logFont.lfItalic<<" ";
	m_fStream<<(LONG)logFont.lfUnderline<<" ";
	m_fStream<<(LONG)logFont.lfStrikeOut<<" ";
	m_fStream<<(LONG)logFont.lfCharSet<<" ";
	m_fStream<<(LONG)logFont.lfOutPrecision<<" ";
	m_fStream<<(LONG)logFont.lfClipPrecision<<" ";
	m_fStream<<(LONG)logFont.lfQuality<<" ";
	m_fStream<<(LONG)logFont.lfPitchAndFamily<<" ";
	tstring buf = logFont.lfFaceName;
	(*this)<<buf;
	
	return *this;
}

CMyArchive	&CMyArchive::operator>>(HBITMAP &hb)
{
	if(!m_fStream.is_open())return *this;

	(*this)>>m_strCurName;
	if(m_strCurName == _TEXT("NULL"))return *this;
	//if(!hb)return *this;

	HBITMAP buf = HBitmapFromFile(m_strCurName);

	if(buf)
	{
		if(hb)DeleteObject(hb);
		hb = CopyHBitmap(buf);
		DeleteObject(buf);
	}
		
	return *this;
}

CMyArchive	&CMyArchive::operator<<(const HBITMAP &hb)
{
	if(!m_fStream.is_open())return *this;
	
	tstring name = m_strCurName;
	if(!hb || name.length()<=0)name = _TEXT("NULL");
	(*this)<<name;

	if(_TEXT("NULL" != name))SaveHBitmapToFile(hb, m_strCurName, _T("bmp"));
	
	return *this;
}

CMyArchive	&CMyArchive::operator>>(RECT &rect)
{
	if(!m_fStream.is_open())return *this;
	
	m_fStream>>rect.left;
	m_fStream>>rect.top;
	m_fStream>>rect.right;
	m_fStream>>rect.bottom;
	
	return *this;
}

CMyArchive	&CMyArchive::operator<<(const RECT &rect)
{
	if(!m_fStream.is_open())return *this;
	
	m_fStream<<rect.left<<" ";
	m_fStream<<rect.top<<" ";
	m_fStream<<rect.right<<" ";
	m_fStream<<rect.bottom<<" ";
	
	return *this;
}

CMyArchive	&CMyArchive::operator>>(POINT &pt)
{
	if(!m_fStream.is_open())return *this;
	
	m_fStream>>pt.x;
	m_fStream>>pt.y;
	
	return *this;
}

CMyArchive	&CMyArchive::operator<<(const POINT &pt)
{
	if(!m_fStream.is_open())return *this;
	
	m_fStream<<pt.x<<" ";
	m_fStream<<pt.y<<" ";
	
	return *this;
}

CMyArchive	&CMyArchive::operator>>(SIZE &sz)
{
	if(!m_fStream.is_open())return *this;
	
	m_fStream>>sz.cx;
	m_fStream>>sz.cy;
	
	return *this;
}

CMyArchive	&CMyArchive::operator<<(const SIZE &sz)
{
	if(!m_fStream.is_open())return *this;
	
	m_fStream<<sz.cx<<" ";
	m_fStream<<sz.cy<<" ";
	
	return *this;
}

CMyArchive	&CMyArchive::operator>>(DataPoint2D &dp)
{
	if(!m_fStream.is_open())return *this;
	
	m_fStream>>dp.val[0];
	m_fStream>>dp.val[1];
	
	return *this;
}

CMyArchive	&CMyArchive::operator<<(double val)
{
	if(!m_fStream.is_open())return *this;
	// [FIX Z2] 17 significant digits => bit-exact round-trip for IEEE-754 binary64.
	m_fStream<<std::setprecision(17)<<val<<" ";
	return *this;
}

CMyArchive	&CMyArchive::operator<<(float val)
{
	if(!m_fStream.is_open())return *this;
	// [FIX Z2] 9 significant digits => bit-exact round-trip for IEEE-754 binary32.
	m_fStream<<std::setprecision(9)<<val<<" ";
	return *this;
}

CMyArchive	&CMyArchive::operator<<(const DataPoint2D &dp)
{
	if(!m_fStream.is_open())return *this;
	
	// [FIX Z2] route through the precise double overload instead of raw m_fStream.
	(*this)<<dp.val[0]<<dp.val[1];
	
	return *this;
}

IMPLEMENT_SIMPLE_VECTOR_SERIALIZE(CMyArchive, int);
IMPLEMENT_SIMPLE_VECTOR_SERIALIZE(CMyArchive, float);
IMPLEMENT_SIMPLE_VECTOR_SERIALIZE(CMyArchive, double);
IMPLEMENT_SIMPLE_VECTOR_SERIALIZE(CMyArchive, COLORREF);
IMPLEMENT_SIMPLE_VECTOR_SERIALIZE(CMyArchive, tstring);

CMyArchive	&CMyArchive::operator>>(vector<DataRange> &vdr)
{
	if(!m_fStream.is_open())return *this;

	int cnt;
	m_fStream>>cnt;
	if(cnt<0 || cnt>(1<<24)){ m_fStream.setstate(std::ios::failbit); cnt=0; } // [FIX FE7]
	if(cnt>=0)vdr.resize(cnt);
	
	for(int i=0; i<cnt; ++i)
	{
		(*this)>>vdr[i].val[0]>>vdr[i].val[1];
	}
		
	return *this;
}

CMyArchive	&CMyArchive::operator<<(const vector<DataRange> &vdr)
{
	if(!m_fStream.is_open())return *this;

	m_fStream<<vdr.size()<<" ";
	for(size_t i=0; i<vdr.size(); ++i)
	{
		(*this)<<vdr[i].val[0]<<vdr[i].val[1];
	}
	
	return *this;
}

CMyArchive	&CMyArchive::operator>>(vector<SegmentColor> &vdr)
{
	if(!m_fStream.is_open())return *this;
	
	int cnt;
	m_fStream>>cnt;
	if(cnt<0 || cnt>(1<<24)){ m_fStream.setstate(std::ios::failbit); cnt=0; } // [FIX FE7]
	if(cnt>=0)vdr.resize(cnt);
	
	for(int i=0; i<cnt; ++i)
	{
		(*this)>>vdr[i].val>>vdr[i].color;
	}
	
	return *this;
}

CMyArchive	&CMyArchive::operator<<(const vector<SegmentColor> &vdr)
{
	if(!m_fStream.is_open())return *this;
	
	m_fStream<<vdr.size()<<" ";
	for(size_t i=0; i<vdr.size(); ++i)
	{
		(*this)<<vdr[i].val<<vdr[i].color;
	}
	
	return *this;
}

CMyArchive	&CMyArchive::operator>>(MyVData2D &vdr)
{
	if(!m_fStream.is_open())return *this;
	
	int cnt;
	m_fStream>>cnt;
	if(cnt<0 || cnt>(1<<24)){ m_fStream.setstate(std::ios::failbit); cnt=0; } // [FIX FE7]
	if(cnt>=0)vdr.resize(cnt);
	
	for(int i=0; i<cnt; ++i)
	{
		(*this)>>vdr[i].val[0]>>vdr[i].val[1];
	}
	
	return *this;
}

CMyArchive	&CMyArchive::operator<<(const MyVData2D &vdr)
{
	if(!m_fStream.is_open())return *this;
	
	m_fStream<<vdr.size()<<" ";
	for(size_t i=0; i<vdr.size(); ++i)
	{
		(*this)<<vdr[i].val[0]<<vdr[i].val[1];
	}
	
	return *this;
}

CMyArchive	&CMyArchive::operator>>(map<int, tstring> &maps)
{
	if(!m_fStream.is_open())return *this;
	
	int cnt;
	m_fStream>>cnt;
	if(cnt<0 || cnt>(1<<24)){ m_fStream.setstate(std::ios::failbit); cnt=0; } // [FIX FE7]
	if(cnt>=0)maps.clear();
	
	int left;
	tstring right;
	for(int i=0; i<cnt; ++i)
	{
		(*this)>>left>>right;
		maps.insert(pair<int, tstring>(left, right));
	}
	
	return *this;
}

CMyArchive	&CMyArchive::operator<<(map<int, tstring> &maps)
{
	if(!m_fStream.is_open())return *this;
	
	m_fStream<<maps.size()<<" ";
	map<int, tstring>::iterator iter;
	for(iter=maps.begin(); iter!=maps.end(); ++iter)
	{
		(*this)<<iter->first<<iter->second;
	}
	
	return *this;
}

CMyArchive	&CMyArchive::operator>>(map<int, COLORREF> &maps)
{
	if(!m_fStream.is_open())return *this;
	
	int cnt;
	m_fStream>>cnt;
	if(cnt<0 || cnt>(1<<24)){ m_fStream.setstate(std::ios::failbit); cnt=0; } // [FIX FE7]
	if(cnt>=0)maps.clear();
	
	int left;
	COLORREF right;
	for(int i=0; i<cnt; ++i)
	{
		(*this)>>left>>right;
		maps.insert(pair<int, COLORREF>(left, right));
	}
	
	return *this;
}

CMyArchive	&CMyArchive::operator<<(map<int, COLORREF> &maps)
{
	if(!m_fStream.is_open())return *this;
	
	m_fStream<<maps.size()<<" ";
	map<int, COLORREF>::iterator iter;
	for(iter=maps.begin(); iter!=maps.end(); ++iter)
	{
		(*this)<<iter->first<<iter->second;
	}
	
	return *this;
}

CMyArchive	&CMyArchive::operator>>(PointComment &pc)
{
	if(!m_fStream.is_open())return *this;
	
	(*this)>>pc.nIndex;
	(*this)>>pc.strComment;
	
	return *this;
}

CMyArchive	&CMyArchive::operator<<(const PointComment &pc)
{
	if(!m_fStream.is_open())return *this;
	
	(*this)<<pc.nIndex;
	(*this)<<pc.strComment;
	
	return *this;
}

CMyArchive	&CMyArchive::operator>>(vector<PointComment> &vpc)
{
	if(!m_fStream.is_open())return *this;
	
	int cnt;
	m_fStream>>cnt;
	if(cnt<0 || cnt>(1<<24)){ m_fStream.setstate(std::ios::failbit); cnt=0; } // [FIX FE7]
	if(cnt>=0)vpc.resize(cnt);
	
	for(int i=0; i<cnt; ++i)
	{
		(*this)>>vpc[i];
	}
	
	return *this;
}

CMyArchive	&CMyArchive::operator<<(const vector<PointComment> &vpc)
{
	if(!m_fStream.is_open())return *this;
	
	m_fStream<<vpc.size()<<" ";
	for(size_t i=0; i<vpc.size(); ++i)
	{
		(*this)<<vpc[i];
	}
	
	return *this;
}

CMyArchive	&CMyArchive::operator>>(vector<MultiColorPoint> &vpc)
{
	if(!m_fStream.is_open())return *this;
	
	int cnt;
	m_fStream>>cnt;
	if(cnt<0 || cnt>(1<<24)){ m_fStream.setstate(std::ios::failbit); cnt=0; } // [FIX FE7]
	if(cnt>=0)vpc.resize(cnt);
	
	for(int i=0; i<cnt; ++i)
	{
		(*this)>>vpc[i].val>>vpc[i].color;
	}
	
	return *this;
}

CMyArchive	&CMyArchive::operator<<(const vector<MultiColorPoint> &vpc)
{
	if(!m_fStream.is_open())return *this;
	
	m_fStream<<vpc.size()<<" ";
	for(size_t i=0; i<vpc.size(); ++i)
	{
		(*this)<<vpc[i].val<<vpc[i].color;
	}
	
	return *this;
}

CMyArchive	&CMyArchive::operator>>(vector<CtrlPoint> &vpc)
{
	if(!m_fStream.is_open())return *this;
	
	int cnt;
	m_fStream>>cnt;
	if(cnt<0 || cnt>(1<<24)){ m_fStream.setstate(std::ios::failbit); cnt=0; } // [FIX FE7]
	if(cnt>=0)vpc.resize(cnt);
	
	for(int i=0; i<cnt; ++i)
	{
		(*this)>>vpc[i].c[0]>>vpc[i].c[1]>>vpc[i].c[2];
	}
	
	return *this;
}

CMyArchive	&CMyArchive::operator<<(const vector<CtrlPoint> &vpc)
{
	if(!m_fStream.is_open())return *this;
	
	m_fStream<<vpc.size()<<" ";
	for(size_t i=0; i<vpc.size(); ++i)
	{
		(*this)<<vpc[i].c[0]<<vpc[i].c[1]<<vpc[i].c[2];
	}
	
	return *this;
}

CMyArchive	&CMyArchive::operator>>(vector<BendingSect> &vpc)
{
	if(!m_fStream.is_open())return *this;
	
	int cnt;
	m_fStream>>cnt;
	if(cnt<0 || cnt>(1<<24)){ m_fStream.setstate(std::ios::failbit); cnt=0; } // [FIX FE7]
	if(cnt>=0)vpc.resize(cnt);
	
	for(int i=0; i<cnt; ++i)
	{
		(*this)>>vpc[i].z1>>vpc[i].psi1>>vpc[i].z2>>vpc[i].psi2;
	}
	
	return *this;
}

CMyArchive	&CMyArchive::operator<<(const vector<BendingSect> &vpc)
{
	if(!m_fStream.is_open())return *this;
	
	m_fStream<<vpc.size()<<" ";
	for(size_t i=0; i<vpc.size(); ++i)
	{
		(*this)<<vpc[i].z1<<vpc[i].psi1<<vpc[i].z2<<vpc[i].psi2;
	}
	
	return *this;
}

CMyArchive	&CMyArchive::operator>>(vector<MetaObject> &vpc)
{
	if(!m_fStream.is_open())return *this;
	
	int cnt;
	m_fStream>>cnt;
	if(cnt<0 || cnt>(1<<24)){ m_fStream.setstate(std::ios::failbit); cnt=0; } // [FIX FE7]
	if(cnt>=0)vpc.resize(cnt);
	
	for(int i=0; i<cnt; ++i)
	{
		(*this)>>vpc[i].nCode>>vpc[i].fX1>>vpc[i].fY1>>vpc[i].bData1>>vpc[i].fX2>>vpc[i].fY2>>vpc[i].bData2\
			>>vpc[i].fCtX>>vpc[i].fCtY>>vpc[i].bDataCT>>vpc[i].fRx>>vpc[i].bDataX>>vpc[i].fRy>>vpc[i].bDataY\
			>>vpc[i].fRadius>>vpc[i].bDataR>>vpc[i].bDataRX>>vpc[i].nLineStyle>>vpc[i].nLineWidth>>vpc[i].crLineColor\
			>>vpc[i].bFill>>vpc[i].crFillColor>>vpc[i].bLighted>>vpc[i].bSelected;
	}
	
	return *this;
}

CMyArchive	&CMyArchive::operator<<(const vector<MetaObject> &vpc)
{
	if(!m_fStream.is_open())return *this;
	
	m_fStream<<vpc.size()<<" ";
	for(size_t i=0; i<vpc.size(); ++i)
	{
		(*this)<<vpc[i].nCode<<vpc[i].fX1<<vpc[i].fY1<<vpc[i].bData1<<vpc[i].fX2<<vpc[i].fY2<<vpc[i].bData2\
			<<vpc[i].fCtX<<vpc[i].fCtY<<vpc[i].bDataCT<<vpc[i].fRx<<vpc[i].bDataX<<vpc[i].fRy<<vpc[i].bDataY\
			<<vpc[i].fRadius<<vpc[i].bDataR<<vpc[i].bDataRX<<vpc[i].nLineStyle<<vpc[i].nLineWidth<<vpc[i].crLineColor\
			<<vpc[i].bFill<<vpc[i].crFillColor<<vpc[i].bLighted<<vpc[i].bSelected;
	}
	
	return *this;
}

CMyArchive	&CMyArchive::operator>>(vector<MetaGraph> &vmg)
{
	if(!m_fStream.is_open())return *this;
	
	int cnt;
	m_fStream>>cnt;
	if(cnt<0 || cnt>(1<<24)){ m_fStream.setstate(std::ios::failbit); cnt=0; } // [FIX FE7]
	if(cnt>=0)vmg.resize(cnt);
	
	for(int i=0; i<cnt; ++i)
	{
		(*this)>>vmg[i].nCode;
		switch(vmg[i].nCode)
		{
		case 0:
			(*this)>>vmg[i].mtLine.x1>>vmg[i].mtLine.x2>>vmg[i].mtLine.y1>>vmg[i].mtLine.y2>>vmg[i].mtLine.bInf>>vmg[i].mtLine.endAxis;
			break;
		case 1:
			(*this)>>vmg[i].mtRect.left>>vmg[i].mtRect.top>>vmg[i].mtRect.right>>vmg[i].mtRect.bottom;
			break;
		case 2:
			(*this)>>vmg[i].mtEllipse.ctx>>vmg[i].mtEllipse.cty>>vmg[i].mtEllipse.a>>vmg[i].mtEllipse.b;
			break;
		case 3:
			(*this)>>vmg[i].mtCircle.ctx>>vmg[i].mtCircle.cty>>vmg[i].mtCircle.radius>>vmg[i].mtCircle.xdir;
			break;
		}
		
		(*this)>>vmg[i].nLineStyle>>vmg[i].nLineWidth>>vmg[i].crLineColor\
			>>vmg[i].bFill>>vmg[i].crFillColor>>vmg[i].nFillAlpha>>vmg[i].bVisible>>vmg[i].bLighted>>vmg[i].bSelected;
	}
	
	return *this;
}

CMyArchive	&CMyArchive::operator<<(const vector<MetaGraph> &vmg)
{
	if(!m_fStream.is_open())return *this;
	
	m_fStream<<vmg.size()<<" ";
	for(size_t i=0; i<vmg.size(); ++i)
	{
		(*this)<<vmg[i].nCode;
		switch(vmg[i].nCode)
		{
		case 0:
			(*this)<<vmg[i].mtLine.x1<<vmg[i].mtLine.x2<<vmg[i].mtLine.y1<<vmg[i].mtLine.y2<<vmg[i].mtLine.bInf<<vmg[i].mtLine.endAxis;
			break;
		case 1:
			(*this)<<vmg[i].mtRect.left<<vmg[i].mtRect.top<<vmg[i].mtRect.right<<vmg[i].mtRect.bottom;
			break;
		case 2:
			(*this)<<vmg[i].mtEllipse.ctx<<vmg[i].mtEllipse.cty<<vmg[i].mtEllipse.a<<vmg[i].mtEllipse.b;
			break;
		case 3:
			(*this)<<vmg[i].mtCircle.ctx<<vmg[i].mtCircle.cty<<vmg[i].mtCircle.radius<<vmg[i].mtCircle.xdir;
			break;
		}
		(*this)<<vmg[i].nLineStyle<<vmg[i].nLineWidth<<vmg[i].crLineColor\
			<<vmg[i].bFill<<vmg[i].crFillColor<<vmg[i].nFillAlpha<<vmg[i].bVisible<<vmg[i].bLighted<<vmg[i].bSelected;
	}
	
	return *this;
}

CMyArchive	&CMyArchive::operator>>(vector<AxisSegColors> &vpc)
{
	if(!m_fStream.is_open())return *this;
	
	int cnt;
	m_fStream>>cnt;
	if(cnt<0 || cnt>(1<<24)){ m_fStream.setstate(std::ios::failbit); cnt=0; } // [FIX FE7]
	if(cnt>=0)vpc.resize(cnt);
	
	for(int i=0; i<cnt; ++i)
	{
		(*this)>>vpc[i].nTicks>>vpc[i].color;
	}
	
	return *this;
}

CMyArchive	&CMyArchive::operator<<(const vector<AxisSegColors> &vpc)
{
	if(!m_fStream.is_open())return *this;
	
	m_fStream<<vpc.size()<<" ";
	for(size_t i=0; i<vpc.size(); ++i)
	{
		(*this)<<vpc[i].nTicks<<vpc[i].color;
	}
	
	return *this;
}

CMyArchive	&CMyArchive::operator>>(vector<TrendPoint> &vpc)
{
	if(!m_fStream.is_open())return *this;
	
	int cnt;
	m_fStream>>cnt;
	if(cnt<0 || cnt>(1<<24)){ m_fStream.setstate(std::ios::failbit); cnt=0; } // [FIX FE7]
	if(cnt>=0)vpc.resize(cnt);
	
	for(int i=0; i<cnt; ++i)
	{
		(*this)>>vpc[i].strTime>>vpc[i].vfData;
	}
	
	return *this;
}

CMyArchive	&CMyArchive::operator<<(const vector<TrendPoint> &vpc)
{
	if(!m_fStream.is_open())return *this;
	
	m_fStream<<vpc.size()<<" ";
	for(size_t i=0; i<vpc.size(); ++i)
	{
		(*this)<<vpc[i].strTime<<vpc[i].vfData;
	}
	
	return *this;
}

CMyArchive	&CMyArchive::operator>>(vector<BoxNode*> &vpc)
{
	if(!m_fStream.is_open())return *this;
	
	int cnt;
	m_fStream>>cnt;
	if(cnt<0 || cnt>(1<<24)){ m_fStream.setstate(std::ios::failbit); cnt=0; } // [FIX FE7]
	if(cnt>=0)vpc.resize(cnt);
	
	for(int i=0; i<cnt; ++i)
	{
		(*this)>>vpc[i]->fPosVal>>vpc[i]->fShowVal>>vpc[i]->fMid>>vpc[i]->fQ1>>vpc[i]->fQ3>>vpc[i]->fLowerEdge>>vpc[i]->fUpperEdge\
			>>vpc[i]->vVals>>vpc[i]->nWidth>>vpc[i]->bFill>>vpc[i]->crFill>>vpc[i]->crLine>>vpc[i]->crCtLine>>vpc[i]->nLineSize>>vpc[i]->nCtLineSize>>vpc[i]->bEndLine;
	}
	
	return *this;
}

CMyArchive	&CMyArchive::operator<<(const vector<BoxNode*> &vpc)
{
	if(!m_fStream.is_open())return *this;
	
	m_fStream<<vpc.size()<<" ";
	for(size_t i=0; i<vpc.size(); ++i)
	{
		(*this)<<vpc[i]->fPosVal<<vpc[i]->fShowVal<<vpc[i]->fMid<<vpc[i]->fQ1<<vpc[i]->fQ3<<vpc[i]->fLowerEdge<<vpc[i]->fUpperEdge\
			<<vpc[i]->vVals<<vpc[i]->nWidth<<vpc[i]->bFill<<vpc[i]->crFill<<vpc[i]->crLine<<vpc[i]->crCtLine<<vpc[i]->nLineSize<<vpc[i]->nCtLineSize<<vpc[i]->bEndLine;
	}
	
	return *this;
}
