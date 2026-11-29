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

#include <windows.h>
#include <tchar.h>
#include <gl/gl.h>

//用于动态链接库的时候，注释掉#else中的第二行
//用于静态库或者源码时，注释掉#else中的第一行
#ifdef CChart_EXPORTS
#	define CChart_API __declspec(dllexport)
#else
//#	define CChart_API __declspec(dllimport)
#	define CChart_API
#endif

namespace NsCChart{		
		
	// CChart包装类支持的绘图类型
	enum
	{
		kTypeXY,							//0 折线图
		kTypePie,							//1 饼图
		kTypeStem,							//2 柱图
		kTypeOscillo,						//3 模拟示波器图
		kTypeContourLine,					//4 等高线图
		kTypeContourMap,					//5 云图
		kTypeContour,						//6 等高线云图
		kTypeHeatMap,						//7 热图
		kTypeXY3D	,						//8 模拟3D视图

		kTypeSingleLayerCount,				// 单层视图数目
		
		kTypeSplit = kTypeSingleLayerCount,	//9 分裂视图
		kTypeShareX,						//10 共享X轴视图
		kTypeLayered,						//11 分层视图
		
		kType2DCount,						// 二维视图数目

		kType3DLine = kType2DCount,			//12 3维折线图
		kType3DSurface,						//13 3维曲面图
		
		kTypeCount			//CChart所支持的视图类型数
	};

	// [PUB-ENUM-LAYOUT] Public render/driver options, consolidated at file head.
	// [DX-DRV-API] DirectX driver choice for SetRenderBackend(nBackend):
	// 1=auto (legacy WARP-first), 2=hardware-only, 3=WARP-only; failure -> GDI.
	// [GPUHW-P8A] 4 = GpuHwAccel presentation backend; failure -> GDI.
	enum CChartDirectXOption
	{
		kCChartRenderGDI        = 0,
		kCChartDXAuto           = 1,
		kCChartDXHardware       = 2,
		kCChartDXWarp           = 3,
		kCChartRenderGpuHwAccel = 4
	};

	// [GPUHW-P8B] adapter preference for backend 4; machine independent.
	enum CChartGpuHwAdapterPolicy
	{
		kCChartGpuHwAuto           = 0,
		kCChartGpuHwPreferDiscrete = 1,
		kCChartGpuHwPreferIntegrated = 2
	};

	const struct stChartType
	{
		int nChartType;
		TCHAR szChartType[24];
		TCHAR szTypeAbbr[24];
	}ChartTypes[] =
	{
		{kTypeXY			,_T("TypeXY")			,_T("xy")},
		{kTypePie			,_T("TypePie")			,_T("pie")},
		{kTypeStem			,_T("TypeStem")			,_T("stem")},
		{kTypeOscillo		,_T("TypeOscillo")		,_T("oscillo")},
		{kTypeContourLine	,_T("TypeContourLine")	,_T("contourline")},
		{kTypeContourMap	,_T("TypeContourMap")	,_T("contourmap")},
		{kTypeContour		,_T("TypeContour")		,_T("contour")},
		{kTypeHeatMap		,_T("TypeHeatMap")		,_T("heatmap")},
		{kTypeXY3D			,_T("TypeXY3D")			,_T("xy3d")},
		{kTypeSplit			,_T("TypeSplit")		,_T("split")},
		{kTypeShareX		,_T("TypeShareX")		,_T("sharex")},
		{kTypeLayered		,_T("TypeLayered")		,_T("layered")},
		{kType3DLine		,_T("Type3DLine")		,_T("3dline")},
		{kType3DSurface		,_T("Type3DSurface")	,_T("3dsurface")},
	};

	/*

	// 曲线绘制方式
	enum
	{
		kXYPlotScatter = 0,		//0 散点图
		kXYPlotConnect = 1,		//1 连线图
		kXYPlotStepHV = 2,		//2 台阶图先水平再竖直
		kXYPlotStepVH = 3,		//3 台阶图先竖直再水平
		kXYPlotStepHVH = 4,		//4 台阶图水平竖直水平
		kXYPlotStepVHV = 5,		//5 台阶图竖直水平竖直
		kXYPlotBezier = 6,		//6 贝塞尔连线图
		kXYPlotBar = 7,			//7 每个点只绘制从坐标轴开始的数据棒
  
		kPlotTypeCount
	};

	 // 曲线多色模式下颜色节点的输入方式（AddSegColor第一个参数的含义）
	 enum
	 {
		kSegColorPointRatio = 0,	//0 数据点的比例
		kSegColorXVal = 1,			//1 X数值
		kSegColorYVal,				//2 Y数值
  
		kSegColorCount
	};

	// 数据标记的形状
	enum
	{
		kXYMarkerNone = 0,			//0 无标记
		kXYMarkerCircle = 1,		//1 圆圈标记
		kXYMarkerSquareUpright = 2,	//2 正正方形
		kXYMarkerSquareOblique = 3,	//3 斜正方形
		kXYMarkerTriangleLeft = 4,	//4 左向三角形
		kXYMarkerTriangleRight = 5,	//5 右向三角形
		kXYMarkerTriangleUp = 6,	//6 上三角形
		kXYMarkerTriangleDown = 7,	//7 下三角形
		kXYMarkerX = 8,				//8 斜十字
		kXYMarkerCross = 9,			//9 正十字
		kXYMarkerBar = 10,			//10颜色棒
		kXYMarkerDot = 11,			//11点
			
		kMarkerTypeCount
	};

	 // 曲线填充的方式
	enum
	{
		kDataFillClosed = 0,			//0 封闭填充
		kDataFillFromBottomAxis = 1,	//1 底轴填充
		kDataFillFromTopAxis = 2,		//2 顶轴填充
		kDataFillFromLeftAxis = 3,      //3 左轴填充
		kDataFillFromRightAxis = 4,		//4 右轴填充

		kDataFillBellowXBaseline = 5,	//5 小于X基准线
		kDataFillAboveXBaseline = 6,	//6 大于X基准线
		kDataFillBellowYBaseline = 7,	//7 小于Y基准线
		kDataFillAboveYBaseline = 8,	//8 大于Y基准线
  
		kDataFillModeCount
	};
	// 数据棒显示方式
	enum
	{
		kDataBarBaseBottom,		//0 从底部开始
		kDataBarBaseTop,		//1 从顶部开始
		kDataBarBaseLeft,		//2 从左部开始
		kDataBarBaseRight,		//3 从右部开始
			
		kDataBarBaseCount
	};

	// 分裂视图的分裂模式
	// 如果取消注释，可以直接用代号，否则用代码，例如2表示左一右二的三分裂
	enum
	{
		kSplitNot=0,		//0 不分裂
		kSplitNM=1,			//1 行列分割
		kSplit3L1R2=2,		//2 左1右2
		kSplit3L2R1=3,		//3 左2右1
		kSplit3T1B2=4,		//4 上1下2
		kSplit3T2B1=5,		//5 上2下1
			
		kSplitModeCount
	};

	// 坐标轴位置
	// 如果取消注释，可以直接用代号，否则用代码
	enum
	{
		kLocationLeft = 0,	//0 左轴
		kLocationBottom,	//1 下轴
		kLocationRight,		//2 右轴
		kLocationTop,		//3 上轴
		kLocationCenterVL,	//4 中轴竖直偏左
		kLocationCenterVR,	//5 中轴竖直偏右
		kLocationCenterHB,	//6 中轴水平偏下
		kLocationCenterHT,	//7 中轴水平偏上
  
		kLocationTDX,		//8 三维X轴
		kLocationTDY,		//9 三维Y轴
		kLocationTDZ,		//10三维Z轴
		
		kLocationCount
	};

	// 图例位置
	enum
	{
		kLegendArbitrary,									//0 内部任意位置，可拖动
  
		kLegendInnerLeft,									//1 内左
		kLegendInnerLeftTop,								//2 内左上
		kLegendInnerTopLeft = kLegendInnerLeftTop,			//2 内上左
		kLegendInnerLeftBottom,								//3 内左下
		kLegendInnerBottomLeft = kLegendInnerLeftBottom,	//3 内下左
		kLegendInnerRight,									//4 内右
		kLegendInnerRightTop,								//5 内右上
		kLegendInnerTopRight = kLegendInnerRightTop,		//5 内上右
		kLegendInnerRightBottom,							//6 内右下
		kLegendInnerBottomRight = kLegendInnerRightBottom,	//6 内下右
		kLegendInnerTop,									//7 内上
		kLegendInnerBottom,									//8 内下
		
		kLegendLeft,										//9 左
		kLegendLeftTop,										//10左上
		kLegendLeftBottom,									//11左下
		kLegendRight,										//12右
		kLegendRightTop,									//13右上
		kLegendRightBottom,									//14右下
		kLegendTop,											//15上
		kLegendTopLeft,										//16上左
		kLegendTopRight,									//17上右
		kLegendBottom,										//18下
		kLegendBottomLeft,									//19下左
		kLegendBottomRight,									//20下右

		kLegendTitleLeft,									//21标题左
		kLegendTitleRight,									//22标题右
  
		kLegendPostionCount									//共23种选项
	};

	enum
	{
		kCommentSetLeftTop,
		kCommentSetLeftBottom,
		kCommentSetRightTop,
		kCommentSetRightBottom,

		kCommentLeftCenter,
		kCommentBottomCenter,
		kCommentRightCenter,
		kCommentTopCenter,

		kCommentCenterCE,

		kCommentSetCount
	};

	// 柱图起始位置
	enum
	{
		kStemBaseBottom		=	0,		//下
		kStemBaseTop		=	1,		//上
		kStemBaseLeft		=	2,		//左
		kStemBaseRight		=	3,		//右
  
		kStemBaseCount		=	4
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

	// 高度图插值方法
	enum
	{
		kInterpTP,
		kInterpHTP,
		kInterpNNI,
		kInterpIDW,
		kInterpKrig,
		kInterpCount
	};

	// 对话框、右键菜单使用的语言
	enum
	{
		kLangEnglish,		//0 英语
		kLangChinese,		//1 汉语
		kLangCount
	};
	*/

	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	// Declaration of class CChart

	class	CChart_API	CChart
	{
	public:	
		// CChart内部数据结构
		struct stChartPara;
		// 获得stChartPara的大小
		static	int	GetParaSize();
		// 获得内部数据的指针
		stChartPara *GetPara();
	protected:
		// 内部数据
		stChartPara	*m_pPara;
		// lifecycle valid flag: set false in destructor to guard worker-thread calls
		bool		m_bValid;
		// 释放内部资源
		void		Release();	
		
	public:
		CChart();
		CChart(const CChart *chart);
		CChart(const CChart &chart);
		virtual	~CChart();

		// 运算符重载，可以用等号赋值
		void	operator=(const CChart &rhs);
		// 序列化数据，用于二维图像
		void	Serialize(TCHAR *fileName, bool bStore);
		// 序列化数据，用于所有图像。用于二维图像时忽略hWnd
		void	Serialize(TCHAR *fileName, bool bStore, HWND hWnd);

		void	CopyChart(const CChart *chart);
		void	CopyChart(const CChart &chart);

	public:

		// [FIX RB-4] P1 render backend selection (0=GDI, 1=D3D11 stub)
		int		GetRenderBackend() const;
		void		SetRenderBackend(int nBackend);
		// [FIX S2-1] Step2 1:1 D3D11 host window (non-virtual, no layout change)
		bool		AttachD3D11Host(int nWidth, int nHeight);
		void		DetachD3D11Host();
		void SetGpuHwAdapterPolicy(int nPolicy);
		// 设置对话框、右键菜单使用的语言
		static	void	SetLangurage(int nLang);
		// 设置数据处理菜单是否显示
		static	void	SetDataProcessing(bool process);
		
		// 测试是否启用工具提示
		static	bool	IsEnableToolTip();
		// 设置是否启用工具提示
		static	void	SetEnableToolTip(bool enable);
		// 检查视图号是否有效
		static	bool	CheckPlotType(int nType);	
		
		// 设置默认颜色配置表
		static	void	SetColorTable(int nTableIndex);

		// 设置是否显示图像处理的右键菜单
		static	void	SetImagePopupMenu(bool bShow);

	public:
		// 拷贝图像到剪贴板
		void		CopyImageToClipBoard(HWND hWnd);
		// 保存图像到文件
		void		SaveImageToFile(HWND hWnd, TCHAR *strFileName, TCHAR *strFileExt);
		// [FIX VE] dependency-free vector export (SVG / PDF), EMF based
		bool		ExportSVG(TCHAR *strFileName, int nWidth=0, int nHeight=0);
		bool		ExportPDF(TCHAR *strFileName, int nWidth=0, int nHeight=0);
		// 打印图像
		void		PrintImage(HWND hWnd, bool bStretch);
		// 打印图像
		void		PrintImage(HDC hDC, bool bStretch);

	public:
		// 获取内部Plot指针
		void		*GetPlot();
		// 获取图像类型编码
		int			GetType()const;
		// 设置图像类型编码，注意将清空所有数据
		bool		SetType(int nType);
		// 设置图像类型编码，并设置绘图窗口，主要用于三维视图，二维视图将忽略hWnd
		bool		SetType(int nType, HWND hWnd);
		// 设置图像类型编码，注意将清空所有数据
		bool		CreateChart(int nType);
		// 设置图像类型编码，并设置绘图窗口，主要用于三维视图，二维视图将忽略hWnd
		bool		CreateChart(int nType, HWND hWnd);

		// 获得标识符，用于CChartWnd
		int			GetPlotID();
		// 设置标识符，用于CChartWnd
		void		SetPlotID(int nID);
		// 获得预置窗口
		HWND		GetWnd()const;
		// 设置预置窗口
		void		SetWnd(HWND hWnd);
		// 测试是否限制绘图区
		bool		IsRectConfined();
		// 设置是否限制绘图区
		void		SetRectConfined(bool confine);
		// 设置限制区域
		bool		SetConfineRect(RECT ConfineRect);
		// 获取限制区域
		RECT		GetConfineRect(); 

		// 获得实际绘图区域
		RECT		GetRealRect();

		// 测试内部是否无数据
		bool		IsEmpty();
		
		// 重置外观数据
		void		ResetApperance();
		// 获得外观模式序号
		int			GetApperanceMode();
		// 设置外观模式
		void		SetApperanceMode(int mode);

		// 设置绘图完成后，用户代码可以接着绘图
		void		SetContinuePaint(bool ctn);
		// 设置消息处理后，用户代码可以接着处理
		void		SetContinueReact(bool ctn);

		// 测试图像是否双缓冲
		bool		IsDoubleBuffer();
		// 设置图像是否双缓冲
		void		SetDoubleBuffer(bool bDb);
		// 设置是否清图像背景
		void		SetEraseBkgnd(bool bErase);

