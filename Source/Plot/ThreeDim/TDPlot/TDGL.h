/*============================================================================*/
/*  TDGL.h  —  CChart 3D 现代化渲染抽象层 (P2)                                  */
/*                                                                            */
/*  目标：把 ThreeDim 的即时模式 / 显示列表 / 求值器 / GDI 字体等废弃 GL 调用    */
/*        统一到 VBO/VAO + 着色器路径，为 GL 3.3 core 迁移做准备。              */
/*                                                                            */
/*  设计要点：                                                                */
/*  1) 矩阵仅维护 CPU 栈；仿真器用 CPU MVP(=proj*model)做 GPU 变换。          */
/*     [P2-7 已完成] 原"双维护(转发真实 GL 矩阵栈)"的代码已删除——GL 3.3 core  */
/*     不再提供固定功能矩阵栈，全部由 CPU 栈接管，MVP 经 uniform 上传。         */
/*  2) 即时模式仿真器：glBegin/glVertex/... 累积为模型空间顶点，tdglEnd 用      */
/*     MVP uniform 一次性 VBO 绘制。支持捕获/回放(替代显示列表缓存)。           */
/*  3) 着色器：MVP + 逐顶点颜色 + 可选 Lambert 光照(u_lit)。                   */
/*============================================================================*/
#ifndef TDGL_H
#define TDGL_H

#include <windows.h>
#include <gl/gl.h>
#include <vector>

namespace NsCChart {

// ---- 4x4 列主序矩阵 (与 OpenGL 一致) ----
struct TDMat4
{
    float m[16];
    TDMat4() { Identity(); }
    void Identity();
};

TDMat4 TDMatMul(const TDMat4 &a, const TDMat4 &b);          // a*b (列主序后乘语义)
void   TDMatTranslate(TDMat4 &cur, float x, float y, float z);
void   TDMatRotate(TDMat4 &cur, float angDeg, float x, float y, float z);
void   TDMatScale(TDMat4 &cur, float x, float y, float z);
void   TDMatMult(TDMat4 &cur, const float *m16);            // cur = cur * m (列主序)
void   TDMatOrtho(TDMat4 &p, float l, float r, float b, float t, float n, float f);
void   TDMatPerspective(TDMat4 &p, float fovyDeg, float aspect, float zNear, float zFar);

// ---- Vertex layout: position(3) + colour(3) + normal(3) + pad(1) + texcoord(2) ----
// [P2] Colour sits at OFFSET 12, carried through attribute location 2 (a_normal).
// Reason: the AMD Radeon 610M driver mis-fetches per-vertex attributes on
// GL_TRIANGLES / GL_TRIANGLE_FAN when the data lives at offset >= 24. The
// position slot (offset 0, loc0) and the slot at offset 12 (loc2 / a_normal)
// fetch correctly for triangles (proven by the legacy normal probe); every
// higher offset we tried (24, 28, 40) returns garbage for triangle primitives
// while LINES/POINTS are unaffected. Therefore colour is forced to offset 12 and
// delivered via the a_normal attribute (loc2), whose data is now the colour. The
// normal attribute itself is no longer consumed by the shader — lighting is
// CPU-baked into the colour — so the original normal slot is safely repurposed.
// alpha is dropped (the shader uses a vec3 colour). Stride stays 48 (12 floats).
struct TDVertex
{
    float x,y,z;     // offset 0  (position)
    float r,g,b;     // offset 12 (colour)  — delivered via a_normal (loc2)
    float nx,ny,nz;  // offset 24 (normal, vestigial; lighting is baked out)
    float pad;       // offset 36
    float tx,ty;     // offset 40 (texcoord)
};

// ---- 捕获几何（替代显示列表缓存） ----
struct TDGeomGroup
{
    GLenum  mode;     // 该分段的原生图元
    size_t  offset;   // 在 verts 中的起始索引
    size_t  count;    // 顶点数
    float   pointSize;// 该分段生效的 glPointSize (显示列表会编入)
    float   lineWidth;// 该分段生效的 glLineWidth
    float   col[3];   // 该分段（单色批次）的平面色；用于三角形几何的 u_color
};

struct TDCapturedGeom
{
    std::vector<TDVertex> verts;
    std::vector<TDGeomGroup> groups;
    GLuint   vbo;
    GLuint   ebo;      // [P2] index buffer — captured geometry is drawn with glDrawElements
                       //      (sequential indices) to bypass an AMD Radeon 610M attribute-
                       //      fetch anomaly that mangles per-vertex colour for GL_TRIANGLES
                       //      when drawn via glDrawArrays. Points/lines are unaffected.
    GLuint   vao;
    bool     gpuValid;
    TDCapturedGeom() : vbo(0), ebo(0), vao(0), gpuValid(false) {}
};

// ---- 绘制模式 (镜像 GL 枚举，避免依赖顺序) ----
enum TDPrimMode
{
    TD_POINTS = GL_POINTS,
    TD_LINES = GL_LINES,
    TD_LINE_STRIP = GL_LINE_STRIP,
    TD_LINE_LOOP = GL_LINE_LOOP,
    TD_TRIANGLES = GL_TRIANGLES,
    TD_TRIANGLE_STRIP = GL_TRIANGLE_STRIP,
    TD_TRIANGLE_FAN = GL_TRIANGLE_FAN,
    TD_QUADS = GL_QUADS,
    TD_QUAD_STRIP = GL_QUAD_STRIP,
    TD_POLYGON = GL_POLYGON
};

// ---- 矩阵模式 ----
enum TDMatrixMode { TD_MODELVIEW = GL_MODELVIEW, TD_PROJECTION = GL_PROJECTION };

// Max glyphs handed to the gl_VertexID text shader in a single draw call (the
// per-glyph uniform arrays in kTDGL_TEXT_VS are sized to match).
const int kTDGL_MAX_TEXT_GLYPHS = 256;

/* [FIX 3D-DX1] internal D3D11 3D backend hooks (no public API/export). */
bool TD3D11IsActive();
bool TD3D11BeginFrame(HDC hDC, const RECT &rect);
void TD3D11EndFrame(HDC hDC, const RECT &rect);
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
void TD3D11UploadTexture(GLuint key, int w, int h, const void *rgba);
bool TD3D11HasTexture(GLuint key);

class CTDGL
{
public:
    CTDGL();
    ~CTDGL();

