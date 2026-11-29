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
#include "CChartNameSpace.h"
#include "MyString.h"
#include <windows.h>

#include <emmintrin.h>

Declare_Namespace_CChart

#define ALIGNED_OBJ_NEW \
	void* operator new (size_t count)\
	{\
		void* original = ::operator new(count + 32);\
		void* aligned = reinterpret_cast<void*>((reinterpret_cast<size_t>(original) & ~size_t(32 - 1)) + 32);\
		*(reinterpret_cast<void**>(aligned) - 1) = original;\
		return aligned;\
	}\
	void* operator new (size_t count, void *ptr)\
	{\
		return ptr;\
	}\
	void operator delete (void* ptr)\
	{\
		::operator delete(*(reinterpret_cast<void**>(ptr) - 1));\
	}\

typedef struct stAxesStatus
{
	bool bXFloat;
	double fxLow, fxHigh;
	int nXTicks, nXMinorTicks;
	double fXTickMin, fXTickMax;
	bool bxAutoR;
	bool bxSet;

	bool bYFloat;
	double fyLow, fyHigh;
	int nYTicks, nYMinorTicks;
	double fYTickMin, fYTickMax;
	bool byAutoR;
	bool bySet;
}AxisStatus, *pAxisStatus;

typedef struct stPagePara
{
	unsigned int ID;
	DLGPROC DlgProc;
	tstring title;
}PagePara;
typedef vector<PagePara> vPagePara;

// For the langurage
enum
{
	kLangEnglish,
	kLangChinese,
	kLangCount
};


// From plot.h

enum
{
	kPopupError = -1,
	kPopupNoAction = -2,
	kPopupUpdate = -3
};

enum
{
	kBrushNull = 0,
	kBrushSolid,
	kBrushHatch,
	kBrushPattern,
	
	kBrushTypeCount
};

enum
{
	kPositionL,
	kPositionB,
	kPositionR,
	kPositionT,
	kPositionI,
	kPositionCount
};

enum
{
	kOrientationLR,
	kOrientationRL,
	kOrientationBT,
	kOrientationTB,
	kOrientationCount
};

enum
{
	kXYRegionLeft = 0,
	kXYRegionBottom = 1,
	kXYRegionRight = 2,
	kXYRegionTop = 3,
	kXYRegionTitle = 4,
	kXYRegionData = 5,
	kXYRegionOut = 6,
	kRegionCount
};

enum
{
	kSLShowEdge,
	kSLShowText,
	kSLShowCount
};

// Appearance mode
enum
{
	kExtraSmall,
	kSmall,
	kNormal,
	kLarge,
	kExtraLarge,
	
	kApperanceModeCount
};

// how to show the mouse tool tip
enum
{
	kDesCoords,
	kDesXY,
	kDesElements,
	kDesXAndYAll,
	kDesXYNearest,
	kDesCustom,
	
	kDesCount
};

typedef void	(FcnDefScreen)( void *plot, HDC hDC, const RECT &plotRect, void *pPara );
typedef void	(FcnUserDrawing)( void *plot, HDC hDC, const RECT &clientRect, const RECT &plotRect, void *pPara );
typedef void	(FcnUserUpdate)( void *plot, void *pPara );
typedef	TCHAR*	(FcnUserTooltip)( void *plot, const RECT &clientRect, const RECT &plotRect, POINT point, double *data, double *xRange, double *yRange, int nPointIndex, int nDataIndex, void *pPara); 
typedef	void	(FcnUserAction)( void *pPara );

struct stFcnUserUpdate
{
	FcnUserUpdate *fcn;
	void	*pPara;
};


// From Axis.h

// Axis locations
enum
{
	kLocationLeft = 0,
	kLocationBottom,
	kLocationRight,
	kLocationTop,
	kLocationCenterVL,
	kLocationCenterVR,
	kLocationCenterHB,
	kLocationCenterHT,
	kLocationHZero,
	kLocationVZero,
	