	public:
		// 测试是否响应鼠标键盘消息
		bool		IsReact();
		// 设置是否响应鼠标键盘消息
		void		SetReact(bool react);
		// 设置是否响应左键单击按下消息
		void		SetReactLButtonDown(bool react);
		// 设置是否响应左键单击抬起消息
		void		SetReactLButtonUp(bool react);
		// 设置是否响应左键双击消息
		void		SetReactLButtonDblClk(bool react);
		// 设置是否响应鼠标移动消息
		void		SetReactMouseMove(bool react);
		// 设置是否响应右键菜单消息
		void		SetReactContextMenu(bool react);
		// 设置是否响应按键消息
		void		SetReactKeyDown(bool react);
		// 设置是否响应标题
		void		SetReactTitle(bool react);
		// 设置是否响应坐标轴
		void		SetReactAxes(bool react);
		// 设置是否响应图例
		void		SetReactLegend(bool react);
		// 设置是否响应数据
		void		SetReactData(bool react);
		// 测试消息响应时是否自动刷新，起作用于末尾带R的几个函数和Interactive
		// 主要用于实时曲线显示,此时设置为false
		bool		IsAutoRedraw();
		// 设置消息响应时是否自动刷新，起作用于末尾带R的几个函数和Interactive
		// 主要用于实时曲线显示,此时设置为false
		void		SetAutoRedraw(bool redraw);
		// 测试消息响应时是否直接重绘，还是通过消息重绘
		bool		IsDirectRedraw();
		// 设置消息响应时直接重绘or通过消息重绘
		void		SetDirectRedraw(bool redraw);

	public:
		// 对预置窗口句柄绘图，预置窗口可以用SetWnd()设置，也可调用其它OnDraw自动设置
		virtual	void		OnDraw();
		// 对窗口句柄绘图
		virtual	void		OnDraw(HWND hWnd);
		// 对设备上下文绘图
		virtual	void		OnDraw(HDC hDC);
		// 在窗口上选择区域绘图
		virtual	void		OnDraw(HWND hWnd, const RECT &destRect);
		// 在设备上下文对应的窗口上，选择区域绘图
		virtual	void		OnDraw(HDC hDC, const RECT &destRect);

		// 对预置窗口发重绘消息，主要用于多线程，以保证线程安全
		virtual	void		Invalidate( BOOL bErase = TRUE );

		// 内部函数
		void				OptionalDraw();

	public:
		
		// 设置简单背景绘制（只用颜色填充）
		void		SetSimpleBkgnd(bool bSimple, int nPlotIndex=0);
		// 设置绘图时强制刷新绘图区
		void		SetForceUpdatePlotRect(bool bUpdate, int nPlotIndex=0);
		// 设置绘图时强制刷新标题区
		void		SetForceUpdateTitle(bool bUpdate, int nPlotIndex=0);
		// 设置绘图时强制刷新坐标轴
		void		SetForceUpdateAxes(bool bUpdate, int nPlotIndex=0);
		// 设置绘图时强制刷新图例
		void		SetForceUpdateLegend(bool bUpdate, int nPlotIndex=0);
		// 设置是否快速创建屏幕数据点
		void		SetOptimalCreateScreenPointsFast(bool bFast, int nPlotIndex=0);
		// 设置是否一般情况下只绘制数据区
		void		SetOptimalUpdateDataRegionOnly(bool bUpdate, int nPlotIndex=0);
		// 设置只绘制数据区的情况下，全部绘制一次
		void		SetForceUpdateAllRegionOnce(bool bOnce, int nPlotIndex=0);
		
		// 上述全部优化一起设置
		void		SetSpeedOptimize(bool bOptimize, int nPlotIndex=0);
		
		// 设置刷新时只绘制部分曲线
		void		SetOptimizeDataDraw(bool bOpt, int nPlotIndex=0);
		// 设置刷新时需绘制曲线标记
		void		SetOptimizeUpdate(int nDataIndex, bool bOpt, int nPlotIndex=0);
		// 对所有曲线设置刷新时需绘制曲线标记
		void		SetOptimizeUpdateAll(bool bOpt, int nPlotIndex=0);
		
		// 设置全部刷新
		void		SetForceUpdateAll(int nPlotIndex=0);

	public:
		// 单个的鼠标键盘消息，但不重绘，由用户根据返回值重绘
		virtual	bool		OnLButtonDown( HWND hWnd, POINT point, UINT ctrlKey );
		virtual	bool		OnLButtonUp( HWND hWnd, POINT point, UINT ctrlKey );
		virtual	bool		OnLButtonDblClk( HWND hWnd, POINT point, UINT ctrlKey );
		virtual	bool		OnMouseMove( HWND hWnd, POINT point, UINT ctrlKey );
		virtual	bool		OnMouseLeave( HWND hWnd, POINT point, UINT ctrlKey );
		virtual	bool		OnMouseWheel( HWND hWnd, POINT point, UINT ctrlKey );
		virtual	bool		OnContextMenu( HMENU hMenu, HWND hWnd, POINT point );
		virtual	bool		OnKeyDown( HWND hWnd, UINT key );

		virtual	bool		OnLButtonDown( HDC hDC, POINT point, UINT ctrlKey );
		virtual	bool		OnLButtonUp( HDC hDC, POINT point, UINT ctrlKey );
		virtual	bool		OnLButtonDblClk( HDC hDC, POINT point, UINT ctrlKey );
		virtual	bool		OnMouseMove( HDC hDC, POINT point, UINT ctrlKey );
		virtual	bool		OnMouseLeave( HDC hDC, POINT point, UINT ctrlKey );
		virtual	bool		OnMouseWheel( HDC hDC, POINT point, UINT ctrlKey );
		virtual	bool		OnContextMenu( HMENU hMenu, HDC hDC, POINT point );
		virtual	bool		OnKeyDown( HDC hDC, UINT key );

		// 单个的鼠标键盘消息，在AutoRedraw为真情况下重绘
		void				OnLButtonDownR( HWND hWnd, POINT point, UINT ctrlKey );
		void				OnLButtonUpR( HWND hWnd, POINT point, UINT ctrlKey );
		void				OnLButtonDblClkR( HWND hWnd, POINT point, UINT ctrlKey );
		void				OnMouseMoveR( HWND hWnd, POINT point, UINT ctrlKey );
		void				OnMouseLeaveR( HWND hWnd, POINT point, UINT ctrlKey );
		void				OnMouseWheelR( HWND hWnd, POINT point, UINT ctrlKey );
		void				OnContextMenuR( HMENU hMenu, HWND hWnd, POINT point );
		void				OnKeyDownR( HWND hWnd, UINT key );

		void				OnLButtonDownR( HDC hDC, POINT point, UINT ctrlKey );
		void				OnLButtonUpR( HDC hDC, POINT point, UINT ctrlKey );
		void				OnLButtonDblClkR( HDC hDC, POINT point, UINT ctrlKey );
		void				OnMouseMoveR( HDC hDC, POINT point, UINT ctrlKey );
		void				OnMouseLeaveR( HDC hDC, POINT point, UINT ctrlKey );
		void				OnMouseWheelR( HDC hDC, POINT point, UINT ctrlKey );
		void				OnContextMenuR( HMENU hMenu, HDC hDC, POINT point );
		void				OnKeyDownR( HDC hDC, UINT key );

		// 响应消息，但不重绘，由用户根据返回值重绘
		virtual	bool		OnEvent(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);
		virtual	bool		OnEvent(HDC hDC, UINT message, WPARAM wParam, LPARAM lParam);
		// 响应消息，在AutoRedraw为真情况下重绘
		void				Interactive(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);
		void				Interactive(HDC hDC, UINT message, WPARAM wParam, LPARAM lParam);

	public:
		// 增加右键菜单项，插件菜单功能
		void		SetPluginMenu(void (*fcnAddPluginMenu)( void *plot, HMENU addMenu, void *pPara ), int (*fcnInterpretPluginMenu)( void *plot, HWND hWnd, int result, void *pPara ), void *pParaAdd, void *pParaInt);
		// 设置只显示插件菜单，默认菜单不显示，实现右键菜单全部自定义
		void		SetPluginMenuOnly(bool bPmOnly);
		// 隐藏或显示缺省右键菜单
		void		SetDefMenus(bool bShow);
		// 用户自定义绘图操作
		void		SetUserDrawingFunc(void	(*fcnUserDrawing)( void *plot, HDC hDC, const RECT &clientRect, const RECT &plotRect, void *pPara ), void *pPara);
		// 用户自定义绘图操作
		void		SetUserDrawingFunc(void	(*fcnUserDrawing)( void *plot, HDC hDC, const RECT &clientRect, const RECT &plotRect, void *pPara ), void *pPara, int nPlotIndex);
		// 用户自定义更新操作
		void		SetUserUpdateFunc(void	(*fcnUserUpdate)( void *plot, void *pPara ), void *pPara);
		// 用户自定义更新操作
		void		SetUserUpdateFunc(void	(*fcnUserUpdate)( void *plot, void *pPara ), void *pPara, int nPlotIndex);
		
		// 用户自定义鼠标移动前操作，bContinue设置为false跳过默认例程
		void		SetPreMouseMoveFunc(bool	(*fcnPreMouseMove)( void *plot, HDC hDC, POINT point, UINT ctrlKey, void *para, bool &bContinue ), void *pPara);
		// 用户自定义鼠标离开前操作，bContinue设置为false跳过默认例程
		void		SetPreMouseLeaveFunc(bool	(*fcnPreMouseLeave)( void *plot, HDC hDC, POINT point, UINT ctrlKey, void *para, bool &bContinue ), void *pPara);
		// 用户自定义鼠标滚轮前操作，bContinue设置为false跳过默认例程
		void		SetPreMouseWheelFunc(bool	(*fcnPreMouseWheel)( void *plot, HDC hDC, POINT point, UINT ctrlKey, void *para, bool &bContinue ), void *pPara);
		// 用户自定义鼠标单击前操作，bContinue设置为false跳过默认例程
		void		SetPreLButtonDownFunc(bool	(*fcnPreLButtonDown)( void *plot, HDC hDC, POINT point, UINT ctrlKey, void *para, bool &bContinue ), void *pPara);
		// 用户自定义鼠标抬起前操作，bContinue设置为false跳过默认例程
		void		SetPreLButtonUpFunc(bool	(*fcnPreLButtonUp)( void *plot, HDC hDC, POINT point, UINT ctrlKey, void *para, bool &bContinue ), void *pPara);
		// 用户自定义鼠标双击前操作，bContinue设置为false跳过默认例程
		void		SetPreLButtonDblClkFunc(bool	(*fcnPreLButtonDblClk)( void *plot, HDC hDC, POINT point, UINT ctrlKey, void *para, bool &bContinue ), void *pPara);
		// 用户自定义按键前操作，bContinue设置为false跳过默认例程
		void		SetPreKeyDownFunc(bool	(*fcnPreKeyDown)( void *plot, HDC hDC, UINT key, void *para, bool &bContinue ), void *pPara);
		
		// 用户自定义鼠标移动后操作，bContinue被忽略
		void		SetPostMouseMoveFunc(bool	(*fcnPostMouseMove)( void *plot, HDC hDC, POINT point, UINT ctrlKey, void *para, bool &bContinue ), void *pPara);
		// 用户自定义鼠标离后前操作，bContinue被忽略
		void		SetPostMouseLeaveFunc(bool	(*fcnPostMouseLeave)( void *plot, HDC hDC, POINT point, UINT ctrlKey, void *para, bool &bContinue ), void *pPara);
		// 用户自定义鼠标滚轮后操作，bContinue被忽略
		void		SetPostMouseWheelFunc(bool	(*fcnPostMouseWheel)( void *plot, HDC hDC, POINT point, UINT ctrlKey, void *para, bool &bContinue ), void *pPara);
		// 用户自定义鼠标单击后操作，bContinue被忽略
		void		SetPostLButtonDownFunc(bool	(*fcnPostLButtonDown)( void *plot, HDC hDC, POINT point, UINT ctrlKey, void *para, bool &bContinue ), void *pPara);
		// 用户自定义鼠标抬起后操作，bContinue被忽略
		void		SetPostLButtonUpFunc(bool	(*fcnPostLButtonUp)( void *plot, HDC hDC, POINT point, UINT ctrlKey, void *para, bool &bContinue ), void *pPara);
		// 用户自定义鼠标双击后操作，bContinue被忽略
		void		SetPostLButtonDblClkFunc(bool	(*fcnPostLButtonDblClk)( void *plot, HDC hDC, POINT point, UINT ctrlKey, void *para, bool &bContinue ), void *pPara);
		// 用户自定义按键后操作，bContinue被忽略
		void		SetPostKeyDownFunc(bool	(*fcnPreKeyDown)( void *plot, HDC hDC, UINT key, void *para, bool &bContinue ), void *pPara);

	public:
		// 初始化等高线时自定义动作，因为有时可能比较慢，可以用来显示进度条
		void		SetContourUserAction(void (*fcnUserAction)(void *pPara), void *pPara);
		// 等高线初始化的动作数
		int			GetContourInitSteps();
		// 等高线图或云图状态有变化，需要重绘
		void		SetContourChanged(bool bChanged);

	public:
		// 获得子图序号，仅仅用于kTypeSplit
		int			GetPlotIndexByMousePos(POINT point);
		
	public:
		// 设置在没有数据的时候是否画坐标轴及标题
		void		SetDrawBasicAnyway(bool draw);
		// 设置在没有数据的时候子图是否画坐标轴及标题
		void		SetDrawBasicAnyway(bool draw, int nPlotIndex);
		// 设置无数据时默认屏幕
		void		SetDefScreen( void (*fcnDefScreen)( void *plot, HDC hDC, const RECT &plotRect, void *pPara ), void *pPara );
		// 设置无数据时子图默认屏幕
		void		SetDefScreen( void (*fcnDefScreen)( void *plot, HDC hDC, const RECT &plotRect, void *pPara ), void *pPara, int nPlotIndex );
		// 设置默认屏幕的主字符串
		void		SetDefMainString(TCHAR *str);
		// 设置子图默认屏幕的主字符串
		void		SetDefMainString(TCHAR *str, int nPlotIndex);
		//  设置默认屏幕的副字符串设置
		void		SetDefSubString(TCHAR *str);
		//  设置子图默认屏幕的副字符串
		void		SetDefSubString(TCHAR *str, int nPlotIndex);
		//  设置默认屏幕的背景图
		void		SetDefImage(HBITMAP hbm);
		//  设置子图默认屏幕的背景图
		void		SetDefImage(HBITMAP hbm, int nPlotIndex);
		// 默屏在显示背景图同时还显示字符串
		void		SetDefImageWithText(bool bIAT);
		// 默屏在显示背景图同时还显示字符串
		void		SetDefImageWithText(bool bIAT, int nPlotIndex);

		// 设置虚窗口宽度
		void		SetVirtualWidth(int width);
		// 设置虚窗口高度
		void		SetVirtualHeight(int height);
		// 设置虚窗口映射时是否缩小适应
		void		SetVirtualShrink(bool shrink);
		// 设置是否启用虚窗口绘图
		void		SetVirtualMode(bool enable);


