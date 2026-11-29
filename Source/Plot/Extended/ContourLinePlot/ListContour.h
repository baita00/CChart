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

// ListContour.h: interface for the CListContour class.
//
//////////////////////////////////////////////////////////////////////

#ifndef __LISTCOUNTOUR_H_122333444455555__
#define __LISTCOUNTOUR_H_122333444455555__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#pragma warning(disable:4786)

#include "Contour.h"
#include <list>
#include <vector>
#include <unordered_map> //[FIX Q4] endpoint buckets
#include <tchar.h>

#include "../../Basic/CChartNameSpace.h"

Declare_Namespace_CChart

// a list of point index referring to the secondary grid
// Let i the index of a point,
typedef std::list<UINT> CLineStrip;
typedef std::list<CLineStrip*> CLineStripList;
typedef std::vector<CLineStripList> CLineStripListVector;


//Declare_Namespace_CChart
class CListContour : public CContour
{
public:
	CListContour();
	virtual ~CListContour();

	DECLARE_SETTING_FUNCS(CListContour);

	// retreiving list of line strip for the i-th contour
	CLineStripList* GetLines(UINT iPlane)
	{
		//ASSERT(iPlane < GetNPlanes());
		return &this->m_vStripLists[iPlane];
	};
public:
	int		GetLineCounts(){return (int)this->m_vStripLists.size();}
	//[FIX C2] Q1: refine strip vertices into exact crossing coordinates when
	//the crossing registry has them; falls back to nearest-node positions
	bool GetPreciseStripPoints(UINT iPlane, CLineStrip *pStrip, std::vector<std::pair<double,double> > &out);
	void	ResetLines(){CleanMemory();}

protected:
	// Initializing memory
	virtual void InitMemory();
	// Cleaning memory and line strips
	virtual void CleanMemory();
public:
	// Generate contour strips
	virtual void Generate();

	// Adding segment to line strips
	// See CContour::ExportLine for further details
	void ExportLine(int iPlane, int x1, int y1, int x2, int y2);

	// Basic algorithm to concatanate line strip. [FIX Q4] endpoint buckets give O(1) merge candidate lookup.
	void CompactStrips();
	/// debuggin
	void DumpPlane(UINT iPlane) const;

	// Area given by this function can be positive or negative depending on the winding direction of the contour.
	double Area(CLineStrip* Line);

	double EdgeWeight(CLineStrip* pLine, double R);
	bool PrintContour(char* fname);
	double GetValue(double x, double y)
	{
		return CContour::m_pFieldFcn(x, y, this->m_pFieldPara);
	};
protected:
	//[FIX Q5] shared deep copy of the strip lists (used by CopySettings/CopyAll)
	void CopyStripLists(const CListContour *src);

	// Merges pStrip1 with pStrip2 if they have a common end point
	bool MergeStrips(CLineStrip* pStrip1, CLineStrip* pStrip2);
	// Merges the two strips with a welding threshold.
	bool ForceMerge(CLineStrip* pStrip1, CLineStrip* pStrip2);
	// returns true if contour is touching boundary
	bool OnBoundary(CLineStrip* pStrip);

protected:
	// array of line strips
	CLineStripListVector m_vStripLists;

	//[FIX Q4] endpoint-index -> strip-end buckets give O(1) strip matching in
	//ExportLine (accumulation) and CompactStrips (exact-endpoint merging).
	//bFront selects the strip's front/back end; nSeq is the strip's creation
	//sequence: strip lists are built by insert-at-begin, so list order ==
	//descending nSeq, which keeps candidate order identical to the linear scan
	//this replaces (bit-identical output).
	struct StripEndRef { CLineStrip* pStrip; bool bFront; unsigned int nSeq; };
	typedef std::unordered_map<UINT, std::vector<StripEndRef> > CStripEndBuckets;
	// per-plane buckets for the ExportLine accumulation phase (reset in CleanMemory);
	//[FIX Q4] one bucket set per plane: planes are processed in an interleaved
	//loop inside Cntr1/Pass2 and several levels can cross the same grid edge,
	//so a shared index-keyed bucket would let a segment attach to another
	//plane's strip (cross-plane contamination).
	std::vector<CStripEndBuckets> m_vStripEnds;
	unsigned int m_nStripSeq;

	//[FIX Q4] bucket maintenance helpers
	void BucketAdd(CStripEndBuckets &mapEnds, UINT idx, CLineStrip* pStrip, bool bFront, unsigned int nSeq);
	void BucketRemove(CStripEndBuckets &mapEnds, UINT idx, CLineStrip* pStrip, bool bFront);
};

Declare_Namespace_End

#endif
