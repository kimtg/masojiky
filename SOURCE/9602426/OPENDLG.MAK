#
#       makefile for Open Dialog Test
#

##  Compiler options  common to all dlls & exes

CFLAG_D = -nologo -D_X86_ -D_DEBUG -DDEBUG -DWIN32 -DHWPWIN -DHWP32  -J -W3 -Z7 -Zp1 -MD /FpOPENDLG.PCH 
CFLAG_R = -nologo -O2 -D_X86_ -DINC_OLE2 -DWIN32 -DNDEBUG -DHWPWIN -DHWP32  -J -Zp1 -MD 
LFLAG_D = -NOLOGO -DEBUG -DEBUGTYPE:cv -SUBSYSTEM:windows -NOD
LFLAG_R = -NOLOGO -SUBSYSTEM:windows  -NOD
AFLAG_D = -c -Cp -Zi -D_DEBUG
AFLAG_R = -c -Cp

LIBS = kernel32.lib user32.lib gdi32.lib msvcrt.lib comdlg32.lib 

!ifdef	RELEASE
CFLAGS = $(CFLAG_R)
ASFLAGS= $(AFLAG_R)
LFLAGS = $(LFLAG_R)
!else
CFLAGS = $(CFLAG_D)
ASFLAGS= $(AFLAG_D)
LFLAGS = $(LFLAG_D)
!endif


CL=$(CFLAG_D)
CC= cl

#
# DEPENDENCY
#

all : opendlg.exe

OPENDLG_SRCS = opendlg.c 
OPENDLG_OBJS = $(OPENDLG_SRCS:.c=.obj)


.c.obj:
	$(CC) -c $(CFLAGS) $*.c

opendlg.exe : opendlg.res $(OPENDLG_OBJS)
	@echo Linking OPENDLG.EXE
	link $(LFLAGS) @<< $(OPENDLG_OBJS) 
$(LIBS) 
opendlg.res 
-OUT:opendlg.exe 
<<

opendlg.res: 
	rc -r -d_DEBUG opendlg.rc

OPENDLG_DEPS = $(OPENDLG_SRCS:.c=.d)