	public:
		// 检测子图序号是否在范围内
		bool		CheckSubPlotIndex(int nPlotIndex);

	public:
		// 获得工具提示字符串
		TCHAR		*GetDescriptionByMousePos(HDC hDC, POINT point);
		// 设置工具提示字符串类型
		void		SetTooltipType(int type);
		// 设置自定义工具提示函数
		void		SetUserFcnTooltip(TCHAR	*(*fcnUserTooltip)( void *plot, const RECT &clientRect, const RECT &plotRect, POINT point, double *data, double *xRange, double *yRange, int nPointIndex, int nDataIndex, void *pPara), void *pPara);

	public:
		// 设置内置缩放模式，打开后可响应鼠标拖放
		void		SetRangeZoomMode(bool zoom);
		// 设置坐标缩放的选项:0-X,1-Y,2-XY
		void		SetRangeZoomType(int nType);
		// 设置坐标拖动模式
		void		SetRangeDragMode(bool drag);
		// 设置坐标拖动的选项:0-X,1-Y,2-XY
		void		SetRangeDragType(int nType);
		// 重置缩放范围
		void		ResetDZRanges();
		// 设置鼠标滚轮缩放模式，仅当内置缩放模式打开后才有效
		// 目前的模式中，拖放缩放后不能再滚轮缩放，但滚轮缩放后可以拖放缩放
		void		SetZoomScrollMode(bool scroll);

	public:	
		// 改变曲线条数
		// 如果nCount比现有曲线条数多，则增加空曲线
		// 如果nCount比现有曲线条数少，则删除部分曲线，先删后添加的。
		void		ResizeCurves(int nCount, int nPlotIndex=0);
		// 添加曲线，前三个参数是曲线数据
		// 第四个参数主要用于分裂视图、分层视图、共享X轴视图，表示子图序号。后续函数相同
		// 返回值是曲线的ID号，注意不是序号，返回-1表示添加曲线失败。后续函数相同
		int			AddCurve(double *pX, double *pY, int nLen, int nPlotIndex=0);
		// 添加曲线，与上一个函数的区别在于X和Y数据合并
		// 数据格式是xyxyxyxy.........
		// 在追求速度的时候用这个函数
		int			AddCurve(double *pXY, int nLen, int nPlotIndex=0);
		// 添加曲线，其中X坐标为时间，用字符串形式输入
		// 字符串格式由fmt确定，参考C库函数strftime
		// 时间只能精确到秒，因为内部使用time_t
		int			AddCurve(TCHAR **pStrTime, TCHAR *fmt, double *pY, int nLen, int nPlotIndex=0);
		// 添加空曲线
		int			AddCurve(int nPlotIndex=0);
		// 更新曲线数据
		int			UpdateCurve(int nDataIndex, double *pX, double *pY, int nLen, int nPlotIndex=0);
		// 根据ID号更新曲线数据
		int			UpdateCurveByID(int nDataID, double *pX, double *pY, int nLen, int nPlotIndex=0);
		// 更新曲线数据
		int			UpdateCurve(int nDataIndex, double *pXY, int nLen, int nPlotIndex=0);
		// 根据ID号更新曲线数据
		int			UpdateCurveByID(int nDataID, double *pXY, int nLen, int nPlotIndex=0);
		// 更新曲线数据
		int			UpdateCurve(int nDataIndex, double *pXY, int nLen, double *xRange, double *yRange, int nPlotIndex=0);
		// 根据ID号更新曲线数据
		int			UpdateCurveByID(int nDataID, double *pXY, int nLen, double *xRange, double *yRange, int nPlotIndex=0);
		// 替换曲线数据，不更新范围
		int			ReplaceCurve(int nDataIndex, double *pX, double *pY, int nLen, int nPlotIndex=0);
		// 根据ID号替换曲线数据，不更新范围
		int			ReplaceCurveByID(int nDataID, double *pX, double *pY, int nLen, int nPlotIndex=0);
		// 替换曲线数据，不更新范围
		int			ReplaceCurve(int nDataIndex, double *pXY, int nLen, int nPlotIndex=0);
		// 根据ID号替换曲线数据，不更新范围
		int			ReplaceCurveByID(int nDataID, double *pXY, int nLen, int nPlotIndex=0);
		// 从曲线的DataID获得Index
		int			GetIndex(int dataID, int nPlotIndex=0);
		// 从曲线的Index获得DataID
		int			GetDataID(int nIndex, int nPlotIndex=0);
		// 设置曲线的dataID，特殊用途，属于倚天剑屠龙刀，不要随便调用
		void		SetDataID(int newID, int nIndex, int nPlotIndex=0);

		// 添加2维曲线的一个数据点
		// nDataIndex表示曲线的序号,
		// nDataIndex如果等于当前曲线的条数，则新增一条曲线，如果小于0或者大于当前曲线条数，则添加失败
		int			AddPoint2D(double x, double y, int nDataIndex=0, int nPlotIndex=0);
		// 添加数据点，其中X坐标为时间，用字符串形式输入
		// 字符串格式由fmt确定，参考C库函数strftime
		// 时间只能精确到秒，因为内部使用time_t
		int			AddPoint2D(TCHAR *strTime, TCHAR *fmt, double y, int nDataIndex=0, int nPlotIndex=0);
		// 插入2维曲线的一个数据点
		// nPos表示需要插入的位置,
		int			InsertPoint2D(double x, double y, int nPos, int nDataIndex=0, int nPlotIndex=0);
		// 添加一个数据点，同时移除首个数据点，且保持曲线X范围不变
		int			CrowdPoint2D(double x, double y, int nDataIndex=0, int nPlotIndex=0);
		// 添加一个数据点，当曲线上数据点超过SetDataMaxPoints设定的值后，移除首个数据点，且保持曲线X范围不变
		int			AddPoint2DStable(double x, double y, int nDataIndex=0, int nPlotIndex=0);
		// 添加2维曲线的多个数据点
		// nDataIndex表示曲线的序号,
		// nDataIndex如果等于当前曲线的条数，则新增一条曲线，如果小于0或者大于当前曲线条数，则添加失败
		int			AddPoints2D(double *pX, double *pY, int nLen, int nDataIndex=0, int nPlotIndex=0);

		// 添加三维曲线的一个数据点
		int			AddPoint3D(double x, double y, double z, int nDataIndex=0);
		// 添加一条三维曲线
		int			AddCurve3D(double *pX, double *pY, double *pZ, int nLen);	

		// 清除所有曲线数据
		void		ClearAllData();
		// 清除除了一条曲线之外的所有曲线数据
		void		ClearAllDataExcept(int nDataIndex);
		// 清除单子图全部曲线数据
		void		ClearPlotData(int nPlotIndex=0);
		// 清除单子图除一条曲线之外的全部曲线数据
		void		ClearPlotDataExcept(int nDataIndex, int nPlotIndex=0);
		// 清除单条曲线数据
		void		ClearSingleData(int nDataIndex, int nPlotIndex=0);
		// 清空所有曲线数据
		void		EmptyAllData();
		// 清空单子图全部曲线数据
		void		EmptyPlotData(int nPlotIndex=0);
		// 清空单条曲线数据
		void		EmptySingleData(int nDataIndex, int nPlotIndex=0);
		// 为曲线预留内存空间。主要目的是加快速度
		// CChart内部数据采用vector。如果数据点过多，随着数据点的增加，CChart将不断地为vector重新分配内存，影响速度
		// 如果根据实际情况预留了内存，则会一次性成功分配内存
		void		SetReservedDataLength(int nLen, int nPlotIndex=0);
		// 获得曲线的数据点数
		int			GetDataPointsCount(int nDataIndex, int nPlotIndex=0);
		// 获得图中曲线最多的数据点数
		int			GetMaxDataPointsCount(int nPlotIndex=0);
		// 获取数据点x
		double		GetDataPointX(int nPointIndex, int nDataIndex, int nPlotIndex=0);
		// 获取数据点y
		double		GetDataPointY(int nPointIndex, int nDataIndex, int nPlotIndex=0);
		//获取数据点
		bool		GetDataPoint(double data[2], int nPointIndex, int nDataIndex, int nPlotIndex=0);
		// 获取一条曲线上的数据
		// 首先需要分配内存，nLen为分配的内存长度。
		// 如果曲线长度大于分配的内存长度nLen，则只能获得nLen个数据点
		// 如果曲线长度小于分配的内存长度nLen，则可以获得全部数据，同时nLen修改为实际数据长度。
		bool		GetPlotData(double *pX, double *pY, int &nLen, int nDataIndex, int nPlotIndex=0);
		// 去除曲线上单个数据点
		int			RemoveSinglePoint(int nPointIndex, int nDataIndex, int nPlotIndex=0);
		// 去除曲线上第一个数据点
		int			RemoveFirstPoint(int nDataIndex, int nPlotIndex=0);
		// 去除曲线上最后一个数据点
		int			RemoveLastPoint(int nDataIndex, int nPlotIndex=0);
		// 替换曲线上单个数据点
		int			ReplaceSinglePoint(double x, double y, int nPointIndex, int nDataIndex, int nPlotIndex=0);
		// 替换曲线上第一个数据点
		int			ReplaceFirstPoint(double x, double y, int nDataIndex, int nPlotIndex=0);
		// 替换曲线上最后一个数据点
		int			ReplaceLastPoint(double x, double y, int nDataIndex, int nPlotIndex=0);
		// 滑动X数据
		int			SlipXValue(int nStep, int nDataIndex, int nPlotIndex=0);
		// 滑动Y数据
		int			SlipYValue(int nStep, int nDataIndex, int nPlotIndex=0);

	public:
		// 添加饼图的一个值
		int			AddPie(double value);
		// 添加饼图的一个值，同时设置该块饼的标题
		int			AddPie(double value, TCHAR* title);
		// 添加柱图的一个序列
		int			AddStems(double *pData, int nLen);
		// 添加柱图的一个序列，同时设置该序列的标题
		int			AddStems(double *pData, int nLen, TCHAR* title);
		// 在柱图序列中添加一个单柱
		int			AddSingleStem(double data, int nWhichSeries=0);

	public:
		// 设置场函数，用于等高线图、云图
		void		SetFieldFcn(double (*_pFieldFcn) (double, double, void *), void *pPara=0);
		// 设置简化场函数，用于等高线图、云图
		void		SetFieldFcn(double (*_pFieldFcn) (double, double));
	#ifndef _WIN64
		// 设置场函数，用于等高线图、云图
		void		SetFieldFcn(double (_stdcall *_pFieldFcn) (double, double, void *), void *pPara=0);
		void		SetFieldFcnStdcall(double (_stdcall *_pFieldFcn) (double, double, void *), void *pPara=0);
		// 设置简化场函数，用于等高线图、云图
		void		SetFieldFcn(double (_stdcall *_pFieldFcn) (double, double));
		void		SetFieldFcnStdcall(double (_stdcall *_pFieldFcn) (double, double));
	#endif
		// 设置场函数参数
		void		SetFieldPara(void *pPara);
		
		// 获得场函数指针，用于等高线图、云图
		double		(*GetFieldFcn( ))( double, double, void * );
		// 添加等高线数据点
		void		AddContourPoint(double x, double y, double h);
		// 从文件读入控制点数据
		void		ReadCtrlPoint(const TCHAR *fileName);
		// 从内存读入控制点数据
		void		ReadCtrlPoint(double *pBuff, int nPoints);
		// 从内存读入控制点数据
		void		ReadCtrlPoint(float *pBuff, int nPoints);
		// 清除等高线数据点
		void		ClearContourPoints();
		// 获得控制点数量
		int			GetCtrlPointsCount();
		// 获得单个控制点数据
		bool		GetCtrlPoint(int nIndex, double &x, double &y, double &v);
		// 获得单个控制点数据
		bool		GetCtrlPoint(int nIndex, double data[3]);
		// 获得单个控制点数据X
		double		GetCtrlPointX(int nIndex);
		// 获得单个控制点数据Y
		double		GetCtrlPointY(int nIndex);
		// 获得单个控制点数据值
		double		GetCtrlPointV(int nIndex);
	public:
		// 设置饼图单个饼的标题
		void		SetPieTitle(const TCHAR* title, int which);
		// 设置饼图单个饼的颜色
		void		SetPieColor(COLORREF color, int which);
		// 设置单饼比例
		void		SetPieScale(double scale, int which);
		// 设置全部饼比例
		void		SetPieScaleAll(double scale);
		// 设置饼图最大饼数
		void		SetMaxPies(int maxp);
		// 设置饼图圆形
		void		SetPieCircle(bool circle);
		// 设置饼图起始角度，默认是90度
		void		SetPieStartAngle(double angle);
		// 设置饼图顺时针，默认false
		void		SetPieClockWize(bool cw);
		// 获得饼图饼标题字体
		LOGFONT		&GetPieTitleFont();
		// 设置饼图饼标题中是否显示饼的数值信息
		void		SetPieInfoShow(bool show);
		// 设置饼的数值信息显示方式。0：不显示，1：百分比，2：数值，3：数值+百分比
		void		SetPieInfoType(int nType);
		
	public:
		// 设置柱图单根柱子的标签
		void		SetStemLabel(const TCHAR* label, int which);
		// 设置柱图单个序列的标题
		void		SetStemTitle(const TCHAR* title, int nWhichSeries);
		// 设置柱图单个序列的颜色，也是渐变模式柱顶颜色
		void		SetStemColor(COLORREF cr, int nWhichSeries);
		// 设置柱图单根柱子所占比例
		void		SetStemRatio(double ratio);
		// 设置柱图从那条坐标轴开始画
		void		SetStemBase(int base);
		// 设置柱图的每组最大数量
		void		SetStemMaxNum(int num);
		// 设置柱图的最大组数
		void		SetStemMaxGroups(int num);
		// 设置在柱顶显示数值
		void		SetShowValOnTop(bool show, int nWhichSeries=0);
		// 设置在柱顶显示数值时替换显示值
		void		SetReplaceValOnTop(bool rplc, int nWhichSeries=0);
		// 添加柱顶的替换显示值
		void		SetAlternateValOnTop(double *pVal, int nLen, int nWhichSeries=0);
		// 设置在柱顶显示数值时跳过一些值
		void		SetSkipSomeValOnTop(bool skip, int nWhichSeries=0);
		// 设置在柱顶显示时跳过的值
		void		SetSkippedValOnTop(double *pVal, int nLen, int nWhichSeries=0);
		// 添加一个在柱顶显示时跳过的值
		void		AddSkippedValOnTop(double val, int nWhichSeries=0);
		// 设置柱顶数值字体高度
		void		SetFontHeightValOnTop(int height, int nWhichSeries=0);
		// 设置柱图增量模式
		void		SetStemDeltaMode(bool bDelta);
		// 设置柱图叠加模式
		void		SetStemAddupMode(bool bAddup);
		// 改变柱图的值
		void		UpdateStemValue(double val, int nWhichStem, int nWhichSeries = 0);
		// 改变单柱颜色
		void		SetSingleStemColor(COLORREF cr, int nWhichStem, int nWhichSeries = 0);
		// 画柱顶连线
		void		SetStemDrawCurve(bool draw, int nWhichSeries=0);
		// 设置柱顶连线颜色
		void		SetStemCurveColor(COLORREF cr, int nWhichSeries=0);
		// 设置单柱颜色渐变模式
		void		SetStemGradientEffect(bool gradient, int nWhichSeries=0);
		// 设置单柱颜色渐变起始颜色
		void		SetStemGradientColor0(COLORREF cr, int nWhichSeries=0);

