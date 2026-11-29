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

#pragma once

#define Declare_Namespace_CChart namespace NsCChart {
#define Declare_Namespace_End	}

#define _TRACE(Info) OutputDebugString(Info)

#if defined(_MSC_VER) && (_MSC_VER<1300)
#	define	for if(false);else for
#endif

#define DECLARE_CLASS_BASIC(className) \
	public:\
		className();\
		virtual ~className();\
		void	SetDefaults();\
		DECLARE_SETTING_FUNCS(className);\
		DECLARE_MYSERIAL(className);

#define DECLARE_CLASS_MEDIUM(className) \
	public:\
		className();\
		virtual ~className();\
		DECLARE_SETTING_FUNCS_FULL(className);\
		DECLARE_MYSERIAL(className);

#define DECLARE_CLASS_FINAL(className) \
	public:\
		className();\
		virtual ~className();\
		DECLARE_SETTING_FUNCS_FULL(className);\
		DECLARE_MYSERIAL(className);\
		DECLARE_CHILD_CREATING(className);

#define DECLARE_FIELD_GENE(Type, Attr, Prefix) \
	protected: \
	Type m_##Prefix##Attr; \
	public: \
	inline	Type Get##Attr()const\
	{\
		return 	m_##Prefix##Attr;\
	}\
	inline	void Set##Attr(const Type& value) \
	{\
		m_##Prefix##Attr = value;\
	}\
	protected:

#define DECLARE_FIELD_BOOL(Type, Attr, Prefix) \
	protected: \
	Type m_##Prefix##Attr; \
	public: \
	inline	Type Is##Attr()const\
	{\
		return 	m_##Prefix##Attr;\
	}\
	inline	void Set##Attr(const Type& value) \
	{\
		m_##Prefix##Attr = value;\
	}\
	protected:

