/*============================================================================*/
/*  TDGL.cpp  —  CChart 3D 现代化渲染抽象层实现 (P2)                            */
/*  说明：GL 1.2+ 入口 (shader/VAO/VBO/attrib) 在 Windows 下不通过 opengl32.lib  */
/*        链接，必须用 wglGetProcAddress 运行时加载。本文件内统一用 pgl* 指针。   */
/*============================================================================*/
#include "TDGL.h"
#include "Render3DD3D11.h"
#include <cmath>
#include <stddef.h>
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <set>
#include <string>
#include <map>
#include <algorithm>

// Lightweight optional diagnostic logging for the GL 3.3 migration. Used for
// genuine error/state reports (shader compile failures, GL errors, replay
// errors). OFF by default — no file is written and no personal directory is
// touched. Enable by setting the env var TDGL_DIAG to a log path
// (e.g. "tdgl_diag.log" to write to the current working directory, or an
// absolute path of your choosing). No hardcoded personal paths remain.
static void TDDiag(const char *msg)
{
    const char *path = getenv("TDGL_DIAG");
    if(!path || !*path) return;
    FILE *f = fopen(path, "a");
    if(f){ fputs(msg, f); fputc('\n', f); fclose(f); }
}

// 本机 Windows SDK 的 gl.h 仅到 GL 1.1，缺少 GL 2.0+ 常量。这些常量值固定（与 glext
// 规范一致），直接以十六进制用在调用处。GL 1.2+ 函数一律通过 wglGetProcAddress 加载。

