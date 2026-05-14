#ifndef _LSK_SOCKET_H
#define _LSK_SOCKET_H

#include "winsock.h"
#include "GLOBAL.H"
#include "netmadoc.h"

#define HOST_NAME_LEN (50)

/////////////////////////////////////////////////////////////////////////////
// Socket window

class Socket : public CWnd
{
// Construction
public:
	Socket();  //소켓 컨스트락터
	
// Attributes
public:
	SOCKET m_s;  //소켓 
	SOCKADDR_IN m_addr; // 소켓에서 사용하는 주소 
	IN_ADDR  m_in;		// 인터넷에서 사용하는 인터넷순서로 되어있는 주소 
	HANDLE m_hGetHostByName;  //이름으로  ip 어드레스를 얻는 함수에서 돌려주는 핸들 
	PHOSTENT m_phostent;	  //이름으로 ip어드레스를 얻을때 사용하는 구조체 
	char m_lpszHostEntryBuf[MAXGETHOSTSTRUCT]; // 이름으로 ip 어드레스를 얻을때 사용하는 버퍼와 얻을수 있는 최대 크기 
	char m_lpszHostName[HOST_NAME_LEN];  //이름을 저장하는 곳 
	char m_lpszMessage[100];		 // 메시지를 표시하기 위해 사용하는 버퍼 
	int  nByteSent;					 // 보내지는 바이트 
	int  nError ;					 // 에러코드를 표시하기위해 사용되는 변수 


// Operations
public:
   SOCKET SCreate(void);			 //소켓을 생성한다. 
   void SGetHostByName(char* m_lpszHostName,HANDLE m_hWnd,CNetmagicDoc *pDoc); //비동기적으로 ip어드레스를 얻는다.
   int  SWSACancelAsyncRequest(void ); //비동기적인 함수호출에 대한 취소를 하는 함수.
   void SSetAddr(CString m_stringIP,CString m_stringPort); // 기본적인 어드레스를 입력한다. 
   void SConnect(HANDLE  m_hWnd,CNetmagicDoc *pDoc); // 얻어진 어드레스를 갖고 연결을 시도한다. 
   int  SSend(CString url,CNetmagicDoc *pDoc); // 소켓을 사용하여 데이타를 전송 

   
	
// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(Socket)
	public:
	virtual BOOL Create(LPCTSTR lpszClassName, LPCTSTR lpszWindowName, DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID, CCreateContext* pContext = NULL);// 의미없음. 
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~Socket();

	// Generated message map functions
protected:
	//{{AFX_MSG(Socket)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////
#endif

