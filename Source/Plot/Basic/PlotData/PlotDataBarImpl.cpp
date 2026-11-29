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

#include "../MyGdiPlus.h"
#include "../MyDeclares.h"
#include "PlotDataBarImpl.h"
#include "PlotData.h"
#include <vector>

Declare_Namespace_CChart

void	MyDrawErrorBar(HDC hDC, POINT *pPoints, CPlotDataBar *pPlot, double barSize, void *pvData, COLORREF crData, int nDatas)
{
	Graphics graph(hDC);
	graph.SetSmoothingMode(SmoothingModeHighQuality);

	int linecolor;
	if(pPlot->IsDataBarSameColor())
	{
		linecolor = crData;
	}
	else
	{
		linecolor = pPlot->GetDataBarLineColor();
	}

	MyVData2D	*mypvData = (MyVData2D	*)pvData;

	
	Color cr(pPlot->GetDataBarAlpha(), GetRValue(linecolor), GetGValue(linecolor), GetBValue(linecolor));
	Pen pen(cr, (Gdiplus::REAL)barSize);
	pen.SetDashStyle((enum Gdiplus::DashStyle)pPlot->GetDataBarLineStyle());
	
	int j;

	if( (pPlot->GetDataBarBase() == kDataBarBaseHBaseline || pPlot->GetDataBarBase() == kDataBarBaseVBaseline) && pPlot->IsDataBarBiColor() )
	{
		if(!pPlot->IsDataBarSameColor())
		{
			linecolor = pPlot->GetDataBarLineColor2();
			cr = Color::MakeARGB(pPlot->GetDataBarAlpha(), GetRValue(linecolor), GetGValue(linecolor), GetBValue(linecolor));
		}
		Pen pen2(cr, (Gdiplus::REAL)barSize);
		pen2.SetDashStyle((enum Gdiplus::DashStyle)pPlot->GetDataBarLineStyle());
		
		Pen *pn;
		for(j=0; j<nDatas; ++j)
		{
			//if( ((pPlot->GetDataBarBase() == kDataBarBaseHZero)?(*mypvData)[j].val[1]:(*mypvData)[j].val[0])>=0.0 )
			if(pPlot->BarsDivide(j))
			{
				pn=&pen;
			}
			else
			{
				pn=&pen2;
			}
			graph.DrawLine(pn, *(Point*)&(pPoints[2*j]), *(Point*)&(pPoints[2*j+1]));
		}
	}
	else
	{
		for(j=0; j<nDatas; ++j)
		{
			graph.DrawLine(&pen, *(Point*)&(pPoints[2*j]), *(Point*)&(pPoints[2*j+1]));
		}
	}
}

Declare_Namespace_End