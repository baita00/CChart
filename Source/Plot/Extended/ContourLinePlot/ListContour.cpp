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

/* ############################################################################################################################## */

// ListContour.cpp: implementation of the CListContour class.
//
//////////////////////////////////////////////////////////////////////

//#include "stdafx.h"
#pragma warning(disable:4786)
#include "ListContour.h"
#include <math.h>
#include <fstream>
#include <iomanip>
#include "../../Basic/MyString.h"
#include "../../Basic/Global.h"

using namespace NsCChart;

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CListContour::CListContour()
: CContour()
{
}

CListContour::~CListContour()
{
	CleanMemory();
}

void	CListContour::CopySettings(const CListContour *src)
{
	CContour::CopySettings(src);
	CopyStripLists(src); //[FIX Q5] deduplicated: one shared H3 deep-copy helper
}

void	CListContour::CopyAll(const CListContour *src)
{
	CContour::CopyAll(src);
	CopyStripLists(src); //[FIX Q5] deduplicated: one shared H3 deep-copy helper
}

//[FIX Q5] shared deep copy of the strip lists (was duplicated inline in CopySettings/CopyAll)
void	CListContour::CopyStripLists(const CListContour *src)
{
	//[FIX H3] deep copy strips: shallow copy shares CLineStrip* -> double-free/use-after-free
	CleanMemory();
	m_vStripLists.resize(src->m_vStripLists.size());
	{
		CLineStripList::const_iterator posSrc;
		size_t iPlane;
		for(iPlane=0; iPlane<src->m_vStripLists.size(); ++iPlane)
		{
			for(posSrc=src->m_vStripLists[iPlane].begin(); posSrc!=src->m_vStripLists[iPlane].end(); ++posSrc)
			{
				CLineStrip *pNewStrip = new CLineStrip(*(*posSrc));
				m_vStripLists[iPlane].push_back(pNewStrip);
			}
		}
	}
}

void CListContour::Generate()
{
	// generate line strips
	CContour::Generate();//函数内部调用了InitMemory(),根据虚函数关系，会调用CListContour::InitMemory();
	// compact strips
	CompactStrips();
}

void CListContour::InitMemory()
{
	CleanMemory();
	CContour::InitMemory();
	m_vStripLists.resize(GetNPlanes());
	m_vStripEnds.resize(GetNPlanes()); //[FIX Q4] per-plane endpoint buckets
// [FIX Q5] removed a dead commented-out legacy block (old InitMemory variants)
}

void CListContour::CleanMemory()
{
	CContour::CleanMemory();
	
	CLineStripList::iterator pos;
	CLineStrip* pStrip;
	UINT i;

	// reseting lists
	//ASSERT(m_vStripLists.size() == GetNPlanes());
	//for (i=0;i<GetNPlanes();++i)
	for (i=0;i<m_vStripLists.size();++i)
	{
		for (pos=m_vStripLists[i].begin(); pos!=m_vStripLists[i].end();pos++)
		{
			pStrip=(*pos);
			//ASSERT(pStrip);
			pStrip->clear();
			delete pStrip;
		}
		m_vStripLists[i].clear();
	}
	// new adding
	m_vStripLists.clear();
	//[FIX Q4] endpoint buckets hold strip pointers -> must not outlive the strips
	m_vStripEnds.clear();
	m_nStripSeq = 0;
}

//[FIX Q4] endpoint bucket maintenance (see ListContour.h)
void CListContour::BucketAdd(CStripEndBuckets &mapEnds, UINT idx, CLineStrip* pStrip, bool bFront, unsigned int nSeq)
{
	StripEndRef r;
	r.pStrip = pStrip; r.bFront = bFront; r.nSeq = nSeq;
	mapEnds[idx].push_back(r);
}

void CListContour::BucketRemove(CStripEndBuckets &mapEnds, UINT idx, CLineStrip* pStrip, bool bFront)
{
	CStripEndBuckets::iterator it = mapEnds.find(idx);
	if(it == mapEnds.end())return;
	std::vector<StripEndRef> &v = it->second;
	for(size_t k=0; k<v.size(); ++k)
	{
		if(v[k].pStrip == pStrip && v[k].bFront == bFront)
		{
			v.erase(v.begin() + k);
			break;
		}
	}
	if(v.empty())mapEnds.erase(it);
}

