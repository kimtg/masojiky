# Microsoft Visual C++ Generated NMAKE File, Format Version 2.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Application" 0x0101

!IF "$(CFG)" == ""
CFG=Win32 Debug
!MESSAGE No configuration specified.  Defaulting to Win32 Debug.
!ENDIF 

!IF "$(CFG)" != "Win32 Debug" && "$(CFG)" != "Win32 Release"
!MESSAGE Invalid configuration "$(CFG)" specified.
!MESSAGE You can specify a configuration when running NMAKE on this makefile
!MESSAGE by defining the macro CFG on the command line.  For example:
!MESSAGE 
!MESSAGE NMAKE /f "Netmagic.mak" CFG="Win32 Debug"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "Win32 Debug" (based on "Win32 (x86) Application")
!MESSAGE "Win32 Release" (based on "Win32 (x86) Application")
!MESSAGE 
!ERROR An invalid configuration is specified.
!ENDIF 

################################################################################
# Begin Project
# PROP Target_Last_Scanned "Win32 Debug"
MTL=MkTypLib.exe
CPP=cl.exe
RSC=rc.exe

!IF  "$(CFG)" == "Win32 Debug"

# PROP BASE Use_MFC 6
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "WinDebug"
# PROP BASE Intermediate_Dir "WinDebug"
# PROP Use_MFC 6
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "WinDebug"
# PROP Intermediate_Dir "WinDebug"
OUTDIR=.\WinDebug
INTDIR=.\WinDebug

ALL : $(OUTDIR)/Netmagic.exe $(OUTDIR)/Netmagic.bsc

$(OUTDIR) : 
    if not exist $(OUTDIR)/nul mkdir $(OUTDIR)

# ADD BASE CPP /nologo /MD /W3 /GX /Zi /Od /D "_DEBUG" /D "WIN32" /D "_WINDOWS" /D "_MBCS" /D "_AFXDLL" /FR /Yu"stdafx.h" /c
# ADD CPP /nologo /MD /W3 /GX /Zi /Od /D "_DEBUG" /D "WIN32" /D "_WINDOWS" /D "_MBCS" /D "_AFXDLL" /FR /Yu"stdafx.h" /c
CPP_PROJ=/nologo /MD /W3 /GX /Zi /Od /D "_DEBUG" /D "WIN32" /D "_WINDOWS" /D\
 "_MBCS" /D "_AFXDLL" /FR$(INTDIR)/ /Fp$(OUTDIR)/"Netmagic.pch" /Yu"stdafx.h"\
 /Fo$(INTDIR)/ /Fd$(OUTDIR)/"Netmagic.pdb" /c 
CPP_OBJS=.\WinDebug/
# ADD BASE RSC /l 0x409 /d "_DEBUG" /d "_AFXDLL"
# ADD RSC /l 0x409 /d "_DEBUG" /d "_AFXDLL"
RSC_PROJ=/l 0x409 /fo$(INTDIR)/"Netmagic.res" /d "_DEBUG" /d "_AFXDLL" 
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
BSC32_FLAGS=/nologo /o$(OUTDIR)/"Netmagic.bsc" 
BSC32_SBRS= \
	$(INTDIR)/Stdafx.sbr \
	$(INTDIR)/Netmagic.sbr \
	$(INTDIR)/Mainfrm.sbr \
	$(INTDIR)/Netmadoc.sbr \
	$(INTDIR)/Netmavw.sbr \
	$(INTDIR)/Socket.sbr \
	$(INTDIR)/Object.sbr \
	$(INTDIR)/Open.sbr \
	$(INTDIR)/Element.sbr \
	$(INTDIR)/Parser.sbr \
	$(INTDIR)/Define.sbr \
	$(INTDIR)/Url.sbr \
	$(INTDIR)/Mybar.sbr \
	$(INTDIR)/Mycombo.sbr \
	$(INTDIR)/Global.sbr \
	$(INTDIR)/Scroll.sbr \
	$(INTDIR)/Ico.sbr \
	$(INTDIR)/Pcx.sbr \
	$(INTDIR)/Pics32.sbr \
	$(INTDIR)/Gif.sbr \
	$(INTDIR)/Bmp.sbr \
	$(INTDIR)/Objlist.sbr \
	$(INTDIR)/Display.sbr \
	$(INTDIR)/Anchor.sbr \
	$(INTDIR)/Mybutton.sbr \
	$(INTDIR)/Select.sbr \
	$(INTDIR)/Passw.sbr \
	$(INTDIR)/Radiobut.sbr \
	$(INTDIR)/Textbox.sbr \
	$(INTDIR)/Chckbox.sbr \
	$(INTDIR)/Submit.sbr \
	$(INTDIR)/Rset.sbr \
	$(INTDIR)/Control.sbr \
	$(INTDIR)/Textarea.sbr \
	$(INTDIR)/SERVERDL.SBR

