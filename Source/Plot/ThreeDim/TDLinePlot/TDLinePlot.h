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

#include <windows.h>
#include "gl/gl.h"
#include "../../Basic/CChartNameSpace.h"
#include "../../Basic/MyArchive.h"
#include "../../Basic/MyDeclares.h"
#include "../../Basic/XYPlot.h"


Declare_Namespace_CChart

class CTDLinePlot : public CXYPlot
{
public:
	CTDLinePlot();
	~CTDLinePlot();

	void		SetDefaults();

	DECLARE_SETTING_FUNCS(CTDLinePlot);
	DECLARE_MYSERIAL(CTDLinePlot);


//	GLfloat		m_fvLineColor1[4];
//	GLfloat		m_fvLineColor2[4];
	DECLARE_FIELD_GENE_ARRAY(GLfloat, 4, LineColor1, fv); 
	DECLARE_FIELD_GENE_ARRAY(GLfloat, 4, LineColor2, fv);

public:
	void		SetLineColor1(GLfloat r, GLfloat g, GLfloat b, GLfloat a);
	void		SetLineColor2(GLfloat r, GLfloat g, GLfloat b, GLfloat a);
	void		SetLineColor1(COLORREF cr);
	void		SetLineColor2(COLORREF cr);
};

Declare_Namespace_End