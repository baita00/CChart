/*============================================================================*/
/*  GlFont.cpp  —  [P2-5] texture-atlas text renderer for CChart 3D            */
/*                                                                            */
/*  Replaces the legacy wglUseFontBitmaps / wglUseFontOutlines display-list    */
/*  path (and the glBitmap/glRasterPos GDI path) with a single RGBA glyph      */
/*  atlas. Each codepoint is rasterised once via GDI GetGlyphOutline          */
/*  (GGO_GRAY8_BITMAP) and drawn as a textured quad through the TDGL shader    */
/*  pipeline. No display lists, no wglUseFont*, no glBitmap — all removed in   */
/*  GL 3.3 core.                                                              */
/*============================================================================*/
#include "GlFont.h"
#include "TDGL.h"
#include <gl/gl.h>
#include <gl/glu.h>
#include <vector>
#include <map>
#include <algorithm>

using namespace NsCChart;

// Atlas supersampling factor: glyphs are rasterised at this multiple of the
// requested font size for crisper edges; the model-space size is unaffected
// because both the glyph metrics and the quad size are divided by the same
// (scaled) em height.
static const int kAtlasSuperSample = 4;
static const int kAtlasMinW  = 256;
static const int kAtlasMinH  = 256;
static const int kAtlasMaxW  = 4096;
static const int kAtlasMaxH  = 4096;

// GL 1.2+ enumerant not present in the 1.1 gl.h we compile against.
static const GLint kGL_CLAMP_TO_EDGE = 0x812F;

// Build a clean ASCII/Unicode codepoint list from a TCHAR string. Under ANSI
// builds we go through CP_ACP (handles GBK lead/trail bytes correctly); under
// Unicode the string is already a WCHAR sequence.
void CGlFont::StringToCodepoints(const TCHAR *str, std::vector<WCHAR> &out)
{
    out.clear();
    if(!str) return;
#ifdef _UNICODE
    const WCHAR *p = (const WCHAR*)str;
    while(*p) { out.push_back(*p); ++p; }
#else
    int n = (int)strlen(str);
    if(n <= 0) return;
    int wn = MultiByteToWideChar(CP_ACP, 0, str, n, NULL, 0);
    if(wn <= 0) return;
    std::vector<WCHAR> buf(wn + 1, 0);
    MultiByteToWideChar(CP_ACP, 0, str, n, buf.data(), wn);
    for(int i = 0; i < wn; ++i) out.push_back(buf[i]);
#endif
}

CGlFont::CGlFont(const LOGFONT &lf)
{
    m_lfFont = lf;
    m_fExtrusion = 0.05f;
    ResetAtlas();
}

CGlFont::~CGlFont()
{
    ResetAtlas();
}

void CGlFont::ResetAtlas()
{
    // Release the RC-bound GPU texture (GL 1.1 call; a no-op if no RC is current).
    if(m_atlasTex)
    {
        glDeleteTextures(1, &m_atlasTex);
        m_atlasTex = 0;
    }
    m_atlasW = kAtlasMinW;
    m_atlasH = kAtlasMinH;
    m_atlasRGBA.assign((size_t)m_atlasW * m_atlasH * 4, 0);
    m_curX = 1; m_curY = 1; m_rowH = 0;
    m_atlasDirty = false;
    m_atlasGPUValid = false;
    m_mapGlyph.clear();
    m_emScale = 1.0f;
    m_emValid = false;
}

void CGlFont::InvalidateGlyphCache()
{
    // [RC loss / font change] Full reset: drop the GPU texture and the CPU
    // glyph cache so the next draw rebuilds everything in the (possibly new) RC.
    ResetAtlas();
}

LOGFONT CGlFont::GetLogFont()
{
    return m_lfFont;
}

bool CGlFont::InitFont(LOGFONT &lf)
{
    m_lfFont = lf;
    InvalidateGlyphCache();
    return true;
}

