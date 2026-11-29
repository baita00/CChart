// Contour.h: interface for the CContour class.
//
// CContour implements Contour plot algorithm descrided in 
//		IMPLEMENTATION OF
//		AN IMPROVED CONTOUR
//		PLOTTING ALGORITHM
//		BY 
//
//		MICHAEL JOSEPH ARAMINI 
//
//		B.S., Stevens Institute of Technology, 1980 
// See http://www.ultranet.com/~aramini/thesis.html
//
// Ported to C++ by Jonathan de Halleux.
//
// Using CContour :
//
// CContour is not directly usable. The user has to 
//	1. derive the function ExportLine that is 
//		supposed to draw/store the segment of the contour
//	2. Set the function draw contour of. (using  SetFieldFn
//		The function must be declared as follows
//		double (*myF)(double x , double y);
//
//	History:
//		31-07-2002: 
//			- A lot of contribution from Chenggang Zhou (better strip compressions, merging, area, weight),
//			- Got rid of ugly MFC lists for STL.
//      20-09-2009
//          - Change the plane to stl by Yang Guojun
//////////////////////////////////////////////////////////////////////

#ifndef __CONTOUR_H_122333444455555__
#define __CONTOUR_H_122333444455555__

#include "ContourPlanes.h"
#include <map> //[FIX C2] crossing registry

Declare_Namespace_CChart

// A structure used internally by CContour
struct CFnStr
{
	double m_dFnVal;
	short m_sLeftLen;
	short m_sRightLen;
	short m_sTopLen;
	short m_sBotLen;
};

class CContour : public CContourPlanes<CContour>
{
public:
	CContour();
	virtual ~CContour();

	DECLARE_SETTING_FUNCS(CContour);
	DECLARE_MYSERIAL(CContour);

public:
	// Initialize memory. Called in Generate
	virtual void InitMemory();
	// Clean work arrays
	virtual void CleanMemory();

protected:
	// Generates contour
	// Before calling this functions you must
	//	1. derive the function ExportLine that is 
	//		supposed to draw/store the segment of the contour
	//	2. Set the function draw contour of. (using  SetFieldFno
	//		The function must be declared as follows
	//		double (*myF)(double x , double y);
	virtual void Generate();

public:
	virtual	double	*GetMapRange() = 0;
	virtual	bool	IsAutoMapRange() = 0;
	virtual	void	SetAutoMapRange(bool bAuto) = 0;
	virtual	bool	IsMapRangeSet() = 0;
	virtual	void	SetMapRangeSet(bool bSet) = 0;
	void	OptimalMapRange(double minv, double maxv, double *range, bool &bExp);
	virtual void	CalcMapRange(double &minv, double &maxv, double &mino, double &max) = 0;

public:
	// Set the dimension of the primary grid
	void	SetFirstGrid(int iCol, int iRow);
	// Set the dimension of the base grid
	void	SetSecondaryGrid(int iCol, int iRow);
	// Set the region [left, right, bottom,top] to generate contour 
	void	SetLimits(double pLimits[4]);
	
	// Sets the pointer to the F(x,y) funtion
	void	SetFieldFcn(double (*_pFieldFcn) (double, double, void *), void *pPara);
	void	SetFieldPara(void *pPara);
	double	(*GetFieldFcn( ))( double, double, void * );
	void	*GetFieldPara();
	
	int		GetNContour(){return this->m_nContourLines;}
	void	SetNContour(int n){this->m_nContourLines = n;}//SetPlanes(n);}

	// Retrieve dimension of grids, contouring region and isocurve
	int GetColFir() const
	{
		return this->m_iColFir;
	};
	int GetRowFir() const
	{
		return this->m_iRowFir;
	};
	int GetColSec() const
	{
		return this->m_iColSec;
	};
	int GetRowSec() const
	{
		return this->m_iRowSec;
	};
	void GetLimits(double pLimits[4]);

	// For an indexed point i on the sec. grid, returns x(i)
	double GetXi(int i) const
	{
		return this->m_pLimits[0] +	i %	(this->m_iColSec + 1) * (this->m_pLimits[1] - this->m_pLimits[0]) / (double) (this->m_iColSec);
	};
	// For an indexed point i on the fir. grid, returns y(i)
	double GetYi(int i) const
	{
		//ASSERT(i >= 0);
		return this->m_pLimits[2] + i /	(this->m_iColSec + 1) * (this->m_pLimits[3] - this->m_pLimits[2]) / (double) (this->m_iRowSec);
	};
	static void f4min(int *n, double x[2], double *y);
	static void f4max(int *n, double x[2], double *y);

protected:
	double m_pLimits[4];						// left, right, bottom, top
	int m_iColFir;								// primary	grid, number of columns
	int m_iRowFir;								// primary	grid, number of rows
	int m_iColSec;								// secondary grid, number of columns
	int m_iRowSec;								// secondary grid, number of rows
	double (*m_pFieldFcn)(double x, double y, void *pPara); // pointer to F(x,y) function
	void	*m_pFieldPara;

	// Protected function
	virtual void ExportLine(int iPlane, int x1, int y1, int x2, int y2) = 0; // plots a line from (x1,y1) to (x2,y2)

	// Work functions and variables
	double m_dDx;
	double m_dDy;
	bool m_bGridPrecomputed; //[FIX H8d] true when m_pGridCache was filled for the current generation
	double *m_pGridCache; //[FIX H8d] batch field values [(m_iColSec+1)*(m_iRowSec+1)], indexing [y*cols+x]
	CFnStr** m_ppFnData;	// pointer to mesh parts
	CFnStr* FnctData(int i, int j)
	{
		return (this->m_ppFnData[i] + j);
	};
	double Field(int x, int y);	 /* evaluate funct if we must,	*/
	//[FIX H8d] one-shot batch field precompute hook; return true when pCache[y*cols+x] was fully
	//filled with F(m_pLimits[0]+x*m_dDx, m_pLimits[2]+y*m_dDy); base class: not supported
	virtual bool PrecomputeFieldGrid(double *pCache, int cols, int rows){return false;}
	void Cntr1(int x1, int x2, int y1, int y2);
	void Pass2(int x1, int x2, int y1, int y2);	  /* draws the contour lines */
	//[FIX C1] shared cell-entry guard + midpoint-subdivision test (were duplicated
	//in both Cntr1 and Pass2); bLazyField mirrors Cntr1 (Field(), caching) vs Pass2
	//(direct read of the cached value)
	bool CellOK(int x1, int x2, int y1, int y2);
	bool SubdivTest(int x1, int x2, int y1, int y2,
		double f11, double f12, double f21, double f22,
		int &x3, int &y3, bool bLazyField);
	//[FIX C2] exact crossing-point registry (Q1): Pass2 records the true float
	//crossing (linear interpolation along the walked cell edge) for every exported
	//vertex, keyed per plane by the snapped node index the strips carry. Consumers
	//refine strip vertices from this table instead of nearest-node positions.
	struct CCrossPt { double x, y; int nA, nB; };
	std::vector<std::map<int, std::vector<CCrossPt> > > m_vCrossPts;
	void RecordCross(int iPlane, int nNode, double x, double y, int nA, int nB);
	// refine one snapped strip vertex; dDirX/Y = local strip direction, used to
	// pick the crossing whose edge is perpendicular to it; returns false when no
	// entry exists (caller falls back to GetXi/GetYi)
	bool GetCrossPt(int iPlane, int nNode, double dDirX, double dDirY, double &x, double &y);

public:
	static	thread_local CContour	*m_pThisContour;
};

Declare_Namespace_End

#endif
