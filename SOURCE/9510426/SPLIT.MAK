# Microsoft Visual C++ generated build script - Do not modify

PROJ = SPLIT
DEBUG = 1
PROGTYPE = 0
CALLER = 
ARGS = 
DLLS = 
D_RCDEFINES = /d_DEBUG
R_RCDEFINES = /dNDEBUG
ORIGIN = MSVC
ORIGIN_VER = 1.00
PROJPATH = C:\SQL-SRC\2\STAND\
USEMFC = 1
CC = cl
CPP = cl
CXX = cl
CCREATEPCHFLAG = 
CPPCREATEPCHFLAG = 
CUSEPCHFLAG = 
CPPUSEPCHFLAG = 
FIRSTC =             
FIRSTCPP = STDAFX.CPP  
RC = rc
CFLAGS_D_WEXE = /nologo /G2 /W4 /Zi /AL /YX /Od /D "_DEBUG" /FR /Zn /GA /Fd"SPLIT.PDB" /Fp"SPLIT.PCH"
CFLAGS_R_WEXE = /nologo /Gs /G2 /W3 /AM /YX /O1 /D "NDEBUG" /FR /GA /Fp"SPLIT.PCH"
LFLAGS_D_WEXE = /NOLOGO /NOD /PACKC:61440 /STACK:10240 /ALIGN:16 /ONERROR:NOEXE /CO  
LFLAGS_R_WEXE = /NOLOGO /NOD /PACKC:61440 /STACK:10240 /ALIGN:16 /ONERROR:NOEXE  
LIBS_D_WEXE = lafxcwd oldnames libw llibcew commdlg.lib shell.lib 
LIBS_R_WEXE = mafxcw oldnames libw mlibcew commdlg.lib shell.lib 
RCFLAGS = /nologo /z
RESFLAGS = /nologo /t
RUNFLAGS = 
DEFFILE = SPLIT.DEF
OBJS_EXT = 
LIBS_EXT = ..\..\LIB\CB51.LIB 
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
SBRS = STDAFX.SBR \
		SPLIT.SBR \
		MAINFRM.SBR \
		SPLITDOC.SBR \
		SSSVIEW.SBR \
		AAAVIEW.SBR \
		CODE.SBR \
		PARSE.SBR \
		SEL.SBR \
		DBASEDLG.SBR \
		DROPDLG.SBR \
		DRDLG.SBR \
		USEDLG.SBR \
		BITMAPDL.SBR \
		GENE.SBR \
		CDIB.SBR \
		DBCREDLG.SBR \
		CRETABLE.SBR \
		TABLEDLG.SBR \
		INSERTDL.SBR \
		SQLDLAG.SBR


CB51_DEP = 

SPLIT_RCDEP = c:\sql-src\2\stand\res\split.ico \
	res\icon1.ico \
	res\bitmap1.bmp \
	res\bitmap2.bmp \
	res\bitmap3.bmp \
	res\bitmap4.bmp \
	res\cursor1.cur \
	res\split.rc2


STDAFX_DEP = c:\sql-src\2\stand\stdafx.h


SPLIT_DEP = c:\sql-src\2\stand\stdafx.h \
	c:\sql-src\2\stand\split.h \
	c:\sql-src\2\stand\d4all.h \
	c:\sql-src\2\stand\header.h \
	c:\sql-src\2\stand\code.h \
	c:\sql-src\2\stand\sel.h \
	c:\sql-src\2\stand\mainfrm.h \
	c:\sql-src\2\stand\splitdoc.h \
	c:\sql-src\2\stand\sssview.h


MAINFRM_DEP = c:\sql-src\2\stand\stdafx.h \
	c:\sql-src\2\stand\split.h \
	c:\sql-src\2\stand\mainfrm.h \
	c:\sql-src\2\stand\d4all.h \
	c:\sql-src\2\stand\header.h \
	c:\sql-src\2\stand\code.h \
	c:\sql-src\2\stand\sel.h \
	c:\sql-src\2\stand\splitdoc.h \
	c:\sql-src\2\stand\splitvw.h \
	c:\sql-src\2\stand\sssview.h \
	c:\sql-src\2\stand\aaaview.h


