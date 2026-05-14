hcopts = -n
cc     = cl
cdebug = -Zipe -O2 -D_DEBUG
cflags = -c -AM -Gsw -W3 $(cdebug) 
cvars  = -D$(ENV)
linkdebug = 
link   = link $(linkdebug)
guiflags = /NOE /NOD 
guilibs = ,,libw mlibcew,

proj = UT16

all: $(proj).dll


# Update the object file if necessary
$(proj).obj: $*.c  
    $(cc) $(cflags) $(cvars) $(cdebug) $*.c

$(proj).dll: $*.obj $*.def
    $(link) $(guiflags) $*.obj, $*.dll, $*.map,libw mdllcew w32sut16, $*.DEF /LI 

