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

#pragma warning(disable:4786)

#include <windows.h>
#include <tchar.h>

#include <vector>
#include <commctrl.h>
using namespace std;

namespace NsCChart{

	#define	PLOT_CLASS_NAME		_TEXT("PlotWnd_Defined_by_Yang_Guojun")

	//////////////////////////////////////////////////////////////////////////////////////////////
	// This is a templated class. It used to rely on a global vector (pvpThis) that mapped
	// every HWND back to its owning CPlotWnd instance, because the shared static window
	// procedure has no `this`. That global is gone: each CPlotWnd now installs its own
	// subclass entry (via SetWindowSubclass, keyed by a unique nPlotWndID) and the OS
	// hands `this` back as dwRefData on every callback. Window-partition drawing
	// (the same HWND attached to several CPlotWnd instances, and/or several plots within
	// one instance) is preserved because each entry carries its own owner pointer.
	//
	template<class PlotImplT>
	struct stWndProcPara
	{
		vector<PlotImplT*>	vpPlot;

		// No global hWnd->owner registry. The owning CPlotWnd installs a subclass
		// entry (id = nPlotWndID) and receives `this` as dwRefData on every call.
		static	LRESULT	CALLBACK	PlotWindowProc(HWND hWnd, UINT msg, WPARAM wParam,
		                                        LPARAM lParam, UINT_PTR uIdSubclass,
		                                        DWORD_PTR dwRefData);
		int				nPlotWndID;

		int				nCurrPlotID;
	};


	template<class PlotImplT>
	int	FindHWndByChart(HWND hWnd, stWndProcPara<PlotImplT> *para)
	{
		if(!para)return -1;
		
		for(size_t i=0; i<para->vpPlot.size(); ++i)
		{
			if(hWnd == para->vpPlot[i]->GetWnd())
			{
				return i;
			}
		}
		return -1;
	}


	template<class PlotImplT>
	class CPlotWnd
	{
	public:
		CPlotWnd();
		virtual	~CPlotWnd();
		// Public so a regression harness can call the real PlotWindowProc with the
		// exact dwRefData the OS would deliver (verifies dwRefData -> owner mapping
		// without a global registry). Behavior is unchanged for normal users.
		stWndProcPara<PlotImplT>*	GetPara();

	private:
		stWndProcPara<PlotImplT>*	m_pWndProcPara;
		void	Release();

	public:
		PlotImplT	*GetPlot(int nPlotIndex=0);
		PlotImplT	*GetPlot(HWND hWnd);
		PlotImplT	*SetPlot(PlotImplT *pPlot, int nPlotIndex=0);

		int		GetPlotCount();
		int		GetPlotIndex(int nPlotID);
		int		GetPlotIndex(HWND hWnd);
		int		GetPlotIndex(PlotImplT *pPlot);
		int		GetPlotID(int nPlotIndex);
		
		int		Attach(HWND hWnd);
		int		Attach(HWND hWnd, RECT rtClient);
		int		AttachDlg(HWND hDlg, HWND hCtrl);
		int		AttachDlg(HWND hDlg, UINT nCtrlID);

		bool	Detach();
		bool	Detach(HWND hWnd);

		void	ReDraw();
		void	ReDraw(HWND hWnd);
		void	ReDraw(int nPlotIndex);
		void	ReDraw(PlotImplT *plot);
	};

	//////////////////////////////////////////////////////////////////////////////////////////////
	//
	template<class PlotImplT>
	CPlotWnd<PlotImplT>::CPlotWnd( )
	{
		static	long nPlotWndCount=0;

		CGlobal::MyLock();

		this->m_pWndProcPara = new stWndProcPara<PlotImplT>;
		this->m_pWndProcPara->nPlotWndID = InterlockedIncrement(&nPlotWndCount) - 1;
		this->m_pWndProcPara->nCurrPlotID = 0;

		CGlobal::MyUnlock();
	}