	kLocation2DCount,
	
	kLocationTDX = kLocation2DCount,
	kLocationTDY,
	kLocationTDZ,
	
	kLocationCount
};

// Tick position
enum
{
	kTickPositionNone = 0,
	kTickPositionInner,
	kTickPositionOuter,
	kTickPositionBoth,
	
	kTickPositionCount
};

// label rotate
enum
{
	kLabelRotateL,
	kLabelRotateR,
	kLabelRotateCount
};

typedef struct stDataRange
{
	double val[2];
}DataRange, *pDataRange;

typedef void	(FcnUserBarDraw)(HDC hDC, const RECT &barRect, bool bX, void *pData);

// from Legend.h

enum
{
	kLegendArbitrary,
		
	kLegendInnerLeft,
	kLegendInnerLeftTop,
	kLegendInnerTopLeft = kLegendInnerLeftTop,
	kLegendInnerLeftBottom,
	kLegendInnerBottomLeft = kLegendInnerLeftBottom,
	kLegendInnerRight,
	kLegendInnerRightTop,
	kLegendInnerTopRight = kLegendInnerRightTop,
	kLegendInnerRightBottom,
	kLegendInnerBottomRight = kLegendInnerRightBottom,
	kLegendInnerTop,
	kLegendInnerBottom,

	kLegendPositionDraggable,
	
	kLegendLeft = kLegendPositionDraggable,
	kLegendLeftTop,
	kLegendLeftBottom,
	kLegendRight,
	kLegendRightTop,
	kLegendRightBottom,
	kLegendTop,
	kLegendTopLeft,
	kLegendTopRight,
	kLegendBottom,
	kLegendBottomLeft,
	kLegendBottomRight,

	kLegendTitleLeft,
	kLegendTitleRight,
	
	kLegendPositionCount
};

// from splitplot.h
// enumutation of split modes
enum
{
	kSplitNot=0,
	kSplitNM=1,
	kSplit3L1R2=2,
	kSplit3L2R1=3,
	kSplit3T1B2=4,
	kSplit3T2B1=5,
	
	kSplitModeCount
};

// from range.h
enum
{
	kRangeZoomCenterL,
	kRangeZoomCenterH,
	kRangeZoomCenterM,
	kRangeZoomCenterCount
};

// from xyplot.h
// Method of set colors
enum
{
	kSetColorFromTable = 0,
	kSetColorFromTwoColor = 1,
	
	kSetColorModeCount
};

// from plotdata.h
enum
{
	kSortXInc,
	kSortXDec,
	kSortYInc,
	kSortYDec,
	kSortZInc,
	kSortZDec,
	
	kSortTypeCount
};

enum
{
	kBarFromBottom,
	kBarFromTop,
	kBarFromLeft,
	kBarFromRight,
	
	kBarModeCount
};


// Select and Light mode
enum
{
	kSLByNearestY,
	kSLByFillArea,
	
	kSLModeCount
};

// from plotdatabar.h
enum
{
	kDataBarBaseBottom,
	kDataBarBaseTop,
	kDataBarBaseLeft,
	kDataBarBaseRight,
	kDataBarBaseHBaseline,
	kDataBarBaseVBaseline,
	
	kDataBarBaseCount
};

// from stem.h

enum
{
	kStemBaseBottom		=	0,
	kStemBaseTop		=	1,
	kStemBaseLeft		=	2,
	kStemBaseRight		=	3,
	
	kStemBaseCount		=	4
};

// from tabbedplot.h
enum
{
	kTabAtTop = 0,
	kTabAtBottom,
	kTabAtLeft,
	kTabAtRight,
	
	kTabPositionCount
};

// from tdplot.h
enum
{
	kTDPlotScatter,
	kTDPlotConnected,
	kTDPlotBezier,
	
	kTDPlotCount
};

