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

#include "DataSetImpl.h"
#include "Global.h"
#include "../Accessary/grid_lib/grid_lib.h"
using namespace NsCChart;
using namespace NsMyGrid;

namespace NsCChart{

	void		MyShowDataInGrid(HWND hWndParent, vector<CPlotDataImpl<DataPoint2D>*> vpPlotData, tstring title, int maxpoints)
	{
		POINT lt={0, 0};
		if(IsWindow(hWndParent))
		{
			ClientToScreen(hWndParent, &lt);
		}
		
		HWND	hWndGrid = CreateGrid(hWndParent, CGlobal::MyGetModuleHandle(), WS_OVERLAPPEDWINDOW, lt.x, lt.y, CW_USEDEFAULT, 500);
		if(!IsWindow(hWndGrid))
		{
			CGlobal::SetLastError(_TEXT("Invalid hwnd."));
			return;
		}
		
		SetWindowText(hWndGrid, title.c_str());
		
		CGrid *pGrid = GetGrid(hWndGrid);
		
 		int datasetcount = (int)vpPlotData.size();
	// 	int maxpoints = pT->GetMaxPlotDataLength();
 		int npoints;
		
		CellID cid;
		
		pGrid->SetRows(maxpoints+1);
		pGrid->SetCols(2*datasetcount+1);
		//	pGrid->SetFixRowCount(2);
		
		for(int i=0; i<datasetcount; ++i)
		{
			npoints = vpPlotData[i]->GetDataCount();//pT->GetAbsPlotData(i)->GetDataCount();
			for(int j=0; j<npoints; ++j)
			{
				cid.x = 2*i+1;
				cid.y = j+1;
				pGrid->SetCellDouble(cid, vpPlotData[i]->GetData()[j].val[0]);//pT->GetAbsData(i)[j].val[0]);
				cid.x = 2*i+2;
				cid.y = j+1;
				pGrid->SetCellDouble(cid, vpPlotData[i]->GetData()[j].val[1]);
			}
		}
		
		SendMessage(hWndGrid, WM_SETICON, ICON_BIG, (WPARAM)LoadIcon(CGlobal::MyGetModuleHandle(), LPCTSTR(IDI_ICON_GRID_LIB)));
		ShowWindow(hWndGrid, SW_SHOW);
	}

	void		MyShowDataInGrid2(HWND hWndParent, CPlotDataImpl<DataPoint2D> *plotdata, tstring title)
	{
		POINT lt={0, 0};
		if(IsWindow(hWndParent))
		{
			ClientToScreen(hWndParent, &lt);
		}
		HWND	hWndGrid = CreateGrid(hWndParent, CGlobal::MyGetModuleHandle(), WS_OVERLAPPEDWINDOW, lt.x, lt.y, CW_USEDEFAULT, 500);
		if(!IsWindow(hWndGrid))
		{
			CGlobal::SetLastError(_TEXT("invalid hwnd."));
			return;
		}
		
		SetWindowText(hWndGrid, title.c_str());
		
		CGrid *pGrid = GetGrid(hWndGrid);
		
	//	int datasetcount = GetPlotDataCount();
		int npoints;
		
		int j;
		CellID cid;
		
		npoints = (int)plotdata->GetData().size();
		pGrid->SetRows(npoints+1);
		if(plotdata->IsPointCommentExist())
			pGrid->SetCols(4);
		else
			pGrid->SetCols(3);
		//	pGrid->SetFixRowCount(2);
		
		for(j=0; j<npoints; ++j)
		{
			cid.x = 1;
			cid.y = j+1;
			pGrid->SetCellDouble(cid, plotdata->GetData()[j].val[0]);
			cid.x = 2;
			cid.y = j+1;
			pGrid->SetCellDouble(cid, plotdata->GetData()[j].val[1]);
		}
		if(plotdata->IsPointCommentExist())
		{
			for(j=0; j<(int)plotdata->GetPointComments().size(); ++j)
			{
				int np = plotdata->GetPointComments()[j].nIndex;
				if(np>=0 && np<(int)plotdata->GetData().size())
				{
					cid.x = 3;
					cid.y = np+1;
					pGrid->SetCellText(cid, (TCHAR *)plotdata->GetPointComments()[j].strComment.c_str());
				}
			}
		}
		
		SendMessage(hWndGrid, WM_SETICON, ICON_BIG, (WPARAM)LoadIcon(CGlobal::MyGetModuleHandle(), LPCTSTR(IDI_ICON_GRID_LIB)));
		ShowWindow(hWndGrid, SW_SHOW);
	}
}