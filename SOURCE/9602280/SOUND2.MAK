# Microsoft Developer Studio Generated NMAKE File, Format Version 4.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Application" 0x0101

!IF "$(CFG)" == ""
CFG=sound2 - Win32 Debug
!MESSAGE No configuration specified.  Defaulting to sound2 - Win32 Debug.
!ENDIF 

!IF "$(CFG)" != "sound2 - Win32 Release" && "$(CFG)" != "sound2 - Win32 Debug"
!MESSAGE Invalid configuration "$(CFG)" specified.
!MESSAGE You can specify a configuration when running NMAKE on this makefile
!MESSAGE by defining the macro CFG on the command line.  For example:
!MESSAGE 
!MESSAGE NMAKE /f "sound2.mak" CFG="sound2 - Win32 Debug"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "sound2 - Win32 Release" (based on "Win32 (x86) Application")
!MESSAGE "sound2 - Win32 Debug" (based on "Win32 (x86) Application")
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
MTL=mktyplib.exe
CPP=cl.exe
RSC=rc.exe

!IF  "$(CFG)" == "sound2 - Win32 Release"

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

ALL : "$(OUTDIR)\sound2.exe"

CLEAN : 
	-@erase ".\Release\sound2.exe"
	-@erase ".\Release\resource.res"
	-@erase ".\Release\Main.obj"
	-@erase ".\Release\dsutil.obj"

"$(OUTDIR)" :
    if not exist "$(OUTDIR)/$(NULL)" mkdir "$(OUTDIR)"

# ADD BASE CPP /nologo /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /YX /c
# ADD CPP /nologo /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /YX /c
CPP_PROJ=/nologo /ML /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS"\
 /Fp"$(INTDIR)/sound2.pch" /YX /Fo"$(INTDIR)/" /c 
CPP_OBJS=.\Release/
CPP_SBRS=
# ADD BASE MTL /nologo /D "NDEBUG" /win32
# ADD MTL /nologo /D "NDEBUG" /win32
MTL_PROJ=/nologo /D "NDEBUG" /win32 
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
RSC_PROJ=/l 0x409 /fo"$(INTDIR)/resource.res" /d "NDEBUG" 
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
BSC32_FLAGS=/nologo /o"$(OUTDIR)/sound2.bsc" 
BSC32_SBRS=
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:windows /machine:I386
# ADD LINK32 user32.lib gdi32.lib dsound.lib /nologo /subsystem:windows /machine:I386
LINK32_FLAGS=user32.lib gdi32.lib dsound.lib /nologo /subsystem:windows\
 /incremental:no /pdb:"$(OUTDIR)/sound2.pdb" /machine:I386\
 /out:"$(OUTDIR)/sound2.exe" 
LINK32_OBJS= \
	"$(INTDIR)/Main.obj" \
	"$(INTDIR)/dsutil.obj" \
	"$(INTDIR)/resource.res"

"$(OUTDIR)\sound2.exe" : "$(OUTDIR)" $(DEF_FILE) $(LINK32_OBJS)
    $(LINK32) @<<
  $(LINK32_FLAGS) $(LINK32_OBJS)
<<

!ELSEIF  "$(CFG)" == "sound2 - Win32 Debug"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "sound2__"
# PROP BASE Intermediate_Dir "sound2__"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "sound2__"
# PROP Intermediate_Dir "sound2__"
# PROP Target_Dir ""
OUTDIR=.\sound2__
INTDIR=.\sound2__

ALL : "$(OUTDIR)\sound2.exe"

CLEAN : 
	-@erase ".\sound2__\sound2.exe"
	-@erase ".\sound2__\resource.res"
	-@erase ".\sound2__\Main.obj"
	-@erase ".\sound2__\dsutil.obj"
	-@erase ".\sound2__\sound2.ilk"
	-@erase ".\sound2__\sound2.pdb"
	-@erase ".\sound2__\vc40.pdb"
	-@erase ".\sound2__\vc40.idb"

"$(OUTDIR)" :
    if not exist "$(OUTDIR)/$(NULL)" mkdir "$(OUTDIR)"

