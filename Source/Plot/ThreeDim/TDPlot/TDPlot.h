/*============================================================================*/
/*                                                                            */
/*                            C O P Y R I G H T                               */
/*                                                                            */
/*                       (C) Copyright 2006-2024 by                           */
/*                              Yang Guojun                                   */
/*                           All Rights Reserved                              */
/*                                                                            */
/*      The author assumes no responsibility for the use or reliability of    */
/*      his software.                                                         */
/*                                                                            */
/*============================================================================*/
////////////////////////////////////////////////////////////////////////////////
//                                  版权申明                                  //
//                         版权所有(C)2006-2024，杨国君                       //
//                                保留所有权利                                //
////////////////////////////////////////////////////////////////////////////////
/* ############################################################################################################################## */

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Three Dimension plot use the OpenGL API to draw on the screen

#pragma once

#include "../../Basic/CChartNameSpace.h"
#include "../../Basic/MyArchive.h"
#include "../../Basic/MyString.h"
#include "../../Basic/Axis.h"

#include <gl/gl.h>
#include <gl/glu.h>
//#include <gl/glaux.h>
#pragma comment(lib, "opengl32.lib")
#pragma comment(lib, "glu32.lib")
//#pragma comment(lib, "glaux.lib")

#include "GlFont.h"
#include "TDQuat.h"   // [P1-E] quaternion view-orientation helpers
#include "TDGL.h"     // [P2]   modern VBO/shader rendering abstraction

Declare_Namespace_CChart

class CTDPlot
{
public:
	CTDPlot();
	~CTDPlot();

	void			SetDefaults();

	DECLARE_SETTING_FUNCS(CTDPlot);
	DECLARE_MYSERIAL(CTDPlot);

protected:
	CAxis			*m_pAxes[3];

	GLfloat			m_fvBkgndColor[4];
	GLfloat			m_fvFrameColor[4];
	GLfloat			m_fvAxisPlaneColor[4];
	GLfloat			m_fvAxisColor[4];
	GLfloat			m_fvTickLabelColor[4];

public:
	GLfloat			m_pfOffset[3];
	GLfloat			m_pfLen[3];
	GLfloat			m_qRot[4];	// [P1-E] view orientation quaternion (x,y,z,w);
								// replaces the legacy Euler angles m_pfAngle[3].

	DECLARE_FIELD_GENE(GLfloat, ZCompressFactor, f);

protected:
	DECLARE_FIELD_BOOL_V(bool, Perspective, b);
	DECLARE_FIELD_GENE(double, Fovy, f);
	DECLARE_FIELD_GENE(double, ZNear, f);
	DECLARE_FIELD_GENE(double, ZFar, f);
	
	DECLARE_FIELD_BOOL_V(bool, ShowXYFrame, b);
	DECLARE_FIELD_BOOL_V(bool, ShowYZFrame, b);
	DECLARE_FIELD_BOOL_V(bool, ShowZXFrame, b);

	DECLARE_FIELD_BOOL_V(bool, ShowXYMajorGrid, b);
	DECLARE_FIELD_BOOL_V(bool, ShowXYMinorGrid, b);
	DECLARE_FIELD_BOOL_V(bool, ShowYZMajorGrid, b);
	DECLARE_FIELD_BOOL_V(bool, ShowYZMinorGrid, b);
	DECLARE_FIELD_BOOL_V(bool, ShowZXMajorGrid, b);
	DECLARE_FIELD_BOOL_V(bool, ShowZXMinorGrid, b);
	GLfloat			m_fvMajorGridColor[4];
	GLfloat			m_fvMinorGridColor[4];

	DECLARE_FIELD_GENE(int, NurbsPoints, n);

	DECLARE_FIELD_GENE(GLfloat, ProjectionRange, f);
	GLfloat			m_fZoomFactor;
	GLfloat			m_fSF4AxisLabel;
	GLfloat			m_fSF4Title;
	GLfloat			m_fSF4AxisTickLabel;

	DECLARE_FIELD_GENE_REFER(LOGFONT, TitleFont, lf);
	GLfloat			m_fvTitleColor[4];
	DECLARE_FIELD_BOOL_V(bool, TitleShow, b);
	DECLARE_FIELD_GENE_CONSTREFER(tstring, Title, str);
	DECLARE_FIELD_BOOL_V(bool, Stretch, b);
	DECLARE_FIELD_GENE(GLfloat, StretchFactor, f);

public:
	GLfloat			GetZoomFactor(){return this->m_fZoomFactor;}
	void			SetZoomFactor(GLfloat fact){this->m_fZoomFactor = fact;}


protected:
	HGLRC			m_hGLRC;
	int				m_nRCGen;	// [P1-B/P1-C] RC generation counter. Bumped whenever the GL
								// context is destroyed/recreated so RC-bound caches
								// (glyph + static-geometry display lists) can detect a
								// stale handle and rebuild instead of calling a dead list.

	// [P1-C] Persistent title-font glyph cache. Previously a CGlFont was created on
	// the stack for every draw; now it lives here so its cached glyph display lists
	// survive across frames. The cache is invalidated on font/RC change.
	CGlFont			m_glTitleFont;

	void			InitializeOpenGL(HWND hWnd);
	virtual	void	FinallizeOpenGL();
	// Called when the GL context (RC) is torn down or recreated, so derived caches
	// that hold RC-bound resources (display lists) can be invalidated.
	virtual	void	OnGLContextLost();
	// Keep m_glTitleFont.m_lfFont in sync with m_lfTitleFont (self-correcting: only
	// re-initialises / invalidates the glyph cache when the LOGFONT actually changes).
	void			EnsureTitleFont();

public:
	void			ResetTransform();
};

Declare_Namespace_End