	template<class PlotImplT>
	CPlotWnd<PlotImplT>::~CPlotWnd()
	{
		CGlobal::MyLock();

		Release();

		delete this->m_pWndProcPara;
		this->m_pWndProcPara = 0;

		CGlobal::MyUnlock();
	}

	template<class PlotImplT>
	void	CPlotWnd<PlotImplT>::Release( )
	{
		if(!this->m_pWndProcPara)return;
		while(this->m_pWndProcPara->vpPlot.size()>0)
		{
			if(this->m_pWndProcPara->vpPlot[0] && __IsValidAddress(this->m_pWndProcPara->vpPlot[0], sizeof(PlotImplT)))
			{
				delete this->m_pWndProcPara->vpPlot[0];
				this->m_pWndProcPara->vpPlot[0] = 0;
			}
			this->m_pWndProcPara->vpPlot.erase(this->m_pWndProcPara->vpPlot.begin());
		}
	}

	template<class PlotImplT>
	stWndProcPara<PlotImplT>*	CPlotWnd<PlotImplT>::GetPara()
	{
		return this->m_pWndProcPara;
	}

	template<class PlotImplT>
	PlotImplT	*CPlotWnd<PlotImplT>::GetPlot(int nPlotIndex)
	{
		if(!this->m_pWndProcPara)return 0;
		if(this->m_pWndProcPara->vpPlot.size()==0)return 0;
		if(nPlotIndex<0)nPlotIndex=0;
		if(nPlotIndex>=(int)this->m_pWndProcPara->vpPlot.size())nPlotIndex = (int)(this->m_pWndProcPara->vpPlot.size()-1);
		
		return this->m_pWndProcPara->vpPlot[nPlotIndex];
	}

	template<class PlotImplT>
	PlotImplT	*CPlotWnd<PlotImplT>::GetPlot(HWND hWnd)
	{
		if(!this->m_pWndProcPara)return 0;
		if(this->m_pWndProcPara->vpPlot.size()==0)return 0;
		if(!hWnd)return 0;

		int nPlotIndex = FindHWndByChart(hWnd, this->m_pWndProcPara);
		if(nPlotIndex<0)return 0;
		return this->m_pWndProcPara->vpPlot[nPlotIndex];
	}

	template<class PlotImplT>
	PlotImplT	*CPlotWnd<PlotImplT>::SetPlot(PlotImplT *pPlot, int nPlotIndex)
	{
		if(!this->m_pWndProcPara || !pPlot)return 0;
		if(nPlotIndex<0 || nPlotIndex>=(int)this->m_pWndProcPara->vpPlot.size())return 0;
		
		PlotImplT *oldPlot = this->m_pWndProcPara->vpPlot[nPlotIndex];
		pPlot->SetWnd(oldPlot->GetWnd());
		this->m_pWndProcPara->vpPlot[nPlotIndex] = pPlot;
		return oldPlot;
	}

	template<class PlotImplT>
	int		CPlotWnd<PlotImplT>::GetPlotCount()
	{
		return (int)this->m_pWndProcPara->vpPlot.size();
	}

	template<class PlotImplT>
	int		CPlotWnd<PlotImplT>::GetPlotIndex(int nPlotID)
	{
		for(size_t i=0; i<this->m_pWndProcPara->vpPlot.size(); ++i)
		{
			if(this->m_pWndProcPara->vpPlot[i]->GetPlotID() == nPlotID)
				return (int)i;
		}
		return -1;
	}

	template<class PlotImplT>
	int		CPlotWnd<PlotImplT>::GetPlotIndex(HWND hWnd)
	{
		for(size_t i=0; i<this->m_pWndProcPara->vpPlot.size(); ++i)
		{
			if(this->m_pWndProcPara->vpPlot[i]->GetWnd() == hWnd)
				return (int)i;
		}
		return -1;
	}

	template<class PlotImplT>
	int		CPlotWnd<PlotImplT>::GetPlotIndex(PlotImplT *pPlot)
	{
		for(size_t i=0; i<this->m_pWndProcPara->vpPlot.size(); ++i)
		{
			if(this->m_pWndProcPara->vpPlot[i] == pPlot)
				return (int)i;
		}
		return -1;
	}

