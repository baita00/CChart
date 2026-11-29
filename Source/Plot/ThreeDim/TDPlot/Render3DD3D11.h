/*============================================================================*/
/*  Render3DD3D11.h - internal opt-in D3D11 renderer for CChart 3D plots       */
/*                                                                            */
/*  No public API, no DLL export, no class-layout change. The process-wide    */
/*  render backend chosen by CChart::SetRenderBackend() decides whether the   */
/*  TDGL facade dispatches to this module or to the legacy OpenGL path.       */
/*============================================================================*/
#ifndef RENDER3DD3D11_H
#define RENDER3DD3D11_H

#include <windows.h>
#include <gl/gl.h>
#include <vector>
#include "TDGL.h"

namespace NsCChart {

bool TD3D11IsActive();
int TD3D11LastFrameSucceeded();
void TD3D11TextStats(int *calls, int *texturesFound);
bool TD3D11BeginFrame(HDC hDC, const RECT &rect);
void TD3D11EndFrame(HDC hDC, const RECT &rect);
void TD3D11Release();

void TD3D11SetViewport(int x, int y, int w, int h);
void TD3D11Enable(GLenum cap);
void TD3D11Disable(GLenum cap);
bool TD3D11IsEnabled(GLenum cap);
void TD3D11CullFace(GLenum mode);
void TD3D11DepthFunc(GLenum func);
void TD3D11Clear(GLbitfield mask);
void TD3D11ClearColor(float r, float g, float b, float a);
void TD3D11PointSize(float s);
void TD3D11LineWidth(float w);

void TD3D11SetColorMode(int mode);
void TD3D11SetFlatColor(float r, float g, float b);
void TD3D11SetHeightColor(bool on, float zExtent, int count, const float stops[][4]);
/* [FIX 3D-LIGHT] internal Lambert hook (mirrors CTDGL::SetLighting; no export). */
void TD3D11SetLighting(bool on, float dx, float dy, float dz, float ambient);
void TD3D11LightingStats(int *litVerts);
/* [FIX 3D-LIGHT] internal test override: -1=use SetLighting state,
   0=force unlit, 1=force lit. Not exported; harness-only. */
void TD3D11SetLightingOverride(int mode);
int  TD3D11ReadFrame(DWORD *px, int capacity);  /* read last D3D staging DIB */
void TD3D11UploadTexture(GLuint key, int w, int h, const void *rgba);
bool TD3D11HasTexture(GLuint key);

void TD3D11DrawImmediate(const std::vector<TDVertex> &verts, GLenum mode);
void TD3D11Replay(const TDCapturedGeom &geom, bool heightColor);
void TD3D11DrawText(const float *quads, const float *uvs, int count,
                    GLuint tex, const float color[4]);
void TD3D11FreeCaptured(TDCapturedGeom &geom);

} // namespace NsCChart

#endif /* RENDER3DD3D11_H */
