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

//#include "StdAfx.h"
#include "TDLinePlot.h"
#include "../../Basic/XYPlot.h"

using namespace NsCChart;

CTDLinePlot::CTDLinePlot()
{
	SetDefaults();
}

CTDLinePlot::~CTDLinePlot()
{
	
}

void	CTDLinePlot::SetDefaults()
{
//	m_bAutoDataColor = true;
//	m_nModeOfSetColors = kSetColorFromTable;
	m_fvLineColor1[0] = 1.0f;
	m_fvLineColor1[1] = 0.0f;
	m_fvLineColor1[2] = 0.0f;
	m_fvLineColor1[3] = 0.0f;
	m_fvLineColor2[0] = 0.0f;
	m_fvLineColor2[1] = 1.0f;
	m_fvLineColor2[2] = 1.0f;
	m_fvLineColor2[3] = 1.0f;
}

void	CTDLinePlot::CopySettings(const CTDLinePlot *src)
{
#if	defined(_MSC_VER) && (_MSC_VER>=1300)
	memcpy_s(m_fvLineColor1, 4*sizeof(GLfloat), src->m_fvLineColor1, 4*sizeof(GLfloat));
	memcpy_s(m_fvLineColor2, 4*sizeof(GLfloat), src->m_fvLineColor2, 4*sizeof(GLfloat));
#else
	memcpy(m_fvLineColor1, src->m_fvLineColor1, 4*sizeof(GLfloat));
	memcpy(m_fvLineColor2, src->m_fvLineColor2, 4*sizeof(GLfloat));
#endif
}

void	CTDLinePlot::CopyAll(const CTDLinePlot *src)
{
	CopySettings(src);
}

void	CTDLinePlot::Serialize(CMyArchive &ar)
{
	DECLARE_SERIAL_HEADER(ForTDLinePlot);

	for(int i=0; i<4; ++i)
	{
		DECLARE_SERIAL_MEMBER(LineColor1[i], fv);
		DECLARE_SERIAL_MEMBER(LineColor2[i], fv);
	}
}

void	CTDLinePlot::SetLineColor1(GLfloat r, GLfloat g, GLfloat b, GLfloat a)
{
	GLfloat cr[4] = {r, g, b, a};
	SetLineColor1(cr);
}

void	CTDLinePlot::SetLineColor2(GLfloat r, GLfloat g, GLfloat b, GLfloat a)
{
	GLfloat cr[4] = {r, g, b, a};
	SetLineColor2(cr);
}

void	CTDLinePlot::SetLineColor1(COLORREF cr)
{
	SetLineColor1(GetRValue(cr)/255.0f, GetGValue(cr)/255.0f, GetGValue(cr)/255.0f, 0.0f);
}

void	CTDLinePlot::SetLineColor2(COLORREF cr)
{
	SetLineColor2(GetRValue(cr)/255.0f, GetGValue(cr)/255.0f, GetGValue(cr)/255.0f, 0.0f);
}