	template<class PlotImplT>
	int		CPlotWnd<PlotImplT>::GetPlotID(int nPlotIndex)
	{
		if(nPlotIndex<0 || nPlotIndex>=(int)this->m_pWndProcPara->vpPlot.size())return -1;
		return this->m_pWndProcPara->vpPlot[nPlotIndex]->GetPlotID();
	}

	template<class PlotImplT>
	LRESULT	CALLBACK	stWndProcPara<PlotImplT>::PlotWindowProc(HWND hWnd, UINT msg, WPARAM wParam,
	                                                        LPARAM lParam, UINT_PTR uIdSubclass,
	                                                        DWORD_PTR dwRefData)
	{
		// The OS hands us `this` (the owning stWndProcPara) directly via dwRefData,
		// so no global hWnd->owner registry is needed. Each CPlotWnd installs its own
		// subclass entry (id = nPlotWndID); for window-partition drawing the same hWnd
		// may carry several entries (one per instance and/or several plots within one
		// instance), and each entry is dispatched here.
		stWndProcPara *pT = (stWndProcPara *)dwRefData;
		if(!pT) return DefSubclassProc(hWnd, msg, wParam, lParam);

		int i;
		PAINTSTRUCT ps;
		HDC hDC;

		switch(msg)
		{
		case WM_PAINT:
			hDC = BeginPaint(hWnd, &ps);

			for(i=0; i<(int)pT->vpPlot.size(); ++i)
			{
				if(pT->vpPlot[i]->GetWnd() != hWnd)continue;

				pT->vpPlot[i]->SetWnd(hWnd);
				if(!pT->vpPlot[i]->IsRectConfined())
				{
					pT->vpPlot[i]->OnDraw(hWnd);
				}
				else
				{
					pT->vpPlot[i]->OnDraw(hWnd, pT->vpPlot[i]->GetConfineRect());
				}
			}

			EndPaint(hWnd, &ps);

			// ALWAYS forward to the next subclass entry (and ultimately the
			// original window proc). With window-partition drawing the same hWnd
			// carries several CPlotWnd entries; if we returned here without
			// forwarding, the other entries would never see the message. The
			// only thing gated by m_bContinuePaint is the continuous-repaint
			// InvalidateRect (animation loop).
			if(CGlobal::m_bContinuePaint)
				InvalidateRect(hWnd, NULL, TRUE);
			return DefSubclassProc(hWnd, msg, wParam, lParam);
		case WM_LBUTTONDOWN:
		case WM_LBUTTONUP:
		case WM_LBUTTONDBLCLK:
		case WM_MOUSEMOVE:
		case WM_MOUSELEAVE:
		case 0x020A://WM_MOUSEWHEEL:
		case WM_CONTEXTMENU:
		case WM_KEYDOWN:
			for(i=0; i<(int)pT->vpPlot.size(); ++i)
			{
				if(pT->vpPlot[i]->GetWnd() != hWnd)continue;
				if(!pT->vpPlot[i]->IsReact())continue;
				pT->vpPlot[i]->Interactive(hWnd, msg, wParam, lParam);
			}
			// Forward unconditionally (see WM_PAINT note): every co-installed
			// CPlotWnd entry must get its chance to react.
			return DefSubclassProc(hWnd, msg, wParam, lParam);
		case WM_ERASEBKGND:
			// Forward unconditionally. When a plot is rect-confined (the typical
			// window-partition case), the default proc erases the whole window
			// background once, which clears every partition's area before the
			// per-entry WM_PAINT draws into it. Returning 0 here would suppress
			// the erase for later entries sharing this hWnd.
			return DefSubclassProc(hWnd, msg, wParam, lParam);
		case WM_DESTROY:
			RemoveWindowSubclass(hWnd, PlotWindowProc, uIdSubclass);
			return DefSubclassProc(hWnd, msg, wParam, lParam);

		default:
			return DefSubclassProc(hWnd, msg, wParam, lParam);
		}
		return 0;
	}


