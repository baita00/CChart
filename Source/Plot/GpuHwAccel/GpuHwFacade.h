#ifndef CCHART_GPUHW_FACADE_H
#define CCHART_GPUHW_FACADE_H

/*============================================================================*/
/*  Additive C ABI for the Windows GPU-hardware path.                          */
/*  This ABI is NOT exported from CChart.dll and does not change any shipped  */
/*  EXPORTS snapshot.  Link GpuHwFacade.cpp into a separate opt-in module.    */
/*============================================================================*/

#ifdef __cplusplus
extern "C" {
#endif

/* policy: 0 = WARP only, 1 = hardware with WARP fallback,
 *         2 = hardware only (default, no silent fallback).
 * Returns 1 when a hardware device was created, 0 otherwise. */
int  GhwInitialize(int policy);
/* P7.3 additive extension: pin one DXGI enumeration slot.  The original
 * GhwInitialize(policy) keeps its behaviour and is equivalent to Ex(policy,-1). */
int  GhwInitializeEx(int policy, int forcedAdapterIndex);
void GhwShutdown(void);

int  GhwIsHardware(void);
int  GhwHardwareAdapterCount(void);
void GhwQueryIdentity(char *buf, int cap);
void GhwQueryDriver(char *buf, int cap);

/* Replay an opaque NsCChart::Core::std::vector<DrawCommand> pointer.
 * Returns 1 on success.  rgba must hold w*h*4 bytes (top-down RGBA). */
int  GhwRenderCommands(const void *commandVector, int w, int h,
                       unsigned char *rgba);

/* Convenience scene renderer using the frozen P6 chart scenarios. */
int  GhwRenderScene(int sceneKind, int w, int h, unsigned char *rgba);

/* Statistics from the most recent render. */
int  GhwLastGpuDrawCalls(void);
int  GhwLastTriangles(void);
int  GhwLastCommands(void);

/* P7.1 additive correctness ledger: clip stack, pen-style decode, fixed blend
 * contract and explicit degradations.  This is a NEW function; all pre-existing
 * C ABI functions keep their signatures and behaviour. */
void GhwQueryLedger(char *buf, int cap);

/* P7.2 additive image slot registration.  rgba is top-down w*h*4 bytes.
 * Returns a positive texture id on success, 0 on failure.  This is a NEW
 * function; no old C ABI signature or behaviour is changed. */
int  GhwSetImageSlot(int imageId, const void *rgba, int w, int h);

/* P7.3 additive device/measurement snapshot. */
void GhwQueryStats(char *buf, int cap);

/* P7.4 additive present options.  syncInterval: 0..4; preferFlip requests a
 * FLIP_DISCARD swap chain (with tearing when syncInterval is zero).  This
 * affects only the additive opt-in canvas, never the shipped renderer. */
void GhwSetPresentOptions(int syncInterval, int preferFlip);

#ifdef __cplusplus
}
#endif

#endif /* CCHART_GPUHW_FACADE_H */
