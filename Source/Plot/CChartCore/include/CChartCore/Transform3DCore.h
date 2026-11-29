#ifndef CCHART_CORE_TRANSFORM3D_H
#define CCHART_CORE_TRANSFORM3D_H

/* Platform-neutral 3D vertex math for CChartCore (P4).
 *
 * This is a line-for-line numerical mirror of the shipped D3D11 path's
 * R3HeightColor() and R3Transform() in ThreeDim/TDPlot/Render3DD3D11.cpp.
 * It is pure float math on POD structs: no HWND/HDC/GL/D3D11/wx, no globals,
 * no Windows header.  The shipped renderer keeps its own static functions;
 * nothing here is linked into Plotu.lib, CChart.dll or any shell by default.
 *
 * Bit-exactness contract: given the same input vertex/MVP/state, the output
 * float fields must be byte-identical to the shipped R3Transform.  This is
 * verified by tests/p4_transform_snapshot.cpp against a verbatim mirror of
 * the shipped code, using IEEE-754 bit patterns (not tolerant comparison).
 */
#include "CoreTypes.h"

namespace NsCChart { namespace Core {

/* Mirrors TDVertex's numeric payload (position / colour / analytic normal /
   texcoord).  Layout here is semantic POD, not the GPU interleaved stride. */
struct CcVertex3
{
    float x, y, z;      // model-space position
    float r, g, b;      // per-vertex colour (used when mode == kPerVertex)
    float nx, ny, nz;   // analytic model-space normal (Lambert input)
    float tx, ty;       // texcoord -> out.u/out.v

    CcVertex3()
        : x(0), y(0), z(0), r(1), g(1), b(1),
          nx(0), ny(0), nz(1), tx(0), ty(0) {}
};

/* Mirrors the shipped R3Vertex output: clip-divided NDC position, colour
   (after mode/Lambert) and texcoord.  All float to preserve bit-exactness. */
struct CcR3Vertex
{
    float x, y, z;
    float r, g, b, a;
    float u, v;
    CcR3Vertex()
        : x(0), y(0), z(0), r(0), g(0), b(0), a(1), u(0), v(0) {}
};

/* Mirrors the subset of the shipped R3State that R3Transform/R3HeightColor
   actually read.  Defaults match the shipped R3State constructor. */
struct CcR3State
{
    enum ColorMode { kPerVertex = 0, kFlat = 1, kHeight = 2 };

    int   colorMode;
    float flat[3];
    bool  lit;
    float lightDir[3];
    float ambient;          // default 0.35f
    bool  hcOn;
    float hcZExtent;        // default 1.0f
    int   hcCount;          // number of height stops (max 8)
    float hcStops[8][4];    // {position, r, g, b}
    int   lightOverride;    // -1 = use lit, 0 = force off, 1 = force on

    CcR3State();
};

/* Mirrors shipped R3HeightColor(z, out[3]):
     t = clamp(z / zExtent, 0, 1); piecewise-linear interpolation over stops. */
void CcHeightColor(float z, const CcR3State &st, float out[3]);

/* Mirrors shipped R3Transform(src, mvp[16], out):
     column-major MVP multiply, cw guard 1e-8, NDC divide,
     z mapped GL[-1,1] -> [0,1] via 0.5*z/cw + 0.5,
     colour by mode, and CPU Lambert on the analytic normal for kHeight. */
void CcTransform3(const CcVertex3 &src, const float mvp[16],
                  const CcR3State &st, CcR3Vertex &out);

/* Returns true when this call actually shaded a vertex with Lambert
   (mirrors the shipped g_r3LightVerts increment condition). */
bool CcTransform3Lit(const CcVertex3 &src, const float mvp[16],
                     const CcR3State &st, CcR3Vertex &out);

}} /* namespace NsCChart::Core */

#endif /* CCHART_CORE_TRANSFORM3D_H */