#if	defined(_MSC_VER) && (_MSC_VER>=1300)
#	define DECLARE_FIELD_GENE_ARRAY(Type, Sz, Attr, Prefix) \
		protected: \
		Type m_##Prefix##Attr[Sz]; \
		public: \
		inline	Type *Get##Attr()const\
		{\
			return 	(Type *)m_##Prefix##Attr;\
		}\
		inline	void Set##Attr(const Type *value) \
		{\
			memcpy_s(m_##Prefix##Attr, Sz*sizeof(Type), value, Sz*sizeof(Type));\
		}\
		protected:
#else
#	define DECLARE_FIELD_GENE_ARRAY(Type, Sz, Attr, Prefix) \
		protected: \
		Type m_##Prefix##Attr[Sz]; \
		public: \
		inline	Type *Get##Attr()const\
		{\
			return 	(Type *)m_##Prefix##Attr;\
		}\
		inline	void Set##Attr(const Type *value) \
		{\
			memcpy(m_##Prefix##Attr, value, Sz*sizeof(Type));\
		}\
		protected:
#endif

#define DECLARE_FIELD_GENE_V(Type, Attr, Prefix) \
	protected: \
	Type m_##Prefix##Attr; \
	public: \
	inline	Type Get##Attr()const\
	{\
		return 	m_##Prefix##Attr;\
	}\
	inline	void Set##Attr(Type value) \
	{\
		m_##Prefix##Attr = value;\
	}\
	protected:

#define DECLARE_FIELD_BOOL_V(Type, Attr, Prefix) \
	protected: \
	Type m_##Prefix##Attr; \
	public: \
	inline	Type Is##Attr()const\
	{\
		return 	m_##Prefix##Attr;\
	}\
	inline	void Set##Attr(Type value) \
	{\
		m_##Prefix##Attr = value;\
	}\
	protected:

#define DECLARE_FIELD_GENE_CONSTREFER(Type, Attr, Prefix) \
	protected: \
	Type m_##Prefix##Attr; \
	public: \
	inline	const Type& Get##Attr()const\
	{\
		return 	m_##Prefix##Attr;\
	}\
	inline	void Set##Attr(const Type& value) \
	{\
		m_##Prefix##Attr = value;\
	}\
	protected:

#define DECLARE_FIELD_BOOL_CONSTREFER(Type, Attr, Prefix) \
	protected: \
	Type m_##Prefix##Attr; \
	public: \
	inline	const Type& Is##Attr()const\
	{\
		return 	m_##Prefix##Attr;\
	}\
	inline	void Set##Attr(const Type& value) \
	{\
		m_##Prefix##Attr = value;\
	}\
	protected:

#define DECLARE_FIELD_GENE_REFER(Type, Attr, Prefix) \
	protected: \
	Type m_##Prefix##Attr; \
	public: \
	inline	Type& Get##Attr()\
	{\
		return 	m_##Prefix##Attr;\
	}\
	inline	void Set##Attr(const Type& value) \
	{\
		m_##Prefix##Attr = value;\
	}\
	protected:

#define DECLARE_FIELD_BOOL_REFER(Type, Attr, Prefix) \
	protected: \
	Type m_##Prefix##Attr; \
	public: \
	inline	Type& Is##Attr()\
	{\
		return 	m_##Prefix##Attr;\
	}\
	inline	void Set##Attr(const Type& value) \
	{\
		m_##Prefix##Attr = value;\
	}\
	protected:

#define DECLARE_FIELD_GENE_POINTOR(Type, Attr, Prefix) \
	protected: \
	Type* m_##Prefix##Attr; \
	public: \
	inline	Type* Get##Attr()\
	{\
		return 	m_##Prefix##Attr;\
	}\
	inline	void Set##Attr(Type* value) \
	{\
		m_##Prefix##Attr = value;\
	}\
	protected:

#define DECLARE_FIELD_BOOL_POINTER(Type, Attr, Prefix) \
	protected: \
	Type* m_##Prefix##Attr; \
	public: \
	inline	Type* Is##Attr()\
	{\
		return 	m_##Prefix##Attr;\
	}\
	inline	void Set##Attr(Type* value) \
	{\
		m_##Prefix##Attr = value;\
	}\
	protected:

#define DECLARE_FIELD_GENE_PUB(Type, Attr, Prefix) \
	public: \
	Type m_##Prefix##Attr; \
	public: \
	inline	Type Get##Attr()const\
	{\
		return 	m_##Prefix##Attr;\
	}\
	inline	void Set##Attr(const Type& value) \
	{\
		m_##Prefix##Attr = value;\
	}\
	protected:

#define DECLARE_FIELD_BOOL_PUB(Type, Attr, Prefix) \
	public: \
	Type m_##Prefix##Attr; \
	public: \
	inline	Type Is##Attr()const\
	{\
		return 	m_##Prefix##Attr;\
	}\
	inline	void Set##Attr(const Type& value) \
	{\
		m_##Prefix##Attr = value;\
	}\
	protected:

#define DECLARE_FIELD_GENE_STATIC(Type, Attr, Prefix) \
	protected: \
	static Type m_##Prefix##Attr; \
	public: \
	inline	Type Get##Attr()const\
	{\
		return 	m_##Prefix##Attr;\
	}\
	inline	void Set##Attr(const Type& value) \
	{\
		m_##Prefix##Attr = value;\
	}\
	protected:

#define DECLARE_FIELD_BOOL_STATIC(Type, Attr, Prefix) \
	protected: \
	static Type m_##Prefix##Attr; \
	public: \
	inline	Type Is##Attr()const\
	{\
		return 	m_##Prefix##Attr;\
	}\
	inline	void Set##Attr(const Type& value) \
	{\
		m_##Prefix##Attr = value;\
	}\
	protected:

#define DECLARE_FIELD_GENE_SETVIRTUAL(Type, Attr, Prefix) \
	protected: \
	Type m_##Prefix##Attr; \
	public: \
	inline	Type Get##Attr()const\
	{\
		return 	m_##Prefix##Attr;\
	}\
	inline	virtual void Set##Attr(const Type& value) \
	{\
		m_##Prefix##Attr = value;\
	}\
	protected:

#define DECLARE_FIELD_BOOL_SETVIRTUAL(Type, Attr, Prefix) \
	protected: \
	Type m_##Prefix##Attr; \
	public: \
	inline	Type Is##Attr()const\
	{\
		return 	m_##Prefix##Attr;\
	}\
	inline	virtual void Set##Attr(const Type& value) \
	{\
		m_##Prefix##Attr = value;\
	}\
	protected:

#define DECLARE_FIELD_PATTERN(Attr) \
	protected: \
	HBITMAP m_h##Attr; \
	public: \
	inline	HBITMAP Get##Attr()const\
	{\
		return 	m_h##Attr;\
	}\
	inline	void Set##Attr(HBITMAP value) \
	{\
		if(m_h##Attr)DeleteObject(m_h##Attr);\
		m_h##Attr = CopyHBitmap(value);\
	}\
	protected:

#define DECLARE_FIELD_PATTERN_REFER(Attr) \
	protected: \
	HBITMAP m_h##Attr; \
	public: \
	inline	HBITMAP &Get##Attr()\
	{\
		return 	m_h##Attr;\
	}\
	inline	void Set##Attr(HBITMAP value) \
	{\
		if(m_h##Attr)DeleteObject(m_h##Attr);\
		m_h##Attr = CopyHBitmap(value);\
	}\
	protected:

#define	DECLARE_MEMBER_SET(mpName, pre)\
	m_##pre##mpName	=	src->m_##pre##mpName;

#if	defined(_MSC_VER) && (_MSC_VER>=1300)
#	define	DECLARE_MEMBER_SET_ARRAY(typeName, mpName, pre, count)\
		memcpy_s(m_##pre##mpName, count*sizeof(typeName),	src->m_##pre##mpName, count*sizeof(typeName));\

#else
#	define	DECLARE_MEMBER_SET_ARRAY(typeName, mpName, pre, count)\
		memcpy(m_##pre##mpName,	src->m_##pre##mpName, count*sizeof(typeName));\

#endif

#define	DECLARE_MEMBER_SET_HBITMAP(mpName, pre)\
	if(m_##pre##mpName)\
	{\
		DeleteObject(m_##pre##mpName);\
		m_##pre##mpName = 0;\
	}\
	m_##pre##mpName	=	CopyHBitmap(src->m_##pre##mpName);

#define	DECLARE_MEMBER_EQUAL(mpName, pre)\
	if(m_##pre##mpName	!=	src->m_##pre##mpName)return false;

#define	DECLARE_MEMBER_EQUAL_ARRAY(typeName, mpName, pre, count)\
	if(memcmp(m_##pre##mpName,	src->m_##pre##mpName, count*sizeof(typeName))!=0)return false;

#define	DECLARE_MEMBER_EQUAL_HBITMAP(mpName, pre)\
	if(!HBitmapCmp(m_##pre##mpName,	src->m_##pre##mpName))return false;

#define	DECLARE_MEMBER_EQUAL_LOGFONT(mpName, pre)\
	if(memcmp(&m_##pre##mpName,	&src->m_##pre##mpName, 5*sizeof(LONG)+8*sizeof(BYTE))!=0)return false;\
	if(_tcscmp(m_##pre##mpName.lfFaceName, src->m_##pre##mpName.lfFaceName)!=0)return false;

#define	DECLARE_MEMBER_EQUAL_RECT(mpName, pre)\
	if(memcmp(&m_##pre##mpName,	&src->m_##pre##mpName, sizeof(RECT)))return false;
	

#define	DECLARE_SETTING_FUNCS(className)\
	public:\
		void	CopySettings(const className *src);\
		void	CopyAll(const className *src);\

#define	DECLARE_SETTING_FUNCS_FULL(className)\
	public:\
		className(const className *plot){CopyAll(plot);}\
		className(const className &plot){CopyAll(&plot);}\
		void	CopySettings(const className *src);\
		void	CopyAll(const className *src);\
		void	operator=(const className &rhs){CopyAll(&rhs);}\

#define	DECLARE_SETTING_FUNCS_FULL_PARENT_INITOR(className, parentName, initor)\
	public:\
		className(const className *plot): parentName(initor){CopyAll(plot);}\
		void	CopySettings(const className *src);\
		void	CopyAll(const className *src);\
		void	operator=(const className &rhs){CopyAll(&rhs);}\

#define DECLARE_CHILD_CREATING_NOREACT(className)\
	virtual	CPlotImpl		*ClonePlotImpl(){className *plot = new className; *plot=*this; return plot;}\
	virtual	CHandler		*GetChildHandler(){return 0;};\
	virtual	CReactStatus	*GetChildReactStatus(){return 0;};

#define DECLARE_CHILD_CREATING(className)\
	virtual	CPlotImpl		*ClonePlotImpl(){className *plot = new className; *plot=*this; return plot;}\
	virtual	CHandler		*GetChildHandler(){return this;};\
	virtual	CReactStatus	*GetChildReactStatus(){return this;};

#define	DECLARE_MYSERIAL(className)\
	void	Serialize(CMyArchive &ar);

#define DECLARE_SERIAL_MEMBER(attr, prefix)\
	if(ar.IsStoreing())ar<<m_##prefix##attr;\
	else ar>>m_##prefix##attr;

#define DECLARE_SERIAL_HEADER(dest)\
	{\
		string buf;\
		if(ar.IsStoreing())\
		{\
			buf = #dest;\
			ar<<buf;\
		}\
		else\
		{\
			ar>>buf;\
		}\
	}

/* [FIX AV-1] centralized archive versioning: one header per chart archive.
   v0 = legacy archive (no header); reader sniffs and rewinds on v0. */
#define CCHART_ARCHIVE_MAGIC        _T("CCHARTARCH")
#define CCHART_ARCHIVE_VERSION_V0   0
#define CCHART_ARCHIVE_VERSION_V1   1
#define CCHART_ARCHIVE_VERSION_CUR  CCHART_ARCHIVE_VERSION_V1