	template<class PlotImplT>
	int	CPlotWnd<PlotImplT>::Attach(HWND hWnd)
	{
		if(!IsWindow(hWnd))
		{
			return -1;
		}
		
		if(!this->m_pWndProcPara)
			return -1;

		////////////////////////////////////////////////////

		PlotImplT *plot;
		plot = new PlotImplT;
		
		// Ensure comctl32 (which provides SetWindowSubclass / DefSubclassProc) is loaded.
		static bool s_comctl_inited = false;
		if(!s_comctl_inited)
		{
			InitCommonControls();
			s_comctl_inited = true;
		}

		// Install (or refresh) OUR subclass entry for this hWnd, keyed by this instance's
		// unique id. SetWindowSubclass is idempotent per (hWnd, proc, id), so re-attaching
		// the same hWnd to the same CPlotWnd merely updates dwRefData; attaching the same
		// hWnd to a different CPlotWnd adds a second entry on the chain (window-partition
		// drawing across instances). comctl32 owns the bookkeeping, so there is no global
		// table and no manual original-wndproc save/restore.
		SetWindowSubclass(hWnd, stWndProcPara<PlotImplT>::PlotWindowProc,
		                  (UINT_PTR)this->m_pWndProcPara->nPlotWndID,
		                  (DWORD_PTR)this->m_pWndProcPara);

		plot->SetPlotID(this->m_pWndProcPara->nCurrPlotID);
		plot->SetWnd(hWnd);
		this->m_pWndProcPara->vpPlot.push_back(plot);

		this->m_pWndProcPara->nCurrPlotID++;
		
		return (this->m_pWndProcPara->nCurrPlotID - 1);
	}

	template<class PlotImplT>
	int		CPlotWnd<PlotImplT>::Attach(HWND hWnd, RECT rtClient)
	{
		int chartID = Attach(hWnd);
		if(chartID>=0)
		{
			this->m_pWndProcPara->vpPlot.back()->SetRectConfined(true);
			this->m_pWndProcPara->vpPlot.back()->SetConfineRect(rtClient);
			return chartID;
		}
		else
		{
			return -1;
		}
	}

	template<class PlotImplT>
	int		CPlotWnd<PlotImplT>::AttachDlg(HWND hDlg, HWND hCtrl)
	{
		if(!IsWindow(hCtrl))
			return false;
		
		RECT rtWCtrl, rtWParent;
		GetWindowRect(hCtrl, &rtWCtrl);
		GetWindowRect(hDlg, &rtWParent);
		
		POINT point = {rtWCtrl.left, rtWCtrl.top};
		ScreenToClient(hDlg, &point);
		
		RECT rtCtrlClient;  
		GetClientRect(hCtrl, &rtCtrlClient);  
		OffsetRect(&rtCtrlClient, point.x, point.y);  
		
		int ret = Attach(hDlg, rtCtrlClient); 
		if(ret>=0)
		{
			GetPlot((int)this->m_pWndProcPara->vpPlot.size()-1)->SetBkgndColor(GetSysColor(COLOR_3DFACE));
			GetPlot((int)this->m_pWndProcPara->vpPlot.size()-1)->SetEdgeShow(true);
		}
		return ret;
	}

	template<class PlotImplT>
	int		CPlotWnd<PlotImplT>::AttachDlg(HWND hDlg, UINT nCtrlID)
	{
		HWND hCtrl = GetDlgItem(hDlg, nCtrlID);
		if(!hCtrl)
			return -1;
		return AttachDlg(hDlg, hCtrl);
	}