bool CGlFont::InitFont(const TCHAR *fontName)
{
    HFONT hFont = CreateFont(
        -16,                                    //< lfHeight 字体高度
        0,                                      //< lfWidth 字体宽度
        0,                                      //< lfEscapement 文本行角度
        0,                                      //< lfOrientation 字符角度
        FW_BOLD,                                //< lfWeight 字重
        FALSE,                                  //< lfItalic 斜体
        FALSE,                                  //< lfUnderline 下划线
        FALSE,                                  //< lfStrikeOut 删除线
        GB2312_CHARSET,                         //< lfCharSet 字符集
        OUT_TT_PRECIS,                          //< lfOutPrecision 输出精度
        CLIP_DEFAULT_PRECIS,                    //< lfClipPrecision 剪辑精度
        ANTIALIASED_QUALITY,                    //< lfQuality 输出质量
        FF_DONTCARE|DEFAULT_PITCH,              //< lfPitchAndFamily
        fontName);                              //< lfFaceName 字体名
    if(!hFont)
    {
        return false;
    }
    else
    {
        GetObject(hFont,sizeof(LOGFONT),&m_lfFont);
        DeleteObject(hFont);
        InvalidateGlyphCache();
        return true;
    }
}

bool CGlFont::BuildFontMetrics()
{
    if(m_emValid) return true;
    HDC hDC = ::CreateCompatibleDC(NULL);
    if(!hDC) return false;
    LOGFONT lf = m_lfFont;
    if(lf.lfHeight == 0) lf.lfHeight = -16;
    if(lf.lfHeight > 0) lf.lfHeight = -lf.lfHeight;   // ensure negative (pixel) height
    lf.lfHeight *= kAtlasSuperSample;
    lf.lfWidth  *= kAtlasSuperSample;
    HFONT hFont = CreateFontIndirect(&lf);
    if(!hFont) { ::DeleteDC(hDC); return false; }
    HFONT hOld = (HFONT)SelectObject(hDC, hFont);
    if(!hOld) { DeleteObject(hFont); ::DeleteDC(hDC); return false; }
    TEXTMETRIC tm;
    GetTextMetrics(hDC, &tm);
    int emPx = tm.tmAscent + tm.tmDescent;
    if(emPx <= 0) emPx = 1;
    m_emScale = 1.0f / (float)emPx;
    SelectObject(hDC, hOld);
    DeleteObject(hFont);
    ::DeleteDC(hDC);
    m_emValid = true;
    return true;
}

void CGlFont::GrowAtlas(bool growWidth)
{
    int nw = m_atlasW, nh = m_atlasH;
    if(growWidth) nw = (nw < kAtlasMaxW) ? (nw * 2) : nw;
    else          nh = (nh < kAtlasMaxH) ? (nh * 2) : nh;
    if(nw == m_atlasW && nh == m_atlasH) return;   // already at cap
    int oldW = m_atlasW, oldH = m_atlasH;
    std::vector<BYTE> nb((size_t)nw * nh * 4, 0);
    // copy existing rows (top-down) preserving absolute glyph pixel rects
    for(int y = 0; y < oldH; ++y)
        memcpy(&nb[(size_t)y * nw * 4], &m_atlasRGBA[(size_t)y * oldW * 4], (size_t)oldW * 4);
    m_atlasRGBA.swap(nb);
    m_atlasW = nw; m_atlasH = nh;
    m_atlasDirty = true;   // texture content changed -> re-upload
}

bool CGlFont::EnsureAtlasSpace(int w, int h)
{
    int guard = 0;
    while(m_atlasW < m_curX + w && m_atlasW < kAtlasMaxW) { GrowAtlas(true); if(++guard > 32) break; }
    guard = 0;
    while(m_atlasH < m_curY + h && m_atlasH < kAtlasMaxH) { GrowAtlas(false); if(++guard > 32) break; }
    if(m_atlasW < m_curX + w || m_atlasH < m_curY + h)return false;   /* [FIX G-14] no space */
    return true;
}

