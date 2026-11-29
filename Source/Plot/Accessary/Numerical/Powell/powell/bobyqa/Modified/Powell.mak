# Microsoft Developer Studio Generated NMAKE File, Format Version 4.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Static Library" 0x0104

!IF "$(CFG)" == ""
CFG=Powell - Win32 Debug
!MESSAGE No configuration specified.  Defaulting to Powell - Win32 Debug.
!ENDIF 

!IF "$(CFG)" != "Powell - Win32 Release" && "$(CFG)" != "Powell - Win32 Debug"
!MESSAGE Invalid configuration "$(CFG)" specified.
!MESSAGE You can specify a configuration when running NMAKE on this makefile
!MESSAGE by defining the macro CFG on the command line.  For example:
!MESSAGE 
!MESSAGE NMAKE /f "Powell.mak" CFG="Powell - Win32 Debug"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "Powell - Win32 Release" (based on "Win32 (x86) Static Library")
!MESSAGE "Powell - Win32 Debug" (based on "Win32 (x86) Static Library")
!MESSAGE 
!ERROR An invalid configuration is specified.
!ENDIF 

!IF "$(OS)" == "Windows_NT"
NULL=
!ELSE 
NULL=nul
!ENDIF 
################################################################################
# Begin Project
# PROP Target_Last_Scanned "Powell - Win32 Debug"
F90=fl32.exe

!IF  "$(CFG)" == "Powell - Win32 Release"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "Release"
# PROP BASE Intermediate_Dir "Release"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Release"
# PROP Intermediate_Dir "Release"
# PROP Target_Dir ""
OUTDIR=.\Release
INTDIR=.\Release

ALL : "$(OUTDIR)\Powell.lib"

CLEAN : 
	-@erase ".\Release\Powell.lib"
	-@erase ".\Release\rescue.obj"
	-@erase ".\Release\trsbox.obj"
	-@erase ".\Release\bobyqb.obj"
	-@erase ".\Release\update.obj"
	-@erase ".\Release\bobyqa.obj"
	-@erase ".\Release\altmov.obj"
	-@erase ".\Release\prelim.obj"

"$(OUTDIR)" :
    if not exist "$(OUTDIR)/$(NULL)" mkdir "$(OUTDIR)"

# ADD BASE F90 /Ox /I "Release/" /c /nologo
# ADD F90 /Ox /4Nportlib /I "Release/" /c /nologo /Zl
F90_PROJ=/Ox /4Nportlib /I "Release/" /c /nologo /Zl /Fo"Release/" 
F90_OBJS=.\Release/
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
BSC32_FLAGS=/nologo /o"$(OUTDIR)/Powell.bsc" 
BSC32_SBRS=
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo
# ADD LIB32 /nologo
LIB32_FLAGS=/nologo /out:"$(OUTDIR)/Powell.lib" 
LIB32_OBJS= \
	"$(INTDIR)/rescue.obj" \
	"$(INTDIR)/trsbox.obj" \
	"$(INTDIR)/bobyqb.obj" \
	"$(INTDIR)/update.obj" \
	"$(INTDIR)/bobyqa.obj" \
	"$(INTDIR)/altmov.obj" \
	"$(INTDIR)/prelim.obj"

"$(OUTDIR)\Powell.lib" : "$(OUTDIR)" $(DEF_FILE) $(LIB32_OBJS)
    $(LIB32) @<<
  $(LIB32_FLAGS) $(DEF_FLAGS) $(LIB32_OBJS)
<<

!ELSEIF  "$(CFG)" == "Powell - Win32 Debug"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "Debug"
# PROP BASE Intermediate_Dir "Debug"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "Debug"
# PROP Intermediate_Dir "Debug"
# PROP Target_Dir ""
OUTDIR=.\Debug
INTDIR=.\Debug

ALL : "$(OUTDIR)\Powell.lib"

CLEAN : 
	-@erase ".\Debug\Powell.lib"
	-@erase ".\Debug\prelim.obj"
	-@erase ".\Debug\trsbox.obj"
	-@erase ".\Debug\bobyqa.obj"
	-@erase ".\Debug\rescue.obj"
	-@erase ".\Debug\update.obj"
	-@erase ".\Debug\altmov.obj"
	-@erase ".\Debug\bobyqb.obj"

"$(OUTDIR)" :
    if not exist "$(OUTDIR)/$(NULL)" mkdir "$(OUTDIR)"

# ADD BASE F90 /Z7 /I "Debug/" /c /nologo
# ADD F90 /4Nportlib /Z7 /I "Debug/" /c /nologo /Zl
F90_PROJ=/4Nportlib /Z7 /I "Debug/" /c /nologo /Zl /Fo"Debug/" 
F90_OBJS=.\Debug/
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
BSC32_FLAGS=/nologo /o"$(OUTDIR)/Powell.bsc" 
BSC32_SBRS=
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo
# ADD LIB32 /nologo
LIB32_FLAGS=/nologo /out:"$(OUTDIR)/Powell.lib" 
LIB32_OBJS= \
	"$(INTDIR)/prelim.obj" \
	"$(INTDIR)/trsbox.obj" \
	"$(INTDIR)/bobyqa.obj" \
	"$(INTDIR)/rescue.obj" \
	"$(INTDIR)/update.obj" \
	"$(INTDIR)/altmov.obj" \
	"$(INTDIR)/bobyqb.obj"

"$(OUTDIR)\Powell.lib" : "$(OUTDIR)" $(DEF_FILE) $(LIB32_OBJS)
    $(LIB32) @<<
  $(LIB32_FLAGS) $(DEF_FLAGS) $(LIB32_OBJS)
<<

!ENDIF 

.for{$(F90_OBJS)}.obj:
   $(F90) $(F90_PROJ) $<  

.f{$(F90_OBJS)}.obj:
   $(F90) $(F90_PROJ) $<  

.f90{$(F90_OBJS)}.obj:
   $(F90) $(F90_PROJ) $<  

################################################################################
# Begin Target

# Name "Powell - Win32 Release"
# Name "Powell - Win32 Debug"

!IF  "$(CFG)" == "Powell - Win32 Release"

!ELSEIF  "$(CFG)" == "Powell - Win32 Debug"

!ENDIF 

################################################################################
# Begin Source File

SOURCE=.\update.f

"$(INTDIR)\update.obj" : $(SOURCE) "$(INTDIR)"


# End Source File
################################################################################
# Begin Source File

SOURCE=.\trsbox.f

"$(INTDIR)\trsbox.obj" : $(SOURCE) "$(INTDIR)"


# End Source File
################################################################################
# Begin Source File

SOURCE=.\rescue.f

"$(INTDIR)\rescue.obj" : $(SOURCE) "$(INTDIR)"


# End Source File
################################################################################
# Begin Source File

SOURCE=.\prelim.f

"$(INTDIR)\prelim.obj" : $(SOURCE) "$(INTDIR)"


# End Source File
################################################################################
# Begin Source File

SOURCE=.\bobyqb.f

"$(INTDIR)\bobyqb.obj" : $(SOURCE) "$(INTDIR)"


# End Source File
################################################################################
# Begin Source File

SOURCE=.\bobyqa.f

"$(INTDIR)\bobyqa.obj" : $(SOURCE) "$(INTDIR)"


# End Source File
################################################################################
# Begin Source File

SOURCE=.\altmov.f

"$(INTDIR)\altmov.obj" : $(SOURCE) "$(INTDIR)"


# End Source File
# End Target
# End Project
################################################################################