	public:
		// 设置等高线图等高线的数量
		void		SetContourLineNum(int num);
		// 设置等高线图等高线绘制的精度，n越大，精度越高，一般5就可以了
		void		SetContourPrecision(int n);
		// 设置显示等高线数值
		void		SetContourValueShow(bool show);
		// 手动设置显示等高线数值
		void		SetContourPlanes(double *pPlanes, int nPlanes);
		// 允许通过鼠标点击添加等高线
		void		SetMouseAddContour(bool bAdd);
		// 允许云图中有洞
		void		SetEnableContourHole(bool enable);
		// 当前是否设置了洞标识
		bool		GetContourHoleFlag();
		// 设置云图洞的标识，用于场函数
		void		SetContourHoleFlag(bool flag);
		// 设置云图中洞的颜色
		void		SetContourHoleColor(COLORREF cr);
		// 设置等高线是否显示，只用于等高云图。
		// 如果等高线不显示，则等高云图基本等同于云图，不同之处在于等高云图可以手动添加曲线
		void		SetContourLineShow(bool show);
		// 设置云图的内存图像尺寸
		void		SetContourSize(int nWidth, int nHeight);
		// 自动设置云图的内存图像尺寸
		void		SetAutoContourSize(bool bAuto);
		
		// 设置云图、热图、三维曲面图的起始颜色
		void		SetMapColor1(COLORREF cr);
		// 设置云图、热图、三维曲面图的最终颜色
		void		SetMapColor2(COLORREF cr);

		// 设置云图、热图、三维曲面图多色模式
		void		SetMapMultiColor(bool mc);
		// 添加云图、热图、三维曲面图的颜色点
		void		AddMapMultiColorPoint(double val, COLORREF cr);

		// 设置云图的颜色是否显示边界，而不是连续变化，这样显得更有层次感
		void		SetContourColorLayering(bool bLayer);
		
		// 设置由数据点输入，而不是场函数
		void		SetContourByArbPoints();
		// 设置由数据点输入时，采用的插值方法
		void		SetContourInterplateMethod(int nMethod);
		// 手动创建等高线和云图数据，一般不用调用。
		void		CreateContour();

		// 云图、等高线图、三维曲面图的数据点是否是栅格化的？
		// 如果是栅格化的，可以简化运算，但数据点必须按栅格的格式输入
		void		SetGrided(bool grided);
		// 设置栅格数据，注意这里可以是不等间距的
		bool		SetGrids(double *pXGrids, int nxLen, double *pYGrids, int nyLen, double *pHeights, int nhLen);
		// 设置栅格数据，注意这里是等间距的
		bool		SetGrids(double x1, double xstep, int xsteps, double y1, double ystep, int ysteps, double *pHeights, int nhLen);
		// 初始化栅格数据控件
		void		InitGrids(int nX, int nY);
		// 设置X栅格的一个点
		void		SetAXGrid(double val, int nIndex);
		// 设置Y栅格的一个点
		void		SetAYGrid(double val, int nIndex);
		// 设置一个栅格点的数据
		void		SetAHeight(double height, int ix, int iy);
		// 获得X方向栅格点数
		int			GetXGridsSize();
		// 获得Y方向栅格点数
		int			GetYGridsSize();
		// 获得一个栅格点的数据
		double		GetAHeight(int ix, int iy);
		// 从内存读入控制点数据
		bool		ReadCtrlPointGrided(double *pBuff, int nPoints);
		
		// 设置云图、热图的右坐标轴作为图例
		void		SetRightAxisAsLegend(bool as);
		// 设置云图、热图的上坐标轴作为图例
		void		SetTopAxisAsLegend(bool as);

		// 设置等高线图、云图、三维曲面的计算范围
		void		SetContourRange(double xl, double xu, double yl, double yu);
		// 设置等高线图、云图的绘图范围与计算范围相同，如果为false，则绘图范围需用SetPlotRange另行设置
		void		SetContourSameRange(bool bSame);
		// 设置等高线图、云图、三维曲面图的高度范围
		void		SetZRange(double zl, double zu);

	public:
		// 设置热图的宽度和高度
		void		SetHeatDimension(int width, int height);
		// 设置热图的数据。注意iRow是行序号，iCol是列序号，不是X坐标和Y坐标。
		void		SetHeatData(double val, int iRow, int iCol);
		// 设置热图、云图的数值范围
		void		SetMapRange(double low, double high);
		// 设置自动计算热图、云图的数值范围
		void		SetAutoMapRange(bool bAt);
		// 获得热图、云图的数值范围
		void		GetMapRange(double *range);

	public:
		// 增加一个图层，用于分层视图、共享X轴视图
		int			AddLayer();
		// 设置子图数量，用于分裂视图，其中mode表示分裂模式，nRows表示列数，nCols表示行数
		// 分裂模式参加本文件头部被注释掉的enum。可以解除注释，就能直接使用这些enum了。
		void		ResizePlots(int mode, int nRows, int nCols);
		// 设置图层数量，用于分层视图、共享X轴视图
		void		ResizePlots(int nLayers);
		// 设置分裂视图子图数
		static	bool	ResizeSplit(CChart *pChart, int nSubPlots);

		// 获得子图数量
		int			GetSubPlotCount();

		// 有子图时获得当前子图序号
		int			GetTop();

		// 设置多层视图的图层是否颜色归一化
		void		SetUniteLayerColor(bool bUnite);
		// 设置多层视图图层颜色归一化时是否包括曲线
		void		SetExcludeDataWhenUniteColor(bool bExclude, int nPlotIndex);
	public:
		// 获得曲线数量，对于多层视图为子图曲线条数
		int			GetPlotDataCount(int nPlotIndex=0);
		// 设置单条曲线是否响应鼠标键盘消息
		void		SetDataReact(bool react, int nDataIndex, int nPlotIndex=0);
		// 强制使用GDI+进行渲染
		void		SetDataForceGdiPlus(bool bForce, int nDataIndex, int nPlotIndex=0);
		// 获得数据曲线的标题,nDataIndex表示曲线的序号
		const TCHAR*		GetDataTitle(int nDataIndex, int nPlotIndex=0);
		// 设置数据标题
		void		SetDataTitle(const TCHAR* title, int nDataIndex, int nPlotIndex=0);
		// 在曲线起点显示数据标题
		void		SetDataTitleShow(bool bShow, int nDataIndex, int nPlotIndex=0);
		// 设置数据标题显示时的对齐方式, nAlign默认值为DT_CENTER|DT_BOTTOM
		void		SetDataTitleAlignment(int nAlign, int nDataIndex, int nPlotIndex=0);
		// 所有数据自动设置颜色
		void		SetAutoDataColorGeneral(bool bAuto, int nPlotIndex=0);
		// 数据自动设置颜色
		void		SetAutoDataColor(bool bAuto, int nDataIndex, int nPlotIndex=0);
		// 获得数据颜色
		COLORREF	GetDataColor(int nDataIndex, int nPlotIndex=0);
		// 设置数据颜色
		void		SetDataColor(COLORREF color, int nDataIndex, int nPlotIndex=0);
		// 是否双色渐变模式
		bool		IsBiColorMode(int nDataIndex, int nPlotIndex=0);
		// 设置双色渐变模式
		void		SetBiColorMode(bool bBi, int nDataIndex, int nPlotIndex=0);
		// 获得双色渐变模式下第二数据颜色
		COLORREF	GetDataColor2(int nDataIndex, int nPlotIndex=0);
		// 设置双色渐变模式下第二数据颜色
		void		SetDataColor2(COLORREF color, int nDataIndex, int nPlotIndex=0);
		// 是否多色渐变模式，优先于双色渐变
		bool		IsDataMultiColorMode(int nDataIndex, int nPlotIndex=0);
		// 设置多色渐变模式
		void		SetDataMultiColorMode(bool bMul, int nDataIndex, int nPlotIndex=0);
		// 获得多色渐变模式下输入节点的方法，0：数据点比例0.0-1.0，1：X数据值，2：Y数据值
		int			GetDataMultiColorInputType(int nDataIndex, int nPlotIndex=0);
		// 设置多色渐变模式下输入节点的方法
		void		SetDataMultiColorInputType(int nType, int nDataIndex, int nPlotIndex=0);
		// 设置多色渐变模式的节点，其中ratio的的范围由输入方法决定
		void		AddSegmentColor(double ratio, COLORREF color, int nDataIndex, int nPlotIndex=0);
		// 是否逐数据点定色
		bool		IsColorPtByPt(int nDataIndex, int nPlotIndex=0);
		// 设置是否逐数据点定色
		void		SetColorPtByPt(bool bBy, int nDataIndex, int nPlotIndex=0);
		// 添加数据点颜色
		void		AddDataPointColor(COLORREF color, int nDataIndex, int nPlotIndex=0);
		// 添加数据点颜色
		void		SetDataPointColors(COLORREF *pColor, int nLen, int nDataIndex, int nPlotIndex=0);
		// 初始化数据点颜色数组，个数和数据点个数一致。
		// 如果此前颜色数组已经存在，且颜色个数大于数据点个数，则删除颜色数组末尾多余的点
		// 如果此前颜色数组已经存在，且颜色个数小于数据点个数，则在数组末尾增加颜色点，这些点颜色为crDef
		void		InitDataPointColors(COLORREF crDef, int nDataIndex, int nPlotIndex=0);
		// 设置数据点颜色
		void		SetDataPointColor(COLORREF color, int nPointIndex, int nDataIndex, int nPlotIndex=0);
		// 删除一个数据点颜色
		void		EraseDataPointColor(int nPointIndex, int nDataIndex, int nPlotIndex=0);
		// 插入一个数据点颜色
		void		InsertDataPointColor(COLORREF color, int nPointIndex, int nDataIndex, int nPlotIndex=0);

		// 获得数据线型
		int			GetDataLineStyle(int nDataIndex, int nPlotIndex=0);
		// 设置数据线型
		void		SetDataLineStyle(int nStyle, int nDataIndex, int nPlotIndex=0);
		// 获得数据线宽
		int			GetDataLineSize(int nDataIndex, int nPlotIndex=0);
		// 设置数据线宽
		void		SetDataLineSize(int nSize, int nDataIndex, int nPlotIndex=0);
		// 设置曲线的绘制方式
		void		SetPlotType(int nType, int nDataIndex, int nPlotIndex=0);
		// 设置曲线X基线有效
		void		SetEnableXBaseline(bool enable, int nDataIndex, int nPlotIndex=0);
		// 设置曲线X基线
		void		SetXBaseline(double base, int nDataIndex, int nPlotIndex=0);
		// 设置曲线Y基线有效
		void		SetEnableYBaseline(bool enable, int nDataIndex, int nPlotIndex=0);
		// 设置曲线Y基线
		void		SetYBaseline(double base, int nDataIndex, int nPlotIndex=0);
		// 设置基线是否显示
		void		SetBaselineShow(bool show, int nDataIndex, int nPlotIndex=0);
		// 设置曲线数据点标记是否显示
		void		SetMarkerShow(bool bShow, int nDataIndex, int nPlotIndex=0);
		// 设置曲线数据点标记是否填充
		void		SetMarkerFill(bool bFill, int nDataIndex, int nPlotIndex=0);
		// 设置曲线数据点标记的形状
		void		SetMarkerType(int nType, int nDataIndex, int nPlotIndex=0);
		// 设置曲线数据点的大小
		void		SetMarkerSize(int nSize, int nDataIndex, int nPlotIndex=0);
		// 设置曲线数据点标记频率，0表示不标记，正n表示每隔n个点标记一次，负n表示一共标记n个点
		void		SetMarkerFreq(int nFreq, int nDataIndex, int nPlotIndex=0);
		// 设置曲线数据点标记的起始点，用于不是全部标记时
		void		SetMarkerStartIndex(int nStartIndex, int nDataIndex, int nPlotIndex=0);
		// 设置曲线数据点第一个点标记
		void		SetMarkFirstPoint(bool bMark, int nDataIndex, int nPlotIndex=0);
		// 设置曲线数据点最后一个点标记
		void		SetMarkLastPoint(bool bMark, int nDataIndex, int nPlotIndex=0);
		// 设置曲线数据点单独标记一个点
		void		SetMarkSinglePoint(bool bMark, int nDataIndex, int nPlotIndex=0);
		// 设置曲线数据点单独标记一个点
		void		SetMarkPointIndex(int nPointIndex, int nDataIndex, int nPlotIndex=0);

		// 设置曲线散点显示模式
		void		SetScatter(int nDataIndex, int nPlotIndex=0);
		// 设置曲线填充
		void		SetDataFill(bool bFill, int nDataIndex, int nPlotIndex=0);
		// 设置曲线填充颜色
		void		SetDataFillColor(COLORREF cr, int nDataIndex, int nPlotIndex=0);
		// 设置曲线填充参数
		void		SetDataFillPara(bool bFill, COLORREF color, int nOpaque, int nFillMode, int nDataIndex, int nPlotIndex=0);
		// 设置曲线填充渐变模式
		void		SetDataFillGradient(bool gradient, int nDataIndex, int nPlotIndex=0);
		// 设置曲线填充渐变模式起始颜色
		void		SetDataFillGradientColor0(COLORREF cr, int nDataIndex, int nPlotIndex=0);
		// 设置按基线填充时覆盖一半基线
		void		SetDataFillCoverBaseline(bool cover, int nDataIndex, int nPlotIndex=0);
		// 设置曲线数据棒显示
		void		SetDataBarMode(bool bShowBar, int nBarBase, int nBarSize, int nDataIndex, int nPlotIndex=0);
		// 设置选择和高亮模式
		void		SetSLMode(int nMode, int nDataIndex, int nPlotIndex=0);
		// 获取数据的标志，特殊用途
		bool		GetDataFlag(int nDataIndex, int nPlotIndex=0);
		// 设置数据的标志，特殊用途
		void		SetDataFlag(bool bFlag, int nDataIndex, int nPlotIndex=0);
		// 获取数据可见标志
		bool		IsDataVisible(int nDataIndex, int nPlotIndex=0);
		//设置数据是否可见
		void		SetDataVisible(bool bVis, int nDataIndex, int nPlotIndex=0);
		// 设置数据线是否显示
		// 注意，和SetDataVisible不同，这里除了线，还可以显示别的，如Marker
		void		SetDataLineShow(bool bShow, int nDataIndex, int nPlotIndex=0);
		// 设置压缩显示模式，主要用于大数据量时的显示
		// 压缩显示模式中，如果相邻数据点在屏幕上显示时的X相同，将压缩成一个数据点，值取平均，
		void		SetDataCompactDraw(bool bCompact, int nDataIndex, int nPlotIndex=0);
		// 设置数据按直方图模式显示
		void		SetDataHistro(bool bHistro, int nDataIndex, int nPlotIndex=0);

