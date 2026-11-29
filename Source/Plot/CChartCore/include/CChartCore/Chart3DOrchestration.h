#ifndef CCHART_CORE_CHART3D_ORCHESTRATION_H
#define CCHART_CORE_CHART3D_ORCHESTRATION_H

/* P5g: header-only bridge from the P5e chart configuration into the P5d
 * Scene3DCore 3D frame, executable by any I3DBackend (GLX, D3D11, recording).
 *
 * This does NOT extend P5e's 2D chart grammar.  It derives a deterministic
 * auxiliary 3D view (a bar/height field) from the SAME CcChartConfig and data
 * series so the shell can present a 3D perspective of the same data through
 * Core only.  No platform headers, no cchartcore.lib membership, all POD.
 * Pure ASCII.  Existing P5e 2D command hashes are untouched.
 */
#include "ChartOrchestration.h"
#include "Scene3DCore.h"

#include <vector>
#include <cstring>

namespace NsCChart { namespace Core {

/* Build a 3D frame from chart config + series.  Each series contributes one
 * strip of vertical bars; bar heights are normalized to the union Y range.
 * Returns false for empty input, leaving out untouched. */
inline bool CcBuildChart3D(const CcChartConfig &cfg,
                           const std::vector<CcChartSeries> &series,
                           Cc3DFrame *out)
{
    if(!out || series.empty() || cfg.width <= 0 || cfg.height <= 0) return false;

    double yMin = 0.0, yMax = 0.0;
    int total = 0;
    bool first = true;
    for(std::size_t s = 0; s < series.size(); ++s)
    {
        const DataSeriesCore &ds = series[s].data;
        double lo = 0.0, hi = 0.0;
        if(ds.GetYRange(lo, hi))
        {
            if(first) { yMin = lo; yMax = hi; first = false; }
            else { if(lo < yMin) yMin = lo; if(hi > yMax) yMax = hi; }
        }
        total += ds.Count();
    }
    if(total <= 0) return false;
    double span = yMax - yMin;
    if(span <= 0.0) { yMin = 0.0; span = 1.0; }

    Cc3DFrame f;
    f.surfaceW = cfg.width;
    f.surfaceH = cfg.height;
    f.clear[0] = 0.02f; f.clear[1] = 0.03f; f.clear[2] = 0.08f; f.clear[3] = 1.0f;
    f.state.colorMode = CcR3State::kHeight; /* height-field colour + Lambert */
    f.state.lit = true;
    f.state.lightOverride = 1;
    f.state.ambient = 0.40f;
    f.state.lightDir[0] = 0.3f; f.state.lightDir[1] = 0.5f; f.state.lightDir[2] = 0.8f;
    Cc3DSetHeightStops(f.state);

    Cc3DMesh bars;
    bars.prim = k3DTriangles;
    const int maxBars = 64; /* deterministic cap for stable evidence */
    const double step = (double)total / (double)(maxBars < total ? maxBars : total);
    int slot = 0;
    for(std::size_t s = 0; s < series.size(); ++s)
    {
        const DataSeriesCore &ds = series[s].data;
        const float lane = (float)s / (float)(series.size() > 1 ? series.size() - 1 : 1);
        const float yLane = -0.45f + 0.9f * lane;
        const float hue = 0.25f + 0.7f * lane;
        for(int i = 0; i < ds.Count(); ++i, ++slot)
        {
            if(step > 1.0 && (slot % (int)step) != 0) continue;
            if((int)bars.verts.size() >= maxBars * 24) break;
            double y = ds.YAt(i);
            float h = (float)((y - yMin) / span);
            if(h < 0.0f) h = 0.0f;
            if(h > 1.0f) h = 1.0f;
            h = 0.08f + 0.8f * h;
            float x = -0.7f + 1.4f * (float)slot / (float)(total > 1 ? total - 1 : 1);
            float w = 0.012f;
            float zBase = -0.1f;
            float zTop = zBase + h;

            /* Axis-aligned box: 8 vertices, 12 triangles, analytic normals. */
            const float xs[2] = { x - w, x + w };
            const float ys[2] = { yLane - w, yLane + w };
            const float zs[2] = { zBase, zTop };
            const unsigned base = (unsigned)bars.verts.size();
            for(int zi = 0; zi < 2; ++zi)
                for(int yi = 0; yi < 2; ++yi)
                    for(int xi = 0; xi < 2; ++xi)
                    {
                        CcVertex3 v;
                        v.x = xs[xi]; v.y = ys[yi]; v.z = zs[zi];
                        v.r = hue; v.g = 0.35f + 0.5f * (float)zi; v.b = 0.9f - 0.4f * hue;
                        v.nx = xi ? 1.0f : -1.0f;
                        v.ny = yi ? 1.0f : -1.0f;
                        v.nz = zi ? 1.0f : -0.5f;
                        bars.verts.push_back(v);
                    }
            const unsigned idx[12][3] = {
                {0,1,3},{0,3,2},{4,6,7},{4,7,5},
                {0,4,5},{0,5,1},{2,3,7},{2,7,6},
                {0,2,6},{0,6,4},{1,5,7},{1,7,3}
            };
            for(int k = 0; k < 12; ++k)
                for(int c = 0; c < 3; ++c)
                    bars.indices.push_back(base + idx[k][c]);
        }
    }
    if(bars.verts.empty()) return false;

    f.meshes.push_back(Cc3DBuildFloorMesh());
    f.meshes.push_back(bars);
    *out = f;
    return true;
}

/* Deterministic fingerprint of the derived frame: mesh layout + normalized
 * transformed vertices.  Byte-stable across MSVC/GCC (all float POD). */
inline unsigned CcChart3DFrameHash(const Cc3DFrame &frame)
{
    unsigned h = 2166136261u;
    const unsigned char *p = (const unsigned char *)&frame.surfaceW;
    for(std::size_t i = 0; i < sizeof(frame.surfaceW) + sizeof(frame.surfaceH); ++i)
    {
        h ^= p[i]; h *= 16777619u;
    }
    for(std::size_t m = 0; m < frame.meshes.size(); ++m)
    {
        const Cc3DMesh &mesh = frame.meshes[m];
        h ^= (unsigned char)mesh.prim; h *= 16777619u;
        for(std::size_t i = 0; i < mesh.verts.size(); ++i)
        {
            const CcVertex3 &v = mesh.verts[i];
            const float vals[11] = { v.x, v.y, v.z, v.r, v.g, v.b,
                                     v.nx, v.ny, v.nz, v.tx, v.ty };
            for(int k = 0; k < 11; ++k)
            {
                unsigned bits = 0;
                std::memcpy(&bits, &vals[k], sizeof(bits));
                for(int b = 0; b < 4; ++b) { h ^= (unsigned char)(bits >> (b * 8)); h *= 16777619u; }
            }
        }
        for(std::size_t i = 0; i < mesh.indices.size(); ++i)
        {
            h ^= (unsigned char)(mesh.indices[i] & 0xFF); h *= 16777619u;
            h ^= (unsigned char)((mesh.indices[i] >> 8) & 0xFF); h *= 16777619u;
        }
    }
    return h;
}

}} /* namespace NsCChart::Core */

#endif /* CCHART_CORE_CHART3D_ORCHESTRATION_H */
