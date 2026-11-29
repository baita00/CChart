/*============================================================================*/
/*                    Step 1 frame-composite buffer (internal)                 */
/*  Draws a whole chart frame into ONE offscreen 32bpp DIB, then blits it to    */
/*  the real HDC in a single pass. GDI and D3D11 primitives stay on the SAME   */
/*  offscreen DC so draw order (z-order) is preserved exactly.                 */
/*  Opt-in only: default OFF, and only active for the D3D11 backend.           */
/*  ABI: internal header, free functions + a by-value RAII object; no export,  */
/*  no class layout, no vtable, no archive slot change.                        */
/*============================================================================*/
#pragma once
#include <windows.h>
#include "../CChartNameSpace.h"

Declare_Namespace_CChart

/* Process-level opt-in. Default false. Zero layout impact. */
void  RBFrameSetEnabled(bool bEnable);
bool  RBFrameGetEnabled();

/* Instrumentation: frames actually composited and blit results. */
int   RBFrameGetComposites();
int   RBFrameGetBlits();
int   RBFrameGetPresents();	/* [FIX S3-1] */
void  RBFrameResetCounters();

/* RAII frame composite. Constructed in CChart::OnDraw(HDC,RECT).
   GetDrawDC() returns the offscreen DC when active, else the caller's hDC.
   Destructor blits the offscreen DIB back to the caller's hDC once. */
class CRenderFrameComposite
{
public:
	CRenderFrameComposite(HDC hTarget, const RECT &rect);
	~CRenderFrameComposite();
	HDC GetDrawDC() const { return m_hDraw ? m_hDraw : m_hTarget; }
	bool IsActive() const { return m_bActive; }
private:
	CRenderFrameComposite(const CRenderFrameComposite&);
	CRenderFrameComposite& operator=(const CRenderFrameComposite&);
	HDC      m_hTarget;
	HDC      m_hMem;
	HDC      m_hDraw;
	HBITMAP  m_hBmp;
	HBITMAP  m_hOld;
	void    *m_pBits;	/* [FIX S3-1] Step1 DIB bits, valid only while active */
	RECT     m_rect;
	bool     m_bActive;
};

Declare_Namespace_End