SPLITDOC_DEP = c:\sql-src\2\stand\stdafx.h \
	c:\sql-src\2\stand\split.h \
	c:\sql-src\2\stand\d4all.h \
	c:\sql-src\2\stand\header.h \
	c:\sql-src\2\stand\code.h \
	c:\sql-src\2\stand\sel.h \
	c:\sql-src\2\stand\splitdoc.h


SSSVIEW_DEP = c:\sql-src\2\stand\stdafx.h \
	c:\sql-src\2\stand\split.h \
	c:\sql-src\2\stand\d4all.h \
	c:\sql-src\2\stand\header.h \
	c:\sql-src\2\stand\code.h \
	c:\sql-src\2\stand\sel.h \
	c:\sql-src\2\stand\splitdoc.h \
	c:\sql-src\2\stand\sssview.h \
	c:\sql-src\2\stand\aaaview.h \
	c:\sql-src\2\stand\parse.h \
	c:\sql-src\2\stand\dbasedlg.h


AAAVIEW_DEP = c:\sql-src\2\stand\stdafx.h \
	c:\sql-src\2\stand\d4all.h \
	c:\sql-src\2\stand\header.h \
	c:\sql-src\2\stand\split.h \
	c:\sql-src\2\stand\code.h \
	c:\sql-src\2\stand\sel.h \
	c:\sql-src\2\stand\splitdoc.h \
	c:\sql-src\2\stand\aaaview.h \
	c:\sql-src\2\stand\infodlg.h \
	c:\sql-src\2\stand\bitmapdl.h \
	c:\sql-src\2\stand\gene.h \
	c:\sql-src\2\stand\cdib.h


CODE_DEP = c:\sql-src\2\stand\stdafx.h \
	c:\sql-src\2\stand\d4all.h \
	c:\sql-src\2\stand\header.h \
	c:\sql-src\2\stand\code.h


PARSE_DEP = c:\sql-src\2\stand\stdafx.h \
	c:\sql-src\2\stand\d4all.h \
	c:\sql-src\2\stand\header.h \
	c:\sql-src\2\stand\parse.h \
	c:\sql-src\2\stand\code.h \
	c:\sql-src\2\stand\sel.h \
	c:\sql-src\2\stand\splitdoc.h


SEL_DEP = c:\sql-src\2\stand\stdafx.h \
	c:\sql-src\2\stand\d4all.h \
	c:\sql-src\2\stand\header.h \
	c:\sql-src\2\stand\code.h \
	c:\sql-src\2\stand\splitdoc.h \
	c:\sql-src\2\stand\sel.h


DBASEDLG_DEP = c:\sql-src\2\stand\stdafx.h \
	c:\sql-src\2\stand\split.h \
	c:\sql-src\2\stand\d4all.h \
	c:\sql-src\2\stand\drdlg.h \
	c:\sql-src\2\stand\dbasedlg.h \
	c:\sql-src\2\stand\usedlg.h \
	c:\sql-src\2\stand\dbcredlg.h \
	c:\sql-src\2\stand\header.h \
	c:\sql-src\2\stand\code.h \
	c:\sql-src\2\stand\sel.h \
	c:\sql-src\2\stand\splitdoc.h \
	c:\sql-src\2\stand\sssview.h


DROPDLG_DEP = c:\sql-src\2\stand\stdafx.h \
	c:\sql-src\2\stand\split.h \
	c:\sql-src\2\stand\dropdlg.h


DRDLG_DEP = c:\sql-src\2\stand\stdafx.h \
	c:\sql-src\2\stand\split.h \
	c:\sql-src\2\stand\drdlg.h \
	c:\sql-src\2\stand\dbasedlg.h


USEDLG_DEP = c:\sql-src\2\stand\stdafx.h \
	c:\sql-src\2\stand\split.h \
	c:\sql-src\2\stand\usedlg.h \
	c:\sql-src\2\stand\d4all.h


