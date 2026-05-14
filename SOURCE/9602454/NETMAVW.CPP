// netmavw.cpp : implementation of the CNetmagicView class
//

#include "stdafx.h"
#include "netmagic.h"

#include "netmadoc.h"
#include "netmavw.h"
#include "object.h"
#include "open.h"
#include "control.h"

#include "memory.h"
#include "string.h"
#include "iostream.h"
#include "stdlib.h"
#include "afxwin.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CNetmagicView

IMPLEMENT_DYNCREATE(CNetmagicView, CScrollView)

BEGIN_MESSAGE_MAP(CNetmagicView, CScrollView)
	//{{AFX_MSG_MAP(CNetmagicView)
	ON_MESSAGE(WM_USER_ASYNC_SELECT,OnAsyncSelect)
	ON_MESSAGE(WM_USER_ASYNCGETHOSTBYNAME, OnAsyncGetHostByName)
	ON_WM_KEYDOWN()
	ON_COMMAND(ID_OPEN_LOCATION, OnOpenLocation)
	ON_MESSAGE(WM_USER_COMBO,OnCombo)
	ON_MESSAGE(WM_USER_CONTINUE,OnContinue)
	ON_WM_SIZE()
	ON_WM_ERASEBKGND()
	ON_WM_QUERYNEWPALETTE()
	ON_WM_PALETTECHANGED()
	ON_COMMAND(ID_FILE_OPEN, OnFileOpen)
	ON_WM_LBUTTONDOWN()
	ON_COMMAND(ID_BOOKMARKS_ADD, OnBookmarksAdd)
	ON_COMMAND(ID_ITEM0, OnItem0)
	ON_COMMAND(ID_ITEM1, OnItem1)
	ON_COMMAND(ID_ITEM2, OnItem2)
	ON_COMMAND(ID_ITEM3, OnItem3)
	ON_COMMAND(ID_ITEM4, OnItem4)
	ON_COMMAND(ID_ITEM5, OnItem5)
	ON_COMMAND(ID_ITEM6, OnItem6)
	ON_COMMAND(ID_ITEM7, OnItem7)
	ON_COMMAND(ID_ITEM8, OnItem8)
	ON_COMMAND(ID_ITEM9, OnItem9)
	ON_WM_WINDOWPOSCHANGED()
	//}}AFX_MSG_MAP
	// Standard printing commands
	ON_COMMAND(ID_FILE_PRINT, CScrollView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, CScrollView::OnFilePrintPreview)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CNetmagicView construction/destruction

CNetmagicView::CNetmagicView()
{
	url = NULL ;
	now = 0 ;
	parflag = FALSE ;
	localflag = FALSE ;
	resflag = FALSE ;
	donflag = FALSE ;
	scrollflag = FALSE ;
	Disp = NULL ;
	scroll = NULL ;
	current.cx = 0 ;
	current.cy = 0 ;
	outflag = FALSE;
	start.cx = 0 ;
	start.cy = 0 ;
	loadflag = 0 ;
//	show = NULL ;
	viewport.x = 0 ;
	viewport.y = 0 ;
	contiflag = FALSE;
	Length = FALSE ;
	new_menu_ID = ID_ITEM0;
}	

CNetmagicView::~CNetmagicView()
{
	if ( scroll != NULL )
		delete[] scroll;
	if ( Disp != NULL )
		delete Disp;
//	if ( show != NULL )
//		delete show;
}
/////////////////////////////////////////////////////////////////////////////
// CNetmagicView drawing

void CNetmagicView::OnDraw(CDC* pDC)
{
	CNetmagicDoc *pDoc = GetDocument();
	if ( pDoc->display != NULL ) // 파싱용 리스트 
	{
		if ( parflag == TRUE )	// 파싱이 다되었다면 
		{
			int i;
			if ( pDoc->list != NULL )
			i = pDoc->list->GetCount();
			if ( i == pDoc->using )
			{
				LoadGraphics(pDC,pDoc);
			    Disp->display(pDC,pDoc);
				loadflag = TRUE;
				return;
			}

			if (loadflag == TRUE )
			{
			    Disp->display(pDC,pDoc);
			}
		}
	}
}
			
/////////////////////////////////////////////////////////////////////////////
// CNetmagicView printing

BOOL CNetmagicView::OnPreparePrinting(CPrintInfo* pInfo)
{
	// default preparation
	return DoPreparePrinting(pInfo);
}

void CNetmagicView::OnBeginPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add extra initialization before printing
}

void CNetmagicView::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add cleanup after printing
}

/////////////////////////////////////////////////////////////////////////////
// CNetmagicView diagnostics

#ifdef _DEBUG
void CNetmagicView::AssertValid() const
{
	CScrollView::AssertValid();
}

void CNetmagicView::Dump(CDumpContext& dc) const
{
	CScrollView::Dump(dc);
}

CNetmagicDoc* CNetmagicView::GetDocument() // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CNetmagicDoc)));
	return (CNetmagicDoc*)m_pDocument;
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CNetmagicView message handlers

void CNetmagicView::OnInitialUpdate() 
{
	CNetmagicDoc *pDoc = GetDocument();
	pDoc->urllist = new CObList;

	Rgb = RGB(192,192,192);
	// TODO: Add your specialized code here and/or call the base class
	CRect  rect;
	margine.cx = 20; // 스크롤이 계속 있을 수 있도록 
	margine.cy = 20;

	inmargine.cx = 7;// 화면에 표시될 때 공간 왼쪽 
	inmargine.cy = 7;

	outmargine.cx = 30 ; // 오른쪽 
	outmargine.cy = 30 ;

	dlg.m_stringIP ="yun";
	dlg.m_stringPort ="80";

	pDoc->pStatus = (CStatusBar *)AfxGetApp()->m_pMainWnd->GetDescendantWindow(ID_VIEW_STATUS_BAR);
	pDoc->pStatus->SetPaneText(0,"대기중 !");

	GetClientRect(rect);
	totalSize = rect.Size() + margine;
	pageSize = CSize(rect.Width() , rect.Height() );
	lineSize = CSize(rect.Width() / 10, rect.Height() / 10 );
	SetScrollSizes(MM_TEXT,totalSize,pageSize,lineSize);

	MenuInit();

	CScrollView::OnInitialUpdate();
}