$(OUTDIR)/Netmagic.bsc : $(OUTDIR)  $(BSC32_SBRS)
    $(BSC32) @<<
  $(BSC32_FLAGS) $(BSC32_SBRS)
<<

LINK32=link.exe
# ADD BASE LINK32 /NOLOGO /SUBSYSTEM:windows /DEBUG /MACHINE:I386
# SUBTRACT BASE LINK32 /PDB:none
# ADD LINK32 /NOLOGO /SUBSYSTEM:windows /DEBUG /MACHINE:I386
# SUBTRACT LINK32 /PDB:none
LINK32_FLAGS=/NOLOGO /SUBSYSTEM:windows /INCREMENTAL:yes\
 /PDB:$(OUTDIR)/"Netmagic.pdb" /DEBUG /MACHINE:I386\
 /OUT:$(OUTDIR)/"Netmagic.exe" 
DEF_FILE=
LINK32_OBJS= \
	$(INTDIR)/Stdafx.obj \
	$(INTDIR)/Netmagic.obj \
	$(INTDIR)/Mainfrm.obj \
	$(INTDIR)/Netmadoc.obj \
	$(INTDIR)/Netmavw.obj \
	$(INTDIR)/Netmagic.res \
	$(INTDIR)/Socket.obj \
	$(INTDIR)/Object.obj \
	$(INTDIR)/Open.obj \
	$(INTDIR)/Element.obj \
	$(INTDIR)/Parser.obj \
	$(INTDIR)/Define.obj \
	$(INTDIR)/Url.obj \
	$(INTDIR)/Mybar.obj \
	$(INTDIR)/Mycombo.obj \
	$(INTDIR)/Global.obj \
	$(INTDIR)/Scroll.obj \
	$(INTDIR)/Ico.obj \
	$(INTDIR)/Pcx.obj \
	$(INTDIR)/Pics32.obj \
	$(INTDIR)/Gif.obj \
	$(INTDIR)/Bmp.obj \
	$(INTDIR)/Objlist.obj \
	$(INTDIR)/Display.obj \
	$(INTDIR)/Anchor.obj \
	$(INTDIR)/Mybutton.obj \
	$(INTDIR)/Select.obj \
	$(INTDIR)/Passw.obj \
	$(INTDIR)/Radiobut.obj \
	$(INTDIR)/Textbox.obj \
	$(INTDIR)/Chckbox.obj \
	$(INTDIR)/Submit.obj \
	$(INTDIR)/Rset.obj \
	$(INTDIR)/Control.obj \
	$(INTDIR)/Textarea.obj \
	C:\MSVC20\LIB\WSOCK32.LIB \
	$(INTDIR)/SERVERDL.OBJ

$(OUTDIR)/Netmagic.exe : $(OUTDIR)  $(DEF_FILE) $(LINK32_OBJS)
    $(LINK32) @<<
  $(LINK32_FLAGS) $(LINK32_OBJS)
<<

!ELSEIF  "$(CFG)" == "Win32 Release"

# PROP BASE Use_MFC 6
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "WinRel"
# PROP BASE Intermediate_Dir "WinRel"
# PROP Use_MFC 6
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "WinRel"
# PROP Intermediate_Dir "WinRel"
OUTDIR=.\WinRel
INTDIR=.\WinRel

ALL : $(OUTDIR)/Netmagic.exe $(OUTDIR)/Netmagic.bsc

$(OUTDIR) : 
    if not exist $(OUTDIR)/nul mkdir $(OUTDIR)

