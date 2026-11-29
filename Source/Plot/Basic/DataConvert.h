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

Declare_Namespace_CChart

template <class PlotImplT>
class	CDataConvert
{
public:
	void		DataToLP( double *data, LPPOINT point );
	void		LPToData( LPPOINT point, double *data );
	void		DataToLPX( double *pX, long *pPtx, int nCnt );
	void		LPToDataX( long *pPtx, double *pX, int nCnt );
	void		DataToLPY( double *pY, long *pPty, int nCnt );
	void		LPToDataY( long *pPty, double *pY, int nCnt );
	void		DataToLPX( double X, long &Ptx );
	void		LPToDataX( long Ptx, double &X );
	void		DataToLPY( double Y, long &Pty );
	void		LPToDataY( long Pty, double &Y );
	void		GetMouseData( HWND hWnd, double *data );
};

// The default functions do nothing to the passed things
template <class PlotImplT>
void	CDataConvert<PlotImplT>::DataToLP( double *data, LPPOINT point )
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);

	RECT		plotRect;
	double		xRange[2], yRange[2];
	double		scaleX, scaleY;

	if( point == NULL ) return;

	plotRect = pT->GetLastPlotRect();

	pT->GetRange( xRange, yRange );

	scaleX = (xRange[1] - xRange[0] ) / abs(plotRect.right - plotRect.left);
	scaleY = (yRange[1] - yRange[0] ) / abs(plotRect.bottom - plotRect.top);

	if( scaleX == 0. || scaleY == 0. ) return;

	point->x = GetPlotCord(data[0], plotRect, xRange, pT->IsXOpposite(), true, 1.0/scaleX);
	point->y = GetPlotCord(data[1], plotRect, yRange, pT->IsYOpposite(), false, 1.0/scaleY);
}

template <class PlotImplT>
void	CDataConvert<PlotImplT>::LPToData( LPPOINT point, double *data )
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);

	RECT		plotRect;
	double		xRange[2], yRange[2];
	double		scaleX, scaleY;
	
	if( point == NULL ) return;

	plotRect = pT->GetLastPlotRect( );

	pT->GetRange( xRange, yRange );

	scaleX = (xRange[1] - xRange[0] ) / abs(plotRect.right - plotRect.left);
	scaleY = (yRange[1] - yRange[0] ) / abs(plotRect.bottom - plotRect.top);

	if( scaleX == 0. || scaleY == 0. ) return;

	data[0] = GetPlotValue(point->x, plotRect, xRange, pT->IsXOpposite(), true, 1.0/scaleX);
	data[1] = GetPlotValue(point->y, plotRect, yRange, pT->IsYOpposite(), false, 1.0/scaleY);
}

template <class PlotImplT>
void	CDataConvert<PlotImplT>::DataToLPX( double *pX, long *pPtx, int nCnt)
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);

	RECT		plotRect;
	double		xRange[2];
	double		scaleX;
	
	if( pX == NULL ) return;
	
	plotRect = pT->GetLastPlotRect();
	
	pT->GetXRange( xRange );
	
	scaleX = (xRange[1] - xRange[0] ) / abs(plotRect.right - plotRect.left);
	
	if( scaleX == 0.) return;
	
	for(int i=0; i<nCnt; ++i)
	{
		pPtx[i] = GetPlotCord(pX[i], plotRect, xRange, pT->IsXOpposite(), true, 1.0/scaleX);
	}	
}

template <class PlotImplT>
void	CDataConvert<PlotImplT>::LPToDataX( long *pPtx, double *pX, int nCnt)
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);

	RECT		plotRect;
	double		xRange[2];
	double		scaleX;
	
	if( pPtx == NULL ) return;
	
	plotRect = pT->GetLastPlotRect( );
	
	pT->GetXRange( xRange );
	
	scaleX = (xRange[1] - xRange[0] ) / abs(plotRect.right - plotRect.left);
	
	if( scaleX == 0. ) return;
	
	for(int i=0; i<nCnt; ++i)
	{
		pX[i] = GetPlotValue(pPtx[i], plotRect, xRange, pT->IsXOpposite(), true, 1.0/scaleX);
	}
	
}

template <class PlotImplT>
void	CDataConvert<PlotImplT>::DataToLPY( double *pY, long *pPty, int nCnt)
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);

	RECT		plotRect;
	double		yRange[2];
	double		scaleY;
	
	if( pY == NULL ) return;
	
	plotRect = pT->GetLastPlotRect();
	
	pT->GetYRange( yRange );
	
	scaleY = (yRange[1] - yRange[0] ) / abs(plotRect.bottom - plotRect.top);
	
	if( scaleY == 0. ) return;
	
	for(int i=0; i<nCnt; ++i)
	{
		pPty[i] = GetPlotCord(pY[i], plotRect, yRange, pT->IsYOpposite(), false, 1.0/scaleY);
	}
	
}

template <class PlotImplT>
void	CDataConvert<PlotImplT>::LPToDataY( long *pPty, double *pY, int nCnt)
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);

	RECT		plotRect;
	double		yRange[2];
	double		scaleY;
	
	if( pPty == NULL ) return;
	
	plotRect = pT->GetLastPlotRect( );
	
	pT->GetYRange( yRange );
	
	scaleY = (yRange[1] - yRange[0] ) / abs(plotRect.bottom - plotRect.top);
	
	if( scaleY == 0. ) return;
	
	for(int i=0; i<nCnt; ++i)
	{
		pY[i] = GetPlotValue(pPty[i], plotRect, yRange, pT->IsYOpposite(), false, 1.0/scaleY);
	}	
}

template <class PlotImplT>
void	CDataConvert<PlotImplT>::DataToLPX( double X, long &Ptx)
{
	DataToLPX(&X, &Ptx, 1);
}

template <class PlotImplT>
void	CDataConvert<PlotImplT>::LPToDataX( long Ptx, double &X)
{
	LPToDataX(&Ptx, &X, 1);
}

template <class PlotImplT>
void	CDataConvert<PlotImplT>::DataToLPY( double Y, long &Pty)
{
	DataToLPY(&Y, &Pty, 1);
}

template <class PlotImplT>
void	CDataConvert<PlotImplT>::LPToDataY( long Pty, double &Y)
{
	LPToDataY(&Pty, &Y, 1);
}

template <class PlotImplT>
void	CDataConvert<PlotImplT>::GetMouseData( HWND hWnd, double *data )
{
	PlotImplT* pT = static_cast<PlotImplT*>(this);

	POINT point;
	RECT plotRect = pT->GetLastPlotRect();
	
	GetCursorPos(&point);
	ScreenToClient(hWnd, &point);
	
	if(!PtInRect(&plotRect, point))return;
	
	LPToData(&point, data);
}

Declare_Namespace_End