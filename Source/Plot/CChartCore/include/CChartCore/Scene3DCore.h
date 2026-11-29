#ifndef CCHART_CORE_SCENE3D_H
#define CCHART_CORE_SCENE3D_H

/* P5d header-only 3D scene orchestration.
 *
 * This is NOT a chart renderer and does not replace P5e orchestration.  It is
 * a deterministic, platform-free mesh-to-backend bridge used to exercise a
 * real I3DBackend implementation.  All vertex math goes through P4
 * Transform3DCore unchanged, including the D3D depth convention.
 */
#include "CChartCore/I3DBackend.h"

#include <cmath>
#include <cstring>
#include <vector>

namespace NsCChart { namespace Core {

struct Cc3DMesh
{
    std::vector<CcVertex3> verts;
    std::vector<unsigned int> indices;
    Cc3DPrim prim;

    Cc3DMesh() : prim(k3DTriangles) {}
};

inline void Cc3DIdentityMvp(float out[16]);

struct Cc3DFrame
{
    int surfaceW;
    int surfaceH;
    float clear[4];
    float mvp[16];
    CcR3State state;
    std::vector<Cc3DMesh> meshes;

    Cc3DFrame() : surfaceW(800), surfaceH(600)
    {
        clear[0] = 0.0f; clear[1] = 0.0f; clear[2] = 0.0f; clear[3] = 1.0f;
        Cc3DIdentityMvp(mvp);
    }
};

inline void Cc3DIdentityMvp(float out[16])
{
    for (int i = 0; i < 16; ++i) out[i] = 0.0f;
    out[0] = 1.0f; out[5] = 1.0f; out[10] = 1.0f; out[15] = 1.0f;
}

inline float Cc3DField(float x, float y)
{
    const float r2 = x * x + y * y;
    return 0.65f * std::sin(3.0f * std::sqrt(r2) + 0.3f) / (1.0f + 0.35f * r2);
}

inline Cc3DMesh Cc3DBuildFloorMesh()
{
    Cc3DMesh m;
    m.prim = k3DTriangles;
    const float e = 0.65f;
    const float z = -0.18f;
    const float cr = 0.02f, cg = 0.05f, cb = 0.14f;

    CcVertex3 v;
    v.x = -e; v.y = -e; v.z = z; v.r = cr; v.g = cg; v.b = cb; m.verts.push_back(v);
    v.x =  e; v.y = -e; v.z = z; v.r = cr; v.g = cg; v.b = cb; m.verts.push_back(v);
    v.x =  e; v.y =  e; v.z = z; v.r = cr; v.g = cg; v.b = cb; m.verts.push_back(v);
    v.x = -e; v.y =  e; v.z = z; v.r = cr; v.g = cg; v.b = cb; m.verts.push_back(v);

    m.indices.push_back(0); m.indices.push_back(1); m.indices.push_back(2);
    m.indices.push_back(0); m.indices.push_back(2); m.indices.push_back(3);
    return m;
}

inline Cc3DMesh Cc3DBuildLineMesh(int segments)
{
    Cc3DMesh m;
    m.prim = k3DLineStrip;
    if (segments < 2) segments = 2;
    for (int i = 0; i < segments; ++i)
    {
        const float a = i * 0.12f;
        const float r = 0.56f + 0.09f * std::sin(a * 3.0f);
        CcVertex3 v;
        v.x = std::cos(a) * r;
        v.y = std::sin(a) * r;
        v.z = std::sin(a * 0.7f) * 0.34f;
        v.r = 1.0f;
        v.g = 0.25f + 0.55f * (float)i / (float)(segments - 1);
        v.b = 0.12f;
        m.verts.push_back(v);
    }
    return m;
}

inline Cc3DMesh Cc3DBuildSurfaceMesh(int nx, int ny)
{
    Cc3DMesh m;
    m.prim = k3DTriangles;
    if (nx < 2) nx = 2;
    if (ny < 2) ny = 2;

    for (int j = 0; j < ny; ++j)
    {
        const float y = -0.65f + 1.3f * (float)j / (float)(ny - 1);
        for (int i = 0; i < nx; ++i)
        {
            const float x = -0.65f + 1.3f * (float)i / (float)(nx - 1);
            CcVertex3 v;
            v.x = x;
            v.y = y;
            v.z = 0.42f * Cc3DField(x, y);
            v.nx = 0.0f; v.ny = 0.0f; v.nz = 1.0f;
            v.tx = (float)i / (float)(nx - 1);
            v.ty = (float)j / (float)(ny - 1);
            m.verts.push_back(v);
        }
    }
    for (int j = 0; j + 1 < ny; ++j)
    {
        for (int i = 0; i + 1 < nx; ++i)
        {
            const unsigned int a = (unsigned int)(j * nx + i);
            const unsigned int b = a + 1;
            const unsigned int c = a + (unsigned int)nx;
            const unsigned int d = c + 1;
            m.indices.push_back(a); m.indices.push_back(c); m.indices.push_back(b);
            m.indices.push_back(b); m.indices.push_back(c); m.indices.push_back(d);
        }
    }
    return m;
}

inline void Cc3DSetHeightStops(CcR3State &st)
{
    std::memset(st.hcStops, 0, sizeof(st.hcStops));
    st.hcStops[0][0] = 0.0f;
    st.hcStops[0][1] = 0.05f;
    st.hcStops[0][2] = 0.10f;
    st.hcStops[0][3] = 0.65f;
    st.hcStops[1][0] = 0.5f;
    st.hcStops[1][1] = 0.10f;
    st.hcStops[1][2] = 0.75f;
    st.hcStops[1][3] = 0.25f;
    st.hcStops[2][0] = 1.0f;
    st.hcStops[2][1] = 0.95f;
    st.hcStops[2][2] = 0.25f;
    st.hcStops[2][3] = 0.08f;
    st.hcCount = 3;
    st.hcZExtent = 0.5f;
    st.hcOn = true;
}

inline Cc3DFrame Cc3DBuildLineFrame(int w, int h)
{
    Cc3DFrame f;
    f.surfaceW = w;
    f.surfaceH = h;
    f.state.colorMode = CcR3State::kPerVertex;
    f.state.lit = false;
    f.state.lightOverride = 0;
    f.meshes.push_back(Cc3DBuildFloorMesh());
    f.meshes.push_back(Cc3DBuildLineMesh(240));
    return f;
}

inline Cc3DFrame Cc3DBuildSurfaceFrame(int w, int h)
{
    Cc3DFrame f;
    f.surfaceW = w;
    f.surfaceH = h;
    f.state.colorMode = CcR3State::kHeight;
    f.state.lit = true;
    f.state.ambient = 0.45f;
    f.state.lightOverride = -1;
    f.state.lightDir[0] = 0.4f;
    f.state.lightDir[1] = 0.5f;
    f.state.lightDir[2] = 1.0f;
    Cc3DSetHeightStops(f.state);
    f.meshes.push_back(Cc3DBuildSurfaceMesh(24, 24));
    return f;
}

inline bool Cc3DRenderFrame(const Cc3DFrame &frame, I3DBackend &backend,
                            int *litVertices)
{
    if (litVertices) *litVertices = 0;
    if (!backend.BeginFrame(frame.surfaceW, frame.surfaceH,
                            frame.surfaceW, frame.surfaceH)) return false;

    backend.SetViewport(0, 0, frame.surfaceW, frame.surfaceH);
    backend.EnableDepthTest(true);
    backend.EnableBlend(true);
    backend.Clear(frame.clear[0], frame.clear[1], frame.clear[2], frame.clear[3]);
    backend.SetState(frame.state);

    for (size_t mi = 0; mi < frame.meshes.size(); ++mi)
    {
        const Cc3DMesh &mesh = frame.meshes[mi];
        std::vector<CcR3Vertex> out;
        out.resize(mesh.verts.size());
        int lit = 0;
        for (size_t vi = 0; vi < mesh.verts.size(); ++vi)
        {
            if (CcTransform3Lit(mesh.verts[vi], frame.mvp, frame.state, out[vi]))
                ++lit;
        }
        if (litVertices) *litVertices += lit;
        if (mesh.indices.empty())
            backend.Draw(out, mesh.prim);
        else
            backend.DrawIndexed(out, mesh.indices, mesh.prim);
    }

    backend.EndFrame();
    return true;
}

}} /* namespace NsCChart::Core */

#endif /* CCHART_CORE_SCENE3D_H */