# ADD BASE CPP /nologo /W3 /Gm /GX /Zi /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /YX /c
# ADD CPP /nologo /W3 /Gm /GX /Zi /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /YX /c
CPP_PROJ=/nologo /MLd /W3 /Gm /GX /Zi /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS"\
 /Fp"$(INTDIR)/sound2.pch" /YX /Fo"$(INTDIR)/" /Fd"$(INTDIR)/" /c 
CPP_OBJS=.\sound2__/
CPP_SBRS=
# ADD BASE MTL /nologo /D "_DEBUG" /win32
# ADD MTL /nologo /D "_DEBUG" /win32
MTL_PROJ=/nologo /D "_DEBUG" /win32 
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409 /d "_DEBUG"
RSC_PROJ=/l 0x409 /fo"$(INTDIR)/resource.res" /d "_DEBUG" 
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
BSC32_FLAGS=/nologo /o"$(OUTDIR)/sound2.bsc" 
BSC32_SBRS=
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:windows /debug /machine:I386
# ADD LINK32 user32.lib gdi32.lib dsound.lib /nologo /subsystem:windows /debug /machine:I386
LINK32_FLAGS=user32.lib gdi32.lib dsound.lib /nologo /subsystem:windows\
 /incremental:yes /pdb:"$(OUTDIR)/sound2.pdb" /debug /machine:I386\
 /out:"$(OUTDIR)/sound2.exe" 
LINK32_OBJS= \
	"$(INTDIR)/Main.obj" \
	"$(INTDIR)/dsutil.obj" \
	"$(INTDIR)/resource.res"

"$(OUTDIR)\sound2.exe" : "$(OUTDIR)" $(DEF_FILE) $(LINK32_OBJS)
    $(LINK32) @<<
  $(LINK32_FLAGS) $(LINK32_OBJS)
<<

!ENDIF 

.c{$(CPP_OBJS)}.obj:
   $(CPP) $(CPP_PROJ) $<  

.cpp{$(CPP_OBJS)}.obj:
   $(CPP) $(CPP_PROJ) $<  

.cxx{$(CPP_OBJS)}.obj:
   $(CPP) $(CPP_PROJ) $<  

.c{$(CPP_SBRS)}.sbr:
   $(CPP) $(CPP_PROJ) $<  

.cpp{$(CPP_SBRS)}.sbr:
   $(CPP) $(CPP_PROJ) $<  

.cxx{$(CPP_SBRS)}.sbr:
   $(CPP) $(CPP_PROJ) $<  

################################################################################
# Begin Target

# Name "sound2 - Win32 Release"
# Name "sound2 - Win32 Debug"

!IF  "$(CFG)" == "sound2 - Win32 Release"

!ELSEIF  "$(CFG)" == "sound2 - Win32 Debug"

!ENDIF 

################################################################################
# Begin Source File

SOURCE=.\resource.rc
DEP_RSC_RESOU=\
	".\Bbukuck.wav"\
	".\bangbang.wav"\
	".\Airplane.wav"\
	".\music.wav"\
	".\Explode.wav"\
	".\airplane2.bmp"\
	".\airplan1.bmp"\
	".\cursor1.cur"\
	

"$(INTDIR)\resource.res" : $(SOURCE) $(DEP_RSC_RESOU) "$(INTDIR)"
   $(RSC) $(RSC_PROJ) $(SOURCE)


# End Source File
################################################################################
# Begin Source File

SOURCE=.\Main.c
DEP_CPP_MAIN_=\
	{$(INCLUDE)}"\dsound.h"\
	".\dsutil.h"\
	

"$(INTDIR)\Main.obj" : $(SOURCE) $(DEP_CPP_MAIN_) "$(INTDIR)"


# End Source File
################################################################################
# Begin Source File

SOURCE=.\dsutil.c
DEP_CPP_DSUTI=\
	{$(INCLUDE)}"\dsound.h"\
	".\dsutil.h"\
	

"$(INTDIR)\dsutil.obj" : $(SOURCE) $(DEP_CPP_DSUTI) "$(INTDIR)"


# End Source File
# End Target
# End Project
################################################################################