LONG CNetmagicView::OnAsyncGetHostByName(UINT wParam,LONG lParam)
{
	CNetmagicDoc *pDoc = GetDocument();
	if( WSAGETASYNCERROR(lParam) != 0)
	{
		CString string;
		char pszMessage[100];  //  에러가 발생할경우 에러번호를 확인 
		wsprintf(pszMessage, "호스트 이름을 얻는중 에러가 발생했습니다. 에러번호는 %d",WSAGETASYNCERROR(lParam) );
		string = pszMessage;
	 	pDoc->pStatus->SetPaneText(0,string);
	}
	else
	{		// 비동기적으로  이름을 사용하여 ip어드레스를 요청한후 결과가 제대로 넘어온경우 
		POSITION pos ;  
		Object *obj ;
	  if( pDoc->list != NULL )
	  {
		pos = pDoc->list->FindIndex(pDoc->using);  // 지금 소켓을 사용하고 있는 어브젝트의 인덱스 
		if ( pos != NULL )
		{
			obj = (Object *)pDoc->list->GetAt(pos);  // 인덱스를 사용하여 어브젝트의 포인터를 얻어옴 
			obj->m_phostent = (PHOSTENT)obj->m_lpszHostEntryBuf;  // 얻어온 내용을 저장 
			memcpy(&(obj->m_in),obj->m_phostent->h_addr_list[0],4); // 인터넷 순서의 내용으로 저장 
			memcpy(&(obj->m_addr.sin_addr.s_addr),&(obj->m_in),4); // 구조체의 내용도 바꿔줌 
			obj->SConnect((HANDLE)m_hWnd,pDoc);  // 이제 연결을 요청할수 있다. 
		}
	  }
	}

	return 0L;
}

void CNetmagicView::OnGraphic(UINT wParam,LONG lParam)
{
	CString string;
	char pszMessage[1024];
	static char pBuf[1024];
	int nBytesRecv;
	int nError ;
	int ResHeader;   // response 헤더의 길이 
	POSITION pos;
	Object *obj;



	CClientDC dc(this);
	CWindowDC wnddc(GetParentFrame());

	CNetmagicDoc* pDoc = GetDocument();

	if ( pDoc->list == NULL ) return ;

		if ((pos = pDoc->list->FindIndex(pDoc->using))) //지금 소켓을 사용하고 있는 어브젝트의 위치 
			obj =(Object *)pDoc->list->GetAt(pos); // 위치로 어브젝트 포인터를 얻음 
		else return ;

		if(WSAGETSELECTERROR(lParam) != 0) // 비동기적인 함수의 에러 체크 
		{
			wsprintf(pszMessage, "클라이언트는 비동기적 에러가 발생 했습니다.에러번호는 %d",
				WSAGETSELECTERROR(lParam));
			string = pszMessage;
			pDoc->pStatus->SetPaneText(0,string);
	
			int i = 0;
			POSITION position; // 소켓이 에러인경우 지금 까지 달린 어브젝트를 지움 
			Object *temp;
			if ( pDoc->list != NULL ) 
			i = pDoc->list->GetCount();

			for ( int j = 0 ; j < i ; j ++ )
			{
				position = pDoc->list->FindIndex(j);
				temp = (Object *)pDoc->list->GetAt(position);
				delete temp;
			}
			pDoc->list->RemoveAll();
   	
			pDoc->list = NULL ;	 // 리스트를 초기화 
			return ;
		}

		switch(WSAGETSELECTEVENT(lParam))
		{
		case FD_CONNECT:		  // 연결 되었을 경우 이리로 옴 

			if(WSAAsyncSelect(obj->m_s,m_hWnd,WM_USER_ASYNC_SELECT,
				FD_READ | FD_WRITE | FD_CLOSE) ==SOCKET_ERROR) // 읽기 쓰기 닫기 를 비동기적으로 사용함을 선언 
			{
				string ="서버와 연결중 에러가 발생했습니다. ";
				pDoc->pStatus->SetPaneText(0,string);
			}
				pDoc->pStatus->SetPaneText(0,"서버와 연결 되었습니다.");

			break;
		case FD_CLOSE: // 서버가 소켓을 닫은 경우 

			closesocket(obj->m_s);	  // 소켓을 닫음 
			obj->m_s = INVALID_SOCKET ;	// 소켓 초기화 
			pDoc->using ++ ;
			pDoc->pStatus->SetPaneText(0,"전송이 완료 되었습니다.");
			SendMessage(WM_USER_CONTINUE ,0,0 );
			if ( pDoc->using > Objlist.count ) 
			{
				InvalidateRect(NULL,TRUE);
				if ( contiflag == TRUE ) 
					delete url;
				delete URl;
				pDoc->connected = FALSE;
			}
			break;

		case FD_WRITE:	 // 서버에게 무엇인가를 보냄 뭘까  물론 request header이겠지 

			obj->SSend(URl->Getsend(),pDoc);
		
			break;		 
		case FD_READ: // 서버가 보낸 내용을 수신큐로부터 1024 바이트씩 꺼내봄 

				nBytesRecv = recv(obj->m_s,pBuf,1024,0);

				if(nBytesRecv == SOCKET_ERROR) // 꺼낸내용이 에러인가 체크 
				{
					nError = WSAGetLastError();
					if( nError != WSAEWOULDBLOCK)
					{
						wsprintf(pszMessage,"데이타를 받는중 에러가 발생했습니다.에러번호는 %d ", nError);
						string = pszMessage;
						pDoc->pStatus->SetPaneText(0,string);

					}
				}
				else
				{
					if( nBytesRecv <= 1024 ) // 제대로 받았을 경우 
					{
						if ( resflag == TRUE  )	 // 사이즈 가 null 이 아닌 경우는 이미 데이타를 받고 있는 중 
						{
							obj->Writefile(pBuf,nBytesRecv);
							obj->buffer_size += nBytesRecv;
							if (nBytesRecv < 1024 ) donflag = TRUE;
						}
						else
						{
							obj->buffer = new char[nBytesRecv];  // 처음 으로 데이타를 받은경우 
							memcpy((void *)obj->buffer,(void *)pBuf,nBytesRecv);
							if(( ResHeader = obj->ResPars() )) // response 헤더를 파싱해서 헤더 부분의 크기를 돌려줌 
							{
								obj->buffer_size = nBytesRecv - ResHeader ;
								resflag = TRUE ;
								delete[] obj->buffer;
								obj->buffer= NULL ;
								if(obj->buffer_size != 0 )
								obj->Writefile((pBuf + ResHeader),obj->buffer_size);
								if ( (obj->re_consize).GetLength() != 0 ) 
								{
								}
							}
						}

							if ( donflag == TRUE ) // 크기를 모르고 받다가 다받으면 
							{
								if ( !(obj->re_content).Compare("IMAGE/GIF") )
								{
									resflag = FALSE;
									obj->Closefile();
									pDoc->UpdateAllViews(NULL);
								}
								else
								{
									obj->Closefile();
									CString name;
									name= "wizards.gif";
									obj->filename = new char[name.GetLength()];
									wsprintf(obj->filename,name);
									pDoc->UpdateAllViews(NULL);
								}
									resflag = FALSE ;
							}
					}

				}
			break;
			default:
			break;
		}
return ;
}





