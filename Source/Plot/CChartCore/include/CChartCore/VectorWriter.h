#ifndef CCHART_CORE_VECTORWRITER_H
#define CCHART_CORE_VECTORWRITER_H

/* P3 - Core-side vector export that consumes the P2 display list directly.
 *
 * The legacy CChart::ExportSVG/ExportPDF records GDI into an EMF and parses
 * the record stream.  That path is Windows-only and lossy (bitmap records are
 * skipped, text relies on EMR_EXTTEXTOUTW internals).  Here the Core already
 * owns a platform-neutral DrawCommand stream, so it can emit vector markup
 * directly - no HDC, no EMF, no OS dependency.  A platform shell writes the
 * returned string to a file (or a memory stream / HTTP response / ...).
 *
 * Output format is kept structurally compatible with the legacy emitter:
 *   SVG: <?xml ...?><svg ...><rect white background/> ... </svg>
 *   PDF: %PDF-1.4 ... %%EOF with the same page/font object layout.
 *
 * Pure C++ std::string in/out.  No FILE*, no Windows header.
 */
#include "DrawCommand.h"
#include <string>

namespace NsCChart { namespace Core {

struct CcVectorStats
{
    int rects;      /* filled + outline rect elements (excl. background) */
    int lines;      /* line elements                                      */
    int ellipses;   /* ellipse elements                                   */
    int clears;     /* Clear commands consumed (become the white ground)  */
    CcVectorStats() : rects(0), lines(0), ellipses(0), clears(0) {}
};

class VectorWriter
{
public:
    /* Emit SVG/PDF markup for a recorded command stream.  Returns false only
     * on invalid input (null width/height).  Stats describe the last call. */
    static bool WriteSVG(const std::vector<DrawCommand> &cmds,
                         int width, int height, std::string &out);
    static bool WritePDF(const std::vector<DrawCommand> &cmds,
                         int width, int height, std::string &out);

    static const CcVectorStats &LastStats() { return ms_stats; }

private:
    static CcVectorStats ms_stats;
    static std::string ColorHex(const CcColor &c);
};

}} /* namespace NsCChart::Core */

#endif /* CCHART_CORE_VECTORWRITER_H */