//[FIX C2] Q1: strip vertices carry exact crossing coordinates when the crossing
//registry has them; falls back to nearest-node positions (legacy behaviour).
bool CListContour::GetPreciseStripPoints(UINT iPlane, CLineStrip *pStrip, std::vector<std::pair<double,double> > &out)
{
	out.clear();
	if (pStrip == NULL || pStrip->empty())
		return false;
	if (iPlane >= m_vStripLists.size() || iPlane >= m_vCrossPts.size())
		return false;
	out.reserve(pStrip->size());
	CLineStrip::iterator itn;
	int nPrev = -1;
	for (CLineStrip::iterator it = pStrip->begin(); it != pStrip->end(); ++it)
	{
		int n = (int) (*it);
		itn = it;
		++itn;
		int nNext = (itn != pStrip->end()) ? (int) (*itn) : -1;
		double dDirX, dDirY;
		if (nPrev >= 0 && nNext >= 0)
		{
			dDirX = GetXi(nNext) - GetXi(nPrev);
			dDirY = GetYi(nNext) - GetYi(nPrev);
		}
		else if (nPrev >= 0)
		{
			dDirX = GetXi(n) - GetXi(nPrev);
			dDirY = GetYi(n) - GetYi(nPrev);
		}
		else if (nNext >= 0)
		{
			dDirX = GetXi(nNext) - GetXi(n);
			dDirY = GetYi(nNext) - GetYi(n);
		}
		else
		{
			dDirX = 1.0; dDirY = 0.0;
		}
		double x, y;
		if (GetCrossPt((int) iPlane, n, dDirX, dDirY, x, y))
			out.push_back(std::make_pair(x, y));
		else
			out.push_back(std::make_pair(GetXi(n), GetYi(n)));
		nPrev = n;
	}
	return true;
}

void CListContour::ExportLine(int iPlane,int x1, int y1, int x2, int y2)
{
	//ASSERT(iPlane>=0);
	//ASSERT(iPlane<GetNPlanes());
	
	// check that the two points are not at the beginning or end of the  some line strip
	UINT i1=y1*(m_iColSec+1)+x1;
	UINT i2=y2*(m_iColSec+1)+x2;
	if(iPlane < 0 || iPlane >= (int)m_vStripEnds.size())return; //[FIX Q4] defensive guard
	
	CLineStrip* pStrip;
	
	CLineStripList::iterator pos;
	//[FIX Q4] O(1) endpoint-bucket match replaces the O(S) scan over all strips.
	//Candidates = strips having i1/i2 at their front/back, tried in descending
	//creation order (== m_vStripLists order, which is built by insert-at-begin);
	//per-strip condition order (i1front, i1back, i2front, i2back) is unchanged,
	//so the produced strip lists are bit-identical to the old linear scan.
	bool added=false;
	{
		std::vector<StripEndRef> cands;
		CStripEndBuckets::iterator itE;
		itE = m_vStripEnds[iPlane].find(i1);
		if(itE != m_vStripEnds[iPlane].end())cands.insert(cands.end(), itE->second.begin(), itE->second.end());
		itE = m_vStripEnds[iPlane].find(i2);
		if(itE != m_vStripEnds[iPlane].end())cands.insert(cands.end(), itE->second.begin(), itE->second.end());
		// sort by descending creation seq (small n -> insertion sort), dedup by pointer
		for(size_t a=1; a<cands.size(); ++a)
		{
			StripEndRef r = cands[a];
			size_t b = a;
			while(b > 0 && cands[b-1].nSeq < r.nSeq){ cands[b] = cands[b-1]; --b; }
			cands[b] = r;
		}
		size_t nc = 0;
		for(size_t a=0; a<cands.size(); ++a)
		{
			bool bDup=false;
			for(size_t b=0; b<nc; ++b)if(cands[b].pStrip==cands[a].pStrip){ bDup=true; break; }
			if(!bDup)cands[nc++] = cands[a];
		}
		cands.resize(nc);
		for(size_t a=0; a<cands.size() && !added; ++a)
		{
			pStrip=cands[a].pStrip;
			// check if points are appendable to this strip
			if (i1==pStrip->front())
			{
				pStrip->insert(pStrip->begin(),i2);
				BucketRemove(m_vStripEnds[iPlane],i1,pStrip,true);
				BucketAdd(m_vStripEnds[iPlane],i2,pStrip,true,cands[a].nSeq);
				added=true;
			}
			else if (i1==pStrip->back())
			{
				pStrip->insert(pStrip->end(),i2);
				BucketRemove(m_vStripEnds[iPlane],i1,pStrip,false);
				BucketAdd(m_vStripEnds[iPlane],i2,pStrip,false,cands[a].nSeq);
				added=true;
			}
			else if (i2==pStrip->front())
			{
				pStrip->insert(pStrip->begin(),i1);
				BucketRemove(m_vStripEnds[iPlane],i2,pStrip,true);
				BucketAdd(m_vStripEnds[iPlane],i1,pStrip,true,cands[a].nSeq);
				added=true;
			}
			else if (i2==pStrip->back())
			{
				pStrip->insert(pStrip->end(),i1);
				BucketRemove(m_vStripEnds[iPlane],i2,pStrip,false);
				BucketAdd(m_vStripEnds[iPlane],i1,pStrip,false,cands[a].nSeq);
				added=true;
			}
		}
	}	// segment was not part of any line strip, creating new one
	//[FIX Q4] register the new strip's endpoints in the buckets
	if(!added)
	{
		pStrip=new CLineStrip;
		pStrip->insert(pStrip->begin(),i1);
		pStrip->insert(pStrip->end(),i2);
		m_vStripLists[iPlane].insert(m_vStripLists[iPlane].begin(),pStrip);
		++m_nStripSeq;
		BucketAdd(m_vStripEnds[iPlane],i1,pStrip,true,m_nStripSeq);
		BucketAdd(m_vStripEnds[iPlane],i2,pStrip,false,m_nStripSeq);
	}
}