BITMAPDL_DEP = c:\sql-src\2\stand\stdafx.h \
	c:\sql-src\2\stand\split.h \
	c:\sql-src\2\stand\bitmapdl.h


GENE_DEP = c:\sql-src\2\stand\stdafx.h \
	c:\sql-src\2\stand\split.h \
	c:\sql-src\2\stand\gene.h \
	c:\sql-src\2\stand\cdib.h


CDIB_DEP = c:\sql-src\2\stand\stdafx.h \
	c:\sql-src\2\stand\cdib.h


DBCREDLG_DEP = c:\sql-src\2\stand\stdafx.h \
	c:\sql-src\2\stand\split.h \
	c:\sql-src\2\stand\dbcredlg.h \
	c:\sql-src\2\stand\dbasedlg.h


CRETABLE_DEP = c:\sql-src\2\stand\stdafx.h \
	c:\sql-src\2\stand\split.h \
	c:\sql-src\2\stand\cretable.h


TABLEDLG_DEP = c:\sql-src\2\stand\stdafx.h \
	c:\sql-src\2\stand\split.h \
	c:\sql-src\2\stand\tabledlg.h


INSERTDL_DEP = c:\sql-src\2\stand\stdafx.h \
	c:\sql-src\2\stand\split.h \
	c:\sql-src\2\stand\insertdl.h


SQLDLAG_DEP = c:\sql-src\2\stand\stdafx.h \
	c:\sql-src\2\stand\split.h \
	c:\sql-src\2\stand\sqldlag.h


all:	$(PROJ).EXE $(PROJ).BSC

SPLIT.RES:	SPLIT.RC $(SPLIT_RCDEP)
	$(RC) $(RCFLAGS) $(RCDEFINES) -r SPLIT.RC

STDAFX.OBJ:	STDAFX.CPP $(STDAFX_DEP)
	$(CPP) $(CFLAGS) $(CPPCREATEPCHFLAG) /c STDAFX.CPP

SPLIT.OBJ:	SPLIT.CPP $(SPLIT_DEP)
	$(CPP) $(CFLAGS) $(CPPUSEPCHFLAG) /c SPLIT.CPP

MAINFRM.OBJ:	MAINFRM.CPP $(MAINFRM_DEP)
	$(CPP) $(CFLAGS) $(CPPUSEPCHFLAG) /c MAINFRM.CPP

SPLITDOC.OBJ:	SPLITDOC.CPP $(SPLITDOC_DEP)
	$(CPP) $(CFLAGS) $(CPPUSEPCHFLAG) /c SPLITDOC.CPP

SSSVIEW.OBJ:	SSSVIEW.CPP $(SSSVIEW_DEP)
	$(CPP) $(CFLAGS) $(CPPUSEPCHFLAG) /c SSSVIEW.CPP

AAAVIEW.OBJ:	AAAVIEW.CPP $(AAAVIEW_DEP)
	$(CPP) $(CFLAGS) $(CPPUSEPCHFLAG) /c AAAVIEW.CPP

CODE.OBJ:	CODE.CPP $(CODE_DEP)
	$(CPP) $(CFLAGS) $(CPPUSEPCHFLAG) /c CODE.CPP

PARSE.OBJ:	PARSE.CPP $(PARSE_DEP)
	$(CPP) $(CFLAGS) $(CPPUSEPCHFLAG) /c PARSE.CPP

SEL.OBJ:	SEL.CPP $(SEL_DEP)
	$(CPP) $(CFLAGS) $(CPPUSEPCHFLAG) /c SEL.CPP

DBASEDLG.OBJ:	DBASEDLG.CPP $(DBASEDLG_DEP)
	$(CPP) $(CFLAGS) $(CPPUSEPCHFLAG) /c DBASEDLG.CPP

DROPDLG.OBJ:	DROPDLG.CPP $(DROPDLG_DEP)
	$(CPP) $(CFLAGS) $(CPPUSEPCHFLAG) /c DROPDLG.CPP

DRDLG.OBJ:	DRDLG.CPP $(DRDLG_DEP)
	$(CPP) $(CFLAGS) $(CPPUSEPCHFLAG) /c DRDLG.CPP

