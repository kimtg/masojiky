#
# makefile for HNCUT32.DLL
#
!include <ntwin32.mak>

proj = ut

all: $(proj)32.dll 

$(proj)32.obj: $*.c 
    $(cc) $(cflags) $(cvarsdll) -D_DEBUG $(cdebug) $*.c

$(proj)32.lib $(proj)32.exp: $*.obj 
    $(implib) -machine:$(CPU) $*.obj -out:$*.lib

$(proj)32.dll: $*.obj $*.def
    $(link) $(conflags) $(ldebug) -DEF:$*.def -dll -entry:DllInit$(DLLENTRY) -base:0x20000000 -out:$@ $*.obj $(guilibsdll) w32sut32.lib mpr.lib msvcrt20.lib