bool CListContour::ForceMerge(CLineStrip* pStrip1, CLineStrip* pStrip2) 
{
	
	CLineStrip::iterator pos;
	CLineStrip::reverse_iterator rpos;
	
	if (pStrip2->empty())
		return false;
	
	double x[4], y[4], weldDist;
	int index;
	index = pStrip1->front();
	x[0] = GetXi(index);
	y[0] = GetYi(index);
	index = pStrip1->back();
	x[1] = GetXi(index);
	y[1] = GetYi(index);
	index = pStrip2->front();
	x[2] = GetXi(index);
	y[2] = GetYi(index);
	index = pStrip2->back();
	x[3] = GetXi(index);
	y[3] = GetYi(index);
	
	weldDist = 10*(m_dDx*m_dDx+m_dDy*m_dDy);
	
	if ((x[1]-x[2])*(x[1]-x[2])+(y[1]-y[2])*(y[1]-y[2])< weldDist)
    {
		for (pos=pStrip2->begin(); pos!=pStrip2->end();pos++)
		{
			index=(*pos);
			if(pos == pStrip2->begin())continue; //[FIX Q5] drop the welded duplicate endpoint (pStrip2 front ~ pStrip1 back)
			//ASSERT(index>=0);
			pStrip1->insert(pStrip1->end(),index);
		}
		pStrip2->clear();
		return true;
    }
	
	if ((x[3]-x[0])*(x[3]-x[0])+(y[3]-y[0])*(y[3]-y[0])< weldDist)
    {
		for (rpos=pStrip2->rbegin(); rpos!=pStrip2->rend();rpos++)
		{
			index=(*rpos);
			if(rpos == pStrip2->rbegin())continue; //[FIX Q5] drop the welded duplicate endpoint (pStrip2 back ~ pStrip1 front)
			//ASSERT(index>=0);
			pStrip1->insert(pStrip1->begin(),index);
		}
		pStrip2->clear();
		return true;
    }
	
	if ((x[1]-x[3])*(x[1]-x[3])+(y[1]-y[3])*(y[1]-y[3])< weldDist)
    {
		for (rpos=pStrip2->rbegin(); rpos!=pStrip2->rend();rpos++)
		{
			index=(*rpos);
			if(rpos == pStrip2->rbegin())continue; //[FIX Q5] drop the welded duplicate endpoint (pStrip2 back ~ pStrip1 back)
			//ASSERT(index>=0);
			pStrip1->insert(pStrip1->end(),index);
		}
		pStrip2->clear();
		return true;
    }

	if ((x[0]-x[2])*(x[0]-x[2])+(y[0]-y[2])*(y[0]-y[2])< weldDist)
    {
		for (pos=pStrip2->begin(); pos!=pStrip2->end();pos++)
		{
			index=(*pos);
			if(pos == pStrip2->begin())continue; //[FIX Q5] drop the welded duplicate endpoint (pStrip2 front ~ pStrip1 front)
			//ASSERT(index>=0);
			pStrip1->insert(pStrip1->begin(),index);
		}
		pStrip2->clear();
		return true;
    }

	return false;
}