    // 上下文 / 着色器
    bool InitShader();                 // 编译并链接着色器 (GLSL 330 core)
    void UseShader();                  // 绑定着色器
    void SetLighting(bool on, float dx, float dy, float dz, float ambient); // 着色器 Lambert 光照
    void SetCoreProfile(bool core) { m_coreProfile = core; }  // [P2-7] record active context profile
    void LogContext();                  // [DEBUG] log live GL context identity
    void LogInit(bool usedCoreARB, void *hRC); // [DEBUG] log InitializeOpenGL branch + RC handle
    void CheckErr(const char *tag);     // [DEBUG] log pending GL error with phase tag
    void LogText(const char *msg);      // [DEBUG] log an arbitrary diagnostic line
    void GetLighting(bool &on, float &dx, float &dy, float &dz, float &amb) const; // [P2-5] 供文本等临时切换光照的调用方恢复状态
    void SetViewport(int x, int y, int w, int h) { glViewport(x,y,w,h); if(TD3D11IsActive()) TD3D11SetViewport(x,y,w,h); }

    // 矩阵（双维护：CPU 栈 + 转发真实 GL）
    void MatrixMode(TDMatrixMode m);
    void LoadIdentity();
    void PushMatrix();
    void PopMatrix();
    void Translatef(float x, float y, float z);
    void Scalef(float x, float y, float z);
    void Rotatef(float angDeg, float x, float y, float z);
    void MultMatrixf(const float *m16);
    void Ortho(float l, float r, float b, float t, float n, float f);
    void Perspective(float fovyDeg, float aspect, float zNear, float zFar);

    // 状态
    void ClearColor(float r, float g, float b, float a);
    void Clear(GLbitfield mask);
    void Enable(GLenum cap)  { glEnable(cap); if(TD3D11IsActive()) TD3D11Enable(cap); }
    void Disable(GLenum cap) { glDisable(cap); if(TD3D11IsActive()) TD3D11Disable(cap); }
    bool IsEnabled(GLenum cap){ return TD3D11IsActive() ? TD3D11IsEnabled(cap) : (glIsEnabled(cap)!=0); }
    void CullFace(GLenum m)  { glCullFace(m); if(TD3D11IsActive()) TD3D11CullFace(m); }
    void DepthFunc(GLenum f) { glDepthFunc(f); if(TD3D11IsActive()) TD3D11DepthFunc(f); }
    void Hint(GLenum t, GLenum m) { glHint(t, m); }
    void Color3f(float r, float g, float b);
    void Color4fv(const float *c);
    void Color3fv(const float *c);

    // 纹理（文本图集，P2-5）
    void TexCoord2f(float u, float v);
    void BindTexture(GLuint tex);    // 绑定图集纹理并开启采样
    void UnbindTexture();            // 关闭采样

    // [P2] Colour control. The AMD Radeon 610M driver mis-fetches every vertex
    // attribute except position (loc0) for triangle primitives, so colour is
    // delivered as a uniform (flat, or derived from height in the shader) rather
    // than a per-vertex attribute for any GL_TRIANGLES / TRIANGLE_FAN geometry.
    void SetColorMode(int mode);          // 0=per-vertex(a_normal) 1=flat(u_color) 2=height-map
    void SetFlatColor(float r, float g, float b);
    void SetHeightColor(bool on, float zExtent, int count, const float stops[][4]);

