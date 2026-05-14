proj = sample2

all : $(proj).exe

$(proj).obj : $(proj).c
   cl -c -G2 -W2 -GA -GEf -Zp -Zi -Od $(proj).c

$(proj).exe : $(proj).obj $(proj).def 
   link /CO $(proj).obj,$(proj).exe,nul,libw.lib /NOD:slibce slibcew, $(proj).def
#   rc -40  $(proj).exe