// from spline.h
enum
{
	kSplModeParabolic		=0,
	kSplModeCubic,
	kSplModeBezier,
	kSplModeB,
	kSplModeLeastSquare,
	kSplModeCount
};

enum
{
	kSplEdgeModeFree		= 0,
	kSplEdgeModeClose		= 1,
	kSplEdgeModeTangent		= 2,
	kSplEdgeModeClamp		= 3,
	kSplEdgeModeCount
};

// from polarplot.h
enum
{
	kSmithCenterLeft,
	kSmithCenterRight,
	kSmithCenterTop,
	kSmithCenterBottom,
	
	kSmithCenterCount
};

// from planeinterplator.h
enum
{
	kInterpTP,
	kInterpHTP,
	kInterpNNI,
	kInterpIDW,
	kInterpKrig,
	kInterpCount
};

enum
{
	kNniMethodNnpi,
	kNniMethodLpi,
	kNniMethodNnhpi,
	kNniMethodNnai,
	kNniMethodCount
};

// for PlotDataPointComments.h 
typedef struct stPointComment
{
	int nIndex;
	tstring strComment;
}PointComment, *pPointComment;

// for PlotDataComplexColor.h
// mode for input segment color
enum
{
	kInputColorByPointRatio,
		kInputColorByXVal,
		kInputColorByYVal,
		
		kInputColorCount
};

typedef struct stSegmentColor
{
	double val;
	COLORREF color;
}SegmentColor, *pSegmentColor;

// for PlotDataDraw.h
// Plot type
enum
{
	kXYPlotScatter = 0,
	kXYPlotConnect = 1,
	kXYPlotStepHV = 2,
	kXYPlotStepVH = 3,
	kXYPlotStepHVH = 4,
	kXYPlotStepVHV = 5,
	kXYPlotBezier = 6,
	kXYPlotBar = 7,
	
	kPlotTypeCount
};

typedef struct stDataPoint1D_Def
{
	double x;
}DataPoint1D_Def, *pDataPoint1D_Def;
typedef struct stDataPoint1D
{
	union
	{
		DataPoint1D_Def def;
		double val[1];
	};
}DataPoint1D, *pDataPoint1D;

typedef struct stDataPoint2D_Def
{
	double x, y;
}DataPoint2D_Def, *pDataPoint2D_Def;
typedef struct stDataPoint2D
{
	union
	{
		DataPoint2D_Def def;
		double val[2];
	};
}DataPoint2D, *pDataPoint2D;

typedef struct stDataPoint3D_Def
{
	double x, y, z;
}DataPoint3D_Def, *pDataPoint3D_Def;
typedef struct stDataPoint3D
{
	union
	{
		DataPoint3D_Def def;
		double val[3];
	};
}DataPoint3D, *pDataPoint3D;

typedef struct stDataPoint4D_Def
{
	double x, y, z, u;
}DataPoint4D_Def, *pDataPoint4D_Def;
typedef struct stDataPoint4D
{
	union
	{
		DataPoint4D_Def def;
		double val[4];
	};
}DataPoint4D, *pDataPoint4D;

/*
template <typename _Ty>
struct AlignedAllocator : public std::allocator<_Ty>
{
public:
	typedef std::allocator<_Ty> base;

	typedef typename base::size_type size_type;
    typedef typename base::difference_type  difference_type;
    typedef typename base::pointer pointer;
    typedef typename base::const_pointer const_pointer;
    typedef typename base::reference reference;
    typedef typename base::const_reference const_reference;
    typedef typename base::value_type value_type;

	AlignedAllocator() throw(){}
	
	template <typename T2>
	AlignedAllocator(const AlignedAllocator<T2> &a) throw() : base(a){}
	
	~AlignedAllocator() throw(){}
	
	pointer allocate(size_type n, void *)
	{ return (pointer)_mm_malloc(n*sizeof(value_type), 32); }
	
	void deallocate(pointer p, size_type)
	{ _mm_free(p); }
};
*/

