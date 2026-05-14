
여기있는 source들은 유닉스에서 컴파일하여야 합니다.
지금 현재는 보기 편하게 DOS file format으로 실려
있읍니다. unix에서  text file의  line끝마다
^M이 나타나지 않게 하기 위하여는 
unix의 mtool를 다음과 같이 사용하십시오.

mcopy -t dosfile unixfile (예제 mcopy -t a:dbms.c . )

디렉토리는 현재와 같은 이름으로 똑같이 만들면
됩니다.
여기있는 디렉토리의 위치는 다른 디렉토리의 위치와 일치하여야 
컴파일됩니다.
예를 들어 dbinit이나 query server등의 디렉토리의 파일들은
다른 디렉토리의 head file을 상대패스로 참조하기때문에 
디렉토리의 위치가 일치하여야 합니다.
( dbinit.c의 경우  #include "../dbms/ddldef.h"와 같은
라인이 포함되어 있기때문에 dbms, dbinit, ddl, qserver등
모든 디렉토리는 같은 level에 있어야 합니다)