bool CListContour::MergeStrips(CLineStrip* pStrip1, CLineStrip* pStrip2)
{
	CLineStrip::iterator pos;
	CLineStrip::reverse_iterator rpos;
	if (pStrip2->empty())
	{
		CGlobal::SetLastError(_TEXT("The line strip is empty."));
		return false;
	}
	
	int index;

	// debugging stuff
	if (pStrip2->front()==pStrip1->front())
    {
		// retreiving first element
		pStrip2->pop_front();
		// adding the rest to strip1
		for (pos=pStrip2->begin(); pos!=pStrip2->end();pos++)
		{
			index=(*pos);
			//ASSERT(index>=0);
			pStrip1->insert(pStrip1->begin(),index);
		}
		pStrip2->clear();
		return true;
    }
	
	if (pStrip2->front()==pStrip1->back())
    {
		pStrip2->pop_front();
		// adding the rest to strip1
		for (pos=pStrip2->begin(); pos!=pStrip2->end();pos++)
		{
			index=(*pos);
			//ASSERT(index>=0);
			pStrip1->insert(pStrip1->end(),index);
		}
		pStrip2->clear();
		return true;
    }
	
	if (pStrip2->back()==pStrip1->front())
    {
		pStrip2->pop_back();
		// adding the rest to strip1
		for (rpos=pStrip2->rbegin(); rpos!=pStrip2->rend();rpos++)
		{
			index=(*rpos);
			//ASSERT(index>=0);
			pStrip1->insert(pStrip1->begin(),index);
		}
		pStrip2->clear();
		return true;
    }
	
	if (pStrip2->back()==pStrip1->back())
    {
		pStrip2->pop_back();
		// adding the rest to strip1
		for (rpos=pStrip2->rbegin(); rpos!=pStrip2->rend();rpos++)
		{
			index=(*rpos);
			//ASSERT(index>=0);
			pStrip1->insert(pStrip1->end(),index);
		}
		pStrip2->clear();
		return true;
    }
	
	return false;
}