		// 获得高亮曲线的序号，目前只适用于折线图
		int			GetIndexOfLighted();
		// 获得选择曲线的序号，目前只适用于折线图
		int			GetIndexOfSelected();
		
		// 设置曲线数据点数值是否显示
		void		SetDataValueShow(bool bShow, int nDataIndex, int nPlotIndex=0);
		// 设置曲线数据点数值显示方式，1为X，2为Y，3为X:Y，其它为不显示
		void		SetDataValueType(int nType, int nDataIndex, int nPlotIndex=0);
		// 设置曲线数据点数值的字体大小
		void		SetDataValueFontSize(int nSize, int nDataIndex, int nPlotIndex=0);
		// 设置曲线数据点数值显示频率，0表示不显示，正n表示每隔n个点显示一次，负n表示一共显示n个点
		void		SetDataValueFreq(int nFreq, int nDataIndex, int nPlotIndex=0);
		// 设置曲线数据点数值显示的起始点，用于不是全部显示时
		void		SetDataValueStartIndex(int nStartIndex, int nDataIndex, int nPlotIndex=0);
		// 添加曲线数据点的注释
		void		AddDataPointComment(TCHAR *comment, int nPointIndex, int nDataIndex, int nPlotIndex=0);
		// 获得曲线数据点的注释
		TCHAR		*GetDataPointComment(int nPointIndex, int nDataIndex, int nPlotIndex=0);
		// 清除曲线数据点的注释
		void		ClearDataPointComment(int nDataIndex, int nPlotIndex=0);
		// 设置曲线最大数据点数，添加点的时候，总数超出的话，自动移除第一个点
		void		SetDataMaxPoints(int nMaxPoints, int nDataIndex, int nPlotIndex=0);
		// 设置自动移除第一个点的安全方式，这种方式可以避免添加数据点较多后stl重新分配内存，但速度较慢
		void		SetAutoRemoveFirstPointSafeButSlow(bool bSBS, int nDataIndex, int nPlotIndex=0);
		// 设置曲线自动圆滑
		void		SetDataAutoSlick(bool bSlick, int nDataIndex, int nPlotIndex=0);
		// 设置曲线线段隐藏模式
		void		SetDataSegHideMode(bool hide, int nDataIndex, int nPlotIndex=0);
		// 添加曲线的隐藏线段
		// nPointIndex为隐藏线段的起点
		// 例如，如需要隐藏点3到点10之间的所有线段，那这个函数就需要调用7次，每次的nPointIndex从3到9
		void		AddDataSegHidden(int nPointIndex, int nDataIndex, int nPlotIndex=0);
		// 清除所有隐藏线段
		void		ClrDataSegHidden(int nDataIndex, int nPlotIndex=0);
		// 清除最先的隐藏线段
		void		ClrFirstSegHidden(int nDataIndex, int nPlotIndex=0);
		// 清除最后的隐藏线段
		void		ClrLastSegHidden(int nDataIndex, int nPlotIndex=0);
		// 设置数据虚拟化(保存在数据库中)
		void		SetDataVirtual(bool bVirt, int nDataIndex, int nPlotIndex=0);
		// 设置单层的曲线序列尾头连接
		void		SetSequencyConnect(bool bConnect, int nPlotIndex=0);
		// 曲线数据点重排
		// nSortType: 0-X升序，1-X降序，2-Y升序，3-Y降序，4-Z升序，5-Z降序
		void		SortData(int nDataIndex, int nSortType, int nPlotIndex=0);
		// 设置曲线标识字符串，一般没用
		void		SetDataFlagString(TCHAR *str, int nDataIndex, int nPlotIndex=0);
		// 获得曲线标识字符串，一般没用
		TCHAR*		GetDataFlagString(int nDataIndex, int nPlotIndex=0);

	public:
		// 检测示波器模式
		bool		IsOscilloMode(int nPlotIndex=0);
		// 设置示波器模式
		void		SetOscilloMode(bool bOscillo, int nPlotIndex=0);
		// 检测是否已启动示波器模式
		bool		IsStartOscilloScope(int nPlotIndex=0);
		// 设置是否已启动示波器模式
		void		SetStartOscilloScope(bool bOscillo, int nPlotIndex=0);
		// 检测是否可以拖动曲线
		bool		IsEnableDataDrag();
		// 设置是否可以拖动曲线
		void		SetEnableDataDrag(bool enable);
		// 检测是否可以拖动区间边线
		bool		IsEnableZoneDrag();
		// 设置是否可以拖动区间边线
		void		SetEnableZoneDrag(bool enable);
		// 移动曲线
		bool		MoveData(double offsetx, double offsety, int nDataIndex, int nPlotIndex=0);
		// 获得曲线的水平偏移
		double		GetDataOffsetX(int nDataIndex, int nPlotIndex=0);
		// 设置曲线的水平偏移
		void		SetDataOffsetX(double offset, int nDataIndex, int nPlotIndex=0);
		// 获得曲线的竖直偏移
		double		GetDataOffsetY(int nDataIndex, int nPlotIndex=0);
		// 设置曲线的竖直偏移
		void		SetDataOffsetY(double offset, int nDataIndex, int nPlotIndex=0);
		// 设置X方向单位，仅仅用于模拟示波器
		void		SetXUnit(TCHAR *unit, int nDataIndex);
		// 设置Y方向单位，仅仅用于模拟示波器
		void		SetYUnit(TCHAR *unit, int nDataIndex);
		// 在图例中仅仅显示Y方向的比例尺，仅仅用于模拟示波器
		void		SetShowYSCaleOnly(bool only);
		// 检测光标绑定到鼠标
		bool		IsHoldCursorToMouse(int nPlotIndex=0);
		// 设置光标绑定到鼠标
		void		SetHoldCursorToMouse(bool hold, int nPlotIndex=0);
		// 检测光标绑定到曲线
		bool		IsHoldCursorToCurve(int nPlotIndex=0);
		// 设置光标绑定到曲线
		void		SetHoldCursorToCurve(bool hold, int nPlotIndex=0);
		// 获得光标绑定的曲线序号
		int			GetIndexToHoldCursor(int nPlotIndex=0);
		// 设置光标绑定的曲线序号
		void		SetIndexToHoldCursor(int nCurveIndex, int nPlotIndex=0);
		// 检测零点箭头绘制
		bool		IsShowZeroArrow(int nPlotIndex=0);
		// 设置零点箭头绘制
		void		SetShowZeroArrow(bool show, int nPlotIndex=0);
		// 检测触发箭头绘制
		bool		IsShowTrigArrow(int nPlotIndex=0);
		// 设置触发箭头绘制
		void		SetShowTrigArrow(bool show, int nPlotIndex=0);
		// 显示水平光标线，仅仅用于模拟示波器
		void		SetShowHCursor(bool show, int nPlotIndex=0);
		// 显示竖直光标线，仅仅用于模拟示波器
		void		SetShowVCursor(bool show, int nPlotIndex=0);
		// 获得光标线颜色，仅仅用于模拟示波器
		COLORREF	GetCursorColor(int nPlotIndex=0);
		// 设置光标线颜色，仅仅用于模拟示波器
		void		SetCursorColor(COLORREF color, int nPlotIndex=0);
		// 获得光标线线宽，仅仅用于模拟示波器
		int			GetCursorSize(int nPlotIndex=0);
		// 设置光标线线宽，仅仅用于模拟示波器
		void		SetCursorSize(int size, int nPlotIndex=0);
		// 获得光标线线型，仅仅用于模拟示波器
		int			GetCursorStyle(int nPlotIndex=0);
		// 设置光标线线型，仅仅用于模拟示波器
		void		SetCursorStyle(int style, int nPlotIndex=0);
		// 获得水平光标值，仅仅用于模拟示波器
		double		GetCursorX(int nPlotIndex=0);
		// 设置水平光标值，仅仅用于模拟示波器
		void		SetCursorX( double cursor, int nPlotIndex=0);
		// 获得竖直光标值，仅仅用于模拟示波器
		double		GetCursorY(int nPlotIndex=0);
		// 设置竖直光标值，仅仅用于模拟示波器
		void		SetCursorY( double cursor, int nPlotIndex=0);
		// 显示水平选择区，仅仅用于模拟示波器
		void		SetShowHSel(bool show, int nPlotIndex=0);
		// 显示竖直选择区，仅仅用于模拟示波器
		void		SetShowVSel(bool show, int nPlotIndex=0);
		// 获得水平选择区的下限，仅仅用于模拟示波器
		double		GetHSelLower(int nPlotIndex=0);
		// 设置水平选择区的下限，仅仅用于模拟示波器
		void		SetHSelLower(int val, int nPlotIndex=0);
		// 获得水平选择区的上限，仅仅用于模拟示波器
		double		GetHSelUpper(int nPlotIndex=0);
		// 设置水平选择区的上限，仅仅用于模拟示波器
		void		SetHSelUpper(int val, int nPlotIndex=0);
		// 获得竖直选择区的下限，仅仅用于模拟示波器
		double		GetVSelLower(int nPlotIndex=0);
		// 设置竖直选择区的下限，仅仅用于模拟示波器
		void		SetVSelLower(int val, int nPlotIndex=0);
		// 获得竖直选择区的上限，仅仅用于模拟示波器
		double		GetVSelUpper(int nPlotIndex=0);
		// 设置竖直选择区的上限，仅仅用于模拟示波器
		void		SetVSelUpper(int val, int nPlotIndex=0);
		// 获得水平选择区的宽度，仅仅用于模拟示波器
		double		GetHSelWidth(int nPlotIndex=0);
		// 获得竖直选择区的宽度，仅仅用于模拟示波器
		double		GetVSelWidth(int nPlotIndex=0);


	public:
		// 获得图像标题
		TCHAR*		GetTitle();
		// 获得子图标题，可用于分裂视图、分层视图、共享X轴视图
		TCHAR*		GetTitle(int nPlotIndex);
		// 设置图像标题
		void		SetTitle(const TCHAR* title);
		// 设置子图标题
		void		SetTitle(const TCHAR* title, int nPlotIndex);
		// 获得图像标题位置
		int			GetTitlePosition();
		// 获得子图标题位置
		int			GetTitlePosition(int nPlotIndex);
		// 设置图像标题位置。负数：左；0：中；正数：右
		void		SetTitlePosition(int position);
		// 设置子图标题位置。负数：左；0：中；正数：右
		void		SetTitlePosition(int position, int nPlotIndex);
		// 图像标题是否显示
		bool		IsTitleShow();
		// 子图标题是否显示
		bool		IsTitleShow(int nPlotIndex);
		// 设置显示图像标题
		void		SetTitleShow(bool show);
		// 设置显示子图标题
		void		SetTitleShow(bool show, int nPlotIndex);
		// 获得图像标题颜色
		COLORREF	GetTitleColor();
		// 获得子图标题颜色
		COLORREF	GetTitleColor(int nPlotIndex);
		// 设置图像标题颜色
		void		SetTitleColor(COLORREF color);
		// 设置子图标题颜色
		void		SetTitleColor(COLORREF color, int nPlotIndex);
		// 获得标题字体
		LOGFONT		GetTitleFont();
		// 获得子图标题字体
		LOGFONT		GetTitleFont(int nPlotIndex);
		// 设置标题字体
		void		SetTitleFont(LOGFONT logFont);
		// 设置子图标题字体
		void		SetTitleFont(LOGFONT logFont, int nPlotIndex);
		// 分层视图显示主标题
		void		SetShowParentTitle(bool set);

		// 获得图像副标题
		TCHAR*		GetSubTitle();
		// 获得子图副标题，可用于分裂视图、分层视图、共享X轴视图
		TCHAR*		GetSubTitle(int nPlotIndex);
		// 设置图像副标题
		void		SetSubTitle(const TCHAR* title);
		// 设置子图副标题
		void		SetSubTitle(const TCHAR* title, int nPlotIndex);
		// 获得图像副标题位置
		int			GetSubTitlePosition();
		// 获得子图副标题位置
		int			GetSubTitlePosition(int nPlotIndex);
		// 设置图像副标题位置。负数：左；0：中；正数：右
		void		SetSubTitlePosition(int position);
		// 设置子图副标题位置。负数：左；0：中；正数：右
		void		SetSubTitlePosition(int position, int nPlotIndex);
		// 图像副标题是否显示
		bool		IsSubTitleShow();
		// 子图副标题是否显示
		bool		IsSubTitleShow(int nPlotIndex);
		// 设置显示图像副标题
		void		SetSubTitleShow(bool show);
		// 设置显示子图副标题
		void		SetSubTitleShow(bool show, int nPlotIndex);
		// 获得图像副标题颜色
		COLORREF	GetSubTitleColor();
		// 获得子图副标题颜色
		COLORREF	GetSubTitleColor(int nPlotIndex);
		// 设置图像副标题颜色
		void		SetSubTitleColor(COLORREF color);
		// 设置子图副标题颜色
		void		SetSubTitleColor(COLORREF color, int nPlotIndex);
		// 获得副标题字体
		LOGFONT		GetSubTitleFont();
		// 获得子图副标题字体
		LOGFONT		GetSubTitleFont(int nPlotIndex);
		// 设置副标题字体
		void		SetSubTitleFont(LOGFONT logFont);
		// 设置子图副标题字体
		void		SetSubTitleFont(LOGFONT logFont, int nPlotIndex);
		
		// 设置高亮边框颜色
		void		SetLightColor(COLORREF color);
		// 设置子图高亮边框颜色
		void		SetLightColor(COLORREF color, int nPlotIndex);
		// 设置高亮边框线宽
		void		SetLightLineSize(int nSize);
		// 设置子图高亮边框线宽
		void		SetLightLineSize(int nSize, int nPlotIndex);
		// 设置高亮边框线型
		void		SetLightLineStyle(int nStyle);
		// 设置子图高亮边框线型
		void		SetLightLineStyle(int nStyle, int nPlotIndex);

	private:
		// 内部调用函数
		void		*GetAxis(int location);
		void		*GetAxis(int location, int nPlotIndex);
		void		*GetAbsAxis(int nIndex);
		void		*GetAbsAxis(int nIndex, int nPlotIndex);


