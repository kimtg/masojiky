#ifndef _LSK_DISPLAY_H
#define _LSK_DISPLAY_H

#include "element.h"
#include "scroll.h"
#include "define.h"
#include "object.h"
#include "netmadoc.h"
#include "global.h"
#include "anchor.h"
#include "pics32.h"
#include "control.h"

typedef struct {
	CSize loca;
	int   type;
}Type;


class Now : public CObject {  // 현재의 위치를 저장할 클래스 
public:
	int index; // 인덱스르 저장 
	int flag; // 현재 텍스트의 상태를 나타냄 
	int length;// 텍스트의 길이를 나타냄 0 이 기본값 
	int doing; // 텍스트가 화면에 표시여부 
	int image;// 그림이 있음 나타냄 
	int type;
	int count;
	CSize loca;// 표시될 위치를 나타냄 
public:
	Now();
	Now(const Now& now);
	const Now& operator = (const Now& now );
	~Now();

};

class Display : public CObject
{
private:

	CFont *pOldFont;//폰트를 저장할 표인터
	CFont *m_font;  //폰트를 저장할 포인터
	LOGFONT  Logf;	// 로그폰트 
	CObList  *line;	// 한라인을 관리할 리스트 
	POSITION pos;	// 엘리먼트의 포지션 
	CElement *dis;  // 엘리먼트 포인터
	CSize    TextSize; //텍스트의 크기 
	CSize    imsi;   
	CSize    local;
	CString  temp;
	Now 	*th;	 // 현재의 위치및 데이타를 받을 클래스 포인터 
	Now     *now;
	CPics   *pic;

	int contiline;	// 계속해서 표시 할 여부를 나타냄 
	int element;    // 엘리먼트의 번호 
	int big;        // 한라인에 표시 될것중 가장 큰것의 높이 
	int count;      // 리스트에 달린 엘리먼트의 갯수 
	char FLAG[15];
	CSize point;	// 현재 라인에서의 위치 

public:

	Display();
	~Display();

	CCheck    check;
	CPass     pass;
	CRadio    radio;
	CTextbox  textbox;

	CElement* GetEle(CNetmagicDoc *pDoc,Now *now);
		// 엘리먼트표인터를 돌려줌 
	CElement* GetEle(CNetmagicDoc *pDoc,int i);
		// 엘리먼트표인터를 돌려줌 
	CSize Start();
		// 스크롤시 시작점을 구하여 돌려줌 
	void 	  SetFont(CElement *dis);
		// 폰트를 설정한다.
	void 	  display(CDC* pDC,CNetmagicDoc *pDoc);
		 // 화면 디스플레이의 전반을 관리
	void      Deleteline();
		// 리스트에 있는 것을 지움 
	void      SaveLoca(Now* th,CSize imsi,CSize local,int y);
		// 위치를 저장한다.
	int       Getlistbig();
		// 리스트에 있는 것중  가장 큰것을 구함 
	int       Line(CDC *pDC,CNetmagicDoc *pDoc,Now *now,CSize imsi,int big,int y);
		// 한라인을 표시한다.
	Type       Attripar(CNetmagicDoc *pDoc,CDC *pDC,CElement *dis,Now &now);
		// 속성을 파싱한다.
	Type       Elepar(CDC *pDC,CNetmagicDoc *pDoc,CElement *dis,int OnOff,Now &now,int set);
		 //엘리먼트를 파싱한다.
	Now       Scroll(CDC* pDC,CNetmagicDoc *pDoc,Now now,int &index,int OnOff);
		// 각 특성을 배분한다.
	Now       Linedis(CDC* pDC,CNetmagicDoc *pDoc,Now now,int contiline,int OnOff,int start);	
		// 한라인씩 디스플레이를 한다.
	CString   Dividetemp(CDC *pDC,CNetmagicDoc *pDoc,CElement *dis,Now *now,CString temp,CSize TextSize,CSize point,int OnOff);
		//한줄로 표시할수 없는 문자열을 나눈다.
	Now       Setflag(Now *now,int &len,int big);
		// 넘겨줄 플래그를 셋팅한다.
	CSize     LineBig(CDC *pDC,CNetmagicDoc *pDoc,Now *now);
		//한줄에 표시할것중 가장큰것을 구함 
	CSize     Settextsize(CDC *pDC,CNetmagicDoc *pDoc,CElement *dis,Now *now,CString temp);
		// 표시할 텍스트의 크기를 구한다.
	CString   Gettemp(CString temp,Now *now,int big);	
		// 이전에 표시된것말고 계속 표시 되어야 할부분을 얻는다.
};																		 

#endif



	
