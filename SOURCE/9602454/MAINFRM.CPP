// mainfrm.cpp : implementation of the CMainFrame class
//

#include "stdafx.h"
#include "netmagic.h"

#include "mainfrm.h"
#include "netmavw.h"
#include "url.h"
#include "object.h"
#include "global.h"
#include "objlist.h"
#include "scroll.h"


#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CMainFrame

IMPLEMENT_DYNCREATE(CMainFrame, CFrameWnd)

BEGIN_MESSAGE_MAP(CMainFrame, CFrameWnd)
	//{{AFX_MSG_MAP(CMainFrame)
	ON_WM_CREATE()
	ON_COMMAND(ID_GO_BACK, OnGoBack)
	ON_COMMAND(ID_GO_FORWARD, OnGoForward)
	ON_COMMAND(ID_GO_HOME, OnGoHome)
	ON_COMMAND(ID_GO_STOP, OnGoStop)
	ON_COMMAND(ID_VIEW_RELOAD, OnViewReload)
	ON_UPDATE_COMMAND_UI(ID_GO_BACK, OnUpdateGoBack)
	ON_UPDATE_COMMAND_UI(ID_GO_FORWARD, OnUpdateGoForward)
	ON_UPDATE_COMMAND_UI(ID_GO_HOME, OnUpdateGoHome)
	ON_UPDATE_COMMAND_UI(ID_GO_STOP, OnUpdateGoStop)
	ON_COMMAND(ID_BOOKMARKS_ADD, OnBookmarksAdd)
	ON_UPDATE_COMMAND_UI(ID_BOOKMARKS_ADD, OnUpdateBookmarksAdd)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// arrays of IDs used to initialize control bars
	
// toolbar buttons - IDs are command buttons
static UINT BASED_CODE buttons[] =
{
	// same order as in the bitmap 'toolbar.bmp'
	ID_GO_BACK,
	ID_GO_FORWARD,
	ID_GO_HOME,
		ID_SEPARATOR,
	ID_VIEW_RELOAD,
	ID_FILE_OPEN,
	ID_BOOKMARKS_ADD,
	ID_GO_STOP,
};

static UINT BASED_CODE indicators[] =
{
	ID_SEPARATOR,           // status line indicator
	ID_INDICATOR_CAPS,
	ID_INDICATOR_NUM,
	ID_INDICATOR_SCRL,
	ID_INDICATOR_IN,
};

/////////////////////////////////////////////////////////////////////////////
// CMainFrame construction/destruction

CMainFrame::CMainFrame()
{
	// TODO: add member initialization code here
	pDoc = NULL ;
	back = 0 ;
	urlcount = 0 ;
}

CMainFrame::~CMainFrame()
{
}



int CMainFrame::OnCreate(LPCREATESTRUCT lpCreateStruct)
{


	if (CFrameWnd::OnCreate(lpCreateStruct) == -1)
		return -1;
	
	if (!m_wndToolBar.Create(this) )
	{
		TRACE("Failed to create toolbar\n");
		return -1 ;
	}


	SIZE Buttons;
	SIZE Image;
	int Height ;

	Buttons.cx = 38;
	Buttons.cy = 36;
	Image.cx = 32;
	Image.cy = 30;
	Height   = 40;

	m_wndToolBar.SetSizes(Buttons,Image);
	m_wndToolBar.SetHeight(Height);

	if (!m_wndToolBar.LoadBitmap(IDB_BITMAP1) ||
		!m_wndToolBar.SetButtons(buttons,
		  sizeof(buttons)/sizeof(UINT)))
	{
		TRACE("Failed to create toolbar\n");
		return -1;      // fail to create
	}

	

	if(!(m_wndMyBar.Init(this,IDD_DIALOG3,CBRS_TOP,IDD_DIALOG3))) // DialogBar¸¦ ºÙÀÓ 
	{
		TRACE("Failed to create dialog bar \n");
		return -1;
	} 

	if (!m_wndStatusBar.Create(this) ||
		!m_wndStatusBar.SetIndicators(indicators,
		  sizeof(indicators)/sizeof(UINT)))
	{
		TRACE0("Failed to create status bar\n");
		return -1;      // fail to create
	}

	// TODO: Delete these three lines if you don't want the toolbar to
	//  be dockable
	m_wndToolBar.EnableDocking(CBRS_ALIGN_ANY);
	EnableDocking(CBRS_ALIGN_ANY);
	DockControlBar(&m_wndToolBar);

	m_wndMyBar.EnableDocking(CBRS_ALIGN_TOP);
	EnableDocking(CBRS_ALIGN_TOP);
	DockControlBar(&(m_wndMyBar));
	
  
	// TODO: Remove this if you don't want tool tips
	m_wndToolBar.SetBarStyle(m_wndToolBar.GetBarStyle() |
		CBRS_TOOLTIPS | CBRS_FLYBY);

	return 0;
}