LONG CNetmagicView::OnAsyncSelect(UINT wParam, LONG lParam)// 비동기적으로 메시지를 받음 
{
	CString string;
	char pszMessage[1024];
	static char pBuf[1024];
	int nBytesRecv;
	int nError ;
	int ResHeader;   // response 헤더의 길이 
	POSITION pos;
	Object *obj;



	CClientDC dc(this);
	CWindowDC wnddc(GetParentFrame());

	CNetmagicDoc* pDoc = GetDocument();

	if ( pDoc->list == NULL ) return 0L;


		if ((pos = pDoc->list->FindIndex(pDoc->using))) //지금 소켓을 사용하고 있는 어브젝트의 위치 
			obj =(Object *)pDoc->list->GetAt(pos); // 위치로 어브젝트 포인터를 얻음 
		else return 0l;

	if ( pDoc->using >= 1 ) 
		OnGraphic(wParam,lParam);
	else
	{

		if(WSAGETSELECTERROR(lParam) != 0) // 비동기적인 함수의 에러 체크 
		{
		wsprintf(pszMessage, "에러가 발생했습니다. 에러번호는 %d",
			WSAGETSELECTERROR(lParam));
		string = pszMessage;
		pDoc->pStatus->SetPaneText(0,string);
			
		int i = 0;
		POSITION position; // 소켓이 에러인경우 지금 까지 달린 어브젝트를 지움 
		Object *temp;
		if ( pDoc->list != NULL )
		i = pDoc->list->GetCount();

		for ( int j = 0 ; j < i ; j ++ )
		{
			position = pDoc->list->FindIndex(j);
			temp = (Object *)pDoc->list->GetAt(position);
			delete temp;
		}
		pDoc->list->RemoveAll();

		pDoc->list = NULL ;	 // 리스트를 초기화 
		return 0L;
		}

		switch(WSAGETSELECTEVENT(lParam))
		{
		case FD_CONNECT:		  // 연결 되었을 경우 이리로 옴 

			string = "서버와 연결되었습니다.";
			pDoc->pStatus->SetPaneText(0,string);

			if(WSAAsyncSelect(obj->m_s,m_hWnd,WM_USER_ASYNC_SELECT,
				FD_READ | FD_WRITE | FD_CLOSE) ==SOCKET_ERROR) // 읽기 쓰기 닫기 를 비동기적으로 사용함을 선언 
			{
				string ="서버와 연결중 에러가 발생했습니다.";
				pDoc->pStatus->SetPaneText(0,string);
			}
			
			break;
		case FD_CLOSE: // 서버가 소켓을 닫은 경우 
		{
			closesocket(obj->m_s);	  // 소켓을 닫음 
			obj->m_s = INVALID_SOCKET ;	// 소켓 초기화 
			pDoc->using ++ ;
			pDoc->pStatus->SetPaneText(0,"전송이 완료 되었습니다.");
			SendMessage(WM_USER_CONTINUE ,0,0 );
			if( pDoc->using > Objlist.count )
			{
				InvalidateRect(NULL,TRUE);
				pDoc->connected = FALSE ;
			}
			break;
		}
		case FD_WRITE:	 // 서버에게 무엇인가를 보냄 뭘까  물론 request header이겠지 

			obj->SSend(url->Getsend(),pDoc);
		
			break;		 
		case FD_READ: // 서버가 보낸 내용을 수신큐로부터 1024 바이트씩 꺼내봄 

				nBytesRecv = recv(obj->m_s,pBuf,1024,0);

				if(nBytesRecv == SOCKET_ERROR) // 꺼낸내용이 에러인가 체크 
				{
					nError = WSAGetLastError();
					if( nError != WSAEWOULDBLOCK)
					{
						wsprintf(pszMessage,"데이타를 받는중 에러가 발생했습니다.에러번호는 %d ", nError);
						string = pszMessage;
						pDoc->pStatus->SetPaneText(0,string);
						
					}
				}
				else
				{
					if( nBytesRecv <= 1024 ) // 제대로 받았을 경우 
					{
						if ( resflag == TRUE  )	 // 사이즈 가 null 이 아닌 경우는 이미 데이타를 받고 있는 중 
						{
							char *temp = new char[obj->buffer_size];
							memcpy((void *)temp,(void *)obj->buffer,obj->buffer_size);
							delete[] obj->buffer;
							obj->buffer = NULL ;
							obj->buffer = new char [obj->buffer_size + nBytesRecv];
							memcpy((void *)obj->buffer,(void *)temp,obj->buffer_size);
							memcpy((void *)(obj->buffer + obj->buffer_size),(void *)(pBuf),nBytesRecv); 
							obj->buffer_size += nBytesRecv;
							delete[] temp;
							pDoc->pStatus->SetPaneText(0,"데이타를 받고 있습니다.");
							if ( nBytesRecv < 1024 ) donflag = TRUE;
						}
						else
						{
							obj->buffer = new char[nBytesRecv];  // 처음 으로 데이타를 받은경우 
							memcpy((void *)obj->buffer,(void *)pBuf,nBytesRecv);
							if( (ResHeader = obj->ResPars() )) // response 헤더를 파싱해서 헤더 부분의 크기를 돌려줌 
							{
								char *temp = new char[nBytesRecv] ;
								memcpy((void *)temp,(void *)obj->buffer,nBytesRecv);
								if ( (obj->re_consize).GetLength() == 0 )// 만일 헤더에서 내용의 크기를 가지고 있지 않다면 
								{
									delete[] obj->buffer ; 
									obj->buffer = NULL ;
									obj->buffer = new char[nBytesRecv - ResHeader]; // 현재 받은 것을 가지고 계산
								}
								else
								{
									delete[] obj->buffer ; 
									obj->buffer = NULL ;
									obj->buffer = new char[atoi(obj->re_consize)]; // 헤더의 내용으로 계산 
								}
								obj->buffer_size = nBytesRecv - ResHeader ;
								resflag = TRUE ;
								if(obj->buffer_size != 0 )
									memcpy((void *)obj->buffer,(void *)(temp + ResHeader),obj->buffer_size);
								delete[] temp;

							}
						}

						if ( donflag == TRUE ) // 크기를 모르고 받다가 다받으면 
						{
							if ( !(obj->re_content).Compare("TEXT/HTML") )
							{
								parser.Parsing(*obj,pDoc);
								parflag = TRUE ;
								resflag = FALSE;
								int count;
								if ( pDoc->display != NULL )
								count = pDoc->display->GetCount(); // 달려 있는 갯수 파악 
								scroll= new SCROLL[count];
								for ( int c = 0 ; c < count ; c ++)
								{
									(scroll[c]).index = 0 ;
									(scroll[c]).loca.cx = 0 ;
									(scroll[c]).loca.cy = 0 ;
									(scroll[c]).image = 0 ;
									(scroll[c]).type = 0 ;
									(scroll[c]).count = 0 ;
								}
								pDoc->UpdateAllViews(NULL);
								URl = new URL ;
								SendMessage(WM_USER_CONTINUE,0,0);
							}
									pDoc->UpdateAllViews(NULL);
									resflag = FALSE ; 
						}
							
					}

				}

			break;
			default:
			break;
		}
	}
return 0L;
}
void CNetmagicView::LoadGraphics(CDC *pDC,CNetmagicDoc *pDoc)
{				// 통신으로 받은 것을 메로리에 로드 한다. 
	
	int i = 0;
	POSITION position; 
	Object *temp;

	if ( pDoc->list != NULL) 
	i = pDoc->list->GetCount();

	for ( int j = 1 ; j < i ; j ++ )
	{
		position = pDoc->list->FindIndex(j);
		temp = (Object *)pDoc->list->GetAt(position);
		CPics *pic = new CPics;
		pic = CPics::MakeNewPicture(temp->filename);
		if ( pic != NULL )
		{ 
			pic->LoadPicture(pDC,SETPALETTE );
			pic->SetPal(pDC);
	    	pDoc->graphicslist->AddTail(pic);
		}
			
	}
	pDoc->using = 0 ;
	
}