# ADD BASE CPP /nologo /MD /W3 /GX /O2 /D "NDEBUG" /D "WIN32" /D "_WINDOWS" /D "_MBCS" /D "_AFXDLL" /FR /Yu"stdafx.h" /c
# ADD CPP /nologo /MD /W3 /GX /O2 /D "NDEBUG" /D "WIN32" /D "_WINDOWS" /D "_MBCS" /D "_AFXDLL" /FR /Yu"stdafx.h" /c
CPP_PROJ=/nologo /MD /W3 /GX /O2 /D "NDEBUG" /D "WIN32" /D "_WINDOWS" /D\
 "_MBCS" /D "_AFXDLL" /FR$(INTDIR)/ /Fp$(OUTDIR)/"Netmagic.pch" /Yu"stdafx.h"\
 /Fo$(INTDIR)/ /c 
CPP_OBJS=.\WinRel/
# ADD BASE RSC /l 0x409 /d "NDEBUG" /d "_AFXDLL"
# ADD RSC /l 0x409 /d "NDEBUG" /d "_AFXDLL"
RSC_PROJ=/l 0x409 /fo$(INTDIR)/"Netmagic.res" /d "NDEBUG" /d "_AFXDLL" 
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
BSC32_FLAGS=/nologo /o$(OUTDIR)/"Netmagic.bsc" 
BSC32_SBRS= \
	$(INTDIR)/Stdafx.sbr \
	$(INTDIR)/Netmagic.sbr \
	$(INTDIR)/Mainfrm.sbr \
	$(INTDIR)/Netmadoc.sbr \
	$(INTDIR)/Netmavw.sbr \
	$(INTDIR)/Socket.sbr \
	$(INTDIR)/Object.sbr \
	$(INTDIR)/Open.sbr \
	$(INTDIR)/Element.sbr \
	$(INTDIR)/Parser.sbr \
	$(INTDIR)/Define.sbr \
	$(INTDIR)/Url.sbr \
	$(INTDIR)/Mybar.sbr \
	$(INTDIR)/Mycombo.sbr \
	$(INTDIR)/Global.sbr \
	$(INTDIR)/Scroll.sbr \
	$(INTDIR)/Ico.sbr \
	$(INTDIR)/Pcx.sbr \
	$(INTDIR)/Pics32.sbr \
	$(INTDIR)/Gif.sbr \
	$(INTDIR)/Bmp.sbr \
	$(INTDIR)/Objlist.sbr \
	$(INTDIR)/Display.sbr \
	$(INTDIR)/Anchor.sbr \
	$(INTDIR)/Mybutton.sbr \
	$(INTDIR)/Select.sbr \
	$(INTDIR)/Passw.sbr \
	$(INTDIR)/Radiobut.sbr \
	$(INTDIR)/Textbox.sbr \
	$(INTDIR)/Chckbox.sbr \
	$(INTDIR)/Submit.sbr \
	$(INTDIR)/Rset.sbr \
	$(INTDIR)/Control.sbr \
	$(INTDIR)/Textarea.sbr \
	$(INTDIR)/SERVERDL.SBR

$(OUTDIR)/Netmagic.bsc : $(OUTDIR)  $(BSC32_SBRS)
    $(BSC32) @<<
  $(BSC32_FLAGS) $(BSC32_SBRS)
<<

LINK32=link.exe
# ADD BASE LINK32 /NOLOGO /SUBSYSTEM:windows /MACHINE:I386
# SUBTRACT BASE LINK32 /PDB:none
# ADD LINK32 /NOLOGO /SUBSYSTEM:windows /MACHINE:I386
# SUBTRACT LINK32 /PDB:none
LINK32_FLAGS=/NOLOGO /SUBSYSTEM:windows /INCREMENTAL:no\
 /PDB:$(OUTDIR)/"Netmagic.pdb" /MACHINE:I386 /OUT:$(OUTDIR)/"Netmagic.exe" 
