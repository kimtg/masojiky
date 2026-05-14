#ifndef _LSK_ELEMENT_H
#define _LSK_ELEMENT_H


class  CElement : public CObject {
public:
	
	CString m_stringData;

	union PASER_ELEMENT {
		
		UINT parser;
		// 폰트일 경우의 상태 
		struct{
			unsigned underline : 1;	//폰트의 언더라인 
			unsigned bold      : 1; //볼드체 
			unsigned italic    : 1; //이탤릭체 
			unsigned size      : 4;	//크기 1-6 
			unsigned path      : 1; //path가 필요할 경우 만 세팅 
			unsigned attri     : 11; // 엘리먼트의 속성 
			unsigned element   : 11;// 엘리먼트를 나타내기 위해 사용 
			unsigned attriflag : 1; // 엘리먼트의 속성이 있는 것과 없는 것을 나타냄 
			unsigned tagflag   : 1; // 태그의 사작과 끝을 나타냄 1:시작 0:종료 
		} Element;  // 기본적인 엘리먼트를 정의 
	}ele;

public:
	CElement();
	~CElement();
	//int IsStart(); //태그가 시작인지 아닌지를 알아봄 
	//int IsText();  // 택스트 인지 아닌지를 알아봄 

	void SetFontSize(int size); // 폰트의 사이즈를 설정
	void SetFontItalic(int OnOff); // 이탤릭테를 설정
	void SetFontBold(int OnOff);   // 볼드체를 설정 
	void SetFontUnderline(int OnOff); // 언더라인을 설정 

	int  GetFontItalic();
	int  GetFontBold();
	int  GetFontUnder();
	int  GetFontSize();



	int GetAttriflag(); // 엘리먼트가 속성이 있는지 없는지를 이리켜 줌 
	int GetElement(); // 엘리먼트를 돌려줌 
	int GetAttri(); //속성이 있는 것에 한하여 속성을 돌려줌 
	int GetPathflag(); // path가 있는 없는 지를 돌려줌
	int GetTagflag();
	CString GetPath(); // path를 돌려줌 

	void SetAttriflag(int OnOff);
	void SetElement(int set);
	void SetAttri(int set);
	void SetPathflag(int OnOff);
	void SetTagflag(int OnOff);
	void SetPath(CString set);


};


#endif