void CNetmagicView::OnPrepareDC(CDC* pDC, CPrintInfo* pInfo) 
{
	// TODO: Add your specialized code here and/or call the base class
	pDC->SetMapMode(MM_ANISOTROPIC);
	pDC->SetWindowExt(14400,14400);
	pDC->SetViewportExt(pDC->GetDeviceCaps(LOGPIXELSX),
					pDC->GetDeviceCaps(LOGPIXELSY));

	CScrollView::OnPrepareDC(pDC, pInfo);
}

LONG CNetmagicView::OnContinue(UINT wParam, LONG lParam)
{
	CNetmagicDoc* pDoc = GetDocument();

	if ( pDoc->using == 0 ) return 0l;
	if ( pDoc->using == 1 )
	{
		if( parflag == FALSE ) 
		{
			return 0L;
		}
	}

	URl->Seturl(url->Geturl());

	POSITION position;
	CElement *ele ;
	CString path;

	if ( pDoc->using <= Objlist.count )
	{
		Object *obj;
		obj = new Object;
		for ( int i = 0 ; i < 5 ; i++ )
		{
			position = pDoc->display->FindIndex(Objlist.index[pDoc->using] + i );
			ele = (CElement *)pDoc->display->GetAt(position);
			if ( ele->GetAttri() == A_SRC )
			{
				position = pDoc->display->FindIndex(Objlist.index[pDoc->using] + i +1 );
				ele = (CElement *)pDoc->display->GetAt(position);
				if(ele->GetPathflag())
				{
					URl->Setdirectory(ele->GetPath());
					if ( (URl->Getfilename()).GetLength() <= 12 )
					{
						obj->Setfilename(URl->Getfilename());
						pDoc->list->AddTail(obj);
						obj->SCreate();
						obj->SSetAddr(URl->Getdomain(),URl->Getport());
						
						int len = (URl->Getdomain()).GetLength();
						char *name = new char[len];
						wsprintf(name,URl->Getdomain());

						CString tmp;
						tmp = dlg.m_stringIP.Left(1);
						if (( 0 < atoi(tmp)) && ( 9 >= atoi(tmp))) 
						{
							obj->SConnect((HANDLE)m_hWnd,pDoc);  // 이제 연결을 요청할수 있다. 
						}
						else 
							obj->SGetHostByName(name,(HANDLE)m_hWnd,pDoc);  // 비동기적으로 ip를 얻어냄 
		   	
						delete name;
						return 0L;
					}
					else
					{	
						pDoc->using ++ ;
						delete obj;
						obj = NULL;
						if ( pDoc->using <= Objlist.count )
							SendMessage(WM_USER_CONTINUE ,0,0 );
						return 0L;
					}
				}
			}
				
		}

	}
return 0L;
		
}