namespace NsCChart {

// GL 2.0+ 枚举值（直接以十六进制常量使用，避免依赖 glext.h）
static const int kGL_VERTEX_SHADER   = 0x8B31;
static const int kGL_FRAGMENT_SHADER = 0x8B30;
static const int kGL_COMPILE_STATUS  = 0x8B81;
static const int kGL_LINK_STATUS     = 0x8B82;
static const int kGL_ARRAY_BUFFER    = 0x8892;
static const int kGL_ELEMENT_ARRAY_BUFFER = 0x8893;
static const int kGL_STATIC_DRAW     = 0x88E4;
static const int kGL_UNSIGNED_INT    = 0x1405;
static const int kGL_STREAM_DRAW     = 0x88E0;  // GL_STREAM_DRAW (was 0x8880 -> INVALID_ENUM on glBufferData)



/* --------------------- GL 1.2+ 函数指针（wglGetProcAddress 加载） ---------- */
typedef GLuint  (APIENTRY *PFNGLCREATESHADERPROC)(GLenum);
typedef void    (APIENTRY *PFNGLSHADERSOURCEPROC)(GLuint, GLsizei, const char* const*, const GLint*);
typedef void    (APIENTRY *PFNGLCOMPILESHADERPROC)(GLuint);
typedef void    (APIENTRY *PFNGLGETSHADERIVPROC)(GLuint, GLenum, GLint*);
typedef void    (APIENTRY *PFNGLGETSHADERINFOLOGPROC)(GLuint, GLsizei, GLsizei*, char*);
typedef void    (APIENTRY *PFNGLDELETESHADERPROC)(GLuint);
typedef GLuint  (APIENTRY *PFNGLCREATEPROGRAMPROC)(void);
typedef void    (APIENTRY *PFNGLATTACHSHADERPROC)(GLuint, GLuint);
typedef void    (APIENTRY *PFNGLLINKPROGRAMPROC)(GLuint);
typedef void    (APIENTRY *PFNGLGETPROGRAMIVPROC)(GLuint, GLenum, GLint*);
typedef void    (APIENTRY *PFNGLGETPROGRAMINFOLOGPROC)(GLuint, GLsizei, GLsizei*, char*);
typedef void    (APIENTRY *PFNGLDELETEPROGRAMPROC)(GLuint);
typedef void    (APIENTRY *PFNGLUSEPROGRAMPROC)(GLuint);
typedef GLint   (APIENTRY *PFNGLGETATTRIBLOCATIONPROC)(GLuint, const char*);
typedef GLint   (APIENTRY *PFNGLGETUNIFORMLOCATIONPROC)(GLuint, const char*);
typedef void    (APIENTRY *PFNGLBINDATTRIBLOCATIONPROC)(GLuint, GLuint, const char*);
typedef void    (APIENTRY *PFNGLGENVERTEXARRAYSPROC)(GLsizei, GLuint*);
typedef void    (APIENTRY *PFNGLBINDVERTEXARRAYPROC)(GLuint);
typedef void    (APIENTRY *PFNGLDELETEVERTEXARRAYSPROC)(GLsizei, const GLuint*);
typedef void    (APIENTRY *PFNGLGENBUFFERSPROC)(GLsizei, GLuint*);
typedef void    (APIENTRY *PFNGLBINDBUFFERPROC)(GLenum, GLuint);
typedef void    (APIENTRY *PFNGLBUFFERDATAPROC)(GLenum, ptrdiff_t, const void*, GLenum);
typedef void    (APIENTRY *PFNGLDELETEBUFFERSPROC)(GLsizei, const GLuint*);
typedef void    (APIENTRY *PFNGLENABLEVERTEXATTRIBARRAYPROC)(GLuint);
typedef void    (APIENTRY *PFNGLDISABLEVERTEXATTRIBARRAYPROC)(GLuint);
typedef void    (APIENTRY *PFNGLVERTEXATTRIBPOINTERPROC)(GLuint, GLint, GLenum, GLboolean, GLsizei, const void*);
typedef void    (APIENTRY *PFNGLUNIFORMMATRIX4FVPROC)(GLint, GLsizei, GLboolean, const GLfloat*);
typedef void    (APIENTRY *PFNGLUNIFORM1IPROC)(GLint, GLint);
typedef void    (APIENTRY *PFNGLUNIFORM3FPROC)(GLint, GLfloat, GLfloat, GLfloat);
typedef void    (APIENTRY *PFNGLUNIFORM1FPROC)(GLint, GLfloat);
typedef void    (APIENTRY *PFNGLUNIFORM4FVPROC)(GLint, GLsizei, const GLfloat*);
typedef void    (APIENTRY *PFNGLGETBUFFERSUBDATAPROC)(GLenum, ptrdiff_t, ptrdiff_t, GLvoid*);

static PFNGLCREATESHADERPROC          pglCreateShader=0;
static PFNGLSHADERSOURCEPROC          pglShaderSource=0;
static PFNGLCOMPILESHADERPROC         pglCompileShader=0;
static PFNGLGETSHADERIVPROC           pglGetShaderiv=0;
static PFNGLGETSHADERINFOLOGPROC      pglGetShaderInfoLog=0;
static PFNGLDELETESHADERPROC          pglDeleteShader=0;
static PFNGLCREATEPROGRAMPROC         pglCreateProgram=0;
static PFNGLATTACHSHADERPROC          pglAttachShader=0;
static PFNGLLINKPROGRAMPROC           pglLinkProgram=0;
static PFNGLGETPROGRAMIVPROC          pglGetProgramiv=0;
static PFNGLGETPROGRAMINFOLOGPROC     pglGetProgramInfoLog=0;
static PFNGLDELETEPROGRAMPROC         pglDeleteProgram=0;
static PFNGLUSEPROGRAMPROC            pglUseProgram=0;
static PFNGLGETATTRIBLOCATIONPROC     pglGetAttribLocation=0;
static PFNGLGETUNIFORMLOCATIONPROC    pglGetUniformLocation=0;
static PFNGLBINDATTRIBLOCATIONPROC    pglBindAttribLocation=0;
static PFNGLGENVERTEXARRAYSPROC       pglGenVertexArrays=0;
static PFNGLBINDVERTEXARRAYPROC       pglBindVertexArray=0;
static PFNGLDELETEVERTEXARRAYSPROC    pglDeleteVertexArrays=0;
static PFNGLGENBUFFERSPROC            pglGenBuffers=0;
static PFNGLBINDBUFFERPROC            pglBindBuffer=0;
static PFNGLBUFFERDATAPROC            pglBufferData=0;
static PFNGLDELETEBUFFERSPROC         pglDeleteBuffers=0;
static PFNGLENABLEVERTEXATTRIBARRAYPROC pglEnableVertexAttribArray=0;
static PFNGLDISABLEVERTEXATTRIBARRAYPROC pglDisableVertexAttribArray=0;
static PFNGLVERTEXATTRIBPOINTERPROC   pglVertexAttribPointer=0;
static PFNGLUNIFORMMATRIX4FVPROC      pglUniformMatrix4fv=0;
static PFNGLUNIFORM1IPROC             pglUniform1i=0;
static PFNGLUNIFORM3FPROC             pglUniform3f=0;
static PFNGLUNIFORM1FPROC             pglUniform1f=0;
static PFNGLUNIFORM4FVPROC            pglUniform4fv=0;
static PFNGLGETBUFFERSUBDATAPROC      pglGetBufferSubData=0;

static bool g_extLoaded=false;
static void TDLoadGLEx()
{
    if(g_extLoaded) return;
    g_extLoaded=true;
    pglCreateShader        = (PFNGLCREATESHADERPROC)wglGetProcAddress("glCreateShader");
    pglShaderSource        = (PFNGLSHADERSOURCEPROC)wglGetProcAddress("glShaderSource");
    pglCompileShader       = (PFNGLCOMPILESHADERPROC)wglGetProcAddress("glCompileShader");
    pglGetShaderiv         = (PFNGLGETSHADERIVPROC)wglGetProcAddress("glGetShaderiv");
    pglGetShaderInfoLog    = (PFNGLGETSHADERINFOLOGPROC)wglGetProcAddress("glGetShaderInfoLog");
    pglDeleteShader        = (PFNGLDELETESHADERPROC)wglGetProcAddress("glDeleteShader");
    pglCreateProgram       = (PFNGLCREATEPROGRAMPROC)wglGetProcAddress("glCreateProgram");
    pglAttachShader        = (PFNGLATTACHSHADERPROC)wglGetProcAddress("glAttachShader");
    pglLinkProgram         = (PFNGLLINKPROGRAMPROC)wglGetProcAddress("glLinkProgram");
    pglGetProgramiv        = (PFNGLGETPROGRAMIVPROC)wglGetProcAddress("glGetProgramiv");
    pglGetProgramInfoLog   = (PFNGLGETPROGRAMINFOLOGPROC)wglGetProcAddress("glGetProgramInfoLog");
    pglDeleteProgram       = (PFNGLDELETEPROGRAMPROC)wglGetProcAddress("glDeleteProgram");
    pglUseProgram          = (PFNGLUSEPROGRAMPROC)wglGetProcAddress("glUseProgram");
    pglGetAttribLocation   = (PFNGLGETATTRIBLOCATIONPROC)wglGetProcAddress("glGetAttribLocation");
    pglGetUniformLocation  = (PFNGLGETUNIFORMLOCATIONPROC)wglGetProcAddress("glGetUniformLocation");
    pglBindAttribLocation  = (PFNGLBINDATTRIBLOCATIONPROC)wglGetProcAddress("glBindAttribLocation");
    pglGenVertexArrays     = (PFNGLGENVERTEXARRAYSPROC)wglGetProcAddress("glGenVertexArrays");
    pglBindVertexArray     = (PFNGLBINDVERTEXARRAYPROC)wglGetProcAddress("glBindVertexArray");
    pglDeleteVertexArrays  = (PFNGLDELETEVERTEXARRAYSPROC)wglGetProcAddress("glDeleteVertexArrays");
    pglGenBuffers          = (PFNGLGENBUFFERSPROC)wglGetProcAddress("glGenBuffers");
    pglBindBuffer          = (PFNGLBINDBUFFERPROC)wglGetProcAddress("glBindBuffer");
    pglBufferData          = (PFNGLBUFFERDATAPROC)wglGetProcAddress("glBufferData");
    pglDeleteBuffers       = (PFNGLDELETEBUFFERSPROC)wglGetProcAddress("glDeleteBuffers");
    pglGetBufferSubData    = (PFNGLGETBUFFERSUBDATAPROC)wglGetProcAddress("glGetBufferSubData");
    pglEnableVertexAttribArray = (PFNGLENABLEVERTEXATTRIBARRAYPROC)wglGetProcAddress("glEnableVertexAttribArray");
    pglDisableVertexAttribArray = (PFNGLDISABLEVERTEXATTRIBARRAYPROC)wglGetProcAddress("glDisableVertexAttribArray");
    pglVertexAttribPointer = (PFNGLVERTEXATTRIBPOINTERPROC)wglGetProcAddress("glVertexAttribPointer");
    pglUniformMatrix4fv    = (PFNGLUNIFORMMATRIX4FVPROC)wglGetProcAddress("glUniformMatrix4fv");
    pglUniform1i           = (PFNGLUNIFORM1IPROC)wglGetProcAddress("glUniform1i");
    pglUniform3f           = (PFNGLUNIFORM3FPROC)wglGetProcAddress("glUniform3f");
    pglUniform1f           = (PFNGLUNIFORM1FPROC)wglGetProcAddress("glUniform1f");
    pglUniform4fv          = (PFNGLUNIFORM4FVPROC)wglGetProcAddress("glUniform4fv");
}

/* ----------------------------- 矩阵数学 ---------------------------------- */
void TDMat4::Identity()
{
    for(int i=0;i<16;++i) m[i]=0.0f;
    m[0]=m[5]=m[10]=m[15]=1.0f;
}

TDMat4 TDMatMul(const TDMat4 &a, const TDMat4 &b)
{
    TDMat4 r;
    for(int j=0;j<4;++j)
    for(int i=0;i<4;++i)
    {
        float s=0.0f;
        for(int k=0;k<4;++k) s += a.m[k*4+i]*b.m[j*4+k];
        r.m[j*4+i]=s;
    }
    return r;
}

void TDMatTranslate(TDMat4 &cur, float x, float y, float z)
{
    TDMat4 t; t.Identity();
    t.m[12]=x; t.m[13]=y; t.m[14]=z;
    cur = TDMatMul(cur, t);
}

void TDMatRotate(TDMat4 &cur, float angDeg, float x, float y, float z)
{
    float len = sqrtf(x*x+y*y+z*z);
    if(len < 1e-8f) return;
    x/=len; y/=len; z/=len;
    float a = angDeg * 3.14159265358979f/180.0f;
    float c = cosf(a), s = sinf(a), t = 1.0f-c;
    TDMat4 r; r.Identity();
    r.m[0] = x*x*t+c;       r.m[1] = x*y*t+z*s;     r.m[2] = x*z*t-y*s;
    r.m[4] = x*y*t-z*s;     r.m[5] = y*y*t+c;       r.m[6] = y*z*t+x*s;
    r.m[8] = x*z*t+y*s;     r.m[9] = y*z*t-x*s;     r.m[10]= z*z*t+c;
    cur = TDMatMul(cur, r);
}

void TDMatScale(TDMat4 &cur, float x, float y, float z)
{
    TDMat4 s; s.Identity();
    s.m[0]=x; s.m[5]=y; s.m[10]=z;
    cur = TDMatMul(cur, s);
}

void TDMatMult(TDMat4 &cur, const float *m16)
{
    TDMat4 m; for(int i=0;i<16;++i) m.m[i]=m16[i];
    cur = TDMatMul(cur, m);
}

void TDMatOrtho(TDMat4 &p, float l, float r, float b, float t, float n, float f)
{
    p.Identity();
    p.m[0]  =  2.0f/(r-l);
    p.m[5]  =  2.0f/(t-b);
    p.m[10] = -2.0f/(f-n);
    p.m[12] = -(r+l)/(r-l);
    p.m[13] = -(t+b)/(t-b);
    p.m[14] = -(f+n)/(f-n);
}

void TDMatPerspective(TDMat4 &p, float fovyDeg, float aspect, float zNear, float zFar)
{
    float f = 1.0f/tanf(fovyDeg*3.14159265358979f/360.0f);
    p.Identity();
    p.m[0]  = f/aspect;
    p.m[5]  = f;
    p.m[10] = (zFar+zNear)/(zNear-zFar);
    p.m[11] = -1.0f;
    p.m[14] = (2.0f*zFar*zNear)/(zNear-zFar);
    p.m[15] = 0.0f;
}

/* ----------------------------- 着色器源码 -------------------------------- */
static const char *kTDGL_VS =
"#version 330 core\n"
"in vec3 a_pos;\n"
"in vec3 a_color;\n"
"in vec3 a_normal;\n"
"in vec2 a_texcoord;\n"
"uniform mat4 u_mvp;\n"
"uniform int   u_colorMode;\n"     // 0=per-vertex(a_normal) 1=flat(u_color) 2=height-map
"uniform vec3  u_color;\n"
"uniform float u_hcZExtent;\n"
"uniform int   u_hcCount;\n"
"uniform vec4  u_hcStops[8];\n"    // (pos, r, g, b) sorted, first at pos=0, last at pos=1
"out vec3 v_color;\n"
"out vec3 v_normal;\n"
"out vec2 v_texcoord;\n"
"void main(){\n"
"  vec3 col;\n"
"  if(u_colorMode == 2){\n"
"    float ht = clamp(a_pos.z / u_hcZExtent, 0.0, 1.0);\n"
"    col = u_hcStops[0].yzw;\n"
"    for(int i=0;i<7;i++){\n"
"      if(i >= u_hcCount-1) break;\n"
"      float p0 = u_hcStops[i].x;   float p1 = u_hcStops[i+1].x;\n"
"      if(ht>=p0 && ht<=p1){\n"
"        float t = (abs(p1-p0) > 1e-5) ? (ht-p0)/(p1-p0) : 0.0;\n"
"        col = mix(u_hcStops[i].yzw, u_hcStops[i+1].yzw, t);\n"
"      }\n"
"    }\n"
"  } else if(u_colorMode == 1){\n"
"    col = u_color;\n"
"  } else {\n"
"    col = a_normal;\n"               // per-vertex colour (works for LINES/POINTS)
"  }\n"
"  v_color = col;\n"
"  v_normal = a_normal;\n"
"  v_texcoord = a_texcoord;\n"
"  gl_PointSize = 8.0;\n"  // [P3] axis-tip POINTS need an explicit size; the driver ignores fixed-function glPointSize when the VS does not write gl_PointSize
"  gl_Position = u_mvp * vec4(a_pos, 1.0);\n"
"}\n";

static const char *kTDGL_FS =
"#version 330 core\n"
"in vec3 v_color;\n"
"in vec3 v_normal;\n"
"in vec2 v_texcoord;\n"
"uniform int u_lit;\n"
"uniform vec3 u_lightDir;\n"
"uniform float u_ambient;\n"
"uniform sampler2D u_tex;\n"
"uniform int u_useTex;\n"
"out vec4 fragColor;\n"
"void main(){\n"
// [P2] Colour is already CPU-lit and arrives via v_color (see VS). No per-fragment
// lighting here; u_lit/u_lightDir/u_ambient retained for API compatibility.
"  vec4 c = vec4(v_color, 1.0);\n"
"  if(u_useTex == 1){\n"
"    float a = texture(u_tex, v_texcoord).a;\n"
"    c.a = a;\n"
"  } else {\n"
"    c.a = 1.0;\n"
"  }\n"
"  fragColor = c;\n"
"}\n";

// [P2-7] Legacy GLSL source used when the active context is NOT a 3.3 core
// profile (e.g. the wglCreateContextAttribsARB fallback on exotic/headless
// drivers). No #version directive => defaults to GLSL 1.10, which compiles in
// any compatibility/legacy context that still exposes GLSL (GL 2.0+).
static const char *kTDGL_VS_LEGACY =
"attribute vec3 a_pos;\n"
"attribute vec3 a_color;\n"
"attribute vec3 a_normal;\n"
"attribute vec2 a_texcoord;\n"
"uniform mat4 u_mvp;\n"
"uniform int   u_colorMode;\n"
"uniform vec3  u_color;\n"
"uniform float u_hcZExtent;\n"
"uniform int   u_hcCount;\n"
"uniform vec4  u_hcStops[8];\n"
"varying vec3 v_color;\n"
"varying vec3 v_normal;\n"
"varying vec2 v_texcoord;\n"
"void main(){\n"
"  vec3 col;\n"
"  if(u_colorMode == 2){\n"
"    float ht = clamp(a_pos.z / u_hcZExtent, 0.0, 1.0);\n"
"    col = u_hcStops[0].yzw;\n"
"    for(int i=0;i<7;i++){\n"
"      if(i >= u_hcCount-1) break;\n"
"      float p0 = u_hcStops[i].x;   float p1 = u_hcStops[i+1].x;\n"
"      if(ht>=p0 && ht<=p1){\n"
"        float t = (abs(p1-p0) > 1e-5) ? (ht-p0)/(p1-p0) : 0.0;\n"
"        col = mix(u_hcStops[i].yzw, u_hcStops[i+1].yzw, t);\n"
"      }\n"
"    }\n"
"  } else if(u_colorMode == 1){\n"
"    col = u_color;\n"
"  } else {\n"
"    col = a_normal;\n"
"  }\n"
"  v_color = col;\n"
"  v_normal = a_normal;\n"
"  v_texcoord = a_texcoord;\n"
"  gl_PointSize = 8.0;\n"  // [P3] axis-tip POINTS need an explicit size; the driver ignores fixed-function glPointSize when the VS does not write gl_PointSize
"  gl_Position = u_mvp * vec4(a_pos, 1.0);\n"
"}\n";

static const char *kTDGL_FS_LEGACY =
"varying vec3 v_color;\n"
"varying vec3 v_normal;\n"
"varying vec2 v_texcoord;\n"
"uniform int u_lit;\n"
"uniform vec3 u_lightDir;\n"
"uniform float u_ambient;\n"
"uniform sampler2D u_tex;\n"
"uniform int u_useTex;\n"
"void main(){\n"
"  vec4 c = vec4(v_color, 1.0);\n"
"  if(u_lit == 1){\n"
"    vec3 N = normalize(v_normal);\n"
"    if(!gl_FrontFacing) N = -N;\n"
"    float d = max(dot(N, normalize(u_lightDir)), 0.0);\n"
"    c.rgb *= (u_ambient + (1.0 - u_ambient) * d);\n"
"  }\n"
"  if(u_useTex == 1){\n"
"    float a = texture2D(u_tex, v_texcoord).a;\n"
"    c.a = a;\n"
"  } else {\n"
"    c.a = 1.0;\n"
"  }\n"
"  gl_FragColor = c;\n"
"}\n";

// [P3] Dedicated text shader. The AMD Radeon 610M driver mis-fetches EVERY
// non-position vertex attribute (texcoord/colour/normal) for triangle primitives,
// and dynamic per-glyph UNIFORM-ARRAY indexing (u_rect[g] via gl_VertexID) proved
// unreliable on this driver (the glyph quad rasterised to ZERO fragments even
// with a solid-colour fragment override and no GL error). The ONLY reliably
// fetched triangle attribute is the POSITION (location 0). We therefore pack
// EVERYTHING the glyph shader needs into the single a_pos vec4 = (ndc_x, ndc_y,
// u, v). The CPU builds 6 packed vertices per glyph in a dedicated VBO; the
// shader just unpacks them. No per-vertex texcoord, no uniform arrays, no
// gl_VertexID. This replicates the legacy wglUseFontBitmaps screen-aligned
// behaviour (text upright, fixed on-screen size, anchored at the projected 3D
// anchor). Separate program => a compile/link failure here cannot disable the
// main 3D scene.
static const char *kTDGL_TEXT_VS =
"#version 330 core\n"
// [P3] Screen-aligned text. Every glyph quad is 6 vertices in a dedicated VBO;
// each vertex carries (ndc_x, ndc_y, u, v) in the single a_pos attribute. The
// AMD Radeon 610M driver mis-fetches every non-position attribute for triangle
// primitives, so we pack UV into the position attribute (the only reliably
// fetched slot) and avoid per-vertex texcoord / gl_VertexID entirely.
"in vec4 a_pos;\n"            // xy = NDC corner (y-up), zw = atlas (u,v)
"out vec2 v_uv;\n"
"void main(){\n"
"  v_uv = a_pos.zw;\n"
"  gl_Position = vec4(a_pos.x, a_pos.y, 0.0, 1.0);\n"
"}\n";

static const char *kTDGL_TEXT_FS =
"#version 330 core\n"
"in vec2 v_uv;\n"
"uniform sampler2D u_tex;\n"
"uniform vec4 u_flat;\n"
"out vec4 fragColor;\n"
"void main(){\n"
"  // [P3] Sample the glyph-atlas ALPHA (coverage) and composite the flat text\n"
"  // colour over the scene. Blend (SRC_ALPHA, ONE_MINUS_SRC_ALPHA) is enabled by\n"
"  // the caller (GlFont::Draw3DText); transparent atlas texels leave the 3D\n"
  "  // scene untouched. UV arrives packed in a_pos.zw (loc 0) — never as a real\n"
"  // per-vertex texcoord attribute (AMD Radeon 610M mis-fetches those).\n"
"  float a = texture(u_tex, v_uv).a;\n"
"  fragColor = vec4(u_flat.rgb, u_flat.a * a);\n"
"}\n";

static GLuint TDCompile(GLenum type, const char *src)
{
    const char *srcs[1] = { (const char*)src };
    GLuint sh = pglCreateShader(type);
    pglShaderSource(sh, 1, srcs, NULL);
    pglCompileShader(sh);
    GLint ok=0; pglGetShaderiv(sh, kGL_COMPILE_STATUS, &ok);
    if(!ok)
    {
        char log[512]; pglGetShaderInfoLog(sh, 512, NULL, log);
        OutputDebugStringA("TDGL shader compile failed: ");
        OutputDebugStringA(log);
        char line[640]; _snprintf(line, 640, "[TDGL] SHADER COMPILE FAILED (type=%d): %s", (int)type, log);
        TDDiag(line);
    }
    else
    {
        TDDiag("[TDGL] shader compile OK");
    }
    return sh;
}

/* ----------------------------- CTDGL 实现 -------------------------------- */
CTDGL::CTDGL()
{
    m_mode = TD_MODELVIEW;
    m_cur = &m_model;
    m_curColor[0]=m_curColor[1]=m_curColor[2]=1.0f; m_curColor[3]=1.0f;
    m_curNormal[0]=0;m_curNormal[1]=0;m_curNormal[2]=1;
    m_pointSize=1.0f; m_lineWidth=1.0f;
    m_inBegin=false; m_beginMode=TD_TRIANGLES;
    m_capturing=false;
    m_shader=0; m_streamVBO=0; m_streamVAO=0;
    m_textShader=0; m_textVAO=0; m_textVBO=0;
    m_locMVP=m_locLit=m_locLightDir=m_locAmbient=0;
    m_locTex=0; m_locUseTex=0;
    m_locColorMode=m_locColor=m_locHcZExtent=m_locHcCount=m_locHcStops=0;
    m_shaderReady=false;
    m_coreProfile=false;
    m_colorMode=0; m_hcOn=false; m_hcZExtent=10.0f; m_hcCount=0;
    m_textShader=0; m_textLocFlat=0; m_textLocTex=0; m_textReady=false;
    m_curTexCoord[0]=0.0f; m_curTexCoord[1]=0.0f;
    m_lit=false; m_lightDir[0]=0;m_lightDir[1]=0;m_lightDir[2]=1; m_ambient=0.3f;
}

CTDGL::~CTDGL() { OnContextLost(); }

CTDGL &TDGL()
{
    static CTDGL s_inst;
    return s_inst;
}

bool CTDGL::InitShader()
{
    if(m_shaderReady) return true;
    TDLoadGLEx();
    if(!pglCreateShader)
    {
        TDDiag("[TDGL] InitShader ABORT: pglCreateShader=NULL (no GL2.0+ context / no current RC)");
        return false;
    }
    const char *vsSrc = m_coreProfile ? kTDGL_VS : kTDGL_VS_LEGACY;
    const char *fsSrc = m_coreProfile ? kTDGL_FS : kTDGL_FS_LEGACY;
    GLuint vs = TDCompile(kGL_VERTEX_SHADER, vsSrc);
    GLuint fs = TDCompile(kGL_FRAGMENT_SHADER, fsSrc);
    GLuint prog = pglCreateProgram();
    pglAttachShader(prog, vs); pglAttachShader(prog, fs);
    // [P2-5] Fix attribute locations so the hardcoded indices used by
    // VertexAttribPointer (0=pos,1=color,2=normal,3=texcoord) are guaranteed.
    if(pglBindAttribLocation)
    {
        // [P2] WORKAROUND for the AMD Radeon 610M driver: it mis-fetches the
        // per-vertex COLOUR attribute (a_color) for GL_TRIANGLES at every
        // location/offset tried (loc1@12, loc2@12, loc2@24, loc2@28, loc3@12),
        // though LINES/POINTS are fine. The NORMAL attribute (a_normal), however,
        // fetches correctly for triangles (verified via a normal-as-colour probe).
        // So the FINAL colour is delivered through the a_normal attribute slot
        // (loc2 @ offset 28, the empirically-proven-good combo) and CPU-baked
        // lighting is stored there too. a_color (loc3) is vestigial/unused.
        pglBindAttribLocation(prog, 0, "a_pos");
        pglBindAttribLocation(prog, 1, "a_texcoord");
        pglBindAttribLocation(prog, 2, "a_normal");
        pglBindAttribLocation(prog, 3, "a_color");
    }
    pglLinkProgram(prog);
    GLint ok=0; pglGetProgramiv(prog, kGL_LINK_STATUS, &ok);
    if(!ok)
    {
        char log[512]; pglGetProgramInfoLog(prog, 512, NULL, log);
        OutputDebugStringA("TDGL program link failed: ");
        OutputDebugStringA(log);
        char line[640]; _snprintf(line, 640, "[TDGL] PROGRAM LINK FAILED: %s", log);
        TDDiag(line);
        return false;
    }
    // [DEBUG] Record the live context identity so we know which profile actually
    // got created (core vs legacy fallback) and whether the chosen shader matched.
    {
        const char *ver  = (const char*)glGetString(GL_VERSION);
        const char *rndr = (const char*)glGetString(GL_RENDERER);
        char line[512];
        _snprintf(line, 512, "[TDGL] shader ready: profile=%s version=%s renderer=%s",
                  m_coreProfile?"CORE330":"LEGACY", ver?ver:"?", rndr?rndr:"?");
        TDDiag(line);
    }
    pglDeleteShader(vs); pglDeleteShader(fs);
    m_shader = prog;
    m_locMVP = pglGetUniformLocation(prog, "u_mvp");
    m_locLit = pglGetUniformLocation(prog, "u_lit");
    m_locLightDir = pglGetUniformLocation(prog, "u_lightDir");
    m_locAmbient = pglGetUniformLocation(prog, "u_ambient");
    m_locTex = pglGetUniformLocation(prog, "u_tex");
    m_locUseTex = pglGetUniformLocation(prog, "u_useTex");
    // [P2] Colour-delivery uniforms (workaround for the AMD Radeon 610M triangle
    // attribute-fetch bug: triangle primitives cannot read any per-vertex
    // attribute except position, so triangle colour is supplied as a uniform —
    // either a flat colour (axis planes) or a height-derived colormap (surface)).
    m_locColorMode = pglGetUniformLocation(prog, "u_colorMode");
    m_locColor     = pglGetUniformLocation(prog, "u_color");
    m_locHcZExtent = pglGetUniformLocation(prog, "u_hcZExtent");
    m_locHcCount   = pglGetUniformLocation(prog, "u_hcCount");
    m_locHcStops   = pglGetUniformLocation(prog, "u_hcStops");
    m_shaderReady = true;
    // [DEBUG] Log the REAL attribute/uniform locations the linker assigned so we
    // can confirm a_color really landed at location 1 (where the VAO feeds the
    // colour data). A mismatch would make triangles fetch the wrong attribute.
    {
        GLint aPos = pglGetAttribLocation(prog, "a_pos");
        GLint aCol = pglGetAttribLocation(prog, "a_color");
        GLint aNrm = pglGetAttribLocation(prog, "a_normal");
        GLint aTex = pglGetAttribLocation(prog, "a_texcoord");
        char l[420];
        _snprintf(l,420,"[TDGL] LOC a_pos=%d a_color=%d a_normal=%d a_texcoord=%d | u_mvp=%d u_lit=%d u_ambient=%d u_lightDir=%d u_tex=%d u_useTex=%d | u_colorMode=%d u_color=%d u_hcZExtent=%d u_hcCount=%d u_hcStops=%d",
            aPos,aCol,aNrm,aTex, m_locMVP,m_locLit,m_locAmbient,m_locLightDir,m_locTex,m_locUseTex, m_locColorMode,m_locColor,m_locHcZExtent,m_locHcCount,m_locHcStops);
        TDDiag(l);
    }
    return true;
}

void CTDGL::UseShader()
{
    if(!InitShader()) return;
    pglUseProgram(m_shader);
}

// [DEBUG] Consume + log any pending GL error with a phase tag, so we can localise
// which part of the frame first introduces GL_INVALID_ENUM etc. (core profile is
// strict and rejects legacy enums/state that the compatibility profile ignored).
void CTDGL::CheckErr(const char *tag)
{
    GLenum e = glGetError();
    if(e){ char l[160]; _snprintf(l,160,"[TDGL] GLERR %s=0x%04X",tag,(unsigned)e); TDDiag(l); }
}

void CTDGL::LogText(const char *msg)
{
    if(msg) TDDiag(msg);
}

// [DEBUG] Log the live GL context identity (profile flag + real version /
// renderer + whether GL2.0+ entry points resolved). Called once after the RC is
// made current so we know which branch InitializeOpenGL actually took.
void CTDGL::LogContext()
{
    TDLoadGLEx();
    const char *ver  = (const char*)glGetString(GL_VERSION);
    const char *rndr = (const char*)glGetString(GL_RENDERER);
    char line[512];
    _snprintf(line, 512, "[TDGL] context: m_coreProfile=%s glVersion=%s glRenderer=%s pglCreateShader=%s",
              m_coreProfile?"CORE330":"LEGACY", ver?ver:"?", rndr?rndr:"?", pglCreateShader?"Y":"N");
    TDDiag(line);
}

// [DEBUG] Log which InitializeOpenGL branch executed (core ARB vs legacy
// fallback) and the resulting RC handle, so we can correlate with the context
// identity that LogContext() records.
void CTDGL::LogInit(bool usedCoreARB, void *hRC)
{
    char line[256];
    _snprintf(line, 256, "[TDGL] InitializeOpenGL: branch=%s m_hGLRC=%p", usedCoreARB?"CORE_ARB":"LEGACY_FALLBACK", hRC);
    TDDiag(line);
}

void CTDGL::OnContextLost()
{
    if(m_streamVAO && pglDeleteVertexArrays) { pglDeleteVertexArrays(1, &m_streamVAO); m_streamVAO=0; }
    if(m_streamVBO && pglDeleteBuffers)      { pglDeleteBuffers(1, &m_streamVBO); m_streamVBO=0; }
    if(m_textVAO && pglDeleteVertexArrays)   { pglDeleteVertexArrays(1, &m_textVAO); m_textVAO=0; }
    if(m_textVBO && pglDeleteBuffers)        { pglDeleteBuffers(1, &m_textVBO); m_textVBO=0; }
    if(m_shader && pglDeleteProgram)         { pglDeleteProgram(m_shader); m_shader=0; }
    if(m_textShader && pglDeleteProgram)     { pglDeleteProgram(m_textShader); m_textShader=0; }
    m_shaderReady=false;
    m_textReady=false;
}

/* ----------------------------- 矩阵 -------------------------------------- */
void CTDGL::MatrixMode(TDMatrixMode mode) { m_mode = mode; m_cur = (mode==TD_PROJECTION)?&m_proj:&m_model; }
void CTDGL::LoadIdentity() { m_cur->Identity(); }
void CTDGL::PushMatrix() { m_modelStack.push_back(m_model); }
void CTDGL::PopMatrix()  { if(!m_modelStack.empty()){ m_model=m_modelStack.back(); m_modelStack.pop_back(); } }
void CTDGL::Translatef(float x,float y,float z){ TDMatTranslate(m_model,x,y,z); }
void CTDGL::Scalef(float x,float y,float z){ TDMatScale(m_model,x,y,z); }
void CTDGL::Rotatef(float a,float x,float y,float z){ TDMatRotate(m_model,a,x,y,z); }
void CTDGL::MultMatrixf(const float *m16){ TDMatMult(m_model,m16); }
void CTDGL::Ortho(float l,float r,float b,float t,float n,float f){ TDMatOrtho(m_proj,l,r,b,t,n,f); }
void CTDGL::Perspective(float fovy,float aspect,float zn,float zf)
{
    // [P2-7] GL 3.3 core profile removed the fixed-function projection matrix.
    // We only maintain the CPU projection stack; the emulator builds the MVP
    // (proj*model) on the CPU and uploads it as a uniform.
    TDMatPerspective(m_proj,fovy,aspect,zn,zf);
}

/* ----------------------------- 状态 -------------------------------------- */
void CTDGL::ClearColor(float r,float g,float b,float a){ m_curColor[0]=r;m_curColor[1]=g;m_curColor[2]=b;m_curColor[3]=a; glClearColor(r,g,b,a); TD3D11ClearColor(r,g,b,a); }
void CTDGL::Clear(GLbitfield mask){ if(TD3D11IsActive()){ TD3D11Clear(mask); return; } glClear(mask); }
void CTDGL::Color3f(float r,float g,float b){ m_curColor[0]=r;m_curColor[1]=g;m_curColor[2]=b;m_curColor[3]=1.0f; }
void CTDGL::Color4fv(const float *c){ m_curColor[0]=c[0];m_curColor[1]=c[1];m_curColor[2]=c[2];m_curColor[3]=c[3]; }
void CTDGL::Color3fv(const float *c){ Color3f(c[0],c[1],c[2]); }
void CTDGL::GetFloatv(GLenum pname, float *p)
{
    if(pname==GL_CURRENT_COLOR){ p[0]=m_curColor[0];p[1]=m_curColor[1];p[2]=m_curColor[2];p[3]=m_curColor[3]; }
    else if(pname==GL_LINE_WIDTH){ p[0]=m_lineWidth; }
    else glGetFloatv(pname, p);
}

void CTDGL::GetTextAnchorWindow(float &ndcx, float &ndcy, int &vpx, int &vpy)
{
    // The caller sets the text anchor via Translatef; the model matrix
    // translation column is that anchor in the space proj transforms. We return
    // its NDC position (ndcx,ndcy in [-1,1]) plus the viewport (for scaling
    // fixed-size text). Screen-aligned text is then built CPU-side in NDC.
    float t[3] = { m_model.m[12], m_model.m[13], m_model.m[14] };

    TDMat4 mvp = TDMatMul(m_proj, m_model);
    float cx = mvp.m[0]*t[0]+mvp.m[4]*t[1]+mvp.m[8]*t[2]+mvp.m[12];
    float cy = mvp.m[1]*t[0]+mvp.m[5]*t[1]+mvp.m[9]*t[2]+mvp.m[13];
    float cw = mvp.m[3]*t[0]+mvp.m[7]*t[1]+mvp.m[11]*t[2]+mvp.m[15];
    GLint vp[4]={0,0,1,1}; glGetIntegerv(GL_VIEWPORT, vp);
    vpx=vp[2]; vpy=vp[3];
    if(cw != 0.0f){ ndcx = cx/cw; ndcy = cy/cw; } else { ndcx=0.0f; ndcy=0.0f; }
}

/* ----------------------------- 即时模式 ---------------------------------- */
void CTDGL::Begin(TDPrimMode mode)
{
    if(m_inBegin) End();
    m_inBegin=true; m_beginMode=mode; m_batch.clear();
    // [P2-FIX] Do NOT reset the current normal here. In real (legacy) OpenGL the
    // current normal PERSISTS across glBegin/glEnd and is only changed by an
    // explicit glNormal* call. Resetting it to (0,0,1) on every Begin discarded
    // any normal set *before* Begin() (e.g. the axis-plane normals in
    // DrawFrame, which call Normal3f then Begin), breaking two-sided lighting
    // for any lit geometry whose callers follow that order. The initial default
    // (0,0,1) is still set in the constructor.
    UseShader();
}

void CTDGL::Vertex3f(float x,float y,float z)
{
    if(!m_inBegin) return;
    TDVertex v;
    v.x=x;v.y=y;v.z=z;
    v.r=m_curColor[0];v.g=m_curColor[1];v.b=m_curColor[2];
    v.nx=m_curNormal[0];v.ny=m_curNormal[1];v.nz=m_curNormal[2];
    v.tx=m_curTexCoord[0];v.ty=m_curTexCoord[1];
    m_batch.push_back(v);
}

void CTDGL::Normal3f(float x,float y,float z){ m_curNormal[0]=x;m_curNormal[1]=y;m_curNormal[2]=z; }

void CTDGL::TexCoord2f(float u,float v){ m_curTexCoord[0]=u; m_curTexCoord[1]=v; }

void CTDGL::BindTexture(GLuint tex)
{
    // [P2-5] Bind the text-atlas texture and switch the fragment shader into
    // texture-sampling mode. The sampler reads unit 0 (the GL default).
    UseShader();
    if(tex)
    {
        glBindTexture(GL_TEXTURE_2D, tex);
        if(m_locTex != -1)    pglUniform1i(m_locTex, 0);
        if(m_locUseTex != -1) pglUniform1i(m_locUseTex, 1);
    }
}

void CTDGL::UnbindTexture()
{
    // [P2-5] Leave texture-sampling mode. (The texture object itself is kept
    // bound; u_useTex==0 makes the sampler a no-op for subsequent draws.)
    if(m_shaderReady && m_locUseTex != -1) pglUniform1i(m_locUseTex, 0);
}

void CTDGL::End()
{
    if(!m_inBegin) return;
    m_inBegin=false;
    if(m_capturing)
    {
        TDGeomGroup g; g.mode=(GLenum)m_beginMode; g.offset=m_capture.size(); g.count=m_batch.size();
        g.pointSize=m_pointSize; g.lineWidth=m_lineWidth;
        m_capture.insert(m_capture.end(), m_batch.begin(), m_batch.end());
        m_captureGroups.push_back(g);
        m_batch.clear();
        return;
    }
    UploadAndDraw(m_batch, (GLenum)m_beginMode, true);
    m_batch.clear();
}

void CTDGL::Flush()
{
    if(m_inBegin) End();
}

/* --------------------------- 展开不可用在 core 的图元 -------------------- */
static void TDExpand(const std::vector<TDVertex> &v, GLenum mode, std::vector<TDVertex> &out, GLenum &outMode)
{
    outMode = mode;
    if(mode==GL_QUADS)
    {
        // [P2-DIAG] Emit two real GL_TRIANGLES (6 verts) per quad to test whether
        // the AMD Radeon 610M attribute-fetch anomaly is TRIANGLE_FAN-specific.
        // (v0,v1,v2) and (v0,v2,v3) keep the same winding as the previous FAN, so
        // face culling is preserved.
        out.reserve((v.size()/4)*6);
        for(size_t i=0; i+3<v.size(); i+=4)
        {
            out.push_back(v[i]);   out.push_back(v[i+1]); out.push_back(v[i+2]);
            out.push_back(v[i]);   out.push_back(v[i+2]); out.push_back(v[i+3]);
        }
        outMode = GL_TRIANGLES;
    }
    else if(mode==GL_QUAD_STRIP)
    {
        out.reserve((v.size()/2-1)*6);
        for(size_t i=0; i+3<v.size(); i+=2)
        {
            out.push_back(v[i]);   out.push_back(v[i+1]); out.push_back(v[i+3]);
            out.push_back(v[i]);   out.push_back(v[i+3]); out.push_back(v[i+2]);
        }
        outMode = GL_TRIANGLES;
    }
    else if(mode==GL_POLYGON)
    {
        out.reserve((v.size()-2)*3);
        for(size_t i=1; i+1<v.size(); ++i)
        {
            out.push_back(v[0]); out.push_back(v[i]); out.push_back(v[i+1]);
        }
        outMode = GL_TRIANGLES;
    }
}

void CTDGL::EnsureStreamVAO()
{
    if(!m_streamVAO && pglGenVertexArrays) pglGenVertexArrays(1, &m_streamVAO);
    if(!m_streamVBO && pglGenBuffers) pglGenBuffers(1, &m_streamVBO);
}

void CTDGL::UploadAndDraw(const std::vector<TDVertex> &v, GLenum mode, bool expandQuads)
{
    if(TD3D11IsActive()){ TD3D11DrawImmediate(v, mode); return; }
    if(v.empty()) return;
    CheckErr("UAD-pre");   // [DEBUG] error from base setup, if any, surfaces here
    EnsureStreamVAO();
    UseShader();
    std::vector<TDVertex> tmp; GLenum m = mode;
    if(expandQuads) TDExpand(v, mode, tmp, m);
    const TDVertex *data = (expandQuads && m==GL_TRIANGLES && !tmp.empty()) ? tmp.data() : v.data();
    size_t n = (expandQuads && m==GL_TRIANGLES && !tmp.empty()) ? tmp.size() : v.size();

    pglBindVertexArray(m_streamVAO);
    pglBindBuffer(kGL_ARRAY_BUFFER, m_streamVBO);
    pglBufferData(kGL_ARRAY_BUFFER, (ptrdiff_t)(n*sizeof(TDVertex)), data, kGL_STREAM_DRAW);
    const GLsizei stride = (GLsizei)sizeof(TDVertex);
    // Attribute locations fixed by BindAttribLocation: a_pos=0, a_texcoord=1,
    // a_normal=2 (carries COLOUR), a_color=3 (vestigial). Colour is FORCED to
    // offset 12 (the only slot that delivers correct per-vertex colour for
    // GL_TRIANGLES on this AMD Radeon 610M driver); layout: pos@0, colour@12,
    // normal@24, texcoord@40.
    pglVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, (void*)0);   // a_pos      @loc0 (offset 0)
    pglVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, stride, (void*)40);  // a_texcoord @loc1 (offset 40)
    pglVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, stride, (void*)12);  // a_normal   @loc2 (offset 12 = COLOUR)
    pglVertexAttribPointer(3, 3, GL_FLOAT, GL_FALSE, stride, (void*)24);  // a_color    @loc3 (offset 24 = vestigial normal)
    pglEnableVertexAttribArray(0);
    pglEnableVertexAttribArray(1);
    pglEnableVertexAttribArray(2);
    pglEnableVertexAttribArray(3);

    TDMat4 mvp = TDMatMul(m_proj, m_model);
    pglUniformMatrix4fv(m_locMVP, 1, GL_FALSE, mvp.m);
    pglUniform1i(m_locLit, m_lit?1:0);
    pglUniform3f(m_locLightDir, m_lightDir[0],m_lightDir[1],m_lightDir[2]);
    pglUniform1f(m_locAmbient, m_ambient);
    // [P2] Immediate-mode draws are LINES/POINTS overlays (and the legacy text
    // path); on this driver only position is reliable for triangles, but LINES and
    // POINTS fetch the per-vertex colour (carried through a_normal / loc2) fine,
    // so force per-vertex colour mode here.
    pglUniform1i(m_locColorMode, 0);

    // [P3] In GL core profile the VS gl_PointSize is ignored unless
    // GL_PROGRAM_POINT_SIZE is enabled; without it POINTS (axis-tip markers drawn
    // through the immediate-mode path) collapse to 1px and vanish.
    glEnable(0x8642); // GL_PROGRAM_POINT_SIZE
    glDrawArrays(m, 0, (GLsizei)n);
    pglBindVertexArray(0);
    static bool s_errLogged=false;
    if(!s_errLogged){ s_errLogged=true; GLenum e=glGetError();
        char l[480]; _snprintf(l,480,"[TDGL] first UploadAndDraw glGetError=0x%04X mode=%d n=%d\n  MVP =[%.3f,%.3f,%.3f,%.3f | %.3f,%.3f,%.3f,%.3f | %.3f,%.3f,%.3f,%.3f | %.3f,%.3f,%.3f,%.3f]\n  PROJ=[%.3f,%.3f,%.3f,%.3f | %.3f,%.3f,%.3f,%.3f | %.3f,%.3f,%.3f,%.3f | %.3f,%.3f,%.3f,%.3f]\n  MODEL=[%.3f,%.3f,%.3f,%.3f | %.3f,%.3f,%.3f,%.3f | %.3f,%.3f,%.3f,%.3f | %.3f,%.3f,%.3f,%.3f]",
            (unsigned)e,(int)m,(int)n,
            mvp.m[0],mvp.m[1],mvp.m[2],mvp.m[3], mvp.m[4],mvp.m[5],mvp.m[6],mvp.m[7], mvp.m[8],mvp.m[9],mvp.m[10],mvp.m[11], mvp.m[12],mvp.m[13],mvp.m[14],mvp.m[15],
            m_proj.m[0],m_proj.m[1],m_proj.m[2],m_proj.m[3], m_proj.m[4],m_proj.m[5],m_proj.m[6],m_proj.m[7], m_proj.m[8],m_proj.m[9],m_proj.m[10],m_proj.m[11], m_proj.m[12],m_proj.m[13],m_proj.m[14],m_proj.m[15],
            m_model.m[0],m_model.m[1],m_model.m[2],m_model.m[3], m_model.m[4],m_model.m[5],m_model.m[6],m_model.m[7], m_model.m[8],m_model.m[9],m_model.m[10],m_model.m[11], m_model.m[12],m_model.m[13],m_model.m[14],m_model.m[15]);
        TDDiag(l);
    }
}