/////////////////////////////////////////////////////////////////////////////
// CMainFrame diagnostics

#ifdef _DEBUG
void CMainFrame::AssertValid() const
{
	CFrameWnd::AssertValid();
}

void CMainFrame::Dump(CDumpContext& dc) const
{
	CFrameWnd::Dump(dc);
}

#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CMainFrame message handlers



void CMainFrame::OnGoBack() 
{
	// TODO: Add your command handler code here
	back ++ ;
	POSITION pos;
	URL      *url;
	pDoc =(CNetmagicDoc *)GetActiveDocument();
	if ( pDoc->urllist != NULL )
	{
		int i ;
		i = pDoc->urllist->GetCount();
		if (  i - back >= 0 && i - back <= i)
		{
			pos = pDoc->urllist->FindIndex(i- back);
			if ( pos != NULL )
			{
				url = (URL *)pDoc->urllist->GetAt(pos);
				m_combo = url->Geturl();
				::SetFocus(m_wnd->m_hWnd);
				m_wnd->PostMessage((WM_USER+3),TRUE,NULL );
			}
		}
	}
}

void CMainFrame::OnGoForward() 
{
	back -- ;
	if ( back < 0 ) back = 0 ;

	POSITION pos;
	URL      *url;
	pDoc =(CNetmagicDoc *)GetActiveDocument();
	if ( pDoc->urllist != NULL )
	{
		int i ;
		i = pDoc->urllist->GetCount();
		if (  i - back - 1 >= 0 && i - back <= i)
		{
			pos = pDoc->urllist->FindIndex(i- back - 1);
			if ( pos != NULL )
			{
				url = (URL *)pDoc->urllist->GetAt(pos);
				m_combo = url->Geturl();
				::SetFocus(m_wnd->m_hWnd);
				m_wnd->PostMessage((WM_USER+3),TRUE,NULL );
			}
		}
	}
	
}

void CMainFrame::OnGoHome() 
{
	// TODO: Add your command handler code here
	m_combo = "http://yun/test/test.htm";
	::SetFocus(m_wnd->m_hWnd);
	m_wnd->PostMessage((WM_USER+3),NULL,NULL );
}

void CMainFrame::OnGoStop() 
{
	// TODO: Add your command handler code here
	POSITION pos;
	Object   *obj;
	pDoc =(CNetmagicDoc *)GetActiveDocument();
	if ( pDoc->list != NULL )
	{
		pos = pDoc->list->FindIndex(pDoc->using);
		if ( pos != NULL )
		{
			obj = (Object *)pDoc->list->GetAt(pos);
		    obj->SWSACancelAsyncRequest();
			for (int  i = 0 ; i < 1000 ; i++ )
				Objlist.index[i] = 0 ;
			Objlist.count = 0;
			pDoc->Deletelist(pDoc->list);
			pDoc->list = NULL ;
			pDoc->Deletelist(pDoc->graphicslist);
			pDoc->graphicslist = NULL ;
			pDoc->Deletelist(pDoc->anchorlist);
			pDoc->anchorlist = NULL ;
			pDoc->Deletelist(pDoc->display);
			pDoc->display = NULL;
			delete[] scroll;
			scroll = NULL ;
			pDoc->connected = FALSE;
			pDoc->using = 0 ;
		}
			pDoc->connected = FALSE ;
	}
	
}