void CNetmagicView::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
	//	 TODO: Add your message handler code here and/or call default
	
	switch(nChar)
	{
		case VK_HOME :
			OnVScroll (SB_TOP,0,NULL);  // 키보드에 의한 스크롤 
			OnHScroll (SB_LEFT,0,NULL);
			break;
		case VK_END :
			OnVScroll(SB_BOTTOM,0,NULL);
			OnHScroll(SB_RIGHT,0,NULL);
			break;
		case VK_UP:
			OnVScroll(SB_LINEUP,0,NULL);
			break;
		case VK_DOWN:
			OnVScroll(SB_LINEDOWN,0,NULL);
			break;
		case VK_PRIOR:
			OnVScroll(SB_PAGEUP,0,NULL);
			break;
		case VK_NEXT:
			OnVScroll(SB_PAGEDOWN,0,NULL);
			break;
		case VK_LEFT:
			OnHScroll(SB_LINELEFT,0,NULL);
			break;
		case VK_RIGHT:
			OnHScroll(SB_LINERIGHT,0,NULL);
			break;
		default:
			break;
		}


	CScrollView::OnKeyDown(nChar, nRepCnt, nFlags);
}

void CNetmagicView::Doconnect()
{
	CNetmagicDoc * pDoc = GetDocument();
	Object *obj;
	char *name ;
	int len ;

	len = dlg.m_stringIP.GetLength();
	name = new char[len];
	wsprintf(name,dlg.m_stringIP);

	pDoc->list = new CObList ;   // 리스트를 생성하고 
	pDoc->display = new CObList; // 파싱용 리스트 
	pDoc->graphicslist = new CObList; // 그림 저장용 
	pDoc->anchorlist = new CObList; // 앵커용 
	pDoc->control = new CObList;
	obj = new Object;	   // 리스트에 들어갈 어브젝트를 생성하고 
	pDoc->using = 0 ;			   // 지금 부터는 0번이 소켓을 사용하겠음 
	pDoc->list->AddTail(obj);	   // 어브젝트를 헤드에 달고 
	obj = (Object *) pDoc->list->GetHead(); // 헤드에 있는 어브젝트의 포인터를 얻음 
 	obj->SCreate();    //소켓을 생성 
	obj->SSetAddr(dlg.m_stringIP,dlg.m_stringPort); // 어드레스를 설정 
	CString tmp;
	tmp = dlg.m_stringIP.Left(1);
	if (( 0 < atoi(tmp)) && ( 9 >= atoi(tmp))) 
	{
		obj->SConnect((HANDLE)m_hWnd,pDoc);  // 이제 연결을 요청할수 있다. 
	}
	else 
		obj->SGetHostByName(name,(HANDLE)m_hWnd,pDoc);  // 비동기적으로 ip를 얻어냄 

	delete[] name;

}
void CNetmagicView::Initial()
{
	CNetmagicDoc * pDoc = GetDocument();
	CWindowDC wnddc(GetParentFrame());

	localflag = FALSE ;
	donflag = FALSE;
	parflag = FALSE ;
	outflag = FALSE ;
	loadflag = FALSE ;
	scrollflag = FALSE ;
	now = 0 ;
	totalSize.cx = 0 ;
	totalSize.cy = 0 ;
	FontHeight = 0 ;
	Totalsize = 0 ;
	pDoc->using = 0 ;
	imagecount = 0 ;
	
	url = new URL ;

	pDoc->connected = TRUE ;

	
	if ( Disp != NULL ) 
	{	
		delete Disp;
		Disp = NULL ;
		Disp = new Display;
	}
	else
		Disp = new Display;

	if ( scroll != NULL ) 
	{
		delete scroll ;
		scroll = NULL ;
	}

/*	if ( show != NULL )
	{
		delete show;
		show = NULL ;
		show = new CDrawRect;
		show->SetRect(pDoc);
		show->PerShow(&wnddc,0);
	}
	else
	{
		show = new CDrawRect;
		show->SetRect(pDoc);
		show->PerShow(&wnddc,0);
	}  */

}


void CNetmagicView::OnOpenLocation() // 연결을 함 
{
	// TODO: Add your command handler code here
	CNetmagicDoc * pDoc = GetDocument();
	CWindowDC wnddc(GetParentFrame());

	if ( localflag == FALSE )
	if ( open.DoModal() == IDCANCEL ) return ;	 //사용자로 부터 uri를 입력받음 

	Initial();

	url->Seturl(open.m_Open);
	if ( contiflag != TRUE )
		pDoc->urllist->AddTail(url);

	if ( (url->Getdomain()).GetLength() != 0 )	dlg.m_stringIP = url->Getdomain();
	if ((url->Getport()).GetLength() != 0 )     dlg.m_stringPort = url->Getport();

	if ( pDoc->list == NULL ) // 리스트가 처음 이면 
	{
		Doconnect();
	}
	else		 // 리스트가 있으면서 다시 사이트를 열려고 함  
	{			 // 지금 까지 있는 것을 다지우고 새로 만듬 

		Deletelist(pDoc->list);
		Deletelist(pDoc->graphicslist);
		Deletelist(pDoc->anchorlist);
		Deletelist(pDoc->display);
		Deletelist(pDoc->control);
		delete[] scroll;
		scroll = NULL ;
		Doconnect();
	}
	CRect rect;
	GetClientRect(rect);

	totalSize = CSize( rect.Width() , Totalsize.cy ) + margine;
	pageSize = CSize( rect.Width()  , rect.Height() );
	lineSize = CSize( rect.Width() / 10, rect.Height() /  10 );
	SetScrollSizes(MM_TEXT,totalSize,pageSize,lineSize);
}




