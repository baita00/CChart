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

#include "SplitPlot.h"

using namespace NsCChart;

CSplitPlotBase::CSplitPlotBase()
{
	SetDefaults();
}

CSplitPlotBase::~CSplitPlotBase()
{

}

void	CSplitPlotBase::SetDefaults()
{
	m_bSingleMode = false;
	m_nTopIndex = -1;
}

void	CSplitPlotBase::CopySettings(const CSplitPlotBase *src)
{
	DECLARE_MEMBER_SET(SplitMode, n);
	DECLARE_MEMBER_SET(Rows, n);
	DECLARE_MEMBER_SET(Cols, n);
	
	DECLARE_MEMBER_SET(RowSpliter, vn);
	DECLARE_MEMBER_SET(ColSpliter, vn);
	DECLARE_MEMBER_SET(RowOffset, vn);
	DECLARE_MEMBER_SET(ColOffset, vn);
	DECLARE_MEMBER_SET(RowRatio, vf);
	DECLARE_MEMBER_SET(ColRatio, vf);
	
	DECLARE_MEMBER_SET(DragRowSpliter, b);
	DECLARE_MEMBER_SET(DragColSpliter, b);
	
	DECLARE_MEMBER_SET(DragMode, b);
	DECLARE_MEMBER_SET(SingleMode, b);
}

void	CSplitPlotBase::CopyAll(const CSplitPlotBase *src)
{
	CopySettings(src);
}

void	CSplitPlotBase::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForSplitPlotBase);

	DECLARE_SERIAL_MEMBER(SplitMode, n);
	DECLARE_SERIAL_MEMBER(Rows, n);
	DECLARE_SERIAL_MEMBER(Cols, n);
	
	DECLARE_SERIAL_MEMBER(RowSpliter, vn);
	DECLARE_SERIAL_MEMBER(ColSpliter, vn);
	DECLARE_SERIAL_MEMBER(RowOffset, vn);
	DECLARE_SERIAL_MEMBER(ColOffset, vn);
	DECLARE_SERIAL_MEMBER(RowRatio, vf);
	DECLARE_SERIAL_MEMBER(ColRatio, vf);
	
	DECLARE_SERIAL_MEMBER(DragRowSpliter, b);
	DECLARE_SERIAL_MEMBER(DragColSpliter, b);
	
	DECLARE_SERIAL_MEMBER(DragMode, b);
	DECLARE_SERIAL_MEMBER(SingleMode, b);
}

int		CSplitPlotBase::GetPlotCount(int mode, int nRows, int nCols)
{
	switch(mode)
	{
	case kSplitNot:
		return 1;
	case kSplitNM:
		if(nRows<1)nRows=1;
		if(nCols<1)nCols=1;
		return nRows*nCols;
	case kSplit3L1R2:
	case kSplit3L2R1:
	case kSplit3T1B2:
	case kSplit3T2B1:
		return 3;
	default:
		return 1;
	}
}

int		CSplitPlotBase::GetPlotCount()
{
	return GetPlotCount(m_nSplitMode, m_nRows, m_nCols);
}

void	CSplitPlotBase::InitSpliters(const RECT &plotRect)
{
	int i;
	for( i=0; i<m_nCols+1; ++i)
	{
		//m_vnColSpliter[i] = plotRect.left + i * ( plotRect.right - plotRect.left )/m_nCols;
		m_vnColSpliter[i] = plotRect.left + Width(plotRect)*m_vfColRatio[i];
	}
	for( i=0; i<m_nRows+1; ++i)
	{
		//m_vnRowSpliter[i] = plotRect.top + i * ( plotRect.bottom - plotRect.top )/m_nRows;
		m_vnRowSpliter[i] = plotRect.top + Height(plotRect)*m_vfRowRatio[i];
	}
}

