// TGraphics.h: interface for the CTGraphics class.
// 本源码由C++技术网（http://www.cjjjs.com）提供
// 源码由国外作者编写，C++技术网主动推广使用，降低技术门槛
// 如有版权问题，C++技术网概不负责，仅作为学习交流使用，请勿商用
//////////////////////////////////////////////////////////////////////

#if !defined(TGRAPHICS_H)
#define TGRAPHICS_H



class CTGraphics  
{
public:
	CTGraphics();
	virtual ~CTGraphics();

public:
	// CTGraphics class interface
	void DrawLine(HDC hDC, int x1, int y1, int x2, int y2, COLORREF color);
	void DrawPolyline(HDC hDC, POINT* points, int numberPoints, COLORREF color);
	void DrawPolygon(HDC hDC, POINT* points, int numberPoints, COLORREF color);
	void DrawEllipse(HDC hDC, int x1, int y1, int x2, int y2, COLORREF color);
	void DrawArc(HDC hDC, int x1, int y1, int x2, int y2, float startAngle, float endAngle, COLORREF color);
	void DrawPie(HDC hDC, int x1, int y1, int x2, int y2, float startAngle, float endAngle, COLORREF color);
	void DrawChord(HDC hDC, int x1, int y1, int x2, int y2, float startAngle, float endAngle, COLORREF color);
	void DrawRoundRect(HDC hDC, int x1, int y1, int x2, int y2, int width, int height, COLORREF color);
	void DrawBezier(HDC hDC, POINT* points, int numPoints, COLORREF color);

};

#endif // !defined(TGRAPHICS_H)