	public:
		// 增加坐标轴，坐标轴的位置location见本文件头部被注释掉的enum
		void		AddAxis(int location, int nPlotIndex=0);
		// 删除所有坐标轴
		void		DeleteAxes();
		// 删除子图所有坐标轴
		void		DeleteAxes(int nPlotIndex);
		// 删除坐标轴
		void		DeleteAxisByLocation(int location);
		// 删除子图坐标轴
		void		DeleteAxisByLocation(int location, int nPlotIndex);
		// 增加左下轴
		void		SetBLAxis(int nPlotIndex=0);
		// 设置子图Y坐标轴标题竖排，对X轴设置无效
		void		SetAxisYTitleVertical(bool vertical, int location, int nPlotIndex);
		// 设置Y坐标轴标题竖排，对X轴设置无效
		void		SetAxisYTitleVertical(bool vertical, int location);
		// 设置子图坐标轴元素同色
		void		SetAxisSameColor(bool bSame, int location, int nPlotIndex);
		// 设置坐标轴元素同色
		void		SetAxisSameColor(bool bSame, int location);
		// 获得子图坐标轴标题
		TCHAR		*GetAxisTitle(int location, int nPlotIndex);
		// 获得坐标轴标题
		TCHAR		*GetAxisTitle(int location);
		// 设置子图坐标轴标题
		void		SetAxisTitle(const TCHAR* title, int location, int nPlotIndex);
		// 设置坐标轴标题
		void		SetAxisTitle(const TCHAR* title, int location);
		// 设置子图坐标轴标题字体
		void		SetAxisTitleFont(LOGFONT logFont, int location, int nPlotIndex);
		// 设置坐标轴标题字体
		void		SetAxisTitleFont(LOGFONT logFont, int location);
		// 设置子图坐标轴标签字体
		void		SetAxisLabelFont(LOGFONT logFont, int location, int nPlotIndex);
		// 设置坐标轴标签字体
		void		SetAxisLabelFont(LOGFONT logFont, int location);
		// 设置子图坐标轴只显示两端标签
		void		SetAxisLabelAtEnd(bool bEnd, int location, int nPlotIndex);
		// 设置坐标轴只显示两端标签
		void		SetAxisLabelAtEnd(bool bEnd, int location);
		// 设置子图坐标轴两端标签内收
		void		SetAxisLabelWithdraw(bool bWithdraw, int location, int nPlotIndex);
		// 设置坐标轴两端标签内收
		void		SetAxisLabelWithdraw(bool bWithdraw, int location);
		// 设置子图坐标轴两端标签内收长度
		void		SetAxisLabelWithdrawLength(int nLen, int location, int nPlotIndex);
		// 设置坐标轴两端标签内收长度
		void		SetAxisLabelWithdrawLength(int nLen, int location);
		// 设置子图坐标轴标题位置
		void		SetAxisTitlePosition(int position, int location, int nPlotIndex);
		// 设置坐标轴标题位置
		void		SetAxisTitlePosition(int position, int location);
		// 设置子图坐标轴标题颜色
		void		SetAxisTitleColor(COLORREF cr, int location, int nPlotIndex);
		// 设置坐标轴标题颜色
		void		SetAxisTitleColor(COLORREF cr, int location);
		// 设置子图坐标轴与绘图区的间隙
		void		SetAxisGap(int gap, int location, int nPlotIndex);
		// 设置坐标轴与绘图区的间隙
		void		SetAxisGap(int gap, int location);
		// 设置所有坐标轴与绘图区的间隙
		void		SetAxesGap(int gap);
		// 设置子图坐标轴刻度线位置
		void		SetAxisTickPosition(int pos, int location, int nPlotIndex);
		// 设置坐标轴刻度线位置
		void		SetAxisTickPosition(int pos, int location);
		// 设置子图坐标轴副刻度线位置
		void		SetAxisMinorTickPosition(int pos, int location, int nPlotIndex);
		// 设置坐标轴副刻度线位置
		void		SetAxisMinorTickPosition(int pos, int location);
		// 设置子图坐标轴刻度线颜色
		void		SetAxisTickColor(COLORREF cr, int location, int nPlotIndex);
		// 设置坐标轴刻度线颜色
		void		SetAxisTickColor(COLORREF cr, int location);
		// 设置子图坐标轴副刻度线颜色
		void		SetAxisMinorTickColor(COLORREF cr, int location, int nPlotIndex);
		// 设置坐标轴副刻度线颜色
		void		SetAxisMinorTickColor(COLORREF cr, int location);
		// 设置显示主刻度
		void		SetAxisTickShow(bool show, int location);
		// 设置子图显示主刻度
		void		SetAxisTickShow(bool show, int location, int nPlotIndex);
		// 设置显示副刻度
		void		SetAxisMinorTickShow(bool show, int location);
		// 设置子图显示副刻度
		void		SetAxisMinorTickShow(bool show, int location, int nPlotIndex);
		// 设置子图时间坐标轴
		void		SetAxisToTime(bool bTime, int location, int nPlotIndex);
		// 设置时间坐标轴
		void		SetAxisToTime(bool bTime, int location);
		// 设置子图底轴时间坐标轴
		void		SetBottomAxisToTime(bool bTime, int nPlotIndex);
		// 设置底轴时间坐标轴
		void		SetBottomAxisToTime(bool bTime);
		// 设置子图时间坐标轴格式,"%Y%m%d%H%M%S",参考strftime函数或CTime类的格式化方法
		void		SetAxisTimeFormat(TCHAR *format, int location, int nPlotIndex);
		// 设置时间坐标轴格式,"%Y%m%d%H%M%S",参考strftime函数或CTime类的格式化方法
		void		SetAxisTimeFormat(TCHAR *format, int location);
		// 设置子图时间坐标轴混合模式。设置此参数后，数据只需按秒添加，可以带任意小数。加上基准时间，就是坐标轴显示的时间。
		void		SetAxisTimeMixMode(bool bMix, int location, int nPlotIndex);
		// 设置时间坐标轴混合模式。设置此参数后，数据只需按秒添加，可以带任意小数。加上基准时间，就是坐标轴显示的时间。
		void		SetAxisTimeMixMode(bool bMix, int location);
		// 设置子图时间坐标轴混合模式时，小数部分的显示格式
		void		SetAxisDecimalTimeFormat(TCHAR *format, int location, int nPlotIndex);
		// 设置时间坐标轴混合模式时，小数部分的显示格式
		void		SetAxisDecimalTimeFormat(TCHAR *format, int location);
		// 设置子图时间坐标轴混合模式时，小数部分如果为0是否不显示小数部分
		void		SetAxisOmitZeroDecimalTime(bool omit, int location, int nPlotIndex);
		// 设置时间坐标轴混合模式时，小数部分如果为0是否不显示小数部分
		void		SetAxisOmitZeroDecimalTime(bool omit, int location);
		// 设置子图时间坐标轴基准
		void		SetAxisTimeBase(TCHAR *strTime, TCHAR *strFmt, int location, int nPlotIndex);
		// 设置时间坐标轴基准
		void		SetAxisTimeBase(TCHAR *strTime, TCHAR *strFmt, int location);
		// 设置子图显示颜色棒
		void		SetAxisColorBar(bool bShow, int location, int nPlotIndex);
		// 设置显示颜色棒
		void		SetAxisColorBar(bool bShow, int location);
		// 设置子图坐标轴颜色
		void		SetAxisColor(COLORREF color, int location, int nPlotIndex);
		// 设置坐标轴颜色
		void		SetAxisColor(COLORREF color, int location);
		// 设置坐标轴是否显示刻度值
		void		SetAxisLabelShow(bool bShow, int location);
		// 设置子图坐标轴是否显示刻度值
		void		SetAxisLabelShow(bool bShow, int location, int nPlotIndex);
		// 设置子图坐标值的格式,参考printf的格式化方法
		void		SetAxisLabelFormat(TCHAR *format, int location, int nPlotIndex);
		// 设置坐标值的格式,参考printf的格式化方法
		void		SetAxisLabelFormat(TCHAR *format, int location);
		// 设置子图坐标轴刻度值颜色
		void		SetAxisLabelColor(COLORREF cr, int location, int nPlotIndex);
		// 设置坐标轴刻度值颜色
		void		SetAxisLabelColor(COLORREF cr, int location);
		// 设置子图坐标轴是否显示
		void		SetAxisShow(bool bShow, int location, int nPlotIndex);
		// 设置坐标轴是否显示
		void		SetAxisShow(bool bShow, int location);
		// 子图坐标轴是否显示
		bool		IsAxisShow(int location, int nPlotIndex);
		//坐标轴是否显示
		bool		IsAxisShow(int location);
		// 设置坐标轴紧凑模式
		void		SetAxesCompact(int nPlotIndex=0);
		// 添加子图隐藏坐标轴标签的一个数据范围
		void		AddRange4LabelHiden(double low, double high, int location, int nPlotIndex);
		// 添加隐藏坐标轴标签的一个数据范围
		void		AddRange4LabelHiden(double low, double high, int location);
		// 设置坐标轴标签替换
		void		SetManualLabel(bool bReplace, int location);
		// 设置子图坐标轴标签替换
		void		SetManualLabel(bool bReplace, int location, int nPlotIndex);
		// 添加一个替换的标签
		void		AddAlternateLabel(TCHAR *label, int location);
		// 子图添加一个替换的标签
		void		AddAlternateLabel(TCHAR *label, int location, int nPlotIndex);
		// 清空坐标轴替换标签
		void		ClrAlternateLabel(int location);
		// 清空子图坐标轴替换标签
		void		ClrAlternateLabel(int location, int nPlotIndex);
		// 设置子图横轴标签旋转90度
		void		SetXLabelRotate(bool bRot, int location, int nPlotIndex);
		// 设置横轴标签旋转90度
		void		SetXLabelRotate(bool bRot, int location);
		// 设置子图横轴标签旋转90度方向，0左旋，1右旋
		void		SetXLabelRotateDirect(int direct, int location, int nPlotIndex);
		// 设置横轴标签旋转90度方向，0左旋，1右旋
		void		SetXLabelRotateDirect(int direct, int location);
		// 设置坐标轴首标签替换
		void		SetReplaceFirstLabel(bool bReplace, int location);
		// 设置子图坐标轴首标签替换
		void		SetReplaceFirstLabel(bool bReplace, int location, int nPlotIndex);
		// 设置坐标轴首标签替换字符串
		void		SetAlternateFirstLabel(TCHAR* strLabel, int location);
		// 设置子图坐标轴首标签替换字符串
		void		SetAlternateFirstLabel(TCHAR* strLabel, int location, int nPlotIndex);
		// 设置坐标轴末标签替换
		void		SetReplaceLastLabel(bool bReplace, int location);
		// 设置子图坐标轴末标签替换
		void		SetReplaceLastLabel(bool bReplace, int location, int nPlotIndex);
		// 设置坐标轴末标签替换字符串
		void		SetAlternateLastLabel(TCHAR* strLabel, int location);
		// 设置子图坐标轴末标签替换字符串
		void		SetAlternateLastLabel(TCHAR* strLabel, int location, int nPlotIndex);
		//	设置坐标轴标签数值的变换ax+b中的a
		void		SetAxisScaleFactorA(double fA, int location);
		//	设置子图坐标轴标签数值的变换ax+b中的a
		void		SetAxisScaleFactorA(double fA, int location, int nPlotIndex);
		//	设置坐标轴标签数值的变换ax+b中的b
		void		SetAxisScaleFactorB(double fB, int location);
		//	设置子图坐标轴标签数值的变换ax+b中的b
		void		SetAxisScaleFactorB(double fB, int location, int nPlotIndex);

	public:
		// 子图自动设置X坐标轴刻度数
		void		SetXAutoTicks(bool bAuto, int nPlotIndex);
		// 自动设置X坐标轴刻度数
		void		SetXAutoTicks(bool bAuto);
		// 子图自动设置Y坐标轴刻度数
		void		SetYAutoTicks(bool bAuto, int nPlotIndex);
		// 自动设置Y坐标轴刻度数
		void		SetYAutoTicks(bool bAuto);
		// 设置子图X坐标轴刻度数
		void		SetXTickCount(int count, int nPlotIndex);
		// 设置坐标X轴刻度数
		void		SetXTickCount(int count);
		// 设置子图Y坐标轴刻度数
		void		SetYTickCount(int count, int nPlotIndex);
		// 设置坐标Y轴刻度数
		void		SetYTickCount(int count);
		// 子图自动设置X坐标轴副刻度数
		void		SetXAutoMinorTicks(bool bAuto, int nPlotIndex);
		// 自动设置X坐标轴副刻度数
		void		SetXAutoMinorTicks(bool bAuto);
		// 子图自动设置Y坐标轴副刻度数
		void		SetYAutoMinorTicks(bool bAuto, int nPlotIndex);
		// 自动设置Y坐标轴副刻度数
		void		SetYAutoMinorTicks(bool bAuto);
		// 设置子图X坐标轴副刻度数
		void		SetXMinorTickCount(int count, int nPlotIndex);
		// 设置X坐标轴副刻度数
		void		SetXMinorTickCount(int count);
		// 设置子图Y坐标轴副刻度数
		void		SetYMinorTickCount(int count, int nPlotIndex);
		// 设置Y坐标轴副刻度数
		void		SetYMinorTickCount(int count);

		// 设置Z坐标自动计算刻度数
		void		SetZAutoTicks(bool bAuto);
		// 设置Z坐标自动计算副刻度数
		void		SetZAutoMinorTicks(bool bAuto);
		// 设置Z坐标刻度数
		void		SetZTickCount(int count);
		// 设置Z坐标副刻度数
		void		SetZMinorTickCount(int count);

		// 子图X坐标范围根据间隔设置
		void		SetXRangeByInterval(bool bBy, int nPlotIndex);
		// X坐标范围根据间隔设置
		void		SetXRangeByInterval(bool bBy);
		// 子图Y坐标范围根据间隔设置
		void		SetYRangeByInterval(bool bBy, int nPlotIndex);
		// Y坐标范围根据间隔设置
		void		SetYRangeByInterval(bool bBy);
		// 子图X坐标刻度间隔
		void		SetXTicksInterval(double interval, int nPlotIndex);
		// X坐标刻度间隔
		void		SetXTicksInterval(double interval);
		// 子图Y坐标刻度间隔
		void		SetYTicksInterval(double interval, int nPlotIndex);
		// Y坐标刻度间隔
		void		SetYTicksInterval(double interval);