int		CSplitPlotBase::GetPlotIndex( POINT point )
{
	int i;
	
	RECT plotRect = GetLastPlotRect();
	if(!PtInRect(&plotRect, point))return -1;
	
	int iCol=-1,iRow=-1;
	
	for( i=0; i<m_nCols; ++i)
	{
		if( point.x >= m_vnColSpliter[i] && point.x < m_vnColSpliter[i+1] )
		{
			iCol = i;
			break;
		}
	}
	for( i=0; i<m_nRows; ++i)
	{
		if( point.y >= m_vnRowSpliter[i] && point.y < m_vnRowSpliter[i+1] )
		{
			iRow = i;
			break;
		}
	}
	if(iCol<0 || iRow<0)
	{
		return -1;
	}
	
	int idx;
	switch(m_nSplitMode)
	{
	case kSplitNot:
		return 0;
	case kSplitNM:
		return iRow * m_nCols + iCol;
	case kSplit3L2R1://(iR,iC),(0,0)=0,(0,1)=2,(1,0)=1,(1,1)=2
		idx = iRow + 2*iCol;
		if(idx==3)idx=2;
		return idx;
	case kSplit3L1R2://(iR,iC),(0,0)=0,(0,1)=1,(1,0)=0,(1,1)=2
		idx = iRow + iCol;
		if(iRow ==1 && iCol ==0 )idx=0;
		return idx;
	case kSplit3T2B1://(iR,iC),(0,0)=0,(0,1)=1,(1,0)=2,(1,1)=2
		idx = 2*iRow + iCol;
		if(idx==3)idx=2;
		return idx;
	case kSplit3T1B2://(iR,iC),(0,0)=0,(0,1)=0,(1,0)=1,(1,1)=2
		idx = iRow + iCol;
		if(iRow ==0 && iCol ==1 )idx=0;
		return idx;
	default:
		return -1;
	}
}

bool		CSplitPlotBase::HitRowSpliter(const POINT &point, int &index)
{
	for(int i=1; i<m_nRows; ++i)
	{
		if( abs(point.y - m_vnRowSpliter[i]) <= 2 )
		{
			index = i;
			return true;
		}
	}
	return false;
}

bool		CSplitPlotBase::HitColSpliter(const POINT &point, int &index)
{
	for(int i=1; i<m_nCols; ++i)
	{
		if( abs(point.x - m_vnColSpliter[i]) <= 2 )
		{
			index = i;
			return true;
		}
	}
	return false;
}

void	CSplitPlotBase::CalcColOffsets(const RECT &plotRect)
{
	RECT rect = plotRect;
	for( int i=1; i<m_nCols; ++i )
	{
		m_vnColOffset[i] = m_vnColSpliter[i] - 
			//( rect.left + i * ( rect.right - rect.left )/m_nCols );
			(rect.left + Width(rect)*m_vfColRatio[i]);
	}
}

void	CSplitPlotBase::CalcRowOffsets(const RECT &plotRect)
{
	RECT rect = plotRect;
	for( int i=1; i<m_nRows; ++i )
	{
		m_vnRowOffset[i] = m_vnRowSpliter[i] - 
			//( rect.top + i * ( rect.bottom - rect.top )/m_nRows );
			(rect.top + Height(rect)*m_vfRowRatio[i]);
	}
}

void	CSplitPlotBase::UseColOffsets()
{
	for( int i=1; i<m_nCols; ++i )
	{
		m_vnColSpliter[i] += m_vnColOffset[i];
	}
}

void	CSplitPlotBase::UseRowOffsets()
{
	for( int i=1; i<m_nRows; ++i )
	{
		m_vnRowSpliter[i] += m_vnRowOffset[i];
	}
}

void	CSplitPlotBase::SetRowRatio(double ratio, int index)
{
	if(index<=0 || index>=m_nRows)return;
	if(index>0)
	{
		if(ratio<=m_vfRowRatio[index-1])return;
	}
	if(index<m_nRows)
	{
		if(ratio>=m_vfRowRatio[index+1])return;
	}
	m_vfRowRatio[index] = ratio;
}