DEF_FILE=
LINK32_OBJS= \
	$(INTDIR)/Stdafx.obj \
	$(INTDIR)/Netmagic.obj \
	$(INTDIR)/Mainfrm.obj \
	$(INTDIR)/Netmadoc.obj \
	$(INTDIR)/Netmavw.obj \
	$(INTDIR)/Netmagic.res \
	$(INTDIR)/Socket.obj \
	$(INTDIR)/Object.obj \
	$(INTDIR)/Open.obj \
	$(INTDIR)/Element.obj \
	$(INTDIR)/Parser.obj \
	$(INTDIR)/Define.obj \
	$(INTDIR)/Url.obj \
	$(INTDIR)/Mybar.obj \
	$(INTDIR)/Mycombo.obj \
	$(INTDIR)/Global.obj \
	$(INTDIR)/Scroll.obj \
	$(INTDIR)/Ico.obj \
	$(INTDIR)/Pcx.obj \
	$(INTDIR)/Pics32.obj \
	$(INTDIR)/Gif.obj \
	$(INTDIR)/Bmp.obj \
	$(INTDIR)/Objlist.obj \
	$(INTDIR)/Display.obj \
	$(INTDIR)/Anchor.obj \
	$(INTDIR)/Mybutton.obj \
	$(INTDIR)/Select.obj \
	$(INTDIR)/Passw.obj \
	$(INTDIR)/Radiobut.obj \
	$(INTDIR)/Textbox.obj \
	$(INTDIR)/Chckbox.obj \
	$(INTDIR)/Submit.obj \
	$(INTDIR)/Rset.obj \
	$(INTDIR)/Control.obj \
	$(INTDIR)/Textarea.obj \
	C:\MSVC20\LIB\WSOCK32.LIB \
	$(INTDIR)/SERVERDL.OBJ

$(OUTDIR)/Netmagic.exe : $(OUTDIR)  $(DEF_FILE) $(LINK32_OBJS)
    $(LINK32) @<<
  $(LINK32_FLAGS) $(LINK32_OBJS)
<<

!ENDIF 

MTL_PROJ=

.c{$(CPP_OBJS)}.obj:
   $(CPP) $(CPP_PROJ) $<  

.cpp{$(CPP_OBJS)}.obj:
   $(CPP) $(CPP_PROJ) $<  

.cxx{$(CPP_OBJS)}.obj:
   $(CPP) $(CPP_PROJ) $<  

################################################################################
# Begin Group "Source Files"

################################################################################
# Begin Source File

SOURCE=.\Stdafx.cpp
DEP_STDAF=\
	.\Stdafx.h

!IF  "$(CFG)" == "Win32 Debug"

# ADD BASE CPP /Yc"stdafx.h"
# ADD CPP /Yc"stdafx.h"

$(INTDIR)/Stdafx.obj :  $(SOURCE)  $(DEP_STDAF) $(INTDIR)
   $(CPP) /nologo /MD /W3 /GX /Zi /Od /D "_DEBUG" /D "WIN32" /D "_WINDOWS" /D\
 "_MBCS" /D "_AFXDLL" /FR$(INTDIR)/ /Fp$(OUTDIR)/"Netmagic.pch" /Yc"stdafx.h"\
 /Fo$(INTDIR)/ /Fd$(OUTDIR)/"Netmagic.pdb" /c  $(SOURCE) 

!ELSEIF  "$(CFG)" == "Win32 Release"

# ADD BASE CPP /Yc"stdafx.h"
# ADD CPP /Yc"stdafx.h"

$(INTDIR)/Stdafx.obj :  $(SOURCE)  $(DEP_STDAF) $(INTDIR)
   $(CPP) /nologo /MD /W3 /GX /O2 /D "NDEBUG" /D "WIN32" /D "_WINDOWS" /D\
 "_MBCS" /D "_AFXDLL" /FR$(INTDIR)/ /Fp$(OUTDIR)/"Netmagic.pch" /Yc"stdafx.h"\
 /Fo$(INTDIR)/ /c  $(SOURCE) 

!ENDIF 

# End Source File
################################################################################
# Begin Source File

