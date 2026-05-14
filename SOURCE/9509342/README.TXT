Universal Thunk 예제 
-------------------
각각 <리스트 1>부터 <리스트 5>까지이다. 
ut16.c속에는 16비트 응용 프로시져가 포함되어 있음을 주의하라 
(You need w32sut.h and w32sut16.lib, w32sut32.lib 
from Win32SDK for Win32s to compile this)
sample1.c : 32비트 프로그램으로 UT를 쓰는 예제 메인 프로그램
ut32.c    : 32비트 UT쪽 DLL
ut32.def  : 32비트 UT쪽 모듈정의 파일
ut16.c    : 16비트 UT쪽 DLL
ut16.def  : 16비트 UT쪽 모듈정의 파일 

Generic Thunk 예제 
-------------------
각각 <리스트 6>부터 <리스트 9>까지이다. 
gt32.c속에는 32비트 응용 프로시져가 포함되어 있음을 주의하라 
그리고 지면 관계상 sample2.c에는 16비트쪽 GT를 포함시켰다.

sample2.c : 16비트 프로그램으로 GT를 쓰는 예제 메인 프로그램
sample2.def: 16비트 메인 모듈정의 파일
gt32.c     : 32비트 GT DLL
gt32.def   : 32비트 GT DLL의 모듈정의 파일 