void CListContour::CompactStrips()
{
	CLineStrip* pStrip;
	CLineStrip* pStripBase;
	UINT i;
	CLineStripList::iterator pos,pos2;
	CLineStripList newList;
	bool again, changed;	
	
	const double weldDist = 10*(m_dDx*m_dDx+m_dDy*m_dDy);

//	int a=GetNPlanes();
//	int b=(int)m_vStripLists.size();
	//ASSERT(m_vStripLists.size() == GetNPlanes());
	for (i=0;i<GetNPlanes();++i)
	{
		again=true;
		while(again)
		{
			// REPEAT COMPACT PROCESS UNTILL LAST PROCESS MAKES NO CHANGE
			
			again=false;
			// building compacted list
			//ASSERT(newList.empty());
			//[FIX Q4] local endpoint buckets give O(1) MergeStrips candidate lookup
			//(replaces the O(newList) scan). Candidates = strips already in newList
			//whose front/back equals pStrip's front/back, tried in descending
			//insertion seq (== newList order, built by insert-at-begin) -> identical
			//merge decisions to the linear scan, bit-identical output.
			CStripEndBuckets mapEnds;
			unsigned int nSeq = 0;
			for (pos=m_vStripLists[i].begin(); pos!=m_vStripLists[i].end();pos++)
			{
				pStrip=(*pos);
				std::vector<StripEndRef> cands;
				CStripEndBuckets::iterator itE;
				itE = mapEnds.find(pStrip->front());
				if(itE != mapEnds.end())cands.insert(cands.end(), itE->second.begin(), itE->second.end());
				itE = mapEnds.find(pStrip->back());
				if(itE != mapEnds.end())cands.insert(cands.end(), itE->second.begin(), itE->second.end());
				for(size_t a=1; a<cands.size(); ++a)
				{
					StripEndRef r = cands[a];
					size_t b = a;
					while(b > 0 && cands[b-1].nSeq < r.nSeq){ cands[b] = cands[b-1]; --b; }
					cands[b] = r;
				}
				size_t nc = 0;
				for(size_t a=0; a<cands.size(); ++a)
				{
					bool bDup=false;
					for(size_t b=0; b<nc; ++b)if(cands[b].pStrip==cands[a].pStrip){ bDup=true; break; }
					if(!bDup)cands[nc++] = cands[a];
				}
				cands.resize(nc);
				for(size_t a=0; a<cands.size(); ++a)
				{
					pStripBase=cands[a].pStrip;
					UINT oldF = pStripBase->front();
					UINT oldB = pStripBase->back();
					changed=MergeStrips(pStripBase,pStrip);
					if (changed)
					{
						again=true;
						BucketRemove(mapEnds,oldF,pStripBase,true);
						BucketRemove(mapEnds,oldB,pStripBase,false);
						BucketAdd(mapEnds,pStripBase->front(),pStripBase,true,cands[a].nSeq);
						BucketAdd(mapEnds,pStripBase->back(),pStripBase,false,cands[a].nSeq);
					}
					if (pStrip->empty())
						break;
				}
				if (pStrip->empty())
					delete pStrip;
				else
				{
					++nSeq;
					newList.insert(newList.begin(),pStrip);
					BucketAdd(mapEnds,pStrip->front(),pStrip,true,nSeq);
					BucketAdd(mapEnds,pStrip->back(),pStrip,false,nSeq);
				}
			}			// deleting old list
			m_vStripLists[i].clear();
			// Copying all
			for (pos2=newList.begin(); pos2 != newList.end(); pos2++)
			{
				pStrip=(*pos2);
				CLineStrip::iterator pos1 = pStrip->begin(),pos3;
				while (pos1 != pStrip->end()) 
				{
					pos3 = pos1; 
					pos3++;
					if(pos3 == pStrip->end())break;//Adding this line to avoid error in high version vc
					if ( (*pos1) == (*pos3))
						pStrip->erase(pos3);
					else 
						pos1++;
				}
				
				//if (!(pStrip->front()==pStrip->back() && pStrip->size()==2))
				if (pStrip->size()!=1) 	
					m_vStripLists[i].insert(m_vStripLists[i].begin(),pStrip );
				else 
					delete pStrip;
			}
			// emptying temp list
			newList.clear();
			
		} // OF WHILE(AGAIN) (LAST COMPACT PROCESS MADE NO CHANGES)
		
	
		if (m_vStripLists[i].empty())
			continue;
		///////////////////////////////////////////////////////////////////////
		// compact more
		int Nstrip,j,index,count;

		Nstrip = (int)m_vStripLists[i].size(); 
		std::vector<bool> closed(Nstrip);
		double x,y;

		// First let's find the open and closed lists in m_vStripLists
		for(pos2 = m_vStripLists[i].begin(), j=0, count=0; pos2 != m_vStripLists[i].end(); ++pos2, ++j) 
		{
			pStrip = (*pos2);

			// is it open ?
			if (pStrip->front() != pStrip->back()) 
			{
				index = pStrip->front();
				x = GetXi(index); y = GetYi(index);
				index = pStrip->back();
				x -= GetXi(index); y -= GetYi(index);
				
				// is it "almost closed" ?
				if ( x*x+y*y < weldDist)
					closed[j] = true; 
				else 
				{ 
					closed[j] = false; 
					// updating not closed counter...
					count ++; 
				}
			} 
			else 
				closed[j] = true;
		}
		
		// is there any open strip ?
		if (count > 1) 
		{ 
			// Merge the open strips into NewList
			pos = m_vStripLists[i].begin();
			for(j=0;j<Nstrip;++j) 
			{
				if (closed[j] == false ) 
				{
					pStrip = (*pos);
					newList.insert(newList.begin(),pStrip);	
					pos = m_vStripLists[i].erase(pos);
				}
				else 
					pos ++;
			}
			
			// are they open strips to process ?
			while(newList.size()>1) 
			{
				pStripBase = newList.front();
				
				// merge the rest to pStripBase
				again = true;
				while (again) 
				{
					again = false;
					pos = newList.begin(); 
					for(pos++; pos!=newList.end();) 
					{
						pStrip = (*pos);
						changed = ForceMerge(pStripBase,pStrip);
						if (changed) 
						{ 
							again = true;
							delete pStrip;
							pos = newList.erase(pos);
						} 
						else 
							pos ++;
					}		      
				} // while(again)
				
				index = pStripBase->front();
				x = GetXi(index); y = GetYi(index);
				index = pStripBase->back();
				x -= GetXi(index); y -= GetYi(index);
				
				// if pStripBase is closed or not
				if (x*x+y*y < weldDist) 
				{
					m_vStripLists[i].insert(m_vStripLists[i].begin(),pStripBase);
					newList.pop_front();
				} 
				else 
				{			
					if (OnBoundary(pStripBase)) 
					{
						//TRACE(_T("# open strip ends on boundary, continue.\n"));
						m_vStripLists[i].insert(m_vStripLists[i].begin(),pStripBase);
						newList.pop_front();
					} 
					else 
					{
						_TRACE(_T("unpaird open strip at 1!\n"));
						CGlobal::SetLastError(_TEXT("unpaird open strip at 1!"));
						//exit(0);
						//MessageBox(NULL, _T("unpaird open strip at 1!"), _T("Error"), MB_OK);
						{ //[FIX H5][FIX Q3] free the strips still held by newList, then isolate the
							//fault to this plane only (was: return, which aborted every remaining plane)
							CLineStripList::iterator posDel;
							for(posDel=newList.begin(); posDel!=newList.end(); ++posDel)delete *posDel;
							newList.clear();
							continue;
						}
						//break;
					}
				}
			} // while(newList.size()>1);


			if (newList.size() ==1) 
			{
				pStripBase = newList.front();
				if (OnBoundary(pStripBase)) 
				{
					_TRACE(_T("# open strip ends on boundary, continue.\n"));
					m_vStripLists[i].insert(m_vStripLists[i].begin(),pStripBase);
					newList.pop_front();
				} 
				else 
				{
					_TRACE(_T("unpaird open strip at 2!\n"));
					CGlobal::SetLastError(_TEXT("unpaird open strip at 2!"));
					DumpPlane(i);
					//MessageBox(NULL, _T("unpaird open strip at 2!"), _T("Error"), MB_OK);
					//exit(0);
					{ //[FIX H5][FIX Q3] free the strips still held by newList, then isolate the
						//fault to this plane only (was: return, which aborted every remaining plane)
						CLineStripList::iterator posDel;
						for(posDel=newList.begin(); posDel!=newList.end(); ++posDel)delete *posDel;
						newList.clear();
						continue;
					}
					//break;
				}
			}
			
			newList.clear();
			
		} 
		else if (count == 1) 
		{
			pos = m_vStripLists[i].begin();
			for(j=0;j<Nstrip;++j) 
			{
				if (closed[j] == false ) 
				{
					pStripBase = (*pos);
					break;
				}
				pos ++;
			}
			if (OnBoundary(pStripBase)) 
			{
				_TRACE(_T("# open strip ends on boundary, continue.\n"));
			} 
			else 
			{
				_TRACE(_T("unpaird open strip at 3!\n"));
				CGlobal::SetLastError(_TEXT("unpaird open strip at 3!"));
				DumpPlane(i);
				//MessageBox(NULL, _T("unpaird open strip at 3!"), _T("Error"), MB_OK);
				//exit(0);
				continue; //[FIX Q3] isolate the fault to this plane (was: return, aborting every remaining plane)
				//break;
			}
		}

		//////////////////////////////////////////////////////////////////////////////////////////////////
	}
}