SOURCE=.\Netmagic.cpp
DEP_NETMA=\
	.\Stdafx.h\
	.\Netmagic.h\
	.\Mainfrm.h\
	.\Netmadoc.h\
	.\Netmavw.h\
	.\Mybar.h\
	.\Element.h\
	.\Object.h\
	.\SERVERDL.H\
	.\Open.h\
	.\Parser.h\
	.\Define.h\
	.\Url.h\
	.\Scroll.h\
	.\Display.h\
	.\Global.h\
	.\Pics32.h\
	.\RECT.H\
	.\Anchor.h\
	.\Mycombo.h\
	.\Mybutton.h\
	.\Socket.h\
	.\Objlist.h\
	.\Control.h\
	.\Chckbox.h\
	.\Passw.h\
	.\Radiobut.h\
	.\Rset.h\
	.\Submit.h\
	.\Textbox.h\
	.\Textarea.h

$(INTDIR)/Netmagic.obj :  $(SOURCE)  $(DEP_NETMA) $(INTDIR)\
 $(INTDIR)/Stdafx.obj

# End Source File
################################################################################
# Begin Source File

SOURCE=.\Mainfrm.cpp
DEP_MAINF=\
	.\Stdafx.h\
	.\Netmagic.h\
	.\Mainfrm.h\
	.\Netmavw.h\
	.\Url.h\
	.\Object.h\
	.\Global.h\
	.\Objlist.h\
	.\Scroll.h\
	.\Mybar.h\
	.\Netmadoc.h\
	.\SERVERDL.H\
	.\Open.h\
	.\Parser.h\
	.\Define.h\
	.\Element.h\
	.\Display.h\
	.\Pics32.h\
	.\RECT.H\
	.\Anchor.h\
	.\Socket.h\
	.\Mycombo.h\
	.\Mybutton.h\
	.\Control.h\
	.\Chckbox.h\
	.\Passw.h\
	.\Radiobut.h\
	.\Rset.h\
	.\Submit.h\
	.\Textbox.h\
	.\Textarea.h

$(INTDIR)/Mainfrm.obj :  $(SOURCE)  $(DEP_MAINF) $(INTDIR) $(INTDIR)/Stdafx.obj

# End Source File
################################################################################
# Begin Source File

SOURCE=.\Netmadoc.cpp
DEP_NETMAD=\
	.\Stdafx.h\
	.\Netmagic.h\
	.\Netmadoc.h\
	.\Pics32.h\
	.\Anchor.h\
	.\Element.h\
	.\Url.h\
	.\Global.h

$(INTDIR)/Netmadoc.obj :  $(SOURCE)  $(DEP_NETMAD) $(INTDIR)\
 $(INTDIR)/Stdafx.obj

# End Source File
################################################################################
# Begin Source File

SOURCE=.\Netmavw.cpp
DEP_NETMAV=\
	.\Stdafx.h\
	.\Netmagic.h\
	.\Netmadoc.h\
	.\Netmavw.h\
	.\Object.h\
	.\Open.h\
	.\Control.h\
	.\Element.h\
	.\SERVERDL.H\
	.\Parser.h\
	.\Define.h\
	.\Url.h\
	.\Mainfrm.h\
	.\Scroll.h\
	.\Display.h\
	.\Global.h\
	.\Pics32.h\
	.\RECT.H\
	.\Anchor.h\
	.\Socket.h\
	.\Chckbox.h\
	.\Passw.h\
	.\Radiobut.h\
	.\Rset.h\
	.\Submit.h\
	.\Textbox.h\
	.\Textarea.h\
	.\Objlist.h\
	.\Mybar.h\
	.\Mycombo.h\
	.\Mybutton.h

$(INTDIR)/Netmavw.obj :  $(SOURCE)  $(DEP_NETMAV) $(INTDIR)\
 $(INTDIR)/Stdafx.obj

# End Source File
################################################################################
# Begin Source File

SOURCE=.\Netmagic.rc
DEP_NETMAG=\
	.\RES\Bitmap2.bmp\
	.\RES\Weather_.bmp\
	.\RES\Netmagic.ico\
	.\RES\Netmagic.rc2

$(INTDIR)/Netmagic.res :  $(SOURCE)  $(DEP_NETMAG) $(INTDIR)
   $(RSC) $(RSC_PROJ)  $(SOURCE) 

# End Source File
################################################################################
# Begin Source File

SOURCE=.\README.TXT
# End Source File
################################################################################
# Begin Source File