    void PointSize(float s)  { m_pointSize = s; glPointSize(s); if(TD3D11IsActive()) TD3D11PointSize(s); }
    void LineWidth(float w)  { m_lineWidth = w; glLineWidth(w); if(TD3D11IsActive()) TD3D11LineWidth(w); }
    void GetFloatv(GLenum pname, float *params);
    // [P3] Project the current model-space origin (the text anchor set by the
    // caller's Translatef) to WINDOW PIXELS, so text can be drawn screen-aligned
    // at a fixed pixel size (replicating the legacy wglUseFontBitmaps behaviour).
    // Returns (wx,wy) in window pixels (y-down) and the viewport size (vpx,vpy).
    void GetTextAnchorWindow(float &wx, float &wy, int &vpx, int &vpy);
    /* [TICK3D] Full model-view-projection for CPU-side glyph corner projection. */
    void GetMVP(float m16[16]);

    // 即时模式仿真
    void Begin(TDPrimMode mode);
    void Vertex3f(float x, float y, float z);
    void Vertex3fv(const float *v) { Vertex3f(v[0],v[1],v[2]); }
    void Normal3f(float x, float y, float z);
    void End();                         // 把累积顶点用 MVP 一次性绘制
    void Flush();                       // 绘制当前挂起批次(若 Begin 已调用)

    // 捕获/回放（替代显示列表）
    void CaptureBegin();                // Begin 之后调用：顶点进捕获缓冲而非立即绘制
    void CaptureEnd(TDCapturedGeom &g); // 结束捕获，写入 g.verts/mode
    void Replay(TDCapturedGeom &g, bool heightColor = false); // 上传并绘制(用当前 MVP)；heightColor=true 时三角形组用高度色图
    void FreeCaptured(TDCapturedGeom &g); // 释放 g 的 VBO/VAO (RC 丢失时)

    // [P3] Text rendering. The AMD Radeon 610M driver mis-fetches every
    // non-position vertex attribute for triangle primitives, so each glyph is
    // supplied as 6 packed vertices (ndc_x, ndc_y, u, v) packed into the single
    // a_pos vec4 (location 0 — the only reliably-fetched slot). No per-vertex
    // texcoord, no uniform arrays, no gl_VertexID.
    bool InitTextShader();
    void DrawTextGlyphs(const float *rects, const float *uvs, int count, GLuint tex, const float color[4]);
    /* [TICK3D] Glyph quads given as FOUR explicit NDC corners (8 floats: TL,BL,BR,TR)
       so text can be drawn rotated/scaled with the 3D scene. */
    void DrawTextGlyphs3D(const float *quads, const float *uvs, int count, GLuint tex, const float color[4]);
    bool UsingCoreProfile() const { return m_coreProfile; }

    // RC 丢失时释放所有 GPU 资源
    void OnContextLost();

private:
    void EnsureStreamVAO();
    void UploadAndDraw(const std::vector<TDVertex> &v, GLenum mode, bool expandQuads);

    TDMat4 m_model;                    // 当前 modelview 栈顶
    std::vector<TDMat4> m_modelStack;
    TDMat4 m_proj;
    TDMatrixMode m_mode;                // 当前矩阵目标
    TDMat4 *m_cur;                     // 指向 m_model 或 m_proj

    float m_curColor[4];
    float m_curNormal[3];
    float m_curTexCoord[2];
    float m_pointSize;
    float m_lineWidth;

    bool  m_lit;
    float m_lightDir[3];
    float m_ambient;

    bool  m_inBegin;
    TDPrimMode m_beginMode;
    std::vector<TDVertex> m_batch;      // 即时模式累积
    std::vector<TDVertex> m_capture;    // 捕获缓冲
    bool  m_capturing;
    std::vector<TDGeomGroup> m_captureGroups;

    GLuint m_shader;
    GLuint m_streamVBO;
    GLuint m_streamVAO;
    GLuint m_textShader;     // [P3] separate packed-a_pos glyph program
    GLuint m_textVAO;        // [P3] dedicated glyph VAO (packed a_pos)
    GLuint m_textVBO;        // [P3] dedicated glyph VBO (stream)
    GLint  m_textLocFlat;    // [P3] u_flat (text colour) location
    GLint  m_textLocTex;     // [P3] u_tex (atlas) location
    bool   m_textReady;
    GLint  m_locMVP;
    GLint  m_locLit;
    GLint  m_locLightDir;
    GLint  m_locAmbient;

    // [P2] colour-delivery state (workaround for the AMD triangle attribute bug)
    int   m_colorMode;        // 0 per-vertex(a_normal) 1 flat(u_color) 2 height-map
    float m_flat[3];
    bool  m_hcOn;
    float m_hcZExtent;
    int   m_hcCount;
    float m_hcStops[8*4];     // up to 8 stops: pos,r,g,b
    GLint  m_locColorMode;
    GLint  m_locColor;
    GLint  m_locHcZExtent;
    GLint  m_locHcCount;
    GLint  m_locHcStops;
    GLint  m_locTex;        // [P2-5] 图集采样器
    GLint  m_locUseTex;     // [P2-5] 是否启用纹理采样
    bool   m_shaderReady;
    bool   m_coreProfile;   // [P2-7] true when the active GL context is a 3.3 core profile
};

// 全局单例（单线程绘制假设，与旧 GL 一致）
CTDGL &TDGL();

} // namespace NsCChart

#endif // TDGL_H