/* ----------------------------- 捕获/回放 --------------------------------- */
void CTDGL::CaptureBegin() { m_capturing=true; m_capture.clear(); m_captureGroups.clear(); }
void CTDGL::CaptureEnd(TDCapturedGeom &g)
{
    m_capturing=false;
    g.verts.clear(); g.groups.clear();
    std::vector<TDVertex> tmp; GLenum om;
    for(size_t gi=0; gi<m_captureGroups.size(); ++gi)
    {
        GLenum mode = m_captureGroups[gi].mode;
        size_t off = m_captureGroups[gi].offset;
        size_t cnt = m_captureGroups[gi].count;
        if(mode==GL_QUADS || mode==GL_QUAD_STRIP || mode==GL_POLYGON)
        {
            std::vector<TDVertex> seg(m_capture.begin()+off, m_capture.begin()+off+cnt);
            tmp.clear();   // [P2-FIX] must clear between groups; TDExpand appends, so a stale buffer would accumulate across groups and corrupt offsets/counts
            TDExpand(seg, mode, tmp, om);
            TDGeomGroup ng; ng.mode=om; ng.offset=g.verts.size(); ng.count=tmp.size();
            g.verts.insert(g.verts.end(), tmp.begin(), tmp.end());
            // [P2] Snapshot this group's flat colour from the (CPU-correct) vertex
            // data. Triangle primitives cannot read per-vertex colour on the AMD
            // Radeon 610M driver, so the replay uses this uniform instead.
            if(ng.count>0 && ng.offset<g.verts.size()){
                const TDVertex &v0 = g.verts[ng.offset];
                ng.col[0]=v0.r; ng.col[1]=v0.g; ng.col[2]=v0.b;
            } else { ng.col[0]=ng.col[1]=ng.col[2]=1.0f; }
            g.groups.push_back(ng);
        }
        else
        {
            TDGeomGroup ng; ng.mode=mode; ng.offset=g.verts.size(); ng.count=cnt;
            g.verts.insert(g.verts.end(), m_capture.begin()+off, m_capture.begin()+off+cnt);
            // [P2] Snapshot this group's flat colour (used only when the group is
            // a triangle; LINES/POINTS read per-vertex colour directly).
            if(ng.count>0 && ng.offset<g.verts.size()){
                const TDVertex &v0 = g.verts[ng.offset];
                ng.col[0]=v0.r; ng.col[1]=v0.g; ng.col[2]=v0.b;
            } else { ng.col[0]=ng.col[1]=ng.col[2]=1.0f; }
            g.groups.push_back(ng);
        }
    }
    m_capture.clear(); m_captureGroups.clear();
    g.gpuValid=false;
    // [DIAG] Capture-time colour dump (read BEFORE any later zeroing of g.verts).
    // This tells us what colour each group's first vertex actually carried at
    // capture, vs the grp.col extracted for the flat-uniform path.
    {
        static bool s_capLogged=false;
        if(!s_capLogged){ s_capLogged=true;
            char h[140]; _snprintf(h,140,"[TDGL] CAPTURE verts=%d groups=%d",
                (int)g.verts.size(), (int)g.groups.size());
            TDDiag(h);
            for(size_t gi=0; gi<g.groups.size(); ++gi){
                const TDGeomGroup &grp = g.groups[gi];
                size_t o = grp.offset;
                float cr=0,cg=0,cb=0;
                if(o < g.verts.size()){ cr=g.verts[o].r; cg=g.verts[o].g; cb=g.verts[o].b; }
                char l[220]; _snprintf(l,220,
                    "  cg%d mode=0x%X off=%d cnt=%d capCol=(%.2f,%.2f,%.2f) grpCol=(%.2f,%.2f,%.2f)",
                    (int)gi,(unsigned)grp.mode,(int)grp.offset,(int)grp.count,
                    cr,cg,cb, grp.col[0],grp.col[1],grp.col[2]);
                TDDiag(l);
            }
        }
    }
}

