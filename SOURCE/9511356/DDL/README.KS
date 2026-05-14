
이것은 예제로 설명한  비디오방관리를 위한 정의문입니다.
이것을 이용하여 ddldef.h ddltype.h를 만들기 위하여는
다음과 같이 하십시오.
먼저 SCHEMA디렉토리에 있는 프로그램을 컴파일하십시오.

 그런후 다음과 같이 하십시오.

 schema < video.sch > ddldef.h -1
 schema < video.sch > ddltype.h -2
 schema < video.sch >> ddltype.h -3

만들어진 ddldef.h ddltype.h는  DBMS디렉토리에 
있읍니다. 참고하십시오.

 