SOURCE=.\Socket.cpp
DEP_SOCKE=\
	.\Stdafx.h\
	.\Socket.h\
	.\Netmagic.h\
	.\Global.h\
	.\Netmadoc.h\
	.\Element.h

$(INTDIR)/Socket.obj :  $(SOURCE)  $(DEP_SOCKE) $(INTDIR) $(INTDIR)/Stdafx.obj

# End Source File
################################################################################
# Begin Source File

SOURCE=.\Object.cpp
DEP_OBJEC=\
	.\Stdafx.h\
	.\Object.h\
	.\Socket.h\
	.\Global.h\
	.\Netmadoc.h\
	.\Element.h

$(INTDIR)/Object.obj :  $(SOURCE)  $(DEP_OBJEC) $(INTDIR) $(INTDIR)/Stdafx.obj

# End Source File
################################################################################
# Begin Source File

SOURCE=.\Open.cpp
DEP_OPEN_=\
	.\Stdafx.h\
	.\Netmagic.h\
	.\Open.h

$(INTDIR)/Open.obj :  $(SOURCE)  $(DEP_OPEN_) $(INTDIR) $(INTDIR)/Stdafx.obj

# End Source File
################################################################################
# Begin Source File

SOURCE=.\Element.cpp
DEP_ELEME=\
	.\Stdafx.h\
	.\Element.h

$(INTDIR)/Element.obj :  $(SOURCE)  $(DEP_ELEME) $(INTDIR) $(INTDIR)/Stdafx.obj

# End Source File
################################################################################
# Begin Source File

SOURCE=.\Parser.cpp
DEP_PARSE=\
	.\Stdafx.h\
	.\Parser.h\
	.\Object.h\
	.\Netmadoc.h\
	.\Element.h\
	.\Define.h\
	.\Objlist.h\
	.\Socket.h\
	.\Global.h

$(INTDIR)/Parser.obj :  $(SOURCE)  $(DEP_PARSE) $(INTDIR) $(INTDIR)/Stdafx.obj

# End Source File
################################################################################
# Begin Source File

SOURCE=.\Define.cpp
DEP_DEFIN=\
	.\Stdafx.h\
	.\Define.h

$(INTDIR)/Define.obj :  $(SOURCE)  $(DEP_DEFIN) $(INTDIR) $(INTDIR)/Stdafx.obj

# End Source File
################################################################################
# Begin Source File

SOURCE=.\Url.cpp
DEP_URL_C=\
	.\Stdafx.h\
	.\Url.h

$(INTDIR)/Url.obj :  $(SOURCE)  $(DEP_URL_C) $(INTDIR) $(INTDIR)/Stdafx.obj

# End Source File
################################################################################
# Begin Source File

SOURCE=.\Mybar.cpp
DEP_MYBAR=\
	.\Stdafx.h\
	.\Netmagic.h\
	.\Mybar.h\
	.\Mycombo.h\
	.\Mybutton.h\
	.\Global.h

$(INTDIR)/Mybar.obj :  $(SOURCE)  $(DEP_MYBAR) $(INTDIR) $(INTDIR)/Stdafx.obj

# End Source File
################################################################################
# Begin Source File

SOURCE=.\Mycombo.cpp
DEP_MYCOM=\
	.\Stdafx.h\
	.\Netmagic.h\
	.\Mycombo.h\
	.\Global.h

$(INTDIR)/Mycombo.obj :  $(SOURCE)  $(DEP_MYCOM) $(INTDIR) $(INTDIR)/Stdafx.obj

# End Source File
################################################################################
# Begin Source File

SOURCE=.\Global.cpp
DEP_GLOBA=\
	.\Stdafx.h\
	.\Global.h

$(INTDIR)/Global.obj :  $(SOURCE)  $(DEP_GLOBA) $(INTDIR) $(INTDIR)/Stdafx.obj

# End Source File
################################################################################
# Begin Source File

SOURCE=.\Scroll.cpp
DEP_SCROL=\
	.\Stdafx.h\
	.\Scroll.h

$(INTDIR)/Scroll.obj :  $(SOURCE)  $(DEP_SCROL) $(INTDIR) $(INTDIR)/Stdafx.obj

