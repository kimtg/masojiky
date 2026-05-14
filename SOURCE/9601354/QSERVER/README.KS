
descript.c, descript.h, tf_wclau.c는 UNIX에서 DOS로 카피하는 동안 파일이름이 
짤린경우이므로
unix로 copy할때, descriptor.c, descriptor.h, TF_wclause.c로 각각 
바꾸어서 copy하시기 바랍니다.

qserver를 컴파일하기 위하여는 유닉스환경이어야 합니다.
유닉스에 qserver디렉토리를 만들어 여기에 있는 모든
파일을 카피합니다.
단 makefile은  Makefile로 카피하십시오.
첫글자가 대문자 M이 되게 카피하십시오.

컴파일하기 위하여는 qserver디렉토리에서

 make

을 execution하십시오.