void CMainFrame::OnViewReload() 
{
	// TODO: Add your command handler code here
	POSITION pos;
	URL      *url;
	pDoc =(CNetmagicDoc *)GetActiveDocument();
	if ( pDoc->urllist != NULL )
	{
		int i ;
		i = pDoc->urllist->GetCount();
		if (  i - back -1 >= 0 && i - back - 1<= i)
		{
			pos = pDoc->urllist->FindIndex(i- back - 1);
			if (pos != NULL)
			{
				url =(URL *) pDoc->urllist->GetAt(pos);
				m_combo = url->Geturl();
				::SetFocus(m_wnd->m_hWnd);
				m_wnd->PostMessage((WM_USER+3),TRUE,NULL );
			}
		}
	}
}


void CMainFrame::OnUpdateGoBack(CCmdUI* pCmdUI) 
{
	// TODO: Add your command update UI handler code here
	pDoc =(CNetmagicDoc *)GetActiveDocument();
	if ( urlcount <= 1 ) pCmdUI->Enable(FALSE);
	if ( pDoc != NULL )
	{
		urlcount = pDoc->urllist->GetCount();
		if ( urlcount >= 2 )
		{
			if ( urlcount - back <= 1)
				pCmdUI->Enable(FALSE);
			else
				pCmdUI->Enable(TRUE);
		}		
		else
			pCmdUI->Enable(FALSE);
	}
	
}

void CMainFrame::OnUpdateGoForward(CCmdUI* pCmdUI) 
{
	// TODO: Add your command update UI handler code here
	if ( back == 0 ) pCmdUI->Enable(FALSE);
	if ( back > 0 ) 
		pCmdUI->Enable(TRUE);
}

void CMainFrame::OnUpdateGoHome(CCmdUI* pCmdUI) 
{
	// TODO: Add your command update UI handler code here
	
}

void CMainFrame::OnUpdateGoStop(CCmdUI* pCmdUI) 
{
	// TODO: Add your command update UI handler code here
	pDoc =(CNetmagicDoc *)GetActiveDocument();
	pCmdUI->Enable(pDoc->connected);	
}



void CMainFrame::OnBookmarksAdd() 
{
}

void CMainFrame::OnUpdateBookmarksAdd(CCmdUI* pCmdUI) 
{
	// TODO: Add your command update UI handler code here
	if ( urlcount == 0 )pCmdUI->Enable(FALSE);
	pDoc =(CNetmagicDoc *)GetActiveDocument();
	if ( pDoc != NULL )
	{
		urlcount = pDoc->urllist->GetCount();
		if ( urlcount >= 1 )
			pCmdUI->Enable(TRUE);
	}
	
}

BOOL CMainFrame::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	// TODO: Add your specialized code here and/or call the base class

	if(wParam >= ID_ITEM0 && wParam <= ID_ITEM9 )
	{						  
		CNetmagicView *pView = (CNetmagicView *)GetActiveView();
		CNetmagicDoc *pDoc = (CNetmagicDoc *)GetActiveDocument();
		int i = 0 ;
		i = wParam - ID_ITEM0 ;
		m_combo = pDoc->bookmark.GetAt(i);
		::SetFocus(m_wnd->m_hWnd);
		m_wnd->PostMessage((WM_USER+3),TRUE,NULL );
	}
	else
		CFrameWnd::OnCommand(wParam,lParam);
	
	return TRUE;
}
