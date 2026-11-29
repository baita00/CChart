/*============================================================================*/
/*  VectorExport.h - dependency-free EMF -> SVG / PDF export (internal)        */
/*                                                                            */
/*  CChart::OnDraw() can render into an EMF DC when double buffering is off;   */
/*  the resulting enhanced metafile contains vector GDI records (lines,        */
/*  polylines, rectangles, text).  This module parses those records and emits  */
/*  SVG or a minimal PDF.  No third-party library, no new class layout.        */
/*============================================================================*/
#ifndef VECTOR_EXPORT_H
#define VECTOR_EXPORT_H

#include <windows.h>

namespace NsCChart
{
    /* Record the chart into an in-memory EMF and write SVG / PDF.
       The caller supplies a draw callback so this module never depends on
       CChart itself.  Returns true on success. */
    typedef bool (*VEDrawFn)(HDC hDC, const RECT &rect, void *user);

    bool VEWriteSVG(TCHAR *fileName, int width, int height, VEDrawFn draw, void *user);
    bool VEWritePDF(TCHAR *fileName, int width, int height, VEDrawFn draw, void *user);

    /* Instrumentation (internal, harness-only). */
    int  VERecordCount();        /* vector records in the last export */
    int  VEBitmapCount();        /* bitmap records in the last export */
    void VEResetCounters();
}

#endif /* VECTOR_EXPORT_H */