void CTDGL::Replay(TDCapturedGeom &g, bool heightColor)
{
    if(TD3D11IsActive()){ TD3D11Replay(g, heightColor); return; }
    if(g.verts.empty()) return;
    UseShader();
    if(!g.gpuValid)
    {
        if(!g.vao && pglGenVertexArrays) pglGenVertexArrays(1, &g.vao);
        if(!g.vbo && pglGenBuffers) pglGenBuffers(1, &g.vbo);
        pglBindVertexArray(g.vao);

        // [P2] Single interleaved buffer. Attribute LOCATIONS are fixed by
        // BindAttribLocation (a_pos=0, a_texcoord=1, a_normal=2, a_color=3).
        // The AMD Radeon 610M driver mis-fetches per-vertex attributes on
        // GL_TRIANGLES/TRIANGLE_FAN when the data sits at offset >= 24. The
        // position (offset 0, loc0) and the offset-12 slot (loc2 / a_normal)
        // fetch correctly for triangles (proven by the legacy normal probe), so
        // colour is forced to offset 12 and delivered through a_normal (loc2).
        // The normal attribute is vestigial (lighting is CPU-baked into colour).
        // Layout: pos@0, colour@12, normal@24, pad@36, texcoord@40.
        pglBindBuffer(kGL_ARRAY_BUFFER, g.vbo);
        pglBufferData(kGL_ARRAY_BUFFER, (ptrdiff_t)(g.verts.size()*sizeof(TDVertex)), g.verts.data(), kGL_STATIC_DRAW);

        const GLsizei stride=(GLsizei)sizeof(TDVertex);
        pglBindBuffer(kGL_ARRAY_BUFFER, g.vbo);
        pglVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,stride,(void*)0);   // a_pos      @loc0 (offset 0)
        pglVertexAttribPointer(1,2,GL_FLOAT,GL_FALSE,stride,(void*)40);  // a_texcoord @loc1 (offset 40; unused for captured)
        pglVertexAttribPointer(2,3,GL_FLOAT,GL_FALSE,stride,(void*)12);  // a_normal   @loc2 (offset 12 = COLOUR)
        pglVertexAttribPointer(3,3,GL_FLOAT,GL_FALSE,stride,(void*)24);  // a_color    @loc3 (offset 24 = vestigial normal)
        pglEnableVertexAttribArray(0);
        pglEnableVertexAttribArray(1);
        pglEnableVertexAttribArray(2);
        pglEnableVertexAttribArray(3);
        pglBindVertexArray(0);
        g.gpuValid=true;
    }
    TDMat4 mvp = TDMatMul(m_proj, m_model);
    pglUniformMatrix4fv(m_locMVP, 1, GL_FALSE, mvp.m);
    pglUniform1i(m_locLit, m_lit?1:0);
    pglUniform3f(m_locLightDir, m_lightDir[0],m_lightDir[1],m_lightDir[2]);
    pglUniform1f(m_locAmbient, m_ambient);
    /* [WGRAD-FIX] Captured geometry never uses the glyph atlas, but the
       text path leaves u_useTex = 1 (atlas bound) from the previous
       frame. With blending now enabled for line smoothing, the stale
       sampler alpha (0 at the captured (0,0) texcoord) made every
       fragment fully transparent. Force the texture path off. */
    if(m_locUseTex != -1) pglUniform1i(m_locUseTex, 0);
    pglBindVertexArray(g.vao);
    // [DIAG] One-time PROJ/MODEL/MVP dump for the static replay to pin down the
    // 45x scale anomaly (MVP.m[0] ~2.378 vs expected ~0.07 from ortho over a
    // 1264px window). Runs once on the first static Replay call.
    {
        static bool s_mvpLogged=false;
        if(!s_mvpLogged){ s_mvpLogged=true;
            char l[480]; _snprintf(l,480,"[TDGL] Replay-Static MVP =[%.3f,%.3f,%.3f,%.3f | %.3f,%.3f,%.3f,%.3f | %.3f,%.3f,%.3f,%.3f | %.3f,%.3f,%.3f,%.3f]\n  PROJ=[%.3f,%.3f,%.3f,%.3f | %.3f,%.3f,%.3f,%.3f | %.3f,%.3f,%.3f,%.3f | %.3f,%.3f,%.3f,%.3f]\n  MODEL=[%.3f,%.3f,%.3f,%.3f | %.3f,%.3f,%.3f,%.3f | %.3f,%.3f,%.3f,%.3f | %.3f,%.3f,%.3f,%.3f]",
                mvp.m[0],mvp.m[1],mvp.m[2],mvp.m[3], mvp.m[4],mvp.m[5],mvp.m[6],mvp.m[7], mvp.m[8],mvp.m[9],mvp.m[10],mvp.m[11], mvp.m[12],mvp.m[13],mvp.m[14],mvp.m[15],
                m_proj.m[0],m_proj.m[1],m_proj.m[2],m_proj.m[3], m_proj.m[4],m_proj.m[5],m_proj.m[6],m_proj.m[7], m_proj.m[8],m_proj.m[9],m_proj.m[10],m_proj.m[11], m_proj.m[12],m_proj.m[13],m_proj.m[14],m_proj.m[15],
                m_model.m[0],m_model.m[1],m_model.m[2],m_model.m[3], m_model.m[4],m_model.m[5],m_model.m[6],m_model.m[7], m_model.m[8],m_model.m[9],m_model.m[10],m_model.m[11], m_model.m[12],m_model.m[13],m_model.m[14],m_model.m[15]);
            TDDiag(l);
        }
    }
    // [DIAG] Print every group's REAL offset/count/mode plus the colour of the
    // group's first vertices, from BOTH the CPU source (g.verts) and the GPU
    // colour buffer (g.vbo readback). This settles whether the plane group's
    // stored vertices actually carry 0.8 (data correct -> attribute-fetch bug)
    // or whether the plane group's offset points at 0.2-coloured vertices (data
    // wrong -> offset/capture bug). Logs static (call 0) and surface (call 1).
    {
        static int s_diagCall=0;
            if(s_diagCall < 2)
            {
                s_diagCall++;
                std::vector<float> vb;
                if(pglGetBufferSubData){ vb.resize(g.verts.size()*12); pglBindBuffer(kGL_ARRAY_BUFFER, g.vbo); pglGetBufferSubData(kGL_ARRAY_BUFFER,0,(ptrdiff_t)(vb.size()*sizeof(float)), vb.data()); }
                char hdr[256]; _snprintf(hdr,256,"[TDGL] Replay#%d groups=%d verts=%d lit=%d",
                    s_diagCall,(int)g.groups.size(),(int)g.verts.size(), m_lit?1:0);
                TDDiag(hdr);
                for(size_t gi=0; gi<g.groups.size(); ++gi)
                {
                    const TDGeomGroup &grp = g.groups[gi];
                    size_t o = grp.offset;
                    float gr=0,gg=0,gb=0;
                    if(o < g.verts.size() && !vb.empty()){ gr=vb[o*12+3]; gg=vb[o*12+4]; gb=vb[o*12+5]; }
                    char l[460]; int off=0;
                    off+=_snprintf(l+off,460-off,"  g%d mode=0x%X off=%d cnt=%d | pos v%d=(%.1f,%.1f,%.1f) | cap cpu=(%.2f,%.2f,%.2f) | gpu=(%.2f,%.2f,%.2f) | grpCol=(%.2f,%.2f,%.2f)",
                        (int)gi,(unsigned)grp.mode,(int)grp.offset,(int)grp.count,
                        (int)o, g.verts[o].x,g.verts[o].y,g.verts[o].z,
                        (int)o, g.verts[o].r,g.verts[o].g,g.verts[o].b,
                        (int)o, gr,gg,gb, grp.col[0],grp.col[1],grp.col[2]);
                    TDDiag(l);
                }
            }
        }
    // [P3] In GL core profile the vertex shader's gl_PointSize is ignored unless
    // GL_PROGRAM_POINT_SIZE is enabled; without it axis-tip POINTS collapse to 1px.
    /* [WGRAD] Enable blending for the group loop. Safe since [WGRAD-FIX]
       forces u_useTex = 0 (all captured fragments carry alpha = 1), so
       opaque geometry composites unchanged. State restored below. */
    bool wgradBlendWas = IsEnabled(GL_BLEND);
    if(!wgradBlendWas){ Enable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); }
    glEnable(0x8642); // GL_PROGRAM_POINT_SIZE
    /* [WGRAD-FIX2] The base draw enables CullFace(GL_FRONT) for the surface
       fill. The static axis walls are front-facing from the default view,
       so GL_FRONT culling silently discarded every wall quad (masked for
       years by the wall colour being nearly identical to the background).
       Walls must be visible from any view angle: disable culling for the
       static (non-heightColor) replay and restore it afterwards. */
    bool wgradCullWas = IsEnabled(GL_CULL_FACE);
    if(!heightColor && wgradCullWas) Disable(GL_CULL_FACE);
    for(size_t i=0;i<g.groups.size();++i)
    {
        const TDGeomGroup &grp = g.groups[i];
        // [P2] Per-group colour mode. The AMD Radeon 610M driver mis-fetches every
        // per-vertex attribute except position for triangle primitives, so:
        //  - triangle groups use a UNIFORM colour: a flat colour (axis planes) or,
        //    when heightColor is requested (the surface fill), a height-derived
        //    colormap computed in the shader from a_pos.z;
        //  - LINES / POINTS groups read the per-vertex colour carried through the
        //    a_normal (loc2) attribute, which the driver fetches correctly.
        bool isTri = (grp.mode==GL_TRIANGLES || grp.mode==GL_TRIANGLE_STRIP || grp.mode==GL_TRIANGLE_FAN);
        if(isTri && heightColor)
        {
            pglUniform1i(m_locColorMode, 2);
            pglUniform1f(m_locHcZExtent, m_hcZExtent);
            pglUniform1i(m_locHcCount, m_hcCount);
            if(m_locHcStops != -1 && pglUniform4fv)
                pglUniform4fv(m_locHcStops, m_hcCount, m_hcStops);
        }
        else if(isTri)
        {
            pglUniform1i(m_locColorMode, 1);
            pglUniform3f(m_locColor, grp.col[0], grp.col[1], grp.col[2]);
        }
        else
        {
            pglUniform1i(m_locColorMode, 0);
        }
        PointSize(grp.pointSize);
        LineWidth(grp.lineWidth);
        // [P3] Axis-tip POINTS are drawn first in the static replay and sit on the
        // co-planar floor plane; with depth test on, the floor (drawn later at
        // equal depth) overwrites them. Disable depth for point groups so the
        // markers survive. (Points are never face-culled, so cull state is moot.)
        bool isPoint = (grp.mode == GL_POINTS);
        if(isPoint){
            Disable(GL_DEPTH_TEST);   // points sit on the co-planar floor; keep them visible
            static bool s_ptLogged=false;
            if(!s_ptLogged && grp.count>0 && grp.offset<g.verts.size()){
                s_ptLogged=true;
                const TDVertex &pv = g.verts[grp.offset];
                TDMat4 mvp = TDMatMul(m_proj, m_model);
                float cx=mvp.m[0]*pv.x+mvp.m[4]*pv.y+mvp.m[8]*pv.z+mvp.m[12];
                float cy=mvp.m[1]*pv.x+mvp.m[5]*pv.y+mvp.m[9]*pv.z+mvp.m[13];
                float cz=mvp.m[2]*pv.x+mvp.m[6]*pv.y+mvp.m[10]*pv.z+mvp.m[14];
                float cw=mvp.m[3]*pv.x+mvp.m[7]*pv.y+mvp.m[11]*pv.z+mvp.m[15];
                char l[240]; _snprintf(l,240,
                    "[TDGL] POINT g%d pos=(%.1f,%.1f,%.1f) clip=(%.2f,%.2f,%.2f,%.3f) ndc=(%.2f,%.2f,%.2f) col=(%.2f,%.2f,%.2f)",
                    (int)i, pv.x,pv.y,pv.z, cx,cy,cz,cw,
                    cw!=0?cx/cw:cx, cw!=0?cy/cw:cy, cw!=0?cz/cw:cz, pv.r,pv.g,pv.b);
                TDDiag(l);
            }
        }
        glDrawArrays(grp.mode, (GLint)grp.offset, (GLsizei)grp.count);
        if(isPoint) Enable(GL_DEPTH_TEST);
    }
    if(!wgradBlendWas) Disable(GL_BLEND);
    if(!heightColor && wgradCullWas) Enable(GL_CULL_FACE);
    pglBindVertexArray(0);
    static bool s_errLogged=false;
    if(!s_errLogged){ s_errLogged=true; GLenum e=glGetError(); if(e){ char l[128]; _snprintf(l,128,"[TDGL] first Replay glGetError=0x%04X groups=%d",(unsigned)e,(int)g.groups.size()); TDDiag(l);} }
}

