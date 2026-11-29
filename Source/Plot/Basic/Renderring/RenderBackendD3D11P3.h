/*============================================================================*/
/*                      P3 D3D11 render backend (internal)                     */
/*  Internal header: NOT part of the exported / installed public API.          */
/*  P3 adds GDI+ antialias line, solid ellipse, linear gradient and a          */
/*  DirectWrite/GDI text-metric alignment bridge. No class layout or vtable    */
/*  change; every failure returns false so the original GDI path remains.      */
/*============================================================================*/
#pragma once
#include <windows.h>
#include "../CChartNameSpace.h"

Declare_Namespace_CChart

bool RBD3D11P3Available();
void RBD3D11P3Shutdown();

/* [FIX RB-R1] device-lost recovery instrumentation (internal only). */
int  RBD3D11P3GetDeviceRebuilds();
void RBD3D11P3SimulateDeviceLoss();
/* [FIX RB-R2] shared-device singleton identity (internal only). */
void *RBD3D11P3DevicePtr();

int  RBD3D11P3GetCalls();
void RBD3D11P3ResetCalls();

/* Consumed GDI+ antialias line calls (solid style only). */
bool RBD3D11P3DrawAALine(HDC hDC, long x1, long y1, long x2, long y2, int width, COLORREF cr);

/* Consumed GDI+ solid-ellipse calls used for point markers. */
bool RBD3D11P3FillEllipse(HDC hDC, POINT point, int a, int b, COLORREF color);

/* [DX-FULLSWAP-P1] RECT-based solid ellipse (EraseEllipse) reusing psEllipse. */
bool RBD3D11P3FillEllipseRect(HDC hDC, const RECT &rect, COLORREF color);

/* [DX-FULLSWAP-P1b] SDF rounded rectangle: fill and stroke. */
bool RBD3D11P3FillRoundRect(HDC hDC, float x, float y, float w, float h,
                            float radius, COLORREF color);
bool RBD3D11P3DrawRoundRect(HDC hDC, float x, float y, float w, float h,
                            float radius, float lineWidth, COLORREF color);

/* [DX-FULLSWAP-P3-decl] 1:1 bitmap blit via D3D11 point-sampled texture.
   Returns false on any failure so the caller keeps GDI BitBlt(SRCCOPY). */
bool RBD3D11P3BlitBitmap(HDC hDC, int x, int y, HBITMAP hbm);

/* [DX-P5A-decl] hatch/pattern HRGN fill, strictly equivalent to GDI
   FillRgn for R2_COPYPEN using the native brush tile and brush origin. */
bool RBD3D11P3FillRegionBrush(HDC hDC, HRGN hRgn, HBRUSH hBrush);

/* [DX-P5B-decl] HALFTONE-equivalent stretched SRCCOPY for memory DC bitmaps. */
bool RBD3D11P3StretchBitmapHalftone(HDC hDC, int x, int y, int w, int h,
                                    HBITMAP hbm, int sw, int sh);

/* [DX-P4F-decl] D3D11 elliptical sector (internal, opt-in only). Angles are
   degrees clockwise from +x with y down; false means keep native GDI Pie. */
bool RBD3D11P3FillPie(HDC hDC, const RECT &rect, double startDeg,
                      double sweepDeg, COLORREF color);

/* Consumed two-colour GDI/GDI+ gradient rectangles (L2R/T2B/diagonals). */
bool RBD3D11P3GradientRect(HDC hDC, const RECT &rect, int type, COLORREF cr1, COLORREF cr2);

/* DirectWrite raw measurement. P3 text remains GDI-rasterised; this helper only
   provides the metric bridge. */
bool RBD3D11P3MeasureText(HDC hDC, const LOGFONT *logFont, const TCHAR *text, SIZE *size);

/* Returns true when DirectWrite metrics are close enough to GDI metrics.
   The aligned output is the original GDI size: layout never drifts. */
bool RBD3D11P3MeasureTextAligned(HDC hDC, const LOGFONT *logFont, const TCHAR *text,
                                  const SIZE &gdiSize, SIZE *alignedSize);

Declare_Namespace_End
