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

#include "VectorExport.h" /* [FIX VE] */
#include "Chart.h"
#include "../PlotHeaders.h"
#include "../Basic/Renderring/RenderBackend.h"	/* [FIX P2-1] */
#include "../Basic/Renderring/RenderFrameBuffer.h"	/* [FIX S1-1] */
#include "../Basic/Renderring/D3D11Host.h"	/* [FIX S2-2] */

#include <windowsx.h>
#include <commctrl.h>
#include <list>

#include "mmsystem.h"  //head file
#pragma comment(lib,"winmm")  //lib file

using namespace NsCChart;

#define WM_MOUSEWHEEL 0x020A
#define WHEEL_DELTA                     120
#define GET_WHEEL_DELTA_WPARAM(wParam)  ((short)HIWORD(wParam))
#define GET_KEYSTATE_WPARAM(wParam)     (LOWORD(wParam))

///////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////


#define PrefixT(A) (\
	(m_pPara->nType==kTypeXY)?A (CXYPlotImplI *)(m_pPara->pPlot):(\
	(m_pPara->nType==kTypePie)?A (CPiePlotImplI *)(m_pPara->pPlot):(\
	(m_pPara->nType==kTypeStem)?A (CStemPlotImplI *)(m_pPara->pPlot):(\
	(m_pPara->nType==kTypeOscillo)?A (CFixAxisPlotImplI *)(m_pPara->pPlot):(\
	(m_pPara->nType==kTypeContourLine)?A (CContourLinePlotImplI *)(m_pPara->pPlot):(\
	(m_pPara->nType==kTypeContourMap)?A (CCloudPlotImplI *)(m_pPara->pPlot):(\
	(m_pPara->nType==kTypeContour)?A (CContourPlotImplI *)(m_pPara->pPlot):(\
	(m_pPara->nType==kTypeHeatMap)?A (CHeatPlotImplI *)(m_pPara->pPlot):(\
	(m_pPara->nType==kTypeXY3D)?A (CXY3DPlotImplI *)(m_pPara->pPlot):(\
	(m_pPara->nType==kTypeSplit)?A (CSplitPlotImplI<CXYPlotImplI> *)(m_pPara->pPlot):(\
	(m_pPara->nType==kTypeShareX)?A (CShareXPlotImplI *)(m_pPara->pPlot):(\
	(m_pPara->nType==kTypeLayered)?A (CLayeredPlotImplI *)(m_pPara->pPlot):(\
	(m_pPara->nType==kType3DLine)?A (CTDLinePlotImplI *)(m_pPara->pPlot):(\
	(m_pPara->nType==kType3DSurface)?A (CTDSurfacePlotImplI *)(m_pPara->pPlot):\
(void)0\
	))))))))))))))

#define SuffixT_S(A) (\
	(m_pPara->nType==kTypeXY)?((CXYPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypePie)?((CPiePlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeStem)?((CStemPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeOscillo)?((CFixAxisPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeContourLine)?((CContourLinePlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeContourMap)?((CCloudPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeContour)?((CContourPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeHeatMap)?((CHeatPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeXY3D)?((CXY3DPlotImplI *)m_pPara->pPlot)A:\
(std::decay_t<decltype( ((CXYPlotImplI *)m_pPara->pPlot) A )>)0\
	)))))))))

#define SuffixT_S_NOCloudHeat(A) (\
	(m_pPara->nType==kTypeXY)?((CXYPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypePie)?((CPiePlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeStem)?((CStemPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeOscillo)?((CFixAxisPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeContourLine)?((CContourLinePlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeContour)?((CContourPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeXY3D)?((CXY3DPlotImplI *)m_pPara->pPlot)A:\
(std::decay_t<decltype( ((CXYPlotImplI *)m_pPara->pPlot) A )>)0\
	)))))))

#define SuffixT_S_NF(A) (\
	(m_pPara->nType==kTypeXY)?((CXYPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypePie)?((CPiePlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeStem)?((CStemPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeOscillo)?((CFixAxisPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeXY3D)?((CXY3DPlotImplI *)m_pPara->pPlot)A:\
(std::decay_t<decltype( ((CXYPlotImplI *)m_pPara->pPlot) A )>)0\
	)))))

#define SuffixT_S_Def(A, D) (\
	(m_pPara->nType==kTypeXY)?((CXYPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypePie)?((CPiePlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeStem)?((CStemPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeOscillo)?((CFixAxisPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeContourLine)?((CContourLinePlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeContourMap)?((CCloudPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeContour)?((CContourPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeHeatMap)?((CHeatPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeXY3D)?((CXY3DPlotImplI *)m_pPara->pPlot)A:\
	D\
	)))))))))

#define SuffixT_S_Def(A, D) (\
	(m_pPara->nType==kTypeXY)?((CXYPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypePie)?((CPiePlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeStem)?((CStemPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeOscillo)?((CFixAxisPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeContourLine)?((CContourLinePlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeContourMap)?((CCloudPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeContour)?((CContourPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeHeatMap)?((CHeatPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeXY3D)?((CXY3DPlotImplI *)m_pPara->pPlot)A:\
	D\
	)))))))))

#define SuffixT_S_NF(A) (\
	(m_pPara->nType==kTypeXY)?((CXYPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypePie)?((CPiePlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeStem)?((CStemPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeOscillo)?((CFixAxisPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeXY3D)?((CXY3DPlotImplI *)m_pPara->pPlot)A:\
(std::decay_t<decltype( ((CXYPlotImplI *)m_pPara->pPlot) A )>)0\
	)))))

#define SuffixT_S_NF_N3D(A) (\
	(m_pPara->nType==kTypeXY)?((CXYPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypePie)?((CPiePlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeStem)?((CStemPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeOscillo)?((CFixAxisPlotImplI *)m_pPara->pPlot)A:\
(std::decay_t<decltype( ((CXYPlotImplI *)m_pPara->pPlot) A )>)0\
	))))

#define SuffixT_S_L(A) (\
	(m_pPara->nType==kTypeXY)?((CXYPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeOscillo)?((CFixAxisPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeXY3D)?((CXY3DPlotImplI *)m_pPara->pPlot)A:\
(std::decay_t<decltype( ((CXYPlotImplI *)m_pPara->pPlot) A )>)0\
	)))
#define SuffixT_S_L_Def(A, D) (\
	(m_pPara->nType==kTypeXY)?((CXYPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeOscillo)?((CFixAxisPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeXY3D)?((CXY3DPlotImplI *)m_pPara->pPlot)A:\
	D\
	)))

#define SuffixT_S_F(A) (\
	(m_pPara->nType==kTypeContourLine)?((CContourLinePlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeContourMap)?((CCloudPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeContour)?((CContourPlotImplI *)m_pPara->pPlot)A:\
(std::decay_t<decltype( ((CContourLinePlotImplI *)m_pPara->pPlot) A )>)0\
	)))

#define SuffixT_S_H(A) (\
	(m_pPara->nType==kTypeHeatMap)?((CHeatPlotImplI *)m_pPara->pPlot)A:\
(std::decay_t<decltype( ((CHeatPlotImplI *)m_pPara->pPlot) A )>)0\
	)

#define SuffixT_S_FNL(A) (\
	(m_pPara->nType==kTypeContourMap)?((CCloudPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeContour)?((CContourPlotImplI *)m_pPara->pPlot)A:\
(std::decay_t<decltype( ((CCloudPlotImplI *)m_pPara->pPlot) A )>)0\
	))

#define SuffixT_M(A) (\
	(m_pPara->nType==kTypeSplit)?((CSplitPlotImplI<CXYPlotImplI> *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeShareX)?((CShareXPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeLayered)?((CLayeredPlotImplI *)m_pPara->pPlot)A:\
(std::decay_t<decltype( ((CSplitPlotImplI<CXYPlotImplI> *)m_pPara->pPlot) A )>)0\
	)))

#define SuffixT_M_Def(A, D) (\
	(m_pPara->nType==kTypeSplit)?((CSplitPlotImplI<CXYPlotImplI> *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeShareX)?((CShareXPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeLayered)?((CLayeredPlotImplI *)m_pPara->pPlot)A:\
	D\
	)))

#define SuffixT_A(A) (\
	(m_pPara->nType==kTypeXY)?((CXYPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypePie)?((CPiePlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeStem)?((CStemPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeOscillo)?((CFixAxisPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeContourLine)?((CContourLinePlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeContourMap)?((CCloudPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeContour)?((CContourPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeHeatMap)?((CHeatPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeSplit)?((CSplitPlotImplI<CXYPlotImplI> *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeShareX)?((CShareXPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeLayered)?((CLayeredPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeXY3D)?((CXY3DPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kType3DLine)?((CTDLinePlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kType3DSurface)?((CTDSurfacePlotImplI *)m_pPara->pPlot)A:\
(std::decay_t<decltype( ((CXYPlotImplI *)m_pPara->pPlot) A )>)0\
	))))))))))))))

#define SuffixT_A_NR3D(A) (\
	(m_pPara->nType==kTypeXY)?((CXYPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypePie)?((CPiePlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeStem)?((CStemPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeOscillo)?((CFixAxisPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeContourLine)?((CContourLinePlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeContourMap)?((CCloudPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeContour)?((CContourPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeHeatMap)?((CHeatPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeSplit)?((CSplitPlotImplI<CXYPlotImplI> *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeShareX)?((CShareXPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeLayered)?((CLayeredPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeXY3D)?((CXY3DPlotImplI *)m_pPara->pPlot)A:\
(std::decay_t<decltype( ((CXYPlotImplI *)m_pPara->pPlot) A )>)0\
	))))))))))))

#define SuffixT_A_NR3D_NCL_NSP(A) (\
	(m_pPara->nType==kTypeXY)?((CXYPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypePie)?((CPiePlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeStem)?((CStemPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeOscillo)?((CFixAxisPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeContourMap)?((CCloudPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeContour)?((CContourPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeHeatMap)?((CHeatPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeShareX)?((CShareXPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeLayered)?((CLayeredPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeXY3D)?((CXY3DPlotImplI *)m_pPara->pPlot)A:\
(std::decay_t<decltype( ((CXYPlotImplI *)m_pPara->pPlot) A )>)0\
	))))))))))

#define SuffixT_A_NF(A) (\
	(m_pPara->nType==kTypeXY)?((CXYPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypePie)?((CPiePlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeStem)?((CStemPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeOscillo)?((CFixAxisPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeSplit)?((CSplitPlotImplI<CXYPlotImplI> *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeShareX)?((CShareXPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeLayered)?((CLayeredPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeXY3D)?((CXY3DPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kType3DLine)?((CTDLinePlotImplI *)m_pPara->pPlot)A:\
(std::decay_t<decltype( ((CXYPlotImplI *)m_pPara->pPlot) A )>)0\
	)))))))))

#define SuffixT_A_NF_NR3D(A) (\
	(m_pPara->nType==kTypeXY)?((CXYPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypePie)?((CPiePlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeStem)?((CStemPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeOscillo)?((CFixAxisPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeSplit)?((CSplitPlotImplI<CXYPlotImplI> *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeShareX)?((CShareXPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeLayered)?((CLayeredPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeXY3D)?((CXY3DPlotImplI *)m_pPara->pPlot)A:\
(std::decay_t<decltype( ((CXYPlotImplI *)m_pPara->pPlot) A )>)0\
	))))))))

#define SuffixT_A_NS(A) (\
	(m_pPara->nType==kTypeXY)?((CXYPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypePie)?((CPiePlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeStem)?((CStemPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeOscillo)?((CFixAxisPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeContourLine)?((CContourLinePlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeContourMap)?((CCloudPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeContour)?((CContourPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeHeatMap)?((CHeatPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeShareX)?((CShareXPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeLayered)?((CLayeredPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeXY3D)?((CXY3DPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kType3DLine)?((CTDLinePlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kType3DSurface)?((CTDSurfacePlotImplI *)m_pPara->pPlot)A:\
(std::decay_t<decltype( ((CXYPlotImplI *)m_pPara->pPlot) A )>)0\
	)))))))))))))

#define SuffixT_A_NS_NF(A) (\
	(m_pPara->nType==kTypeXY)?((CXYPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypePie)?((CPiePlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeStem)?((CStemPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeOscillo)?((CFixAxisPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeShareX)?((CShareXPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeLayered)?((CLayeredPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeXY3D)?((CXY3DPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kType3DLine)?((CTDLinePlotImplI *)m_pPara->pPlot)A:\
(std::decay_t<decltype( ((CXYPlotImplI *)m_pPara->pPlot) A )>)0\
	))))))))

#define SuffixT_A_NS_NF_NR3D(A) (\
	(m_pPara->nType==kTypeXY)?((CXYPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypePie)?((CPiePlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeStem)?((CStemPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeOscillo)?((CFixAxisPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeShareX)?((CShareXPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeLayered)?((CLayeredPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeXY3D)?((CXY3DPlotImplI *)m_pPara->pPlot)A:\
(std::decay_t<decltype( ((CXYPlotImplI *)m_pPara->pPlot) A )>)0\
	)))))))

#define SuffixT_A_NS_NR3D(A) (\
	(m_pPara->nType==kTypeXY)?((CXYPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypePie)?((CPiePlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeStem)?((CStemPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeOscillo)?((CFixAxisPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeContourLine)?((CContourLinePlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeContourMap)?((CCloudPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeContour)?((CContourPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeHeatMap)?((CHeatPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeShareX)?((CShareXPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeLayered)?((CLayeredPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeXY3D)?((CXY3DPlotImplI *)m_pPara->pPlot)A:\
(std::decay_t<decltype( ((CXYPlotImplI *)m_pPara->pPlot) A )>)0\
	)))))))))))

#define SuffixT_A_Def(A, D) (\
	(m_pPara->nType==kTypeXY)?((CXYPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypePie)?((CPiePlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeStem)?((CStemPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeOscillo)?((CFixAxisPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeContourLine)?((CContourLinePlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeContourMap)?((CCloudPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeContour)?((CContourPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeHeatMap)?((CHeatPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeSplit)?((CSplitPlotImplI<CXYPlotImplI> *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeShareX)?((CShareXPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeLayered)?((CLayeredPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeXY3D)?((CXY3DPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kType3DLine)?((CTDLinePlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kType3DSurface)?((CTDSurfacePlotImplI *)m_pPara->pPlot)A:\
	D\
	))))))))))))))

#define SuffixT_A_NR3D_Def(A, D) (\
	(m_pPara->nType==kTypeXY)?((CXYPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypePie)?((CPiePlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeStem)?((CStemPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeOscillo)?((CFixAxisPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeContourLine)?((CContourLinePlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeContourMap)?((CCloudPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeContour)?((CContourPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeHeatMap)?((CHeatPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeSplit)?((CSplitPlotImplI<CXYPlotImplI> *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeShareX)?((CShareXPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeLayered)?((CLayeredPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeXY3D)?((CXY3DPlotImplI *)m_pPara->pPlot)A:\
	D\
	))))))))))))

#define SuffixT_3D(A) (\
	(m_pPara->nType==kTypeXY3D)?((CXY3DPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kType3DLine)?((CTDLinePlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kType3DSurface)?((CTDSurfacePlotImplI *)m_pPara->pPlot)A:\
(std::decay_t<decltype( ((CXY3DPlotImplI *)m_pPara->pPlot) A )>)0\
	)))

#define SuffixT_R3D(A) (\
	(m_pPara->nType==kType3DLine)?((CTDLinePlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kType3DSurface)?((CTDSurfacePlotImplI *)m_pPara->pPlot)A:\
(std::decay_t<decltype( ((CTDLinePlotImplI *)m_pPara->pPlot) A )>)0\
	))

#define SuffixT_R3D_F(A) (\
	(m_pPara->nType==kType3DSurface)?((CTDSurfacePlotImplI *)m_pPara->pPlot)A:\
(std::decay_t<decltype( ((CTDSurfacePlotImplI *)m_pPara->pPlot) A )>)0\
	)

#define SuffixT_R3D_L(A) (\
	(m_pPara->nType==kType3DLine)?((CTDLinePlotImplI *)m_pPara->pPlot)A:\
(std::decay_t<decltype( ((CTDLinePlotImplI *)m_pPara->pPlot) A )>)0\
	)

#define SuffixT_R3D_Def(A, D) (\
	(m_pPara->nType==kType3DLine)?((CTDLinePlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kType3DSurface)?((CTDSurfacePlotImplI *)m_pPara->pPlot)A:\
	D\
	))

#define SuffixT_F(A) (\
	(m_pPara->nType==kTypeContourLine)?((CContourLinePlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeContourMap)?((CCloudPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeContour)?((CContourPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kType3DSurface)?((CTDSurfacePlotImplI *)m_pPara->pPlot)A:\
(std::decay_t<decltype( ((CContourLinePlotImplI *)m_pPara->pPlot) A )>)0\
	))))
#define SuffixT_SUF(A) (\
	(m_pPara->nType==kTypeContourMap)?((CCloudPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeContour)?((CContourPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kType3DSurface)?((CTDSurfacePlotImplI *)m_pPara->pPlot)A:\
(std::decay_t<decltype( ((CCloudPlotImplI *)m_pPara->pPlot) A )>)0\
	)))
#define SuffixT_SUF_RETV(A) (\
	(m_pPara->nType==kTypeContourMap)?((CCloudPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kTypeContour)?((CContourPlotImplI *)m_pPara->pPlot)A:(\
	(m_pPara->nType==kType3DSurface)?((CTDSurfacePlotImplI *)m_pPara->pPlot)A:\
(std::decay_t<decltype( ((CCloudPlotImplI *)m_pPara->pPlot) A )>)0\
	)))



///////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////

namespace NsCChart{

	bool			IsSingleLayer(int nType)
	{
		if(nType>=0 && nType<kTypeSingleLayerCount)
			return true;
		else
			return false;
	}

	bool			IsSingleLineLayer(int nType)
	{
		if(nType==kTypeXY || nType==kTypeOscillo || nType == kTypeXY3D)
			return true;
		else
			return false;
	}

	bool			IsSingleDataLayer(int nType)
	{
		if(IsSingleLineLayer(nType))return true;
		if(kTypeStem == nType)return true;

		return false;
	}

	bool			IsMultiLayer(int nType)
	{
		if(nType>=kTypeSingleLayerCount && nType<kType2DCount)
			return true;
		else
			return false;
	}

	bool			Is2DFieldChart(int nType)
	{
		if(nType==kTypeContourLine || nType==kTypeContourMap || nType==kTypeContour )
			return true;
		else
			return false;
	}

	bool			IsFieldChart(int nType)
	{
		if(nType==kTypeContourLine || nType==kTypeContourMap || nType==kTypeContour  || nType == kType3DSurface)
			return true;
		else
			return false;
	}

	bool			IsReal3DChart(int nType)
	{
		if(nType == kType3DLine || nType == kType3DSurface)
			return true;
		else
			return false;
	}

	bool			IsPseudo3DChart(int nType)
	{
		if(nType == kTypeXY3D)
			return true;
		else
			return false;
	}

	bool			Is3DChart(int nType)
	{
		return IsReal3DChart(nType) || IsPseudo3DChart(nType);
	}

	///////////////////////////////////////////////////////////////////////////////////////
	///////////////////////////////////////////////////////////////////////////////////////
	///////////////////////////////////////////////////////////////////////////////////////

	class CChartEnv 
	{
	public:
		CChartEnv(){}
		virtual ~CChartEnv(){}
	protected:
		int			nID;
		HWND		hWnd;
		bool		bRectConfined;
		RECT		rectConfine;
		COLORREF	crBkgnd;
		bool		bEdgeShow;
	public:
		void	SaveChartEnv(CChart *pChart)
		{
			if(!pChart)return;
			
			nID = pChart->GetPlotID();
			hWnd = pChart->GetWnd();
			bRectConfined = pChart->IsRectConfined();
			rectConfine = pChart->GetConfineRect();
			crBkgnd = pChart->GetBkgndColor();
			bEdgeShow = pChart->IsEdgeShow();
		}
		
		void	RestoreChartEnv(CChart *pChart)
		{
			if(!pChart)return;
			pChart->SetPlotID(nID);
			pChart->SetWnd(hWnd);
			pChart->SetRectConfined(bRectConfined);
			pChart->SetConfineRect(rectConfine);
			pChart->SetBkgndColor(crBkgnd);
			pChart->SetEdgeShow(bEdgeShow);
		}
	};

	struct CChart::stChartPara
	{
		void				*pPlot;
		int					nType;
	};

	/* [FIX W39] File-local type/plot consistency gate.  No class layout,
	   vtable, export signature or archive token is touched. */
	static bool IsSupportedChartType(int nType)
	{
		switch(nType)
		{
		case kTypeXY:
		case kTypePie:
		case kTypeStem:
		case kTypeOscillo:
		case kTypeContourLine:
		case kTypeContourMap:
		case kTypeContour:
		case kTypeHeatMap:
		case kTypeSplit:
		case kTypeShareX:
		case kTypeLayered:
		case kTypeXY3D:
		case kType3DLine:
		case kType3DSurface:
			return true;
		default:
			return false;
		}
	}
	static bool IsChartParaConsistent(int nType, void *pPlot)
	{
		return pPlot && IsSupportedChartType(nType);
	}

	///////////////////////////////////////////////////////////////////////////////////////
	///////////////////////////////////////////////////////////////////////////////////////
	///////////////////////////////////////////////////////////////////////////////////////

	CChartEnv g_cChartEnv;

	////////////////////////////////////////////////////////////////////////////////////
	///////////////////////////////////////////////////////////////////////////////////////
	///////////////////////////////////////////////////////////////////////////////////////

	CChart::CChart()
	{
		CGlobal::MyLock();

		CGlobal::m_bAddDefAxes = true;

		m_pPara = new stChartPara;	
		m_pPara->nType = kTypeXY;
		m_pPara->pPlot = new CXYPlotImplI;

		CGlobal::MyUnlock();

		m_bValid = true;
		
	#ifdef _DEBUG
		_TRACE(_T("The CChart object is initilized.\n"));
	#endif
	}

	CChart::CChart(const CChart *chart) 
	{
		new(this)CChart();
		*this = *chart;
	}

	CChart::CChart(const CChart &chart)
	{
		new(this)CChart();
		*this = chart;
	}

	CChart::~CChart()
	{
		m_bValid = false;
		CGlobal::MyLock();
		Release();
		
		delete m_pPara;
		m_pPara = 0;
		CGlobal::MyUnlock();
	#ifdef _DEBUG
		_TRACE(_T("The CChart object is finalized.\n"));
	#endif
	}

	void	CChart::operator =(const CChart &rhs)
	{
		if(this==&rhs)return;	/* [FIX W32] self-assignment guard (signature kept for ABI) */
		int nNewType = rhs.GetType();	/* [FIX W39] */
		void *pNewPlot = (rhs.m_pPara ? rhs.m_pPara->pPlot : 0);	/* [FIX W39] const-safe */
		if(!m_pPara || !IsChartParaConsistent(nNewType, pNewPlot))
		{
			CGlobal::SetLastError(_T("Cannot copy an inconsistent chart")); /* [FIX W39] */
			return;
		}
		if(!SetType(nNewType, rhs.GetWnd()))
		{
			m_pPara->nType = -1;	/* [FIX W39] inert but consistent state */
			m_pPara->pPlot = 0;
			CGlobal::SetLastError(_T("Failed to create chart plot object")); /* [FIX W39] */
			return;
		}
		if(!IsChartParaConsistent(m_pPara->nType, m_pPara->pPlot))
		{
			CGlobal::SetLastError(_T("Inconsistent chart type/plot pair after copy")); /* [FIX W39] */
			return;
		}
		
		if(m_pPara->nType==kTypeXY)*((CXYPlotImplI *)m_pPara->pPlot) = *((CXYPlotImplI *)rhs.m_pPara->pPlot);
		else if(m_pPara->nType==kTypePie)*((CPiePlotImplI *)m_pPara->pPlot) = *((CPiePlotImplI *)rhs.m_pPara->pPlot);
		else if(m_pPara->nType==kTypeStem)*((CStemPlotImplI *)m_pPara->pPlot) = *((CStemPlotImplI *)rhs.m_pPara->pPlot);
		else if(m_pPara->nType==kTypeOscillo)*((CFixAxisPlotImplI *)m_pPara->pPlot) = *((CFixAxisPlotImplI *)rhs.m_pPara->pPlot);
		else if(m_pPara->nType==kTypeContourLine)*((CContourLinePlotImplI *)m_pPara->pPlot) = *((CContourLinePlotImplI *)rhs.m_pPara->pPlot);
		else if(m_pPara->nType==kTypeContourMap)*((CCloudPlotImplI *)m_pPara->pPlot) = *((CCloudPlotImplI *)rhs.m_pPara->pPlot);
		else if(m_pPara->nType==kTypeContour)*((CContourPlotImplI *)m_pPara->pPlot) = *((CContourPlotImplI *)rhs.m_pPara->pPlot);
		else if(m_pPara->nType==kTypeHeatMap)*((CHeatPlotImplI *)m_pPara->pPlot) = *((CHeatPlotImplI *)rhs.m_pPara->pPlot);
		else if(m_pPara->nType==kTypeSplit)*((CSplitPlotImplI<CXYPlotImplI> *)m_pPara->pPlot) = *((CSplitPlotImplI<CXYPlotImplI> *)rhs.m_pPara->pPlot);
		else if(m_pPara->nType==kTypeShareX)*((CShareXPlotImplI *)m_pPara->pPlot) = *((CShareXPlotImplI *)rhs.m_pPara->pPlot);
		else if(m_pPara->nType==kTypeLayered)*((CLayeredPlotImplI *)m_pPara->pPlot) = *((CLayeredPlotImplI *)rhs.m_pPara->pPlot);
		else if(m_pPara->nType==kTypeXY3D)*((CXY3DPlotImplI *)m_pPara->pPlot) = *((CXY3DPlotImplI *)rhs.m_pPara->pPlot);
		else if(m_pPara->nType==kType3DLine)*((CTDLinePlotImplI *)m_pPara->pPlot) = *((CTDLinePlotImplI *)rhs.m_pPara->pPlot);
		else if(m_pPara->nType==kType3DSurface)*((CTDSurfacePlotImplI *)m_pPara->pPlot) = *((CTDSurfacePlotImplI *)rhs.m_pPara->pPlot);
	}

	void	CChart::Serialize(TCHAR *fileName, bool bStore)
	{
		if(!m_pPara)return;

		CMyArchive ar(fileName, bStore);
		if(!ar.IsOpen())return;

		if(bStore) ar.WriteArchiveHeader(); /* [FIX AV-4] */
		else if(!ar.ReadArchiveHeader()) /* [FIX AV-4] */
		{
			CGlobal::SetLastError(_T("Unsupported CChart archive version")); /* [FIX AV-4] */
			return;
		}

		DECLARE_SERIAL_HEADER(ForCChart);
		int m_nChartType = GetType();
		DECLARE_SERIAL_MEMBER(ChartType, n);

		if(m_nChartType<0 || m_nChartType>=kType2DCount)return;

		if(!bStore)
		{
			SetType(m_nChartType);
		}
		SuffixT_A_NR3D(->Serialize(ar));
		tstring m_strEndToken = _T("CChartEnd");
		DECLARE_SERIAL_MEMBER(EndToken, str);
		if(!bStore && m_strEndToken!=_T("CChartEnd"))	/* [FIX W37] validate end token */
			CGlobal::SetLastError(_T("Corrupted chart archive: missing CChartEnd token"));

		/* [FIX RB-5] optional tail tag: backend id. Old archives have no tag
		   and are rewinded via TellPos/SeekPos, consuming no old slot. */
		{
			tstring tag = _T("CCHARTBKEND");
			if(bStore)
			{
				ar << tag;
				int nb = GetRenderBackend(); ar << nb;
			}
			else
			{
				std::fstream::pos_type saved = ar.TellPos();
				tstring probe; ar >> probe;
				if(probe == tag)
				{
					int nb = kRenderBackendGDI; ar >> nb;
					SetRenderBackend(nb);
				}
				else ar.SeekPos(saved);
			}
		}
	}

	void	CChart::Serialize(TCHAR *fileName, bool bStore, HWND hWnd)
	{
		if(!m_pPara)return;
		
		CMyArchive ar(fileName, bStore);
		if(!ar.IsOpen())return;

		if(bStore) ar.WriteArchiveHeader(); /* [FIX AV-5] */
		else if(!ar.ReadArchiveHeader()) /* [FIX AV-5] */
		{
			CGlobal::SetLastError(_T("Unsupported CChart archive version")); /* [FIX AV-5] */
			return;
		}

		DECLARE_SERIAL_HEADER(ForCChart);
		int m_nChartType = GetType();
		DECLARE_SERIAL_MEMBER(ChartType, n);
		
		if(m_nChartType<0 || m_nChartType>=kTypeCount)return;
		
		if(!bStore)
		{
			SetType(m_nChartType, hWnd);
		}		
		SuffixT_A(->Serialize(ar));
		tstring m_strEndToken = _T("CChartEnd");
		DECLARE_SERIAL_MEMBER(EndToken, str);
		if(!bStore && m_strEndToken!=_T("CChartEnd"))	/* [FIX W37] validate end token */
			CGlobal::SetLastError(_T("Corrupted chart archive: missing CChartEnd token"));

		/* [FIX RB-5] same optional tail tag for the HWND overload. */
		{
			tstring tag = _T("CCHARTBKEND");
			if(bStore)
			{
				ar << tag;
				int nb = GetRenderBackend(); ar << nb;
			}
			else
			{
				std::fstream::pos_type saved = ar.TellPos();
				tstring probe; ar >> probe;
				if(probe == tag)
				{
					int nb = kRenderBackendGDI; ar >> nb;
					SetRenderBackend(nb);
				}
				else ar.SeekPos(saved);
			}
		}
	}

	void	CChart::CopyChart(const CChart *chart)
	{
		*this = *chart;
	}

	/* [FIX RB-4] render backend selection: non-virtual, no layout change. */
	int	CChart::GetRenderBackend() const
	{
		if(!m_pPara || !m_pPara->pPlot)return kRenderBackendGDI;
		return SuffixT_A(->GetRenderBackend());
	}

	void	CChart::SetRenderBackend(int nBackend)
	{
		if(!m_pPara || !m_pPara->pPlot)return;
		if(nBackend < 0 || nBackend > kRenderSelectGpuHw)return;	/* [DX-DRV-wrap] [GPUHW-P8A] */
		SuffixT_A(->SetRenderBackend(nBackend));
	}

	/* [GPUHW-P8B] process-wide adapter preference; no layout/archive change. */
	void	CChart::SetGpuHwAdapterPolicy(int nPolicy)
	{
		if(nPolicy < (int)NsCChart::kCChartGpuHwAuto ||
		   nPolicy > (int)NsCChart::kCChartGpuHwPreferIntegrated)return;
		RBSetGpuHwAdapterPolicy(nPolicy);
	}

	/* [FIX S2-2] Step2 1:1 D3D11 host window: opt in backend + frame compose,
	   create a dedicated HWND, and bind it as this chart's draw target. */
	bool	CChart::AttachD3D11Host(int nWidth, int nHeight)
	{
		if(!m_pPara || !m_pPara->pPlot)return false;
		int oldBackend = GetRenderBackend();	/* [DX-OPT-host-fallback] */
		bool oldFrame = RBFrameGetEnabled();
		SetRenderBackend(kRenderBackendD3D11);
		if(GetRenderBackend() != kRenderBackendD3D11)return false;
		RBFrameSetEnabled(true);
		HWND hHost = D3D11HostCreate(this, nWidth, nHeight, _T("CChart D3D11 Host"));
		if(!hHost)
		{
			RBFrameSetEnabled(oldFrame);
			SetRenderBackend(oldBackend);
			return false;
		}
		SetWnd(hHost);
		return true;
	}

	void	CChart::DetachD3D11Host()
	{
		D3D11HostDestroy(this);
		SetWnd(0);
		RBFrameSetEnabled(false);
	}

	void	CChart::CopyChart(const CChart &chart)
	{
		*this = chart;
	}

	CChart::stChartPara	*CChart::GetPara()
	{
		return m_pPara;
	}

	int		CChart::GetParaSize()
	{
		return sizeof(stChartPara);
	}

	void	CChart::Release()
	{
		if(!m_pPara)return;

		CGlobal::MyLock();
		
		if(m_pPara->pPlot)
		{
			PrefixT(delete);
			
			m_pPara->pPlot = 0;
			m_pPara->nType = -1;
		}

		CGlobal::MyUnlock();
	}

	void	CChart::SetLangurage(int nLang)
	{
		if(nLang<0 || nLang>=kLangCount)
			return;
		CGlobal::m_nLangurage = nLang;
	}

	void		CChart::SetDataProcessing(bool process)
	{
		CGlobal::m_bShowDataProcessingMenu = process;
	}

	bool	CChart::IsEnableToolTip()
	{
		return CGlobal::m_bEnableToolTip;
	}

	void	CChart::SetEnableToolTip(bool enable)
	{
		CGlobal::m_bEnableToolTip = enable;
	}

	bool	CChart::CheckPlotType(int nType)
	{
		if(nType<0 || nType>=kTypeCount)
			return false;
		else
			return true;
	}

	void	CChart::SetColorTable(int nTableIndex)
	{
		CPlot::SetColorTable(nTableIndex);
	}

	void	CChart::SetImagePopupMenu(bool bShow)
	{
		CGlobal::m_bImagePopupMenu = bShow;
	}

	void	CChart::CopyImageToClipBoard(HWND hWnd)
	{
		HDC hDC, hMemDC;
		HBITMAP hOldBm;
		hDC = GetDC(hWnd);
		hMemDC = CreateMemDC(hDC, hOldBm);
		OnDraw(hMemDC, GetRealRect());
		CopyImageToClipBrd(hMemDC, GetRealRect());
		ReleaseMemDC(hMemDC, hOldBm);
		ReleaseDC(hWnd, hDC);

		//OnDraw(hWnd);
		//CopyImageToClipBrd(hWnd);
	}

	void	CChart::SaveImageToFile(HWND hWnd, TCHAR *strFileName, TCHAR *strFileExt)
	{
		HDC hDC, hMemDC;
		HBITMAP hBm, hOldBm;
		hDC = GetDC(hWnd);
		hMemDC = CreateMemDC(hDC, hOldBm);
		OnDraw(hMemDC, GetRealRect());
		hBm = HBitmapFromDC(hMemDC, GetRealRect());
		ReleaseMemDC(hMemDC, hOldBm);
		ReleaseDC(hWnd, hDC);

		if(!hBm)return;
		SaveHBitmapToFile(hBm, strFileName, strFileExt);
		DeleteObject(hBm);
	}

/* [FIX VE] vector export: EMF draw thunk + public members. */
namespace
{
struct VEContext { CChart *chart; };
static bool VEDrawThunk(HDC hDC, const RECT &rect, void *user)
{
    VEContext *ctx = (VEContext*)user;
    if(!ctx || !ctx->chart) return false;
    bool old = ctx->chart->IsDoubleBuffer();
    ctx->chart->SetDoubleBuffer(false);
    ctx->chart->OnDraw(hDC, rect);
    ctx->chart->SetDoubleBuffer(old);
    return true;
}
}

bool	CChart::ExportSVG(TCHAR *strFileName, int nWidth, int nHeight)
{
    if(!m_pPara || !strFileName) return false;
    RECT rc = GetRealRect();
    int w = nWidth>0 ? nWidth : (rc.right-rc.left);
    int h = nHeight>0 ? nHeight : (rc.bottom-rc.top);
    if(w<16 || h<16) { w = 800; h = 600; }
    VEResetCounters();
    VEContext ctx = { this };
    return VEWriteSVG(strFileName, w, h, VEDrawThunk, &ctx);
}

bool	CChart::ExportPDF(TCHAR *strFileName, int nWidth, int nHeight)
{
    if(!m_pPara || !strFileName) return false;
    RECT rc = GetRealRect();
    int w = nWidth>0 ? nWidth : (rc.right-rc.left);
    int h = nHeight>0 ? nHeight : (rc.bottom-rc.top);
    if(w<16 || h<16) { w = 800; h = 600; }
    VEResetCounters();
    VEContext ctx = { this };
    return VEWritePDF(strFileName, w, h, VEDrawThunk, &ctx);
}

	void	CChart::PrintImage(HWND hWnd, bool bStretch)
	{
		ShowPrintDialog(hWnd, bStretch, this);
	}

	void	CChart::PrintImage(HDC hDC, bool bStretch)
	{
		ShowPrintDialog(hDC, bStretch, this);
	}

	void	*CChart::GetPlot()
	{
		if(!m_pPara)return 0;
		if(!IsChartParaConsistent(m_pPara->nType, m_pPara->pPlot))
		{
			CGlobal::SetLastError(_T("Inconsistent chart type/plot pair")); /* [FIX W39] */
			return 0;
		}
		return m_pPara->pPlot;
	}

	int		CChart::GetType()const
	{
		if(!m_pPara)return -1;
		if(!IsChartParaConsistent(m_pPara->nType, m_pPara->pPlot))
		{
			CGlobal::SetLastError(_T("Inconsistent chart type/plot pair")); /* [FIX W39] */
			return -1;
		}
		return m_pPara->nType;
	}

	bool	CChart::SetType(int nType)
	{
		return CreateChart(nType);
	}

	bool	CChart::SetType(int nType, HWND hWnd)
	{
		return CreateChart(nType, hWnd);
	}

	bool	CChart::CreateChart(int nType)
	{
		if(!m_pPara)return false;
		if(!IsSupportedChartType(nType))return false;	/* [FIX W39] reject before Release */

		if(m_pPara->nType == nType && m_pPara->pPlot)
			return true;

		CGlobal::MyLock();	/* [FIX W40] Save/Modify/Restore share one lock */
		bool bOk = true;
		HWND hWnd = GetWnd();
		g_cChartEnv.SaveChartEnv(this);
		//SaveChartEnv(this);

		Release();

		m_pPara->nType = nType;
		m_pPara->pPlot = 0;	/* [FIX W39] pair stays consistent while constructing */

		switch(nType)
		{
		case kTypeXY:
			m_pPara->pPlot = new CXYPlotImplI;
			break;
		case kTypePie:
			m_pPara->pPlot = new CPiePlotImplI;
			break;
		case kTypeStem:
			m_pPara->pPlot = new CStemPlotImplI;
			break;
		case kTypeOscillo:
			m_pPara->pPlot = new CFixAxisPlotImplI;
			break;
		case kTypeContourLine:
			m_pPara->pPlot = new CContourLinePlotImplI;
			break;
		case kTypeContourMap:
			m_pPara->pPlot = new CCloudPlotImplI;
			break;
		case kTypeContour:
			m_pPara->pPlot = new CContourPlotImplI;
			break;
		case kTypeHeatMap:
			m_pPara->pPlot = new CHeatPlotImplI;
			break;
		case kTypeSplit:
			m_pPara->pPlot = new CSplitPlotImplI<CXYPlotImplI>;
			break;
		case kTypeShareX:
			m_pPara->pPlot = new CShareXPlotImplI;
			break;
		case kTypeLayered:
			m_pPara->pPlot = new CLayeredPlotImplI;
			break;
		case kTypeXY3D:
			m_pPara->pPlot = new CXY3DPlotImplI;
			break;
		case kType3DLine:
		case kType3DSurface:
			bOk = CreateChart(nType, hWnd);
			break;
		default:
			bOk = false;
			break;
		}

		if(bOk)
		{
			g_cChartEnv.RestoreChartEnv(this);
			if(hWnd)SetWnd(hWnd);
		}
		else
		{
			m_pPara->nType = -1;	/* [FIX W39] inert, never dangling */
			m_pPara->pPlot = 0;
			CGlobal::SetLastError(_T("Failed to create chart plot object"));
		}
		CGlobal::MyUnlock();
		return bOk;
	}

	bool	CChart::CreateChart(int nType, HWND hWnd)
	{
		if(!m_pPara)return false;
		if(!IsSupportedChartType(nType))return false;	/* [FIX W39] */
		CGlobal::MyLock();	/* [FIX W39] publish type/plot atomically */
		if(nType>=kTypeXY && nType<kType2DCount)
		{
			bool bOk = CreateChart(nType);	/* [FIX W39] propagate failure */
			CGlobal::MyUnlock();
			return bOk;
		}
		
		Release();
		switch(nType)
		{
		case kType3DLine:
			m_pPara->pPlot = new CTDLinePlotImplI(hWnd);
			break;
		case kType3DSurface:
			m_pPara->pPlot = new CTDSurfacePlotImplI(hWnd);
			break;
		default:
			CGlobal::MyUnlock();
			CGlobal::SetLastError(_T("Failed to create chart plot object"));
			return false;
		}
		m_pPara->nType = nType;
		SuffixT_A(->SetWnd(hWnd));
		CGlobal::MyUnlock();
		return true;
	}

	int		CChart::GetPlotID()
	{
		if(!m_pPara)return -1;	/* [FIX W30] int function: error code -1, not false */
		return SuffixT_A_Def(->GetPlotID(), 0);
	}

	void	CChart::SetPlotID(int nID)
	{
		if(!m_pPara)return;
		SuffixT_A(->SetPlotID(nID));
	}

	HWND	CChart::GetWnd()const
	{
		if(!m_pPara)return NULL;
		return SuffixT_A_Def(->GetWnd(), 0);
	}

	void	CChart::SetWnd(HWND hWnd)
	{
		if(!m_pPara)return;
		SuffixT_A(->SetWnd(hWnd));
	}

	bool	CChart::IsRectConfined()
	{
		if(!m_pPara)return false;
		return SuffixT_A_Def(->IsRectConfined(), false);
	}

	void	CChart::SetRectConfined(bool confine)
	{
		if(!m_pPara)return;
		SuffixT_A(->SetRectConfined(confine));
	}

	bool	CChart::SetConfineRect(RECT ConfineRect)
	{
		if(!m_pPara)return false;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount)
			return false;
		if(!m_pPara->pPlot)
			return false;
		
		//m_pPara->rctConfined = ConfineRect;
		SuffixT_A(->SetConfineRect(ConfineRect));
		//m_pPara->bRectConfined = true;
		//SuffixT_A(->SetRectConfined(true));
		
		return true;
	}

	RECT	CChart::GetConfineRect()
	{
		RECT rct={0, 0, 0, 0};
		return SuffixT_A_Def(->GetConfineRect(), rct);
	}

	RECT	CChart::GetRealRect()
	{
		RECT rct={0, 0, 0, 0};
		return SuffixT_A_Def(->GetRealRect(), rct);
	}

	bool	CChart::IsEmpty()
	{
		if(!m_pPara)return false;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return true;

		return SuffixT_S_NF(->IsEmpty());
	}


	void	CChart::ResetApperance()
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;

		SuffixT_A_NR3D(->ResetApperance());
	}

	int		CChart::GetApperanceMode()
	{
		if(!m_pPara)return 0;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return 0;

		return SuffixT_A_NR3D(->GetApperanceMode());
	}

	void	CChart::SetApperanceMode(int mode)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		SuffixT_A_NR3D(->SetApperanceMode(mode));
	}

	void	CChart::SetContinuePaint(bool ctn)
	{
		CGlobal::m_bContinuePaint = ctn;
	}

	void	CChart::SetContinueReact(bool ctn)
	{
		CGlobal::m_bContinueReact = ctn;
	}

	bool	CChart::IsDoubleBuffer()
	{
		if(!m_pPara)return false;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return false;
		
		return SuffixT_A_NR3D(->IsDoubleBuffer());
	}

	void	CChart::SetDoubleBuffer(bool bDb)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		SuffixT_A_NR3D(->SetDoubleBuffer(bDb));
	}

	void	CChart::SetEraseBkgnd(bool bErase)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		SuffixT_A_NR3D(->SetEraseBkgnd(bErase));
	}

	bool	CChart::IsReact()
	{
		return SuffixT_A(->IsReact());
	}

	void	CChart::SetReact(bool react)
	{
		if(!m_pPara)return;
		SuffixT_A(->SetReact(react));
	}

	bool	CChart::IsAutoRedraw()
	{
		if(!m_pPara)return false;
		return SuffixT_A(->IsAutoRedraw());
	}

	void	CChart::SetAutoRedraw(bool redraw)
	{
		if(!m_pPara)return;
		SuffixT_A(->SetAutoRedraw(redraw));
	}

	bool	CChart::IsDirectRedraw()
	{
		if(!m_pPara)return false;
		return SuffixT_A(->IsDirectRedraw());
	}
	
	void	CChart::SetDirectRedraw(bool redraw)
	{
		if(!m_pPara)return;
		SuffixT_A(->SetDirectRedraw(redraw));
	}

	void	CChart::SetReactLButtonDown(bool react)
	{
		if(!m_pPara)return;
		SuffixT_A(->SetReactLButtonDown(react));
	}

	void	CChart::SetReactLButtonUp(bool react)
	{
		if(!m_pPara)return;
		SuffixT_A(->SetReactLButtonUp(react));
	}

	void	CChart::SetReactLButtonDblClk(bool react)
	{
		if(!m_pPara)return;
		SuffixT_A(->SetReactLButtonDblClk(react));
	}

	void	CChart::SetReactMouseMove(bool react)
	{
		if(!m_pPara)return;
		SuffixT_A(->SetReactMouseMove(react));
	}

	void	CChart::SetReactContextMenu(bool react)
	{
		if(!m_pPara)return;
		SuffixT_A(->SetReactContextMenu(react));
	}

	void	CChart::SetReactKeyDown(bool react)
	{
		if(!m_pPara)return;
		SuffixT_A(->SetReactKeyDown(react));
	}

	void	CChart::SetReactTitle(bool react)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(m_pPara->nType==kTypeSplit)
		{
			int i, cnt;
			cnt = ((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlotCount();
			for(i=0; i<cnt; ++i)
			{
				((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(i)->SetReactTitle(react);
			}
			((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->SetReactTitle(react);
		}
		else
		{
			SuffixT_A_NS_NF_NR3D(->SetReactTitle(react));
		}
	}

	void	CChart::SetReactAxes(bool react)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(m_pPara->nType==kTypeSplit)
		{
			int i, cnt;
			cnt = ((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlotCount();
			for(i=0; i<cnt; ++i)
			{
				((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(i)->SetReactAxes(react);
			}
		}
		else
		{
			SuffixT_A_NS_NF_NR3D(->SetReactAxes(react));
		}
	}

	void	CChart::SetReactLegend(bool react)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		if(m_pPara->nType==kTypeSplit)
		{
			int i, cnt;
			cnt = ((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlotCount();
			for(i=0; i<cnt; ++i)
			{
				((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(i)->SetReactLegend(react);
			}
		}
		else
		{
			SuffixT_A_NS_NF_NR3D(->SetReactLegend(react));
		}
	}

	void	CChart::SetReactData(bool react)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		if(m_pPara->nType==kTypeSplit)
		{
			int i, cnt;
			cnt = ((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlotCount();
			for(i=0; i<cnt; ++i)
			{
				((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(i)->SetReactData(react);
			}
		}
		else
		{
			SuffixT_A_NS_NF_NR3D(->SetReactData(react));
		}
	}

	void	CChart::OnDraw()
	{
		HWND hWnd = GetWnd();
		if(hWnd)OnDraw(hWnd);
	}

	void	CChart::OnDraw(HWND hWnd)
	{
		// Thread-safety: if called off the window's UI thread, marshal to WM_PAINT
		if(hWnd)
		{
			DWORD dwWndThread = GetWindowThreadProcessId(hWnd, NULL);
			if(dwWndThread && dwWndThread != GetCurrentThreadId())
			{
				Invalidate();
				return;
			}
		}
		RECT rt = {0,0,0,0};	/* [FIX W14] */
		if(!hWnd)return;
		GetClientRect(hWnd, &rt);
		OnDraw(hWnd, rt);
	}

	void	CChart::OnDraw(HDC hDC)
	{
		RECT rt;
		GetClipBox(hDC, &rt);
		if(!RectValid(rt))GetClientRect(WindowFromDC(hDC), &rt);
		OnDraw(hDC, rt);
	}

	void	CChart::OnDraw(HWND hWnd, const RECT &destRect)
	{
		if(!hWnd)return;	/* [FIX W14] */
		HDC hDC = GetDC(hWnd);
		if(!hDC)return;
		OnDraw(hDC, destRect);
		ReleaseDC(hWnd, hDC);
	}

	void	CChart::OnDraw(HDC hDC, const RECT &destRect)
	{
		if(!m_pPara)return;	/* [FIX W14] */
		if(!hDC)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;

		/* [FIX P2-1] activate this plot's backend for the whole draw scope. */
		CRenderBackendContext backendCtx(SuffixT_A(->GetRenderBackend()));
		/* [FIX S1-2] opt-in full-frame offscreen compose; default OFF and
		   non-D3D11 backends draw straight to hDC with zero overhead. */
		CRenderFrameComposite frameCtx(hDC, destRect);
		HDC drawDC = frameCtx.GetDrawDC();
		if(SuffixT_A(->IsVirtualMode()))
			SuffixT_A(->VirtualDraw(drawDC, destRect));
		else
			SuffixT_A(->FinalDraw(drawDC, destRect));
	}

	void	CChart::Invalidate(BOOL bErase)
	{
		HWND hWnd = GetWnd();
		if(!hWnd)return;

		RECT rect;
		if(IsRectConfined())
		{
			rect = GetConfineRect();
		}
		else
		{
			GetClientRect(hWnd, &rect);
		}

		InvalidateRect(hWnd, &rect, bErase);
	}

	void	CChart::OptionalDraw()
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kType2DCount || !m_pPara->pPlot)
			return;

		SuffixT_A(->OptionalDraw());
	}

// 	void	CChart::SetSimpleBkgnd(bool bSimple)
// 	{
// 		if(!m_pPara)return;
// 		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
// 			return;
// 		SuffixT_A_NR3D(->SetSimpleBkgnd(bSimple));
// 	}
// 
// 	void	CChart::SetForceUpdatePlotRect(bool bUpdate)
// 	{
// 		if(!m_pPara)return;
// 		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
// 			return;
// 		SuffixT_A_NR3D(->SetForceUpdatePlotRect(bUpdate));
// 	}
// 
// 	void		CChart::SetForceUpdateAxes(bool bUpdate)
// 	{
// 		if(!m_pPara)return;
// 		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
// 			return;
// 		SuffixT_A_NR3D(->SetForceUpdateAxes(bUpdate));
// 	}
// 
// 	void		CChart::SetForceUpdateTitle(bool bUpdate)
// 	{
// 		if(!m_pPara)return;
// 		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
// 			return;
// 		SuffixT_A_NR3D(->SetForceUpdateTitle(bUpdate));
// 	}
// 
// 	void		CChart::SetForceUpdateLegend(bool bUpdate)
// 	{
// 		if(!m_pPara)return;
// 		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
// 			return;
// 		SuffixT_A_NR3D_NCL_NSP(->SetForceUpdateLegend(bUpdate));
// 	}
// 
// 	void		CChart::SetOptimalCreateScreenPointsFast(bool bFast)
// 	{
// 		if(!m_pPara)return;
// 		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
// 			return;
// 		SuffixT_S_NF(->SetOptimalCreateScreenPointsFast(bFast));
// 	}
// 
// 	void		CChart::SetOptimalUpdateDataRegionOnly(bool bUpdate)
// 	{
// 		if(!m_pPara)return;
// 		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
// 			return;
// 		SuffixT_A_NR3D(->SetOptimalUpdateDataRegionOnly(bUpdate));
// 	}
// 	void		CChart::SetForceUpdateAllRegionOnce(bool bOnce)
// 	{
// 		if(!m_pPara)return;
// 		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
// 			return;
// 		SuffixT_A_NR3D(->SetForceUpdateAllRegionOnce(bOnce));
// 	}
// 
// 	void		CChart::SetOptimizeDataDraw(bool bOpt)
// 	{
// 		if(!m_pPara)return;
// 		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
// 			return;
// 
// 		SuffixT_S_NF(->SetOptimizeDataDraw(bOpt));
// 	}
// 
// 	void		CChart::SetOptimizeUpdate(int nDataIndex, bool bOpt)
// 	{
// 		if(!m_pPara)return;
// 		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
// 			return;
// 		int nDataID = GetDataID(nDataIndex);
// 		if(nDataID<0)return;
// 
// 		SuffixT_S_NF(->GetAbsPlotData(nDataIndex)->SetOptimizeUpdate(bOpt));
// 	}
// 
// 	void		CChart::SetSpeedOptimize(bool bOptimize)
// 	{
// 		SetForceUpdatePlotRect(!bOptimize);
// 		SetForceUpdateAxes(!bOptimize);
// 		SetForceUpdateTitle(!bOptimize);
// 		SetForceUpdateLegend(!bOptimize);
// 		SetOptimalCreateScreenPointsFast(bOptimize);
// 		SetOptimalUpdateDataRegionOnly(bOptimize);
// 		SetForceUpdateAllRegionOnce(true);
// 	}

	void	CChart::SetSimpleBkgnd(bool bSimple, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kType2DCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))
			return;

		if(IsSingleLayer(m_pPara->nType))
			SuffixT_S(->SetSimpleBkgnd(bSimple));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetSimpleBkgnd(bSimple));	
	}

	void	CChart::SetForceUpdatePlotRect(bool bUpdate, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kType2DCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))
			return;

		if(IsSingleLayer(m_pPara->nType))
			SuffixT_S(->SetForceUpdatePlotRect(bUpdate));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetForceUpdatePlotRect(bUpdate));	
	}

	void	CChart::SetForceUpdateTitle(bool bUpdate, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kType2DCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))
			return;

		if(IsSingleLayer(m_pPara->nType))
			SuffixT_S(->SetForceUpdateTitle(bUpdate));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetForceUpdateTitle(bUpdate));
	}

	void	CChart::SetForceUpdateAxes(bool bUpdate, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kType2DCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))
			return;

		if(IsSingleLayer(m_pPara->nType))
			SuffixT_S(->SetForceUpdateAxes(bUpdate));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetForceUpdateAxes(bUpdate));
	}

	void	CChart::SetForceUpdateLegend(bool bUpdate, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kType2DCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))
			return;

		if(IsSingleLayer(m_pPara->nType))
			SuffixT_S(->SetForceUpdateLegend(bUpdate));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetForceUpdateLegend(bUpdate));
	}

	void	CChart::SetOptimalCreateScreenPointsFast(bool bFast, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kType2DCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))
			return;

		if(IsSingleLayer(m_pPara->nType))
			SuffixT_S_NOCloudHeat(->SetOptimalCreateScreenPointsFast(bFast));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetOptimalCreateScreenPointsFast(bFast));
	}

	void	CChart::SetOptimalUpdateDataRegionOnly(bool bUpdate, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kType2DCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))
			return;

		if(IsSingleLayer(m_pPara->nType))
			SuffixT_S(->SetOptimalUpdateDataRegionOnly(bUpdate));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetOptimalUpdateDataRegionOnly(bUpdate));
	}

	void	CChart::SetForceUpdateAllRegionOnce(bool bOnce, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kType2DCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))
			return;

		if(IsSingleLayer(m_pPara->nType))
			SuffixT_S(->SetForceUpdateAllRegionOnce(bOnce));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetForceUpdateAllRegionOnce(bOnce));
	}

	void	CChart::SetSpeedOptimize(bool bOptimize, int nPlotIndex)
	{
		SetForceUpdatePlotRect(!bOptimize, nPlotIndex);
		SetForceUpdateAxes(!bOptimize, nPlotIndex);
		SetForceUpdateTitle(!bOptimize, nPlotIndex);
		SetForceUpdateLegend(!bOptimize, nPlotIndex);
		SetOptimalCreateScreenPointsFast(bOptimize, nPlotIndex);
		SetOptimalUpdateDataRegionOnly(bOptimize, nPlotIndex);
		SetForceUpdateAllRegionOnce(true, nPlotIndex);
	}

	void	CChart::SetOptimizeDataDraw(bool bOpt, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kType2DCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))
			return;

		if(IsSingleLayer(m_pPara->nType))
			SuffixT_S_NOCloudHeat(->SetOptimizeDataDraw(bOpt));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetOptimizeDataDraw(bOpt));
	}

	void	CChart::SetOptimizeUpdate(int nDataIndex, bool bOpt, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kType2DCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))
			return;

		int nDataID = GetDataID(nDataIndex);
		if(nDataID<0)return;

		if(IsSingleLayer(m_pPara->nType))
			SuffixT_S_NOCloudHeat(->GetAbsPlotData(nDataIndex)->SetOptimizeUpdate(bOpt));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetAbsPlotData(nDataIndex)->SetOptimizeUpdate(bOpt));
	}

	void	CChart::SetOptimizeUpdateAll(bool bOpt, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kType2DCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))
			return;


		if(IsSingleLayer(m_pPara->nType))
			SuffixT_S_NOCloudHeat(->SetOptimizeUpdateAll(bOpt));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetOptimizeUpdateAll(bOpt));
	}

	// 设置全部刷新
	void	CChart::SetForceUpdateAll(int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kType2DCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))
			return;

// 		if(IsSingleLayer(m_pPara->nType))
// 			SuffixT_S(->GetLastClientRect().right -= 1);
// 		else if(IsMultiLayer(m_pPara->nType))
// 			SuffixT_M(->GetLastClientRect().right -= 1);
		SetForceUpdateTitle(true, nPlotIndex);
		SetForceUpdateAxes(true, nPlotIndex);
		SetForceUpdatePlotRect(true, nPlotIndex);
		SetForceUpdateLegend(true, nPlotIndex);
	}

	bool	CChart::OnLButtonDown( HWND hWnd, POINT point, UINT ctrlKey )
	{
/*		if(!m_pPara)return false;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return false;
		
		bool bDraw = false;

		HDC hDC = GetDC(hWnd); 
		bDraw = SuffixT_A(->OnLButtonDown(hDC, point, ctrlKey));
		ReleaseDC(hWnd, hDC);

		return bDraw;
		*/
		HDC hDC = GetDC(hWnd);
		bool bDraw = OnLButtonDown(hDC, point, ctrlKey);
		ReleaseDC(hWnd, hDC);
		return bDraw;
	}

	bool	CChart::OnLButtonUp( HWND hWnd, POINT point, UINT ctrlKey )
	{
/*		if(!m_pPara)return false;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return false;

		bool bDraw = false;

		HDC hDC = GetDC(hWnd); 
		bDraw = SuffixT_A(->OnLButtonUp(hDC, point, ctrlKey));
		ReleaseDC(hWnd, hDC);

		return bDraw;*/
		HDC hDC = GetDC(hWnd);
		bool bDraw = OnLButtonUp(hDC, point, ctrlKey);
		ReleaseDC(hWnd, hDC);
		return bDraw;
	}

	bool	CChart::OnLButtonDblClk( HWND hWnd, POINT point, UINT ctrlKey )
	{
/*		if(!m_pPara)return false;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return false;

		bool bDraw = false;

		HDC hDC = GetDC(hWnd); 
		bDraw = SuffixT_A(->OnLButtonDblClk(hDC, point, ctrlKey));
		ReleaseDC(hWnd, hDC);

		return bDraw;*/
		HDC hDC = GetDC(hWnd);
		bool bDraw = OnLButtonDblClk(hDC, point, ctrlKey);
		ReleaseDC(hWnd, hDC);
		return bDraw;
	}

	bool	CChart::OnMouseMove( HWND hWnd, POINT point, UINT ctrlKey )
	{
/*		if(!m_pPara)return false;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return false;

		bool bDraw = false;
		
		HDC hDC = GetDC(hWnd); 
		bDraw = SuffixT_A(->OnMouseMove(hDC, point, ctrlKey));
		ReleaseDC(hWnd, hDC);

		return bDraw;*/
		HDC hDC = GetDC(hWnd);
		bool bDraw = OnMouseMove(hDC, point, ctrlKey);
		ReleaseDC(hWnd, hDC);
		return bDraw;
	}

	bool	CChart::OnMouseLeave( HWND hWnd, POINT point, UINT ctrlKey )
	{
/*		if(!m_pPara)return false;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return false;
		
		bool bDraw = false;
		
		HDC hDC = GetDC(hWnd); 
		bDraw = SuffixT_A(->OnMouseLeave(hDC, point, ctrlKey));
		ReleaseDC(hWnd, hDC);
		
		return bDraw;*/
		HDC hDC = GetDC(hWnd);
		bool bDraw = OnMouseLeave(hDC, point, ctrlKey);
		ReleaseDC(hWnd, hDC);
		return bDraw;
	}

	bool	CChart::OnMouseWheel( HWND hWnd, POINT point, UINT ctrlKey )
	{
/*		if(!m_pPara)return false;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return false;
		
		bool bDraw = false;
		
		HDC hDC = GetDC(hWnd); 
		bDraw = SuffixT_A(->OnMouseWheel(hDC, point, ctrlKey));
		ReleaseDC(hWnd, hDC);
		
		return bDraw;*/
		HDC hDC = GetDC(hWnd);
		bool bDraw = OnMouseWheel(hDC, point, ctrlKey);
		ReleaseDC(hWnd, hDC);
		return bDraw;
	}

	bool	CChart::OnContextMenu( HMENU hMenu, HWND hWnd, POINT point )
	{
/*		if(!m_pPara)return false;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return false;

		bool bDraw = false;
		
		HDC hDC = GetDC(hWnd); 
		bDraw = SuffixT_A(->OnContextMenu(hMenu, hDC, point));
		ReleaseDC(hWnd, hDC);

		return bDraw;*/
		HDC hDC = GetDC(hWnd);
		bool bDraw = OnContextMenu(hMenu, hDC, point);
		ReleaseDC(hWnd, hDC);
		return bDraw;
	}

	bool	CChart::OnKeyDown( HWND hWnd, UINT key )
	{
/*		if(!m_pPara)return false;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return false;

		bool bDraw = false;

		HDC hDC = GetDC(hWnd); 
		bDraw = SuffixT_A(->OnKeyDown(hDC, key));
		ReleaseDC(hWnd, hDC);

		return bDraw;*/
		HDC hDC = GetDC(hWnd);
		bool bDraw = OnKeyDown(hDC, key);
		ReleaseDC(hWnd, hDC);
		return bDraw;
	}

	bool	CChart::OnLButtonDown( HDC hDC, POINT point, UINT ctrlKey )
	{
		if(!m_pPara)return false;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return false;
		
		bool bDraw = false;

		bDraw = SuffixT_A(->OnLButtonDown(hDC, point, ctrlKey));

		return bDraw;
	}

	bool	CChart::OnLButtonUp( HDC hDC, POINT point, UINT ctrlKey )
	{
		if(!m_pPara)return false;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return false;

		bool bDraw = false;

		bDraw = SuffixT_A(->OnLButtonUp(hDC, point, ctrlKey));

		return bDraw;
	}

	bool	CChart::OnLButtonDblClk( HDC hDC, POINT point, UINT ctrlKey )
	{
		if(!m_pPara)return false;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return false;

		bool bDraw = false;

		bDraw = SuffixT_A(->OnLButtonDblClk(hDC, point, ctrlKey));

		return bDraw;
	}

	bool	CChart::OnMouseMove( HDC hDC, POINT point, UINT ctrlKey )
	{
		if(!m_pPara)return false;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return false;

		bool bDraw = false;
		
		bDraw = SuffixT_A(->OnMouseMove(hDC, point, ctrlKey));

		return bDraw;
	}

	bool	CChart::OnMouseLeave( HDC hDC, POINT point, UINT ctrlKey )
	{
		if(!m_pPara)return false;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return false;
		
		bool bDraw = false;
		
		bDraw = SuffixT_A(->OnMouseLeave(hDC, point, ctrlKey));
		
		return bDraw;
	}

	bool	CChart::OnMouseWheel( HDC hDC, POINT point, UINT ctrlKey )
	{
		if(!m_pPara)return false;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return false;
		
		bool bDraw = false;
		
		bDraw = SuffixT_A(->OnMouseWheel(hDC, point, ctrlKey));
		
		return bDraw;
	}

	bool	CChart::OnContextMenu( HMENU hMenu, HDC hDC, POINT point )
	{
		if(!m_pPara)return false;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return false;

		bool bDraw = false;
		
		bDraw = SuffixT_A(->OnContextMenu(hMenu, hDC, point));

		return bDraw;
	}

	bool	CChart::OnKeyDown( HDC hDC, UINT key )
	{
		if(!m_pPara)return false;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return false;

		bool bDraw = false;

		bDraw = SuffixT_A(->OnKeyDown(hDC, key));

		return bDraw;
	}

	void	CChart::OnLButtonDownR( HWND hWnd, POINT point, UINT ctrlKey )
	{
		if(OnLButtonDown( hWnd, point, ctrlKey ))
		{
			if(IsAutoRedraw())OnDraw(hWnd);
		}
	}
	void	CChart::OnLButtonUpR( HWND hWnd, POINT point, UINT ctrlKey )
	{
		if(OnLButtonUp( hWnd, point, ctrlKey ))
		{
			if(IsAutoRedraw())OnDraw(hWnd);
		}
	}
	void	CChart::OnLButtonDblClkR( HWND hWnd, POINT point, UINT ctrlKey )
	{
		if(OnLButtonDblClk( hWnd, point, ctrlKey ))
		{
			if(IsAutoRedraw())OnDraw(hWnd);
		}
	}
	void	CChart::OnMouseMoveR( HWND hWnd, POINT point, UINT ctrlKey )
	{
		if(OnMouseMove( hWnd, point, ctrlKey ))
		{
			if(IsAutoRedraw())OnDraw(hWnd);
		}
	}
	void	CChart::OnMouseLeaveR( HWND hWnd, POINT point, UINT ctrlKey )
	{
		if(OnMouseLeave( hWnd, point, ctrlKey ))
		{
			if(IsAutoRedraw())OnDraw(hWnd);
		}
	}
	void	CChart::OnMouseWheelR( HWND hWnd, POINT point, UINT ctrlKey )
	{
		if(OnMouseWheel( hWnd, point, ctrlKey ))
		{
			if(IsAutoRedraw())OnDraw(hWnd);
		}
	}
	void	CChart::OnContextMenuR( HMENU hMenu, HWND hWnd, POINT point )
	{
		if(OnContextMenu( hMenu, hWnd, point ))
		{
			if(IsAutoRedraw())OnDraw(hWnd);
		}
	}
	void	CChart::OnKeyDownR( HWND hWnd, UINT key )
	{
		if(OnKeyDown( hWnd, key ))
		{
			if(IsAutoRedraw())OnDraw(hWnd);
		}
	}

	void	CChart::OnLButtonDownR( HDC hDC, POINT point, UINT ctrlKey )
	{
		if(OnLButtonDown( hDC, point, ctrlKey ))
		{
			if(IsAutoRedraw())OnDraw(hDC);
		}
	}
	void	CChart::OnLButtonUpR( HDC hDC, POINT point, UINT ctrlKey )
	{
		if(OnLButtonUp( hDC, point, ctrlKey ))
		{
			if(IsAutoRedraw())OnDraw(hDC);
		}
	}
	void	CChart::OnLButtonDblClkR( HDC hDC, POINT point, UINT ctrlKey )
	{
		if(OnLButtonDblClk( hDC, point, ctrlKey ))
		{
			if(IsAutoRedraw())OnDraw(hDC);
		}
	}
	void	CChart::OnMouseMoveR( HDC hDC, POINT point, UINT ctrlKey )
	{
		if(OnMouseMove( hDC, point, ctrlKey ))
		{
			if(IsAutoRedraw())OnDraw(hDC);
		}
	}
	void	CChart::OnMouseLeaveR( HDC hDC, POINT point, UINT ctrlKey )
	{
		if(OnMouseLeave( hDC, point, ctrlKey ))
		{
			if(IsAutoRedraw())OnDraw(hDC);
		}
	}
	void	CChart::OnMouseWheelR( HDC hDC, POINT point, UINT ctrlKey )
	{
		if(OnMouseWheel( hDC, point, ctrlKey ))
		{
			if(IsAutoRedraw())OnDraw(hDC);
		}
	}
	void	CChart::OnContextMenuR( HMENU hMenu, HDC hDC, POINT point )
	{
		if(OnContextMenu( hMenu, hDC, point ))
		{
			if(IsAutoRedraw())OnDraw(hDC);
		}
	}
	void	CChart::OnKeyDownR( HDC hDC, UINT key )
	{
		if(OnKeyDown( hDC, key ))
		{
			if(IsAutoRedraw())OnDraw(hDC);
		}
	}

	bool	CChart::OnEvent(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
	{
		if(!m_pPara)return false;
		if(!IsReact())return false;

		POINT	point;
		point.x = GET_X_LPARAM(lParam);
		point.y = GET_Y_LPARAM(lParam);
		UINT	ctrlKey = (UINT)wParam;
		UINT	key = (UINT)wParam;
		switch(message)
		{
		case WM_LBUTTONDOWN:
			return OnLButtonDown(hWnd, point, ctrlKey);
		case WM_LBUTTONUP:
			return OnLButtonUp(hWnd, point, ctrlKey);
		case WM_LBUTTONDBLCLK:
			return OnLButtonDblClk(hWnd, point, ctrlKey);
		case WM_MOUSEMOVE:
			return OnMouseMove(hWnd, point, ctrlKey);
		case WM_MOUSELEAVE:
			return OnMouseLeave(hWnd, point, ctrlKey);
		case WM_MOUSEWHEEL:
			::ScreenToClient(hWnd, &point);
			return OnMouseWheel(hWnd, point, ctrlKey);
		case WM_CONTEXTMENU:
			return OnContextMenu(NULL, hWnd, point);
		case WM_KEYDOWN:
			return OnKeyDown(hWnd, key);
		case WM_ERASEBKGND:
			return false;
		default:
			break;
		}
		return false;
	}

	bool	CChart::OnEvent(HDC hDC, UINT message, WPARAM wParam, LPARAM lParam)
	{
		if(!m_pPara)return false;
		if(!IsReact())return false;
		
		POINT	point;
		point.x = GET_X_LPARAM(lParam);
		point.y = GET_Y_LPARAM(lParam);
		UINT	ctrlKey = (UINT)wParam;
		UINT	key = (UINT)wParam;
		switch(message)
		{
		case WM_LBUTTONDOWN:
			return OnLButtonDown(hDC, point, ctrlKey);
		case WM_LBUTTONUP:
			return OnLButtonUp(hDC, point, ctrlKey);
		case WM_LBUTTONDBLCLK:
			return OnLButtonDblClk(hDC, point, ctrlKey);
		case WM_MOUSEMOVE:
			return OnMouseMove(hDC, point, ctrlKey);
		case WM_MOUSELEAVE:
			return OnMouseLeave(hDC, point, ctrlKey);
		case WM_MOUSEWHEEL:
		{
			/* [FIX HD3] A double-buffered/printing DC has no window.
			   Fall back to the chart's own HWND (SetWnd/GetWnd) so the
			   wheel point is still converted to client coordinates.
			   Braces avoid C2360/C2361 on hWheelWnd. */
			HWND hWheelWnd = WindowFromDC(hDC);
			if(!hWheelWnd)hWheelWnd = GetWnd();
			if(hWheelWnd)::ScreenToClient(hWheelWnd, &point);
			return OnMouseWheel(hDC, point, ctrlKey);
		}
		case WM_CONTEXTMENU:
			return OnContextMenu(NULL, hDC, point);
		case WM_KEYDOWN:
			return OnKeyDown(hDC, key);
		case WM_ERASEBKGND:
			return false;
		default:
			break;
		}
		return false;
	}

	void	CChart::Interactive(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
	{	
		if(OnEvent(hWnd, message, wParam, lParam))
		{
			if(!IsAutoRedraw())return;

			if(IsDirectRedraw())
			{
				OnDraw(hWnd);
			}
			else
			{
				RECT rect;
				if(IsRectConfined())rect = GetConfineRect();
				else GetClientRect(hWnd, &rect);
				InvalidateRect(hWnd, &rect, FALSE);
				//UpdateWindow(hWnd);
			}
		}
	}

	void	CChart::Interactive(HDC hDC, UINT message, WPARAM wParam, LPARAM lParam)
	{	
		if(OnEvent(hDC, message, wParam, lParam))
		{
			if(!IsAutoRedraw())return;
			
			if(IsDirectRedraw())
			{
				OnDraw(hDC);
			}
			else
			{
				RECT rect;
				if(IsRectConfined())rect = GetConfineRect();
				else GetClientRect(WindowFromDC(hDC), &rect);
				InvalidateRect(WindowFromDC(hDC), &rect, FALSE);
				//UpdateWindow(WindowFromDC(hDC));
			}
		}
	}

	void	CChart::SetPluginMenu(void	(*fcnAddPluginMenu)(void *plot, HMENU addMenu, void *pPara ), int (*fcnInterpretPluginMenu)(void *plot, HWND hWnd, int result, void *pPara ), void *pParaAdd, void *pParaInt)
	{
		if(!fcnAddPluginMenu || !fcnInterpretPluginMenu)
			return;

		SuffixT_A(->m_fcnAddPluginMenu = (FcnAddPluginPopupMenu *)fcnAddPluginMenu);
		SuffixT_A(->m_fcnInterpretPluginMenu = (FcnInterpretPluginPopupMenu *)fcnInterpretPluginMenu);
		SuffixT_A(->m_pParaAddPluginMenu = pParaAdd);
		SuffixT_A(->m_pParaInterpretPluginMenu = pParaInt); 
	}

	void	CChart::SetPluginMenuOnly(bool bPmOnly)
	{
		SuffixT_A(->m_bPluginMenuOnly = bPmOnly);
	}

	void	CChart::SetDefMenus(bool bShow)
	{
		SuffixT_A(->m_bContextMenu = bShow);
	}

	void	CChart::SetUserDrawingFunc(void	(*fcnUserDrawing)(void *plot, HDC hDC, const RECT &clientRect, const RECT &plotRect, void *pPara ), void *pPara)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		SuffixT_A_NR3D(->SetFcnUserDrawing((FcnUserDrawing*)fcnUserDrawing));
		SuffixT_A_NR3D(->SetParaUserDrawing(pPara));
	}

	void	CChart::SetUserDrawingFunc(void	(*fcnUserDrawing)(void *plot, HDC hDC, const RECT &clientRect, const RECT &plotRect, void *pPara ), void *pPara, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))
			return;

		if(IsSingleLayer(m_pPara->nType))
			SetUserDrawingFunc(fcnUserDrawing, pPara);
		else if(IsMultiLayer(m_pPara->nType))
		{
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetFcnUserDrawing((FcnUserDrawing*)fcnUserDrawing));
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetParaUserDrawing(pPara));
		}
	}

	void		CChart::SetUserUpdateFunc(void	(*fcnUserUpdate)( void *plot, void *pPara ), void *pPara)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;

		SuffixT_A_NR3D(->SetFcnUserUpdate((FcnUserUpdate*)fcnUserUpdate));
		SuffixT_A_NR3D(->SetParaUserUpdate(pPara));
	}

	void		CChart::SetUserUpdateFunc(void	(*fcnUserUpdate)( void *plot, void *pPara ), void *pPara, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))
			return;

		if(IsSingleLayer(m_pPara->nType))
			SetUserUpdateFunc(fcnUserUpdate, pPara);
		else if(IsMultiLayer(m_pPara->nType))
		{
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetFcnUserUpdate((FcnUserUpdate*)fcnUserUpdate));
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetParaUserUpdate(pPara));
		}
	}

	void	CChart::SetPreMouseMoveFunc(bool (*fcnPreMouseMove)( void *plot, HDC hDC, POINT point, UINT ctrlKey, void *para, bool &bContinue ), void *pPara)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;

		SuffixT_A_NR3D(->SetFcnPreMouseMove(fcnPreMouseMove));
		SuffixT_A_NR3D(->SetParaPreMouseMove(pPara));
	}

	void	CChart::SetPreMouseLeaveFunc(bool (*fcnPreMouseLeave)( void *plot, HDC hDC, POINT point, UINT ctrlKey, void *para, bool &bContinue ), void *pPara)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		SuffixT_A_NR3D(->SetFcnPreMouseLeave(fcnPreMouseLeave));
		SuffixT_A_NR3D(->SetParaPreMouseLeave(pPara));
	}

	void	CChart::SetPreMouseWheelFunc(bool (*fcnPreMouseWheel)( void *plot, HDC hDC, POINT point, UINT ctrlKey, void *para, bool &bContinue ), void *pPara)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		SuffixT_A_NR3D(->SetFcnPreMouseWheel(fcnPreMouseWheel));
		SuffixT_A_NR3D(->SetParaPreMouseWheel(pPara));
	}

	void	CChart::SetPreLButtonDownFunc(bool (*fcnPreLButtonDown)( void *plot, HDC hDC, POINT point, UINT ctrlKey, void *para, bool &bContinue ), void *pPara)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;

		SuffixT_A_NR3D(->SetFcnPreLButtonDown(fcnPreLButtonDown));
		SuffixT_A_NR3D(->SetParaPreLButtonDown(pPara));
	}

	void	CChart::SetPreKeyDownFunc(bool (*fcnPreKeyDown)( void *plot, HDC hDC, UINT key, void *para, bool &bContinue ), void *pPara)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;

		SuffixT_A_NR3D(->SetFcnPreKeyDown(fcnPreKeyDown));
		SuffixT_A_NR3D(->SetParaPreKeyDown(pPara));
	}

	void	CChart::SetPreLButtonUpFunc(bool (*fcnPreLButtonUp)( void *plot, HDC hDC, POINT point, UINT ctrlKey, void *para, bool &bContinue ), void *pPara)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;

		SuffixT_A_NR3D(->SetFcnPreLButtonUp(fcnPreLButtonUp));
		SuffixT_A_NR3D(->SetParaPreLButtonUp(pPara));
	}

	void	CChart::SetPreLButtonDblClkFunc(bool (*fcnPreLButtonDblClk)( void *plot, HDC hDC, POINT point, UINT ctrlKey, void *para, bool &bContinue ), void *pPara)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;

		SuffixT_A_NR3D(->SetFcnPreLButtonDblClk(fcnPreLButtonDblClk));
		SuffixT_A_NR3D(->SetParaPreLButtonDblClk(pPara));
	}

	void	CChart::SetPostMouseMoveFunc(bool (*fcnPostMouseMove)( void *plot, HDC hDC, POINT point, UINT ctrlKey, void *para, bool &bContinue ), void *pPara)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;

		SuffixT_A_NR3D(->SetFcnPostMouseMove(fcnPostMouseMove));
		SuffixT_A_NR3D(->SetParaPostMouseMove(pPara));
	}

	void	CChart::SetPostMouseLeaveFunc(bool (*fcnPostMouseLeave)( void *plot, HDC hDC, POINT point, UINT ctrlKey, void *para, bool &bContinue ), void *pPara)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		SuffixT_A_NR3D(->SetFcnPostMouseLeave(fcnPostMouseLeave));
		SuffixT_A_NR3D(->SetParaPostMouseLeave(pPara));
	}

	void	CChart::SetPostMouseWheelFunc(bool (*fcnPostMouseWheel)( void *plot, HDC hDC, POINT point, UINT ctrlKey, void *para, bool &bContinue ), void *pPara)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		SuffixT_A_NR3D(->SetFcnPostMouseWheel(fcnPostMouseWheel));
		SuffixT_A_NR3D(->SetParaPostMouseWheel(pPara));
	}

	void	CChart::SetPostLButtonDownFunc(bool (*fcnPostLButtonDown)( void *plot, HDC hDC, POINT point, UINT ctrlKey, void *para, bool &bContinue ), void *pPara)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;

		SuffixT_A_NR3D(->SetFcnPostLButtonDown(fcnPostLButtonDown));
		SuffixT_A_NR3D(->SetParaPostLButtonDown(pPara));
	}

	void	CChart::SetPostLButtonUpFunc(bool (*fcnPostLButtonUp)( void *plot, HDC hDC, POINT point, UINT ctrlKey, void *para, bool &bContinue ), void *pPara)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;

		SuffixT_A_NR3D(->SetFcnPostLButtonUp(fcnPostLButtonUp));
		SuffixT_A_NR3D(->SetParaPostLButtonUp(pPara));
	}

	void	CChart::SetPostLButtonDblClkFunc(bool (*fcnPostLButtonDblClk)( void *plot, HDC hDC, POINT point, UINT ctrlKey, void *para, bool &bContinue ), void *pPara)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;

		SuffixT_A_NR3D(->SetFcnPostLButtonDblClk(fcnPostLButtonDblClk));
		SuffixT_A_NR3D(->SetParaPostLButtonDblClk(pPara));
	}

	void	CChart::SetPostKeyDownFunc(bool (*fcnPostKeyDown)( void *plot, HDC hDC, UINT key, void *para, bool &bContinue ), void *pPara)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;

		SuffixT_A_NR3D(->SetFcnPostKeyDown(fcnPostKeyDown));
		SuffixT_A_NR3D(->SetParaPostKeyDown(pPara));
	}

	void	CChart::SetContourUserAction(void (*fcnUserAction)(void *pPara), void *pPara)
	{
		if(!m_pPara)return;
		if(!m_pPara->pPlot)return;
		if(m_pPara->nType!=kTypeContourLine && m_pPara->nType!=kTypeContourMap && m_pPara->nType!=kTypeContour)
			return;
		if(m_pPara->nType==kTypeContourLine)
		{
			((CContourLinePlotImplI *)m_pPara->pPlot)->SetFcnUserInitAction(*fcnUserAction, pPara);
		}
		else if(m_pPara->nType==kTypeContourMap)
		{
			((CCloudPlotImplI *)m_pPara->pPlot)->SetFcnUserInitAction(*fcnUserAction, pPara);
		}
		else
		{
			((CContourPlotImplI *)m_pPara->pPlot)->SetFcnUserInitAction(*fcnUserAction, pPara);
		}
	}

	int		CChart::GetContourInitSteps()
	{
		if(!m_pPara)return 0;
		if(!m_pPara->pPlot)return 0;
		if(m_pPara->nType!=kTypeContourLine && m_pPara->nType!=kTypeContourMap && m_pPara->nType!=kTypeContour)
			return 0;
		if(m_pPara->nType==kTypeContourLine)
		{
			return ((CContourLinePlotImplI *)m_pPara->pPlot)->GetInitSteps();
		}
		else if(m_pPara->nType==kTypeContourMap)
		{
			return ((CCloudPlotImplI *)m_pPara->pPlot)->GetInitSteps();
		}
		else
		{
			return ((CContourPlotImplI *)m_pPara->pPlot)->GetInitSteps();
		}
	}

	void	CChart::SetContourChanged(bool bChanged)
	{
		if(!m_pPara)return;
		if(!m_pPara->pPlot)return;
		if(m_pPara->nType!=kTypeContourLine && m_pPara->nType!=kTypeContourMap && m_pPara->nType!=kTypeContour)
			return;
		if(m_pPara->nType==kTypeContourLine)
		{
			((CContourLinePlotImplI *)m_pPara->pPlot)->SetContourChanged(bChanged);
		}
		else if(m_pPara->nType==kTypeContourMap)
		{
			((CCloudPlotImplI *)m_pPara->pPlot)->SetContourChanged(bChanged);
		}
		else
		{
			((CContourPlotImplI *)m_pPara->pPlot)->SetContourChanged(bChanged);
		}
	}

	int		CChart::GetPlotIndexByMousePos(POINT point)
	{
		if(!m_pPara)return -1;
		if(m_pPara->nType<kTypeSplit || m_pPara->nType>kTypeLayered)return -1;

		switch(m_pPara->nType)
		{
		case kTypeSplit:
			return ((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetPlotIndex(point);
		case kTypeShareX:
			return ((CShareXPlotImplI*)m_pPara->pPlot)->GetTop();
		case kTypeLayered:
			return ((CLayeredPlotImplI*)m_pPara->pPlot)->GetTop();
		default:
			return -1;
		}
		
	}

	void	CChart::SetDrawBasicAnyway(bool draw)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;

		SuffixT_A_NR3D(->SetDrawBasicAnyway(draw));
	}

	void	CChart::SetDrawBasicAnyway(bool draw, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		if(!CheckSubPlotIndex(nPlotIndex))
			return;

		if(IsSingleLayer(m_pPara->nType))
			SuffixT_S(->SetDrawBasicAnyway(draw));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetDrawBasicAnyway(draw));
	}

	void	CChart::SetDefScreen(void (*fcnDefScreen)( void *plot, HDC hDC, const RECT &plotRect, void *pPara ), void *pPara)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;

		SuffixT_A_NR3D(->SetFcnDefScreen(fcnDefScreen));
		SuffixT_A_NR3D(->SetParaDefScreen(pPara));
	}

	void	CChart::SetDefScreen(void (*fcnDefScreen)( void *plot, HDC hDC, const RECT &plotRect, void *pPara ), void *pPara, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		if(!CheckSubPlotIndex(nPlotIndex))return;

		if(IsSingleLayer(m_pPara->nType))
			SetDefScreen(fcnDefScreen, pPara);
		else if(IsMultiLayer(m_pPara->nType))
		{
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetFcnDefScreen(fcnDefScreen));
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetParaDefScreen(pPara));
		}
	}

	void	CChart::SetDefMainString(TCHAR *str)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		SuffixT_A_NR3D(->SetDefaultMain(str));
	}

	void	CChart::SetDefMainString(TCHAR *str, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		if(IsSingleLayer(m_pPara->nType))
			SetDefMainString(str);
		else if(IsMultiLayer(m_pPara->nType))
		{
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetDefaultMain(str));
		}
	}

	void	CChart::SetDefSubString(TCHAR *str)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		SuffixT_A_NR3D(->SetDefaultSub(str));
	}

	void	CChart::SetDefSubString(TCHAR *str, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		if(IsSingleLayer(m_pPara->nType))
			SetDefSubString(str);
		else if(IsMultiLayer(m_pPara->nType))
		{
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetDefaultSub(str));
		}
	}

	void	CChart::SetDefImage(HBITMAP hbm)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		SuffixT_A_NR3D(->SetDefScreenImage(hbm));
	}

	void	CChart::SetDefImage(HBITMAP hbm, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		if(IsSingleLayer(m_pPara->nType))
			SetDefImage(hbm);
		else if(IsMultiLayer(m_pPara->nType))
		{
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetDefScreenImage(hbm));
		}
	}

	void	CChart::SetDefImageWithText(bool bIAT)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		SuffixT_A_NR3D(->SetDefImageWithText(bIAT));
	}
	void	CChart::SetDefImageWithText(bool bIAT, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		if(IsSingleLayer(m_pPara->nType))
			SetDefImageWithText(bIAT);
		else if(IsMultiLayer(m_pPara->nType))
		{
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetDefImageWithText(bIAT));
		}
	}

	void	CChart::SetVirtualWidth(int width)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		SuffixT_A_NR3D(->SetVirtualWidth(width));
	}

	void	CChart::SetVirtualHeight(int height)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		SuffixT_A_NR3D(->SetVirtualHeight(height));
	}

	void	CChart::SetVirtualShrink(bool shrink)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		SuffixT_A_NR3D(->SetVirtualShrink(shrink));
	}

	void	CChart::SetVirtualMode(bool enable)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		SuffixT_A_NR3D(->SetVirtualMode(enable));
	}

	bool	CChart::CheckSubPlotIndex(int nPlotIndex)
	{
		if(!m_pPara)return false;
		
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return false;

		if(IsSingleLayer(m_pPara->nType))
			return true;
		else if(IsMultiLayer(m_pPara->nType))
		{
			if(nPlotIndex<0 || nPlotIndex>=SuffixT_M(->GetSubPlotCount()))return false;
			return true;
		}
		else if(m_pPara->nType == kType3DLine)
		{
			return true;
		}
		else
			return false;
	}

	TCHAR*	CChart::GetDescriptionByMousePos(HDC hDC, POINT point)
	{
		if(!m_pPara)return (TCHAR *)CGlobal::m_strNull.c_str();
		
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return (TCHAR *)CGlobal::m_strNull.c_str();
		
		static tstring str;

		str = SuffixT_A_NF_NR3D(->GetDescriptionByMousePos(hDC, point));
		
		return (TCHAR *)str.c_str();
	}

	void	CChart::SetTooltipType(int type)
	{
		if(!m_pPara)return;
		
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;

		SuffixT_A_NR3D(->SetPointDesType(type));
	}

	void	CChart::SetUserFcnTooltip(TCHAR	*(*fcnUserTooltip)( void *plot, const RECT &clientRect, const RECT &plotRect, POINT point, double *data, double *xRange, double *yRange, int nPointIndex, int nDataIndex, void *pPara), void *pPara)
	{
		if(!m_pPara)return;
		
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		SuffixT_A_NR3D(->SetFcnUserTooltip((FcnUserTooltip*)fcnUserTooltip, pPara));
		SuffixT_A_NR3D(->SetPointDesType(kDesCustom));
	}

	void	CChart::SetRangeZoomMode(bool zoom)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;

	//	SuffixT_A_NR3D(->SetRangeZoomMode(zoom));
		switch(m_pPara->nType)
		{
		case kTypeXY:
			((CXYPlotImplI*)m_pPara->pPlot)->SetRangeZoomMode(zoom);
			break;;
		case kTypeOscillo:
			((CFixAxisPlotImplI*)m_pPara->pPlot)->SetRangeZoomMode(zoom);
			break;
		}
	}

	void	CChart::SetRangeZoomType(int nType)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		//	SuffixT_A_NR3D(->SetRangeZoomMode(zoom));
		switch(m_pPara->nType)
		{
		case kTypeXY:
			((CXYPlotImplI*)m_pPara->pPlot)->SetRangeZoomType(nType);
			break;;
		case kTypeOscillo:
			((CFixAxisPlotImplI*)m_pPara->pPlot)->SetRangeZoomType(nType);
			break;
		}
	}

	void	CChart::SetRangeDragMode(bool drag)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		//	SuffixT_A_NR3D(->SetRangeZoomMode(zoom));
		switch(m_pPara->nType)
		{
		case kTypeXY:
			((CXYPlotImplI*)m_pPara->pPlot)->SetRangeDragMode(drag);
			break;;
		case kTypeOscillo:
			((CFixAxisPlotImplI*)m_pPara->pPlot)->SetRangeDragMode(drag);
			break;
		}
	}

	void	CChart::SetRangeDragType(int nType)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		//	SuffixT_A_NR3D(->SetRangeZoomMode(zoom));
		switch(m_pPara->nType)
		{
		case kTypeXY:
			((CXYPlotImplI*)m_pPara->pPlot)->SetRangeDragType(nType);
			break;;
		case kTypeOscillo:
			((CFixAxisPlotImplI*)m_pPara->pPlot)->SetRangeDragType(nType);
			break;
		}
	}

	void	CChart::ResetDZRanges()
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		//	SuffixT_A_NR3D(->SetRangeZoomMode(zoom));
		switch(m_pPara->nType)
		{
		case kTypeXY:
			((CXYPlotImplI*)m_pPara->pPlot)->ResetAxisStatus();
			break;;
		case kTypeOscillo:
			((CFixAxisPlotImplI*)m_pPara->pPlot)->ResetAxisStatus();
			break;
		}
	}

	void	CChart::SetZoomScrollMode(bool scroll)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		//	SuffixT_A_NR3D(->SetRangeZoomMode(zoom));
		switch(m_pPara->nType)
		{
		case kTypeXY:
			((CXYPlotImplI*)m_pPara->pPlot)->SetZoomScrollMode(scroll);
			break;;
		case kTypeOscillo:
			((CFixAxisPlotImplI*)m_pPara->pPlot)->SetZoomScrollMode(scroll);
			break;
		}
	}

	void	CChart::ResizeCurves(int nCount, int nPlotIndex)
	{
		if(!m_pPara)return;
		
		if(nPlotIndex < 0)
			return;
		
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		int subNum;
		
		if(IsSingleLayer(m_pPara->nType) && !IsFieldChart(m_pPara->nType))
		{
			SuffixT_S_NF_N3D(->ResizePlotDatas(nCount));
		}
		else if(m_pPara->nType==kTypeContourLine)
		{
			((CContourLinePlotImplI *)m_pPara->pPlot)->ResizePlotDatas(nCount);
		}
		else if(m_pPara->nType==kTypeContour)
		{
			((CContourPlotImplI *)m_pPara->pPlot)->ResizePlotDatas(nCount);
		}
		else if(m_pPara->nType==kTypeSplit)
		{
			subNum = ((CSplitPlotImplI<CXYPlotImplI> *)m_pPara->pPlot)->GetSubPlotCount();
			if(nPlotIndex>=subNum)return;
			((CSplitPlotImplI<CXYPlotImplI> *)m_pPara->pPlot)->GetSubPlot(subNum)->ResizePlotDatas(nCount);
		}
		else if(IsMultiLayer(m_pPara->nType))
		{
			subNum = SuffixT_M(->GetSubPlotCount());
			if(nPlotIndex>=subNum)return;
			SuffixT_M(->GetSubPlot(subNum)->ResizePlotDatas(nCount));
		}
	}

	int		CChart::AddCurve(double *pX, double *pY, int nLen, int nPlotIndex)
	{
		if(!m_pPara)return -1;
		if(!m_bValid)return -1;	/* [FIX W13] */
		
		if(nPlotIndex < 0)
			return -1;
		if(!pX || !pY || nLen <=0)
			return -1;
		
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return -1;
		
		int subNum;
		int dataID;

		if(IsSingleLayer(m_pPara->nType) && !IsFieldChart(m_pPara->nType))
		{
			dataID = SuffixT_S_NF_N3D(->AddCurve(pX, pY, nLen));
		}
		else if(m_pPara->nType==kTypeContourLine)
		{
			dataID = ((CContourLinePlotImplI *)m_pPara->pPlot)->AddCurve(pX, pY, nLen);
		}
		else if(m_pPara->nType==kTypeContour)
		{
			dataID = ((CContourPlotImplI *)m_pPara->pPlot)->AddCurve(pX, pY, nLen);
		}
		else if(m_pPara->nType==kTypeSplit)
		{
			subNum = ((CSplitPlotImplI<CXYPlotImplI> *)m_pPara->pPlot)->GetSubPlotCount();
			if(nPlotIndex>=subNum)return -1;
			dataID = ((CSplitPlotImplI<CXYPlotImplI> *)m_pPara->pPlot)->AddCurve(pX, pY, nLen, nPlotIndex);
		}
		else if(IsMultiLayer(m_pPara->nType))
		{
			subNum = SuffixT_M(->GetSubPlotCount());
			if(nPlotIndex>=subNum)return -1;
			dataID = SuffixT_M(->AddCurve(pX, pY, nLen, nPlotIndex));
		}
		else
		{
			dataID = -1;
		}
		return dataID;
	}

	int		CChart::AddCurve(double *pXY, int nLen, int nPlotIndex)
	{
		if(!m_pPara)return -1;
		if(!m_bValid)return -1;	/* [FIX W13] */
		
		if(nPlotIndex < 0)
			return -1;
		if(!pXY || nLen <=0)
			return -1;
		
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return -1;
		
		int subNum;
		int dataID;
		
		if(IsSingleLayer(m_pPara->nType) && !IsFieldChart(m_pPara->nType))
		{
			dataID = SuffixT_S_NF_N3D(->AddCurveMerged(pXY, nLen));
		}
		else if(m_pPara->nType==kTypeContourLine)
		{
			dataID = ((CContourLinePlotImplI *)m_pPara->pPlot)->AddCurveMerged(pXY, nLen);
		}
		else if(m_pPara->nType==kTypeContour)
		{
			dataID = ((CContourPlotImplI *)m_pPara->pPlot)->AddCurveMerged(pXY, nLen);
		}
		else if(m_pPara->nType==kTypeSplit)
		{
			subNum = ((CSplitPlotImplI<CXYPlotImplI> *)m_pPara->pPlot)->GetSubPlotCount();
			if(nPlotIndex>=subNum)return -1;
			dataID = ((CSplitPlotImplI<CXYPlotImplI> *)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->AddCurveMerged(pXY, nLen);
		}
		else if(IsMultiLayer(m_pPara->nType))
		{
			subNum = SuffixT_M(->GetSubPlotCount());
			if(nPlotIndex>=subNum)return -1;
			dataID = SuffixT_M(->GetSubPlot(nPlotIndex)->AddCurveMerged(pXY, nLen));
		}
		else
		{
			dataID = -1;
		}
		return dataID;
	}

	int		CChart::AddCurve(TCHAR **pStrTime, TCHAR *fmt, double *pY, int nLen, int nPlotIndex/* =0 */)
	{
		if(!m_pPara)return -1;
		if(!m_bValid)return -1;	/* [FIX W13] */
		if(nPlotIndex < 0)
			return -1;
		if(!pStrTime || !pY || nLen <=0)
			return -1;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return -1;

		time_t tTime;
		double *pX = new double[nLen];
		for(int i=0; i<nLen; ++i)
		{
			if(!MyStr2Time(pStrTime[i], fmt, tTime))
			{
				delete []pX;
				return -1;
			}
			pX[i] = tTime;
		}
		int dataID = AddCurve(pX, pY, nLen, nPlotIndex);
		delete []pX;

		return dataID;
	}

	int		CChart::AddCurve(int nPlotIndex)
	{
		if(!m_pPara)return -1;
		if(!m_bValid)return -1;	/* [FIX W13] */
		if(nPlotIndex < 0)
			return -1;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return -1;

		if(!CheckSubPlotIndex(nPlotIndex))return -1;
		
		int dataID = -1;
		if(IsSingleLayer(m_pPara->nType))
		{
			dataID = SuffixT_S_NF(->AddEmpty());
		}
		else if(IsMultiLayer(m_pPara->nType))
		{
			dataID = SuffixT_M(->GetSubPlot(nPlotIndex)->AddEmpty());
		}
		else if(IsReal3DChart(m_pPara->nType))
		{
			dataID = SuffixT_R3D_L(->AddEmpty());
		}
		return dataID;
	}


	int		CChart::UpdateCurve(int nDataIndex, double *pX, double *pY, int nLen, int nPlotIndex)
	{
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)return dataID;

		return UpdateCurveByID(dataID, pX, pY, nLen, nPlotIndex);
	}

	int		CChart::UpdateCurveByID(int nDataID, double *pX, double *pY, int nLen, int nPlotIndex)
	{
		if(!m_pPara)return -1;
		if(!pX || !pY || nLen <=0)
			return -1;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return -1;

		if(!CheckSubPlotIndex(nPlotIndex))
			return -1;

		int dataID = -1;
		if(m_pPara->nType==kTypeXY)
		{
			dataID = ((CXYPlotImplI*)m_pPara->pPlot)->UpdateCurve(nDataID, pX, pY,nLen);
		}
		else if(m_pPara->nType==kTypeOscillo)
		{
			dataID = ((CFixAxisPlotImplI*)m_pPara->pPlot)->UpdateCurve(nDataID, pX, pY,nLen);
		}
		else if(m_pPara->nType==kTypeContourLine)
		{
			dataID = ((CContourLinePlotImplI*)m_pPara->pPlot)->UpdateCurve(nDataID, pX, pY,nLen);
		}
		else if(m_pPara->nType==kTypeContour)
		{
			dataID = ((CContourPlotImplI*)m_pPara->pPlot)->UpdateCurve(nDataID, pX, pY,nLen);
		}
		else if(IsMultiLayer(m_pPara->nType))
		{
			dataID = SuffixT_M(->GetSubPlot(nPlotIndex)->UpdateCurve(nDataID, pX, pY, nLen));
		}
// 		if(dataID>=0)
// 		{
// 			SetXAutoRange(false);
// 			SetYAutoRange(false);
// 		}
		//LeaveCriticalSection(&g_cs);
		return dataID;
	}

	int		CChart::UpdateCurve(int nDataIndex, double *pXY, int nLen, int nPlotIndex)
	{
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)return dataID;
		
		return UpdateCurveByID(dataID, pXY, nLen, nPlotIndex);
	}

	int		CChart::UpdateCurveByID(int nDataID, double *pXY, int nLen, int nPlotIndex)
	{
		if(!m_pPara)return -1;
		if(!pXY || nLen <=0)
			return -1;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return -1;
		
		if(!CheckSubPlotIndex(nPlotIndex))
			return -1;
		
		int dataID = -1;
		if(m_pPara->nType==kTypeXY)
		{
			dataID = ((CXYPlotImplI*)m_pPara->pPlot)->UpdateCurveMerged(nDataID, pXY,nLen);
		}
		else if(m_pPara->nType==kTypeOscillo)
		{
			dataID = ((CFixAxisPlotImplI*)m_pPara->pPlot)->UpdateCurveMerged(nDataID, pXY,nLen);
		}
		else if(m_pPara->nType==kTypeContourLine)
		{
			dataID = ((CContourLinePlotImplI*)m_pPara->pPlot)->UpdateCurveMerged(nDataID, pXY,nLen);
		}
		else if(m_pPara->nType==kTypeContour)
		{
			dataID = ((CContourPlotImplI*)m_pPara->pPlot)->UpdateCurveMerged(nDataID, pXY,nLen);
		}
		else if(IsMultiLayer(m_pPara->nType))
		{
			dataID = SuffixT_M(->GetSubPlot(nPlotIndex)->UpdateCurveMerged(nDataID, pXY, nLen));
		}
		if(dataID>=0)
		{
			SetXAutoRange(false);
			SetYAutoRange(false);
		}
		//LeaveCriticalSection(&g_cs);
		return dataID;
	}

	int		CChart::UpdateCurve(int nDataIndex, double *pXY, int nLen, double *xRange, double *yRange, int nPlotIndex)
	{
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)return dataID;
		
		return UpdateCurveByID(dataID, pXY, nLen, xRange, yRange, nPlotIndex);
	}
	
	int		CChart::UpdateCurveByID(int nDataID, double *pXY, int nLen, double *xRange, double *yRange, int nPlotIndex)
	{
		if(!m_pPara)return -1;
		if(!pXY || nLen <=0)
			return -1;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return -1;
		
		if(!CheckSubPlotIndex(nPlotIndex))
			return -1;
		
		int dataID = -1;
		if(m_pPara->nType==kTypeXY)
		{
			dataID = ((CXYPlotImplI*)m_pPara->pPlot)->UpdateCurveMerged(nDataID, pXY, nLen, xRange, yRange);
		}
		else if(m_pPara->nType==kTypeOscillo)
		{
			dataID = ((CFixAxisPlotImplI*)m_pPara->pPlot)->UpdateCurveMerged(nDataID, pXY, nLen, xRange, yRange);
		}
		else if(m_pPara->nType==kTypeContourLine)
		{
			dataID = ((CContourLinePlotImplI*)m_pPara->pPlot)->UpdateCurveMerged(nDataID, pXY, nLen, xRange, yRange);
		}
		else if(m_pPara->nType==kTypeContour)
		{
			dataID = ((CContourPlotImplI*)m_pPara->pPlot)->UpdateCurveMerged(nDataID, pXY, nLen, xRange, yRange);
		}
		else if(IsMultiLayer(m_pPara->nType))
		{
			dataID = SuffixT_M(->GetSubPlot(nPlotIndex)->UpdateCurveMerged(nDataID, pXY, nLen, xRange, yRange));
		}
		if(dataID>=0)
		{
			SetXAutoRange(false);
			SetYAutoRange(false);
		}
		//LeaveCriticalSection(&g_cs);
		return dataID;
	}

	int		CChart::ReplaceCurve(int nDataIndex, double *pX, double *pY, int nLen, int nPlotIndex)
	{
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)return dataID;
		
		return ReplaceCurveByID(dataID, pX, pY, nLen, nPlotIndex);
	}

	int		CChart::ReplaceCurveByID(int nDataID, double *pX, double *pY, int nLen, int nPlotIndex)
	{
		if(!m_pPara)return -1;
		if(!pX || !pY || nLen <=0)
			return -1;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return -1;
		
		if(!CheckSubPlotIndex(nPlotIndex))
			return -1;
		
		int dataID = -1;
		if(IsSingleLineLayer(m_pPara->nType))
		{
			SuffixT_S_NF(->ReplaceCurve(nDataID, pX, pY, nLen));
		}
		else if(IsMultiLayer(m_pPara->nType))
		{
			dataID = SuffixT_M(->GetSubPlot(nPlotIndex)->ReplaceCurve(nDataID, pX, pY, nLen));
		}
		//LeaveCriticalSection(&g_cs);
		return dataID;
	}

	int		CChart::ReplaceCurve(int nDataIndex, double *pXY, int nLen, int nPlotIndex)
	{
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)return dataID;
		
		return ReplaceCurveByID(dataID, pXY, nLen, nPlotIndex);
	}
	
	int		CChart::ReplaceCurveByID(int nDataID, double *pXY, int nLen, int nPlotIndex)
	{
		if(!m_pPara)return -1;
		if(!pXY || nLen <=0)
			return -1;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return -1;
		
		if(!CheckSubPlotIndex(nPlotIndex))
			return -1;
		
		int dataID = -1;
		if(IsSingleLineLayer(m_pPara->nType))
		{
			SuffixT_S_NF(->ReplaceCurveMerged(nDataID, pXY, nLen));
		}
		else if(IsMultiLayer(m_pPara->nType))
		{
			dataID = SuffixT_M(->GetSubPlot(nPlotIndex)->ReplaceCurveMerged(nDataID, pXY, nLen));
		}
		//LeaveCriticalSection(&g_cs);
		return dataID;
	}

	int		CChart::GetIndex(int dataID, int nPlotIndex)
	{
		if(!m_pPara)return -1;
		if(nPlotIndex < 0)
			return -1;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return -1;

		if(!CheckSubPlotIndex(nPlotIndex))return -1;
		
		int index;
		if(IsSingleLayer(m_pPara->nType) && !IsFieldChart(m_pPara->nType))
			index = SuffixT_S_NF(->GetIndex(dataID));
		else if(IsMultiLayer(m_pPara->nType))
			index = SuffixT_M(->GetSubPlot(nPlotIndex)->GetIndex(dataID));
		else if(m_pPara->nType == kType3DLine)
			index = SuffixT_R3D_L(->GetIndex(dataID));
		else
			index = -1;

		return index;
	}

	int		CChart::GetDataID(int nIndex, int nPlotIndex)
	{
		if(!m_pPara)return -1;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount|| !m_pPara->pPlot)
			return -1;
		if(!CheckSubPlotIndex(nPlotIndex))return -1;
		
		int dataID;

		if(IsSingleLayer(m_pPara->nType) && !IsFieldChart(m_pPara->nType))
			dataID = SuffixT_S_NF(->GetDataID(nIndex));
		else if(IsMultiLayer(m_pPara->nType))
			dataID = SuffixT_M(->GetSubPlot(nPlotIndex)->GetDataID(nIndex));
		else if(m_pPara->nType == kType3DLine)
			dataID = SuffixT_R3D_L(->GetDataID(nIndex));
		else
			dataID = -1;
		return dataID;
	}

	void		CChart::SetDataID(int newID, int nIndex, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount|| !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		int dataID;
		
		dataID = GetDataID(nIndex, nPlotIndex);
		if(dataID<0)return;

		if(IsSingleLayer(m_pPara->nType))if(IsSingleLayer(m_pPara->nType))
		{
			SuffixT_S_NF(->SetDataID(dataID, newID));
		}
		else if(IsMultiLayer(m_pPara->nType))
		{
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetDataID(dataID, newID));
		}
		else if(m_pPara->nType == kType3DLine)
		{
			SuffixT_R3D_L(->SetDataID(dataID, newID));
		}
	}

	int		CChart::AddPoint2D(double x, double y, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return -1;
		if(!m_bValid)return -1;
		if(m_pPara->nType<0 || m_pPara->nType>=kType2DCount || !m_pPara->pPlot)
			return -1;

		if(!CheckSubPlotIndex(nPlotIndex))return -1;

		int dataID = -1;

		if(m_pPara->nType == kTypeXY || m_pPara->nType == kTypeStem || m_pPara->nType == kTypeOscillo)
			dataID = SuffixT_S_NF_N3D(->AddPoint(x, y, nDataIndex));
		else if(m_pPara->nType == kTypeContourLine)
			dataID = ((CContourLinePlotImplI*)m_pPara->pPlot)->AddPoint(x, y, nDataIndex);
		else if(m_pPara->nType == kTypeContour)
			dataID = ((CContourPlotImplI*)m_pPara->pPlot)->AddPoint(x, y, nDataIndex);
		else if(IsMultiLayer(m_pPara->nType))
			dataID = SuffixT_M(->GetSubPlot(nPlotIndex)->AddPoint(x, y, nDataIndex));
		else
			dataID = -1;
		return dataID;
	}

	int		CChart::AddPoint2D(TCHAR *strTime, TCHAR *fmt, double y, int nDataIndex/* =0 */, int nPlotIndex/* =0 */)
	{
		if(!m_pPara)return -1;
		if(!m_bValid)return -1;
		if(m_pPara->nType<0 || m_pPara->nType>=kType2DCount || !m_pPara->pPlot)
			return -1;

		if(!CheckSubPlotIndex(nPlotIndex))return -1;

		time_t x;
		if(!MyStr2Time(strTime, fmt, x))return -1;
		return AddPoint2D(x, y, nDataIndex, nPlotIndex);
	}

	int		CChart::InsertPoint2D(double x, double y, int nPos, int nDataIndex/* =0 */, int nPlotIndex/* =0 */)
	{
		if(!m_pPara)return -1;
		if(!m_bValid)return -1;	/* [FIX W13] */
		if(m_pPara->nType<0 || m_pPara->nType>=kType2DCount || !m_pPara->pPlot)
			return -1;

		if(!CheckSubPlotIndex(nPlotIndex))return -1;
		
		int dataID;

		if(m_pPara->nType == kTypeXY || m_pPara->nType == kTypeStem || m_pPara->nType == kTypeOscillo)
			dataID = SuffixT_S_NF(->InsertPoint(x, y, nPos, nDataIndex));
		else if(IsMultiLayer(m_pPara->nType))
			dataID = SuffixT_M(->GetSubPlot(nPlotIndex)->InsertPoint(x, y, nPos, nDataIndex));
		else
			dataID = -1;
		return dataID;
	}

	int		CChart::CrowdPoint2D(double x, double y, int nDataIndex/* =0 */, int nPlotIndex/* =0 */)
	{
		if(!m_pPara)return -1;
		if(!m_bValid)return -1;	/* [FIX W13] */
		if(m_pPara->nType<0 || m_pPara->nType>=kType2DCount || !m_pPara->pPlot)
			return -1;
		
		if(!CheckSubPlotIndex(nPlotIndex))return -1;
		
		int dataID;
		
		if(m_pPara->nType == kTypeXY || m_pPara->nType == kTypeStem || m_pPara->nType == kTypeOscillo)
			dataID = SuffixT_S_NF(->CrowdOutFirstPoint(x, y, nDataIndex));
		else if(IsMultiLayer(m_pPara->nType))
			dataID = SuffixT_M(->GetSubPlot(nPlotIndex)->CrowdOutFirstPoint(x, y, nDataIndex));
		else
			dataID = -1;
		return dataID;
	}

	int			CChart::AddPoint2DStable(double x, double y, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return -1;
		if(!m_bValid)return -1;
		if(m_pPara->nType<0 || m_pPara->nType>=kType2DCount || !m_pPara->pPlot)
			return -1;
		
		if(!CheckSubPlotIndex(nPlotIndex))return -1;
		
		int dataID;
		
		if(m_pPara->nType == kTypeXY || m_pPara->nType == kTypeStem || m_pPara->nType == kTypeOscillo)
			dataID = SuffixT_S_NF(->AddPointStable(x, y, nDataIndex));
		else if(IsMultiLayer(m_pPara->nType))
			dataID = SuffixT_M(->GetSubPlot(nPlotIndex)->AddPointStable(x, y, nDataIndex));
		else
			dataID = -1;
		return dataID;
	}

	int		CChart::AddPoints2D(double *pX, double *pY, int nLen, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return -1;
		if(!m_bValid)return -1;
		if(m_pPara->nType<0 || m_pPara->nType>=kType2DCount || !m_pPara->pPlot)
			return -1;
		
		if(!CheckSubPlotIndex(nPlotIndex))return -1;
		
		int dataID = -1;
		
		if(m_pPara->nType == kTypeXY || m_pPara->nType == kTypeStem || m_pPara->nType == kTypeOscillo)
			dataID = SuffixT_S_NF_N3D(->AddPoints(pX, pY, nLen, nDataIndex));
		else if(m_pPara->nType == kTypeContourLine)
			dataID = ((CContourLinePlotImplI*)m_pPara->pPlot)->AddPoints(pX, pY, nLen, nDataIndex);
		else if(m_pPara->nType == kTypeContour)
			dataID = ((CContourPlotImplI*)m_pPara->pPlot)->AddPoints(pX, pY, nLen, nDataIndex);
		else if(IsMultiLayer(m_pPara->nType))
			dataID = SuffixT_M(->GetSubPlot(nPlotIndex)->AddPoints(pX, pY, nLen, nDataIndex));
		else
			dataID = -1;
		return dataID;
	}

	int			CChart::AddPoint3D(double x, double y, double z, int nDataIndex)
	{
		if(!m_pPara)return -1;
		if(!m_bValid)return -1;	/* [FIX W13] */
		if( (m_pPara->nType<kType2DCount && m_pPara->nType!=kTypeXY3D) || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return -1;
		switch(m_pPara->nType)
		{
		case kType3DLine:
			return ((CTDLinePlotImpl *)m_pPara->pPlot)->AddPoint(x, y, z, nDataIndex);
		case kTypeXY3D:
			return ((CXY3DPlotImplI *)m_pPara->pPlot)->AddPoint(x, y, z, nDataIndex);
		}
		return -1;
	}
	int			CChart::AddCurve3D(double *pX, double *pY, double *pZ, int nLen)
	{
		if(!m_pPara)return -1;
		if(!m_bValid)return -1;	/* [FIX W13] */
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return -1;
		
		switch(m_pPara->nType)
		{
		case kType3DLine:
			return ((CTDLinePlotImpl *)m_pPara->pPlot)->AddCurve(pX, pY, pZ, nLen);
		case kTypeXY3D:
			return ((CXY3DPlotImpl *)m_pPara->pPlot)->AddCurve(pX, pY, pZ, nLen);
		}
		return -1;
	}

	void		CChart::ClearAllData()
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;

		CGlobal::MyLock();

		if(IsSingleLayer(m_pPara->nType) && !IsFieldChart(m_pPara->nType))
			ClearPlotData();
		else if(IsMultiLayer(m_pPara->nType))
		{
			int i, nPlots;
			nPlots = SuffixT_M(->GetSubPlotCount());
			if(nPlots<=0)
			{
				CGlobal::MyUnlock();	/* [FIX W01] release lock before early return */
				return;
			}
			for(i=0; i<nPlots; ++i)
			{
				ClearPlotData(i);
			}
		}
		else if(m_pPara->nType == kType3DLine)
		{
			ClearPlotData();
		}
		CGlobal::MyUnlock();
	}

	void		CChart::ClearAllDataExcept(int nDataIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;

		CGlobal::MyLock();

		if(IsSingleLayer(m_pPara->nType) && !IsFieldChart(m_pPara->nType))
			ClearPlotDataExcept(nDataIndex);
		else if(IsMultiLayer(m_pPara->nType))
		{
			int i, nPlots;
			nPlots = SuffixT_M(->GetSubPlotCount());
			if(nPlots<=0)
			{
				CGlobal::MyUnlock();	/* [FIX W01] release lock before early return */
				return;
			}
			for(i=0; i<nPlots; ++i)
			{
				ClearPlotDataExcept(nDataIndex, i);
			}
		}
		else if(m_pPara->nType == kType3DLine)
		{
			ClearPlotDataExcept(nDataIndex);
		}
		CGlobal::MyUnlock();
	}

	void		CChart::ClearPlotData(int nPlotIndex/*=0*/)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;

		if(IsSingleLayer(m_pPara->nType) && !IsFieldChart(m_pPara->nType))
			SuffixT_S_NF(->DeleteAllData());
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->DeleteAllData());//DeteleAllData());
		else if(m_pPara->nType == kType3DLine)
			SuffixT_R3D_L(->DeleteAllData());
	}

	void		CChart::ClearPlotDataExcept(int nDataIndex, int nPlotIndex/*=0*/)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;

		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)return;

		if(IsSingleLayer(m_pPara->nType) && !IsFieldChart(m_pPara->nType))
			SuffixT_S_NF(->DeleteAllDataExcept(dataID));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->DeleteAllDataExcept(dataID));//DeteleAllData());
		else if(m_pPara->nType == kType3DLine)
			SuffixT_R3D_L(->DeleteAllDataExcept(dataID));
	}

	void		CChart::ClearSingleData(int nDataIndex, int nPlotIndex/*=0*/)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;

		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)return;

		if(IsSingleLayer(m_pPara->nType) && !IsFieldChart(m_pPara->nType))
			SuffixT_S_NF(->DeleteData(dataID));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->DeleteData(dataID));//DeteleData(dataID));
		else if(m_pPara->nType == kType3DLine)
			SuffixT_R3D_L(->DeleteData(dataID));
	}

	void		CChart::EmptyAllData()
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		if(IsSingleLayer(m_pPara->nType) && !IsFieldChart(m_pPara->nType))
			EmptyPlotData();
		else if(IsMultiLayer(m_pPara->nType))
		{
			int i, nPlots;
			nPlots = SuffixT_M(->GetSubPlotCount());
			if(nPlots<=0)return;
			for(i=0; i<nPlots; ++i)
			{
				EmptyPlotData(i);
			}
		}
		else if(m_pPara->nType == kType3DLine)
		{
			EmptyPlotData();
		}
	}

	void		CChart::EmptyPlotData(int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		if(IsSingleLayer(m_pPara->nType) && !IsFieldChart(m_pPara->nType))
			SuffixT_S_NF(->EmptyAllData());
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->EmptyAllData());//DeteleAllData());
		else if(m_pPara->nType == kType3DLine)
			SuffixT_R3D_L(->EmptyAllData());
	}

	void		CChart::EmptySingleData(int nDataIndex, int nPlotIndex/*=0*/)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		int dataID = GetDataID(nDataIndex);
		if(dataID<0)return;

		if(IsSingleLayer(m_pPara->nType) && !IsFieldChart(m_pPara->nType))
			SuffixT_S_NF(->EmptyData(dataID));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->EmptyData(dataID));
		else if(m_pPara->nType == kType3DLine)
			SuffixT_R3D_L(->EmptyData(dataID));
	}

	void	CChart::SetReservedDataLength(int nLen, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;

		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->SetReservedDataLength(nLen));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetReservedDataLength(nLen));
		else if(m_pPara->nType == kType3DLine)
			SuffixT_R3D_L(->SetReservedDataLength(nLen));
	}

	int		CChart::GetDataPointsCount(int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return 0;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return 0;
		if(!CheckSubPlotIndex(nPlotIndex))return 0;

		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID < 0)
			return 0;

		if(IsSingleLayer(m_pPara->nType) && !IsFieldChart(m_pPara->nType))
			return (int)SuffixT_S_NF(->GetAbsData(nDataIndex).size());
		else if(IsMultiLayer(m_pPara->nType))
			return (int)SuffixT_M(->GetSubPlot(nPlotIndex)->GetAbsData(nDataIndex).size());
		else if(m_pPara->nType == kType3DLine)
			return (int)SuffixT_R3D_L(->GetAbsData(nDataIndex).size());
		else
			return 0;
	}

	int		CChart::GetMaxDataPointsCount(int nPlotIndex)
	{
		if(!m_pPara)return 0;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return 0;
		if(!CheckSubPlotIndex(nPlotIndex))return 0;
		
		if(GetPlotDataCount(nPlotIndex)<=0)return 0;

		int i, count, MaxCount = 0;
		for(i=0; i<GetPlotDataCount(nPlotIndex); ++i)
		{
			count = GetDataPointsCount(i, nPlotIndex);
			if(count > MaxCount)MaxCount = count;
		}
		return MaxCount;
	}

	double		CChart::GetDataPointX(int nPointIndex, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return 0.0;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return 0.0;
		if(!CheckSubPlotIndex(nPlotIndex))return 0.0;
		
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID < 0)
			return 0.0;

		if(nPointIndex<0 || nPointIndex>=GetDataPointsCount(nDataIndex, nPlotIndex))return 0.0;

		if(IsSingleLayer(m_pPara->nType) && !IsFieldChart(m_pPara->nType))
			return SuffixT_S_NF(->GetAbsData(nDataIndex)[nPointIndex].val[0]);
		else if(IsMultiLayer(m_pPara->nType))
			return SuffixT_M(->GetSubPlot(nPlotIndex)->GetAbsData(nDataIndex)[nPointIndex].val[0]);
		else
			return 0.0;
	}

	double		CChart::GetDataPointY(int nPointIndex, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return 0.0;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return 0.0;
		if(!CheckSubPlotIndex(nPlotIndex))return 0.0;
		
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID < 0)
			return 0.0;
		
		if(nPointIndex<0 || nPointIndex>=GetDataPointsCount(nDataIndex, nPlotIndex))return 0.0;
		
		if(IsSingleLayer(m_pPara->nType) && !IsFieldChart(m_pPara->nType))
			return SuffixT_S_NF(->GetAbsData(nDataIndex)[nPointIndex].val[1]);
		else if(IsMultiLayer(m_pPara->nType))
			return SuffixT_M(->GetSubPlot(nPlotIndex)->GetAbsData(nDataIndex)[nPointIndex].val[1]);
		else
			return 0.0;
	}

	bool		CChart::GetDataPoint(double data[2], int nPointIndex, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return false;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return false;
		if(!CheckSubPlotIndex(nPlotIndex))return false;
		
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID < 0)
			return false;
		
		if(nPointIndex<0 || nPointIndex>=GetDataPointsCount(nDataIndex, nPlotIndex))return false;

#if	defined(_MSC_VER) && (_MSC_VER>=1300)
		if(IsSingleLayer(m_pPara->nType) && !IsFieldChart(m_pPara->nType))
			memcpy_s(data, 2*sizeof(double), SuffixT_S_NF(->GetAbsData(nDataIndex)[nPointIndex].val), 2*sizeof(double) );
		else if(IsMultiLayer(m_pPara->nType))
			memcpy_s(data, 2*sizeof(double), SuffixT_M(->GetSubPlot(nPlotIndex)->GetAbsData(nDataIndex)[nPointIndex].val), 2*sizeof(double) );
		else
			return false;
#else
		if(IsSingleLayer(m_pPara->nType) && !IsFieldChart(m_pPara->nType))
			memcpy(data, SuffixT_S_NF(->GetAbsData(nDataIndex)[nPointIndex].val), 2*sizeof(double) );
		else if(IsMultiLayer(m_pPara->nType))
			memcpy(data, SuffixT_M(->GetSubPlot(nPlotIndex)->GetAbsData(nDataIndex)[nPointIndex].val), 2*sizeof(double) );
		else
			return false;
#endif

		return true;
	}

	bool		CChart::GetPlotData(double *pX, double *pY, int &nLen, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return false;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return false;
		if(!CheckSubPlotIndex(nPlotIndex))return false;
		
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID < 0)
			return false;
		
		
		if(IsSingleLayer(m_pPara->nType) && !IsFieldChart(m_pPara->nType))
			return SuffixT_S_NF(->GetAbsPlotDataP(nDataIndex, pX, pY, nLen));
		else if(IsMultiLayer(m_pPara->nType))
			return SuffixT_M(->GetSubPlot(nPlotIndex)->GetAbsPlotDataP(nDataIndex, pX, pY, nLen));
		else
			return false;
		
		return true;
	}

	int		CChart::RemoveSinglePoint(int nPointIndex, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return -1;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return -1;
		if(!CheckSubPlotIndex(nPlotIndex))return -1;
		
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID < 0)
			return -1;
		
		if(nPointIndex<0 || nPointIndex>=GetDataPointsCount(nDataIndex, nPlotIndex))
			return -1;

		if(IsSingleLayer(m_pPara->nType) && !IsFieldChart(m_pPara->nType))
			return SuffixT_S_NF(->RemovePoint(dataID, nPointIndex));
		else if(IsMultiLayer(m_pPara->nType))
			return SuffixT_M(->GetSubPlot(nPlotIndex)->RemovePoint(dataID, nPointIndex));
		else
			return -1;
	}

	int		CChart::RemoveFirstPoint(int nDataIndex, int nPlotIndex)
	{
		return RemoveSinglePoint(0, nDataIndex, nPlotIndex);
	}

	int		CChart::RemoveLastPoint(int nDataIndex, int nPlotIndex)
	{
		return RemoveSinglePoint(GetDataPointsCount(nDataIndex, nPlotIndex)-1, nDataIndex, nPlotIndex);
	}

	int		CChart::ReplaceSinglePoint(double x, double y, int nPointIndex, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return -1;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return -1;
		if(!CheckSubPlotIndex(nPlotIndex))return -1;
		
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID < 0)
			return -1;
		
		if(IsSingleLayer(m_pPara->nType) && !IsFieldChart(m_pPara->nType))
			return SuffixT_S_NF(->ReplacePointOnly(x, y, nPointIndex, dataID));
		else if(IsMultiLayer(m_pPara->nType))
			return SuffixT_M(->GetSubPlot(nPlotIndex)->ReplacePointOnly(x, y, nPointIndex, dataID));
		else
			return -1;
	}

	int		CChart::ReplaceFirstPoint(double x, double y, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return -1;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return -1;
		if(!CheckSubPlotIndex(nPlotIndex))return -1;
		
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID < 0)
			return -1;
			
		if(IsSingleLayer(m_pPara->nType) && !IsFieldChart(m_pPara->nType))
			return SuffixT_S_NF(->ReplaceFirstPoint(x, y, dataID));
		else if(IsMultiLayer(m_pPara->nType))
			return SuffixT_M(->GetSubPlot(nPlotIndex)->ReplaceFirstPoint(x, y, dataID));
		else
			return -1;
	}

	int		CChart::ReplaceLastPoint(double x, double y, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return -1;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return -1;
		if(!CheckSubPlotIndex(nPlotIndex))return -1;
		
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID < 0)
			return -1;
		
		if(IsSingleLayer(m_pPara->nType) && !IsFieldChart(m_pPara->nType))
			return SuffixT_S_NF(->ReplaceLastPoint(x, y, dataID));
		else if(IsMultiLayer(m_pPara->nType))
			return SuffixT_M(->GetSubPlot(nPlotIndex)->ReplaceLastPoint(x, y, dataID));
		else
			return -1;
	}

	int		CChart::SlipXValue(int nStep, int nDataIndex, int nPlotIndex/* =0 */)
	{
		if(!m_pPara)return -1;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return -1;
		if(!CheckSubPlotIndex(nPlotIndex))return -1;
		
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID < 0)
			return -1;
		
		if(IsSingleLayer(m_pPara->nType) && !IsFieldChart(m_pPara->nType))
			SuffixT_S_NF(->SlipXValue(nStep, dataID));
		else if(IsMultiLayer(m_pPara->nType))
			return SuffixT_M(->GetSubPlot(nPlotIndex)->SlipXValue(nStep, dataID));
		else
			return -1;

		return dataID;
	}

	int		CChart::SlipYValue(int nStep, int nDataIndex, int nPlotIndex/* =0 */)
	{
		if(!m_pPara)return -1;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return -1;
		if(!CheckSubPlotIndex(nPlotIndex))return -1;
		
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID < 0)
			return -1;
		
		if(IsSingleLayer(m_pPara->nType) && !IsFieldChart(m_pPara->nType))
			SuffixT_S_NF(->SlipYValue(nStep, dataID));
		else if(IsMultiLayer(m_pPara->nType))
			return SuffixT_M(->GetSubPlot(nPlotIndex)->SlipYValue(nStep, dataID));
		else
			return -1;
		
		return dataID;
	}

	int		CChart::AddPie(double value)
	{
		if(!m_pPara)return -1;
		if(m_pPara->nType!=kTypePie|| !m_pPara->pPlot)
			return -1;
		return ((CPiePlotImplI *)m_pPara->pPlot)->AddPie(value);
	}

	int		CChart::AddPie(double value, TCHAR* title)
	{
		if(!m_pPara)return -1;
		if(m_pPara->nType!=kTypePie|| !m_pPara->pPlot)
			return -1;
		int dataID = ((CPiePlotImplI *)m_pPara->pPlot)->AddPie(value);
		((CPiePlotImplI *)m_pPara->pPlot)->SetDataTitle(dataID, title);
		return dataID;
	}

	int		CChart::AddStems(double *pData, int nLen)
	{
		if(!m_pPara)return -1;
		if(m_pPara->nType!=kTypeStem|| !m_pPara->pPlot)
			return -1;
		return ((CStemPlotImplI *)m_pPara->pPlot)->AddStems(pData, nLen);
	}

	int		CChart::AddStems(double *pData, int nLen, TCHAR* title)
	{
		if(!m_pPara)return -1;
		if(m_pPara->nType!=kTypeStem|| !m_pPara->pPlot)
			return -1;
		int dataID = ((CStemPlotImplI *)m_pPara->pPlot)->AddStems(pData, nLen);
		((CStemPlotImplI *)m_pPara->pPlot)->SetDataTitle(dataID, title);
		return dataID;
	}

	int			CChart::AddSingleStem(double data, int nWhichSeries)
	{
		if(!m_pPara)return -1;
		if(m_pPara->nType!=kTypeStem || !m_pPara->pPlot)
			return -1;
		
		return ((CStemPlotImplI*)m_pPara->pPlot)->AddSingleStem(data, nWhichSeries);
	}

	void		CChart::SetFieldFcn(double (*_pFieldFcn) (double, double, void *), void *pPara)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(IsFieldChart(m_pPara->nType))
			SuffixT_F(->SetFieldFcn(_pFieldFcn, pPara));
	}

	void		CChart::SetFieldFcn(double (*_pFieldFcn) (double, double))
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;

		SuffixT_F(->SetFieldFcn(_pFieldFcn));
		
// 		if(IsFieldChart(m_pPara->nType))
// 		{
// 			switch(m_pPara->nType)
// 			{
// 			case kTypeContourLine:
// 				((CContourLinePlotImplI *)m_pPara->pPlot)->SetFieldFcn(_pFieldFcn);
// 				break;
// 			case kTypeContourMap:
// 				((CCloudPlotImplI *)m_pPara->pPlot)->SetFieldFcn(_pFieldFcn);
// 				break;
// 			case kTypeContour:
// 				((CContourPlotImplI *)m_pPara->pPlot)->SetFieldFcn(_pFieldFcn);
// 				break;
// 			case kType3DSurface:
// 				((CTDSurfacePlotImplI *)m_pPara->pPlot)->SetFieldFcn(_pFieldFcn);
// 				break;
// 			}
// 		}
	}

	#ifndef _WIN64
	void		CChart::SetFieldFcn(double (_stdcall *_pFieldFcn) (double, double, void *), void *pPara)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		SuffixT_F(->SetFieldFcn(_pFieldFcn, pPara));
		
// 		if(IsFieldChart(m_pPara->nType))
// 		{
// 			switch(m_pPara->nType)
// 			{
// 			case kTypeContourLine:
// 				((CContourLinePlotImplI *)m_pPara->pPlot)->SetFieldFcn(_pFieldFcn, pPara);
// 				break;
// 			case kTypeContourMap:
// 				((CCloudPlotImplI *)m_pPara->pPlot)->SetFieldFcn(_pFieldFcn, pPara);
// 				break;
// 			case kTypeContour:
// 				((CContourPlotImplI *)m_pPara->pPlot)->SetFieldFcn(_pFieldFcn, pPara);
// 				break;
// 			}
// 		}
	}

	void		CChart::SetFieldFcnStdcall(double (_stdcall *_pFieldFcn) (double, double, void *), void *pPara)
	{
		SetFieldFcn(_pFieldFcn, pPara);
	}

	void		CChart::SetFieldFcn(double (_stdcall *_pFieldFcn) (double, double))
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;

		SuffixT_F(->SetFieldFcn(_pFieldFcn));
		
// 		if(IsFieldChart(m_pPara->nType))
// 		{
// 			switch(m_pPara->nType)
// 			{
// 			case kTypeContourLine:
// 				((CContourLinePlotImplI *)m_pPara->pPlot)->SetFieldFcn(_pFieldFcn);
// 				break;
// 			case kTypeContourMap:
// 				((CCloudPlotImplI *)m_pPara->pPlot)->SetFieldFcn(_pFieldFcn);
// 				break;
// 			case kTypeContour:
// 				((CContourPlotImplI *)m_pPara->pPlot)->SetFieldFcn(_pFieldFcn);
// 				break;
// 			}
// 		}
	}

	void		CChart::SetFieldFcnStdcall(double (_stdcall *_pFieldFcn) (double, double))
	{
		SetFieldFcn(_pFieldFcn);
	}
	#endif

	void		CChart::SetFieldPara(void *pPara)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(IsFieldChart(m_pPara->nType))
			SuffixT_F(->SetFieldPara(pPara));
	}

	double		(*CChart::GetFieldFcn( ))( double, double, void * )
	{
		if(!m_pPara)return 0;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return 0;
		if(IsFieldChart(m_pPara->nType))
			return SuffixT_F(->GetFieldFcn());
		else
			return 0;
	}

	void		CChart::AddContourPoint(double x, double y, double h)
	{
		if(!m_pPara)return;
		if(!m_pPara->pPlot)return;

		SuffixT_F(->AddCtrlPoint(x, y, h));
// 		switch(m_pPara->nType)
// 		{
// 		case kTypeContourLine:
// 			((CContourLinePlotImplI *)m_pPara->pPlot)->AddCtrlPoint(x, y, h);
// 			break;
// 		case kTypeContourMap:
// 			((CCloudPlotImplI *)m_pPara->pPlot)->AddCtrlPoint(x, y, h);
// 			break;
// 		case kTypeContour:
// 		//	((CContourLinePlotImplI *)(CContourPlotImplI *)m_pPara->pPlot)->AddContourPoint(x, y, h);
// 		//	((CCloudPlotImplI *)(CContourPlotImplI *)m_pPara->pPlot)->AddContourPoint(x, y, h);
// 			((CContourPlotImplI *)m_pPara->pPlot)->AddCtrlPoint(x, y, h);
// 			break;
// 		default:
// 			return;
// 		}
	}

	void		CChart::ReadCtrlPoint(const TCHAR *fileName)
	{
		if(!m_pPara || !m_pPara->pPlot)return;
		SuffixT_F(->ReadPoints(fileName));
// 		switch(m_pPara->nType)
// 		{
// 		case kTypeContourLine:
// 			((CContourLinePlotImplI*)m_pPara->pPlot)->ReadPoints(fileName);
// 			break;
// 		case kTypeContourMap:
// 			((CCloudPlotImplI*)m_pPara->pPlot)->ReadPoints(fileName);
// 			break;
// 		case kTypeContour:
// 			((CContourPlotImplI*)m_pPara->pPlot)->ReadPoints(fileName);
// 			break;
// 		}
	}

	void		CChart::ReadCtrlPoint(double *pBuff, int nPoints)
	{
		if(!m_pPara || !m_pPara->pPlot)return;
		SuffixT_F(->ReadBuffer(pBuff, nPoints));
	}

	void		CChart::ReadCtrlPoint(float *pBuff, int nPoints)
	{
		if(!m_pPara || !m_pPara->pPlot)return;
		SuffixT_F(->ReadBuffer(pBuff, nPoints));
	}

	void		CChart::ClearContourPoints()
	{
		if(!m_pPara)return;
		if(!m_pPara->pPlot)return;

		SuffixT_F(->ClearCtrlPoints());
// 		switch(m_pPara->nType)
// 		{
// 		case kTypeContourLine:
// 			((CContourLinePlotImplI *)m_pPara->pPlot)->ClearCtrlPoints();
// 			break;
// 		case kTypeContourMap:
// 			((CCloudPlotImplI *)m_pPara->pPlot)->ClearCtrlPoints();
// 			break;
// 		case kTypeContour:
// 			//((CContourLinePlotImplI *)(CContourPlotImplI *)m_pPara->pPlot)->ClearCtrlPoints();
// 			//((CCloudPlotImplI *)(CContourPlotImplI *)m_pPara->pPlot)->ClearCtrlPoints();
// 			((CContourPlotImplI *)m_pPara->pPlot)->ClearCtrlPoints();
// 			break;
// 		default:
// 			return;
// 		}
	}

	int			CChart::GetCtrlPointsCount()
	{
		if(!m_pPara)return 0;
		if(!m_pPara->pPlot)return 0;

		int ret = SuffixT_SUF_RETV(->GetCtrlPointsCount());
		return ret;
	}

	bool		CChart::GetCtrlPoint(int nIndex, double &x, double &y, double &v)
	{
		if(!m_pPara)return 0;
		if(!m_pPara->pPlot)return 0;
		
		bool ret = SuffixT_SUF_RETV(->GetCtrlPoint(nIndex, x, y, v));
		return ret;
	}

	bool		CChart::GetCtrlPoint(int nIndex, double data[3])
	{
		return GetCtrlPoint(nIndex, data[0], data[1], data[2]);
	}

	double		CChart::GetCtrlPointX(int nIndex)
	{
		double x, y, v;
		if(GetCtrlPoint(nIndex, x, y, v))return x;
		return 0.0;
	}

	double		CChart::GetCtrlPointY(int nIndex)
	{
		double x, y, v;
		if(GetCtrlPoint(nIndex, x, y, v))return y;
		return 0.0;
	}

	double		CChart::GetCtrlPointV(int nIndex)
	{
		double x, y, v;
		if(GetCtrlPoint(nIndex, x, y, v))return v;
		return 0.0;
	}

	void		CChart::SetPieTitle(const TCHAR* title, int which)
	{
		if(!m_pPara)return;
		if(m_pPara->nType!=kTypePie || !m_pPara->pPlot)
			return;
		((CPiePlotImplI*)m_pPara->pPlot)->SetDataTitle(((CPiePlotImplI*)m_pPara->pPlot)->GetDataID(which), title);
	}

	void		CChart::SetPieColor(COLORREF color, int which)
	{
		if(!m_pPara)return;
		if(m_pPara->nType!=kTypePie || !m_pPara->pPlot)
			return;
		((CPiePlotImplI*)m_pPara->pPlot)->SetDataColor(((CPiePlotImplI*)m_pPara->pPlot)->GetDataID(which), color);
		((CPiePlotImplI*)m_pPara->pPlot)->SetAutoColor(((CPiePlotImplI*)m_pPara->pPlot)->GetDataID(which), false);
	}

	void		CChart::SetPieScale(double scale, int which)
	{
		if(!m_pPara)return;
		if(m_pPara->nType!=kTypePie || !m_pPara->pPlot)
			return;
		((CPiePlotImplI*)m_pPara->pPlot)->SetPieScale(scale, which);
	}

	void		CChart::SetPieScaleAll(double scale)
	{
		if(!m_pPara)return;
		if(m_pPara->nType!=kTypePie || !m_pPara->pPlot)
			return;
		((CPiePlotImplI*)m_pPara->pPlot)->SetPieScaleAll(scale);
	}

	void		CChart::SetMaxPies(int maxp)
	{
		if(!m_pPara)return;
		if(m_pPara->nType!=kTypePie || !m_pPara->pPlot)
			return;
		((CPiePlotImplI*)m_pPara->pPlot)->SetMaxPies(maxp);
	}

	void		CChart::SetPieCircle(bool circle)
	{
		if(!m_pPara)return;
		if(m_pPara->nType!=kTypePie || !m_pPara->pPlot)
			return;
		((CPiePlotImplI*)m_pPara->pPlot)->SetCircleMode(circle);
	}

	void		CChart::SetPieStartAngle(double angle)
	{
		if(!m_pPara)return;
		if(m_pPara->nType!=kTypePie || !m_pPara->pPlot)
			return;
		((CPiePlotImplI*)m_pPara->pPlot)->SetStartAngle(angle);
	}

	void		CChart::SetPieClockWize(bool cw)
	{
		if(!m_pPara)return;
		if(m_pPara->nType!=kTypePie || !m_pPara->pPlot)
			return;
		((CPiePlotImplI*)m_pPara->pPlot)->SetClockWise(cw);
	}

	LOGFONT		&CChart::GetPieTitleFont()
	{
		static LOGFONT lfFont = GetTitleFont();
		if(!m_pPara)return lfFont;
		if(m_pPara->nType!=kTypePie || !m_pPara->pPlot)
			return lfFont;
		return ((CPiePlotImplI*)m_pPara->pPlot)->GetPieTitleFont();
	}

	void		CChart::SetPieInfoShow(bool show)
	{
		if(!m_pPara)return;
		if(m_pPara->nType!=kTypePie || !m_pPara->pPlot)
			return;
		((CPiePlotImplI*)m_pPara->pPlot)->SetPieInfoShow(show);
	}
	void		CChart::SetPieInfoType(int nType)
	{
		if(!m_pPara)return;
		if(m_pPara->nType!=kTypePie || !m_pPara->pPlot)
			return;
		((CPiePlotImplI*)m_pPara->pPlot)->SetPieInfoType(nType);
	}

	void		CChart::SetStemLabel(const TCHAR* label, int which)
	{
		if(!m_pPara)return;
		if(m_pPara->nType!=kTypeStem || !m_pPara->pPlot)
			return;
		((CStemPlotImplI*)m_pPara->pPlot)->SetXLabel(label, which);
	}

	void		CChart::SetStemTitle(const TCHAR* title, int nDataIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType!=kTypeStem || !m_pPara->pPlot)
			return;
		SetDataTitle(title, nDataIndex, 0);
	}

	void		CChart::SetStemColor(COLORREF cr, int nWhichSeries)
	{
		if(!m_pPara)return;
		if(m_pPara->nType!=kTypeStem || !m_pPara->pPlot)
			return;
		if(nWhichSeries<0 || nWhichSeries>=GetPlotDataCount())return;

		((CStemPlotImplI*)m_pPara->pPlot)->GetAbsPlotData(nWhichSeries)->SetAutoColor(false);
		((CStemPlotImplI*)m_pPara->pPlot)->GetAbsPlotData(nWhichSeries)->SetDataColor(cr);
	}

	void		CChart::SetStemRatio(double ratio)
	{
		if(!m_pPara)return;
		if(m_pPara->nType!=kTypeStem || !m_pPara->pPlot)
			return;
		if(ratio <=0.0 || ratio > 1.0)return;
		
		((CStemPlotImplI*)m_pPara->pPlot)->SetRatioOccupy(ratio);
	}

	void		CChart::SetStemBase(int base)
	{
		if(!m_pPara)return;
		if(m_pPara->nType!=kTypeStem || !m_pPara->pPlot)
			return;
		if(base <=0 || base > 3)return;
		
		((CStemPlotImplI*)m_pPara->pPlot)->SetStemBase(base);
	}

	void		CChart::SetStemMaxNum(int num)
	{
		if(!m_pPara)return;
		if(m_pPara->nType!=kTypeStem || !m_pPara->pPlot)
			return;
		if(num <=1)return;
		
		((CStemPlotImplI*)m_pPara->pPlot)->SetMaxSeriesLen(num);
	}

	void		CChart::SetStemMaxGroups(int num)
	{
		if(!m_pPara)return;
		if(m_pPara->nType!=kTypeStem || !m_pPara->pPlot)
			return;
		if(num <=1)return;
		
		((CStemPlotImplI*)m_pPara->pPlot)->SetMaxSeries(num);
	}

	void		CChart::SetShowValOnTop(bool show, int nWhichSeries)
	{
		if(!m_pPara)return;
		if(m_pPara->nType!=kTypeStem || !m_pPara->pPlot)
			return;
		
		((CStemPlotImplI*)m_pPara->pPlot)->SetShowValOnTop(show, nWhichSeries);
	}

	void		CChart::SetReplaceValOnTop(bool rplc, int nWhichSeries)
	{
		if(!m_pPara)return;
		if(m_pPara->nType!=kTypeStem || !m_pPara->pPlot)
			return;
		
		((CStemPlotImplI*)m_pPara->pPlot)->SetReplaceValOnTop(rplc, nWhichSeries);
	}

	void		CChart::SetAlternateValOnTop(double *pVal, int nLen, int nWhichSeries)
	{
		if(!m_pPara)return;
		if(m_pPara->nType!=kTypeStem || !m_pPara->pPlot)
			return;
		
		((CStemPlotImplI*)m_pPara->pPlot)->SetAlternateValOnTop(pVal, nLen, nWhichSeries);
	}

	void		CChart::SetSkipSomeValOnTop(bool skip, int nWhichSeries)
	{
		if(!m_pPara)return;
		if(m_pPara->nType!=kTypeStem || !m_pPara->pPlot)
			return;

		((CStemPlotImplI*)m_pPara->pPlot)->SetSkipSomeValOnTop(skip, nWhichSeries);
	}

	void		CChart::SetSkippedValOnTop(double *pVal, int nLen, int nWhichSeries)
	{
		if(!m_pPara)return;
		if(m_pPara->nType!=kTypeStem || !m_pPara->pPlot)
			return;

		((CStemPlotImplI*)m_pPara->pPlot)->SetSkippedValOnTop(pVal, nLen, nWhichSeries);
	}

	void		CChart::AddSkippedValOnTop(double val, int nWhichSeries)
	{
		if(!m_pPara)return;
		if(m_pPara->nType!=kTypeStem || !m_pPara->pPlot)
			return;

		((CStemPlotImplI*)m_pPara->pPlot)->AddSkippedValOnTop(val, nWhichSeries);
	}

	void		CChart::SetFontHeightValOnTop(int height, int nWhichSeries)
	{
		if(!m_pPara)return;
		if(m_pPara->nType!=kTypeStem || !m_pPara->pPlot)
			return;
		
		((CStemPlotImplI*)m_pPara->pPlot)->SetLfHeightValOnTop(height, nWhichSeries);
	}

	void		CChart::SetStemDeltaMode(bool bDelta)
	{
		if(!m_pPara)return;
		if(m_pPara->nType!=kTypeStem || !m_pPara->pPlot)
			return;
		
		((CStemPlotImplI*)m_pPara->pPlot)->SetDeltaMode(bDelta);
	}

	void		CChart::SetStemAddupMode(bool bAddup)
	{
		if(!m_pPara)return;
		if(m_pPara->nType!=kTypeStem || !m_pPara->pPlot)
			return;
		
		((CStemPlotImplI*)m_pPara->pPlot)->SetAddUpMode(bAddup);
	}

	void		CChart::UpdateStemValue(double val, int nWhichStem, int nWhichSeries /* = 0 */)
	{
		if(!m_pPara)return;
		if(m_pPara->nType!=kTypeStem || !m_pPara->pPlot)
			return;
		
		((CStemPlotImplI*)m_pPara->pPlot)->UpdateStemValue(val, nWhichStem, nWhichSeries);
	}

	void		CChart::SetSingleStemColor(COLORREF cr, int nWhichStem, int nWhichSeries /* = 0 */)
	{
		if(!m_pPara)return;
		if(m_pPara->nType!=kTypeStem || !m_pPara->pPlot)
			return;
		
		((CStemPlotImplI*)m_pPara->pPlot)->SetSingleStemColor(cr, nWhichStem, nWhichSeries);
	}
	
	void		CChart::SetStemDrawCurve(bool draw, int nWhichSeries)
	{
		if(!m_pPara)return;
		if(m_pPara->nType!=kTypeStem || !m_pPara->pPlot)
			return;
		
		((CStemPlotImplI*)m_pPara->pPlot)->SetDrawCurve(draw, nWhichSeries);
	}

	void		CChart::SetStemCurveColor(COLORREF cr, int nWhichSeries)
	{
		if(!m_pPara)return;
		if(m_pPara->nType!=kTypeStem || !m_pPara->pPlot)
			return;
		
		((CStemPlotImplI*)m_pPara->pPlot)->SetStemCurveColor(cr, nWhichSeries);
	}

	void		CChart::SetStemGradientEffect(bool gradient, int nWhichSeries)
	{
		if(!m_pPara)return;
		if(m_pPara->nType!=kTypeStem || !m_pPara->pPlot)
			return;
		
		((CStemPlotImplI*)m_pPara->pPlot)->SetStemGradientEffect(gradient, nWhichSeries);

	}

	void		CChart::SetStemGradientColor0(COLORREF cr, int nWhichSeries)
	{
		if(!m_pPara)return;
		if(m_pPara->nType!=kTypeStem || !m_pPara->pPlot)
			return;
		
		((CStemPlotImplI*)m_pPara->pPlot)->SetStemGradientColor0(cr, nWhichSeries);
	}

	void		CChart::SetContourLineNum(int num)
	{
		if(!m_pPara || !m_pPara->pPlot)return;
		if(m_pPara->nType==kTypeContourLine )
			((CContourLinePlotImplI*)m_pPara->pPlot)->SetNContour(num);
		else if(m_pPara->nType==kTypeContour )
			((CContourPlotImplI*)m_pPara->pPlot)->SetNContour(num);
	}

	void		CChart::SetContourPrecision(int n)
	{
		if(!m_pPara || !m_pPara->pPlot)return;
		if(m_pPara->nType==kTypeContourLine )
			((CContourLinePlotImplI*)m_pPara->pPlot)->SetContourPrecision(n);
		else if(m_pPara->nType==kTypeContour )
			((CContourPlotImplI*)m_pPara->pPlot)->SetContourPrecision(n);
	}

	void		CChart::SetContourValueShow(bool show)
	{
		if(!m_pPara || !m_pPara->pPlot)return;
		if(m_pPara->nType==kTypeContourLine )
			((CContourLinePlotImplI*)m_pPara->pPlot)->SetDataInfoShow(show);
		else if(m_pPara->nType==kTypeContour )
			((CContourPlotImplI*)m_pPara->pPlot)->SetDataInfoShow(show);
	}

	void		CChart::SetContourPlanes(double *pPlanes, int nPlanes)
	{
		if(!m_pPara || !m_pPara->pPlot)return;
		if(m_pPara->nType==kTypeContourLine )
			((CContourLinePlotImplI*)m_pPara->pPlot)->SetPlanes(pPlanes, nPlanes);
		else if(m_pPara->nType==kTypeContour )
			((CContourPlotImplI*)m_pPara->pPlot)->SetPlanes(pPlanes, nPlanes);
	}

	void		CChart::SetMouseAddContour(bool bAdd)
	{
		if(!m_pPara || !m_pPara->pPlot)return;
		if(m_pPara->nType==kTypeContourLine )
			((CContourLinePlotImplI*)m_pPara->pPlot)->SetMouseAddContour(bAdd);
		else if(m_pPara->nType==kTypeContour )
			((CContourPlotImplI*)m_pPara->pPlot)->SetMouseAddContour(bAdd);
	}

	void		CChart::SetEnableContourHole(bool enable)
	{
		if(!m_pPara || !m_pPara->pPlot)return;
		if(m_pPara->nType==kTypeContourMap )
			((CCloudPlotImplI*)m_pPara->pPlot)->SetEnableHole(enable);
		else if(m_pPara->nType==kTypeContour )
			((CContourPlotImplI*)m_pPara->pPlot)->SetEnableHole(enable);
	}

	bool		CChart::GetContourHoleFlag()
	{
		if(!m_pPara || !m_pPara->pPlot)return false;
		if(m_pPara->nType==kTypeContourMap )
			return ((CCloudPlotImplI*)m_pPara->pPlot)->IsHoleFlag();
		else if(m_pPara->nType==kTypeContour )
			return ((CContourPlotImplI*)m_pPara->pPlot)->IsHoleFlag();
		else
			return false;
	}

	void		CChart::SetContourHoleFlag(bool flag)
	{
		if(!m_pPara || !m_pPara->pPlot)return;
		if(m_pPara->nType==kTypeContourMap )
			((CCloudPlotImplI*)m_pPara->pPlot)->SetHoleFlag(flag);
		else if(m_pPara->nType==kTypeContour )
			((CContourPlotImplI*)m_pPara->pPlot)->SetHoleFlag(flag);
	}

	void		CChart::SetContourHoleColor(COLORREF cr)
	{
		if(!m_pPara || !m_pPara->pPlot)return;
		if(m_pPara->nType==kTypeContourMap )
			((CCloudPlotImplI*)m_pPara->pPlot)->SetHoleColor(cr);
		else if(m_pPara->nType==kTypeContour )
			((CContourPlotImplI*)m_pPara->pPlot)->SetHoleColor(cr);
	}

	void		CChart::SetContourLineShow(bool show)
	{
		if(!m_pPara || !m_pPara->pPlot)return;
		if(m_pPara->nType==kTypeContour )
			((CContourPlotImplI*)m_pPara->pPlot)->SetContourLineShow(show);
	}

	void		CChart::SetContourSize(int nWidth, int nHeight)
	{
		if(!m_pPara || !m_pPara->pPlot)return;
		if(m_pPara->nType==kTypeContourMap )
			((CCloudPlotImplI*)m_pPara->pPlot)->SetContourSize(nWidth, nHeight);
		else if(m_pPara->nType==kTypeContour )
			((CContourPlotImplI*)m_pPara->pPlot)->SetContourSize(nWidth, nHeight);

		SetAutoContourSize(false);
	}

	void		CChart::SetAutoContourSize(bool bAuto)
	{
		if(!m_pPara || !m_pPara->pPlot)return;
		if(m_pPara->nType==kTypeContourMap )
			((CCloudPlotImplI*)m_pPara->pPlot)->SetAutoContourSize(bAuto);
		else if(m_pPara->nType==kTypeContour )
			((CContourPlotImplI*)m_pPara->pPlot)->SetAutoContourSize(bAuto);
	}

	void		CChart::SetMapColor1(COLORREF cr)
	{
		if(!m_pPara || !m_pPara->pPlot)return;
		if(m_pPara->nType==kTypeContourLine )
			((CContourLinePlotImplI*)m_pPara->pPlot)->SetColor1(cr);
		else if(m_pPara->nType==kTypeContourMap )
			((CCloudPlotImplI*)m_pPara->pPlot)->SetColor1(cr);
		else if(m_pPara->nType==kTypeContour )
			((CContourPlotImplI*)m_pPara->pPlot)->SetColor1(cr);
		else if(m_pPara->nType==kTypeHeatMap )
			((CHeatPlotImplI*)m_pPara->pPlot)->SetColor1(cr);
		else if(m_pPara->nType==kType3DSurface)
			((CTDSurfacePlotImplI*)m_pPara->pPlot)->SetColor1(cr);
// 		{
// 			GLfloat color[4];
// 			color[0] = GetRValue(cr)/255.0f;
// 			color[1] = GetGValue(cr)/255.0f;
// 			color[2] = GetBValue(cr)/255.0f;
// 			color[3] = 0.0f;
// 			((CTDSurfacePlotImplI*)m_pPara->pPlot)->SetColor1(color);
// 		}
	}

	void		CChart::SetMapColor2(COLORREF cr)
	{
		if(!m_pPara || !m_pPara->pPlot)return;
		if(m_pPara->nType==kTypeContourLine )
			((CContourLinePlotImplI*)m_pPara->pPlot)->SetColor2(cr);
		else if(m_pPara->nType==kTypeContourMap )
			((CCloudPlotImplI*)m_pPara->pPlot)->SetColor2(cr);
		else if(m_pPara->nType==kTypeContour )
			((CContourPlotImplI*)m_pPara->pPlot)->SetColor2(cr);
		else if(m_pPara->nType==kTypeHeatMap )
			((CHeatPlotImplI*)m_pPara->pPlot)->SetColor2(cr);
		else if(m_pPara->nType==kType3DSurface)
			((CTDSurfacePlotImplI*)m_pPara->pPlot)->SetColor2(cr);
// 		{
// 			GLfloat color[4];
// 			color[0] = GetRValue(cr)/255.0f;
// 			color[1] = GetGValue(cr)/255.0f;
// 			color[2] = GetBValue(cr)/255.0f;
// 			color[3] = 0.0f;
// 			((CTDSurfacePlotImplI*)m_pPara->pPlot)->SetColor2(color);
// 		}
	}

	void		CChart::SetMapMultiColor(bool mc)
	{
		if(!m_pPara || !m_pPara->pPlot)return;
		if(m_pPara->nType==kTypeContourLine )
			((CContourLinePlotImplI*)m_pPara->pPlot)->SetMultiColor(mc);
		else if(m_pPara->nType==kTypeContourMap )
			((CCloudPlotImplI*)m_pPara->pPlot)->SetMultiColor(mc);
		else if(m_pPara->nType==kTypeContour )
			((CContourPlotImplI*)m_pPara->pPlot)->SetMultiColor(mc);
		else if(m_pPara->nType==kTypeHeatMap )
			((CHeatPlotImplI*)m_pPara->pPlot)->SetMultiColor(mc);
		else if(m_pPara->nType==kType3DSurface)
			((CTDSurfacePlotImplI*)m_pPara->pPlot)->SetMultiColor(mc);
	}


	void		CChart::AddMapMultiColorPoint(double val, COLORREF cr)
	{
		if(!m_pPara || !m_pPara->pPlot)return;
		if(m_pPara->nType==kTypeContourLine )
			((CContourLinePlotImplI*)m_pPara->pPlot)->AddMultiColorPointRel(val, cr);
		else if(m_pPara->nType==kTypeContourMap )
			((CCloudPlotImplI*)m_pPara->pPlot)->AddMultiColorPointRel(val, cr);
		else if(m_pPara->nType==kTypeContour )
			((CContourPlotImplI*)m_pPara->pPlot)->AddMultiColorPointRel(val, cr);
		else if(m_pPara->nType==kTypeHeatMap )
			((CHeatPlotImplI*)m_pPara->pPlot)->AddMultiColorPointRel(val, cr);
		else if(m_pPara->nType==kType3DSurface)
			((CTDSurfacePlotImplI*)m_pPara->pPlot)->AddMultiColorPoint(val, cr);
// 		{
// 			GLfloat color[4];
// 			color[0] = GetRValue(cr)/255.0f;
// 			color[1] = GetGValue(cr)/255.0f;
// 			color[2] = GetBValue(cr)/255.0f;
// 			color[3] = 0.0f;
// 			((CTDSurfacePlotImplI*)m_pPara->pPlot)->AddMultiColorPoint(val, color);
// 		}
	}

	void		CChart::SetContourColorLayering(bool bLayer)
	{
		if(!m_pPara || !m_pPara->pPlot)return;
		if(m_pPara->nType==kTypeContourMap )
			((CCloudPlotImplI*)m_pPara->pPlot)->SetColorLayering(bLayer);
		else if(m_pPara->nType==kTypeContour )
			((CContourPlotImplI*)m_pPara->pPlot)->SetColorLayering(bLayer);
	}

	void		CChart::SetContourByArbPoints()
	{
		if(!m_pPara || !m_pPara->pPlot)return;
		switch(m_pPara->nType)
		{
		case kTypeContourLine:
			((CContourLinePlotImplI*)m_pPara->pPlot)->SetContourByArbPoints();
			break;
		case kTypeContourMap:
			((CCloudPlotImplI*)m_pPara->pPlot)->SetContourByArbPoints();
			break;
		case kTypeContour:
			((CContourPlotImplI*)m_pPara->pPlot)->SetContourByArbPoints();
			break;
		case kType3DSurface:
			((CTDSurfacePlotImplI*)m_pPara->pPlot)->SetSurfaceByArbPoints();
			break;
		}
	}

	// 设置由数据点输入时，采用的插值方法
	void		CChart::SetContourInterplateMethod(int nMethod)
	{
		if(!m_pPara || !m_pPara->pPlot)return;
		switch(m_pPara->nType)
		{
		case kTypeContourLine:
			((CContourLinePlotImplI*)m_pPara->pPlot)->SetInterpolateMethod(nMethod);
			break;
		case kTypeContourMap:
			((CCloudPlotImplI*)m_pPara->pPlot)->SetInterpolateMethod(nMethod);
			break;
		case kTypeContour:
			((CContourPlotImplI*)m_pPara->pPlot)->SetInterpolateMethod(nMethod);
			break;
		case kType3DSurface:
			((CTDSurfacePlotImplI*)m_pPara->pPlot)->SetInterpolateMethod(nMethod);
			break;
		}
	}

	void		CChart::CreateContour()
	{
		if(!m_pPara || !m_pPara->pPlot)return;
		switch(m_pPara->nType)
		{
		case kTypeContourLine:
			((CContourLinePlotImplI*)m_pPara->pPlot)->CreateContour();
			break;
		case kTypeContourMap:
			((CCloudPlotImplI*)m_pPara->pPlot)->CreateImage();
			break;
		case kTypeContour:
			((CContourPlotImplI*)m_pPara->pPlot)->CreateContour();
			((CContourPlotImplI*)m_pPara->pPlot)->CreateImage();
			break;
		}
	}

	void		CChart::SetGrided(bool grided)
	{
		if(!m_pPara || !m_pPara->pPlot)return;
		SuffixT_SUF(->SetGrided(grided));
	}

	bool		CChart::SetGrids(double *pXGrids, int nxLen, double *pYGrids, int nyLen, double *pHeights, int nhLen)
	{
		if(!m_pPara || !m_pPara->pPlot)return false;
		bool ret = SuffixT_SUF_RETV(->SetGrids(pXGrids, nxLen, pYGrids, nyLen, pHeights, nhLen));
		return ret;
	}

	bool		CChart::SetGrids(double x1, double xstep, int xsteps, double y1, double ystep, int ysteps, double *pHeights, int nhLen)
	{
		if(!m_pPara || !m_pPara->pPlot)return false;
		bool ret = SuffixT_SUF_RETV(->SetGrids(x1, xstep, xsteps, y1, ystep, ysteps, pHeights, nhLen));
		return ret;
	}

	void		CChart::InitGrids(int nX, int nY)
	{
		if(!m_pPara || !m_pPara->pPlot)return;
		SuffixT_SUF(->InitGrids(nX, nY));
	}

	void		CChart::SetAXGrid(double val, int nIndex)
	{
		if(!m_pPara || !m_pPara->pPlot)return;
		SuffixT_SUF(->SetAXGrid(val, nIndex));
	}

	void		CChart::SetAYGrid(double val, int nIndex)
	{
		if(!m_pPara || !m_pPara->pPlot)return;
		SuffixT_SUF(->SetAYGrid(val, nIndex));
	}

	void		CChart::SetAHeight(double height, int ix, int iy)
	{
		if(!m_pPara || !m_pPara->pPlot)return;
		SuffixT_SUF(->SetAHeight(height, ix, iy));
	}

	int			CChart::GetXGridsSize()
	{
		if(!m_pPara || !m_pPara->pPlot)return false;
		int ret = SuffixT_SUF_RETV(->GetXGridsSize());
		return ret;
	}

	int			CChart::GetYGridsSize()
	{
		if(!m_pPara || !m_pPara->pPlot)return false;
		int ret = SuffixT_SUF_RETV(->GetYGridsSize());
		return ret;
	}

	double		CChart::GetAHeight(int ix, int iy)
	{
		if(!m_pPara || !m_pPara->pPlot)return false;
		double ret = SuffixT_SUF_RETV(->GetAHeight(ix, iy));
		return ret;
	}

	bool		CChart::ReadCtrlPointGrided(double *pBuff, int nPoints)
	{
		if(!m_pPara || !m_pPara->pPlot)return false;
		bool ret = SuffixT_SUF_RETV(->ReadGridedBuffer(pBuff, nPoints));
		return ret;
	}
	

	void		CChart::SetRightAxisAsLegend(bool as)
	{
		if(!m_pPara || !m_pPara->pPlot)return;
		switch(m_pPara->nType)
		{
		case kTypeContourMap:
			((CCloudPlotImplI*)m_pPara->pPlot)->SetRightAxisAsLegend(as);
			break;
		case kTypeContour:
			((CContourPlotImplI*)m_pPara->pPlot)->SetRightAxisAsLegend(as);
			break;
		case kTypeHeatMap:
			((CHeatPlotImplI*)m_pPara->pPlot)->SetRightAxisAsLegend(as);
			break;
		}
	}

	void		CChart::SetTopAxisAsLegend(bool as)
	{
		if(!m_pPara || !m_pPara->pPlot)return;
		switch(m_pPara->nType)
		{
		case kTypeContourMap:
			((CCloudPlotImplI*)m_pPara->pPlot)->SetTopAxisAsLegend(as);
			break;
		case kTypeContour:
			((CContourPlotImplI*)m_pPara->pPlot)->SetTopAxisAsLegend(as);
			break;
		case kTypeHeatMap:
			((CHeatPlotImplI*)m_pPara->pPlot)->SetTopAxisAsLegend(as);
			break;
		}
	}

	void		CChart::SetContourRange(double xl, double xu, double yl, double yu)
	{
		if(!m_pPara || !m_pPara->pPlot)return;
		SuffixT_F(->SetContourRange(xl, xu, yl, yu));
// 		switch(m_pPara->nType)
// 		{
// 		case kTypeContourLine:
// 			((CContourLinePlotImplI*)m_pPara->pPlot)->SetContourRange(xl, xu, yl, yu);
// 			break;
// 		case kTypeContourMap:
// 			((CCloudPlotImplI*)m_pPara->pPlot)->SetContourRange(xl, xu, yl, yu);
// 			break;
// 		case kTypeContour:
// 			((CContourPlotImplI*)m_pPara->pPlot)->SetContourRange(xl, xu, yl, yu);
// 			break;
// 		}
	}
	void		CChart::SetContourSameRange(bool bSame)
	{
		if(!m_pPara || !m_pPara->pPlot)return;
		SuffixT_S_F(->SetSameRange(bSame));
// 		switch(m_pPara->nType)
// 		{
// 		case kTypeContourLine:
// 			((CContourLinePlotImplI*)m_pPara->pPlot)->SetSameRange(bSame);
// 			break;
// 		case kTypeContourMap:
// 			((CCloudPlotImplI*)m_pPara->pPlot)->SetSameRange(bSame);
// 			break;
// 		case kTypeContour:
// 			((CContourPlotImplI*)m_pPara->pPlot)->SetSameRange(bSame);
// 			break;
// 		}
	}
	void		CChart::SetZRange(double zl, double zu)
	{
		if(!m_pPara || !m_pPara->pPlot)return;
		SuffixT_3D(->SetZRange(zl, zu));
		SuffixT_3D(->SetZRangeSet(true));
	}

	void	CChart::SetHeatDimension(int width, int height)
	{
		if(!m_pPara || !m_pPara->pPlot)return;
		if(m_pPara->nType!=kTypeHeatMap)
			return;
		((CHeatPlotImplI*)m_pPara->pPlot)->SetHeatDimension(width, height);
	}

	void	CChart::SetHeatData(double val, int iRow, int iCol)
	{
		if(!m_pPara || !m_pPara->pPlot)return;
		if(m_pPara->nType!=kTypeHeatMap)
			return;
		((CHeatPlotImplI*)m_pPara->pPlot)->SetHeatData(val, iRow, iCol);
	}

	void	CChart::SetMapRange(double low, double high)
	{
		if(!m_pPara || !m_pPara->pPlot)return;
		if(m_pPara->nType!=kTypeHeatMap && m_pPara->nType!=kTypeContourMap && m_pPara->nType!=kTypeContour && m_pPara->nType!=kTypeContourLine && m_pPara->nType!=kType3DSurface)
			return;
		if(m_pPara->nType==kTypeHeatMap)
		{
			((CHeatPlotImplI*)m_pPara->pPlot)->SetMapRange(low, high);
		}
		else if(m_pPara->nType==kTypeContourLine)
		{
			((CContourLinePlotImplI*)m_pPara->pPlot)->SetMapRange(low, high);
		}
		else if(m_pPara->nType==kTypeContourMap)
		{
			((CCloudPlotImplI*)m_pPara->pPlot)->SetMapRange(low, high);
		}
		else if(m_pPara->nType==kTypeContour)
		{
			((CContourPlotImplI*)m_pPara->pPlot)->SetMapRange(low, high);
		}
		else if(m_pPara->nType==kType3DSurface)
		{
			((CTDSurfacePlotImplI*)m_pPara->pPlot)->SetZDataRange(low, high);
		}

		//SetAutoMapRange(false);
	}

	void	CChart::SetAutoMapRange(bool bAt)
	{
		if(!m_pPara || !m_pPara->pPlot)return;
		if(m_pPara->nType!=kTypeHeatMap && m_pPara->nType!=kTypeContourMap && m_pPara->nType!=kTypeContour && m_pPara->nType!=kTypeContourLine && m_pPara->nType!=kType3DSurface)
			return;
		if(m_pPara->nType==kTypeHeatMap)
		{
			((CHeatPlotImplI*)m_pPara->pPlot)->SetAutoMapRange(bAt);
		}
		else if(m_pPara->nType==kTypeContourLine)
		{
			((CContourLinePlotImplI*)m_pPara->pPlot)->SetAutoMapRange(bAt);
		}
		else if(m_pPara->nType==kTypeContourMap)
		{
			((CCloudPlotImplI*)m_pPara->pPlot)->SetAutoMapRange(bAt);
		}
		else if(m_pPara->nType==kTypeContour)
		{
			((CContourPlotImplI*)m_pPara->pPlot)->SetAutoMapRange(bAt);
		}
// 		else if(m_pPara->nType==kType3DSurface)
// 		{
// 			((CTDSurfacePlotImplI*)m_pPara->pPlot)->SetAutoMapRange(bAt);
// 		}
	}

	void	CChart::GetMapRange(double *range)
	{
		if(!m_pPara || !m_pPara->pPlot)return;
		if(m_pPara->nType!=kTypeHeatMap && m_pPara->nType!=kTypeContourMap && m_pPara->nType!=kTypeContour && m_pPara->nType!=kTypeContourLine && m_pPara->nType!=kType3DSurface)
			return;
		if(m_pPara->nType==kTypeHeatMap)
		{
			((CHeatPlotImplI*)m_pPara->pPlot)->GetMapRange(range, 1);
		}
		else if(m_pPara->nType==kTypeContourLine)
		{
			((CContourLinePlotImplI*)m_pPara->pPlot)->GetMapRange(range, 1);
		}
		else if(m_pPara->nType==kTypeContourMap)
		{
			((CCloudPlotImplI*)m_pPara->pPlot)->GetMapRange(range, 1);
		}
		else if(m_pPara->nType==kTypeContour)
		{
			((CContourPlotImplI*)m_pPara->pPlot)->GetMapRange(range, 1);
		}
		else if(m_pPara->nType==kType3DSurface)
		{
			((CTDSurfacePlotImplI*)m_pPara->pPlot)->GetZDataRange(range);
		}
	}


	int		CChart::AddLayer()
	{
		if(!m_pPara)return -1;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return -1;
		
		int	nLayers;
		switch(m_pPara->nType)
		{
		case kTypeShareX:
			nLayers = ((CShareXPlotImplI*)m_pPara->pPlot)->AddLayer();
			return nLayers;
		case kTypeLayered:
			nLayers = ((CLayeredPlotImplI*)m_pPara->pPlot)->AddLayer();
			return nLayers;
		default:
			return -1;
		}
	}

	void	CChart::ResizePlots(int mode, int nRows, int nCols)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;

		if(nRows<=0 || nCols<=0)return;
		
		switch(m_pPara->nType)
		{
		case kTypeSplit:
			((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->ResizePlots(mode, nRows, nCols);
			return;
		default:
			return;
		}
	}

	void	CChart::ResizePlots(int nLayers)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(nLayers<=0)
			return;
		
		switch(m_pPara->nType)
		{
		case kTypeLayered:
			((CLayeredPlotImplI*)m_pPara->pPlot)->ResizePlots(nLayers);
			return;
		case kTypeShareX:
			((CShareXPlotImplI*)m_pPara->pPlot)->ResizePlots(nLayers);
			return;
		}
	}

	bool	CChart::ResizeSplit(CChart *pChart, int nSubPlots)
	{
		if(!pChart)return false;
		if(!pChart->GetPara())return false;
		if(pChart->GetType()!=kTypeSplit)return false;
		
		if(nSubPlots <= 1)
		{
			pChart->ResizePlots(kSplitNot, nSubPlots, 1);
		}
		else if(nSubPlots == 3)
		{
			pChart->ResizePlots(kSplit3L2R1, nSubPlots, 1);
		}
		else if(nSubPlots == 4)
		{
			pChart->ResizePlots(kSplitNM, 2, 2);
		}
		else// if(plotcount == 2 || plotcount > 4)
		{
			pChart->ResizePlots(kSplitNM, 1, nSubPlots);
		}
		return true;
	}

	int		CChart::GetSubPlotCount()
	{
		if(!m_pPara)return 0;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return 0;

		if(IsMultiLayer(m_pPara->nType))
			return SuffixT_M(->GetSubPlotCount());
		else
			return 0;
	}

	int		CChart::GetTop()
	{
		if(!m_pPara)return -1;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return -1;
		
		if(IsMultiLayer(m_pPara->nType))
			return SuffixT_M(->GetTop());
		else
			return -1;
	}

	void	CChart::SetUniteLayerColor(bool bUnite)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		switch(m_pPara->nType)
		{
		case kTypeLayered:
			((CLayeredPlotImplI*)m_pPara->pPlot)->SetUniteLayerColor(bUnite);
			return;
		case kTypeShareX:
			((CShareXPlotImplI*)m_pPara->pPlot)->SetUniteLayerColor(bUnite);
			return;
		}
	}

	void	CChart::SetExcludeDataWhenUniteColor(bool bExclude, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;

		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		switch(m_pPara->nType)
		{
		case kTypeLayered:
			((CLayeredPlotImplI*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->SetExcludeDataWhenUniteColor(bExclude);
			return;
		case kTypeShareX:
			((CShareXPlotImplI*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->SetExcludeDataWhenUniteColor(bExclude);
			return;
		}
	}

	int		CChart::GetPlotDataCount(int nPlotIndex/* =0 */)
	{
		if(!m_pPara)return 0;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return 0;

		if(!CheckSubPlotIndex(nPlotIndex))return 0;

		if(IsSingleLayer(m_pPara->nType) && !IsFieldChart(m_pPara->nType))
			return SuffixT_S_NF(->GetPlotDataCount());
		else if(IsMultiLayer(m_pPara->nType))
			return SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotDataCount());
		else
			return 0;
	}

	void		CChart::SetDataReact(bool react, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;

		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_NF(->GetPlotData(dataID)->SetReact(react));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->SetReact(react));
	}

	void		CChart::SetDataForceGdiPlus(bool bForce, int nDataIndex, int nPlotIndex/* =0 */)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;
		
		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_NF(->GetPlotData(dataID)->SetForceGdiPlus(bForce));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->SetForceGdiPlus(bForce));
	}

	const TCHAR*		CChart::GetDataTitle(int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return (TCHAR *)CGlobal::m_strNull.c_str();
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return (TCHAR *)CGlobal::m_strNull.c_str();

		if(!CheckSubPlotIndex(nPlotIndex))return (TCHAR *)CGlobal::m_strNull.c_str();
		
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return (TCHAR *)CGlobal::m_strNull.c_str();

		if(IsSingleLineLayer(m_pPara->nType))
			return SuffixT_S_NF(->GetDataTitle(dataID).c_str());
		else if(IsMultiLayer(m_pPara->nType))
			return SuffixT_M(->GetSubPlot(nPlotIndex)->GetDataTitle(dataID).c_str());
		else if(m_pPara->nType == kType3DLine)
			return SuffixT_R3D_L(->GetDataTitle(dataID).c_str());
		else 
			return (TCHAR *)CGlobal::m_strNull.c_str();
	}

	void		CChart::SetDataTitle(const TCHAR* title, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;

		if(IsSingleLayer(m_pPara->nType) && !IsFieldChart(m_pPara->nType))
			SuffixT_S_NF(->SetDataTitle(dataID, title));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetDataTitle(dataID, title));
		else if(m_pPara->nType == kType3DLine)
			SuffixT_R3D_L(->SetDataTitle(dataID, title));
	}

	void		CChart::SetDataTitleShow(bool bShow, int nDataIndex, int nPlotIndex/* =0 */)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;
		
		if(IsSingleLayer(m_pPara->nType) && !IsFieldChart(m_pPara->nType))
			SuffixT_S_NF(->SetDataTitleShow(dataID, bShow));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetDataTitleShow(dataID, bShow));
		else if(m_pPara->nType == kType3DLine)
			SuffixT_R3D_L(->SetDataTitleShow(dataID, bShow));
	}

	void		CChart::SetDataTitleAlignment(int nAlign, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;
		
		if(IsSingleLayer(m_pPara->nType) && !IsFieldChart(m_pPara->nType))
			SuffixT_S_NF(->GetPlotData(dataID)->SetTitleAlignment(nAlign));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->SetTitleAlignment(nAlign));
		else if(m_pPara->nType == kType3DLine)
			SuffixT_R3D_L(->GetPlotData(dataID)->SetTitleAlignment(nAlign));
	}

	void		CChart::SetAutoDataColorGeneral(bool bAuto, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		if(IsSingleLineLayer(m_pPara->nType))
		{
			SuffixT_S_NF(->SetAutoDataColorGeneral(bAuto));
		}
		else if(IsMultiLayer(m_pPara->nType))
		{
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetAutoDataColorGeneral(bAuto));
		}
	}

	void		CChart::SetAutoDataColor(bool bAuto, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;
		
		if(IsSingleLineLayer(m_pPara->nType))
		{
			SuffixT_S_NF(->SetAutoColor(dataID, bAuto));
		}
		else if(IsMultiLayer(m_pPara->nType))
		{
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetAutoColor(dataID, bAuto));
		}
	}

	COLORREF	CChart::GetDataColor(int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return RGB(0, 0, 0);
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return RGB(0, 0, 0);
		if(!CheckSubPlotIndex(nPlotIndex))return RGB(0, 0, 0);
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return RGB(0, 0, 0);

		if(IsSingleLineLayer(m_pPara->nType))
			return SuffixT_S_NF(->GetDataColor(dataID));
		else if(IsMultiLayer(m_pPara->nType))
			return SuffixT_M(->GetSubPlot(nPlotIndex)->GetDataColor(dataID));
		else 
			return RGB(0, 0, 0);
	}

	void	CChart::SetDataColor(COLORREF color, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;

		if(IsSingleDataLayer(m_pPara->nType))
		{
			SuffixT_S_NF(->SetDataColor(dataID, color));
			SuffixT_S_NF(->SetAutoColor(dataID, false));
		}
		else if(IsMultiLayer(m_pPara->nType))
		{
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetDataColor(dataID, color));
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetAutoColor(dataID, false));
		}
		else if(m_pPara->nType == kType3DLine)
		{
			((CTDLinePlotImplI *)m_pPara->pPlot)->GetAbsPlotData(nDataIndex)->SetGlDataColor(color);
			((CTDLinePlotImplI *)m_pPara->pPlot)->GetAbsPlotData(nDataIndex)->SetAutoColor(false);
		}
	}

	bool	CChart::IsBiColorMode(int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return false;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return false;
		if(!CheckSubPlotIndex(nPlotIndex))return false;
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return false;

		if(IsSingleLineLayer(m_pPara->nType))
			return SuffixT_S_L(->GetPlotData(dataID)->IsBiColorMode());
		else if(IsMultiLayer(m_pPara->nType))
			return SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->IsBiColorMode());
		else
			return false;
	}

	void	CChart::SetBiColorMode(bool bBi, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;

		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->GetPlotData(dataID)->SetBiColorMode(bBi));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->SetBiColorMode(bBi));
	}


	COLORREF	CChart::GetDataColor2(int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return RGB(0, 0, 0);
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return RGB(0, 0, 0);
		if(!CheckSubPlotIndex(nPlotIndex))return RGB(0, 0, 0);
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return RGB(0, 0, 0);
		
		if(IsSingleLineLayer(m_pPara->nType))
			return SuffixT_S_NF(->GetPlotData(dataID)->GetDataColor2());
		else if(IsMultiLayer(m_pPara->nType))
			return SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->GetDataColor2());
		else 
			return RGB(0, 0, 0);
	}

	void	CChart::SetDataColor2(COLORREF color, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;

		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->GetPlotData(dataID)->SetDataColor2(color));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->SetDataColor2(color));
	}

	bool	CChart::IsDataMultiColorMode(int nDataIndex, int nPlotIndex/* =0 */)
	{
		if(!m_pPara)return RGB(0, 0, 0);
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return false;
		if(!CheckSubPlotIndex(nPlotIndex))return false;
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return false;

		if(IsSingleLineLayer(m_pPara->nType))
			return SuffixT_S_L(->GetPlotData(dataID)->IsMultiColorMode());
		else if(IsMultiLayer(m_pPara->nType))
			return SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->IsMultiColorMode());
		else
			return false;
	}

	void	CChart::SetDataMultiColorMode(bool bMul, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;

		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->GetPlotData(dataID)->SetMultiColorMode(bMul));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->SetMultiColorMode(bMul));
	}

	int		CChart::GetDataMultiColorInputType(int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return kInputColorByPointRatio;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return kInputColorByPointRatio;
		if(!CheckSubPlotIndex(nPlotIndex))return kInputColorByPointRatio;
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return kInputColorByPointRatio;

		if(IsSingleLineLayer(m_pPara->nType))
			return SuffixT_S_L(->GetPlotData(dataID)->GetMultiColorInputType());
		else if(IsMultiLayer(m_pPara->nType))
			return SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->GetMultiColorInputType());
		else
			return false;
	}

	void	CChart::SetDataMultiColorInputType(int nType, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;

		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->GetPlotData(dataID)->SetMultiColorInputType(nType));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->SetMultiColorInputType(nType));
	}

	void	CChart::AddSegmentColor(double ratio, COLORREF color, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;

		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->GetPlotData(dataID)->AddSegColor(ratio, color));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->AddSegColor(ratio, color));
	}

	bool	CChart::IsColorPtByPt(int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return false;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return false;
		if(!CheckSubPlotIndex(nPlotIndex))return false;
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return false;

		if(IsSingleLineLayer(m_pPara->nType))
			return SuffixT_S_L(->GetPlotData(dataID)->IsColorPtByPt());
		else if(IsMultiLayer(m_pPara->nType))
			return SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->IsColorPtByPt());
		else
			return false;
	}

	void	CChart::SetColorPtByPt(bool bBy, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;
		
		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->GetPlotData(dataID)->SetColorPtByPt(bBy));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->SetColorPtByPt(bBy));
	}

	void	CChart::AddDataPointColor(COLORREF color, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;

		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->GetPlotData(dataID)->AddPointColor(color));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->AddPointColor(color));
	}

	void	CChart::SetDataPointColors(COLORREF *pColor, int nLen, int nDataIndex, int nPlotIndex/* =0 */)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;
		
		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->GetPlotData(dataID)->SetPointColors(pColor, nLen));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->SetPointColors(pColor, nLen));
	}

	void	CChart::InitDataPointColors(COLORREF crDef, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;

		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;

		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->GetPlotData(dataID)->InitPointColors(crDef));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->InitPointColors(crDef));
	}

	void	CChart::SetDataPointColor(COLORREF color, int nPointIndex, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;
		
		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->GetPlotData(dataID)->SetPointColor(nPointIndex, color));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->SetPointColor(nPointIndex, color));
	}

	void	CChart::EraseDataPointColor(int nPointIndex, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;
		if(nPointIndex<0 || nPointIndex>=GetDataPointsCount(nDataIndex, nPlotIndex))
			return;

		vector<COLORREF> vCr;

		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L_Def(->GetPlotData(dataID)->GetPointColors(), vCr).erase(SuffixT_S_L_Def(->GetPlotData(dataID)->GetPointColors(), vCr).begin()+nPointIndex);
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M_Def(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->GetPointColors(), vCr).erase(SuffixT_M_Def(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->GetPointColors(), vCr).begin()+nPointIndex);
	}

	void	CChart::InsertDataPointColor(COLORREF color, int nPointIndex, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;
		if(nPointIndex<0 || nPointIndex>=GetDataPointsCount(nDataIndex, nPlotIndex))
			return;

		vector<COLORREF> vCr;
		
		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L_Def(->GetPlotData(dataID)->GetPointColors(), vCr).insert(SuffixT_S_L_Def(->GetPlotData(dataID)->GetPointColors(), vCr).begin()+nPointIndex, color);
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M_Def(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->GetPointColors(), vCr).insert(SuffixT_M_Def(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->GetPointColors(), vCr).begin()+nPointIndex, color);
	}

	int		CChart::GetDataLineStyle(int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return PS_SOLID;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return PS_SOLID;
		if(!CheckSubPlotIndex(nPlotIndex))return PS_SOLID;
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return PS_SOLID;

		if(IsSingleLineLayer(m_pPara->nType))
			return SuffixT_S_L(->GetPlotData(dataID)->GetDataLineStyle());
		else if(IsMultiLayer(m_pPara->nType))
			return SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->GetDataLineStyle());
		else
			return PS_SOLID;
	}

	void	CChart::SetDataLineStyle(int nStyle, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;

		if(IsSingleLineLayer(m_pPara->nType))
		{
			SuffixT_S_L(->GetPlotData(dataID)->SetDataLineStyle(nStyle));
			SuffixT_S_L(->GetPlotData(dataID)->SetAutoLineStyle(false));
			SuffixT_S_L(->SetAutoLineStyleGeneral(false));
		}
		else if(IsMultiLayer(m_pPara->nType))
		{
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->SetDataLineStyle(nStyle));
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->SetAutoLineStyle(false));
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetAutoLineStyleGeneral(false));
		}
	}

	int		CChart::GetDataLineSize(int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return 1;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return 1;
		if(!CheckSubPlotIndex(nPlotIndex))return 1;
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return 1;

		if(IsSingleLineLayer(m_pPara->nType))
			return SuffixT_S_L(->GetPlotData(dataID)->GetDataLineSize());
		else if(IsMultiLayer(m_pPara->nType))
			return SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->GetDataLineSize());
		else
			return 1;
	}

	void	CChart::SetDataLineSize(int nSize, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;

		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->GetPlotData(dataID)->SetDataLineSize(nSize));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->SetDataLineSize(nSize));
	}

	void	CChart::SetPlotType(int nType, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;

		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->GetPlotData(dataID)->SetPlotType(nType));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->SetPlotType(nType));
	}

	void	CChart::SetEnableXBaseline(bool enable, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;
		
		//	SuffixT_A_NR3D(->SetRangeZoomMode(zoom));
		switch(m_pPara->nType)
		{
		case kTypeXY:
			((CXYPlotImplI*)m_pPara->pPlot)->GetPlotData(dataID)->SetEnableXBaseline(enable);
			break;;
		case kTypeOscillo:
			((CFixAxisPlotImplI*)m_pPara->pPlot)->GetPlotData(dataID)->SetEnableXBaseline(enable);
			break;
		case kTypeSplit:
			((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->SetEnableXBaseline(enable);
			break;
		}
	}

	void	CChart::SetXBaseline(double base, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;
		
		//	SuffixT_A_NR3D(->SetRangeZoomMode(zoom));
		switch(m_pPara->nType)
		{
		case kTypeXY:
			((CXYPlotImplI*)m_pPara->pPlot)->GetPlotData(dataID)->SetXBaseline(base);
			break;;
		case kTypeOscillo:
			((CFixAxisPlotImplI*)m_pPara->pPlot)->GetPlotData(dataID)->SetXBaseline(base);
			break;
		case kTypeSplit:
			((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->SetXBaseline(base);
			break;
		}
	}

	void	CChart::SetEnableYBaseline(bool enable, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;
		
		//	SuffixT_A_NR3D(->SetRangeZoomMode(zoom));
		switch(m_pPara->nType)
		{
		case kTypeXY:
			((CXYPlotImplI*)m_pPara->pPlot)->GetPlotData(dataID)->SetEnableYBaseline(enable);
			break;;
		case kTypeOscillo:
			((CFixAxisPlotImplI*)m_pPara->pPlot)->GetPlotData(dataID)->SetEnableYBaseline(enable);
			break;
		case kTypeSplit:
			((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->SetEnableYBaseline(enable);
			break;
		}
	}

	void	CChart::SetYBaseline(double base, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;
		
		//	SuffixT_A_NR3D(->SetRangeZoomMode(zoom));
		switch(m_pPara->nType)
		{
		case kTypeXY:
			((CXYPlotImplI*)m_pPara->pPlot)->GetPlotData(dataID)->SetYBaseline(base);
			break;;
		case kTypeOscillo:
			((CFixAxisPlotImplI*)m_pPara->pPlot)->GetPlotData(dataID)->SetYBaseline(base);
			break;
		case kTypeSplit:
			((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->SetYBaseline(base);
			break;
		}
	}

	void	CChart::SetBaselineShow(bool show, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;
		
		//	SuffixT_A_NR3D(->SetRangeZoomMode(zoom));
		switch(m_pPara->nType)
		{
		case kTypeXY:
			((CXYPlotImplI*)m_pPara->pPlot)->GetPlotData(dataID)->SetBaselineShow(show);
			break;;
		case kTypeOscillo:
			((CFixAxisPlotImplI*)m_pPara->pPlot)->GetPlotData(dataID)->SetBaselineShow(show);
			break;
		case kTypeSplit:
			((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->SetBaselineShow(show);
			break;
		}
	}

	void	CChart::SetMarkerShow(bool bShow, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;

		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->GetPlotData(dataID)->SetMarkerShow(bShow));
		else if(m_pPara->nType==kTypeStem)
		{
			((CStemPlotImplI *)m_pPara->pPlot)->SetMarkerShow(dataID, bShow);
		}
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->SetMarkerShow(bShow));
	}

	void	CChart::SetMarkerFill(bool bFill, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;

		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->GetPlotData(dataID)->SetMarkerFill(bFill));
		else if(m_pPara->nType==kTypeStem)
		{
			((CStemPlotImplI *)m_pPara->pPlot)->SetMarkerFill(dataID, bFill);
		}
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->SetMarkerFill(bFill));
	}

	void	CChart::SetMarkerType(int nType, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;

		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->GetPlotData(dataID)->SetMarkerType(nType));
		else if(m_pPara->nType==kTypeStem)
		{
			((CStemPlotImplI *)m_pPara->pPlot)->SetMarkerType(dataID, nType);
		}
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->SetMarkerType(nType));
	}

	void	CChart::SetMarkerSize(int nSize, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;

		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->GetPlotData(dataID)->SetMarkerSize(nSize));
		else if(m_pPara->nType==kTypeStem)
		{
			((CStemPlotImplI *)m_pPara->pPlot)->SetMarkerSize(dataID, nSize);
		}
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->SetMarkerSize(nSize));
	}

	void	CChart::SetMarkerFreq(int nFreq, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;
		
		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->GetPlotData(dataID)->SetMarkerFrequency(nFreq));
		else if(m_pPara->nType==kTypeStem)
		{
			((CStemPlotImplI *)m_pPara->pPlot)->SetMarkerFrequency(nFreq, dataID);
		}
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->SetMarkerFrequency(nFreq));
	}

	void	CChart::SetMarkerStartIndex(int nStartIndex, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;

		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->GetPlotData(dataID)->SetMarkerStartIndex(nStartIndex));
		else if(m_pPara->nType==kTypeStem)
		{
			((CStemPlotImplI *)m_pPara->pPlot)->SetMarkerStartIndex(nStartIndex, dataID);
		}
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->SetMarkerStartIndex(nStartIndex));
	}

	void	CChart::SetMarkFirstPoint(bool bMark, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;

		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->GetPlotData(dataID)->SetMarkFirstPoint(bMark));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->SetMarkFirstPoint(bMark));
	}

	void	CChart::SetMarkLastPoint(bool bMark, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;

		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->GetPlotData(dataID)->SetMarkLastPoint(bMark));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->SetMarkLastPoint(bMark));
	}

	void	CChart::SetMarkSinglePoint(bool bMark, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;
		
		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->GetPlotData(dataID)->SetMarkSinglePoint(bMark));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->SetMarkSinglePoint(bMark));
	}

	void	CChart::SetMarkPointIndex(int nPointIndex, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;
		
		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->GetPlotData(dataID)->SetMarkPointIndex(nPointIndex));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->SetMarkPointIndex(nPointIndex));
	}

	void	CChart::SetScatter(int nDataIndex, int nPlotIndex)
	{
		//SetPlotType(kXYPlotScatter, nDataIndex, nPlotIndex);
		//SetMarkerShow(true, nDataIndex, nPlotIndex);
		//SetMarkerFreq(1, nDataIndex, nPlotIndex);

		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;

		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->SetScatter(dataID));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetScatter(dataID));
	}

	void	CChart::SetDataFill(bool bFill, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;
		
		if(IsSingleLineLayer(m_pPara->nType))
		{
			SuffixT_S_L(->GetPlotData(dataID)->SetDataFill(bFill));
		}
		else if(IsMultiLayer(m_pPara->nType))
		{
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->SetDataFill(bFill));
		}
	}

	void	CChart::SetDataFillColor(COLORREF cr, int nDataIndex, int nPlotIndex/* =0 */)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;
		
		if(IsSingleLineLayer(m_pPara->nType))
		{
			SuffixT_S_L(->GetPlotData(dataID)->SetDataFillColor(cr));
		}
		else if(IsMultiLayer(m_pPara->nType))
		{
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->SetDataFillColor(cr));
		}
	}

	void	CChart::SetDataFillPara(bool bFill, COLORREF color, int nOpaque, int nFillMode, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;

		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;

		if(IsSingleLineLayer(m_pPara->nType))
		{
			SuffixT_S_L(->GetPlotData(dataID)->SetDataFill(bFill));
			SuffixT_S_L(->GetPlotData(dataID)->SetDataFillColor(color));
			SuffixT_S_L(->GetPlotData(dataID)->SetDataFillAlpha(nOpaque));
			SuffixT_S_L(->GetPlotData(dataID)->SetDataFillMode(nFillMode));
		}
		else if(IsMultiLayer(m_pPara->nType))
		{
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->SetDataFill(bFill));
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->SetDataFillColor(color));
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->SetDataFillAlpha(nOpaque));
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->SetDataFillMode(nFillMode));
		}
	}

	void	CChart::SetDataFillGradient(bool gradient, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;
		
		if(IsSingleLineLayer(m_pPara->nType))
		{
			SuffixT_S_L(->GetPlotData(dataID)->SetDataFillGradient(gradient));
		}
		else if(IsMultiLayer(m_pPara->nType))
		{
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->SetDataFillGradient(gradient));
		}
	}

	void	CChart::SetDataFillGradientColor0(COLORREF cr, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;
		
		if(IsSingleLineLayer(m_pPara->nType))
		{
			SuffixT_S_L(->GetPlotData(dataID)->SetDataFillColor0(cr));
		}
		else if(IsMultiLayer(m_pPara->nType))
		{
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->SetDataFillColor0(cr));
		}
	}

	void	CChart::SetDataFillCoverBaseline(bool cover, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;
		
		if(IsSingleLineLayer(m_pPara->nType))
		{
			SuffixT_S_L(->GetPlotData(dataID)->SetDataFillCoverBaseline(cover));
		}
		else if(IsMultiLayer(m_pPara->nType))
		{
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->SetDataFillCoverBaseline(cover));
		}
	}

	void	CChart::SetDataBarMode(bool bShowBar, int nBarBase, int nBarSize, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;

		if(IsSingleLineLayer(m_pPara->nType))
		{
			SuffixT_S_L(->GetPlotData(dataID)->SetDataBarShow(bShowBar));
			SuffixT_S_L(->GetPlotData(dataID)->SetDataBarBase(nBarBase));
			SuffixT_S_L(->GetPlotData(dataID)->SetDataBarLineSize(nBarSize));
			SuffixT_S_L(->GetPlotData(dataID)->SetDataBarSameColor(true));
		}
		else if(IsMultiLayer(m_pPara->nType))
		{
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->SetDataBarShow(bShowBar));
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->SetDataBarBase(nBarBase));
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->SetDataBarLineSize(nBarSize));
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->SetDataBarSameColor(true));
		}
	}

	void	CChart::SetSLMode(int nMode, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;

		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->GetPlotData(dataID)->SetSLMode(nMode));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->SetSLMode(nMode));
	}

	bool	CChart::GetDataFlag(int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return false;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return false;
		if(!CheckSubPlotIndex(nPlotIndex))return false;
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return false;

		if(IsSingleLineLayer(m_pPara->nType))
			return SuffixT_S_L(->GetPlotData(dataID)->IsFlag());
		else if(IsMultiLayer(m_pPara->nType))
			return SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->IsFlag());
		else
			return false;
	}

	void	CChart::SetDataFlag(bool bFlag, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;

		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->GetPlotData(dataID)->SetFlag(bFlag));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->SetFlag(bFlag));
	}

	bool	CChart::IsDataVisible(int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return false;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return false;
		if(!CheckSubPlotIndex(nPlotIndex))return false;
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return false;

		if(IsSingleLineLayer(m_pPara->nType))
			return SuffixT_S_L(->GetPlotData(dataID)->IsVisible());
		else if(IsMultiLayer(m_pPara->nType))
			return SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->IsVisible());
		else
			return false;
	}

	void	CChart::SetDataVisible(bool bVis, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;

		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->GetPlotData(dataID)->SetVisible(bVis));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->SetVisible(bVis));
	}

	void	CChart::SetDataLineShow(bool bShow, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;
		
		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->GetPlotData(dataID)->SetDataLineShow(bShow));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->SetDataLineShow(bShow));
	}

	void	CChart::SetDataCompactDraw(bool bCompact, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;

		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->GetPlotData(dataID)->SetCompactDraw(bCompact));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->SetCompactDraw(bCompact));
	}

	void	CChart::SetDataHistro(bool bHistro, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;

		if(IsSingleLineLayer(m_pPara->nType))
		{
			SuffixT_S_L(->GetPlotData(dataID)->SetHisto(bHistro));
			SuffixT_S_L(->GetPlotData(dataID)->SetPlotType(kXYPlotStepHV));
			SuffixT_S_L(->GetPlotData(dataID)->SetDataFill(true));
			SuffixT_S_L(->GetPlotData(dataID)->SetDataFillMode(kDataFillFromBottomAxis));
		}
		else if(IsMultiLayer(m_pPara->nType))
		{
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->SetHisto(bHistro));
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->SetPlotType(kXYPlotStepHV));
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->SetDataFill(true));
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->SetDataFillMode(kDataFillFromBottomAxis));
		}
	}

	int		CChart::GetIndexOfLighted()
	{
		if(!m_pPara)return -1;
		if(m_pPara->nType != kTypeXY || !m_pPara->pPlot)
			return -1;
		
		return ((CXYPlotImplI*)m_pPara->pPlot)->GetIndexOfLighted();
	}

	int		CChart::GetIndexOfSelected()
	{
		if(!m_pPara)return -1;
		if(m_pPara->nType != kTypeXY || !m_pPara->pPlot)
			return -1;
		
		return ((CXYPlotImplI*)m_pPara->pPlot)->GetIndexOfSelected();
	}

	void	CChart::SetDataValueShow(bool bShow, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;

		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->GetPlotData(dataID)->SetDataPointInfoShow(bShow));
		else if(m_pPara->nType==kTypeStem)
		{
			((CStemPlotImplI *)m_pPara->pPlot)->GetPlotData(dataID)->SetDataPointInfoShow(bShow);
		}
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->SetDataPointInfoShow(bShow));
	}

	void	CChart::SetDataValueType(int nType, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;

		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->GetPlotData(dataID)->SetDataPointInfoType(nType));
		else if(m_pPara->nType==kTypeStem)
		{
			((CStemPlotImplI *)m_pPara->pPlot)->GetPlotData(dataID)->SetDataPointInfoType(nType);
		}
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->SetDataPointInfoType(nType));
	}

	void	CChart::SetDataValueFontSize(int nSize, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;

		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->GetPlotData(dataID)->SetInfoFontsize(nSize));
		else if(m_pPara->nType==kTypeStem)
		{
			((CStemPlotImplI *)m_pPara->pPlot)->GetPlotData(dataID)->SetInfoFontsize(nSize);
		}
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->SetInfoFontsize(nSize));
	}

	void	CChart::SetDataValueFreq(int nFreq, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;

		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->GetPlotData(dataID)->SetDataPointInfoFrequency(nFreq));
		else if(m_pPara->nType==kTypeStem)
		{
			((CStemPlotImplI *)m_pPara->pPlot)->GetPlotData(dataID)->SetDataPointInfoFrequency(nFreq);
		}
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->SetDataPointInfoFrequency(nFreq));
	}

	void	CChart::SetDataValueStartIndex(int nStartIndex, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;
		
		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->GetPlotData(dataID)->SetDataPointInfoStartIndex(nStartIndex));
		else if(m_pPara->nType==kTypeStem)
		{
			((CStemPlotImplI *)m_pPara->pPlot)->GetPlotData(dataID)->SetDataPointInfoStartIndex(nStartIndex);
		}
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->SetDataPointInfoStartIndex(nStartIndex));
	}

	void		CChart::AddDataPointComment(TCHAR *comment, int nPointIndex, int nDataIndex, int nPlotIndex/* =0 */)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;
		
		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->GetPlotData(dataID)->AddPointComment(nPointIndex, comment));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->AddPointComment(nPointIndex, comment));
	}

	TCHAR		*CChart::GetDataPointComment(int nPointIndex, int nDataIndex, int nPlotIndex)
	{

		if(!m_pPara)return (TCHAR *)CGlobal::m_strNull.c_str();
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return (TCHAR *)CGlobal::m_strNull.c_str();
		if(!CheckSubPlotIndex(nPlotIndex))return (TCHAR *)CGlobal::m_strNull.c_str();
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return (TCHAR *)CGlobal::m_strNull.c_str();
		
		if(IsSingleLineLayer(m_pPara->nType))
			return (TCHAR *)SuffixT_S_L(->GetPlotData(dataID)->GetPointComment(nPointIndex).c_str());
		else if(IsMultiLayer(m_pPara->nType))
			return (TCHAR *)SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->GetPointComment(nPointIndex).c_str());
		else
			return (TCHAR *)CGlobal::m_strNull.c_str();
	}

	void		CChart::ClearDataPointComment(int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;
		
		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->GetPlotData(dataID)->ClearPointComments());
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->ClearPointComments());
	}

	void		CChart::SetDataMaxPoints(int nMaxPoints, int nDataIndex, int nPlotIndex/* =0 */)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;
		
		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->GetPlotData(dataID)->SetMaxPoints(nMaxPoints));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->SetMaxPoints(nMaxPoints));
	}

	void		CChart::SetAutoRemoveFirstPointSafeButSlow(bool bSBS, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;
		
		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->GetPlotData(dataID)->SetAutoRemoveFirstPointSafeButSlow(bSBS));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->SetAutoRemoveFirstPointSafeButSlow(bSBS));
	}

	void		CChart::SetDataAutoSlick(bool bSlick, int nDataIndex, int nPlotIndex/* =0 */)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;
		
		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->GetPlotData(dataID)->SetBSpline(bSlick));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->SetBSpline(bSlick));
	}

	void		CChart::SetDataSegHideMode(bool hide, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;
		
		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->GetPlotData(dataID)->SetSegHideMode(hide));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->SetSegHideMode(hide));
	}

	void		CChart::AddDataSegHidden(int nPointIndex, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;
		
		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->GetPlotData(dataID)->GetSegHide().push_back(nPointIndex));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->GetSegHide().push_back(nPointIndex));
	}

	void		CChart::ClrDataSegHidden(int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;
		
		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->GetPlotData(dataID)->GetSegHide().clear());
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->GetSegHide().clear());
	}

	void		CChart::ClrFirstSegHidden(int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;
		
		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->GetPlotData(dataID)->ClearFirstSegHide());
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->ClearFirstSegHide());
	}

	void		CChart::ClrLastSegHidden(int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;
		
		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->GetPlotData(dataID)->ClearLastSegHide());
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->ClearLastSegHide());
	}

	void		CChart::SetDataVirtual(bool bVirt, int nDataIndex, int nPlotIndex/* =0 */)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;
		
		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->GetPlotData(dataID)->SetVirtual(bVirt));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->SetVirtual(bVirt));
	}

	void		CChart::SetSequencyConnect(bool bConnect, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->SetSequencyConnect(bConnect));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetSequencyConnect(bConnect));
	}

	void		CChart::SortData(int nDataIndex, int nSortType, int nPlotIndex/* =0 */)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;
		
		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->SortData(dataID, nSortType));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SortData(dataID, nSortType));
	}

	void		CChart::SetDataFlagString(TCHAR *str, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;

		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;

		if(IsSingleLayer(m_pPara->nType) && !IsFieldChart(m_pPara->nType))
			SuffixT_S_NF(->GetPlotData(dataID)->SetFlagString(str));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->SetFlagString(str));
		else if(m_pPara->nType == kType3DLine)
			SuffixT_R3D_L(->GetPlotData(dataID)->SetFlagString(str));
	}

	TCHAR*		CChart::GetDataFlagString(int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return (TCHAR *)CGlobal::m_strNull.c_str();
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return (TCHAR *)CGlobal::m_strNull.c_str();

		if(!CheckSubPlotIndex(nPlotIndex))return (TCHAR *)CGlobal::m_strNull.c_str();

		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return (TCHAR *)CGlobal::m_strNull.c_str();

		if(IsSingleLineLayer(m_pPara->nType))
			return (TCHAR *)SuffixT_S_NF(->GetPlotData(dataID)->GetFlagString().c_str());
		else if(IsMultiLayer(m_pPara->nType))
			return (TCHAR *)SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotData(dataID)->GetFlagString().c_str());
		else if(m_pPara->nType == kType3DLine)
			return (TCHAR *)SuffixT_R3D_L(->GetPlotData(dataID)->GetFlagString().c_str());
		else 
			return (TCHAR *)CGlobal::m_strNull.c_str();
	}

	bool		CChart::IsOscilloMode(int nPlotIndex)
	{
		if(!m_pPara)return false;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return false;

		if(IsSingleLineLayer(m_pPara->nType))
			return SuffixT_S_L(->IsOscilloScopeMode());
		else
			return false;
	}

	void		CChart::SetOscilloMode(bool bOscillo, int nPlotIndex)
	{	
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->SetOscilloScopeMode(bOscillo));
	}

	bool		CChart::IsStartOscilloScope(int nPlotIndex)
	{
		if(!m_pPara)return false;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return false;
		
		if(IsSingleLineLayer(m_pPara->nType))
			return SuffixT_S_L(->IsStartOscilloScope());
		else
			return false;
	}

	void		CChart::SetStartOscilloScope(bool bOscillo, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->SetStartOscilloScope(bOscillo));
	}

	bool		CChart::IsEnableDataDrag()
	{
		if(!m_pPara)return false;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return false;

		if(IsSingleLineLayer(m_pPara->nType))
			return SuffixT_S_L(->IsEnableDataDrag());
		else
			return false;
	}

	void		CChart::SetEnableDataDrag(bool enable)
	{	
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;

		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->SetEnableDataDrag(enable));
	}

	bool		CChart::IsEnableZoneDrag()
	{
		if(!m_pPara)return false;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return false;

		if(IsSingleLineLayer(m_pPara->nType))
			return SuffixT_S_L(->IsEnableZoneDrag());
		else
			return false;
	}

	void		CChart::SetEnableZoneDrag(bool enable)
	{	
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->SetEnableZoneDrag(enable));
	}

	bool	CChart::MoveData(double offsetx, double offsety, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)
			return false;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return false;
		if(!CheckSubPlotIndex(nPlotIndex))return false;
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return false;

		if(IsSingleLineLayer(m_pPara->nType))
			return SuffixT_S_L(->MovePlotData(dataID, offsetx, offsety));
		else if(IsMultiLayer(m_pPara->nType))
			return SuffixT_M(->GetSubPlot(nPlotIndex)->MovePlotData(dataID, offsetx, offsety));
		else
			return false;
	}

	double	CChart::GetDataOffsetX(int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)
			return 0;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return 0;
		if(!CheckSubPlotIndex(nPlotIndex))return 0;
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return 0;

		if(IsSingleLineLayer(m_pPara->nType))
			return SuffixT_S_L(->GetPlotDataOffsetX(dataID));
		else if(IsMultiLayer(m_pPara->nType))
			return SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotDataOffsetX(dataID));
		else
			return 0;
	}

	void	CChart::SetDataOffsetX(double offset, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)
			return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;

		double offsetY = GetDataOffsetY(nDataIndex, nPlotIndex);

		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->SetPlotDataOffset(dataID, offset, offsetY));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetPlotDataOffset(dataID, offset, offsetY));
	}

	double	CChart::GetDataOffsetY(int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)
			return 0;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return 0;
		if(!CheckSubPlotIndex(nPlotIndex))return 0;
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return 0;

		if(IsSingleLineLayer(m_pPara->nType))
			return SuffixT_S_L(->GetPlotDataOffsetY(dataID));
		else if(IsMultiLayer(m_pPara->nType))
			return SuffixT_M(->GetSubPlot(nPlotIndex)->GetPlotDataOffsetY(dataID));
		else
			return 0;
	}

	void	CChart::SetDataOffsetY(double offset, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)
			return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		int dataID = GetDataID(nDataIndex, nPlotIndex);
		if(dataID<0)
			return;
		
		double offsetX = GetDataOffsetX(nDataIndex, nPlotIndex);

		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->SetPlotDataOffset(dataID, offsetX, offset));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetPlotDataOffset(dataID, offsetX, offset));
	}

	void	CChart::SetXUnit(TCHAR *unit, int nDataIndex)
	{
		if(!m_pPara)
			return;
		if(m_pPara->nType != kTypeOscillo || !m_pPara->pPlot)
			return;
		if(nDataIndex<0 || nDataIndex>=GetDataPointsCount(nDataIndex))
			return;
		
		((CFixAxisPlotImplI*)m_pPara->pPlot)->GetAbsPlotData(nDataIndex)->SetXUnit(unit);
	}

	void	CChart::SetYUnit(TCHAR *unit, int nDataIndex)
	{
		if(!m_pPara)
			return;
		if(m_pPara->nType != kTypeOscillo || !m_pPara->pPlot)
			return;
		if(nDataIndex<0 || nDataIndex>=GetDataPointsCount(nDataIndex))
			return;
		
		((CFixAxisPlotImplI*)m_pPara->pPlot)->GetAbsPlotData(nDataIndex)->SetYUnit(unit);
	}

	void	CChart::SetShowYSCaleOnly(bool only)
	{
		if(!m_pPara)
			return;
		if(m_pPara->nType != kTypeOscillo || !m_pPara->pPlot)
			return;
		
		((CFixAxisPlotImplI*)m_pPara->pPlot)->SetShowYScaleOnly(only);
	}

	bool	CChart::IsHoldCursorToMouse(int nPlotIndex)
	{
		if(!m_pPara)
			return false;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return false;
		if(!CheckSubPlotIndex(nPlotIndex))return false;
		
		if(IsSingleLineLayer(m_pPara->nType))
			return SuffixT_S_L(->IsCursorByMouse());
		else if(m_pPara->nType==kTypeSplit)
			return ((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->IsCursorByMouse();
		else
			return false;
	}

	void	CChart::SetHoldCursorToMouse(bool hold, int nPlotIndex)
	{
		if(!m_pPara)
			return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;

		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->SetCursorByMouse(hold));
		else if(m_pPara->nType==kTypeSplit)
			((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->SetCursorByMouse(hold);
	}

	bool	CChart::IsHoldCursorToCurve(int nPlotIndex)
	{
		if(!m_pPara)
			return false;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return false;
		if(!CheckSubPlotIndex(nPlotIndex))return false;

		if(IsSingleLineLayer(m_pPara->nType))
			return SuffixT_S_L(->IsHoldCursorToCurve());
		else if(m_pPara->nType==kTypeSplit)
			return ((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->IsHoldCursorToCurve();
		else
			return false;
	}

	void	CChart::SetHoldCursorToCurve(bool hold, int nPlotIndex)
	{
		if(!m_pPara)
			return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;

		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->SetHoldCursorToCurve(hold));
		else if(m_pPara->nType==kTypeSplit)
			((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->SetHoldCursorToCurve(hold);
	}

	int		CChart::GetIndexToHoldCursor(int nPlotIndex)
	{
		if(!m_pPara)
			return -1;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return -1;
		if(!CheckSubPlotIndex(nPlotIndex))return -1;

		if(IsSingleLineLayer(m_pPara->nType))
			return SuffixT_S_L(->GetIndexToHoldCursor());
		else if(m_pPara->nType==kTypeSplit)
			return ((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->GetIndexToHoldCursor();
		else
			return -1;
	}

	void	CChart::SetIndexToHoldCursor(int nCurveIndex, int nPlotIndex)
	{
		if(!m_pPara)
			return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;

		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->SetIndexToHoldCursor(nCurveIndex));
		else if(m_pPara->nType==kTypeSplit)
			((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->SetIndexToHoldCursor(nCurveIndex);
	}

	bool		CChart::IsShowZeroArrow(int nPlotIndex)
	{
		if(!m_pPara)return false;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return false;

		if(!CheckSubPlotIndex(nPlotIndex))return false;

		if(IsSingleLineLayer(m_pPara->nType))
			return SuffixT_S_L(->IsShowZeroArrow());
		else if(m_pPara->nType==kTypeSplit)
			return ((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->IsShowZeroArrow();
		else
			return false;
	}

	void		CChart::SetShowZeroArrow(bool show, int nPlotIndex)
	{	
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;

		if(!CheckSubPlotIndex(nPlotIndex))return;

		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->SetShowZeroArrow(show));
		else if(m_pPara->nType==kTypeSplit)
			((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->SetShowZeroArrow(show);
	}

	bool		CChart::IsShowTrigArrow(int nPlotIndex)
	{
		if(!m_pPara)return false;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return false;
		
		if(!CheckSubPlotIndex(nPlotIndex))return false;

		if(IsSingleLineLayer(m_pPara->nType))
			return SuffixT_S_L(->IsShowTrigArrow());
		else if(m_pPara->nType==kTypeSplit)
			return ((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->IsShowTrigArrow();
		else
			return false;
	}

	void		CChart::SetShowTrigArrow(bool show, int nPlotIndex)
	{	
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;

		if(!CheckSubPlotIndex(nPlotIndex))return;

		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->SetShowTrigArrow(show));
		else if(m_pPara->nType==kTypeSplit)
			((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->SetShowTrigArrow(show);
	}

	void	CChart::SetShowHCursor(bool show, int nPlotIndex)
	{
		if(!m_pPara)
			return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;

		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->SetShowHCursor(show));
		else if(m_pPara->nType==kTypeSplit)
			((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->SetShowHCursor(show);
	}

	void	CChart::SetShowVCursor(bool show, int nPlotIndex)
	{
		if(!m_pPara)
			return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;

		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->SetShowVCursor(show));
		else if(m_pPara->nType==kTypeSplit)
			((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->SetShowVCursor(show);
	}

	COLORREF	CChart::GetCursorColor(int nPlotIndex)
	{
		if(!m_pPara)
			return 0;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return 0;
		if(!CheckSubPlotIndex(nPlotIndex))return 0;

		if(IsSingleLineLayer(m_pPara->nType))
			return SuffixT_S_L(->GetCursorColor());
		else if(m_pPara->nType==kTypeSplit)
			return ((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->GetCursorColor();
		else
			return 0;
	}

	void	CChart::SetCursorColor( COLORREF color, int nPlotIndex )
	{
		if(!m_pPara)
			return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;

		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->SetCursorColor(color));
		else if(m_pPara->nType==kTypeSplit)
			((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->SetCursorColor(color);
	}

	int		CChart::GetCursorSize(int nPlotIndex)
	{
		if(!m_pPara)
			return 0;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return 0;
		if(!CheckSubPlotIndex(nPlotIndex))return 0;

		if(IsSingleLineLayer(m_pPara->nType))
			return SuffixT_S_L(->GetCursorSize());
		else if(m_pPara->nType==kTypeSplit)
			return ((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->GetCursorSize();
		else
			return 0;
	}

	void	CChart::SetCursorSize( int size, int nPlotIndex )
	{
		if(!m_pPara)
			return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;

		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->SetCursorSize(size));
		else if(m_pPara->nType==kTypeSplit)
			((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->SetCursorSize(size);
	}

	int		CChart::GetCursorStyle(int nPlotIndex)
	{
		if(!m_pPara)
			return 0;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return 0;
		if(!CheckSubPlotIndex(nPlotIndex))return 0;
		
		if(IsSingleLineLayer(m_pPara->nType))
			return SuffixT_S_L(->GetCursorStyle());
		else if(m_pPara->nType==kTypeSplit)
			return ((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->GetCursorStyle();
		else
			return 0;
	}

	void	CChart::SetCursorStyle( int style, int nPlotIndex )
	{
		if(!m_pPara)
			return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;

		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->SetCursorStyle(style));
		else if(m_pPara->nType==kTypeSplit)
			((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->SetCursorStyle(style);
	}

	double	CChart::GetCursorX(int nPlotIndex)
	{
		if(!m_pPara)
			return 0;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return 0;
		if(!CheckSubPlotIndex(nPlotIndex))return 0;

		if(IsSingleLineLayer(m_pPara->nType))
			return SuffixT_S_L(->GetCursorX());
		else if(m_pPara->nType==kTypeSplit)
			return ((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->GetCursorX();
		else
			return 0;
	}

	void	CChart::SetCursorX( double cursor, int nPlotIndex )
	{
		if(!m_pPara)
			return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;

		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->SetCursorX(cursor));
		else if(m_pPara->nType==kTypeSplit)
			((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->SetCursorX(cursor);
	}

	double	CChart::GetCursorY(int nPlotIndex)
	{
		if(!m_pPara)
			return 0;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return 0;
		if(!CheckSubPlotIndex(nPlotIndex))return 0;

		if(IsSingleLineLayer(m_pPara->nType))
			return SuffixT_S_L(->GetCursorY());
		else if(m_pPara->nType==kTypeSplit)
			return ((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->GetCursorY();
		else
			return 0;
	}

	void	CChart::SetCursorY( double cursor, int nPlotIndex )
	{
		if(!m_pPara)
			return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;

		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->SetCursorY(cursor));
		else if(m_pPara->nType==kTypeSplit)
			((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->SetCursorY(cursor);
	}

	void	CChart::SetShowHSel(bool show, int nPlotIndex)
	{
		if(!m_pPara)
			return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;

		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->SetEnableXZone(show));
		else if(m_pPara->nType==kTypeSplit)
			((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->SetEnableXZone(show);
	}

	void	CChart::SetShowVSel(bool show, int nPlotIndex)
	{
		if(!m_pPara)
			return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;

		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->SetEnableYZone(show));
		else if(m_pPara->nType==kTypeSplit)
			((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->SetEnableYZone(show);
	}

	double	CChart::GetHSelLower(int nPlotIndex)
	{
		if(!m_pPara)
			return 0;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return 0;
		if(!CheckSubPlotIndex(nPlotIndex))return 0;

		if(IsSingleLineLayer(m_pPara->nType))
			return SuffixT_S_L(->GetXZoneLower());
		else if(m_pPara->nType==kTypeSplit)
			return ((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->GetXZoneLower();
		else
			return 0;
	}

	void	CChart::SetHSelLower(int val, int nPlotIndex)
	{
		if(!m_pPara)
			return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;

		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->SetXZoneLower(val));
		else if(m_pPara->nType==kTypeSplit)
			((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->SetXZoneLower(val);
	}

	double	CChart::GetHSelUpper(int nPlotIndex)
	{
		if(!m_pPara)
			return 0;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return 0;
		if(!CheckSubPlotIndex(nPlotIndex))return 0;

		if(IsSingleLineLayer(m_pPara->nType))
			return SuffixT_S_L(->GetXZoneUpper());
		else if(m_pPara->nType==kTypeSplit)
			return ((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->GetXZoneUpper();
		else
			return 0;
	}

	void	CChart::SetHSelUpper(int val, int nPlotIndex)
	{
		if(!m_pPara)
			return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;

		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->SetXZoneUpper(val));
		else if(m_pPara->nType==kTypeSplit)
			((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->SetXZoneUpper(val);
	}

	double	CChart::GetVSelLower(int nPlotIndex)
	{
		if(!m_pPara)
			return 0;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return 0;
		if(!CheckSubPlotIndex(nPlotIndex))return 0;

		if(IsSingleLineLayer(m_pPara->nType))
			return SuffixT_S_L(->GetYZoneLower());
		else if(m_pPara->nType==kTypeSplit)
			return ((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->GetYZoneLower();
		else
			return 0;
	}

	void	CChart::SetVSelLower(int val, int nPlotIndex)
	{
		if(!m_pPara)
			return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;

		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->SetYZoneLower(val));
		else if(m_pPara->nType==kTypeSplit)
			((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->SetYZoneLower(val);
	}

	double	CChart::GetVSelUpper(int nPlotIndex)
	{
		if(!m_pPara)
			return 0;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return 0;
		if(!CheckSubPlotIndex(nPlotIndex))return 0;

		if(IsSingleLineLayer(m_pPara->nType))
			return SuffixT_S_L(->GetYZoneUpper());
		else if(m_pPara->nType==kTypeSplit)
			return ((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->GetYZoneUpper();
		else
			return 0;
	}

	void	CChart::SetVSelUpper(int val, int nPlotIndex)
	{
		if(!m_pPara)
			return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;

		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->SetYZoneUpper(val));
		else if(m_pPara->nType==kTypeSplit)
			((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->SetYZoneUpper(val);
	}

	double	CChart::GetHSelWidth(int nPlotIndex)
	{
		if(!m_pPara)
			return 0;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return 0;
		if(!CheckSubPlotIndex(nPlotIndex))return 0;

		if(IsSingleLineLayer(m_pPara->nType))
			return SuffixT_S_L(->GetXZoneGap());
		else if(m_pPara->nType==kTypeSplit)
			return ((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->GetXZoneGap();
		else
			return 0;
	}

	double	CChart::GetVSelWidth(int nPlotIndex)
	{
		if(!m_pPara)
			return 0;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return 0;
		if(!CheckSubPlotIndex(nPlotIndex))return 0;

		if(IsSingleLineLayer(m_pPara->nType))
			return SuffixT_S_L(->GetYZoneGap());
		else if(m_pPara->nType==kTypeSplit)
			return ((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->GetYZoneGap();
		else
			return 0;
	}

	TCHAR*	CChart::GetTitle()
	{
		if(!m_pPara)return (TCHAR *)CGlobal::m_strNull.c_str();
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return (TCHAR *)CGlobal::m_strNull.c_str();

		return (TCHAR *)SuffixT_A(->GetTitle().c_str());
	}

	TCHAR*	CChart::GetTitle(int nPlotIndex)
	{
		if(!m_pPara)return (TCHAR *)CGlobal::m_strNull.c_str();
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return (TCHAR *)CGlobal::m_strNull.c_str();

		if(!CheckSubPlotIndex(nPlotIndex))return (TCHAR *)CGlobal::m_strNull.c_str();

		if(IsSingleLayer(m_pPara->nType))return (TCHAR *)SuffixT_S(->GetTitle().c_str());
		else if(IsMultiLayer(m_pPara->nType))return (TCHAR *)SuffixT_M(->GetSubPlot(nPlotIndex)->GetTitle().c_str());
		else return (TCHAR *)CGlobal::m_strNull.c_str();
	}

	void	CChart::SetTitle(const TCHAR* title)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;

		SuffixT_A(->SetTitle(title));
	}

	void	CChart::SetTitle(const TCHAR* title, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;

		if(!CheckSubPlotIndex(nPlotIndex))return;

		if(IsSingleLayer(m_pPara->nType))SuffixT_S(->SetTitle(title));
		else if(IsMultiLayer(m_pPara->nType))SuffixT_M(->GetSubPlot(nPlotIndex)->SetTitle(title));
		else return;
	}

	int	CChart::GetTitlePosition()
	{
		if(!m_pPara)return 0;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return 0;
		return SuffixT_A_NR3D(->GetTitlePosition());
	}

	int	CChart::GetTitlePosition(int nPlotIndex)
	{
		if(!m_pPara)return 0;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return 0;
		
		if(!CheckSubPlotIndex(nPlotIndex))return 0;

		if(IsSingleLayer(m_pPara->nType))
			return SuffixT_S(->GetTitlePosition());
		else if(IsMultiLayer(m_pPara->nType))
			return SuffixT_M(->GetSubPlot(nPlotIndex)->GetTitlePosition());
		else
			return 0;
	}

	void	CChart::SetTitlePosition(int position)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		SuffixT_A_NR3D(->SetTitlePosition(position));
	}

	void	CChart::SetTitlePosition(int position, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		if(IsSingleLayer(m_pPara->nType))
			SuffixT_S(->SetTitlePosition(position));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetTitlePosition(position));
		else
			return;
	}

	bool	CChart::IsTitleShow()
	{
		if(!m_pPara)return false;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return false;

		return SuffixT_A(->IsTitleShow());
	}

	bool	CChart::IsTitleShow(int nPlotIndex)
	{
		if(!m_pPara)return false;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return false;
		
		if(!CheckSubPlotIndex(nPlotIndex))return false;

		if(IsSingleLayer(m_pPara->nType))
			return SuffixT_S(->IsTitleShow());
		else if(IsMultiLayer(m_pPara->nType))
			return SuffixT_M(->GetSubPlot(nPlotIndex)->IsTitleShow());
		else
			return false;
	}

	void	CChart::SetTitleShow(bool show)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;

		SuffixT_A(->SetTitleShow(show));
	}

	void	CChart::SetTitleShow(bool show, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		if(!CheckSubPlotIndex(nPlotIndex))return;

		if(IsSingleLayer(m_pPara->nType))
			SuffixT_S(->SetTitleShow(show));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetTitleShow(show));
		else
			return;
	}

	COLORREF	CChart::GetTitleColor()
	{
		if(!m_pPara)return 0;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return 0;

		return SuffixT_A_NR3D(->GetTitleColor());
	}

	COLORREF	CChart::GetTitleColor(int nPlotIndex)
	{
		if(!m_pPara)return 0;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return 0;
		
		if(!CheckSubPlotIndex(nPlotIndex))return 0;

		if(IsSingleLayer(m_pPara->nType))
			return SuffixT_S(->GetTitleColor());
		else if(IsMultiLayer(m_pPara->nType))
			return SuffixT_M(->GetSubPlot(nPlotIndex)->GetTitleColor());
		else
			return 0;
	}

	void		CChart::SetTitleColor(COLORREF color)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		SuffixT_A_NR3D(->SetTitleColor(color));
	}

	void		CChart::SetTitleColor(COLORREF color, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		if(!CheckSubPlotIndex(nPlotIndex))return;

		if(IsSingleLayer(m_pPara->nType))
			SuffixT_S(->SetTitleColor(color));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetTitleColor(color));
		else
			return;
	}

	LOGFONT	CChart::GetTitleFont()
	{
		LOGFONT logFont={0};
		HFONT hfont=(HFONT)GetStockObject(DEFAULT_GUI_FONT);
		if (hfont!=NULL)
		{
			::GetObject(hfont, sizeof(LOGFONT), &logFont);
			/* [FIX W11] DEFAULT_GUI_FONT is a stock object: must NOT DeleteObject */
		}

		if(!m_pPara)return logFont;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return logFont;
		
		return SuffixT_A_Def(->GetTitleFont(), logFont);
	}

	LOGFONT	CChart::GetTitleFont(int nPlotIndex)
	{
		LOGFONT logFont={0};
		HFONT hfont=(HFONT)GetStockObject(DEFAULT_GUI_FONT);
		if (hfont!=NULL)
		{
			::GetObject(hfont, sizeof(LOGFONT), &logFont);
			/* [FIX W11] DEFAULT_GUI_FONT is a stock object: must NOT DeleteObject */
		}

		if(!m_pPara)return logFont;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return logFont;
		
		if(!CheckSubPlotIndex(nPlotIndex))return logFont;
		
		if(IsSingleLayer(m_pPara->nType))
			return SuffixT_S_Def(->GetTitleFont(), logFont);
		else if(IsMultiLayer(m_pPara->nType))
			return SuffixT_M_Def(->GetSubPlot(nPlotIndex)->GetTitleFont(), logFont);
		else if(IsReal3DChart(m_pPara->nType))
			return SuffixT_R3D_Def(->GetTitleFont(), logFont);
		else
			return logFont;
	}

	void	CChart::SetTitleFont(LOGFONT logFont)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		SuffixT_A(->SetTitleFont(logFont));
	}

	void	CChart::SetTitleFont(LOGFONT logFont, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		if(!CheckSubPlotIndex(nPlotIndex))return;

		if(IsSingleLayer(m_pPara->nType))
			SuffixT_S(->SetTitleFont(logFont));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetTitleFont(logFont));
		else if(IsReal3DChart(m_pPara->nType))
			SuffixT_R3D(->SetTitleFont(logFont));
		else
			return;
	}

	void	CChart::SetShowParentTitle(bool set)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		if(m_pPara->nType == kTypeLayered)((CLayeredPlotImplI*)m_pPara->pPlot)->SetShowParentTitle(set);
		else if(m_pPara->nType == kTypeShareX)((CShareXPlotImplI*)m_pPara->pPlot)->SetShowParentTitle(set);
	}

	// 获得图像副标题
	TCHAR*	CChart::GetSubTitle()
	{
		if(!m_pPara)return (TCHAR *)CGlobal::m_strNull.c_str();
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return (TCHAR *)CGlobal::m_strNull.c_str();
		
		return (TCHAR *)SuffixT_A_NR3D(->GetSubTitle().c_str());
	}
	// 获得子图副标题，可用于分裂视图、分层视图、共享X轴视图
	TCHAR*	CChart::GetSubTitle(int nPlotIndex)
	{
		if(!m_pPara)return (TCHAR *)CGlobal::m_strNull.c_str();
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return (TCHAR *)CGlobal::m_strNull.c_str();
		
		if(!CheckSubPlotIndex(nPlotIndex))return (TCHAR *)CGlobal::m_strNull.c_str();
		
		if(IsSingleLayer(m_pPara->nType))return (TCHAR *)SuffixT_S(->GetSubTitle().c_str());
		else if(IsMultiLayer(m_pPara->nType))return (TCHAR *)SuffixT_M(->GetSubPlot(nPlotIndex)->GetSubTitle().c_str());
		else return (TCHAR *)CGlobal::m_strNull.c_str();
	}
	// 设置图像副标题
	void	CChart::SetSubTitle(const TCHAR* title)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		SuffixT_A_NR3D(->SetSubTitle(title));
	}
	// 设置子图副标题
	void	CChart::SetSubTitle(const TCHAR* title, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		if(IsSingleLayer(m_pPara->nType))SuffixT_S(->SetSubTitle(title));
		else if(IsMultiLayer(m_pPara->nType))SuffixT_M(->GetSubPlot(nPlotIndex)->SetSubTitle(title));
		else return;
	}
	// 获得图像副标题位置
	int		CChart::GetSubTitlePosition()
	{
		if(!m_pPara)return 0;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return 0;
		return SuffixT_A_NR3D(->GetSubTitlePosition());
	}
	// 获得子图副标题位置
	int		CChart::GetSubTitlePosition(int nPlotIndex)
	{
		if(!m_pPara)return 0;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return 0;
		
		if(!CheckSubPlotIndex(nPlotIndex))return 0;
		
		if(IsSingleLayer(m_pPara->nType))
			return SuffixT_S(->GetSubTitlePosition());
		else if(IsMultiLayer(m_pPara->nType))
			return SuffixT_M(->GetSubPlot(nPlotIndex)->GetSubTitlePosition());
		else
			return 0;
	}
	// 设置图像副标题位置。负数：左；0：中；正数：右
	void	CChart::SetSubTitlePosition(int position)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		SuffixT_A_NR3D(->SetSubTitlePosition(position));
	}
	// 设置子图副标题位置。负数：左；0：中；正数：右
	void	CChart::SetSubTitlePosition(int position, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		if(IsSingleLayer(m_pPara->nType))
			SuffixT_S(->SetSubTitlePosition(position));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetSubTitlePosition(position));
		else
			return;
	}
	// 图像副标题是否显示
	bool	CChart::IsSubTitleShow()
	{
		if(!m_pPara)return false;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return false;
		
		return SuffixT_A_NR3D(->IsSubTitleShow());
	}
	// 子图副标题是否显示
	bool	CChart::IsSubTitleShow(int nPlotIndex)
	{
		if(!m_pPara)return false;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return false;
		
		if(!CheckSubPlotIndex(nPlotIndex))return false;
		
		if(IsSingleLayer(m_pPara->nType))
			return SuffixT_S(->IsSubTitleShow());
		else if(IsMultiLayer(m_pPara->nType))
			return SuffixT_M(->GetSubPlot(nPlotIndex)->IsSubTitleShow());
		else
			return false;
	}
	// 设置显示图像副标题
	void	CChart::SetSubTitleShow(bool show)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		SuffixT_A_NR3D(->SetSubTitleShow(show));
	}
	// 设置显示子图副标题
	void	CChart::SetSubTitleShow(bool show, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		if(IsSingleLayer(m_pPara->nType))
			SuffixT_S(->SetSubTitleShow(show));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetSubTitleShow(show));
		else
			return;
	}
	// 获得图像副标题颜色
	COLORREF	CChart::GetSubTitleColor()
	{
		if(!m_pPara)return 0;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return 0;
		
		return SuffixT_A_NR3D(->GetSubTitleColor());
	}
	// 获得子图副标题颜色
	COLORREF	CChart::GetSubTitleColor(int nPlotIndex)
	{
		if(!m_pPara)return 0;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return 0;
		
		if(!CheckSubPlotIndex(nPlotIndex))return 0;
		
		if(IsSingleLayer(m_pPara->nType))
			return SuffixT_S(->GetSubTitleColor());
		else if(IsMultiLayer(m_pPara->nType))
			return SuffixT_M(->GetSubPlot(nPlotIndex)->GetSubTitleColor());
		else
			return 0;
	}
	// 设置图像副标题颜色
	void	CChart::SetSubTitleColor(COLORREF color)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		SuffixT_A_NR3D(->SetSubTitleColor(color));
	}
	// 设置子图副标题颜色
	void	CChart::SetSubTitleColor(COLORREF color, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		if(IsSingleLayer(m_pPara->nType))
			SuffixT_S(->SetSubTitleColor(color));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetSubTitleColor(color));
		else
			return;
	}
	// 获得副标题字体
	LOGFONT	CChart::GetSubTitleFont()
	{
		LOGFONT logFont={0};
		HFONT hfont=(HFONT)GetStockObject(DEFAULT_GUI_FONT);
		if (hfont!=NULL)
		{
			::GetObject(hfont, sizeof(LOGFONT), &logFont);
			/* [FIX W11] DEFAULT_GUI_FONT is a stock object: must NOT DeleteObject */
		}
		
		if(!m_pPara)return logFont;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return logFont;
		
		return SuffixT_A_NR3D_Def(->GetSubTitleFont(), logFont);
	}
	// 获得子图副标题字体
	LOGFONT	CChart::GetSubTitleFont(int nPlotIndex)
	{
		LOGFONT logFont={0};
		HFONT hfont=(HFONT)GetStockObject(DEFAULT_GUI_FONT);
		if (hfont!=NULL)
		{
			::GetObject(hfont, sizeof(LOGFONT), &logFont);
			/* [FIX W11] DEFAULT_GUI_FONT is a stock object: must NOT DeleteObject */
		}
		
		if(!m_pPara)return logFont;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return logFont;
		
		if(!CheckSubPlotIndex(nPlotIndex))return logFont;
		
		if(IsSingleLayer(m_pPara->nType))
			return SuffixT_S_Def(->GetSubTitleFont(), logFont);
		else if(IsMultiLayer(m_pPara->nType))
			return SuffixT_M_Def(->GetSubPlot(nPlotIndex)->GetSubTitleFont(), logFont);
		else
			return logFont;
	}
	// 设置副标题字体
	void	CChart::SetSubTitleFont(LOGFONT logFont)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		SuffixT_A_NR3D(->SetSubTitleFont(logFont));
	}
	// 设置子图副标题字体
	void	CChart::SetSubTitleFont(LOGFONT logFont, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		if(IsSingleLayer(m_pPara->nType))
			SuffixT_S(->SetSubTitleFont(logFont));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetSubTitleFont(logFont));
		else
			return;
	}

	void	CChart::SetLightColor(COLORREF color)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		SuffixT_A_NR3D(->SetLightColor(color));
	}

	void	CChart::SetLightColor(COLORREF color, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		if(IsSingleLayer(m_pPara->nType))
			SuffixT_S(->SetLightColor(color));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetLightColor(color));
		else
			return;
	}

	void	CChart::SetLightLineSize(int nSize)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		SuffixT_A_NR3D(->SetLightLineSize(nSize));
	}

	void	CChart::SetLightLineSize(int nSize, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		if(IsSingleLayer(m_pPara->nType))
			SuffixT_S(->SetLightLineSize(nSize));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetLightLineSize(nSize));
		else
			return;
	}

	void	CChart::SetLightLineStyle(int nStyle)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		SuffixT_A_NR3D(->SetLightLineStyle(nStyle));
	}

	void	CChart::SetLightLineStyle(int nStyle, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		if(IsSingleLayer(m_pPara->nType))
			SuffixT_S(->SetLightLineStyle(nStyle));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetLightLineStyle(nStyle));
		else
			return;
	}

	void	*CChart::GetAxis(int location, int nPlotIndex)
	{
		if(!m_pPara)return 0;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return 0;
		if(!CheckSubPlotIndex(nPlotIndex))return 0;
			
		if(IsSingleLayer(m_pPara->nType))
		{
			return SuffixT_S(->GetAxisByLocation(location));
		}
		else if(IsMultiLayer(m_pPara->nType))
		{
			return SuffixT_M(->GetSubPlot(nPlotIndex)->GetAxisByLocation(location));
		}
		else
		{
			return 0;
		}
	}

	void	*CChart::GetAxis(int location)
	{
		if(!m_pPara)return 0;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return 0;
		
		if(m_pPara->nType!=kTypeShareX)
			return GetAxis(location, 0);
		else
		{
			if(!CAxis::IsXAxis(location))
			{
				return ((CShareXPlotImplI*)m_pPara->pPlot)->GetLayer(0)->GetAxisByLocation(location);
			}
			else
			{
				return ((CShareXPlotImplI*)m_pPara->pPlot)->GetAxisByLocation(location);
			}
		}
	}

	void	*CChart::GetAbsAxis(int nIndex, int nPlotIndex)
	{
		if(!m_pPara)return 0;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return 0;
		if(!CheckSubPlotIndex(nPlotIndex))return 0;
		
		if(IsSingleLayer(m_pPara->nType))
		{
			return SuffixT_S(->GetAxis(nIndex));
		}
		else if(IsMultiLayer(m_pPara->nType))
		{
			return SuffixT_M(->GetSubPlot(nPlotIndex)->GetAxis(nIndex));
		}
		else
		{
			return 0;
		}
	}
	
	void	*CChart::GetAbsAxis(int nIndex)
	{
		if(!m_pPara)return 0;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return 0;
		
		if(m_pPara->nType!=kTypeShareX)
			return GetAbsAxis(nIndex, 0);
		else
		{
			return ((CShareXPlotImplI*)m_pPara->pPlot)->GetAxis(nIndex, 0);
		}
	}

	void	CChart::AddAxis(int location, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;

		if(IsSingleLayer(m_pPara->nType))
			SuffixT_S(->AddAxis(location));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->AddAxis(location));
	}

	void	CChart::DeleteAxes()
	{
		if(IsSingleLayer(m_pPara->nType))
			SuffixT_S(->DeleteAxes());
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(0)->DeleteAxes());
	}

	void	CChart::DeleteAxes(int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		if(IsSingleLayer(m_pPara->nType))
			SuffixT_S(->DeleteAxes());
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->DeleteAxes());
	}

	void	CChart::DeleteAxisByLocation(int location)
	{
		if(IsSingleLayer(m_pPara->nType))
			SuffixT_S(->DeleteAxisByLocation(location));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(0)->DeleteAxisByLocation(location));
	}

	void	CChart::DeleteAxisByLocation(int location, int nPlotIndex)
	{
		if(IsSingleLayer(m_pPara->nType))
			SuffixT_S(->DeleteAxisByLocation(location));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->DeleteAxisByLocation(location));
	}

	void	CChart::SetBLAxis(int nPlotIndex/* =0 */)
	{
		AddAxis(kLocationBottom);
		AddAxis(kLocationLeft);
	}

	void	CChart::SetAxisYTitleVertical(bool vertical, int location, int nPlotIndex)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location, nPlotIndex);
		if(axis)axis->SetYTitleVertical(vertical);
	}

	void	CChart::SetAxisYTitleVertical(bool vertical, int location)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location);
		if(axis)axis->SetYTitleVertical(vertical);
	}

	void		CChart::SetAxisSameColor(bool bSame, int location, int nPlotIndex)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location, nPlotIndex);
		if(axis)axis->SetSameColor(bSame);
	}
	void		CChart::SetAxisSameColor(bool bSame, int location)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location);
		if(axis)axis->SetSameColor(bSame);
	}

	TCHAR		*CChart::GetAxisTitle(int location, int nPlotIndex)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location, nPlotIndex);
		if(axis)return (TCHAR *)axis->GetTitle().c_str();
		return (TCHAR *)CGlobal::m_strNull.c_str();
	}

	TCHAR		*CChart::GetAxisTitle(int location)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location);
		if(axis)return (TCHAR *)axis->GetTitle().c_str();
		return (TCHAR *)CGlobal::m_strNull.c_str();
	}

	void	CChart::SetAxisTitle(const TCHAR* title, int location, int nPlotIndex)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location, nPlotIndex);
		if(axis)axis->SetTitle(title);
	}

	void	CChart::SetAxisTitle(const TCHAR* title, int location)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location);
		if(axis)axis->SetTitle(title);
	}

	void	CChart::SetAxisTitleFont(LOGFONT logFont, int location, int nPlotIndex)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location, nPlotIndex);
		if(axis)axis->SetTitleFont(logFont);
	}

	void	CChart::SetAxisTitleFont(LOGFONT logFont, int location)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location);
		if(axis)axis->SetTitleFont(logFont);
	}

	void	CChart::SetAxisLabelFont(LOGFONT logFont, int location, int nPlotIndex)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location, nPlotIndex);
		if(axis)axis->SetLabelFont(logFont);
	}

	void	CChart::SetAxisLabelFont(LOGFONT logFont, int location)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location);
		if(axis)axis->SetLabelFont(logFont);
	}

	void	CChart::SetAxisLabelAtEnd(bool bEnd, int location, int nPlotIndex)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location, nPlotIndex);
		if(axis)axis->SetTickLabelSEOnly(bEnd);
	}

	void	CChart::SetAxisLabelAtEnd(bool bEnd, int location)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location);
		if(axis)axis->SetTickLabelSEOnly(bEnd);
	}

	void	CChart::SetAxisLabelWithdraw(bool bWithdraw, int location, int nPlotIndex)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location, nPlotIndex);
		if(axis)axis->SetTickLabelWithdraw(bWithdraw);
	}

	void	CChart::SetAxisLabelWithdraw(bool bWithdraw, int location)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location);
		if(axis)axis->SetTickLabelWithdraw(bWithdraw);
	}

	void	CChart::SetAxisLabelWithdrawLength(int nLen, int location, int nPlotIndex)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location, nPlotIndex);
		if(axis)axis->SetTickLabelWithdrawLength(nLen);
	}

	void	CChart::SetAxisLabelWithdrawLength(int nLen, int location)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location);
		if(axis)axis->SetTickLabelWithdrawLength(nLen);
	}

	void	CChart::SetAxisTitlePosition(int position, int location, int nPlotIndex)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location, nPlotIndex);
		if(axis)axis->SetTitlePosition(position);
	}

	void	CChart::SetAxisTitlePosition(int position, int location)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location);
		if(axis)axis->SetTitlePosition(position);
	}

	void	CChart::SetAxisTitleColor(COLORREF cr, int location, int nPlotIndex)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location, nPlotIndex);
		if(axis)axis->SetTitleColor(cr);
	}
	void	CChart::SetAxisTitleColor(COLORREF cr, int location)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location);
		if(axis)axis->SetTitleColor(cr);
	}

	void	CChart::SetAxisGap(int gap, int location, int nPlotIndex)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location, nPlotIndex);
		if(axis)axis->SetAxisGap(gap);
	}

	void	CChart::SetAxisGap(int gap, int location)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location);
		if(axis)axis->SetAxisGap(gap);
	}

	void	CChart::SetAxesGap(int gap)
	{
		if(IsSingleLayer(m_pPara->nType))
			SuffixT_S(->SetAxesGap(true, gap));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(0)->SetAxesGap(true, 0));
	}

	void	CChart::SetAxisTickPosition(int pos, int location, int nPlotIndex)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location, nPlotIndex);
		if(axis)axis->SetTickPosition(pos);
	}

	void	CChart::SetAxisTickPosition(int pos, int location)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location);
		if(axis)axis->SetTickPosition(pos);
	}

	void	CChart::SetAxisMinorTickPosition(int pos, int location, int nPlotIndex)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location, nPlotIndex);
		if(axis)axis->SetMinorTickPosition(pos);
	}

	void	CChart::SetAxisMinorTickPosition(int pos, int location)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location);
		if(axis)axis->SetMinorTickPosition(pos);
	}

	void	CChart::SetAxisTickColor(COLORREF cr, int location, int nPlotIndex)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location, nPlotIndex);
		if(axis)axis->SetTickColor(cr);
	}
	void	CChart::SetAxisTickColor(COLORREF cr, int location)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location);
		if(axis)axis->SetTickColor(cr);
	}
	void	CChart::SetAxisMinorTickColor(COLORREF cr, int location, int nPlotIndex)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location, nPlotIndex);
		if(axis)axis->SetMinorTickColor(cr);
	}
	void	CChart::SetAxisMinorTickColor(COLORREF cr, int location)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location);
		if(axis)axis->SetMinorTickColor(cr);
	}

	void	CChart::SetAxisTickShow(bool show, int location)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location);
		if(axis)axis->SetShowMajorTicks(show);
	}

	void	CChart::SetAxisTickShow(bool show, int location, int nPlotIndex)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location, nPlotIndex);
		if(axis)axis->SetShowMajorTicks(show);
	}

	void	CChart::SetAxisMinorTickShow(bool show, int location)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location);
		if(axis)axis->SetShowMinorTicks(show);
	}

	void	CChart::SetAxisMinorTickShow(bool show, int location, int nPlotIndex)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location, nPlotIndex);
		if(axis)axis->SetShowMinorTicks(show);
	}

	void	CChart::SetAxisToTime(bool bTime, int location, int nPlotIndex)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location, nPlotIndex);
		if(axis)axis->SetTime(bTime);
	}

	void	CChart::SetAxisToTime(bool bTime, int location)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location);
		if(axis)axis->SetTime(bTime);
	}

	void	CChart::SetBottomAxisToTime(bool bTime, int nPlotIndex)
	{
		SetAxisToTime(bTime, 1, nPlotIndex);
	}

	void	CChart::SetBottomAxisToTime(bool bTime)
	{
		SetAxisToTime(bTime, 1);
	}

	void	CChart::SetAxisTimeFormat(TCHAR *format, int location, int nPlotIndex)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location, nPlotIndex);
		if(axis)axis->SetTimeFormat(format);
	}

	void	CChart::SetAxisTimeFormat(TCHAR *format, int location)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location);
		if(axis)axis->SetTimeFormat(format);
	}

	void	CChart::SetAxisTimeMixMode(bool bMix, int location, int nPlotIndex)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location, nPlotIndex);
		if(axis)axis->SetMixTime(bMix);
	}

	void	CChart::SetAxisTimeMixMode(bool bMix, int location)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location);
		if(axis)axis->SetMixTime(bMix);
	}

	void	CChart::SetAxisDecimalTimeFormat(TCHAR *format, int location, int nPlotIndex)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location, nPlotIndex);
		if(axis)axis->SetDecimalTimeFormat(format);
	}

	void	CChart::SetAxisDecimalTimeFormat(TCHAR *format, int location)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location);
		if(axis)axis->SetDecimalTimeFormat(format);
	}

	void	CChart::SetAxisOmitZeroDecimalTime(bool omit, int location, int nPlotIndex)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location, nPlotIndex);
		if(axis)axis->SetOmitZeroDecimalTime(omit);
	}

	void	CChart::SetAxisOmitZeroDecimalTime(bool omit, int location)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location);
		if(axis)axis->SetOmitZeroDecimalTime(omit);
	}

	void	CChart::SetAxisTimeBase(TCHAR *strTime, TCHAR *strFmt, int location, int nPlotIndex)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location, nPlotIndex);
		if(axis)axis->SetTimeBase(strTime, strFmt);
	}

	void	CChart::SetAxisTimeBase(TCHAR *strTime, TCHAR *strFmt, int location)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location);
		if(axis)axis->SetTimeBase(strTime, strFmt);
	}

	void	CChart::SetAxisColorBar(bool bShow, int location, int nPlotIndex)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location, nPlotIndex);
		if(axis)axis->SetShowColorBar(bShow);
	}

	void	CChart::SetAxisColorBar(bool bShow, int location)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location);
		if(axis)axis->SetShowColorBar(bShow);
	}

	void	CChart::SetAxisColor(COLORREF color, int location, int nPlotIndex)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location, nPlotIndex);
		if(axis)axis->SetAxisColor(color);
	}

	void	CChart::SetAxisColor(COLORREF color, int location)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location);
		if(axis)axis->SetAxisColor(color);
	}

	void	CChart::SetAxisLabelShow(bool bShow, int location, int nPlotIndex)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location, nPlotIndex);
		if(axis)axis->SetTickLabelShow(bShow);
	}

	void	CChart::SetAxisLabelShow(bool bShow, int location)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location);
		if(axis)axis->SetTickLabelShow(bShow);
	}

	void	CChart::SetAxisLabelFormat(TCHAR *format, int location, int nPlotIndex)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location, nPlotIndex);
		if(axis)axis->SetLabelFormat(format);
	}
	void	CChart::SetAxisLabelFormat(TCHAR *format, int location)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location);
		if(axis)axis->SetLabelFormat(format);
	}

	void	CChart::SetAxisLabelColor(COLORREF cr, int location, int nPlotIndex)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location, nPlotIndex);
		if(axis)axis->SetTickLabelColor(cr);
	}
	void	CChart::SetAxisLabelColor(COLORREF cr, int location)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location);
		if(axis)axis->SetTickLabelColor(cr);
	}

	void	CChart::SetAxisShow(bool bShow, int location, int nPlotIndex)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location, nPlotIndex);
		if(axis)axis->SetVisible(bShow);
	}

	void	CChart::SetAxisShow(bool bShow, int location)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location);
		if(axis)axis->SetVisible(bShow);
	}

	bool	CChart::IsAxisShow(int location, int nPlotIndex)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location, nPlotIndex);
		if(axis)return axis->IsVisible();
		else return false;
	}

	bool	CChart::IsAxisShow(int location)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location);
		if(axis)return axis->IsVisible();
		else return false;
	}

	void	CChart::SetAxesCompact(int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;

		if(IsSingleLayer(m_pPara->nType))
			SuffixT_S(->SetAxesCompact());
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetAxesCompact());
	}

	void	CChart::AddRange4LabelHiden(double low, double high, int location, int nPlotIndex)
	{
		DataRange range;
		range.val[0] = low;
		range.val[1] = high;
		
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location, nPlotIndex);
		if(axis)axis->GetRanges4LabelHiden().push_back(range);
	}

	void	CChart::AddRange4LabelHiden(double low, double high, int location)
	{
		DataRange range;
		range.val[0] = low;
		range.val[1] = high;

		CAxisImpl *axis = (CAxisImpl *)GetAxis(location);
		if(axis)axis->GetRanges4LabelHiden().push_back(range);
	}

	void	CChart::SetManualLabel(bool bReplace, int location)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location);
		if(axis)axis->SetManualLabel(bReplace);
	}

	void	CChart::SetManualLabel(bool bReplace, int location, int nPlotIndex)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location, nPlotIndex);
		if(axis)axis->SetManualLabel(bReplace);
	}

	void	CChart::AddAlternateLabel(TCHAR *label, int location)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location);
		if(axis)axis->GetAlternateLabels().push_back(label);
	}

	void	CChart::AddAlternateLabel(TCHAR *label, int location, int nPlotIndex)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location, nPlotIndex);
		if(axis)axis->GetAlternateLabels().push_back(label);
	}

	void	CChart::ClrAlternateLabel(int location)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location);
		if(axis)axis->GetAlternateLabels().clear();
	}

	void	CChart::ClrAlternateLabel(int location, int nPlotIndex)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location, nPlotIndex);
		if(axis)axis->GetAlternateLabels().clear();
	}

	void	CChart::SetXLabelRotate(bool bRot, int location, int nPlotIndex)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location, nPlotIndex);
		if(axis)axis->SetXLabelRotate(bRot);
	}

	void	CChart::SetXLabelRotate(bool bRot, int location)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location);
		if(axis)axis->SetXLabelRotate(bRot);
	}

	void	CChart::SetXLabelRotateDirect(int direct, int location, int nPlotIndex)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location, nPlotIndex);
		if(axis)axis->SetXLabelRotateMethod(direct);
	}

	void	CChart::SetXLabelRotateDirect(int direct, int location)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location);
		if(axis)axis->SetXLabelRotateMethod(direct);
	}

	void	CChart::SetReplaceFirstLabel(bool bReplace, int location)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location);
		if(axis)axis->SetReplaceFirstLabel(bReplace);
	}
	
	void	CChart::SetReplaceFirstLabel(bool bReplace, int location, int nPlotIndex)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location, nPlotIndex);
		if(axis)axis->SetReplaceFirstLabel(bReplace);
	}

	void	CChart::SetAlternateFirstLabel(TCHAR* strLabel, int location)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location);
		if(axis)axis->SetAlternateFirstLabel(strLabel);
	}
	
	void	CChart::SetAlternateFirstLabel(TCHAR* strLabel, int location, int nPlotIndex)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location, nPlotIndex);
		if(axis)axis->SetAlternateFirstLabel(strLabel);
	}

	void	CChart::SetReplaceLastLabel(bool bReplace, int location)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location);
		if(axis)axis->SetReplaceLastLabel(bReplace);
	}
	
	void	CChart::SetReplaceLastLabel(bool bReplace, int location, int nPlotIndex)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location, nPlotIndex);
		if(axis)axis->SetReplaceLastLabel(bReplace);
	}
	
	void	CChart::SetAlternateLastLabel(TCHAR* strLabel, int location)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location);
		if(axis)axis->SetAlternateLastLabel(strLabel);
	}
	
	void	CChart::SetAlternateLastLabel(TCHAR* strLabel, int location, int nPlotIndex)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location, nPlotIndex);
		if(axis)axis->SetAlternateLastLabel(strLabel);
	}

	void	CChart::SetAxisScaleFactorA(double fA, int location)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location);
		if(axis)axis->SetScaleFactorA(fA);
	}

	void	CChart::SetAxisScaleFactorA(double fA, int location, int nPlotIndex)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location, nPlotIndex);
		if(axis)axis->SetScaleFactorA(fA);
	}

	void	CChart::SetAxisScaleFactorB(double fB, int location)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location);
		if(axis)axis->SetScaleFactorB(fB);
	}

	void	CChart::SetAxisScaleFactorB(double fB, int location, int nPlotIndex)
	{
		CAxisImpl *axis = (CAxisImpl *)GetAxis(location, nPlotIndex);
		if(axis)axis->SetScaleFactorB(fB);
	}

	void	CChart::SetXAutoTicks(bool bAuto, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		if(IsSingleLayer(m_pPara->nType))
			SuffixT_S(->SetXAutoMajorTick(bAuto));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetXAutoMajorTick(bAuto));
	}

	void	CChart::SetXAutoTicks(bool bAuto)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;

		if(m_pPara->nType!=kTypeShareX)
			SetXAutoTicks(bAuto, 0);
		else
			((CShareXPlotImplI*)m_pPara->pPlot)->SetXAutoMajorTick(bAuto);
	}

	void	CChart::SetYAutoTicks(bool bAuto, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		if(IsSingleLayer(m_pPara->nType))
			SuffixT_S(->SetYAutoMajorTick(bAuto));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetYAutoMajorTick(bAuto));
	}

	void	CChart::SetYAutoTicks(bool bAuto)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		if(m_pPara->nType!=kTypeShareX)
			SetYAutoTicks(bAuto, 0);
		else
			((CShareXPlotImplI*)m_pPara->pPlot)->GetSubPlot(0)->SetYAutoMajorTick(bAuto);
	}

	void	CChart::SetXTickCount(int count, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		if(IsSingleLayer(m_pPara->nType))
		{
			SuffixT_S(->SetXTickCount(count));
			SuffixT_S(->SetXAutoMajorTick(false));
		}
		else if(IsMultiLayer(m_pPara->nType))
		{
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetXTickCount(count));
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetXAutoMajorTick(false));
		}
	}

	void	CChart::SetXTickCount(int count)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		if(m_pPara->nType!=kTypeShareX)
			SetXTickCount(count, 0);
		else
		{
			((CShareXPlotImplI*)m_pPara->pPlot)->GetSubPlot(0)->SetXTickCount(count);
			((CShareXPlotImplI*)m_pPara->pPlot)->SetXAutoMajorTick(false);
		}
	}

	void	CChart::SetYTickCount(int count, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		if(IsSingleLayer(m_pPara->nType))
		{
			SuffixT_S(->SetYTickCount(count));
			SuffixT_S(->SetYAutoMajorTick(false));
		}
		else if(IsMultiLayer(m_pPara->nType))
		{
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetYTickCount(count));
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetYAutoMajorTick(false));
		}
	}

	void	CChart::SetYTickCount(int count)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		if(m_pPara->nType!=kTypeShareX)
			SetYTickCount(count, 0);
		else
		{
			((CShareXPlotImplI*)m_pPara->pPlot)->GetSubPlot(0)->SetYTickCount(count);
			((CShareXPlotImplI*)m_pPara->pPlot)->SetYAutoMajorTick(false);
		}
	}

	void	CChart::SetXAutoMinorTicks(bool bAuto, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		if(IsSingleLayer(m_pPara->nType))
			SuffixT_S(->SetXAutoMinorTick(bAuto));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetXAutoMinorTick(bAuto));
	}

	void	CChart::SetXAutoMinorTicks(bool bAuto)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;

		if(m_pPara->nType!=kTypeShareX)
			SetXAutoMinorTicks(bAuto, 0);
		else
			((CShareXPlotImplI*)m_pPara->pPlot)->GetSubPlot(0)->SetXAutoMinorTick(bAuto);
	}
	// 子图自动设置Y坐标轴副刻度数
	void	CChart::SetYAutoMinorTicks(bool bAuto, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		if(IsSingleLayer(m_pPara->nType))
			SuffixT_S(->SetYAutoMinorTick(bAuto));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetYAutoMinorTick(bAuto));
	}

	void	CChart::SetYAutoMinorTicks(bool bAuto)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		if(m_pPara->nType!=kTypeShareX)
			SetYAutoMinorTicks(bAuto, 0);
		else
			((CShareXPlotImplI*)m_pPara->pPlot)->GetSubPlot(0)->SetYAutoMinorTick(bAuto);
	}

	void	CChart::SetXMinorTickCount(int count, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		if(IsSingleLayer(m_pPara->nType))
		{
			SuffixT_S(->SetXMinorTickCount(count));
			SuffixT_S(->SetXAutoMinorTick(false));
		}
		else if(IsMultiLayer(m_pPara->nType))
		{
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetXMinorTickCount(count));
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetXAutoMinorTick(false));
		}
	}

	void	CChart::SetXMinorTickCount(int count)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		if(m_pPara->nType!=kTypeShareX)
			SetXMinorTickCount(count, 0);
		else
		{
			((CShareXPlotImplI*)m_pPara->pPlot)->GetSubPlot(0)->SetXMinorTickCount(count);
			((CShareXPlotImplI*)m_pPara->pPlot)->GetSubPlot(0)->SetXAutoMinorTick(false);
		}
	}

	void	CChart::SetYMinorTickCount(int count, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		if(IsSingleLayer(m_pPara->nType))
		{
			SuffixT_S(->SetYMinorTickCount(count));
			SuffixT_S(->SetYAutoMinorTick(false));
		}
		else if(IsMultiLayer(m_pPara->nType))
		{
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetYMinorTickCount(count));
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetYAutoMinorTick(false));
		}
	}

	void	CChart::SetYMinorTickCount(int count)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		if(m_pPara->nType!=kTypeShareX)
			SetYMinorTickCount(count, 0);
		else
		{
			((CShareXPlotImplI*)m_pPara->pPlot)->GetSubPlot(0)->SetYMinorTickCount(count);
			((CShareXPlotImplI*)m_pPara->pPlot)->GetSubPlot(0)->SetYAutoMinorTick(false);
		}
	}

	void	CChart::SetZAutoTicks(bool bAuto)
	{
		if(!m_pPara)return;

		if(m_pPara->nType==kTypeXY3D)
		{
			((CXY3DPlotImplI*)m_pPara->pPlot)->GetClsRange(2)->SetAutoMajorTick(bAuto);
		}
		else if(m_pPara->nType==kType3DLine)
		{
			((CTDLinePlotImplI*)m_pPara->pPlot)->GetClsRange(2)->SetAutoMajorTick(bAuto);
		}
		else if(m_pPara->nType==kType3DSurface)
		{
			((CTDSurfacePlotImplI*)m_pPara->pPlot)->GetClsRange(2)->SetAutoMajorTick(bAuto);
		}
	}

	void	CChart::SetZAutoMinorTicks(bool bAuto)
	{
		if(!m_pPara)return;

		if(m_pPara->nType==kTypeXY3D)
		{
			((CXY3DPlotImplI*)m_pPara->pPlot)->GetClsRange(2)->SetAutoMinorTick(bAuto);
		}
		else if(m_pPara->nType==kType3DLine)
		{
			((CTDLinePlotImplI*)m_pPara->pPlot)->GetClsRange(2)->SetAutoMinorTick(bAuto);
		}
		else if(m_pPara->nType==kType3DSurface)
		{
			((CTDSurfacePlotImplI*)m_pPara->pPlot)->GetClsRange(2)->SetAutoMinorTick(bAuto);
		}
	}

	void	CChart::SetZTickCount(int count)
	{
		if(!m_pPara)return;
		
		if(m_pPara->nType==kTypeXY3D)
		{
			((CXY3DPlotImplI*)m_pPara->pPlot)->SetZTickCount(count);
		}
		else if(m_pPara->nType==kType3DLine)
		{
			((CTDLinePlotImplI*)m_pPara->pPlot)->GetClsRange(2)->SetTickCount(count);
		}
		else if(m_pPara->nType==kType3DSurface)
		{
			((CTDSurfacePlotImplI*)m_pPara->pPlot)->GetClsRange(2)->SetTickCount(count);
		}
		SetZAutoTicks(false);
	}

	void	CChart::SetZMinorTickCount(int count)
	{
		if(!m_pPara)return;

		if(m_pPara->nType==kTypeXY3D)
		{
			((CXY3DPlotImplI*)m_pPara->pPlot)->SetZMinorTickCount(count);
		}
		else if(m_pPara->nType==kType3DLine)
		{
			((CTDLinePlotImplI*)m_pPara->pPlot)->GetClsRange(2)->SetMinorTickCount(count);
		}
		else if(m_pPara->nType==kType3DSurface)
		{
			((CTDSurfacePlotImplI*)m_pPara->pPlot)->GetClsRange(2)->SetMinorTickCount(count);
		}
		SetZAutoMinorTicks(false);
	}

	void	CChart::SetXRangeByInterval(bool bBy, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		if(IsSingleLayer(m_pPara->nType))
			SuffixT_S(->SetXRangeByInterval(bBy));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetXRangeByInterval(bBy));
	}

	void	CChart::SetXRangeByInterval(bool bBy)
	{
		if(m_pPara->nType!=kTypeShareX)
			SetXRangeByInterval(bBy, 0);
		else
			((CShareXPlotImplI*)m_pPara->pPlot)->GetSubPlot(0)->SetXRangeByInterval(bBy);
	}

	void	CChart::SetYRangeByInterval(bool bBy, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		if(IsSingleLayer(m_pPara->nType))
			SuffixT_S(->SetYRangeByInterval(bBy));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetYRangeByInterval(bBy));
	}

	void	CChart::SetYRangeByInterval(bool bBy)
	{
		if(m_pPara->nType!=kTypeShareX)
			SetYRangeByInterval(bBy, 0);
		else
			((CShareXPlotImplI*)m_pPara->pPlot)->GetSubPlot(0)->SetYRangeByInterval(bBy);
	}

	void	CChart::SetXTicksInterval(double interval, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		if(IsSingleLayer(m_pPara->nType))
			SuffixT_S(->SetXTicksInterval(interval));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetXTicksInterval(interval));
	}

	void	CChart::SetXTicksInterval(double interval)
	{
		if(m_pPara->nType!=kTypeShareX)
			SetXTicksInterval(interval, 0);
		else
			((CShareXPlotImplI*)m_pPara->pPlot)->GetSubPlot(0)->SetXTicksInterval(interval);
	}

	void	CChart::SetYTicksInterval(double interval, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		if(IsSingleLayer(m_pPara->nType))
			SuffixT_S(->SetYTicksInterval(interval));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetYTicksInterval(interval));
	}

	void	CChart::SetYTicksInterval(double interval)
	{
		if(m_pPara->nType!=kTypeShareX)
			SetYTicksInterval(interval, 0);
		else
			((CShareXPlotImplI*)m_pPara->pPlot)->GetSubPlot(0)->SetYTicksInterval(interval);
	}

	void	CChart::SetXFloatTicks(bool flt, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		if(IsSingleLayer(m_pPara->nType))
			SuffixT_S(->SetXFloatTicks(flt));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetXFloatTicks(flt));
	}

	void	CChart::SetXFloatTicks(bool flt)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		if(m_pPara->nType!=kTypeShareX)
			SetXFloatTicks(flt, 0);
		else
			((CShareXPlotImplI*)m_pPara->pPlot)->GetSubPlot(0)->SetXFloatTicks(flt);
	}

	void	CChart::SetYFloatTicks(bool flt, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		if(IsSingleLayer(m_pPara->nType))
			SuffixT_S(->SetYFloatTicks(flt));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetYFloatTicks(flt));
	}

	void	CChart::SetYFloatTicks(bool flt)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		if(m_pPara->nType!=kTypeShareX)
			SetYFloatTicks(flt, 0);
		else
			((CShareXPlotImplI*)m_pPara->pPlot)->GetSubPlot(0)->SetYFloatTicks(flt);
	}

	void	CChart::SetXLogarithm(bool bLog, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;

		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		if(IsSingleLayer(m_pPara->nType))
			SuffixT_S(->SetXLogarithm(bLog));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetXLogarithm(bLog));
	}
	void	CChart::SetXLogarithm(bool bLog)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		if(m_pPara->nType!=kTypeShareX)
			SetXLogarithm(bLog, 0);
		else
			((CShareXPlotImplI*)m_pPara->pPlot)->GetSubPlot(0)->SetXLogarithm(bLog);
	}

	void	CChart::SetYLogarithm(bool bLog, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;

		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		if(IsSingleLayer(m_pPara->nType))
			SuffixT_S(->SetYLogarithm(bLog));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetYLogarithm(bLog));
	}

	void	CChart::SetYLogarithm(bool bLog)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		if(m_pPara->nType!=kTypeShareX)
			SetYLogarithm(bLog, 0);
		else
			((CShareXPlotImplI*)m_pPara->pPlot)->GetSubPlot(0)->SetYLogarithm(bLog);
	}

	void	CChart::SetXOpposite(bool bOpposite, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		if(IsSingleLayer(m_pPara->nType))
			SuffixT_S(->SetXOpposite(bOpposite));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetXOpposite(bOpposite));
	}

	void	CChart::SetXOpposite(bool bOpposite)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		if(m_pPara->nType!=kTypeShareX)
			SetXOpposite(bOpposite, 0);
		else
			((CShareXPlotImplI*)m_pPara->pPlot)->GetSubPlot(0)->SetXOpposite(bOpposite);
	}

	void	CChart::SetYOpposite(bool bOpposite, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		if(IsSingleLayer(m_pPara->nType))
			SuffixT_S(->SetYOpposite(bOpposite));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetYOpposite(bOpposite));
	}

	void	CChart::SetYOpposite(bool bOpposite)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		if(m_pPara->nType!=kTypeShareX)
			SetYOpposite(bOpposite, 0);
		else
			((CShareXPlotImplI*)m_pPara->pPlot)->GetSubPlot(0)->SetYOpposite(bOpposite);
	}

	void	CChart::SetXAtom(double atom, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;

		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		if(IsSingleLayer(m_pPara->nType))
			SuffixT_S(->SetXAtom(atom));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetXAtom(atom));
	}

	void	CChart::SetXAtom(double atom)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		if(m_pPara->nType!=kTypeShareX)
			SetXAtom(atom, 0);
		else
			((CShareXPlotImplI*)m_pPara->pPlot)->GetSubPlot(0)->SetXAtom(atom);
	}

	void	CChart::SetYAtom(double atom, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;

		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		if(IsSingleLayer(m_pPara->nType))
			SuffixT_S(->SetYAtom(atom));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetYAtom(atom));
	}

	void	CChart::SetYAtom(double atom)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		if(m_pPara->nType!=kTypeShareX)
			SetYAtom(atom, 0);
		else
			((CShareXPlotImplI*)m_pPara->pPlot)->GetSubPlot(0)->SetYAtom(atom);
	}

	void	CChart::SetXAtomZero(double zero, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		if(IsSingleLayer(m_pPara->nType))
			SuffixT_S(->SetXAtomZero(zero));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetXAtomZero(zero));
	}

	void	CChart::SetXAtomZero(double zero)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		if(m_pPara->nType!=kTypeShareX)
			SetXAtomZero(zero, 0);
		else
			((CShareXPlotImplI*)m_pPara->pPlot)->GetSubPlot(0)->SetXAtomZero(zero);
	}

	void	CChart::SetYAtomZero(double zero, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		if(IsSingleLayer(m_pPara->nType))
			SuffixT_S(->SetYAtomZero(zero));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetYAtomZero(zero));
	}

	void	CChart::SetYAtomZero(double zero)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		if(m_pPara->nType!=kTypeShareX)
			SetYAtomZero(zero, 0);
		else
			((CShareXPlotImplI*)m_pPara->pPlot)->GetSubPlot(0)->SetYAtomZero(zero);
	}

	void	CChart::SetXSegsPrefer(int segs, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;

		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		if(IsSingleLayer(m_pPara->nType))
			SuffixT_S(->SetXSegsPrefer(segs));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetXSegsPrefer(segs));
	}

	void	CChart::SetXSegsPrefer(int segs)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		if(m_pPara->nType!=kTypeShareX)
			SetXSegsPrefer(segs, 0);
		else
			((CShareXPlotImplI*)m_pPara->pPlot)->GetSubPlot(0)->SetXSegsPrefer(segs);
	}

	void	CChart::SetYSegsPrefer(int segs, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		if(IsSingleLayer(m_pPara->nType))
			SuffixT_S(->SetYSegsPrefer(segs));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetYSegsPrefer(segs));
	}

	void	CChart::SetYSegsPrefer(int segs)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		if(m_pPara->nType!=kTypeShareX)
			SetYSegsPrefer(segs, 0);
		else
			((CShareXPlotImplI*)m_pPara->pPlot)->GetSubPlot(0)->SetYSegsPrefer(segs);
	}

	void		CChart::SetXDenseTicks(bool dense, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		if(IsSingleLayer(m_pPara->nType))
			SuffixT_S(->SetXDenseTicks(dense));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetXDenseTicks(dense));
	}

	void		CChart::SetXDenseTicks(bool dense)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		if(m_pPara->nType!=kTypeShareX)
			SetXDenseTicks(dense, 0);
		else
			((CShareXPlotImplI*)m_pPara->pPlot)->GetSubPlot(0)->SetXDenseTicks(dense);
	}

	void		CChart::SetYDenseTicks(bool dense, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		if(IsSingleLayer(m_pPara->nType))
			SuffixT_S(->SetYDenseTicks(dense));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetYDenseTicks(dense));
	}

	void		CChart::SetYDenseTicks(bool dense)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		if(m_pPara->nType!=kTypeShareX)
			SetYDenseTicks(dense, 0);
		else
			((CShareXPlotImplI*)m_pPara->pPlot)->GetSubPlot(0)->SetYDenseTicks(dense);
	}

	void		CChart::SetPlotRange(double xRange[2], double yRange[2])
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;

		if(xRange[0] > xRange[1])swap(xRange[0], xRange[1]);
		if(yRange[0] > yRange[1])swap(yRange[0], yRange[1]);

		if(IsSingleLineLayer(m_pPara->nType) && !IsFieldChart(m_pPara->nType))
		{
			SuffixT_S_L(->SetXRange(xRange[0], xRange[1]));
			SuffixT_S_L(->SetYRange(yRange[0], yRange[1]));
		}
		else if(Is2DFieldChart(m_pPara->nType))
		{
			SuffixT_S_F(->SetContourRange(xRange, yRange));
		}
		else if(m_pPara->nType == kType3DSurface)
		{
			SuffixT_R3D_F(->SetContourRange(xRange, yRange));
		}
		else if(m_pPara->nType == kType3DLine)
		{
			SuffixT_R3D_L(->SetXRange(xRange[0], xRange[1]));
			SuffixT_R3D_L(->SetYRange(yRange[0], yRange[1]));
		}
	}

	void		CChart::SetPlotRange(double xl, double xu, double yl, double yu)
	{
		double xRange[2] = {xl, xu};
		double yRange[2] = {yl, yu};
		SetPlotRange(xRange, yRange);
	}

	void		CChart::SetXRange(double low, double high, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))
			return;

		if(IsSingleLayer(m_pPara->nType))
			SuffixT_S(->SetXRange(low, high));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetXRange(low, high));
		else if(IsReal3DChart(m_pPara->nType))
			SuffixT_R3D(->SetXRange(low, high));
	}

	void		CChart::SetXRange(double low, double high)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(m_pPara->nType!=kTypeShareX)
			SetXRange(low, high, 0);
		else
		{
			((CShareXPlotImplI*)m_pPara->pPlot)->SetXRange(low, high);
			for(int i=0; i<((CShareXPlotImplI*)m_pPara->pPlot)->GetSubPlotCount(); ++i)
			{
				((CShareXPlotImplI*)m_pPara->pPlot)->GetSubPlot(i)->SetXRange(low, high);
			}
			((CShareXPlotImplI*)m_pPara->pPlot)->SetOriginRange(false);
			((CShareXPlotImplI*)m_pPara->pPlot)->SetShareExact(true);
		}
	}

	void		CChart::SetYRange(double low, double high, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))
			return;

		if(IsSingleLayer(m_pPara->nType))
			SuffixT_S(->SetYRange(low, high));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetYRange(low, high));
		else if(IsReal3DChart(m_pPara->nType))
			SuffixT_R3D(->SetYRange(low, high));
	}

	void		CChart::SetYRange(double low, double high)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(m_pPara->nType!=kTypeShareX)
			SetYRange(low, high, 0);
		else
		{
			((CShareXPlotImplI*)m_pPara->pPlot)->SetYRange(low, high);
			for(int i=0; i<((CShareXPlotImplI*)m_pPara->pPlot)->GetSubPlotCount(); ++i)
			{
				((CShareXPlotImplI*)m_pPara->pPlot)->GetSubPlot(i)->SetYRange(low, high);
			}
		}
	}

	void		CChart::ResetPlotRange(int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))
			return;
		
		if(IsSingleLayer(m_pPara->nType))
			SuffixT_S(->ResetRanges());
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->ResetRanges());
		else if(IsReal3DChart(m_pPara->nType))
			SuffixT_R3D(->ResetRanges());
	}

	void		CChart::ResetPlotRange()
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(m_pPara->nType!=kTypeShareX)
			ResetPlotRange(0);
		else
		{
			((CShareXPlotImplI*)m_pPara->pPlot)->ResetRanges();
			for(int i=0; i<((CShareXPlotImplI*)m_pPara->pPlot)->GetSubPlotCount(); ++i)
			{
				((CShareXPlotImplI*)m_pPara->pPlot)->GetSubPlot(i)->ResetRanges();
			}
		}
	}

	void		CChart::SetAutoRange(bool bAuto)
	{
		SetXAutoRange(bAuto);
		SetYAutoRange(bAuto);
	}

	void		CChart::SetAutoRange(bool bAuto, int nPlotIndex)
	{
		SetXAutoRange(bAuto, nPlotIndex);
		SetYAutoRange(bAuto, nPlotIndex);
	}

	void		CChart::SetXAutoRange(bool bAuto)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;

		SuffixT_A_NS(->SetXAutoRange(bAuto));
	}

	void		CChart::SetYAutoRange(bool bAuto)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		SuffixT_A_NS(->SetYAutoRange(bAuto));
	}

	void		CChart::SetXAutoRange(bool bAuto, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;

		if(IsSingleLayer(m_pPara->nType))
			SuffixT_S(->SetXAutoRange(bAuto));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetXAutoRange(bAuto));
	}

	void		CChart::SetYAutoRange(bool bAuto, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		if(IsSingleLayer(m_pPara->nType))
			SuffixT_S(->SetYAutoRange(bAuto));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetYAutoRange(bAuto));
	}

	void		CChart::SetXExactRange(bool bExact, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;

		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->SetXExactRange(bExact));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetXExactRange(bExact));
	}

	void		CChart::SetYExactRange(bool bExact, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->SetYExactRange(bExact));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetYExactRange(bExact));
	}

	void		CChart::SetXOptimalExactRange(bool bExact, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;

		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->SetXOptimalExactRange(bExact));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetXOptimalExactRange(bExact));
	}

	void		CChart::SetYOptimalExactRange(bool bExact, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->SetYOptimalExactRange(bExact));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetYOptimalExactRange(bExact));
	}

	void		CChart::SetXOptimalExtend(bool bExtend, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;

		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->SetXOptimalExtend(bExtend));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetXOptimalExtend(bExtend));
	}

	void		CChart::SetYOptimalExtend(bool bExtend, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->SetYOptimalExtend(bExtend));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetYOptimalExtend(bExtend));
	}

	void	CChart::SetStaticRange(bool sr, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->SetStaticRange(sr));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetStaticRange(sr));
	}

	void	CChart::SetXStaticRange(bool sr, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->SetXStaticRange(sr));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetXStaticRange(sr));
	}

	void	CChart::SetYStaticRange(bool sr, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->SetYStaticRange(sr));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetYStaticRange(sr));
	}

	void	CChart::SetEqualXYAxis(bool bEqual)
	{
		if(!m_pPara)return;
		if(m_pPara->nType != kTypeXY || !m_pPara->pPlot)
			return;
		((CXYPlotImplI*)m_pPara->pPlot)->SetEqualXYAxis(bEqual);
	}

	void	CChart::SetEqualXYRange(bool bEqual)
	{
		if(!m_pPara)return;
		if(m_pPara->nType != kTypeXY || !m_pPara->pPlot)
			return;
		((CXYPlotImplI*)m_pPara->pPlot)->SetEqualXYRange(bEqual);
	}

	void	CChart::SetEqualXYScale(bool bEqual)
	{
		if(!m_pPara)return;
		if(m_pPara->nType != kTypeXY || !m_pPara->pPlot)
			return;
		((CXYPlotImplI*)m_pPara->pPlot)->SetEqualXYScale(bEqual);
	}

	void	CChart::SetClipXData(bool clip, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		if(!CheckSubPlotIndex(nPlotIndex))return;
		int dataID = GetDataID(nDataIndex);
		if(dataID<0)return;
		
		if(IsSingleLineLayer(m_pPara->nType) && !IsFieldChart(m_pPara->nType))
			SuffixT_S_L(->GetAbsPlotData(nDataIndex)->SetClipXData(clip));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetAbsPlotData(nDataIndex)->SetClipXData(clip));
	}

	void	CChart::SetClipYData(bool clip, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		if(!CheckSubPlotIndex(nPlotIndex))return;
		int dataID = GetDataID(nDataIndex);
		if(dataID<0)return;
		
		if(IsSingleLineLayer(m_pPara->nType) && !IsFieldChart(m_pPara->nType))
			SuffixT_S_L(->GetAbsPlotData(nDataIndex)->SetClipYData(clip));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetAbsPlotData(nDataIndex)->SetClipYData(clip));
	}

	void	CChart::SetXStartTime(TCHAR *strTime, TCHAR *fmt, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;

		time_t tmt;
		if(!MyStr2Time(strTime, fmt, tmt))return;
		
		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->SetXStartTime(tmt));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetXStartTime(tmt));
	}

	void	CChart::SetYStartTime(TCHAR *strTime, TCHAR *fmt, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		time_t tmt;
		if(!MyStr2Time(strTime, fmt, tmt))return;
		
		if(IsSingleLineLayer(m_pPara->nType))
			SuffixT_S_L(->SetYStartTime(tmt));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetYStartTime(tmt));
	}

	void	CChart::SetGridBindLayer(int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType != kTypeShareX || !m_pPara->pPlot)
			return;

		((CShareXPlotImplI*)m_pPara->pPlot)->SetGridBindLayer(nPlotIndex);
	}

	bool	CChart::GetGridLine(bool &MajorH, bool &MajorV, bool &MinorH, bool &MinorV, int nPlotIndex/* =0 */)
	{
		if(!m_pPara)return false;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return false;
		if(!CheckSubPlotIndex(nPlotIndex))
			return false;
		if(IsSingleLayer(m_pPara->nType))
		{
			MajorH = SuffixT_S(->IsMajorHGrids());
			MajorV = SuffixT_S(->IsMajorVGrids());
			MinorH = SuffixT_S(->IsMinorHGrids());
			MinorV = SuffixT_S(->IsMinorVGrids());
			return true;
		}
		else if(IsMultiLayer(m_pPara->nType))
		{
			MajorH = SuffixT_M(->GetSubPlot(nPlotIndex)->IsMajorHGrids());
			MajorV = SuffixT_M(->GetSubPlot(nPlotIndex)->IsMajorVGrids());
			MinorH = SuffixT_M(->GetSubPlot(nPlotIndex)->IsMinorHGrids());
			MinorV = SuffixT_M(->GetSubPlot(nPlotIndex)->IsMinorVGrids());
			return true;
		}
		return false;
	}

	bool	CChart::GetGridLine(bool &MajorH, bool &MajorV, bool &MinorH, bool &MinorV)
	{
		if(!m_pPara)return false;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return false;
		if(m_pPara->nType==kTypeShareX)
		{
			MajorH = ((CShareXPlotImplI*)m_pPara->pPlot)->IsMajorHGrids();
			MajorV = ((CShareXPlotImplI*)m_pPara->pPlot)->IsMajorVGrids();
			MinorH = ((CShareXPlotImplI*)m_pPara->pPlot)->IsMinorHGrids();
			MinorV = ((CShareXPlotImplI*)m_pPara->pPlot)->IsMinorVGrids();
			return true;
		}
		else
			return GetGridLine(MajorH, MajorV, MinorH, MinorV, 0);
	}

	void	CChart::SetGridLine(bool MajorH, bool MajorV, bool MinorH, bool MinorV, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))
			return;

		if(IsSingleLayer(m_pPara->nType))
		{
			SuffixT_S(->SetMajorHGrids(MajorH));
			SuffixT_S(->SetMajorVGrids(MajorV));
			SuffixT_S(->SetMinorHGrids(MinorH));
			SuffixT_S(->SetMinorVGrids(MinorV));
		}
		else if(IsMultiLayer(m_pPara->nType))
		{
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetMajorHGrids(MajorH));
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetMajorVGrids(MajorV));
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetMinorHGrids(MinorH));
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetMinorVGrids(MinorV));
		}
	}

	void	CChart::SetGridLine(bool MajorH, bool MajorV, bool MinorH, bool MinorV)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;

		if(m_pPara->nType==kTypeShareX)
		{
			((CShareXPlotImplI*)m_pPara->pPlot)->SetMajorHGrids(MajorH);
			((CShareXPlotImplI*)m_pPara->pPlot)->SetMajorVGrids(MajorV);
			((CShareXPlotImplI*)m_pPara->pPlot)->SetMinorHGrids(MinorH);
			((CShareXPlotImplI*)m_pPara->pPlot)->SetMinorVGrids(MinorV);
		}
		else
			SetGridLine(MajorH, MajorV, MinorH, MinorV, 0);
	}

	void		CChart::SetMajorGridColor(COLORREF color)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;

		if(m_pPara->nType==kTypeShareX)
		{
			((CShareXPlotImplI*)m_pPara->pPlot)->SetMajorGridColor(color);
		}
		else
			SetMajorGridColor(color, 0);
	}

	void		CChart::SetMajorGridColor(COLORREF color, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))
			return;

		if(IsSingleLayer(m_pPara->nType))
		{
			SuffixT_S(->SetMajorGridColor(color));
		}
		else if(IsMultiLayer(m_pPara->nType))
		{
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetMajorGridColor(color));
		}
	}

	void		CChart::SetMinorGridColor(COLORREF color)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		if(m_pPara->nType==kTypeShareX)
		{
			((CShareXPlotImplI*)m_pPara->pPlot)->SetMinorGridColor(color);
		}
		else
			SetMinorGridColor(color, 0);
	}

	void		CChart::SetMinorGridColor(COLORREF color, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))
			return;

		if(IsSingleLayer(m_pPara->nType))
		{
			SuffixT_S(->SetMinorGridColor(color));
		}
		else if(IsMultiLayer(m_pPara->nType))
		{
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetMinorGridColor(color));
		}
	}

	void		CChart::SetMajorGridLineSize(int nSize)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;

		if(m_pPara->nType==kTypeShareX)
		{
			((CShareXPlotImplI*)m_pPara->pPlot)->SetMajorGridLineSize(nSize);
		}
		else
			SetMajorGridLineSize(nSize, 0);
	}

	void		CChart::SetMajorGridLineSize(int nSize, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))
			return;

		if(IsSingleLayer(m_pPara->nType))
		{
			SuffixT_S(->SetMajorGridLineSize(nSize));
		}
		else if(IsMultiLayer(m_pPara->nType))
		{
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetMajorGridLineSize(nSize));
		}
	}

	void		CChart::SetMinorGridLineSize(int nSize)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		if(m_pPara->nType==kTypeShareX)
		{
			((CShareXPlotImplI*)m_pPara->pPlot)->SetMinorGridLineSize(nSize);
		}
		else
			SetMinorGridLineSize(nSize, 0);
	}

	void		CChart::SetMinorGridLineSize(int nSize, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))
			return;

		if(IsSingleLayer(m_pPara->nType))
		{
			SuffixT_S(->SetMinorGridLineSize(nSize));
		}
		else if(IsMultiLayer(m_pPara->nType))
		{
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetMinorGridLineSize(nSize));
		}
	}

	void		CChart::SetMajorGridLineStyle(int nStyle)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;

		if(m_pPara->nType==kTypeShareX)
		{
			((CShareXPlotImplI*)m_pPara->pPlot)->SetMajorGridLineStyle(nStyle);
		}
		else
			SetMajorGridLineStyle(nStyle, 0);
	}

	void		CChart::SetMajorGridLineStyle(int nStyle, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))
			return;

		if(IsSingleLayer(m_pPara->nType))
		{
			SuffixT_S(->SetMajorGridLineStyle(nStyle));
		}
		else if(IsMultiLayer(m_pPara->nType))
		{
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetMajorGridLineStyle(nStyle));
		}
	}

	void		CChart::SetMinorGridLineStyle(int nStyle)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;

		if(m_pPara->nType==kTypeShareX)
		{
			((CShareXPlotImplI*)m_pPara->pPlot)->SetMinorGridLineStyle(nStyle);
		}
		else
			SetMinorGridLineStyle(nStyle, 0);
	}

	void		CChart::SetMinorGridLineStyle(int nStyle, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))
			return;

		if(IsSingleLayer(m_pPara->nType))
		{
			SuffixT_S(->SetMinorGridLineStyle(nStyle));
		}
		else if(IsMultiLayer(m_pPara->nType))
		{
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetMinorGridLineStyle(nStyle));
		}
	}

	COLORREF	CChart::GetBkgndColor(int nPlotIndex)
	{
		if(!m_pPara)return RGB(0, 0, 0);
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return RGB(0, 0, 0);
		if(!CheckSubPlotIndex(nPlotIndex))
			return RGB(0, 0, 0);

		if(IsSingleLayer(m_pPara->nType))return SuffixT_S(->GetBkgndColor());
		else if(IsMultiLayer(m_pPara->nType))return SuffixT_M(->GetSubPlot(nPlotIndex)->GetBkgndColor());
		else return RGB(0,0,0);
	}

	COLORREF	CChart::GetBkgndColor()
	{
		if(!m_pPara)return RGB(0, 0, 0);
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return RGB(0, 0, 0);
		
		return SuffixT_A_NR3D(->GetBkgndColor());
	}

	void	CChart::SetBkgndColor(COLORREF color, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))
			return;

		if(IsSingleLayer(m_pPara->nType))SuffixT_S(->SetBkgndColor(color));
		else if(IsMultiLayer(m_pPara->nType))SuffixT_M(->GetSubPlot(nPlotIndex)->SetBkgndColor(color));
		else return;
	}

	void	CChart::SetBkgndColor(COLORREF color)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		 SuffixT_A_NR3D(->SetBkgndColor(color));
	}

	bool	CChart::IsGradientBkgnd()
	{
		if(!m_pPara)return false;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return false;
		
		return SuffixT_A_NR3D(->IsGradientBkgnd());
	}

	void	CChart::SetGradientBkgnd(bool bGrad)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;

		SuffixT_A_NR3D(->SetGradientBkgnd(bGrad));
	}

	void	CChart::SetGradientBkgndType(int nType)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		SuffixT_A_NR3D(->SetGradientType(nType));
	}

	void	CChart::SetGradientBkgndColor1(COLORREF cr)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		SuffixT_A_NR3D(->SetGradientColor1(cr));
	}
	void	CChart::SetGradientBkgndColor2(COLORREF cr)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		SuffixT_A_NR3D(->SetGradientColor2(cr));
	}

	void	CChart::SetDataAreaPaint(bool bDA)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		SuffixT_A_NR3D(->SetUseDataRegionBrush(bDA));
	}

	void	CChart::SetDataAreaColor(COLORREF cr)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		SuffixT_A_NR3D(->SetDataRegionColor(cr));
	}

	void	CChart::SetDataAreaGradient(bool bGrad)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		SuffixT_A_NR3D(->SetGradientDataRegion(bGrad));
	}

	void	CChart::SetDataAreaGradientType(int nType)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		SuffixT_A_NR3D(->SetDataRegionGradientType(nType));
	}

	void	CChart::SetDataAreaGradientColor1(COLORREF cr)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		SuffixT_A_NR3D(->SetDataRegionGradientColor1(cr));
	}

	void	CChart::SetDataAreaGradientColor2(COLORREF cr)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		SuffixT_A_NR3D(->SetDataRegionGradientColor2(cr));
	}

	void	CChart::SetDataAreaButtonView(bool button)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		SuffixT_A_NR3D(->SetDataRegionButton(button));
	}

	void	CChart::SetBkgndImage(TCHAR *strImgName)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;

		if(_tcslen(strImgName)<=0)return;

		HBITMAP hBm = HBitmapFromFile(strImgName);
		if(!hBm)return;

		SuffixT_A_NR3D(->SetBkgndImage(true));
		SuffixT_A_NR3D(->SetBkgndImage(hBm));
		DeleteObject(hBm);
	}

	void	CChart::SetBkgndImage(HBITMAP hBitmap)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;

		if(!hBitmap)return;

		SuffixT_A_NR3D(->SetBkgndImage(true));
		SuffixT_A_NR3D(->SetBkgndImage(hBitmap));
	}

	bool	CChart::IsEdgeShow()
	{
		if(!m_pPara)return false;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return false;
		return SuffixT_A_NR3D(->IsEdgeShow());
	}

	void	CChart::SetEdgeShow(bool bShow)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		SuffixT_A_NR3D(->SetEdgeShow(bShow));
	}

	void	CChart::SetEdgeShow(bool bShow, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType != kTypeSplit || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))
			return;
		((CSplitPlotImplI<CXYPlotImplI> *)(m_pPara->pPlot))->GetSubPlot(nPlotIndex)->SetEdgeShow(bShow);
	}

	void	CChart::SetEdgeRoundConor(bool bRound)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;

		SuffixT_A_NR3D(->SetRoundEdgeConor(bRound));
	}

	void	CChart::SetEdgeColor(COLORREF color)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;

		SuffixT_A_NR3D(->SetEdgeColor(color));
	}

	void	CChart::SetEdgeWidth(int width)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(width<=0)return;

		SuffixT_A_NR3D(->SetEdgeSize(width));
	}

	void	CChart::SetMarginLeft(int margin)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		SuffixT_A_NR3D(->SetMarginLeft(margin));
	}

	void	CChart::SetMarginLeft(int margin, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType!=kTypeSplit || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))
			return;

		((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->SetMarginLeft(margin);
	}

	void	CChart::SetMarginRight(int margin)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		SuffixT_A_NR3D(->SetMarginRight(margin));
	}

	void	CChart::SetMarginRight(int margin, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType!=kTypeSplit || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))
			return;
		
		((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->SetMarginRight(margin);
	}

	void	CChart::SetMarginTop(int margin)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		SuffixT_A_NR3D(->SetMarginTop(margin));
	}

	void	CChart::SetMarginTop(int margin, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType!=kTypeSplit || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))
			return;
		
		((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->SetMarginTop(margin);
	}

	void	CChart::SetMarginBottom(int margin)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		SuffixT_A_NR3D(->SetMarginBottom(margin));
	}

	void	CChart::SetMarginBottom(int margin, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType!=kTypeSplit || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))
			return;
		
		((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->SetMarginBottom(margin);
	}

	void	CChart::SetReservedMarginLeft(int margin)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		SuffixT_A_NR3D(->SetReservedMarginLeft(margin));
	}

	void	CChart::SetReservedMarginLeft(int margin, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType!=kTypeSplit || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))
			return;
		
		((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->SetReservedMarginLeft(margin);
	}

	void	CChart::SetReservedMarginRight(int margin)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		SuffixT_A_NR3D(->SetReservedMarginRight(margin));
	}

	void	CChart::SetReservedMarginRight(int margin, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType!=kTypeSplit || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))
			return;
		
		((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->SetReservedMarginRight(margin);
	}

	void	CChart::SetReservedMarginTop(int margin)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		SuffixT_A_NR3D(->SetReservedMarginTop(margin));
	}

	void	CChart::SetReservedMarginTop(int margin, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType!=kTypeSplit || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))
			return;
		
		((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->SetReservedMarginTop(margin);
	}

	void	CChart::SetReservedMarginBottom(int margin)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		SuffixT_A_NR3D(->SetReservedMarginBottom(margin));
	}

	void	CChart::SetReservedMarginBottom(int margin, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType!=kTypeSplit || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))
			return;
		
		((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->SetReservedMarginBottom(margin);
	}

	void	CChart::SetBorderShow(bool bShow)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		SuffixT_A_NR3D(->SetBorderShow(bShow));
	}

	void	CChart::SetBorderColor(COLORREF color)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		SuffixT_A_NR3D(->SetBorderColor(color));
	}

	void	CChart::SetBorderWidth(int width)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(width<=0)return;
		SuffixT_A_NR3D(->SetBorderSize(width));
	}

	bool	CChart::IsLegendShow(int nPlotIndex/* =0 */)
	{
		if(!m_pPara)return false;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return false;
		if(!CheckSubPlotIndex(nPlotIndex))
			return false;

		if(m_pPara->nType==kTypeSplit)
			return ((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->IsLegendShow();
		else if(m_pPara->nType==kTypeContourMap || m_pPara->nType==kTypeContour)
			return SuffixT_S_FNL(->IsLegendShow());
		else if(m_pPara->nType==kTypeHeatMap)
			return SuffixT_S_H(->IsLegendShow());
		else
			return SuffixT_A_NS_NF_NR3D(->IsLegendShow());
	}

	void	CChart::SetLegendShow(bool bUse, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))
			return;

		if(m_pPara->nType==kTypeSplit)
			((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->SetLegendShow(bUse);
		else if(m_pPara->nType==kTypeContourMap || m_pPara->nType==kTypeContour)
			SuffixT_S_FNL(->SetLegendShow(bUse));
		else if(m_pPara->nType==kTypeHeatMap)
			SuffixT_S_H(->SetLegendShow(bUse));
		else
			SuffixT_A_NS_NF_NR3D(->SetLegendShow(bUse));
	}

	void		CChart::SetLegendMaxRows(int nCols, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))
			return;

		if(m_pPara->nType==kTypeSplit)
			((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->SetMaxVerticalNumOfLegend(nCols);
		else if(m_pPara->nType==kTypeContourMap || m_pPara->nType==kTypeContour)
			SuffixT_S_FNL(->SetMaxVerticalNumOfLegend(nCols));
		else if(m_pPara->nType==kTypeHeatMap)
			SuffixT_S_H(->SetMaxVerticalNumOfLegend(nCols));
		else
			SuffixT_A_NS_NF_NR3D(->SetMaxVerticalNumOfLegend(nCols));
	}

	void		CChart::SetLegendMaxCols(int nRows, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))
			return;

		if(m_pPara->nType==kTypeSplit)
			((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->SetHorizontalNumOfLegend(nRows);
		else if(m_pPara->nType==kTypeContourMap || m_pPara->nType==kTypeContour)
			SuffixT_S_FNL(->SetHorizontalNumOfLegend(nRows));
		else if(m_pPara->nType==kTypeHeatMap)
			SuffixT_S_H(->SetHorizontalNumOfLegend(nRows));
		else
			SuffixT_A_NS_NF_NR3D(->SetHorizontalNumOfLegend(nRows));
	}

	void	CChart::SetLegendPosition(int nPos, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))
			return;

		if(m_pPara->nType==kTypeSplit)
			((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->SetLegendPosition(nPos);
		else if(m_pPara->nType==kTypeContourMap || m_pPara->nType==kTypeContour)
			SuffixT_S_FNL(->SetLegendPosition(nPos));
		else if(m_pPara->nType==kTypeHeatMap)
			SuffixT_S_H(->SetLegendPosition(nPos));
		else
			SuffixT_A_NS_NF_NR3D(->SetLegendPosition(nPos));
	}

	void		CChart::SetLegendFont(LOGFONT logFont, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))
			return;

		if(m_pPara->nType==kTypeSplit)
			((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->SetLegendFont(logFont);
		else if(m_pPara->nType==kTypeContourMap || m_pPara->nType==kTypeContour)
			SuffixT_S_FNL(->SetLegendFont(logFont));
		else if(m_pPara->nType==kTypeHeatMap)
			SuffixT_S_H(->SetLegendFont(logFont));
		else
			SuffixT_A_NS_NF_NR3D(->SetLegendFont(logFont));
	}

	void		CChart::SetLegendFontHeight(int nHeight, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))
			return;
		
		if(m_pPara->nType==kTypeSplit)
			((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->SetLegendFontHeight(nHeight);
		else if(m_pPara->nType==kTypeContourMap || m_pPara->nType==kTypeContour)
			SuffixT_S_FNL(->SetLegendFontHeight(nHeight));
		else if(m_pPara->nType==kTypeHeatMap)
			SuffixT_S_H(->SetLegendFontHeight(nHeight));
		else
			SuffixT_A_NS_NF_NR3D(->SetLegendFontHeight(nHeight));
	}

	void	CChart::SetLegendLevel(int nLevel, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))
			return;
		
		if(m_pPara->nType==kTypeSplit)
			((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->SetLegendLevel(nLevel);
		else if(m_pPara->nType==kTypeContourMap || m_pPara->nType==kTypeContour)
			SuffixT_S_FNL(->SetLegendLevel(nLevel));
		else if(m_pPara->nType==kTypeHeatMap)
			SuffixT_S_H(->SetLegendLevel(nLevel));
		else
			SuffixT_A_NS_NF_NR3D(->SetLegendLevel(nLevel));
	}

	void	CChart::SetLegendCheckBox(bool bShow, int nPlotIndex/* =0 */)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))
			return;
		
		if(m_pPara->nType==kTypeSplit)
			((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->SetLegendCheckBox(bShow);
		else if(m_pPara->nType==kTypeContourMap || m_pPara->nType==kTypeContour)
			SuffixT_S_FNL(->SetLegendCheckBox(bShow));
		else if(m_pPara->nType==kTypeHeatMap)
			SuffixT_S_H(->SetLegendCheckBox(bShow));
		else
			SuffixT_A_NS_NF_NR3D(->SetLegendCheckBox(bShow));
	}

	void	CChart::SetLegendMarkerShow(bool bShow, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))
			return;
		
		if(m_pPara->nType==kTypeSplit)
			((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->SetLegendMarkerShow(bShow);
		else if(m_pPara->nType==kTypeContourMap || m_pPara->nType==kTypeContour)
			SuffixT_S_FNL(->SetLegendMarkerShow(bShow));
		else if(m_pPara->nType==kTypeHeatMap)
			SuffixT_S_H(->SetLegendMarkerShow(bShow));
		else
			SuffixT_A_NS_NF_NR3D(->SetLegendMarkerShow(bShow));
	}

	void	CChart::SetLegendTransparent(bool transparent, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))
			return;

		if(m_pPara->nType==kTypeSplit)
			((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->SetLegendTransparent(transparent);
		else if(m_pPara->nType==kTypeContourMap || m_pPara->nType==kTypeContour)
			SuffixT_S_FNL(->SetLegendTransparent(transparent));
		else if(m_pPara->nType==kTypeHeatMap)
			SuffixT_S_H(->SetLegendTransparent(transparent));
		else
			SuffixT_A_NS_NF_NR3D(->SetLegendTransparent(transparent));
	}

	void	CChart::SetMetaGraphShow(bool bShow, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))
			return;

		if(IsSingleLayer(m_pPara->nType) && !IsFieldChart(m_pPara->nType))
			SuffixT_S_L(->SetMetaGraphShow(bShow));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetMetaGraphShow(bShow));
		else
			return; 
	}

	int		CChart::GetMetaGraphCount(int nPlotIndex)
	{
		if(!m_pPara)return 0;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return 0;
		if(!CheckSubPlotIndex(nPlotIndex))
			return 0;

		int count;
		if(IsSingleLayer(m_pPara->nType) && !IsFieldChart(m_pPara->nType))
			count = SuffixT_S_L(->GetGraphCount());
		else if(IsMultiLayer(m_pPara->nType))
			count = SuffixT_M(->GetSubPlot(nPlotIndex)->GetGraphCount());
		else
			count = 0;
		return count;
	}

	void	CChart::ClearMetaGraphs(int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))
			return;

		if(IsSingleLayer(m_pPara->nType) && !IsFieldChart(m_pPara->nType))
			SuffixT_S_L(->ClearGraphs());
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->ClearGraphs());
	}

	void	CChart::ClearMetaGraph(int nIndex, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))
			return;

		if(IsSingleLayer(m_pPara->nType) && !IsFieldChart(m_pPara->nType))
			SuffixT_S_L(->ClearGraph(nIndex));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->ClearGraph(nIndex));
	}

	bool	CChart::AddMetaLine(double x1, double y1, double x2, double y2, bool bInf, int endAxis, int nLineStyle, int nLineWidth, COLORREF crLineColor, int nPlotIndex)
	{
		if(!m_pPara)return false;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return false;
		if(!CheckSubPlotIndex(nPlotIndex))
			return false;

		if(IsSingleLayer(m_pPara->nType) && !IsFieldChart(m_pPara->nType))
			return SuffixT_S_L(->AddMetaLine(x1, y1, x2, y2, bInf, endAxis, nLineStyle, nLineWidth, crLineColor));
		else if(IsMultiLayer(m_pPara->nType))
			return SuffixT_M(->GetSubPlot(nPlotIndex)->AddMetaLine(x1, y1, x2, y2, bInf, endAxis, nLineStyle, nLineWidth, crLineColor));
		else
			return false;
	}

	bool	CChart::AddMetaRect(double left, double top, double right, double bottom, int nLineStyle, int nLineWidth, COLORREF crLineColor, bool bFill, COLORREF crFillColor, int nFillAlpha, int nPlotIndex )
	{
		if(!m_pPara)return false;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return false;
		if(!CheckSubPlotIndex(nPlotIndex))
			return false;

		if(IsSingleLayer(m_pPara->nType) && !IsFieldChart(m_pPara->nType))
			return SuffixT_S_L(->AddMetaRect(left, top, right, bottom, nLineStyle, nLineWidth, crLineColor, bFill, crFillColor, nFillAlpha));
		else if(IsMultiLayer(m_pPara->nType))
			return SuffixT_M(->GetSubPlot(nPlotIndex)->AddMetaRect(left, top, right, bottom, nLineStyle, nLineWidth, crLineColor, bFill, crFillColor, nFillAlpha));
		else
			return false;
	}

	bool	CChart::AddMetaEllipse(double ctx, double cty, double a, double b, int nLineStyle, int nLineWidth, COLORREF crLineColor, bool bFill, COLORREF crFillColor, int nFillAlpha, int nPlotIndex )
	{
		if(!m_pPara)return false;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return false;
		if(!CheckSubPlotIndex(nPlotIndex))
			return false;

		if(IsSingleLayer(m_pPara->nType) && !IsFieldChart(m_pPara->nType))
			return SuffixT_S_L(->AddMetaEllipse(ctx, cty, a, b, nLineStyle, nLineWidth, crLineColor, bFill, crFillColor, nFillAlpha));
		else if(IsMultiLayer(m_pPara->nType))
			return SuffixT_M(->GetSubPlot(nPlotIndex)->AddMetaRect(ctx, cty, a, b, nLineStyle, nLineWidth, crLineColor, bFill, crFillColor, nFillAlpha));
		else
			return false;
	}

	bool	CChart::AddMetaCircle(double ctx, double cty, double radius, bool xdir, int nLineStyle, int nLineWidth, COLORREF crLineColor, bool bFill, COLORREF crFillColor, int nFillAlpha, int nPlotIndex )
	{
		if(!m_pPara)return false;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return false;
		if(!CheckSubPlotIndex(nPlotIndex))
			return false;

		if(IsSingleLayer(m_pPara->nType) && !IsFieldChart(m_pPara->nType))
			return SuffixT_S_L(->AddMetaCircle(ctx, cty, radius, xdir, nLineStyle, nLineWidth, crLineColor, bFill, crFillColor, nFillAlpha));
		else if(IsMultiLayer(m_pPara->nType))
			return SuffixT_M(->GetSubPlot(nPlotIndex)->AddMetaCircle(ctx, cty, radius, xdir, nLineStyle, nLineWidth, crLineColor, bFill, crFillColor, nFillAlpha));
		else
			return false;
	}

	void	CChart::SetLRAxis()
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;

		SuffixT_A_NS_NF_NR3D(->SetLRAxis());
	}

	void	CChart::SetTBAxis()
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		SuffixT_A_NS_NF_NR3D(->SetTBAxis());
	}

	void	CChart::SetCommentsDraw(bool bDraw, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))
			return;

		if(m_pPara->nType==kTypeSplit)
			((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->SetCommentsDraw(bDraw);
		else
			SuffixT_A_NS_NF_NR3D(->SetCommentsDraw(bDraw));
	}

	int		CChart::GetCommentsCount(int nPlotIndex)
	{
		if(!m_pPara)return -1;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return -1;
		if(!CheckSubPlotIndex(nPlotIndex))
			return -1;

		if(m_pPara->nType==kTypeSplit)
			return ((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->GetCommentsCount();
		else
			return SuffixT_A_NS_NF_NR3D(->GetCommentsCount());
	}

	int		CChart::AddComment(TCHAR *comment, double x, double y, int nPlotIndex)
	{
		if(!m_pPara)return -1;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return -1;
		if(!CheckSubPlotIndex(nPlotIndex))
			return -1;
		
		if(m_pPara->nType==kTypeSplit)
			return ((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->AddComment(comment, x, y);
		else
			return SuffixT_A_NS_NF_NR3D(->AddComment(comment, x, y));
	}

	void	CChart::SetCommentPosRelative(bool relative, int nCommentIndex, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))
			return;
		
		if(m_pPara->nType==kTypeSplit)
			((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->GetAbsComment(nCommentIndex)->SetPosRelative(relative);
		else
			SuffixT_A_NS_NF_NR3D(->GetAbsComment(nCommentIndex)->SetPosRelative(relative));
	}

	void	CChart::SetCommentPos(int nCommentIndex, double x, double y, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))
			return;
		
		if(m_pPara->nType==kTypeSplit)
		{
			if(nCommentIndex<0 || nCommentIndex>=((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->GetCommentsCount())return;
			((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->GetAbsComment(nCommentIndex)->SetDataXY(x, y);
		}
		else
		{
			if(nCommentIndex<0 || nCommentIndex>=SuffixT_A_NS_NF_NR3D(->GetCommentsCount()))return;
			SuffixT_A_NS_NF_NR3D(->GetAbsComment(nCommentIndex)->SetDataXY(x, y));
		}
	}

	void		CChart::SetCommentCornerEdgePos(int nCommentIndex, double x, double y, int nWhere, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))
			return;

		if(m_pPara->nType==kTypeSplit)
		{
			if(nCommentIndex<0 || nCommentIndex>=((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->GetCommentsCount())return;
			((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->GetAbsComment(nCommentIndex)->SetCommentCornerEdgePos(x, y, nWhere);
		}
		else
		{
			if(nCommentIndex<0 || nCommentIndex>=SuffixT_A_NS_NF_NR3D(->GetCommentsCount()))return;
			SuffixT_A_NS_NF_NR3D(->GetAbsComment(nCommentIndex)->SetCommentCornerEdgePos(x, y, nWhere));
		}
	}

	void	CChart::ClearComments(int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))
			return;

		if(m_pPara->nType==kTypeSplit)
		{
			((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->DeleteComments();
		}
		else
		{
			SuffixT_A_NS_NF_NR3D(->DeleteComments());
		}
	}

	void	CChart::SetHeadernoteShow(bool bShow, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))
			return;
		
		if(m_pPara->nType==kTypeSplit)
		{
			((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->SetHeadernoteShow(bShow);
		}
		else
		{
			SuffixT_A_NS_NF_NR3D(->SetHeadernoteShow(bShow));
		}
	}

	void	CChart::SetHeadernoteString(TCHAR *note, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))
			return;
		
		if(m_pPara->nType==kTypeSplit)
		{
			((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->SetHeadernote(note);
		}
		else
		{
			SuffixT_A_NS_NF_NR3D(->SetHeadernote(note));
		}
	}

	void	CChart::SetHeadernoteFont(LOGFONT &font, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))
			return;
		
		if(m_pPara->nType==kTypeSplit)
		{
			((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->SetHeadernoteFont(font);
		}
		else
		{
			SuffixT_A_NS_NF_NR3D(->SetHeadernoteFont(font));
		}
	}

	void	CChart::SetHeadernoteColor(COLORREF color, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))
			return;
		
		if(m_pPara->nType==kTypeSplit)
		{
			((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->SetHeadernoteColor(color);
		}
		else
		{
			SuffixT_A_NS_NF_NR3D(->SetHeadernoteColor(color));
		}
	}

	void	CChart::SetHeadernoteAlign(int align, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))
			return;
		
		if(m_pPara->nType==kTypeSplit)
		{
			((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->SetHeadernoteFormat(align);
		}
		else
		{
			SuffixT_A_NS_NF_NR3D(->SetHeadernoteFormat(align));
		}
	}
	
	void	CChart::SetFootnoteShow(bool bShow, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))
			return;
		
		if(m_pPara->nType==kTypeSplit)
		{
			((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->SetFootnoteShow(bShow);
		}
		else
		{
			SuffixT_A_NS_NF_NR3D(->SetFootnoteShow(bShow));
		}
	}

	void	CChart::SetFootnoteString(TCHAR *note, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))
			return;
		
		if(m_pPara->nType==kTypeSplit)
		{
			((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->SetFootnote(note);
		}
		else
		{
			SuffixT_A_NS_NF_NR3D(->SetFootnote(note));
		}
	}

	void	CChart::SetFootnoteFont(LOGFONT &font, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))
			return;
		
		if(m_pPara->nType==kTypeSplit)
		{
			((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->SetFootnoteFont(font);
		}
		else
		{
			SuffixT_A_NS_NF_NR3D(->SetFootnoteFont(font));
		}
	}

	void	CChart::SetFootnoteColor(COLORREF color, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))
			return;
		
		if(m_pPara->nType==kTypeSplit)
		{
			((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->SetFootnoteColor(color);
		}
		else
		{
			SuffixT_A_NS_NF_NR3D(->SetFootnoteColor(color));
		}
	}

	void	CChart::SetFootnoteAlign(int align, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))
			return;
		
		if(m_pPara->nType==kTypeSplit)
		{
			((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->SetFootnoteFormat(align);
		}
		else
		{
			SuffixT_A_NS_NF_NR3D(->SetFootnoteFormat(align));
		}
	}

	void	CChart::ClearComment(int nCommentIndex, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))
			return;

		if(m_pPara->nType==kTypeSplit)
		{
			if(nCommentIndex<0 || nCommentIndex>=((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->GetCommentsCount())return;
			((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->DeleteComment(nCommentIndex);
		}
		else
		{
			if(nCommentIndex<0 || nCommentIndex>=SuffixT_A_NS_NF_NR3D(->GetCommentsCount()))return;
			SuffixT_A_NS_NF_NR3D(->DeleteComment(nCommentIndex));
		}
	}

	void		CChart::ClearAllAuxiliaries(int nPlotIndex)
	{
		ClearMetaGraphs(nPlotIndex);
		ClearComments(nPlotIndex);
	}

	void		CChart::ClearAllExceptAxes(int nPlotIndex)
	{
		ClearPlotData(nPlotIndex);
		ClearAllAuxiliaries(nPlotIndex);
	}

	void		CChart::ClearAll(int nPlotIndex)
	{
		ClearAllExceptAxes(nPlotIndex);
		DeleteAxes(nPlotIndex);
	}

	void	CChart::SetDuiRepair(bool bRepair)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kType2DCount || !m_pPara->pPlot)
			return;

		SuffixT_A_NR3D(->SetDuiRepair(bRepair));
	}

	void	CChart::SetAdditionalCanvasOffset(long dx, long dy, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		if(!CheckSubPlotIndex(nPlotIndex))
			return;
		
		if(m_pPara->nType==kTypeSplit)
			((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->SetAdditionalCanvasOffset(dx, dy);
		else if(m_pPara->nType==kTypeContourMap || m_pPara->nType==kTypeContour)
			SuffixT_S_FNL(->SetAdditionalCanvasOffset(dx, dy));
		else if(m_pPara->nType==kTypeHeatMap)
			SuffixT_S_H(->SetAdditionalCanvasOffset(dx, dy));
		else
			SuffixT_A_NS_NF_NR3D(->SetAdditionalCanvasOffset(dx, dy));
	}

	RECT	CChart::GetLastClientRect(int nPlotIndex)
	{
		RECT clientRect = {0, 0, 0, 0};
		if(!m_pPara)return clientRect;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return clientRect;
		
		if(!CheckSubPlotIndex(nPlotIndex))return clientRect;
		
		if(m_pPara->nType==kTypeSplit)
		{
			return ((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->GetLastClientRect();
		}
		else
		{
			return SuffixT_A_Def(->GetLastPlotRect(), clientRect);
		}
	}

	RECT	CChart::GetLastClientRect()
	{
		RECT clientRect = {0, 0, 0, 0};
		if(!m_pPara)return clientRect;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return clientRect;
		
		return SuffixT_A_Def(->GetLastClientRect(), clientRect);
	}

	RECT	CChart::GetLastPlotRect(int nPlotIndex)
	{
		RECT plotRect = {0, 0, 0, 0};
		if(!m_pPara)return plotRect;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return plotRect;

		if(!CheckSubPlotIndex(nPlotIndex))return plotRect;

		if(m_pPara->nType==kTypeSplit)
		{
			return ((CSplitPlotImplI<CXYPlotImplI>*)m_pPara->pPlot)->GetSubPlot(nPlotIndex)->GetLastPlotRect();
		}
		else
		{
			return GetLastPlotRect();
		}
	}

	RECT	CChart::GetLastPlotRect()
	{
		RECT plotRect = {0, 0, 0, 0};
		if(!m_pPara)return plotRect;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return plotRect;

		return SuffixT_A_Def(->GetLastPlotRect(), plotRect);
	}

	void	CChart::GetLastPlotRange(double xRange[2], double yRange[2], int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;

		if(!CheckSubPlotIndex(nPlotIndex))return;
		if(IsSingleLayer(m_pPara->nType))
			SuffixT_S(->GetLastPlotRange(xRange, yRange));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetLastPlotRange(xRange, yRange));
	}

	void	CChart::GetLastDataRange(double xRange[2], double yRange[2], int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;

		if(!CheckSubPlotIndex(nPlotIndex))return;
		if(IsSingleLayer(m_pPara->nType))
			SuffixT_S(->GetDataRanges(xRange, yRange));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->GetDataRanges(xRange, yRange));
	}

	void		CChart::ClientToData(POINT *point, double *data, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		if(!CheckSubPlotIndex(nPlotIndex))return;
		if(IsSingleLayer(m_pPara->nType))
			SuffixT_S(->LPToData(point, data));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->LPToData(point, data));
	}

	void		CChart::DataToClient(double *data, POINT *point, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		if(!CheckSubPlotIndex(nPlotIndex))return;
		if(IsSingleLayer(m_pPara->nType))
			SuffixT_S(->DataToLP(data, point));
		else if(IsMultiLayer(m_pPara->nType))
			SuffixT_M(->GetSubPlot(nPlotIndex)->DataToLP(data, point));
	}

	void		CChart::SetPlotRectFixed(bool bFixLeft, bool bFixRight, bool bFixBottom, bool bFixTop, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		if(!CheckSubPlotIndex(nPlotIndex))return;
		if(IsSingleLayer(m_pPara->nType))
		{
			SuffixT_S(->SetLeftFixed(bFixLeft));
			SuffixT_S(->SetRightFixed(bFixRight));
			SuffixT_S(->SetBottomFixed(bFixBottom));
			SuffixT_S(->SetTopFixed(bFixTop));
		}
		else if(IsMultiLayer(m_pPara->nType))
		{
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetLeftFixed(bFixLeft));
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetRightFixed(bFixRight));
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetBottomFixed(bFixBottom));
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetTopFixed(bFixTop));
		}
	}
	void		CChart::SetFixedPlotRect(long nFixLeft, long nFixRight, long nFixBottom, long nFixTop, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return;
		
		if(!CheckSubPlotIndex(nPlotIndex))return;
		if(IsSingleLayer(m_pPara->nType))
		{
			SuffixT_S(->SetFixLeft(nFixLeft));
			SuffixT_S(->SetFixRight(nFixRight));
			SuffixT_S(->SetFixBottom(nFixBottom));
			SuffixT_S(->SetFixTop(nFixTop));
		}
		else if(IsMultiLayer(m_pPara->nType))
		{
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetFixLeft(nFixLeft));
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetFixRight(nFixRight));
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetFixBottom(nFixBottom));
			SuffixT_M(->GetSubPlot(nPlotIndex)->SetFixTop(nFixTop));
		}
	}

	SIZE		CChart::GetAxisSize(int location, int nPlotIndex)
	{
		SIZE retSize = {0, 0};
		if(!m_pPara)return retSize;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return retSize;
		
		if(!CheckSubPlotIndex(nPlotIndex))return retSize;

		if(IsSingleLayer(m_pPara->nType))
		{
			if( !SuffixT_S(->GetAxisByLocation(location)) )return retSize;
			else
			{
				HDC hDC = ::GetDC(NULL);
				retSize = SuffixT_S_Def(->GetAxisByLocation(location)->GetSize(hDC), retSize);
				::ReleaseDC(NULL, hDC);
				return retSize;
			}
		}
		else if(IsMultiLayer(m_pPara->nType))
		{
			if( !SuffixT_M(->GetSubPlot(nPlotIndex)->GetAxisByLocation(location)) )return retSize;
			else
			{
				HDC hDC = ::GetDC(NULL);
				retSize = SuffixT_M_Def(->GetSubPlot(nPlotIndex)->GetAxisByLocation(location)->GetSize(hDC), retSize);
				::ReleaseDC(NULL, hDC);
				return retSize;
			}
		}
		return retSize;
	}

	void		CChart::SetRowRatio(double ratio, int nSplitIndex, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType!=kTypeSplit || !m_pPara->pPlot)return;
		if(!CheckSubPlotIndex(nPlotIndex))return;

		((CSplitPlotImplI<CXYPlotImplI> *)(m_pPara->pPlot))->SetRowRatio(ratio, nSplitIndex);
	}

	void		CChart::SetColRatio(double ratio, int nSplitIndex, int nPlotIndex)
	{
		if(!m_pPara)return;
		if(m_pPara->nType!=kTypeSplit || !m_pPara->pPlot)return;
		if(!CheckSubPlotIndex(nPlotIndex))return;
		
		((CSplitPlotImplI<CXYPlotImplI> *)(m_pPara->pPlot))->SetColRatio(ratio, nSplitIndex);
	}

	void		CChart::SetShowXYMajorGrid( bool show )
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount)
			return ;

		if(!m_pPara->pPlot)return;

		switch(m_pPara->nType)
		{
		case kType3DLine:
		case kType3DSurface:
			((CTDPlotImpl *)m_pPara->pPlot)->SetShowXYMajorGrid(show);
			break;
		case kTypeXY3D:
			((CXY3DPlotImplI *)m_pPara->pPlot)->SetShowXYMajorGrid(show);
			break;
		}
	}

	void		CChart::SetShowYZMajorGrid( bool show )
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount)
			return ;
		
		switch(m_pPara->nType)
		{
		case kType3DLine:
		case kType3DSurface:
			((CTDPlotImpl *)m_pPara->pPlot)->SetShowYZMajorGrid(show);
			break;
		case kTypeXY3D:
			((CXY3DPlotImplI *)m_pPara->pPlot)->SetShowYZMajorGrid(show);
			break;
		}
	}

	void		CChart::SetShowZXMajorGrid( bool show )
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount)
			return ;
		
		if(!m_pPara->pPlot)return;

		switch(m_pPara->nType)
		{
		case kType3DLine:
		case kType3DSurface:
			((CTDPlotImpl *)m_pPara->pPlot)->SetShowZXMajorGrid(show);
			break;
		case kTypeXY3D:
			((CXY3DPlotImplI *)m_pPara->pPlot)->SetShowZXMajorGrid(show);
			break;
		}
	}

	void		CChart::SetShowXYMinorGrid( bool show )
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount)
			return ;
		
		if(!m_pPara->pPlot)return;
		
		switch(m_pPara->nType)
		{
		case kType3DLine:
		case kType3DSurface:
			((CTDPlotImpl *)m_pPara->pPlot)->SetShowXYMinorGrid(show);
			break;
		case kTypeXY3D:
			((CXY3DPlotImplI *)m_pPara->pPlot)->SetShowXYMinorGrid(show);
			break;
		}
	}

	void		CChart::SetShowYZMinorGrid( bool show )
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount)
			return ;
		
		if(!m_pPara->pPlot)return;
		
		switch(m_pPara->nType)
		{
		case kType3DLine:
		case kType3DSurface:
			((CTDPlotImpl *)m_pPara->pPlot)->SetShowYZMinorGrid(show);
			break;
		case kTypeXY3D:
			((CXY3DPlotImplI *)m_pPara->pPlot)->SetShowYZMinorGrid(show);
			break;
		}
	}

	void		CChart::SetShowZXMinorGrid( bool show )
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount)
			return ;
		
		if(!m_pPara->pPlot)return;
		
		switch(m_pPara->nType)
		{
		case kType3DLine:
		case kType3DSurface:
			((CTDPlotImpl *)m_pPara->pPlot)->SetShowZXMinorGrid(show);
			break;
		case kTypeXY3D:
			((CXY3DPlotImplI *)m_pPara->pPlot)->SetShowZXMinorGrid(show);
			break;
		}
	}

	void		CChart::SetStretch( bool stretch)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount)
			return ;
		SuffixT_R3D(->SetStretch(stretch));
	}
	void		CChart::SetPerspective(bool perspect)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount)
			return ;
		SuffixT_R3D(->SetPerspective(perspect));
	}
	void		CChart::SetFovy(double fovy)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount)
			return ;
		SuffixT_R3D(->SetFovy(fovy));
	}

	void		CChart::SetZCompressFactor(double factor)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount)
			return ;
		SuffixT_R3D(->SetZCompressFactor(factor));
	}

	void		CChart::SetXMeshPoints(int nSteps)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount)
			return ;
		SuffixT_R3D_F(->SetXSteps(nSteps));
	}
	void		CChart::SetYMeshPoints(int nSteps)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount)
			return ;
		SuffixT_R3D_F(->SetYSteps(nSteps));
	}
	void		CChart::SetSurfaceShow(bool show)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount)
			return ;
		SuffixT_R3D_F(->SetSurfaceShow(show));
	}
	void		CChart::SetSurfaceFill(bool fill)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount)
			return ;
		SuffixT_R3D_F(->SetFill(fill));
	}
	void		CChart::SetCtrlPointsShow(bool show)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount)
			return ;
		SuffixT_R3D_F(->SetCtrlPointsShow(show));
	}
	void		CChart::SetCtrlPointsSize(GLfloat fSize)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount)
			return ;
		SuffixT_R3D_F(->SetCtrlPointsSize(fSize));
	}
	void		CChart::SetSurfaceGridsShow(bool show)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount)
			return ;
		SuffixT_R3D_F(->SetSurfaceGridsShow(show));
	}
	void		CChart::SetSurfaceGridsUShow(bool show)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount)
			return ;
		SuffixT_R3D_F(->SetSurfaceGridsUShow(show));
	}
	void		CChart::SetSurfaceGridsVShow(bool show)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount)
			return ;
		SuffixT_R3D_F(->SetSurfaceGridsVShow(show));
	}
	void		CChart::SetSurfaceGridsMapped(bool mapped)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount)
			return ;
		SuffixT_R3D_F(->SetSurfaceGridsMapped(mapped));
	}
	void		CChart::SetSurfaceGridsLineWidth(GLfloat fSize)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount)
			return ;
		SuffixT_R3D_F(->SetSurfaceGridsLineWidth(fSize));
	}

	void		CChart::SetGridLine(bool MajorXY, bool MinorXY, bool MajorYZ, bool MinorYZ, bool MajorZX, bool MinorZX)
	{
		if(!m_pPara)return;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount)
			return ;
		
		switch(m_pPara->nType)
		{
		case kType3DLine:
		case kType3DSurface:
			((CTDPlotImpl *)m_pPara->pPlot)->SetShowXYMajorGrid(MajorXY);
			((CTDPlotImpl *)m_pPara->pPlot)->SetShowXYMinorGrid(MinorXY);
			((CTDPlotImpl *)m_pPara->pPlot)->SetShowYZMajorGrid(MajorYZ);
			((CTDPlotImpl *)m_pPara->pPlot)->SetShowYZMinorGrid(MinorYZ);
			((CTDPlotImpl *)m_pPara->pPlot)->SetShowZXMajorGrid(MajorZX);
			((CTDPlotImpl *)m_pPara->pPlot)->SetShowZXMinorGrid(MinorZX);
			break;
		case kTypeXY3D:
			((CXY3DPlotImplI *)m_pPara->pPlot)->SetShowXYMajorGrid(MajorXY);
			((CXY3DPlotImplI *)m_pPara->pPlot)->SetShowXYMinorGrid(MinorXY);
			((CXY3DPlotImplI *)m_pPara->pPlot)->SetShowYZMajorGrid(MajorYZ);
			((CXY3DPlotImplI *)m_pPara->pPlot)->SetShowYZMinorGrid(MinorYZ);
			((CXY3DPlotImplI *)m_pPara->pPlot)->SetShowZXMajorGrid(MajorZX);
			((CXY3DPlotImplI *)m_pPara->pPlot)->SetShowZXMinorGrid(MinorZX);
			break;
		}
	}

	bool		CChart::WriteToFile(TCHAR *pathName, int nPlotIndex)
	{
		if(!m_pPara)return false;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return false;
		if(!CheckSubPlotIndex(nPlotIndex))
			return false;

		if(IsSingleLayer(m_pPara->nType) && !IsFieldChart(m_pPara->nType))
			return SuffixT_S_NF(->WriteToFile(pathName));
		else if(IsMultiLayer(m_pPara->nType))
			return SuffixT_M(->GetSubPlot(nPlotIndex)->WriteToFile(pathName));
		else
			return false;
	}

	bool		CChart::WriteOneToFile(TCHAR *pathName, int nDataIndex, int nPlotIndex)
	{
		if(!m_pPara)return false;
		if(m_pPara->nType<0 || m_pPara->nType>=kTypeCount || !m_pPara->pPlot)
			return false;
		if(!CheckSubPlotIndex(nPlotIndex))
			return false;
		int dataID = GetDataID(nDataIndex);
		if(dataID<0)return false;

		if(IsSingleLayer(m_pPara->nType) && !IsFieldChart(m_pPara->nType))
			return SuffixT_S_NF(->WriteToFile(nDataIndex, pathName));
		else if(IsMultiLayer(m_pPara->nType))
			return SuffixT_M(->GetSubPlot(nPlotIndex)->WriteToFile(nDataIndex, pathName));
		else
			return false;
	}

	bool		CChart::GetUserFlag()
	{
		return SuffixT_A_NR3D(->IsUserFlag());
	}
	void		CChart::SetUserFlag(bool bFlag)
	{
		SuffixT_A_NR3D(->SetUserFlag(bFlag));
	}
	void		*CChart::GetUserPointer()
	{
		return SuffixT_A_NR3D(->GetUserPointer());
	}
	void		CChart::SetUserPointer(void *ptr)
	{
		SuffixT_A_NR3D(->SetUserPointer(ptr));
	}

	///////////////////////////////////////////////////////////////////////////////////////
	///////////////////////////////////////////////////////////////////////////////////////
	///////////////////////////////////////////////////////////////////////////////////////

	///////////////////////////////////////////////////////////////////////////////////////
	// Class CChartWnd

	struct	CChartWnd::stChartWndPara
	{
		CPlotWnd<CChart>*	pPlotWnd;
	};

	CChartWnd::CChartWnd()
	{
		CGlobal::MyLock();
		m_pPara = new stChartWndPara;
		m_pPara->pPlotWnd = new CPlotWnd<CChart>;
		CGlobal::MyUnlock();
	}
	
	CChartWnd::~CChartWnd()
	{
		CGlobal::MyLock();
		Release();
		delete m_pPara;
		m_pPara = 0;
		CGlobal::MyUnlock();
	}

	CChartWnd::stChartWndPara	*CChartWnd::GetPara()
	{
		return m_pPara;
	}

	int		CChartWnd::GetParaSize()
	{
		return sizeof(stChartWndPara);
	}

	void	CChartWnd::Release()
	{
		CGlobal::MyLock();
		if(!m_pPara)
		{
			CGlobal::MyUnlock();
			return;
		}
		if(m_pPara->pPlotWnd)
		{
			delete m_pPara->pPlotWnd;
			m_pPara->pPlotWnd = 0;
		}
		CGlobal::MyUnlock();
	}

	int		CChartWnd::GetChartIndex(int nChartID)
	{
		return m_pPara->pPlotWnd->GetPlotIndex(nChartID);
	}

	int		CChartWnd::GetChartIndex(HWND hWnd)
	{
		return m_pPara->pPlotWnd->GetPlotIndex(hWnd);
	}

	int		CChartWnd::GetChartIndex(CChart *pChart)
	{
		return m_pPara->pPlotWnd->GetPlotIndex(pChart);
	}

	int		CChartWnd::GetChartID(int nChartIndex)
	{
		if(!m_pPara)return -1;
		return m_pPara->pPlotWnd->GetPlotID(nChartIndex);
	}

	CChart	*CChartWnd::GetChart(int nChartIndex)
	{
		if(!m_pPara)return NULL;
		return m_pPara->pPlotWnd->GetPlot(nChartIndex);
	}

	CChart	*CChartWnd::SetChart(CChart *pChart, int nChartIndex)
	{
		if(!pChart)return NULL;
		CGlobal::MyLock();	/* [FIX W40] env save/restore shares this lock */
		g_cChartEnv.SaveChartEnv(GetChart(nChartIndex));
		CChart *OldChart = m_pPara->pPlotWnd->SetPlot(pChart, nChartIndex);
		g_cChartEnv.RestoreChartEnv(GetChart(nChartIndex));	/* [FIX W40] */
		CGlobal::MyUnlock();
		return OldChart;
	}

	int		CChartWnd::GetChartCount()
	{
		if(!m_pPara)return 0;	/* [FIX W41] */
		return m_pPara->pPlotWnd->GetPlotCount();
	}

	int		CChartWnd::Attach(HWND hWnd)
	{
		return m_pPara->pPlotWnd->Attach(hWnd);
	}

	int		CChartWnd::Attach(HWND hWnd, RECT rtClient)
	{
		return m_pPara->pPlotWnd->Attach(hWnd, rtClient);
	}

	int		CChartWnd::AttachDlg(HWND hDlg, HWND hCtrl)
	{
		return m_pPara->pPlotWnd->AttachDlg(hDlg, hCtrl);
	}

	int		CChartWnd::AttachDlg(HWND hDlg, UINT nCtrlID)
	{
		return m_pPara->pPlotWnd->AttachDlg(hDlg, nCtrlID);
	}

	#define AttachAction\
	if(ret>=0)\
	{\
		CChart *pChart = GetChart(GetChartCount()-1);\
		if(!pChart)return -1;\
		pChart->CreateChart(nType);\
	}

	int		CChartWnd::Attach(HWND hWnd, int nType)
	{
		int ret = Attach(hWnd); 
		AttachAction;
		return ret;
	}

	int		CChartWnd::Attach(HWND hWnd, RECT rtClient, int nType)
	{
		int ret = Attach(hWnd, rtClient); 
		AttachAction;
		return ret;
	}

	int		CChartWnd::AttachDlg(HWND hDlg, HWND hCtrl, int nType)
	{
		int ret = AttachDlg(hDlg, hCtrl); 
		AttachAction;
		return ret;
	}

	int		CChartWnd::AttachDlg(HWND hDlg, UINT nCtrlID, int nType)
	{
		int ret = AttachDlg(hDlg, nCtrlID); 
		AttachAction;
		return ret;
	}
	

	bool	CChartWnd::Detach()
	{
		return m_pPara->pPlotWnd->Detach();
	}

	bool	CChartWnd::Detach(HWND hWnd)
	{
		return m_pPara->pPlotWnd->Detach(hWnd);
	}

	bool	CChartWnd::DetachAll()
	{
		bool bRet = true;
		while(GetChartCount()>0)
		{
			if(!Detach())bRet = false;
		}
		return bRet;
	}

	void	CChartWnd::ReDraw()
	{
		m_pPara->pPlotWnd->ReDraw();
	}

	void	CChartWnd::ReDraw(HWND hWnd)
	{
		m_pPara->pPlotWnd->ReDraw(hWnd);
	}

	void	CChartWnd::ReDraw(int nChartIndex)
	{
		m_pPara->pPlotWnd->ReDraw(nChartIndex);
	}

	void	CChartWnd::ReDraw(CChart *chart)
	{
		m_pPara->pPlotWnd->ReDraw(chart);
	}

	///////////////////////////////////////////////////////////////////////////////////////
	///////////////////////////////////////////////////////////////////////////////////////
	///////////////////////////////////////////////////////////////////////////////////////
	
	///////////////////////////////////////////////////////////////////////////////////////
	// Class MyMemDC
	struct	MyMemDC::stMyMemDCPara
	{
		CMyMemDC*	pMemDC;
	};
	
	MyMemDC::MyMemDC(HDC hDC, HBITMAP hBitmap, const RECT *lpRect)
	{
		CGlobal::MyLock();
		m_pPara = new stMyMemDCPara;
		m_pPara->pMemDC = new CMyMemDC(hDC, hBitmap, lpRect);
		CGlobal::MyUnlock();
	}
	
	MyMemDC::~MyMemDC()
	{
		CGlobal::MyLock();
		Release();
		delete m_pPara;
		m_pPara = 0;
		CGlobal::MyUnlock();
	}
	
	MyMemDC::stMyMemDCPara	*MyMemDC::GetPara()
	{
		return m_pPara;
	}
	
	int		MyMemDC::GetParaSize()
	{
		return sizeof(stMyMemDCPara);
	}
	
	void	MyMemDC::Release()
	{
		if(!m_pPara)return;
		if(m_pPara->pMemDC)
		{
			delete m_pPara->pMemDC;
			m_pPara->pMemDC = 0;
		}
	}

	MyMemDC::operator HDC()
	{
		return m_pPara->pMemDC->m_hDC;
	}
	
	MyMemDC* MyMemDC::operator->()
	{
		return this;
	}
	
	MyMemDC::operator MyMemDC*()
	{
		return this;
	}

	void	MyMemDC::Update()
	{
		m_pPara->pMemDC->Update();
	}

	void	MyMemDC::SetAutoUpdate(bool bAuto)
	{
		m_pPara->pMemDC->m_bAutoUpdate = bAuto;
	}

	///////////////////////////////////////////////////////////////////////////////////////
	///////////////////////////////////////////////////////////////////////////////////////
	///////////////////////////////////////////////////////////////////////////////////////

	///////////////////////////////////////////////////////////////////////////////////////
	// Implementation of ChartCtrl

	static	vector<CChart *> vChart4Ctrl;
	WNDPROC fcnOldWndProc4ChartCtrl;

	static LRESULT CALLBACK ChartControlProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
	{
		int i;
		
		PAINTSTRUCT ps;
		HDC hDC;
		
		switch (message) 
		{
		case WM_CREATE:
			CChart *chart;
			chart = new CChart;
			chart->CreateChart(kTypeXY);
			chart->SetBkgndColor(GetSysColor(COLOR_3DFACE));
			chart->SetEdgeShow(true);
			vChart4Ctrl.push_back(chart);
			chart->SetWnd( hWnd );
			break;
		case WM_DESTROY:
			for(i=0; i<(int)vChart4Ctrl.size(); ++i)
			{
				if(vChart4Ctrl[i]->GetWnd() == hWnd)
				{
					delete vChart4Ctrl[i];
					vChart4Ctrl.erase(vChart4Ctrl.begin()+i);
					break;
				}
			}
			break;
		case WM_PAINT:
			hDC = BeginPaint(hWnd, &ps);
			for(i=0; i<(int)vChart4Ctrl.size(); ++i)
			{
				if(vChart4Ctrl[i]->GetWnd() == hWnd)
				{
					vChart4Ctrl[i]->OnDraw(hWnd);
					break;
				}
			}
			EndPaint(hWnd, &ps);
			break;
		case WM_LBUTTONDOWN:
			::SetFocus(hWnd);
		case WM_LBUTTONUP:
		case WM_LBUTTONDBLCLK:
		case WM_MOUSEMOVE:
		case WM_MOUSELEAVE:
		case 0x020A://WM_MOUSEWHEEL:
		case WM_CONTEXTMENU:
		case WM_KEYDOWN:
		/* [FIX HD9] WM_SIZE stays unrouted: all three dispatch tables
		   now decline it, so no phantom redraw is triggered. */
		//case WM_SIZE:
			for(i=0; i<(int)vChart4Ctrl.size(); ++i)
			{
				if(vChart4Ctrl[i]->GetWnd() == hWnd)
				{
					vChart4Ctrl[i]->Interactive(hWnd, message, wParam, lParam);
					break;
				}
			}
			break;
		case WM_ERASEBKGND:
			return 1;	/* [FIX W31] background self-drawn: report erased to avoid flicker */
		default:
			//return DefWindowProc(hWnd, message, wParam, lParam);
			return CallWindowProc(fcnOldWndProc4ChartCtrl, hWnd, message, wParam, lParam);
		}
		return 0;
	}

	CChart	*GetChart(HWND hWnd)
	{
		CChart *chart=0;
		for(int i=0; i<(int)vChart4Ctrl.size(); ++i)
		{
			if(vChart4Ctrl[i]->GetWnd() == hWnd)
			{
				chart = vChart4Ctrl[i];
				break;
			}
		}
		return chart;
	}

	// Attention to GetModuleHandle compares to MyGetModuleHandle,
	// when in dll, MyGetModuleHandle returns the dll module,
	// but GetModuleHandle(NULL) returns the caller module,
	// so we cannot use MyGetModuleHandle, 
	// otherwise the window class is invalid in the caller module

	ATOM RegisterChartControl()
	{
		return RegisterChartControl(_TEXT("ChartCtrl"));
	/*	WNDCLASS wcls;
		static const TCHAR szClass[] = _TEXT("ChartCtrl");
		if (GetClassInfo(GetModuleHandle(NULL), szClass, &wcls))
		{
			return 1;
		}
		GetClassInfo(NULL, _TEXT("button"), &wcls);
		fcnOldWndProc4ChartCtrl = wcls.lpfnWndProc;
		wcls.style |=  CS_DBLCLKS; // Make it to receive double clicks
		wcls.lpfnWndProc = (WNDPROC)ChartControlProc;
		wcls.hInstance = GetModuleHandle(NULL);
		wcls.lpszClassName = szClass;
		
		return RegisterClass(&wcls);*/
	}

	ATOM RegisterChartControl(TCHAR *strClsssName)
	{	
		WNDCLASS wcls;
	//	static const TCHAR szClass[] = _TEXT("ChartCtrl");
		if (GetClassInfo(GetModuleHandle(NULL), strClsssName, &wcls))
		{
			return 1;
		}
		GetClassInfo(NULL, _TEXT("button"), &wcls);
		fcnOldWndProc4ChartCtrl = wcls.lpfnWndProc;
		wcls.style |=  CS_DBLCLKS; // Make it to receive double clicks
		wcls.lpfnWndProc = (WNDPROC)ChartControlProc;
		wcls.hInstance = GetModuleHandle(NULL);
		wcls.lpszClassName = strClsssName;
		
		return RegisterClass(&wcls);
	}

	HWND	CreatePopupChartWnd(HWND hWndParent, int nChartType, TCHAR *wndTitle/*=_TEXT("")*/, int x/* =0 */, int y/* =0 */, int cx/* =CW_USEDEFAULT */, int cy/* =CW_USEDEFAULT */)
	{
		RegisterChartControl();

		if(hWndParent)
		{
			POINT point;
			point.x = x;
			point.y = y;
			ClientToScreen(hWndParent, &point);
			x = point.x;
			y = point.y;
		}
		
		HWND hWnd = CreateWindow(_TEXT("ChartCtrl"), wndTitle, WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN | WS_CLIPSIBLINGS | WS_TABSTOP,
			x, y, cx, cy, hWndParent, NULL, GetModuleHandle(NULL), NULL);
		if(hWnd)
		{
			CChart *pNewChart = GetChart(hWnd);	/* [FIX W12] */
			if(pNewChart)pNewChart->CreateChart(nChartType);
			ShowWindow(hWnd, SW_SHOW);
			UpdateWindow(hWnd);
		}
		return hWnd;
	}

	int		SimpleMsgLoop()
	{
		BOOL gret;
		MSG msg;
		while(gret = GetMessage(&msg, NULL, 0, 0))
		{		
			if(gret == -1)return -1;
			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}
		return 0;
	}

	typedef struct stCreateWndParam
	{
		HWND hWndParent;
		int nChartType;
		TCHAR *wndTitle;
		int x, y, cx, cy;

		HWND hWndCreated;
	}CreateWndParam, *pCreateWndParam;

	HANDLE hEvent4CreateWnd = 0;

	DWORD WINAPI MyCreateWndThread(LPVOID pArg)
	{
		if(!pArg)return -1;

		CreateWndParam *pCwp = (CreateWndParam *)pArg;
		HWND hWnd = CreatePopupChartWnd(pCwp->hWndParent, pCwp->nChartType, pCwp->wndTitle, pCwp->x, pCwp->y, pCwp->cx, pCwp->cy);
		pCwp->hWndCreated = hWnd;

		SetEvent(hEvent4CreateWnd);
		
		//The message loop
		BOOL gret;
		MSG msg;
		while(gret = GetMessage(&msg,NULL,0,0))
		{
			if(gret == -1)return -1;
			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}
		
		return 0;
	}

	HWND	CreatePopupChartWndWithMsgLoop(HWND hWndParent, int nChartType, TCHAR *wndTitle/*=_TEXT("")*/, int x/* =0 */, int y/* =0 */, int cx/* =CW_USEDEFAULT */, int cy/* =CW_USEDEFAULT */)
	{
		CreateWndParam *pCwp = new CreateWndParam;
		pCwp->hWndParent = hWndParent;
		pCwp->nChartType = nChartType;
		pCwp->wndTitle = wndTitle;
		pCwp->x = x;
		pCwp->y = y;
		pCwp->cx = cx;
		pCwp->cy = cy;

		hEvent4CreateWnd = CreateEvent(NULL, TRUE, FALSE, NULL);
		
		HANDLE hThread = CreateThread(NULL, 0, MyCreateWndThread, pCwp, 0, NULL);
		WaitForSingleObject(hEvent4CreateWnd, INFINITE);
		CloseHandle(hThread);
		CloseHandle(hEvent4CreateWnd);

		return pCwp->hWndCreated;
	}

	HWND	CreateSubChartWnd(HWND hWndParent, int nChartType, TCHAR *wndTitle/*=_TEXT("")*/, int x/* =0 */, int y/* =0 */, int cx/* =CW_USEDEFAULT */, int cy/* =CW_USEDEFAULT */)
	{
		RegisterChartControl();
		
		HWND hWnd = CreateWindow(_TEXT("ChartCtrl"), wndTitle, WS_CHILD | WS_VISIBLE,
			x, y, cx, cy, hWndParent, NULL, GetModuleHandle(NULL), NULL);
		if(hWnd)
		{
			CChart *pNewChart = GetChart(hWnd);	/* [FIX W12] */
			if(pNewChart)pNewChart->CreateChart(nChartType);
			ShowWindow(hWnd, SW_SHOW);
			UpdateWindow(hWnd);
		}
		return hWnd;
	}

	///////////////////////////////////////////////////////////////////////////////////////
	///////////////////////////////////////////////////////////////////////////////////////
	///////////////////////////////////////////////////////////////////////////////////////
	
	///////////////////////////////////////////////////////////////////////////////////////
	// ChartCtrl Initer
	class CChartCtrlIniter
	{
	public:
		CChartCtrlIniter()
		{
			RegisterChartControl();
		}
		virtual ~CChartCtrlIniter()
		{
			UnregisterClass(_TEXT("ChartCtrl"), GetModuleHandle(NULL));
		}
	};
	
	static CChartCtrlIniter gChartCtrlIniter;

	///////////////////////////////////////////////////////////////////////////////////////
	///////////////////////////////////////////////////////////////////////////////////////
	///////////////////////////////////////////////////////////////////////////////////////

	///////////////////////////////////////////////////////////////////////////////////////
	//

	int		GetTypeCodeFromAbbr(const TCHAR *szTypeAbbr)
	{
		for(int i=0; i<sizeof(ChartTypes)/sizeof(stChartType); ++i)
		{
			if(_tcscmp(szTypeAbbr, ChartTypes[i].szTypeAbbr)==0)return ChartTypes[i].nChartType;
		}
		return -1;
	}

	///////////////////////////////////////////////////////////////////////////////////////
	///////////////////////////////////////////////////////////////////////////////////////
	///////////////////////////////////////////////////////////////////////////////////////

	///////////////////////////////////////////////////////////////////////////////////////
	//

	double StringToTime(TCHAR *str, TCHAR *fmt)
	{
		time_t ttime;
		bool bSuc = MyStr2Time(str, fmt, ttime);
		return bSuc?(double)ttime:0.0;
	}

	HBITMAP	GetHBitmap(TCHAR *fileName)
	{
		return HBitmapFromFile(fileName);
	}

	///////////////////////////////////////////////////////////////////////////////////////
	///////////////////////////////////////////////////////////////////////////////////////
	///////////////////////////////////////////////////////////////////////////////////////

	///////////////////////////////////////////////////////////////////////////////////////
	//

	static CMmTimer g_mmTimer;

	bool StartTimer(UINT nPeriod, UINT nRes, DWORD dwUser,  BOOL (*pfnCallback)(DWORD))
	{
		return g_mmTimer.StartTimer(nPeriod, nRes, dwUser, pfnCallback);
	}

	void StopTimer()
	{
		g_mmTimer.StopTimer();
	}

	bool IsTimerRunning()
	{
		return g_mmTimer.IsRunning();
	}

	///////////////////////////////////////////////////////////////////////////////////////
	///////////////////////////////////////////////////////////////////////////////////////
	///////////////////////////////////////////////////////////////////////////////////////

	///////////////////////////////////////////////////////////////////////////////////////
	//

	void	MyLockCode()
	{
		CGlobal::MyLock();
	}

	void	MyUnlockCode()
	{
		CGlobal::MyUnlock();
	}

	void	SetBlock(bool block)
	{
		CGlobal::SetBlock(block);
	}

	///////////////////////////////////////////////////////////////////////////////////////
	///////////////////////////////////////////////////////////////////////////////////////
	///////////////////////////////////////////////////////////////////////////////////////

	///////////////////////////////////////////////////////////////////////////////////////
	//

	bool	IsValid(CChart *pChart)
	{
		if(!__IsValidAddress(pChart, sizeof(CChart)) || !__IsValidAddress(pChart->GetPara(), CChart::GetParaSize()))
		{
	#ifdef _DEBUG
			_TRACE(_T("Checking Pointer validity!\n"));
	#endif
			return false;
		}
		return true;
	}

	bool	IsValid(CChartWnd *pChartWnd)
	{
		if(!__IsValidAddress(pChartWnd, sizeof(CChartWnd)) || !__IsValidAddress(pChartWnd->GetPara(), CChartWnd::GetParaSize()))
		{
	#ifdef _DEBUG
			_TRACE(_T("Checking Pointer validity!\n"));
	#endif
			return false;
		}
		return true;
	}

	///////////////////////////////////////////////////////////////////////////////////////
	///////////////////////////////////////////////////////////////////////////////////////
	///////////////////////////////////////////////////////////////////////////////////////
	
	///////////////////////////////////////////////////////////////////////////////////////
	//
	void	InitGdiPlus()
	{
		CGlobal::InitGdiPlus();
	}

	void	FreeGdiPlus()
	{
		CGlobal::FreeGdiPlus();
	}

	void	SetAutoInitGdiPlus(bool bAuto)
	{
		CGlobal::SetAutoInitGdiPlus(bAuto);
	}

	///////////////////////////////////////////////////////////////////////////////////////
	///////////////////////////////////////////////////////////////////////////////////////
	///////////////////////////////////////////////////////////////////////////////////////

	///////////////////////////////////////////////////////////////////////////////////////
	//
	void		ResetLastErrString()
	{
		CGlobal::SetLastError(_T(""));
	}
	void	SetLastErrString(TCHAR *err)
	{
		CGlobal::SetLastError(err);
	}

	TCHAR*	GetLastErrString()
	{
		return (TCHAR *)CGlobal::GetLastError().c_str();
	}

	///////////////////////////////////////////////////////////////////////////////////////
	///////////////////////////////////////////////////////////////////////////////////////
	///////////////////////////////////////////////////////////////////////////////////////
	// NameSpace ending
}