USEDLG.OBJ:	USEDLG.CPP $(USEDLG_DEP)
	$(CPP) $(CFLAGS) $(CPPUSEPCHFLAG) /c USEDLG.CPP

BITMAPDL.OBJ:	BITMAPDL.CPP $(BITMAPDL_DEP)
	$(CPP) $(CFLAGS) $(CPPUSEPCHFLAG) /c BITMAPDL.CPP

GENE.OBJ:	GENE.CPP $(GENE_DEP)
	$(CPP) $(CFLAGS) $(CPPUSEPCHFLAG) /c GENE.CPP

CDIB.OBJ:	CDIB.CPP $(CDIB_DEP)
	$(CPP) $(CFLAGS) $(CPPUSEPCHFLAG) /c CDIB.CPP

DBCREDLG.OBJ:	DBCREDLG.CPP $(DBCREDLG_DEP)
	$(CPP) $(CFLAGS) $(CPPUSEPCHFLAG) /c DBCREDLG.CPP

CRETABLE.OBJ:	CRETABLE.CPP $(CRETABLE_DEP)
	$(CPP) $(CFLAGS) $(CPPUSEPCHFLAG) /c CRETABLE.CPP

TABLEDLG.OBJ:	TABLEDLG.CPP $(TABLEDLG_DEP)
	$(CPP) $(CFLAGS) $(CPPUSEPCHFLAG) /c TABLEDLG.CPP

INSERTDL.OBJ:	INSERTDL.CPP $(INSERTDL_DEP)
	$(CPP) $(CFLAGS) $(CPPUSEPCHFLAG) /c INSERTDL.CPP

SQLDLAG.OBJ:	SQLDLAG.CPP $(SQLDLAG_DEP)
	$(CPP) $(CFLAGS) $(CPPUSEPCHFLAG) /c SQLDLAG.CPP


$(PROJ).EXE::	SPLIT.RES

$(PROJ).EXE::	STDAFX.OBJ SPLIT.OBJ MAINFRM.OBJ SPLITDOC.OBJ SSSVIEW.OBJ AAAVIEW.OBJ \
	CODE.OBJ PARSE.OBJ SEL.OBJ DBASEDLG.OBJ DROPDLG.OBJ DRDLG.OBJ USEDLG.OBJ BITMAPDL.OBJ \
	GENE.OBJ CDIB.OBJ DBCREDLG.OBJ CRETABLE.OBJ TABLEDLG.OBJ INSERTDL.OBJ SQLDLAG.OBJ $(OBJS_EXT) $(DEFFILE)
	echo >NUL @<<$(PROJ).CRF
STDAFX.OBJ +
SPLIT.OBJ +
MAINFRM.OBJ +
SPLITDOC.OBJ +
SSSVIEW.OBJ +
AAAVIEW.OBJ +
CODE.OBJ +
PARSE.OBJ +
SEL.OBJ +
DBASEDLG.OBJ +
DROPDLG.OBJ +
DRDLG.OBJ +
USEDLG.OBJ +
BITMAPDL.OBJ +
GENE.OBJ +
CDIB.OBJ +
DBCREDLG.OBJ +
CRETABLE.OBJ +
TABLEDLG.OBJ +
INSERTDL.OBJ +
SQLDLAG.OBJ +
$(OBJS_EXT)
$(PROJ).EXE
$(MAPFILE)
c:\msvc\lib\+
c:\msvc\mfc\lib\+
..\..\LIB\CB51.LIB+
$(LIBS)
$(DEFFILE);
<<
	link $(LFLAGS) @$(PROJ).CRF
	$(RC) $(RESFLAGS) SPLIT.RES $@
	@copy $(PROJ).CRF MSVC.BND

$(PROJ).EXE::	SPLIT.RES
	if not exist MSVC.BND 	$(RC) $(RESFLAGS) SPLIT.RES $@

run: $(PROJ).EXE
	$(PROJ) $(RUNFLAGS)


$(PROJ).BSC: $(SBRS)
	bscmake @<<
/o$@ $(SBRS)
<<