template <class T, int N = 32>
class AlignedAllocator
{
public:
	typedef size_t    size_type;
	typedef ptrdiff_t difference_type;
	typedef T*        pointer;
	typedef const T*  const_pointer;
	typedef T&        reference;
	typedef const T&  const_reference;
	typedef T         value_type;
	
	AlignedAllocator() {}
	AlignedAllocator(const AlignedAllocator<T>&) {}
	
	pointer   allocate(size_type n, const void * = 0) {	return (T*) _mm_malloc(n*sizeof(value_type), N); }
	void      deallocate(void* p, size_type){ if(p) _mm_free(p); }
	
	pointer           address(reference x) const { return &x; }
	const_pointer     address(const_reference x) const { return &x; }
	AlignedAllocator<T>&  operator=(const AlignedAllocator&) { return *this; }
	void              construct(pointer p, const T& val) 
	{ new ((T*) p) T(val); }
	void              destroy(pointer p) { p->~T(); }
	
	size_type         max_size() const { return size_t(-1); }
	
	template <class U>
		struct rebind { typedef AlignedAllocator<U> other; };

#if defined(_MSC_VER) && (_MSC_VER>=1400)	
	template <class U>
	 	AlignedAllocator(const AlignedAllocator<U>&) {}

	template <class U>
	 	AlignedAllocator& operator=(const AlignedAllocator<U>&) { return *this; }
#endif
};

template<class _Ty, class _U> inline
bool operator==(const AlignedAllocator<_Ty>&, const AlignedAllocator<_U>&)
{return (true); }
template<class _Ty, class _U> inline
bool operator!=(const AlignedAllocator<_Ty>&, const AlignedAllocator<_U>&)
{return (false); }

typedef vector<DataPoint1D, AlignedAllocator<DataPoint1D> > MyVData1D;
typedef vector<DataPoint2D, AlignedAllocator<DataPoint2D> > MyVData2D;
typedef vector<DataPoint3D, AlignedAllocator<DataPoint3D> > MyVData3D;
typedef vector<DataPoint4D, AlignedAllocator<DataPoint4D> > MyVData4D;

// for MapColor.h

typedef struct stMultiColor
{
	double val;
	COLORREF color;
}MultiColorPoint, *pMultiColorPoint;

// for ContourPoints.h

typedef struct stCtrlPointDef
{
	double x, y, z;
} CtrlPointDef;

typedef struct stCtrlPoint
{
	union
	{
		CtrlPointDef def;
		double c[3];
	};
} CtrlPoint, *pCtrlPoint;

class CContourPoints;

typedef struct stCtrlPointsStruct
{	vector<CtrlPoint> vCtrlPoints;
	CContourPoints *pThis;
	long long nVersion; //[FIX H12] bumped on every in-class mutation of vCtrlPoints; consumers re-sync their interpolaters when it changes
}CtrlPointsStruct, *pCtrlPointsStruct;

// for BendingPlot.h

typedef struct stBendingSect
{
	double z1;//
	double psi1;//normal direction along positive y
	double z2;//
	double psi2;//normal direction along positive y
}BendingSect, *pBendingSect;

typedef vector<BendingSect> vBendingSect;

// for BoxPlot.h

typedef struct stBoxNode
{
	double fPosVal;
	double fShowVal;
	
	double fMid, fQ1, fQ3;
	double fLowerEdge, fUpperEdge;
	vector<double> vVals;
	
	int	nWidth;
	bool bFill;
	COLORREF crFill, crLine, crCtLine;
	int	nLineSize, nCtLineSize;
	bool bEndLine;
}BoxNode, *pBoxNode;

// for ObjectPlot.h

