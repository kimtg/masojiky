
여기있는 source들은 유닉스에서 컴파일하여야 합니다.
지금 현재는 보기 편하게 DOS file format으로 실려
있읍니다. unix에서  text file의  line끝마다
^M이 나타나지 않게 하기 위하여는 
unix의 mtool를 다음과 같이 사용하십시오.

mcopy -t dosfile unixfile (예제 mcopy -t a:dbms.c . )

디렉토리는 현재와 같은 이름으로 똑같이 만들면
됩니다.

참고로 dbms execution file을 만들었다 하더라도
dbms만으로는 활용이 곤란합니다.
Query server와   unixclient가 있으야 실제
돌아가는 모습을 볼수있읍니다.
지금은 source code분석을 위하여 활용하십시오.


