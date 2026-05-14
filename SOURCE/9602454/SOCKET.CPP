#include "stdafx.h"

#include "socket.h"
#include "netmagic.h"
#include "memory.h"
#include "string.h"

Socket::Socket()   // 소켓컨스트락터 
{
	m_s = INVALID_SOCKET;	  // 소켓의 초기 값 
	m_hGetHostByName = NULL ; // 포인터이므로 NULL 을 셋팅
	m_phostent = NULL ;		  // 포인터이므로 NULL 을 셋팅
}

Socket::~Socket()	// 소켓 디스트락터 
{
	if ( m_s != INVALID_SOCKET ) // 소켓이 아직 연결되어 있으면 
	{
		closesocket(m_s);     // 소켓을 닫고 
		m_s = INVALID_SOCKET; // 소켓을 초기화 
	}

}

	

SOCKET Socket::SCreate()
{
	m_s = socket(AF_INET,SOCK_STREAM,0);  // 소켓을 생성 아직 연결을 안됨 

	if(m_s == INVALID_SOCKET)			 // 소켓이 제대로 생성 되지 않았을 경우 
	{
		return m_s;    // 에러를 그냥 돌려줌 
	}
	return m_s;
}	

void Socket::SGetHostByName(char *m_lpszHostName,HANDLE m_hWnd,CNetmagicDoc *pDoc)  // 비동기적으로 이름을 갖고 IP를 얻어내는 함수 
{
	if((m_hGetHostByName = WSAAsyncGetHostByName((HWND)m_hWnd,
		WM_USER + 2 ,m_lpszHostName,
		m_lpszHostEntryBuf,MAXGETHOSTSTRUCT)) ==0 )			  // 윈속에 있는 함수를 호출  이것을 결과는 VIEW에 있는 OnAsyncGetHostByName 으로 옴 
	{
		wsprintf(m_lpszMessage,"호스트 이름을 얻는중 에러가 발생했습니다. 에러번호는 %d", // 에러 일경우 처리 
		WSAGetLastError());
		pDoc->pStatus->SetPaneText(0,m_lpszMessage);
	}
}

int Socket::SWSACancelAsyncRequest()  // 비동기적인 함수 호출후 함수를 취소 할경우 사용 
{
	return WSACancelAsyncRequest(m_hGetHostByName);
}

void Socket::SSetAddr(CString m_stringIP,CString m_stringPort) // 일반적인 어드레스를 지정 
{
	m_addr.sin_family = AF_INET;  // 인터넷에서 사용하는 tcp/ip 를 의미 
	m_addr.sin_port = htons(atoi(m_stringPort)); // 다이얼로그에서 얻은 포트번호를 셋팅 
	m_addr.sin_addr.s_addr = inet_addr(m_stringIP); // 아직은 의미없는 ip어드레스를 셋팅 

	memcpy(&m_in,&m_addr.sin_addr.s_addr,4); // 커넥트에서 사용할 m_in에 카피 

}

void Socket::SConnect(HANDLE m_hWnd,CNetmagicDoc *pDoc) // 소켓을 서버와 연결한다. 꼭 주소가 얻어진 다음에 할수 있다. 
{
	if(WSAAsyncSelect(m_s,(HWND)m_hWnd,WM_USER + 1,FD_CONNECT) == 
		SOCKET_ERROR)	// 비동기 함수의 에러 체크 
	{
		pDoc->pStatus->SetPaneText(0,"서버와 연결중 에러가 발생했습니다.");
	}
	else
	{
		LINGER ling;
		ling.l_onoff = 1; 
		ling.l_linger = 1 ;
		setsockopt(m_s,SOL_SOCKET,SO_LINGER,(LPSTR)&ling,sizeof(ling));
	
		if( connect(m_s,(LPSOCKADDR)&(m_addr),sizeof(m_addr)) == SOCKET_ERROR ) // 윈속의 커넥트 함수 
		{
			int nError = WSAGetLastError();
			if ( nError != WSAEWOULDBLOCK)  // 에러 체크 
				pDoc->pStatus->SetPaneText(0,"서버와 연결을 시도 하는중 에러가 발생했습니다.에러번호는 %d",nError);
		}
	}
}

int Socket::SSend(CString s_send,CNetmagicDoc * pDoc) // 열결된 소켓으로 데이타를 보냄 
{
	if ( m_s != INVALID_SOCKET )  // 소켓이 연결된 경우에만 보냄 
	{
		nByteSent = send(m_s,s_send,s_send.GetLength(),0); // m_s 는 소켓 s_send 는 보내고자하는 곳의 포인터 s_send.GetLength()는 보내고자하는 바이트수 

		if (nByteSent == SOCKET_ERROR) // 보내고 난후 에러 체크 
		{
			nError = WSAGetLastError();
			if ( nError != WSAEWOULDBLOCK)
			{
				wsprintf(m_lpszMessage,"데이타를 보내중 에러가 발생했습니다.에러번호는 %d ",
				   nError);
				pDoc->pStatus->SetPaneText(0,m_lpszMessage);
			}
		}
		return nByteSent;
	}

	return 0 ;

}



BEGIN_MESSAGE_MAP(Socket, CWnd)
	//{{AFX_MSG_MAP(Socket)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// Socket message handlers

BOOL Socket::Create(LPCTSTR lpszClassName, LPCTSTR lpszWindowName, DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID, CCreateContext* pContext)  // 무의미 
{
	// TODO: Add your specialized code here and/or call the base class
	
	return CWnd::Create(lpszClassName, lpszWindowName, dwStyle, rect, pParentWnd, nID, pContext);
}