bool CGlFont::GetOrBuildGlyph(WCHAR ch, SGlyph &out)
{
    std::map<WCHAR, SGlyph>::iterator it = m_mapGlyph.find(ch);
    if(it != m_mapGlyph.end()) { out = it->second; return true; }

    if(!BuildFontMetrics()) return false;

    HDC hDC = ::CreateCompatibleDC(NULL);
    if(!hDC) return false;
    LOGFONT lf = m_lfFont;
    if(lf.lfHeight == 0) lf.lfHeight = -16;
    if(lf.lfHeight > 0) lf.lfHeight = -lf.lfHeight;
    lf.lfHeight *= kAtlasSuperSample;
    lf.lfWidth  *= kAtlasSuperSample;
    HFONT hFont = CreateFontIndirect(&lf);
    if(!hFont) { ::DeleteDC(hDC); return false; }
    HFONT hOld = (HFONT)SelectObject(hDC, hFont);
    if(!hOld) { DeleteObject(hFont); ::DeleteDC(hDC); return false; }

    GLYPHMETRICS gm;
    MAT2 mat = { {0,1}, {0,0}, {0,0}, {0,1} };   // identity (x right, y up)
    // First call: query buffer size only.
    DWORD needed = GetGlyphOutlineW(hDC, ch, GGO_GRAY8_BITMAP, &gm, 0, NULL, &mat);
    if(needed == GDI_ERROR) { SelectObject(hDC,hOld); DeleteObject(hFont); ::DeleteDC(hDC); return false; }
    int bbW = (int)gm.gmBlackBoxX;
    int bbH = (int)gm.gmBlackBoxY;
    int pitch = (bbW + 3) & ~3;                 // GGO_GRAY8 rows are DWORD-aligned
    if(bbW <= 0 || bbH <= 0)                    // whitespace glyphs: still advance
    {
        SGlyph g;
        g.px0 = g.py0 = g.px1 = g.py1 = 0;
        g.mfOriginX = (float)gm.gmptGlyphOrigin.x * m_emScale;
        g.mfOriginY = -(float)gm.gmptGlyphOrigin.y * m_emScale;
        g.mfAdvance = (float)gm.gmCellIncX * m_emScale;
        m_mapGlyph[ch] = g;
        SelectObject(hDC, hOld); DeleteObject(hFont); ::DeleteDC(hDC);
        out = g; return true;
    }
    std::vector<BYTE> buf((size_t)pitch * bbH, 0);
    DWORD got = GetGlyphOutlineW(hDC, ch, GGO_GRAY8_BITMAP, &gm, (DWORD)buf.size(), buf.data(), &mat);
    if(got == GDI_ERROR) { SelectObject(hDC,hOld); DeleteObject(hFont); ::DeleteDC(hDC); return false; }

    // Shelf-pack into the atlas (1px transparent padding) with growth as needed.
    int gw = bbW + 1, gh = bbH + 1;
    if(!EnsureAtlasSpace(gw, gh)){ SelectObject(hDC,hOld); DeleteObject(hFont); ::DeleteDC(hDC); return false; }   /* [FIX G-14] */
    int ax = m_curX, ay = m_curY;
    for(int y = 0; y < bbH; ++y)
    {
        const BYTE *src = &buf[(size_t)y * pitch];
        for(int x = 0; x < bbW; ++x)
        {
            BYTE a = src[x];
            size_t di = ((size_t)(ay + y) * m_atlasW + (ax + x)) * 4;
            m_atlasRGBA[di + 0] = 255;
            m_atlasRGBA[di + 1] = 255;
            m_atlasRGBA[di + 2] = 255;
            m_atlasRGBA[di + 3] = a;
        }
    }
    m_curX += gw;
    if(gh > m_rowH) m_rowH = gh;

    SGlyph g;
    g.px0 = ax; g.py0 = ay; g.px1 = ax + bbW; g.py1 = ay + bbH;
    g.mfOriginX = (float)gm.gmptGlyphOrigin.x * m_emScale;
    g.mfOriginY = -(float)gm.gmptGlyphOrigin.y * m_emScale;  // GDI y-down -> GL y-up
    g.mfAdvance = (float)gm.gmCellIncX * m_emScale;
    m_mapGlyph[ch] = g;
    m_atlasDirty = true;

    SelectObject(hDC, hOld);
    DeleteObject(hFont);
    ::DeleteDC(hDC);
    out = g;
    return true;
}

