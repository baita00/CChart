#ifndef CCHART_CORE_BACKEND_AVAILABILITY_H
#define CCHART_CORE_BACKEND_AVAILABILITY_H

/* P5g: platform-neutral backend availability / feasibility contract.
 *
 * A backend enum existing is NOT a claim that a true implementation exists.
 * This header makes the distinction explicit and machine-checkable: each
 * Cc3DBackendKind maps to a status describing whether the local build/test
 * environment can compile AND run a real backend.  Metal and Vulkan stay
 * kUnavailable here (no SDK/glslang on the current hosts) so no caller can
 * mistake the reserved enum values for a working renderer.
 *
 * Header-only, POD, pure ASCII, no platform headers, not in cchartcore.lib.
 */
#include "I3DBackend.h"

namespace NsCChart { namespace Core {

enum CcBackendAvailability
{
    kBackendAvailable = 0,   /* real backend built and exercised by a gate */
    kBackendUnavailable = 1  /* enum reserved only; no local verification */
};

struct CcBackendStatus
{
    Cc3DBackendKind kind;
    CcBackendAvailability status;
    const char *reason;

    CcBackendStatus()
        : kind(k3DAuto), status(kBackendUnavailable), reason("unknown") {}
    CcBackendStatus(Cc3DBackendKind k, CcBackendAvailability s, const char *r)
        : kind(k), status(s), reason(r) {}
};

/* Static feasibility snapshot.  Values are compile-time facts about the
 * verification environment, not runtime device enumeration:
 *   OpenGL  - GLX/FBO real backend built + exercised (build_core_p5d_glx.sh)
 *   D3D11   - real backend built + adapter enum + present (build_core_p5d_d3d11.sh)
 *   Metal   - no macOS/Xcode here - enum reserved, not implemented
 *   Vulkan  - libvulkan.so.1 + lavapipe ICD exist on WSL, but no Vulkan
 *             headers/glslangValidator and apt requires a password, so no
 *             true renderer can be built -> enum reserved, not implemented
 */
inline const char *CcBackendFeasibilityReason(Cc3DBackendKind kind)
{
    switch(kind)
    {
    case k3DOpenGL:
        return "GLX/FBO real backend built and exercised in WSL";
    case k3DD3D11:
        return "D3D11 real backend built with adapter enumeration and present";
    case k3DMetal:
        return "no macOS/Xcode SDK on this host; enum reserved only";
    case k3DVulkan:
        return "libvulkan+lavapipe present but no headers/glslang; enum reserved only";
    default:
        return "platform default";
    }
}

inline CcBackendAvailability CcBackendAvailabilityOf(Cc3DBackendKind kind)
{
    switch(kind)
    {
    case k3DOpenGL:
    case k3DD3D11:
        return kBackendAvailable;
    default:
        return kBackendUnavailable;
    }
}

}} /* namespace NsCChart::Core */

#endif /* CCHART_CORE_BACKEND_AVAILABILITY_H */
