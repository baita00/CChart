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

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// This header file redefined all the plotting classes in CChart library
// classes named CxxImpl is redefined as xxChart
// "I" followed means message interaction

namespace NsCChart{

typedef	CPlotImpl Chart;

typedef CXYPlotImpl XYChart;
typedef CXYPlotImplI XYChartI;


typedef CFixAxisPlotImpl FixAxisChart;
typedef CFixAxisPlotImplI FixAxisChartI;




typedef CXY3DPlotImpl XY3DChart;
typedef CXY3DPlotImplI XY3DChartI;

typedef CWaterfallPlotImpl WaterfallChart;
typedef CWaterfallPlotImplI WaterfallChartI;

typedef CSplitPlotImpl<CXYPlotImplI> SplitChart;
typedef CSplitPlotImplI<CXYPlotImplI> SplitChartI;

typedef CMultiPlotImpl MultiChart;
typedef CMultiPlotImplI MultiChartI;

typedef CShareXPlotImpl ShareXChart;
typedef CShareXPlotImplI ShareXChartI;

typedef CLRPlotImpl LRChart;
typedef CLRPlotImplI LRChartI;


typedef CCloudPlotImpl	CloudChart;
typedef CCloudPlotImplI CloudChartI;

typedef CCloudPlotImpl ContourMapChart;
typedef CCloudPlotImplI ContourMapChartI;

typedef CContourLinePlotImpl	ContourLineChart;
typedef CContourLinePlotImplI	ContourLineChartI;

typedef CContourPlotImpl	ContourChart;
typedef CContourPlotImplI	ContourChartI;

typedef	CHeatPlotImpl		HeatChart;
typedef	CHeatPlotImplI		HeatChartI;




typedef	CPiePlotImpl	PieChart;
typedef CPiePlotImplI	PieChartI;

typedef	CRingPlotImpl	RingChart;
typedef CRingPlotImplI	RingChartI;

typedef CStemPlotImpl StemChart;
typedef CStemPlotImplI StemChartI;

typedef	StemChart BarChart;
typedef StemChartI BarChartI;

typedef CLayeredPlotImpl LayeredChart;
typedef CLayeredPlotImplI LayeredChartI;




////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
}