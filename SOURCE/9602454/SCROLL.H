#ifndef _LSK_SCROLL_H
#define _LSK_SCROLL_H


struct SCROLL{
	int index;
	int image;
	int type;
	int count;
	CSize loca;
};



extern SCROLL *scroll;
extern CSize FontHeight;// 각부분의 높이 와 폭 
extern CSize Totalsize;// 진행되고 있는 문서 전체크기
extern CSize totalSize;// 스크롤용 문서의 크기 
extern CSize pageSize;// 한 페이지 크기
extern CSize lineSize;// 스크롤용 라인 크기 
extern CSize margine; // 무조건 스크롤이 있게 함 
extern CSize inmargine; //화면에 표시 할때의 공간 왼쪽
extern CSize outmargine; //오른쪽 

extern CSize current; // 전체의 위치중 지금의 위치
extern CSize start;  // 스크롤중 표시 해야 될부분 
extern int  Scrollcode;// 스크롤의 코드 




#endif