		// 设置子图X坐标轴浮动标记
		void		SetXFloatTicks(bool flt, int nPlotIndex);
		// 设置X坐标轴浮动标记
		void		SetXFloatTicks(bool flt);
		// 设置子图Y坐标轴浮动标记
		void		SetYFloatTicks(bool flt, int nPlotIndex);
		// 设置Y坐标轴浮动标记
		void		SetYFloatTicks(bool flt);
		// 设置子图X坐标轴成指数
		void		SetXLogarithm(bool bLog, int nPlotIndex);
		// 设置X坐标轴成指数
		void		SetXLogarithm(bool bLog);
		// 设置子图Y坐标轴成指数
		void		SetYLogarithm(bool bLog, int nPlotIndex);
		// 设置Y坐标轴成指数
		void		SetYLogarithm(bool bLog);
		// 设置子图X坐标反向绘制
		void		SetXOpposite(bool bOpposite, int nPlotIndex);
		// 设置X坐标反向绘制
		void		SetXOpposite(bool bOpposite);
		// 设置子图Y坐标反向绘制
		void		SetYOpposite(bool bOpposite, int nPlotIndex);
		// 设置Y坐标反向绘制
		void		SetYOpposite(bool bOpposite);
		// 设置子图坐标横轴间隔是某数的倍数
		void		SetXAtom(double atom, int nPlotIndex);
		// 设置坐标横轴间隔是某数的倍数
		void		SetXAtom(double atom);
		// 设置子图坐标纵轴间隔是某数的倍数
		void		SetYAtom(double atom, int nPlotIndex);
		// 设置坐标纵轴间隔是某数的倍数
		void		SetYAtom(double atom);
		// 设置子图坐标横轴起点是某数的倍数
		void		SetXAtomZero(double zero, int nPlotIndex);
		// 设置坐标横轴起点是某数的倍数
		void		SetXAtomZero(double zero);
		// 设置子图坐标纵轴起点是某数的倍数
		void		SetYAtomZero(double zero, int nPlotIndex);
		// 设置坐标纵轴起点是某数的倍数
		void		SetYAtomZero(double zero);
		// 在设置坐标范围是某数倍数情况下，子图坐标横轴分割份数
		void		SetXSegsPrefer(int segs, int nPlotIndex);
		// 在设置坐标范围是某数倍数情况下，坐标横轴分割份数
		void		SetXSegsPrefer(int segs);
		// 在设置坐标范围是某数倍数情况下，子图坐标纵轴分割份数
		void		SetYSegsPrefer(int segs, int nPlotIndex);
		// 在设置坐标范围是某数倍数情况下，坐标纵轴分割份数
		void		SetYSegsPrefer(int segs);
		// 设置子图X刻度密集显示
		void		SetXDenseTicks(bool dense, int nPlotIndex);
		// 设置X刻度密集显示
		void		SetXDenseTicks(bool dense);
		// 设置子图Y刻度密集显示
		void		SetYDenseTicks(bool dense, int nPlotIndex);
		// 设置Y刻度密集显示
		void		SetYDenseTicks(bool dense);

	public:
		// 设置坐标轴范围
		void		SetPlotRange(double xRange[2], double yRange[2]);
		void		SetPlotRange(double xl, double xu, double yl, double yu);
		void		SetXRange(double low, double high, int nPlotIndex);
		void		SetXRange(double low, double high);
		void		SetYRange(double low, double high, int nPlotIndex);
		void		SetYRange(double low, double high);
		void		ResetPlotRange(int nPlotIndex);
		void		ResetPlotRange();
		// 设置坐标轴范围自动计算
		void		SetAutoRange(bool bAuto);
		void		SetAutoRange(bool bAuto, int nPlotIndex);
		void		SetXAutoRange(bool bAuto);
		void		SetYAutoRange(bool bAuto);
		void		SetXAutoRange(bool bAuto, int nPlotIndex);
		void		SetYAutoRange(bool bAuto, int nPlotIndex);
		// 设置坐标轴范围与数据范围相同，不向两端扩展
		void		SetXExactRange(bool bExact, int nPlotIndex=0);
		void		SetYExactRange(bool bExact, int nPlotIndex=0);
		// 设置坐标轴范围尽量与数据范围相同
		void		SetXOptimalExactRange(bool bExact, int nPlotIndex=0);
		void		SetYOptimalExactRange(bool bExact, int nPlotIndex=0);
		// 设置坐标轴范围尽量向两端扩展一格
		void		SetXOptimalExtend(bool bExtend, int nPlotIndex=0);
		void		SetYOptimalExtend(bool bExtend, int nPlotIndex=0);
		// 设置坐标轴范围一致不变
		void		SetStaticRange(bool sr, int nPlotIndex=0);
		// 设置X坐标轴范围一致不变
		void		SetXStaticRange(bool sr, int nPlotIndex=0);
		// 设置Y坐标轴范围一致不变
		void		SetYStaticRange(bool sr, int nPlotIndex=0);
		
		// 设置坐标轴等长，只对kTypeXY有效
		void		SetEqualXYAxis(bool bEqual);
		// 设置坐标轴等范围，只对kTypeXY有效
		void		SetEqualXYRange(bool bEqual);
		// 设置坐标轴等比例尺，只对kTypeXY有效
		void		SetEqualXYScale(bool bEqual);
		
		// X坐标超出屏幕的点不参与计算，以优化速度
		void		SetClipXData(bool clip, int nDataIndex, int nPlotIndex = 0);
		// Y坐标超出屏幕的点不参与计算，以优化速度
		void		SetClipYData(bool clip, int nDataIndex, int nPlotIndex = 0);

		// 设置X时间轴后，对话框中X数据范围设置时减去一个初值，以避免数据过大
		void		SetXStartTime(TCHAR *strTime, TCHAR *fmt, int nPlotIndex = 0);
		// 设置Y时间轴后，对话框中Y数据范围设置时减去一个初值，以避免数据过大
		void		SetYStartTime(TCHAR *strTime, TCHAR *fmt, int nPlotIndex = 0);

	public:
		// 设置背景网格与哪一个子图绑定，用于共享X轴视图
		void		SetGridBindLayer(int nPlotIndex);
		// 检测子图的网格线
		bool		GetGridLine(bool &MajorH, bool &MajorV, bool &MinorH, bool &MinorV, int nPlotIndex);
		// 检测网格线
		bool		GetGridLine(bool &MajorH, bool &MajorV, bool &MinorH, bool &MinorV);
		// 设置子图网格线的绘制
		void		SetGridLine(bool MajorH, bool MajorV, bool MinorH, bool MinorV, int nPlotIndex);
		// 设置网格线的绘制
		void		SetGridLine(bool MajorH=true, bool MajorV=true, bool MinorH=false, bool MinorV=false);
		// 设置主网格线颜色
		void		SetMajorGridColor(COLORREF color);
		// 设置子图主网格线颜色
		void		SetMajorGridColor(COLORREF color, int nPlotIndex);
		// 设置副网格线颜色
		void		SetMinorGridColor(COLORREF color);
		// 设置子图副网格线颜色
		void		SetMinorGridColor(COLORREF color, int nPlotIndex);
		// 设置主网格线线宽
		void		SetMajorGridLineSize(int nSize);
		// 设置子图主网格线线宽
		void		SetMajorGridLineSize(int nSize, int nPlotIndex);
		// 设置副网格线线宽
		void		SetMinorGridLineSize(int nSize);
		// 设置子图副网格线线宽
		void		SetMinorGridLineSize(int nSize, int nPlotIndex);
		// 设置主网格线线型
		void		SetMajorGridLineStyle(int nStyle);
		// 设置子图主网格线线型
		void		SetMajorGridLineStyle(int nStyle, int nPlotIndex);
		// 设置副网格线线型
		void		SetMinorGridLineStyle(int nStyle);
		// 设置子图副网格线线型
		void		SetMinorGridLineStyle(int nStyle, int nPlotIndex);
		// 获取子图背景颜色
		COLORREF	GetBkgndColor(int nPlotIndex);
		// 获取背景颜色
		COLORREF	GetBkgndColor();
		// 设置子图背景颜色
		void		SetBkgndColor(COLORREF color, int nPlotIndex);
		// 设置背景颜色
		void		SetBkgndColor(COLORREF color);
		// 背景色是否渐变
		bool		IsGradientBkgnd();
		// 背景色渐变
		void		SetGradientBkgnd(bool bGrad);
		// 设置背景渐变第一色
		void		SetGradientBkgndType(int nType);
		// 设置背景渐变第一色
		void		SetGradientBkgndColor1(COLORREF cr);
		// 设置背景渐变第二色
		void		SetGradientBkgndColor2(COLORREF cr);
		// 设置数据区背景单独控制
		void		SetDataAreaPaint(bool bDA);
		// 设置数据区背景色
		void		SetDataAreaColor(COLORREF cr);
		// 设置数据区背景色渐变
		void		SetDataAreaGradient(bool bGrad);
		// 设置数据区背景色渐变方式
		void		SetDataAreaGradientType(int nType);
		// 设置数据区背景渐变第一色
		void		SetDataAreaGradientColor1(COLORREF cr);
		// 设置数据区背景渐变第二色
		void		SetDataAreaGradientColor2(COLORREF cr);
		// 设置数据区按钮效果
		void		SetDataAreaButtonView(bool button);
		// 设置背景图像
		void		SetBkgndImage(TCHAR *strImgName);
		// 设置背景图像
		void		SetBkgndImage(HBITMAP hBitmap);

	public:
		// 测试图像边框是否显示
		bool		IsEdgeShow();
		// 设置图像边框显示
		void		SetEdgeShow(bool bShow);
		// 设置分裂视图子图边框显示
		void		SetEdgeShow(bool bShow, int nPlotIndex);
		// 设置图像边框显示
		void		SetEdgeRoundConor(bool bRound);
		// 设置图像边框颜色
		void		SetEdgeColor(COLORREF color);
		// 设置图像边框宽度
		void		SetEdgeWidth(int width);

		// 设置图像左空白
		void		SetMarginLeft(int margin);
		// 设置分裂视图左空白
		void		SetMarginLeft(int margin, int nPlotIndex);
		// 设置图像右空白
		void		SetMarginRight(int margin);
		// 设置分裂视图右空白
		void		SetMarginRight(int margin, int nPlotIndex);
		// 设置图像上空白
		void		SetMarginTop(int margin);
		// 设置分裂视图上空白
		void		SetMarginTop(int margin, int nPlotIndex);
		// 设置图像下空白
		void		SetMarginBottom(int margin);
		// 设置分裂视图下空白
		void		SetMarginBottom(int margin, int nPlotIndex);

		// 设置图像左预留空白，用于最左边标签显示
		void		SetReservedMarginLeft(int margin);
		// 设置分裂视图左预留空白，用于最左边标签显示
		void		SetReservedMarginLeft(int margin, int nPlotIndex);
		// 设置图像右预留空白，用于最右边标签显示
		void		SetReservedMarginRight(int margin);
		// 设置分裂视图右预留空白，用于最右边标签显示
		void		SetReservedMarginRight(int margin, int nPlotIndex);
		// 设置图像上预留空白，用于最上边标签显示
		void		SetReservedMarginTop(int margin);
		// 设置分裂视图上预留空白，用于最上边标签显示
		void		SetReservedMarginTop(int margin, int nPlotIndex);
		// 设置图像下预留空白，用于最下边标签显示
		void		SetReservedMarginBottom(int margin);
		// 设置分裂视图下预留空白，用于最下边标签显示
		void		SetReservedMarginBottom(int margin, int nPlotIndex);
		
		// 设置数据区边框显示
		void		SetBorderShow(bool bShow);
		// 设置数据区边框颜色
		void		SetBorderColor(COLORREF color);
		// 设置数据区边框宽度
		void		SetBorderWidth(int width);

	public:
		// 检测是否使用图例
		bool		IsLegendShow(int nPlotIndex=0);
		// 设置是否使用图例
		void		SetLegendShow(bool bUse, int nPlotIndex=0);
		// 设置图例的最大行数
		void		SetLegendMaxRows(int nRows, int nPlotIndex=0);
		// 设置每行显示的图例数
		void		SetLegendMaxCols(int nCols, int nPlotIndex=0);
		// 设置图例位置
		void		SetLegendPosition(int nPos, int nPlotIndex=0);
		// 设置图例字体
		void		SetLegendFont(LOGFONT logFont, int nPlotIndex=0);
		// 设置图例字体高度
		void		SetLegendFontHeight(int nHeight, int nPlotIndex=0);
		// 设置图例显示水平，0:显示所有曲线，1:隐藏visible为false的曲线，2:隐藏visible为false的曲线和空曲线
		void		SetLegendLevel(int nLevel, int nPlotIndex=0);
		// 设置图例显示复选框，此选项只有在图例显示水平为0时才有效
		void		SetLegendCheckBox(bool bShow, int nPlotIndex=0);
		// 设置图例中显示数据标记
		void		SetLegendMarkerShow(bool bShow, int nPlotIndex=0);
		// 设置图例背景透明
		void		SetLegendTransparent(bool transparent, int nPlotIndex=0);

	public:
		// 设置是否显示图元对象
		void	SetMetaGraphShow(bool bShow, int nPlotIndex=0);
		// 获得图元对象数目
		int		GetMetaGraphCount(int nPlotIndex=0);
		// 清除所有图元对象
		void	ClearMetaGraphs(int nPlotIndex=0);
		// 清除单个图元对象
		void	ClearMetaGraph(int nIndex, int nPlotIndex=0);
		// 添加图元直线
		bool	AddMetaLine(double x1, double y1, double x2, double y2, bool bInf = false, int endAxis = 0, int nLineStyle = PS_SOLID, int nLineWidth = 1, COLORREF crLineColor = RGB(240, 0, 0), int nPlotIndex=0);
		// 添加矩形图元
		bool	AddMetaRect(double left, double top, double right, double bottom, int nLineStyle = PS_SOLID, int nLineWidth = 1, COLORREF crLineColor = RGB(240, 0, 0), bool bFill = false, COLORREF crFillColor = RGB(228, 228, 0), int nFillAlpha = 255, int nPlotIndex=0 );
		// 添加椭圆图元
		bool	AddMetaEllipse(double ctx, double cty, double a, double b, int nLineStyle = PS_SOLID, int nLineWidth = 1, COLORREF crLineColor = RGB(240, 0, 0), bool bFill = false, COLORREF crFillColor = RGB(228, 228, 0), int nFillAlpha = 255, int nPlotIndex=0 );
		// 添加正圆图元
		bool	AddMetaCircle(double ctx, double cty, double radius, bool xdir, int nLineStyle = PS_SOLID, int nLineWidth = 1, COLORREF crLineColor = RGB(240, 0, 0), bool bFill = false, COLORREF crFillColor = RGB(228, 228, 0), int nFillAlpha = 255, int nPlotIndex=0 );

	public:
		// 在分层视图和分裂视图中，设置第一层显示左坐标轴，第二层显示右坐标轴
		void		SetLRAxis();
		// 在分层视图中，设置第一层显示下坐标轴，第二层显示上坐标轴
		void		SetTBAxis();