void CGlFont::UploadAtlas()
{
    if(m_atlasRGBA.empty()) return;
    if(!m_atlasTex) glGenTextures(1, &m_atlasTex);
    glBindTexture(GL_TEXTURE_2D, m_atlasTex);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, kGL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, kGL_CLAMP_TO_EDGE);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, m_atlasW, m_atlasH, 0,
                GL_RGBA, GL_UNSIGNED_BYTE, m_atlasRGBA.data());
    TD3D11UploadTexture(m_atlasTex, m_atlasW, m_atlasH, m_atlasRGBA.data());
    m_atlasDirty = false;
    m_atlasGPUValid = true;
}

float CGlFont::Draw3DText(const TCHAR *str)
{
    if(!str || _tcslen(str) <= 0) return 0.0f;

    std::vector<WCHAR> cps;
    StringToCodepoints(str, cps);
    if(cps.empty()) return 0.0f;

    // Build any missing glyphs (rasterise into the CPU atlas).
    std::vector<SGlyph> glyphs;
    glyphs.reserve(cps.size());
    for(size_t i = 0; i < cps.size(); ++i)
    {
        SGlyph g;
        if(!GetOrBuildGlyph(cps[i], g)) continue;
        glyphs.push_back(g);
    }
    if(glyphs.empty()) return 0.0f;

    // Upload the atlas to the GPU if it changed.
    if(m_atlasDirty || !m_atlasGPUValid || (TD3D11IsActive() && !TD3D11HasTexture(m_atlasTex))) UploadAtlas();

    float penX = 0.0f;
    for(size_t i = 0; i < glyphs.size(); ++i)
        penX += glyphs[i].mfAdvance;

    if(m_atlasTex == 0) return penX;   // nothing to sample -> skip draw, keep layout

    // Save/restore blend + lighting so text does not perturb the caller's state
    // (the line/surface plots draw geometry AFTER the base FinalDraw's text).
    bool blendOn = TDGL().IsEnabled(GL_BLEND);
    TDGL().Enable(GL_BLEND);
    if(!TD3D11IsActive()) glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    bool wasLit; float lx, ly, lz, la;
    TDGL().GetLighting(wasLit, lx, ly, lz, la);
    TDGL().SetLighting(false, 0.0f, 0.0f, 1.0f, 1.0f);   // flat-coloured text

    // [P2] Build per-glyph model rect (x0,y0,x1,y1) and atlas rect (u0,v0,u1,v1).
    // The AMD Radeon 610M driver mis-fetches the per-vertex texcoord (and every
    // non-position attribute) for triangle primitives, so the old per-vertex
    // position+texcoord quad path cannot work. The gl_VertexID glyph shader
    // reconstructs the 6 corner vertices from these uniform arrays instead.
    float color[4];
    TDGL().GetFloatv(GL_CURRENT_COLOR, color);
    color[3] = 1.0f;   // [P3] text must be opaque. The source colours (e.g. m_fvAxisColor)
                       // carry alpha 0, which made every glyph fully transparent (invisible).

    /* [TICK3D] True 3D-oriented text: project each glyph quad's four model-space
       corners through the current MVP (exactly what the legacy
       wglUseFontOutlines geometry did), then feed the resulting NDC corners
       to the packed-a_pos text shader (the only triangle path the AMD
       Radeon 610M driver fetches reliably). Text now rotates and scales with
       the scene, hugging the axes at every view angle. */
    float mvp[16];
    TDGL().GetMVP(mvp);
    std::vector<float> rects, uvs;
    rects.reserve(glyphs.size()*8);
    uvs.reserve(glyphs.size()*4);
    penX = 0.0f;
    for(size_t i = 0; i < glyphs.size(); ++i)
    {
        const SGlyph &g = glyphs[i];
        float localLeft = penX + g.mfOriginX;                 /* model x (rightward) */
        float topY  = -g.mfOriginY;                           /* model y-up: top above baseline */
        float gw  = (g.px1 - g.px0) * m_emScale;
        float gh  = (g.py1 - g.py0) * m_emScale;
        float botY = topY - gh;                               /* model y-up: bottom */
        /* quad corners in the caller's local frame (z = 0 plane):
           TL, BL, BR, TR */
        const float loc[4][2] = {
            { localLeft,      topY },
            { localLeft,      botY },
            { localLeft + gw, botY },
            { localLeft + gw, topY },
        };
        float ndc[4][2];
        bool vis = true;
        for(int k = 0; k < 4; ++k)
        {
            float cx = mvp[0]*loc[k][0] + mvp[4]*loc[k][1] + mvp[12];
            float cy = mvp[1]*loc[k][0] + mvp[5]*loc[k][1] + mvp[13];
            float cw = mvp[3]*loc[k][0] + mvp[7]*loc[k][1] + mvp[15];
            if(cw < 1e-6f && cw > -1e-6f){ vis = false; break; }   /* behind/at camera */
            ndc[k][0] = cx / cw;
            ndc[k][1] = cy / cw;
        }
        float u0 = ((float)g.px0 + 0.5f) / (float)m_atlasW;
        float u1 = ((float)g.px1 - 0.5f) / (float)m_atlasW;
        float v0 = ((float)g.py0 + 0.5f) / (float)m_atlasH;
        float v1 = ((float)g.py1 - 0.5f) / (float)m_atlasH;
        if(vis)
        {
            for(int k = 0; k < 4; ++k)
            {
                rects.push_back(ndc[k][0]); rects.push_back(ndc[k][1]);
            }
            uvs.push_back(u0);   uvs.push_back(v0);   uvs.push_back(u1);   uvs.push_back(v1);
        }
        penX += g.mfAdvance;
    }
    /* [TICK3D] Glyph count can now differ from cps.size() when glyphs are
       clipped behind the camera; rebuild the chunk list from rects. */
    size_t nGlyphs = rects.size() / 8;
    // Draw in chunks bounded by the shader's per-glyph uniform-array size.
    const int kMaxGlyphs = kTDGL_MAX_TEXT_GLYPHS;
    for(size_t base = 0; base < nGlyphs; base += (size_t)kMaxGlyphs)
    {
        int cnt = (int)(nGlyphs - base);
        if(cnt > kMaxGlyphs) cnt = kMaxGlyphs;
        TDGL().DrawTextGlyphs3D(rects.data() + base*8, uvs.data() + base*4, cnt, m_atlasTex, color);
    }

    TDGL().SetLighting(wasLit, lx, ly, lz, la);
    if(!blendOn) TDGL().Disable(GL_BLEND);

    return penX;
}

float CGlFont::Get3DLength(const TCHAR *str)
{
    if(!str || _tcslen(str) <= 0) return 0.0f;
    std::vector<WCHAR> cps;
    StringToCodepoints(str, cps);
    float len = 0.0f;
    for(size_t i = 0; i < cps.size(); ++i)
    {
        SGlyph g;
        if(GetOrBuildGlyph(cps[i], g)) len += g.mfAdvance;
    }
    return len;
}

float CGlFont::Get3DHeight()
{
    // Reference glyph height (matches the old wglUseFontOutlines gmfBlackBoxY).
    static const WCHAR kRef[3] = { 'a', 'A', 0 };
    for(int i = 0; i < 2; ++i)
    {
        SGlyph g;
        if(GetOrBuildGlyph(kRef[i], g))
        {
            if(g.py1 > g.py0) return (g.py1 - g.py0) * m_emScale;
        }
    }
    return 0.7f;   // fallback if neither reference glyph rasterises
}
