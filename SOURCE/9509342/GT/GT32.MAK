# *********************************************************
#  makefile: for gt32.dll
#
#
# *********************************************************


# Nmake macros for building Windows 32-Bit applications

!include <ntwin32.mak>

proj = gt32

all: $(proj).dll

# Update the object file if necessary

$(proj).obj: $(proj).c
    $(cc) $(cdebug) $(cflags) $(cvars) $(proj).c

# Update the import library

$(proj).exp : $(proj).def
   $(implib) -machine:$(CPU)     \
             -def:$(proj).def        \
             -out:$(proj).lib \
             $(proj).obj

# Update the dynamic link library

$(proj).dll: $(proj).obj $(proj).exp
    $(link) $(linkdebug)     \
            -base:0x1C000000  \
            -dll              \
            -entry:_DllMainCRTStartup$(DLLENTRY)    \
            -out:$(proj).dll   \
            $(proj).exp $(proj).obj $(guilibsdll)