bool CListContour::OnBoundary(CLineStrip* pStrip) 
{
	bool e1,e2;

	//[FIX M5] tolerance compare: exact == fails on right/top boundary due to rounding
	double epsX = 1e-9*fabs(m_pLimits[1]-m_pLimits[0]) + 1e-12;
	double epsY = 1e-9*fabs(m_pLimits[3]-m_pLimits[2]) + 1e-12;
	int index = pStrip->front();
	double x = GetXi(index), y = GetYi(index);
	if (fabs(x-m_pLimits[0])<=epsX || fabs(x-m_pLimits[1])<=epsX || 
		fabs(y-m_pLimits[2])<=epsY || fabs(y-m_pLimits[3])<=epsY)
		e1 = true;
	else 
		e1 = false;
	
	index = pStrip->back();
	x = GetXi(index); y = GetYi(index);
	if (fabs(x-m_pLimits[0])<=epsX || fabs(x-m_pLimits[1])<=epsX || 
		fabs(y-m_pLimits[2])<=epsY || fabs(y-m_pLimits[3])<=epsY)
		e2 = true;
	else 
		e2 = false;
	
	return (e1 && e2);
}

void CListContour::DumpPlane(UINT iPlane) const
{
	CLineStripList::const_iterator pos;
	UINT i;
	CLineStrip* pStrip;
	
	//ASSERT(iPlane<GetNPlanes());
	//TRACE(_T("Level : %d"),GetPlane(iPlane));
	
	//TRACE(_T("Number of strips : %d\r\n"),m_vStripLists[iPlane].size());
	//TRACE(_T("i np start end xstart ystart xend yend\r\n"));
	for (pos = m_vStripLists[iPlane].begin(), i=0; pos != m_vStripLists[iPlane].end(); pos++, ++i)
	{
		pStrip=*pos;
		//ASSERT(pStrip);
		//TRACE(_T("%d %d %d %d %g %g %g %g\r\n"),i,pStrip->size(),pStrip->front(),pStrip->back(),
			//GetXi(pStrip->front()),GetYi(pStrip->front()),
			//GetXi(pStrip->back()),GetYi(pStrip->back()) );
	}
}