LONG CNetmagicView::OnCombo(UINT wParam, LONG lParam)
{
	if ( (m_combo).GetLength() != 0)
	{
		open.m_Open =m_combo;
		localflag = TRUE ;
		contiflag = wParam;
		OnOpenLocation();
	}
	return 0L;
}



void CNetmagicView::OnActivateView(BOOL bActivate, CView* pActivateView, CView* pDeactiveView) 
{
	// TODO: Add your specialized code here and/or call the base class
	m_wnd = GetFocus();
	
	CScrollView::OnActivateView(bActivate, pActivateView, pDeactiveView);
}

void CNetmagicView::OnUpdate(CView* pSender, LPARAM lHint, CObject* pHint) 
{
	// TODO: Add your specialized code here and/or call the base class
	int i =0 ;

	CRect rect;
	
	scrollflag = FALSE ;

	if ( outflag == FALSE  ) 
		Totalsize = FontHeight;
		GetClientRect(rect);

		if ( Totalsize.cy < rect.Height() ) 
		{
			totalSize = rect.Size() + margine;
			pageSize = CSize(rect.Width() , rect.Height() );
			lineSize = CSize(rect.Width() / 10,  rect.Height()/ 10 );
			SetScrollSizes(MM_TEXT,totalSize,pageSize,lineSize);
		}
		else
		{
			totalSize = CSize( rect.Width() , Totalsize.cy )+ margine;
			pageSize = CSize( rect.Width() , rect.Height());
			lineSize = CSize( rect.Width() / 10, rect.Height() / 10 );
			SetScrollSizes(MM_TEXT,totalSize,pageSize,lineSize);
		}

  		 InvalidateRect(NULL,TRUE);

}


BOOL CNetmagicView::OnScroll(UINT nScrollCode, UINT nPos, BOOL bDoScroll) 
{
	// TODO: Add your specialized code here and/or call the base class

	CRect rect;


	if ( scrollflag != TRUE   )
	{ 		
		Totalsize = FontHeight;
		GetClientRect(rect);

		if ( Totalsize.cy < rect.Height() ) 
		{
			totalSize = rect.Size() + margine;
			pageSize = CSize( rect.Width() , rect.Height()  );
			lineSize = CSize( rect.Width() / 10, rect.Height() / 10 );
			SetScrollSizes(MM_TEXT,totalSize,pageSize,lineSize);
		}
		else
		{
			totalSize = CSize( rect.Width() , Totalsize.cy ) + margine;
			pageSize = CSize( rect.Width()  , rect.Height() );
			lineSize = CSize( rect.Width() / 10, rect.Height() /  10 );
			SetScrollSizes(MM_TEXT,totalSize,pageSize,lineSize);
		}
	}
	

	if ( outflag == TRUE ) scrollflag = TRUE ;

	nScrollCode = LOWORD(nScrollCode );
	
	Scrollcode = nScrollCode ;

	switch (nScrollCode) {
		case 2047 : //SB_BOTTOM 
			 if ( outflag == TRUE  )
			 {
			 	current.cy = totalSize.cy - pageSize.cy;
			 	if ( current.cy <=0 ) current.cy = 0;
			 }
						  
			 break;
		case 511 : //SB_LINEDOWN :
			 if ( outflag != TRUE )
			 {
			 	current.cy += lineSize.cy;
			 }
			 else
			 {
			 	current.cy += pageSize.cy ;
				 if ( current.cy >= totalSize.cy ) 
			 			 		current.cy -= pageSize.cy ;
				else
				{
					current.cy -= pageSize.cy ;
					current.cy += lineSize.cy ;
				}
			 }

			 break;
		case 255 : //SB_LINEUP 
		 	 current.cy -= lineSize.cy ;
		 	 if ( current.cy <= 0 ) current.cy = 0 ;
			 break;
		case 1023  :// PAGE_DOWN 
			 if ( outflag != TRUE )
			 {
			 	current.cy += pageSize.cy ;
			 }
			 else
			 {
		 	 	current.cy += pageSize.cy;
		 	 	if ( current.cy >= totalSize.cy ) current.cy = totalSize.cy - pageSize.cy ;
			 }
			 break;
		case 767 : //SB_PAGEUP 
		 	current.cy -= pageSize.cy;
		 	if ( current.cy <= 0 ) current.cy = 0 ;

			 break;
		case 1791 : //SB_TOP 
			 current.cy = 0 ;
			 current.cx = 0 ;
			 break;
		case 1535 :	//THUMBTRACK
		 	 current.cy = (int)nPos;
		 	 if( current.cy <= 0 ) current.cy = 0 ;
		 	 if ( current.cy >= totalSize.cy ) current.cy -= (int)nPos;
			 break;
		default:
			 break;
		}
 	viewport = GetScrollPosition();
	return CScrollView::OnScroll(nScrollCode, nPos, bDoScroll);
}
													   

