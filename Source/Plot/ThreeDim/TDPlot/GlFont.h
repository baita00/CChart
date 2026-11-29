#pragma once

#include <windows.h>
#include <tchar.h>

#include <string>
#include <vector>
#include <map>
#include <gl/gl.h>
using namespace std;

namespace NsCChart{

// [P2-5] Texture-atlas text renderer. Replaces the legacy wglUseFontBitmaps /
// wglUseFontOutlines display-list path (and the glBitmap / glRasterPos GDI path)
// with a single RGBA glyph atlas. Each codepoint is rasterised once via GDI
// GetGlyphOutline (GGO_GRAY8_BITMAP) and drawn as a textured quad through the
// TDGL shader pipeline (MVP + per-vertex colour + atlas alpha). No display
// lists, no wglUseFont*, no glBitmap ¡ª all of which are removed in GL 3.3 core.
//
// Glyph metrics are stored in model units where 1 em == 1.0, matching the old
// wglUseFontOutlines scaling, so the existing placement math (Get3DLength /
// Get3DHeight combined with TDGL().Translatef in the callers) is unchanged.
class CGlFont
{
protected:
	LOGFONT	m_lfFont;
	float	m_fExtrusion;   // retained for API compatibility (unused by the atlas path)

	struct SGlyph
	{
		int   px0, py0, px1, py1;   // pixel rect in the atlas (top-down rows)
		float mfOriginX;            // glyph origin offset, model units (em = 1)
		float mfOriginY;            // top of black box above baseline, model units
		float mfAdvance;            // cell increment along +x, model units
	};
	std::map<WCHAR, SGlyph> m_mapGlyph;

	std::vector<BYTE> m_atlasRGBA;  // CPU atlas pixels (RGBA, top-down)
	int   m_atlasW, m_atlasH;       // atlas dimensions
	int   m_curX, m_curY, m_rowH;   // shelf packer cursor
	GLuint m_atlasTex;              // GPU texture (RC-bound)
	bool  m_atlasDirty;             // CPU atlas changed -> needs (re)upload
	bool  m_atlasGPUValid;
	float m_emScale;                // 1 / (ascent+descent) at atlas scale
	bool  m_emValid;

	bool  BuildFontMetrics();                       // compute m_emScale from m_lfFont
	bool  GetOrBuildGlyph(WCHAR ch, SGlyph &out);   // rasterise if missing
	bool  EnsureAtlasSpace(int w, int h);           // grow atlas if needed
	void  GrowAtlas(bool growWidth);                // double one dimension
	void  UploadAtlas();                            // (re)upload CPU atlas to GPU

	static void StringToCodepoints(const TCHAR *str, std::vector<WCHAR> &out);

public:
	CGlFont() { m_fExtrusion = 0.05f; ResetAtlas(); }
	CGlFont(const LOGFONT &lf);
	~CGlFont();

	void	ResetAtlas();                 // free GPU tex + clear CPU atlas/maps
	void	InvalidateGlyphCache();       // [RC loss / font change] full reset

	bool	InitFont(const TCHAR *fontName);
	bool	InitFont(LOGFONT &lf);

	LOGFONT	GetLogFont();

	// [P2-5] Texture-atlas text. Draw3DText emits textured quads through the
	// TDGL shader (MVP + per-vertex colour + atlas alpha). Returns the string
	// advance (model units) so callers can position following text.
	float	Draw3DText(const TCHAR *str);
	float	Get3DLength(const TCHAR *str);
	float	Get3DHeight();

	float	GetExtrusion() {return this->m_fExtrusion;}
	void	SetExtrusion(float extrusion) {this->m_fExtrusion = extrusion;}
};

//Namespace end
}
