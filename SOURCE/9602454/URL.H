#ifndef _LSK_URL_H
#define _LSK_URL_H
	
class URL : public CObject {
private:
	CString protocol; //프로토콜을 저장
	CString domain;	// 도메인을 저장 도메인은 연결하고자하는 컴퓨터이름 
	CString port; // 포트번호 기본적으로 80
	CString directory; // 가져오고자하는 화일또는  디렉토리 
	CString url;
	CString send;
	CString method;

public:
	URL();
	~URL();

	CString Getprotocol(); // 프로토콜을 돌려줌
	CString Getdomain();   // 도메인을 돌려줌 
	CString Getport();	   // 포트를 돌려줌
	CString Getdirectory();// 디렉토리를 돌려줌
	CString Getfilename();

	CString Geturl();	   // 입력한 그대로의 url을 돌려줌
	CString Getsend();	   // 서버에게 보낼거 즉 url을 파싱한 결과 
	CString Getmethod();

	void Setprotocol(CString proto);	// 프로토콜을 지정 
	void Setdomain(CString doma);		// 도메인을 지정 
	void Setport(CString po);			// 포트를 지정 
	void Setdirectory(CString dir); // 디렉토리를 지정 
	void Setmethod(CString meth);
	void Seturl(CString ur);		  // url을 통채로 지정 
};

#endif