void CNetmagicView::OnSize(UINT nType, int cx, int cy) 
{
	CScrollView::OnSize(nType, cx, cy);

	CNetmagicDoc * pDoc = GetDocument();
	
	viewport.x = 0 ;
	viewport.y = 0 ;

	FontHeight.cy = 0 ;				   
	FontHeight.cx = 0 ;

	if ( parflag == TRUE ) 
	{
		CRect rect;
		GetClientRect(rect);
		current.cx = 0 ;
		current.cy = 0 ;
		if ( Totalsize.cy < rect.Height() ) 
		{
			totalSize = rect.Size() + margine;
			pageSize = CSize( rect.Width()  , rect.Height() );
			lineSize = CSize( rect.Width() / 10, rect.Height() / 10 );
			SetScrollSizes(MM_TEXT,totalSize,pageSize,lineSize);
		}
		else
		{
			totalSize = CSize( rect.Width() , Totalsize.cy ) + margine;
			pageSize = CSize( rect.Width() , rect.Height() );
			lineSize = CSize( rect.Width() / 10, rect.Height() /  10 );
			SetScrollSizes(MM_TEXT,totalSize,pageSize,lineSize);
		}

		scrollflag = FALSE ;
		outflag = FALSE ;
		done = 0 ;
		imagecount = 0 ;
		int count;
		if ( pDoc->display != NULL )
		count = pDoc->display->GetCount(); // 달려 있는 갯수 파악 
		for ( int c = 0 ; c < count ; c ++)
		{
			(scroll[c]).index = 0 ;
			(scroll[c]).loca.cx = 0 ;
			(scroll[c]).loca.cy = 0 ;
			(scroll[c]).image = 0 ;
			(scroll[c]).type = 0 ;
			(scroll[c]).count = 0 ;
		}
		Deletelist(pDoc->anchorlist);// 위치가 바뀌었으니까 다시 만든다. 
		Deletelist(pDoc->control); //위치가 바뀌었으니까 다시 만든다. 
		pDoc->anchorlist = new CObList; // 앵커용 
		pDoc->control = new CObList;
		viewport = GetScrollPosition();
		InvalidateRect(NULL,TRUE);
	}
	// TODO: Add your message handler code here
	
}

BOOL CNetmagicView::OnEraseBkgnd(CDC* pDC) 
{
	// TODO: Add your message handler code here and/or call default
             // Set brush to desired background color
    CBrush backBrush(Rgb);

    CBrush* pOldBrush = pDC->SelectObject(&backBrush);

    CRect rect;
	pDC->SetBkMode(TRANSPARENT);
    pDC->GetClipBox(&rect);     // Erase the area needed
    pDC->PatBlt(rect.left, rect.top, rect.Width(),
 	    rect.Height(), PATCOPY);
    pDC->SelectObject(pOldBrush);

	return TRUE;
 	
	//return CScrollView::OnEraseBkgnd(pDC);
}

BOOL CNetmagicView::OnQueryNewPalette() 
{
	// TODO: Add your message handler code here and/or call default
/*	UINT iRealized;
	CDC *pDC = GetDC();
	CPalette *OldPal ;
	POSITION pos;
	CNetmagicDoc * pDoc = GetDocument();
	pos = pDoc->graphicslist->FindIndex(0);
	pic =(CPics *) pDoc->graphicslist->GetAt(pos);
	OldPal = pDC->SelectPalette(&(pic->mPalette),FALSE);
	iRealized = pDC->RealizePalette();
	pDC->SelectPalette(OldPal,TRUE);
	pDC->RealizePalette();
	ReleaseDC(pDC);

	if ( !iRealized )
		SendMessage(WM_PALETTECHANGED);
	else
	{
		CRect rect;
		GetClientRect(rect);
		InvalidateRect(rect,TRUE);
	}*/
	return CScrollView::OnQueryNewPalette();
}

void CNetmagicView::OnPaletteChanged(CWnd* pFocusWnd) 
{
	CScrollView::OnPaletteChanged(pFocusWnd);
/*	CPalette *OldPal ;

	if ( pFocusWnd == this )
	{
		CDC * pDC = GetDC();
		POSITION pos;
		CNetmagicDoc * pDoc = GetDocument();
		pos = pDoc->graphicslist->FindIndex(0);
		pic = (CPics *)pDoc->graphicslist->GetAt(pos);
		OldPal = pDC->SelectPalette(&(pic->mPalette),TRUE);
		if (pDC->RealizePalette())
		{
			CRect rect;
			GetClientRect(rect);
			InvalidateRect(rect,TRUE);
		}
		pDC->SelectPalette(OldPal,TRUE);
		pDC->RealizePalette();
		ReleaseDC(pDC);
	}
	else
	{
		CDC *pDC = GetDC();
		POSITION pos;
		CNetmagicDoc * pDoc = GetDocument();
		pos = pDoc->graphicslist->FindIndex(0);
		pic = (CPics *)pDoc->graphicslist->GetAt(pos);
		OldPal = pDC->SelectPalette(&(pic->mPalette),TRUE);
		if(pDC->RealizePalette())
		{
			CRect rect;
			GetClientRect(rect);
			InvalidateRect(rect,TRUE);
		}
		pDC->SelectPalette(OldPal,TRUE);
		pDC->RealizePalette();
		ReleaseDC(pDC);
	}

*/	
}

void CNetmagicView::OnLButtonDown(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	CNetmagicDoc * pDoc = GetDocument();
	viewport = GetScrollPosition();
	POSITION pos;
	Anchor *anc;
	int i;
	if( pDoc->anchorlist != NULL )
	i = pDoc->anchorlist->GetCount();

	for ( int j = 0 ; j < i ; j ++ )
	{
		pos = pDoc->anchorlist->FindIndex(j);
		anc =(Anchor *) pDoc->anchorlist->GetAt(pos);
		if (anc->INRect(anc->Change(point)))
		{
			if ( anc != NULL )
			{	
				m_combo = anc->GetHref();
				OnCombo(NULL,NULL);
			}
			break;
		}
	}

	CScrollView::OnLButtonDown(nFlags, point);
}

void CNetmagicView::Deletelist(CObList *list)
{
	int i = list->GetCount(); // 파싱 해서 달려 있는 것의 갯수 
	POSITION position ;
	CObject  *ele;
		for (int j = 0 ; j < i ; j ++ )
	{
		position = list->FindIndex(j);
		ele = list->GetAt(position);
		delete ele ;	 // 다시 장소를 열니까 있는 것 싹 지우기 
	}
	list->RemoveAll();
	delete list;
	list = NULL ;
}


