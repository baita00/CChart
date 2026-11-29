#ifndef CCHART_CORE_I3DBACKEND_H
#define CCHART_CORE_I3DBACKEND_H

/* Platform-neutral 3D backend contract for CChartCore (P4).
 *
 * The shipped 3D plot has two concrete renderers: legacy OpenGL and the
 * opt-in D3D11 path.  Both are Win32-bound (GLenum, HDC, ID3D11Device...),
 * so they stay in the platform layer.  This header captures ONLY the
 * semantic operations and enums a 3D backend must provide, in POD terms.
 * A future Metal/Vulkan/GL-ES backend implements this interface without
 * CChartCore ever depending on a platform SDK.
 *
 * This is an interface + recording reference implementation only.  It is
 * not linked by any shell and does not change the shipped render backends,
 * SetRenderBackend() API or DLL exports.
 */
#include "Transform3DCore.h"
#include <vector>
#include <string>

namespace NsCChart { namespace Core {

enum Cc3DPrim
{
    k3DPoints = 0,
    k3DLines,
    k3DLineStrip,
    k3DLineLoop,
    k3DTriangles,
    k3DTriangleStrip,
    k3DTriangleFan
};

enum Cc3DBackendKind
{
    k3DAuto = 0,        // platform default (legacy = OpenGL)
    k3DOpenGL = 1,      // legacy path
    k3DD3D11 = 2,       // opt-in, Windows only
    k3DMetal = 3,       // future, reserved
    k3DVulkan = 4       // future, reserved
};

/* P5d capability mask.  k3DCapAll is intentionally independent from the 2D
   kCapAll (0x00FF) so adding 3D features cannot move the P5a/P5b contracts.
   Bits 0x01..0x10 and k3DCapAll=0x1F are FROZEN (P4/P5d).  P5g appends precise
   capability bits above 0x10 without changing any existing value: a backend
   that cannot natively express a primitive must NOT advertise it, even when
   it offers a deterministic software fallback. */
enum Cc3DCapBits
{
    k3DCapBasic    = 0x01,
    k3DCapViewport = 0x02,
    k3DCapDepth    = 0x04,
    k3DCapBlend    = 0x08,
    k3DCapReadback = 0x10,
    k3DCapAll      = 0x1F,   /* frozen: the five original bits only */

    /* P5g appended capability bits (never folded into k3DCapAll). */
    k3DCapTrueIndexed = 0x20, /* native indexed draw, not index expansion */
    k3DCapLineLoop    = 0x40, /* native line-loop topology */
    k3DCapTriangleFan = 0x80, /* native triangle-fan topology */
    k3DCapPresent     = 0x100 /* can present to a native swap chain */
};

/* Semantic backend request sink.  No GL/D3D handles cross this boundary;
   the platform adapter translates these calls into its native API.
   P4 methods are frozen.  P5d methods are appended with no-op defaults so
   existing reference sinks and future native sinks stay source-compatible. */
class I3DBackend
{
public:
    virtual ~I3DBackend() {}
    virtual Cc3DBackendKind Kind() const = 0;
    virtual bool BeginFrame(int surfaceW, int surfaceH, int texW, int texH) = 0;
    virtual void EndFrame() = 0;
    virtual void Clear(float r, float g, float b, float a) = 0;
    virtual void SetState(const CcR3State &state) = 0;
    virtual void Draw(const std::vector<CcR3Vertex> &verts, Cc3DPrim prim) = 0;

    /* P5d: indexed meshes are common in surface/ribbon rendering.  The default
       expands indices into a non-indexed stream so P4 sinks stay valid. */
    virtual void DrawIndexed(const std::vector<CcR3Vertex> &verts,
                             const std::vector<unsigned int> &indices,
                             Cc3DPrim prim)
    {
        if (indices.empty()) { Draw(verts, prim); return; }
        std::vector<CcR3Vertex> expanded;
        expanded.reserve(indices.size());
        for (size_t i = 0; i < indices.size(); ++i)
        {
            if (indices[i] < verts.size()) expanded.push_back(verts[indices[i]]);
        }
        Draw(expanded, prim);
    }

    virtual unsigned Caps() const
    {
        return k3DCapBasic | k3DCapViewport | k3DCapDepth | k3DCapBlend;
    }

    /* P5g: precise capability report including appended bits.  Defaults to
       Caps() so every existing backend stays source- and behaviour-compatible;
       real backends override this to declare native topology / indexed / present.
       Caps() itself is frozen at the five original bits and must never move. */
    virtual unsigned CapsEx() const { return Caps(); }
    virtual void SetViewport(int x, int y, int w, int h)
    {
        (void)x; (void)y; (void)w; (void)h;
    }
    virtual void EnableDepthTest(bool on) { (void)on; }
    virtual void EnableBlend(bool on) { (void)on; }
    virtual bool ReadFramebuffer(unsigned char *rgba, int w, int h)
    {
        (void)rgba; (void)w; (void)h;
        return false;
    }
};

/* Deterministic reference sink: records a normalized textual log of every
   backend request.  Used for interface self-tests and parity evidence,
   analogous to RecordingCanvas / RecordingUiService. */
class Recording3DBackend : public I3DBackend
{
public:
    Recording3DBackend(Cc3DBackendKind kind = k3DOpenGL) : m_kind(kind) {}

    Cc3DBackendKind Kind() const { return m_kind; }
    unsigned Caps() const override;
    bool BeginFrame(int surfaceW, int surfaceH, int texW, int texH);
    void EndFrame();
    void Clear(float r, float g, float b, float a);
    void SetState(const CcR3State &state);
    void Draw(const std::vector<CcR3Vertex> &verts, Cc3DPrim prim);
    void DrawIndexed(const std::vector<CcR3Vertex> &verts,
                     const std::vector<unsigned int> &indices,
                     Cc3DPrim prim);
    void SetViewport(int x, int y, int w, int h);
    void EnableDepthTest(bool on);
    void EnableBlend(bool on);
    bool ReadFramebuffer(unsigned char *rgba, int w, int h);

    const std::vector<std::string> &Log() const { return m_log; }
    void Reset() { m_log.clear(); }

private:
    Cc3DBackendKind m_kind;
    std::vector<std::string> m_log;
};

}} /* namespace NsCChart::Core */

#endif /* CCHART_CORE_I3DBACKEND_H */