void CTDGL::FreeCaptured(TDCapturedGeom &g)
{
    TD3D11FreeCaptured(g);
    if(g.vao && pglDeleteVertexArrays) { pglDeleteVertexArrays(1,&g.vao); g.vao=0; }
    if(g.vbo && pglDeleteBuffers) { pglDeleteBuffers(1,&g.vbo); g.vbo=0; }
    if(g.ebo && pglDeleteBuffers) { pglDeleteBuffers(1,&g.ebo); g.ebo=0; }
    g.gpuValid=false;
}

void CTDGL::SetLighting(bool on, float dx, float dy, float dz, float ambient)
{
    m_lit=on; m_lightDir[0]=dx;m_lightDir[1]=dy;m_lightDir[2]=dz; m_ambient=ambient;
    TD3D11SetLighting(on, dx, dy, dz, ambient);
}

void CTDGL::GetLighting(bool &on, float &dx, float &dy, float &dz, float &amb) const
{
    on = m_lit;
    dx = m_lightDir[0]; dy = m_lightDir[1]; dz = m_lightDir[2];
    amb = m_ambient;
}

// [P2] Colour-delivery control. The AMD Radeon 610M driver mis-fetches every
// per-vertex attribute except position for triangle primitives, so triangle
// colour is delivered as a uniform instead of a per-vertex attribute.
void CTDGL::SetColorMode(int mode) { m_colorMode = mode; TD3D11SetColorMode(mode); }
void CTDGL::SetFlatColor(float r, float g, float b) { m_flat[0]=r; m_flat[1]=g; m_flat[2]=b; TD3D11SetFlatColor(r,g,b); }
void CTDGL::SetHeightColor(bool on, float zExtent, int count, const float stops[][4])
{
    m_hcOn = on;
    m_hcZExtent = zExtent;
    m_hcCount = (count<0)?0:((count>8)?8:count);
    if(stops){
        for(int i=0;i<m_hcCount;++i){
            m_hcStops[i*4+0]=stops[i][0];
            m_hcStops[i*4+1]=stops[i][1];
            m_hcStops[i*4+2]=stops[i][2];
            m_hcStops[i*4+3]=stops[i][3];
        }
    }
    TD3D11SetHeightColor(on, zExtent, m_hcCount, stops);
}