	template<class PlotImplT>
	bool	CPlotWnd<PlotImplT>::Detach()
	{
		if(this->m_pWndProcPara)
		{
			// Remove OUR subclass entry from every distinct hWnd we attached. comctl32
			// restores the original window procedure automatically. Because removal is
			// per (hWnd, id), a hWnd shared with another CPlotWnd instance keeps working.
			for(size_t i=0; i<this->m_pWndProcPara->vpPlot.size(); ++i)
			{
				HWND h = this->m_pWndProcPara->vpPlot[i]->GetWnd();
				if(IsWindow(h))
				{
					RemoveWindowSubclass(h, stWndProcPara<PlotImplT>::PlotWindowProc,
					                    (UINT_PTR)this->m_pWndProcPara->nPlotWndID);
				}
			}

			while(this->m_pWndProcPara->vpPlot.size()>0)
			{
				if(this->m_pWndProcPara->vpPlot[0] && __IsValidAddress(this->m_pWndProcPara->vpPlot[0], sizeof(PlotImplT)))
				{
					delete this->m_pWndProcPara->vpPlot[0];
					this->m_pWndProcPara->vpPlot[0]=0;
				}
				this->m_pWndProcPara->vpPlot.erase(this->m_pWndProcPara->vpPlot.begin());
			}
		}
		return true;
	}

	template<class PlotImplT>
	bool	CPlotWnd<PlotImplT>::Detach(HWND hWnd)
	{
		if(FindHWndByChart(hWnd, this->m_pWndProcPara)==-1)return false;
		
		if(!IsWindow(hWnd))return true;
		
		RemoveWindowSubclass(hWnd, stWndProcPara<PlotImplT>::PlotWindowProc,
		                     (UINT_PTR)this->m_pWndProcPara->nPlotWndID);

		for(int i=(int)this->m_pWndProcPara->vpPlot.size()-1; i>=0; i--)
		{
			if(hWnd == this->m_pWndProcPara->vpPlot[i]->GetWnd())
			{
				delete this->m_pWndProcPara->vpPlot[i];
				this->m_pWndProcPara->vpPlot.erase(this->m_pWndProcPara->vpPlot.begin()+i);
			}
		}
		return true;
	}

	template<class PlotImplT>
	void	CPlotWnd<PlotImplT>::ReDraw()
	{
		CGlobal::MyLock();
		for(size_t i=0; i<this->m_pWndProcPara->vpPlot.size(); ++i)
		{
			ReDraw((int)i);
		}
		CGlobal::MyUnlock();
	}

	template<class PlotImplT>
	void	CPlotWnd<PlotImplT>::ReDraw(HWND hWnd)
	{
		if(!IsWindow(hWnd))return;

		CGlobal::MyLock();
		for(size_t i=0; i<this->m_pWndProcPara->vpPlot.size(); ++i)
		{
			PlotImplT *plot = this->m_pWndProcPara->vpPlot[i];
			if(!plot || !IsWindow(plot->GetWnd()))continue;

			if(plot->GetWnd() == hWnd)
			{
				plot->OptionalDraw();
			}
		}
		CGlobal::MyUnlock();
	}

	template<class PlotImplT>
	void	CPlotWnd<PlotImplT>::ReDraw(int nPlotIndex)
	{
		if(nPlotIndex<0 || nPlotIndex>=(int)this->m_pWndProcPara->vpPlot.size())return;
		
		PlotImplT *plot = this->m_pWndProcPara->vpPlot[nPlotIndex];
		if(!plot || !IsWindow(plot->GetWnd()))return;

		CGlobal::MyLock();
		plot->OptionalDraw();
		CGlobal::MyUnlock();
	}

	template<class PlotImplT>
	void	CPlotWnd<PlotImplT>::ReDraw(PlotImplT *plot)
	{
		if(!plot || !IsWindow(plot->GetWnd()))return;

		CGlobal::MyLock();
		for(size_t i=0; i<this->m_pWndProcPara->vpPlot.size(); ++i)
		{
			if(plot == this->m_pWndProcPara->vpPlot[i])
			{
				plot->OptionalDraw();
			}
		}
		CGlobal::MyUnlock();
	}

//////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////
//
}