void	CSplitPlotBase::SetColRatio(double ratio, int index)
{
	if(index<=0 || index>=m_nCols)return;
	if(index>0)
	{
		if(ratio<=m_vfColRatio[index-1])return;
	}
	if(index<m_nCols)
	{
		if(ratio>=m_vfColRatio[index+1])return;
	}
	m_vfColRatio[index] = ratio;
}

RECT	CSplitPlotBase::GetSubPlotRect(const RECT &clientRect,int nIndex)
{
	int iRow,iCol;
	RECT rect={0,0,0,0};

	switch( m_nSplitMode )
	{
	case kSplitNot:
		rect = clientRect;
		break;
	case kSplitNM:
		iRow = nIndex / m_nCols;
		iCol = nIndex % m_nCols;
		if(iRow<0 || iRow>=m_nRows || iCol<0 || iCol>=m_nCols)return rect; //[FIX S5] guard: rect stays empty for out-of-range nIndex

		rect.top = m_vnRowSpliter[iRow];
		rect.bottom = m_vnRowSpliter[iRow+1];
		rect.left = m_vnColSpliter[iCol];
		rect.right = m_vnColSpliter[iCol+1];

		break;
	case kSplit3L2R1:
		switch(nIndex)
		{
		case 0:
			{
				RECT rt={m_vnColSpliter[0],m_vnRowSpliter[0],m_vnColSpliter[1],m_vnRowSpliter[1]};
				rect = rt;
			}
			break;
		case 1:
			{
				RECT rt={m_vnColSpliter[0],m_vnRowSpliter[1],m_vnColSpliter[1],m_vnRowSpliter[2]};
				rect = rt;
			}
			break;
		default:
			{
				RECT rt={m_vnColSpliter[1],m_vnRowSpliter[0],m_vnColSpliter[2],m_vnRowSpliter[2]};
				rect = rt;
			}
			break;
		}
		break;
	case kSplit3L1R2:
		switch(nIndex)
		{
		case 0:
			{
				RECT rt={m_vnColSpliter[0],m_vnRowSpliter[0],m_vnColSpliter[1],m_vnRowSpliter[2]};
				rect = rt;
			}
			break;
		case 1:
			{
				RECT rt={m_vnColSpliter[1],m_vnRowSpliter[0],m_vnColSpliter[2],m_vnRowSpliter[1]};
				rect = rt;
			}
			break;
		default:
			{
				RECT rt={m_vnColSpliter[1],m_vnRowSpliter[1],m_vnColSpliter[2],m_vnRowSpliter[2]};
				rect = rt;
			}
			break;
		}
		break;
	case kSplit3T2B1:
		switch(nIndex)
		{
		case 0:
			{
				RECT rt={m_vnColSpliter[0],m_vnRowSpliter[0],m_vnColSpliter[1],m_vnRowSpliter[1]};
				rect = rt;
			}
			break;
		case 1:
			{
				RECT rt={m_vnColSpliter[1],m_vnRowSpliter[0],m_vnColSpliter[2],m_vnRowSpliter[1]};
				rect = rt;
			}
			break;
		default:
			{
				RECT rt={m_vnColSpliter[0],m_vnRowSpliter[1],m_vnColSpliter[2],m_vnRowSpliter[2]};
				rect = rt;
			}
			break;
		}
		break;
	case kSplit3T1B2:
		switch(nIndex)
		{
		case 0:
			{
				RECT rt={m_vnColSpliter[0],m_vnRowSpliter[0],m_vnColSpliter[2],m_vnRowSpliter[1]};
				rect = rt;
			}
			break;
		case 1:
			{
				RECT rt={m_vnColSpliter[0],m_vnRowSpliter[1],m_vnColSpliter[1],m_vnRowSpliter[2]};
				rect = rt;
			}
			break;
		default:
			{
				RECT rt={m_vnColSpliter[1],m_vnRowSpliter[1],m_vnColSpliter[2],m_vnRowSpliter[2]};
				rect = rt;
			}
			break;
		}
		break;
	default:
		rect = clientRect;
		break;
	}
	return rect;
}