typedef struct stMetaObject
{
	int			nCode;// 1: Line; 2: Rectangle; 3: Ellipse; 4: Circle
	double		fX1;
	double		fY1;
	bool		bData1;
	double		fX2;
	double		fY2;
	bool		bData2;
	
	double		fCtX;
	double		fCtY;
	bool		bDataCT;
	double		fRx;
	bool		bDataX;
	double		fRy;
	bool		bDataY;
	
	double		fRadius;
	bool		bDataR;
	bool		bDataRX;
	
	int			nLineStyle;
	int			nLineWidth;
	COLORREF	crLineColor;
	bool		bFill;
	COLORREF	crFillColor;
	bool		bLighted;
	bool		bSelected;
}MetaObject, *pMetaObject;

typedef struct stMetaLine
{
	double x1, y1;
	double x2, y2;
	bool bInf;//设置后，从第一个点画到坐标轴
	int endAxis;//0123 4 5--左下右上 左到右 上到下
}MetaLine, *pMetaLine;

typedef struct stMetaRect
{
	double left, top;
	double right, bottom;
}MetaRect, *pMetaRect;

typedef struct stMetaEllipse
{
	double ctx, cty;
	double a, b;
}MetaEllipse, *pMetaEllipse;

typedef struct stMetaCircle
{
	double ctx, cty;
	double radius;
	bool xdir;
}MetaCircle, *pMetaCircle;

enum
{
	kMetaLine,							//0
	kMetaRect,							//1
	kMetaEllipse,						//2
	kMetaCircle,						//3
	kMetaGraphCount
};


typedef struct stMetaGraph
{
	int			nCode;// 1: Line; 2: Rectangle; 3: Ellipse; 4: Circle
	union
	{
		MetaLine mtLine;
		MetaRect mtRect;
		MetaEllipse mtEllipse;
		MetaCircle	mtCircle;
	};
	
	int			nLineStyle;
	int			nLineWidth;
	COLORREF	crLineColor;
	bool		bFill;
	COLORREF	crFillColor;
	int			nFillAlpha;
	
	bool		bVisible;
	bool		bLighted;
	bool		bSelected;
}MetaGraph, *pMetaGraph;


// For InstruBase.h
enum
{
	kInstruShapeHorizontal,
	kInstruShapeVertical,
	kInstruShapeCircle,
	kInstruShapeWheel,
	kInstruShapeCount
};

// Axis title position
enum
{
	kInstruPositionWideSmall = 0,
	kInstruPositionWideLarge,
	kInstruPositionNarrowSmall,
	kInstruPositionNarrowLarge,
	
	kInstruPositionCount
};

// Tick position
enum
{
	kInstruPosInner = 0,
	kInstruPosOuter,
	kInstruPosBoth,
	
	kInstruPosCount
};

enum
{
	kShowLabelEdgeStart = 0,
	kShowLabelEdgeEnd,
	kShowLabelEdgeBoth,
	
	kShowLabelEdgeCount
};

enum
{
	kPointerLine,
	kPointerSingleBar,
	kPointerDualBar,
	kPointerSingleSword,
	kPointerDualSword,
	kPointerArrow,
	kPointerReverseArrow,
	kPointerOuterTriangle,
	kPointerFillArc,
	
	kPointerShapeCount
};

typedef struct stAxisSegColors
{
	int nTicks;
	COLORREF color;
}AxisSegColors, *pAxisSegColors;
typedef vector<AxisSegColors> vAxisSegColors;

// for TrendPlot.h
typedef	struct stTrendPoint 
{
	tstring strTime;
	vector<double> vfData;
}TrendPoint, *pTrendPoint;

// for RangeManage.h

// range drag or zoom mode
enum
{
	kRangeManageX,
	kRangeManageY,
	kRangeManageXY,
	
	kRangeManageCount
};

enum
{
	kZoomCenterLow,
	kZoomCenterMiddle,
	kZoomCenterHigh,
	kZoomCenterMouse,
	kZoomCenterData,
	kZoomCenterCount
};

Declare_Namespace_End