	public:
		// 设置备注是否显示
		void		SetCommentsDraw(bool bDraw, int nPlotIndex=0);
		// 获得备注的数量
		int			GetCommentsCount(int nPlotIndex=0);
		// 根据数据值添加备注
		int			AddComment(TCHAR *comment, double x, double y, int nPlotIndex=0);
		// 设置上一个函数参数中，x,y是否是相对值。相对值的定义，就是本身值减去范围最小值
		void		SetCommentPosRelative(bool relative, int nCommentIndex, int nPlotIndex=0);
		// 设置备注的位置，用于在AddComment后修改
		void		SetCommentPos(int nCommentIndex, double x, double y, int nPlotIndex=0);
		// 是指备注边或角的位置
		void		SetCommentCornerEdgePos(int nCommentIndex, double x, double y, int nWhere, int nPlotIndex=0);
		// 清除全部备注
		void		ClearComments(int nPlotIndex=0);
		// 清除单个备注
		void		ClearComment(int nCommentIndex, int nPlotIndex=0);

	public:
		// 设置是否显示题注
		void		SetHeadernoteShow(bool bShow, int nPlotIndex=0);
		// 设置题注信息
		void		SetHeadernoteString(TCHAR *note, int nPlotIndex=0);
		// 设置题注字体
		void		SetHeadernoteFont(LOGFONT &font, int nPlotIndex=0);
		// 设置题注颜色
		void		SetHeadernoteColor(COLORREF color, int nPlotIndex=0);
		// 设置题注对齐格式
		void		SetHeadernoteAlign(int align, int nPlotIndex=0);

		// 设置是否显示尾注
		void		SetFootnoteShow(bool bShow, int nPlotIndex=0);
		// 设置尾注信息
		void		SetFootnoteString(TCHAR *note, int nPlotIndex=0);
		// 设置尾注字体
		void		SetFootnoteFont(LOGFONT &font, int nPlotIndex=0);
		// 设置尾注颜色
		void		SetFootnoteColor(COLORREF color, int nPlotIndex=0);
		// 设置尾注对齐格式
		void		SetFootnoteAlign(int align, int nPlotIndex=0);

	public:
		// 删除所有辅助图形（备注、辅助图元）
		void		ClearAllAuxiliaries(int nPlotIndex=0);
		// 删除全部对象(曲线、坐标轴、备注、辅助图元)
		void		ClearAllExceptAxes(int nPlotIndex=0);
		// 删除全部对象(曲线、坐标轴、备注、辅助图元)
		void		ClearAll(int nPlotIndex=0);
		// 设置DirectUI库修正
		void		SetDuiRepair(bool bRepair);
		// 设置图例附加Clip偏移。在某些DirectUI库中，可能认错父窗口，从而ClipCursor错位
		void		SetAdditionalCanvasOffset(long dx, long dy, int nPlotIndex=0);
		// 底层函数，获取子图的绘图区域
		RECT		GetLastClientRect(int nPlotIndex);
		// 底层函数，获取绘图区域
		RECT		GetLastClientRect();
		// 底层函数，获取子图的数据区域
		RECT		GetLastPlotRect(int nPlotIndex);
		// 底层函数，获取数据区域
		RECT		GetLastPlotRect();
		// 底层函数，获取坐标轴的范围
		void		GetLastPlotRange(double xRange[2], double yRange[2], int nPlotIndex=0);
		// 底层函数，获取数据的范围
		void		GetLastDataRange(double xRange[2], double yRange[2], int nPlotIndex=0);
		// 底层函数，根据屏幕坐标计算数据坐标
		void		ClientToData(POINT *point, double *data, int nPlotIndex=0);
		// 底层函数，根据数据坐标计算屏幕坐标
		void		DataToClient(double *data, POINT *point, int nPlotIndex=0);
		// 底层函数，设置绘图区域固定
		void		SetPlotRectFixed(bool bFixLeft, bool bFixRight, bool bFixBottom, bool bFixTop, int nPlotIndex=0);
		// 底层函数，设置固定的绘图区域
		void		SetFixedPlotRect(long nFixLeft, long nFixRight, long nFixBottom, long nFixTop, int nPlotIndex=0);
		// 底层函数，获得坐标轴大小
		SIZE		GetAxisSize(int location, int nPlotIndex=0);
		// 底层函数，设置分裂视图水平分隔条位置
		void		SetRowRatio(double ratio, int nSplitIndex, int nPlotIndex=0);
		// 底层函数，设置分裂视图竖直分隔条位置
		void		SetColRatio(double ratio, int nSplitIndex, int nPlotIndex=0);

	public:
		// 设置三维曲线的网格
		void		SetGridLine(bool MajorXY, bool MinorXY, bool MajorYZ, bool MinorYZ, bool MajorZX, bool MinorZX);
		// 设置XY屏幕主网格
		void		SetShowXYMajorGrid( bool show );
		// 设置YZ屏幕主网格
		void		SetShowYZMajorGrid( bool show );
		// 设置ZX屏幕主网格
		void		SetShowZXMajorGrid( bool show );
		// 设置XY屏幕副网格
		void		SetShowXYMinorGrid( bool show );
		// 设置YZ屏幕副网格
		void		SetShowYZMinorGrid( bool show );
		// 设置ZX屏幕副网格
		void		SetShowZXMinorGrid( bool show );
	public:
		// 设置是否拉伸三维图像以适应屏幕
		void		SetStretch( bool stretch);
		// 设置是否透视投影
		void		SetPerspective(bool perspect);
		// 设置透视投影视角
		void		SetFovy(double fovy);

		// 设置三维图像Z方向压缩因子，有时候高度小一些，图像看得更清除
		void		SetZCompressFactor(double factor);
	public:
		// 设置三维曲面图X方向控制点数
		void		SetXMeshPoints(int nSteps);
		// 设置三维曲面图Y方向控制点数
		void		SetYMeshPoints(int nSteps);
		// 设置三维曲面图显示曲面
		void		SetSurfaceShow(bool show);
		// 设置三维曲面图是否填充(不填充则显示线框)
		void		SetSurfaceFill(bool fill);
		// 设置三维曲面图显示控制点
		void		SetCtrlPointsShow(bool show);
		// 设置三维曲面图控制点尺寸
		void		SetCtrlPointsSize(GLfloat fSize);
		// 设置三维曲面图显示网格线
		void		SetSurfaceGridsShow(bool show);
		// 设置三维曲面图显示x方向网格线
		void		SetSurfaceGridsUShow(bool show);
		// 设置三维曲面图显示y方向网格线
		void		SetSurfaceGridsVShow(bool show);
		// 设置三维曲面图网格线是否通过glMap1f计算
		void		SetSurfaceGridsMapped(bool mapped);
		// 设置三维曲面图网格线宽度
		void		SetSurfaceGridsLineWidth(GLfloat fSize);

	public:
		// 保存子图数据到文件
		bool		WriteToFile(TCHAR *pathName, int nPlotIndex=0);
		// 保存子图某曲线数据到文件
		bool		WriteOneToFile(TCHAR *pathName, int nDataIndex, int nPlotIndex=0);

	public:
		// 一个用户标识
		bool		GetUserFlag();
		void		SetUserFlag(bool bFlag);
		// 一个用户指针
		void		*GetUserPointer();
		void		SetUserPointer(void *ptr);
	};

	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	// Declaration of class CChartWnd

	// 窗口类，包装了消息处理函数
	class	CChart_API	CChartWnd
	{
	public:
		// CChartWnd内部所用的数据结构
		struct	stChartWndPara;
		// 获得stChartWndPara的大小
		static	int		GetParaSize();
		// 获得内部数据的指针
		stChartWndPara *GetPara();
	protected:
		// 内部数据
		stChartWndPara *m_pPara;
		// 释放内部资源
		void	Release();
		
	public:
		CChartWnd();
		virtual	~CChartWnd();
		
	public:
		// 根据标识获得序号
		int		GetChartIndex(int nChartID);
		// 根据窗口获得序号
		int		GetChartIndex(HWND hWnd);
		// 根据CChart指针获得序号
		int		GetChartIndex(CChart *pChart);
		// 根据序号获得标识
		int		GetChartID(int nChartIndex);
		// 根据序号获取CChart类的指针，以调用其函数
		CChart	*GetChart(int nChartIndex=0);
		// 设置CChart类对象，主要用于子类化，返回值为原CChart类指针
		CChart	*SetChart(CChart *pChart, int nChartIndex=0);
		// 获得已Attach的次数
		int		GetChartCount();
		
		// 粘窗口，最基本形式，默认折线图
		// 返回值是CChart对象的唯一标识符，-1表示失败。下同
		int		Attach(HWND hWnd);
		// 粘窗口，并限制绘图区，默认折线图
		int		Attach(HWND hWnd, RECT rtClient);
		// 粘窗口，粘到对话框上, 给定控件句柄，默认折线图
		int		AttachDlg(HWND hDlg, HWND hCtrl);
		// 粘窗口，粘到对话框上，给定控件ID，默认折线图
		int		AttachDlg(HWND hDlg, UINT nCtrlID);

		// 粘窗口，同时设置绘图类型
		int		Attach(HWND hWnd, int nType);
		// 粘窗口，同时设置绘图类型，并限制绘图区
		int		Attach(HWND hWnd, RECT rtClient, int nType);
		// 粘窗口，粘到对话框上, 给定控件句柄
		int		AttachDlg(HWND hDlg, HWND hCtrl, int nType);
		// 粘窗口，粘到对话框上，给定控件ID
		int		AttachDlg(HWND hDlg, UINT nCtrlID, int nType);

		// 卸窗口, 所有函数的nChartIndex，均按照成功Attach的顺序依次为0, 1, 2, ...
		bool	Detach();
		bool	Detach(HWND hWnd);
		bool	DetachAll();
		
		// 重绘
		void	ReDraw();
		void	ReDraw(HWND hWnd);
		void	ReDraw(int nChartIndex);
		void	ReDraw(CChart *chart);
	};

	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////
	// Declaration of class MyMemDC
	
	// 内存DC类，用于某些情况下手动双缓冲绘图，和MFC中的CMemDC功能差不多
	class	CChart_API	MyMemDC
	{
	public:
		// MyMemDC内部所用的数据结构
		struct	stMyMemDCPara;
		// 获得stMyMemDCPara的大小
		static	int		GetParaSize();
		// 获得内部数据的指针
		stMyMemDCPara *GetPara();
	protected:
		// 内部数据
		stMyMemDCPara *m_pPara;
		// 释放内部资源
		void	Release();
		
	public:
		MyMemDC(HDC hDC, HBITMAP hBitmap = NULL, const RECT *lpRect = NULL);
		virtual	~MyMemDC();
	public:
		// 强制输出
		void	Update();
		// 析构时是否输出
		void	SetAutoUpdate(bool bAuto);

	public:
		// 允许用作句柄    
		operator HDC();
		// 允许用作指针    
		MyMemDC* operator->();  
		// 允许用作指针    
	    operator MyMemDC*();
	};

	///////////////////////////////////////////////////////////////////////////////////////////
	// CChart Ctrl
	// A Standard windows control, whose class name is "ChartCtrl"
	// 此注册函数一般不需要调用，因为动态库里面已经调用了
	CChart_API	ATOM	RegisterChartControl();
	CChart_API	ATOM	RegisterChartControl(TCHAR *strClsssName);

	// 请确认hWnd是一个ChartCtrl窗口
	CChart_API	CChart	*GetChart(HWND hWnd);

	// 创建一个弹出窗口
	CChart_API	HWND	CreatePopupChartWnd(HWND hWndParent, int nChartType, TCHAR *wndTitle=_TEXT(""), int x=0, int y=0, int cx=CW_USEDEFAULT, int cy=CW_USEDEFAULT);

	// 一个消息循环，用于控制台程序中和CreatePopupChartWnd配合使用。注意这个函数一般不会返回，一般放在代码的最后面
	CChart_API	int		SimpleMsgLoop();

	// 创建一个包含消息循环的弹出窗口，相当于以上两个函数打包
	CChart_API	HWND	CreatePopupChartWndWithMsgLoop(HWND hWndParent, int nChartType, TCHAR *wndTitle=_TEXT(""), int x=0, int y=0, int cx=CW_USEDEFAULT, int cy=CW_USEDEFAULT);

	// 创建一个子窗口
	CChart_API	HWND	CreateSubChartWnd(HWND hWndParent, int nChartType, TCHAR *wndTitle=_TEXT(""), int x=0, int y=0, int cx=CW_USEDEFAULT, int cy=CW_USEDEFAULT);

	///////////////////////////////////////////////////////////////////////////////////////////
	// 从类型简称获得类型代码
	CChart_API	int		GetTypeCodeFromAbbr(const TCHAR *szTypeAbbr);

	///////////////////////////////////////////////////////////////////////////////////////////
	// 实用函数

	// 用于将时间串字符转换为time_t。
	CChart_API	double StringToTime(TCHAR *str, TCHAR *fmt);
	// 读取图像文件，获得HBitmap句柄
	CChart_API	HBITMAP	GetHBitmap(TCHAR *fileName);

	///////////////////////////////////////////////////////////////////////////////////////////
	// 通用定时器函数，用多媒体定时器实现
	// 此定时器与CChart无关

	// 启动定时器
	CChart_API	bool StartTimer(UINT nPeriod, UINT nRes, DWORD dwUser,  BOOL (*pfnCallback)(DWORD));

	// 停止定时器
	CChart_API	void StopTimer();

	// 定时器是否启动
	CChart_API	bool IsTimerRunning();


	///////////////////////////////////////////////////////////////////////////////////////////
	// 全局代码锁，用于线程同步，可以和库内部部分数据读写代码互锁
	// 锁定代码
	CChart_API	void		MyLockCode();
	// 释放代码
	CChart_API	void		MyUnlockCode();
	// 设置阻塞模式，阻塞情况下线程安全
	CChart_API	void		SetBlock(bool block);

	///////////////////////////////////////////////////////////////////////////////////////////
	// 判断指针是否有效，主要是检查内部资源是否已经被释放
	// 在多线程时候使用，因为有可能一个线程已经释放资源，另一个线程还在按常规操作
	CChart_API	bool		IsValid(CChart *pChart);
	CChart_API	bool		IsValid(CChartWnd *pChartWnd);

	///////////////////////////////////////////////////////////////////////////////////////////
	// 手动初始化和移除GDIPlus，在某些场合有用
	CChart_API	void		InitGdiPlus();
	CChart_API	void		FreeGdiPlus();
	// 设置是否自动初始化GdiPlus
	CChart_API	void		SetAutoInitGdiPlus(bool bAuto);

	///////////////////////////////////////////////////////////////////////////////////////////
	// 错误信息
	CChart_API	void		ResetLastErrString();
	CChart_API	void		SetLastErrString(TCHAR *err);
	CChart_API	TCHAR*		GetLastErrString();

	///////////////////////////////////////////////////////////////////////////////////////////
	// aliases
	typedef	CChart		MyChart;
	typedef	CChartWnd	MyChartWnd; 


	///////////////////////////////////////////////////////////////////////////////////////////
	// namespace ended
}

///////////////////////////////////////////////////////////////////////////////////////////
// file ended