// [P2] Text glyph program: see the kTDGL_TEXT_VS/FS notes. Built lazily; if it
// fails to compile/link the text simply does not draw (the main 3D scene is
// unaffected because this is a separate program).
bool CTDGL::InitTextShader()
{
    if(m_textReady) return true;
    TDLoadGLEx();
    if(!pglCreateShader) return false;
    GLuint vs = TDCompile(kGL_VERTEX_SHADER, kTDGL_TEXT_VS);
    GLuint fs = TDCompile(kGL_FRAGMENT_SHADER, kTDGL_TEXT_FS);
    GLuint prog = pglCreateProgram();
    pglAttachShader(prog, vs); pglAttachShader(prog, fs);
    // [P3] Force a_pos to location 0 so the packed (ndc_x,ndc_y,u,v) attribute
    // lands in the only reliably-fetched slot on the AMD Radeon 610M driver.
    if(pglBindAttribLocation) pglBindAttribLocation(prog, 0, "a_pos");
    pglLinkProgram(prog);
    GLint ok=0; pglGetProgramiv(prog, kGL_LINK_STATUS, &ok);
    if(!ok)
    {
        char log[512]; pglGetProgramInfoLog(prog, 512, NULL, log);
        char line[640]; _snprintf(line, 640, "[TDGL] TEXT PROGRAM LINK FAILED: %s", log);
        TDDiag(line);
        pglDeleteShader(vs); pglDeleteShader(fs);
        return false;
    }
    pglDeleteShader(vs); pglDeleteShader(fs);
    m_textShader = prog;
    m_textLocFlat = pglGetUniformLocation(prog, "u_flat");
    m_textLocTex  = pglGetUniformLocation(prog, "u_tex");
    m_textReady = true;
    char ll[384]; _snprintf(ll,384,"[TDGL] text uniforms: a_pos(loc0) flat=%d tex=%d",
        (int)m_textLocFlat,(int)m_textLocTex);
    TDDiag(ll);
    TDDiag("[TDGL] text shader ready (packed-a_pos)");
    return true;
}

