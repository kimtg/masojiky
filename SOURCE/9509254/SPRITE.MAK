# Microsoft Visual C++ generated build script - Do not modify

PROJ = SPRITE
DEBUG = 0
PROGTYPE = 0
CALLER = 
ARGS = 
DLLS = 
D_RCDEFINES = /d_DEBUG 
R_RCDEFINES = /dNDEBUG 
ORIGIN = MSVC
ORIGIN_VER = 1.00
PROJPATH = D:\WORK\SPRITE\
USEMFC = 0
CC = cl
CPP = cl
CXX = cl
CCREATEPCHFLAG = 
CPPCREATEPCHFLAG = 
CUSEPCHFLAG = 
CPPUSEPCHFLAG = 
FIRSTC = DIB.C       
FIRSTCPP =             
RC = rc
CFLAGS_D_WEXE = /nologo /G2 /W3 /AL /O2 /D "_DEBUG" /GA 
CFLAGS_R_WEXE = /nologo /W3 /AM /O1 /D "NDEBUG" /FR /GA 
LFLAGS_D_WEXE = /NOLOGO /NOD /PACKC:61440 /STACK:10240 /ALIGN:16 /ONERROR:NOEXE  
LFLAGS_R_WEXE = /NOLOGO /NOD /PACKC:61440 /STACK:10240 /ALIGN:16 /ONERROR:NOEXE  
LIBS_D_WEXE = oldnames libw llibcew commdlg.lib mmsystem.lib 
LIBS_R_WEXE = oldnames libw mlibcew commdlg.lib olecli.lib olesvr.lib shell.lib 
RCFLAGS = /nologo 
RESFLAGS = /nologo 
RUNFLAGS = 
DEFFILE = SPRITES\APP.DEF
OBJS_EXT = 
LIBS_EXT = 
!if "$(DEBUG)" == "1"
CFLAGS = $(CFLAGS_D_WEXE)
LFLAGS = $(LFLAGS_D_WEXE)
LIBS = $(LIBS_D_WEXE)
MAPFILE = nul
RCDEFINES = $(D_RCDEFINES)
!else
CFLAGS = $(CFLAGS_R_WEXE)
LFLAGS = $(LFLAGS_R_WEXE)
LIBS = $(LIBS_R_WEXE)
MAPFILE = nul
RCDEFINES = $(R_RCDEFINES)
!endif
!if [if exist MSVC.BND del MSVC.BND]
!endif
SBRS = DIB.SBR \
		DRAW.SBR \
		MAIN.SBR \
		IMAGE.SBR


DIB_DEP = d:\work\sprite\sprites\global.h \
	d:\work\sprite\sprites\dialogs.h


DRAW_DEP = d:\work\sprite\sprites\global.h \
	d:\work\sprite\sprites\dialogs.h


MAIN_DEP = d:\work\sprite\sprites\global.h \
	d:\work\sprite\sprites\dialogs.h


APP_RCDEP = d:\work\sprite\sprites\global.h \
	d:\work\sprite\sprites\dialogs.h \
	d:\work\sprite\sprites\app.ico


IMAGE_DEP = d:\work\sprite\sprites\global.h \
	d:\work\sprite\sprites\dialogs.h


all:	$(PROJ).EXE $(PROJ).BSC

DIB.OBJ:	SPRITES\DIB.C $(DIB_DEP)
	$(CC) $(CFLAGS) $(CCREATEPCHFLAG) /c SPRITES\DIB.C

DRAW.OBJ:	SPRITES\DRAW.C $(DRAW_DEP)
	$(CC) $(CFLAGS) $(CUSEPCHFLAG) /c SPRITES\DRAW.C

MAIN.OBJ:	SPRITES\MAIN.C $(MAIN_DEP)
	$(CC) $(CFLAGS) $(CUSEPCHFLAG) /c SPRITES\MAIN.C

APP.RES:	SPRITES\APP.RC $(APP_RCDEP)
	$(RC) $(RCFLAGS) $(RCDEFINES) -r -FoD:\WORK\SPRITE\APP.RES SPRITES\APP.RC

IMAGE.OBJ:	SPRITES\IMAGE.C $(IMAGE_DEP)
	$(CC) $(CFLAGS) $(CUSEPCHFLAG) /c SPRITES\IMAGE.C


$(PROJ).EXE::	APP.RES

$(PROJ).EXE::	DIB.OBJ DRAW.OBJ MAIN.OBJ IMAGE.OBJ $(OBJS_EXT) $(DEFFILE)
	echo >NUL @<<$(PROJ).CRF
DIB.OBJ +
DRAW.OBJ +
MAIN.OBJ +
IMAGE.OBJ +
$(OBJS_EXT)
$(PROJ).EXE
$(MAPFILE)
d:\msvc\lib\+
$(LIBS)
$(DEFFILE);
<<
	link $(LFLAGS) @$(PROJ).CRF
	$(RC) $(RESFLAGS) APP.RES $@
	@copy $(PROJ).CRF MSVC.BND

$(PROJ).EXE::	APP.RES
	if not exist MSVC.BND 	$(RC) $(RESFLAGS) APP.RES $@

run: $(PROJ).EXE
	$(PROJ) $(RUNFLAGS)


$(PROJ).BSC: $(SBRS)
	bscmake @<<
/o$@ $(SBRS)
<<