void CNetmagicView::OnFileOpen() 
{
	Object *obj;
    CFileDialog Dlg(TRUE, "HTM", "*.HTM");
	CNetmagicDoc * pDoc = GetDocument();
	CWindowDC wnddc(GetParentFrame());


	if ( pDoc->list == NULL ) // 리스트가 처음 이면 
	{
	pDoc->list = new CObList ;   // 리스트를 생성하고 
	pDoc->using = 0 ;			   // 지금 부터는 0번이 소켓을 사용하겠음 

	if(IDOK == Dlg.DoModal()) {
		CFile file;
		file.Open(Dlg.GetPathName(), CFile::modeRead);
		obj = new Object ;
		pDoc->list->AddTail(obj);	   // 어브젝트를 헤드에 달고 
		obj->buffer = new char[file.GetLength()];
		file.Read(obj->buffer, file.GetLength());
		
		obj->buffer_size = file.GetLength();

		Initial();
		pDoc->display = new CObList;
		pDoc->graphicslist = new CObList; // 그림 저장용 
		pDoc->anchorlist = new CObList; // 앵커용 
		pDoc->control = new CObList;
		parser.Parsing(*obj,pDoc);
		parflag = TRUE ;
		int count;
		if ( pDoc->display != NULL )
		count = pDoc->display->GetCount(); // 달려 있는 갯수 파악 
		resflag = FALSE ;
		scroll= new SCROLL[count];
		for ( int c = 0 ; c < count ; c ++)
		{
			(scroll[c]).index = 0 ;
			(scroll[c]).loca.cx = 0 ;
			(scroll[c]).loca.cy = 0 ;
			(scroll[c]).image = 0 ;
			(scroll[c]).type = 0 ;
			(scroll[c]).count = 0 ;
		}
		pDoc->UpdateAllViews(NULL);
		pDoc->using ++ ;
	}

	}
	else		 // 리스트가 있으면서 다시 사이트를 열려고 함  
	{			 // 지금 까지 있는 것을 다지우고 새로 만듬 

		Deletelist(pDoc->list);
		Deletelist(pDoc->graphicslist);
		Deletelist(pDoc->anchorlist);
		Deletelist(pDoc->display);
		Deletelist(pDoc->control);

		delete[] scroll;
		scroll = NULL ;

	pDoc->list = new CObList ;   // 리스트를 생성하고 
	pDoc->using = 0 ;			   // 지금 부터는 0번이 소켓을 사용하겠음 

	if(IDOK == Dlg.DoModal()) {
		CFile file;
		file.Open(Dlg.GetPathName(), CFile::modeRead);
		obj = new Object ;
		pDoc->list->AddTail(obj);	   // 어브젝트를 헤드에 달고 
		obj->buffer = new char[file.GetLength()];
		file.Read(obj->buffer, file.GetLength());
		
		obj->buffer_size = file.GetLength();

		Initial();
		pDoc->display = new CObList;
		pDoc->graphicslist = new CObList; // 그림 저장용 
		pDoc->anchorlist = new CObList; // 앵커용 
		pDoc->control = new CObList;
		parser.Parsing(*obj,pDoc);
		parflag = TRUE ;
		int count;
		if ( pDoc->display != NULL )
		count = pDoc->display->GetCount(); // 달려 있는 갯수 파악 
		resflag = FALSE ;
		scroll= new SCROLL[count];
		for ( int c = 0 ; c < count ; c ++)
		{
			(scroll[c]).index = 0 ;
			(scroll[c]).loca.cx = 0 ;
			(scroll[c]).loca.cy = 0 ;
			(scroll[c]).image = 0 ;
			(scroll[c]).type = 0 ;
			(scroll[c]).count = 0 ;
		}
		pDoc->UpdateAllViews(NULL);
		pDoc->using ++ ;
	}
	}

}
void CNetmagicView::MenuInit()
{
	CNetmagicDoc * pDoc = GetDocument();

	CWnd * pParent = GetParent();
	CMenu * pMenuBar = pParent->GetMenu();
	CMenu * pMenu = pMenuBar->GetSubMenu(3);
	int count = pDoc->bookmark.GetSize();
	if ( count < 1 ) return ;
	int i ,j ;
	for ( i = 0, j = 0   ; i < count , j < 10 ; i ++ ,j++)
	{
		pMenu->AppendMenu(MF_STRING ,new_menu_ID ++,pDoc->bookmark.GetAt(i));
	}
}

void CNetmagicView::OnBookmarksAdd() 
{
	// TODO: Add your command handler code here
	CNetmagicDoc * pDoc = GetDocument();

	CWnd * pParent = GetParent();
	CMenu * pMenuBar = pParent->GetMenu();
	CMenu * pMenu = pMenuBar->GetSubMenu(3);
	int count = pDoc->bookmark.GetSize();
	if ( count < 9 )
	{
		pDoc->bookmark.Add(m_combo);
		pMenu->AppendMenu(MF_STRING ,new_menu_ID ++,m_combo);
	}
}


void CNetmagicView::OnItem0() 
{}

void CNetmagicView::OnItem1() 
{}

void CNetmagicView::OnItem2() 
{}

void CNetmagicView::OnItem3() 
{}

void CNetmagicView::OnItem4() 
{}

void CNetmagicView::OnItem5() 
{}

void CNetmagicView::OnItem6() 
{}

void CNetmagicView::OnItem7() 
{}

void CNetmagicView::OnItem8() 
{}

void CNetmagicView::OnItem9() 
{}

void CNetmagicView::OnWindowPosChanged(WINDOWPOS FAR* lpwndpos) 
{
	CScrollView::OnWindowPosChanged(lpwndpos);
	
	
}