void CTDGL::DrawTextGlyphs(const float *rects, const float *uvs, int count, GLuint tex, const float color[4])
{
    if(count <= 0) return;
    if(!InitTextShader()) return;
    // [P3] Build packed per-glyph vertices: each glyph = 6 vertices, each vertex
    // = (ndc_x, ndc_y, u, v). Everything rides in the single a_pos vec4 (loc 0),
    // the only attribute the AMD Radeon 610M fetches reliably for triangles. No
    // uniform arrays, no gl_VertexID.
    int n = (count > kTDGL_MAX_TEXT_GLYPHS) ? kTDGL_MAX_TEXT_GLYPHS : count;
    std::vector<float> vbuf;
    vbuf.reserve((size_t)n*6*4);
    for(int i=0;i<n;++i)
    {
        float x0=rects[i*4+0], y0=rects[i*4+1], x1=rects[i*4+2], y1=rects[i*4+3];
        float u0=uvs[i*4+0],   v0=uvs[i*4+1],   u1=uvs[i*4+2],   v1=uvs[i*4+3];
        // corners: 0=TL(x0,y0) 1=BL(x0,y1) 2=BR(x1,y1) 3=TR(x1,y0); two tris (0,1,2),(0,2,3)
        // tri 1
        vbuf.push_back(x0); vbuf.push_back(y0); vbuf.push_back(u0); vbuf.push_back(v0);
        vbuf.push_back(x0); vbuf.push_back(y1); vbuf.push_back(u0); vbuf.push_back(v1);
        vbuf.push_back(x1); vbuf.push_back(y1); vbuf.push_back(u1); vbuf.push_back(v1);
        // tri 2
        vbuf.push_back(x0); vbuf.push_back(y0); vbuf.push_back(u0); vbuf.push_back(v0);
        vbuf.push_back(x1); vbuf.push_back(y1); vbuf.push_back(u1); vbuf.push_back(v1);
        vbuf.push_back(x1); vbuf.push_back(y0); vbuf.push_back(u1); vbuf.push_back(v0);
    }
    // Ensure a dedicated text VAO/VBO (separate from the stream VAO used by the
    // 3D geometry so the attribute layout never interferes).
    if(!m_textVAO && pglGenVertexArrays) pglGenVertexArrays(1, &m_textVAO);
    if(!m_textVBO && pglGenBuffers)      pglGenBuffers(1, &m_textVBO);
    pglUseProgram(m_textShader);
    // [P3] Query the REAL a_pos attribute location (do NOT assume 0 — the linker
    // may assign a different slot, which would leave the position attribute bound
    // to a disabled/unfed location and collapse the quad to a point/degenerate).
    GLint aPosLoc = pglGetAttribLocation(m_textShader, "a_pos");
    if(aPosLoc < 0) aPosLoc = 0;
    pglBindVertexArray(m_textVAO);
    pglBindBuffer(kGL_ARRAY_BUFFER, m_textVBO);
    pglBufferData(kGL_ARRAY_BUFFER, (ptrdiff_t)(vbuf.size()*sizeof(float)), vbuf.data(), kGL_STREAM_DRAW);
    pglVertexAttribPointer(aPosLoc, 4, GL_FLOAT, GL_FALSE, (GLsizei)(4*sizeof(float)), (void*)0);  // a_pos = (ndc_x,ndc_y,u,v)
    pglEnableVertexAttribArray(aPosLoc);
    // [P3] The base draw leaves CullFace(GL_FRONT) enabled. The text glyph
    // triangles are CCW front-faces, so leaving cull on would cull every glyph
    // (this is why no labels/ticks/title appeared). Disable cull + depth so
    // text is always legible over the 3D scene and not z-fought by the floor.
    bool cullOn  = IsEnabled(GL_CULL_FACE);
    bool depthOn = IsEnabled(GL_DEPTH_TEST);
    Disable(GL_CULL_FACE);
    Disable(GL_DEPTH_TEST);
    // [P3] Screen-aligned text: positions are already in NDC (computed CPU-side);
    // the shader emits clip coords directly. No model matrix / viewport needed.
    if(tex){
        glBindTexture(GL_TEXTURE_2D, tex);
        if(m_textLocTex != -1) pglUniform1i(m_textLocTex, 0);
    }
    if(m_textLocFlat != -1) pglUniform4fv(m_textLocFlat, 1, color);
    glDrawArrays(GL_TRIANGLES, 0, n*6);
    GLenum te = glGetError();
    if(te){ char le[160]; _snprintf(le,160,"[TDGL] text draw glGetError=0x%04X n=%d progActive=%d vao=%u vbo=%u",(unsigned)te,n,(int)(m_textShader?1:0),(unsigned)m_textVAO,(unsigned)m_textVBO); TDDiag(le); }
    pglBindVertexArray(0);
    if(cullOn)  Enable(GL_CULL_FACE);
    if(depthOn) Enable(GL_DEPTH_TEST);
}