# End Source File
################################################################################
# Begin Source File

SOURCE=.\Ico.cpp
DEP_ICO_C=\
	.\Stdafx.h\
	.\Pics32.h\
	.\Ico.h

$(INTDIR)/Ico.obj :  $(SOURCE)  $(DEP_ICO_C) $(INTDIR) $(INTDIR)/Stdafx.obj

# End Source File
################################################################################
# Begin Source File

SOURCE=.\Pcx.cpp
DEP_PCX_C=\
	.\Stdafx.h\
	.\Pics32.h\
	.\Pcx.h\
	.\BUFFFILE.H

$(INTDIR)/Pcx.obj :  $(SOURCE)  $(DEP_PCX_C) $(INTDIR) $(INTDIR)/Stdafx.obj

# End Source File
################################################################################
# Begin Source File

SOURCE=.\Pics32.cpp
DEP_PICS3=\
	.\Stdafx.h\
	.\Pics32.h\
	.\Pcx.h\
	.\Bmp.h\
	.\Gif.h\
	.\Ico.h\
	.\BUFFFILE.H

$(INTDIR)/Pics32.obj :  $(SOURCE)  $(DEP_PICS3) $(INTDIR) $(INTDIR)/Stdafx.obj

# End Source File
################################################################################
# Begin Source File

SOURCE=.\Gif.cpp
DEP_GIF_C=\
	.\Stdafx.h\
	.\Pics32.h\
	.\Gif.h\
	.\BUFFFILE.H

$(INTDIR)/Gif.obj :  $(SOURCE)  $(DEP_GIF_C) $(INTDIR) $(INTDIR)/Stdafx.obj

# End Source File
################################################################################
# Begin Source File

SOURCE=.\Bmp.cpp
DEP_BMP_C=\
	.\Stdafx.h\
	.\Pics32.h\
	.\Bmp.h

$(INTDIR)/Bmp.obj :  $(SOURCE)  $(DEP_BMP_C) $(INTDIR) $(INTDIR)/Stdafx.obj

# End Source File
################################################################################
# Begin Source File

SOURCE=.\Objlist.cpp
DEP_OBJLI=\
	.\Stdafx.h\
	.\Objlist.h

$(INTDIR)/Objlist.obj :  $(SOURCE)  $(DEP_OBJLI) $(INTDIR) $(INTDIR)/Stdafx.obj

# End Source File
################################################################################
# Begin Source File

SOURCE=.\Display.cpp
DEP_DISPL=\
	.\Stdafx.h\
	.\Display.h\
	.\Element.h\
	.\Scroll.h\
	.\Define.h\
	.\Object.h\
	.\Netmadoc.h\
	.\Global.h\
	.\Anchor.h\
	.\Pics32.h\
	.\Control.h\
	.\Socket.h\
	.\Url.h\
	.\Chckbox.h\
	.\Passw.h\
	.\Radiobut.h\
	.\Rset.h\
	.\Submit.h\
	.\Textbox.h\
	.\Textarea.h

$(INTDIR)/Display.obj :  $(SOURCE)  $(DEP_DISPL) $(INTDIR) $(INTDIR)/Stdafx.obj

# End Source File
################################################################################
# Begin Source File

SOURCE=.\Anchor.cpp
DEP_ANCHO=\
	.\Stdafx.h\
	.\Anchor.h\
	.\Url.h\
	.\Global.h

$(INTDIR)/Anchor.obj :  $(SOURCE)  $(DEP_ANCHO) $(INTDIR) $(INTDIR)/Stdafx.obj

# End Source File
################################################################################
# Begin Source File

SOURCE=.\Mybutton.cpp
DEP_MYBUT=\
	.\Stdafx.h\
	.\Netmagic.h\
	.\Mybutton.h

$(INTDIR)/Mybutton.obj :  $(SOURCE)  $(DEP_MYBUT) $(INTDIR)\
 $(INTDIR)/Stdafx.obj

# End Source File
################################################################################
# Begin Source File

SOURCE=.\Select.cpp
DEP_SELEC=\
	.\Stdafx.h\
	.\Select.h

