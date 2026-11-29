#include "HeatPlot.h"
#include "../../Basic/PlotUtility.h"
#include <memory.h>

using namespace NsCChart;

CHeatPlot::CHeatPlot() : m_pHeatData(0)
{
	SetDefaults();
}

CHeatPlot::~CHeatPlot()
{
	FreeBuf();
}

void	CHeatPlot::SetDefaults()
{
	m_nHeatWidth = 0;
	m_nHeatHeight = 0;

	m_bRightAxisAsLegend = true;
	m_bTopAxisAsLegend = false;
	m_bLeftAxisAsLegend = false;
	m_bBottomAxisAsLegend = false;
}

void	CHeatPlot::CopySettings(const CHeatPlot *src)
{
//	double	*m_pHeatData;
	DECLARE_MEMBER_SET(HeatWidth, n);
	DECLARE_MEMBER_SET(HeatHeight, n);
	
	DECLARE_MEMBER_SET(LeftAxisAsLegend, b);
	DECLARE_MEMBER_SET(RightAxisAsLegend, b);
	DECLARE_MEMBER_SET(BottomAxisAsLegend, b);
	DECLARE_MEMBER_SET(TopAxisAsLegend, b);
}

void	CHeatPlot::CopyAll(const CHeatPlot *src)
{
	CopySettings(src);
	if(src == this)return; //[FIX H17] self copy: AllocBuf frees the shared buffer, memcpy would read freed memory
	AllocBuf();
	if(!m_pHeatData || !src->m_pHeatData || m_nHeatWidth<=0 || m_nHeatHeight<=0)return; //[FIX H17] nothing to copy
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
	memcpy_s(m_pHeatData, (size_t)m_nHeatWidth*m_nHeatHeight*sizeof(double), src->m_pHeatData, (size_t)m_nHeatWidth*m_nHeatHeight*sizeof(double)); //[FIX H18] 64-bit size
#else
	memcpy(m_pHeatData, src->m_pHeatData, (size_t)m_nHeatWidth*m_nHeatHeight*sizeof(double)); //[FIX H18] 64-bit size
#endif
}

void	CHeatPlot::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForHeatPlot);

	DECLARE_SERIAL_MEMBER(HeatWidth, n);
	DECLARE_SERIAL_MEMBER(HeatHeight, n);
	
	DECLARE_SERIAL_MEMBER(LeftAxisAsLegend, b);
	DECLARE_SERIAL_MEMBER(RightAxisAsLegend, b);
	DECLARE_SERIAL_MEMBER(BottomAxisAsLegend, b);
	DECLARE_SERIAL_MEMBER(TopAxisAsLegend, b);
}

void	CHeatPlot::AllocBuf(int width, int height)
{
	if(width<=0 || height<=0)return;
	if((size_t)width*(size_t)height > (size_t)0x7fffffff)return; //[FIX H18] element count must stay within int range

	m_nHeatWidth = width;
	m_nHeatHeight = height;

	AllocBuf();
	if(m_bAutoMapRange)SetMapRangeSet(false); //[FIX H16] new data invalidates the auto map range
}

void	CHeatPlot::AllocBuf()
{
	if(m_nHeatWidth<=0 || m_nHeatHeight<=0)return;

	FreeBuf();
	m_pHeatData = new double[(size_t)m_nHeatWidth*(size_t)m_nHeatHeight]; //[FIX H18] 64-bit count
}

void	CHeatPlot::FreeBuf()
{
	if(m_pHeatData)
	{
		delete []m_pHeatData;
		m_pHeatData = 0;
	}
}

void	CHeatPlot::GetRowData(int iRow, double *pData)
{
	if(!CheckRowIndex(iRow) || !pData || !m_pHeatData)return;
#if	defined(_MSC_VER) && (_MSC_VER>=1300)	
	memcpy_s(pData, m_nHeatWidth*sizeof(double), m_pHeatData + (size_t)iRow*m_nHeatWidth, m_nHeatWidth*sizeof(double)); //[FIX H18] 64-bit index
#else
	memcpy(pData, m_pHeatData + (size_t)iRow*m_nHeatWidth, m_nHeatWidth*sizeof(double)); //[FIX H18] 64-bit index
#endif
}

void	CHeatPlot::SetRowData(int iRow, double *pData)
{
	if(!CheckRowIndex(iRow) || !pData || !m_pHeatData)return;
	//[FIX H16] data change invalidates the auto map range (manual range is kept)
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
	memcpy_s(m_pHeatData + (size_t)iRow*m_nHeatWidth, m_nHeatWidth*sizeof(double), pData, m_nHeatWidth*sizeof(double)); //[FIX H18] 64-bit index
#else
	memcpy(m_pHeatData + (size_t)iRow*m_nHeatWidth, pData, m_nHeatWidth*sizeof(double)); //[FIX H18] 64-bit index
#endif
	if(m_bAutoMapRange)SetMapRangeSet(false); //[FIX H16]
}

void	CHeatPlot::GetColData(int iCol, double *pData)
{
	if(!CheckColIndex(iCol) || !pData || !m_pHeatData)return;
	for(int i=0; i<m_nHeatHeight; ++i)
	{
		pData[i] = m_pHeatData[(size_t)i*m_nHeatWidth + iCol]; //[FIX H18] 64-bit index
	}
}

void	CHeatPlot::SetColData(int iCol, double *pData)
{
	if(!CheckColIndex(iCol) || !pData || !m_pHeatData)return;
	//[FIX H16] data change invalidates the auto map range (manual range is kept)
	for(int i=0; i<m_nHeatHeight; ++i)
	{
		m_pHeatData[(size_t)i*m_nHeatWidth + iCol] = pData[i]; //[FIX H18] 64-bit index
	}
	if(m_bAutoMapRange)SetMapRangeSet(false); //[FIX H16]
}

void	CHeatPlot::CalcMapRange()
{
	double rng[2];
	GetArrRange(m_pHeatData, m_nHeatWidth*m_nHeatHeight, rng[0], rng[1]);

	double optRange[2];
	int optMajorTicks, optMinorTicks;
	GetOptimalRange( rng, optRange, &optMajorTicks, &optMinorTicks, false, true, true, false, false, false);
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
	memcpy_s(m_pfMapRange, 2*sizeof(double), optRange, 2*sizeof(double));
	memcpy_s(m_pfMapRange+2, 2*sizeof(double), rng, 2*sizeof(double));
#else
	memcpy(m_pfMapRange, optRange, 2*sizeof(double));
	memcpy(m_pfMapRange+2, rng, 2*sizeof(double));
#endif
}