/* [TICK3D] Snapshot the current model-view-projection (column major, OpenGL
   layout). Used by CGlFont::Draw3DText to project glyph quad corners so the
   text is drawn oriented and scaled inside the 3D scene, like the legacy
   wglUseFontOutlines geometry path. */
void CTDGL::GetMVP(float m16[16])
{
    TDMat4 mvp = TDMatMul(m_proj, m_model);
    for(int i = 0; i < 16; ++i) m16[i] = mvp.m[i];
}

/* [TICK3D] Same packed-a_pos text path as DrawTextGlyphs, but each glyph is a
   full quadrilateral given by FOUR explicit NDC corners (TL, BL, BR, TR;
   8 floats per glyph). This lets the CPU project rotated/scaled glyph quads
   so 3D text follows the scene orientation instead of staying screen-aligned. */
void CTDGL::DrawTextGlyphs3D(const float *quads, const float *uvs, int count, GLuint tex, const float color[4])
{
    if(TD3D11IsActive()){ TD3D11DrawText(quads, uvs, count, tex, color); return; }
    if(count <= 0) return;
    if(!InitTextShader()) return;
    int n = (count > kTDGL_MAX_TEXT_GLYPHS) ? kTDGL_MAX_TEXT_GLYPHS : count;
    std::vector<float> vbuf;
    vbuf.reserve((size_t)n*6*4);
    for(int i=0;i<n;++i)
    {
        const float *q = quads + i*8;   /* TL, BL, BR, TR (x,y) pairs */
        float u0=uvs[i*4+0],   v0=uvs[i*4+1],   u1=uvs[i*4+2],   v1=uvs[i*4+3];
        /* tri 1: TL, BL, BR */
        vbuf.push_back(q[0]); vbuf.push_back(q[1]); vbuf.push_back(u0); vbuf.push_back(v0);
        vbuf.push_back(q[2]); vbuf.push_back(q[3]); vbuf.push_back(u0); vbuf.push_back(v1);
        vbuf.push_back(q[4]); vbuf.push_back(q[5]); vbuf.push_back(u1); vbuf.push_back(v1);
        /* tri 2: TL, BR, TR */
        vbuf.push_back(q[0]); vbuf.push_back(q[1]); vbuf.push_back(u0); vbuf.push_back(v0);
        vbuf.push_back(q[4]); vbuf.push_back(q[5]); vbuf.push_back(u1); vbuf.push_back(v1);
        vbuf.push_back(q[6]); vbuf.push_back(q[7]); vbuf.push_back(u1); vbuf.push_back(v0);
    }
    if(!m_textVAO && pglGenVertexArrays) pglGenVertexArrays(1, &m_textVAO);
    if(!m_textVBO && pglGenBuffers)      pglGenBuffers(1, &m_textVBO);
    pglUseProgram(m_textShader);
    GLint aPosLoc = pglGetAttribLocation(m_textShader, "a_pos");
    if(aPosLoc < 0) aPosLoc = 0;
    pglBindVertexArray(m_textVAO);
    pglBindBuffer(kGL_ARRAY_BUFFER, m_textVBO);
    pglBufferData(kGL_ARRAY_BUFFER, (ptrdiff_t)(vbuf.size()*sizeof(float)), vbuf.data(), kGL_STREAM_DRAW);
    pglVertexAttribPointer(aPosLoc, 4, GL_FLOAT, GL_FALSE, (GLsizei)(4*sizeof(float)), (void*)0);
    pglEnableVertexAttribArray(aPosLoc);
    bool cullOn  = IsEnabled(GL_CULL_FACE);
    bool depthOn = IsEnabled(GL_DEPTH_TEST);
    Disable(GL_CULL_FACE);
    Disable(GL_DEPTH_TEST);
    if(tex){
        glBindTexture(GL_TEXTURE_2D, tex);
        if(m_textLocTex != -1) pglUniform1i(m_textLocTex, 0);
    }
    if(m_textLocFlat != -1) pglUniform4fv(m_textLocFlat, 1, color);
    glDrawArrays(GL_TRIANGLES, 0, n*6);
    pglBindVertexArray(0);
    if(cullOn)  Enable(GL_CULL_FACE);
    if(depthOn) Enable(GL_DEPTH_TEST);
}

} // namespace NsCChart