$(INTDIR)/Select.obj :  $(SOURCE)  $(DEP_SELEC) $(INTDIR) $(INTDIR)/Stdafx.obj

# End Source File
################################################################################
# Begin Source File

SOURCE=.\Passw.cpp
DEP_PASSW=\
	.\Stdafx.h\
	.\Netmagic.h\
	.\Passw.h\
	.\Global.h\
	.\Scroll.h

$(INTDIR)/Passw.obj :  $(SOURCE)  $(DEP_PASSW) $(INTDIR) $(INTDIR)/Stdafx.obj

# End Source File
################################################################################
# Begin Source File

SOURCE=.\Radiobut.cpp
DEP_RADIO=\
	.\Stdafx.h\
	.\Netmagic.h\
	.\Radiobut.h\
	.\Scroll.h\
	.\Global.h

$(INTDIR)/Radiobut.obj :  $(SOURCE)  $(DEP_RADIO) $(INTDIR)\
 $(INTDIR)/Stdafx.obj

# End Source File
################################################################################
# Begin Source File

SOURCE=.\Textbox.cpp
DEP_TEXTB=\
	.\Stdafx.h\
	.\Netmagic.h\
	.\Textbox.h\
	.\Global.h\
	.\Scroll.h

$(INTDIR)/Textbox.obj :  $(SOURCE)  $(DEP_TEXTB) $(INTDIR) $(INTDIR)/Stdafx.obj

# End Source File
################################################################################
# Begin Source File

SOURCE=.\Chckbox.cpp
DEP_CHCKB=\
	.\Stdafx.h\
	.\Netmagic.h\
	.\Chckbox.h\
	.\Global.h\
	.\Scroll.h

$(INTDIR)/Chckbox.obj :  $(SOURCE)  $(DEP_CHCKB) $(INTDIR) $(INTDIR)/Stdafx.obj

# End Source File
################################################################################
# Begin Source File

SOURCE=.\Submit.cpp
DEP_SUBMI=\
	.\Stdafx.h\
	.\Netmagic.h\
	.\Submit.h\
	.\Global.h\
	.\Scroll.h

$(INTDIR)/Submit.obj :  $(SOURCE)  $(DEP_SUBMI) $(INTDIR) $(INTDIR)/Stdafx.obj

# End Source File
################################################################################
# Begin Source File

SOURCE=.\Rset.cpp
DEP_RSET_=\
	.\Stdafx.h\
	.\Netmagic.h\
	.\Rset.h\
	.\Global.h\
	.\Scroll.h

$(INTDIR)/Rset.obj :  $(SOURCE)  $(DEP_RSET_) $(INTDIR) $(INTDIR)/Stdafx.obj

# End Source File
################################################################################
# Begin Source File

SOURCE=.\Control.cpp
DEP_CONTR=\
	.\Stdafx.h\
	.\Control.h\
	.\Define.h\
	.\Global.h\
	.\Chckbox.h\
	.\Passw.h\
	.\Radiobut.h\
	.\Rset.h\
	.\Submit.h\
	.\Textbox.h\
	.\Scroll.h\
	.\Textarea.h

$(INTDIR)/Control.obj :  $(SOURCE)  $(DEP_CONTR) $(INTDIR) $(INTDIR)/Stdafx.obj

# End Source File
################################################################################
# Begin Source File

SOURCE=.\Textarea.cpp
DEP_TEXTA=\
	.\Stdafx.h\
	.\Textarea.h\
	.\Scroll.h\
	.\Global.h

$(INTDIR)/Textarea.obj :  $(SOURCE)  $(DEP_TEXTA) $(INTDIR)\
 $(INTDIR)/Stdafx.obj

# End Source File
################################################################################
# Begin Source File

SOURCE=C:\MSVC20\LIB\WSOCK32.LIB
# End Source File
################################################################################
# Begin Source File

SOURCE=.\SERVERDL.CPP
DEP_SERVE=\
	.\Stdafx.h\
	.\Netmagic.h\
	.\SERVERDL.H

$(INTDIR)/SERVERDL.OBJ :  $(SOURCE)  $(DEP_SERVE) $(INTDIR)\
 $(INTDIR)/Stdafx.obj

# End Source File
# End Group
# End Project
################################################################################