double CListContour::Area(CLineStrip* Line) 
{
	// if Line is not closed, return 0;
	
	double Ar = 0, x, y, x0,y0,x1, y1;
	int index;
	
	CLineStrip::iterator pos;
	pos = Line->begin();
	index = (*pos);
	x0 = x =  GetXi(index);
	y0 = y =  GetYi(index);
	
	pos ++;
	
	for(;pos!=Line->end();pos++) 
	{
		index = (*pos);  
		x1 = GetXi(index);
		y1 = GetYi(index);
		// Ar += (x1-x)*(y1+y);
		Ar += (y1-y)*(x1+x)-(x1-x)*(y1+y);
		x = x1;
		y = y1;  
		
	}
	
	
	//Ar += (x0-x)*(y0+y);
	Ar += (y0-y)*(x0+x)-(x0-x)*(y0+y);
	// if not closed curve, return 0;
	if ((x0-x)*(x0-x) + (y0-y)*(y0-y)>20*(m_dDx*m_dDx+m_dDy*m_dDy)) 
	{
		Ar = 0;
		//TRACE(_T("# open curve!\n"));
	}
	//else   Ar /= -2;
	else Ar/=4;
	// result is \int ydex/2 alone the implicit direction.
	return Ar;
}

double CListContour:: EdgeWeight(CLineStrip* pLine, double R) 
{
	CLineStrip::iterator pos;
	int count = 0,index;
	double x,y;
	for(pos = pLine->begin(); pos!=pLine->end(); pos++) 
	{
		index = (*pos);
		x = GetXi(index); 
		y = GetYi(index);
		if (fabs(x) > R || fabs(y) > R) 
			count ++;
	}
	return (double)count/pLine->size();
}

bool CListContour::PrintContour(char *fname) 
{
	tofstream file(fname);

	if (!file) 
	{ 
		_TRACE(_T("cannot open output file.\n")); 
		CGlobal::SetLastError(_TEXT("cannot open output file."));
		return false; 
	}

	file << std::setprecision(10);
	
	UINT i, index;
	CLineStrip* pStrip;
	CLineStrip::iterator pos2;
	CLineStripList::iterator pos;
	
	for(i=0;i<GetNPlanes();++i) {
		for(pos = m_vStripLists[i].begin();pos!=m_vStripLists[i].end();pos++) 
		{
			pStrip = (*pos);
			//[FIX Q1b] export exact crossing coordinates when the crossing registry
			//has them; strips without registry entries (e.g. copied lists from an
			//archive without regeneration) fall back to nearest-node positions
			//(legacy behaviour, identical output).
			std::vector<std::pair<double,double> > vPts;
			if (GetPreciseStripPoints(i, pStrip, vPts))
			{
				for (size_t k = 0; k < vPts.size(); ++k)
					file << vPts[k].first <<"\t"<< vPts[k].second <<"\n";
			}
			else
			{
				for(pos2 = pStrip->begin();pos2!=pStrip->end();pos2++) 
				{
					index = (*pos2);
					file << GetXi(index)<<"\t"<<GetYi(index)<<"\n";
				}
			}
			file<<"\n";
		}
	}
	file.close();
	return true;
	
}
