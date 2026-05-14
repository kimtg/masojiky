#ifndef _LSK_NETMAVW_H
#define _LSK_NETMAVW_H

#include "netmadoc.h"
#include "object.h"
#include "open.h"
#include "serverdl.h"
#include "afxcoll.h"
#include "parser.h"
#include "define.h"
#include "element.h"
#include "url.h"
#include "mainfrm.h"
#include "scroll.h"
#include "display.h"
#include "GLOBAL.H"
#include "pics32.h"
#include "anchor.h"
// netmavw.h : interface of the CNetmagicView class
//
/////////////////////////////////////////////////////////////////////////////

class CNetmagicView : public CScrollView // 스크롤로 부터 상속 
{
public: // create from serialization only
	CNetmagicView();
	DECLARE_DYNCREATE(CNetmagicView)

// Attributes
public:
	CNetmagicDoc* GetDocument();
	CServerDlg dlg;			  // 다이얼로그를 포함 
	Open open ;               // 다이얼로그로 찾는 곳정의 
	CParser parser;
	URL     *url;
	URL     *URl;
	Display *Disp;
//	CDrawRect* show;


	int parflag;
	int localflag;
	int resflag;
	int donflag;
	int scrollflag;
	int loadflag;
	UINT contiflag;

	int now;
	int new_menu_ID ;



// Operations
public:
	void OnGraphic(UINT wParam, LONG lParam);
	void LoadGraphics(CDC *pDC,CNetmagicDoc *pDoc);
	void Deletelist(CObList *list);
	void Initial();
	void Doconnect();
	void MenuInit();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CNetmagicView)
	public:
	virtual void OnDraw(CDC* pDC);  // overridden to draw this view
	virtual void OnInitialUpdate();
	virtual void OnPrepareDC(CDC* pDC, CPrintInfo* pInfo = NULL);
	virtual BOOL OnScroll(UINT nScrollCode, UINT nPos, BOOL bDoScroll = TRUE);
	protected:
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnActivateView(BOOL bActivate, CView* pActivateView, CView* pDeactiveView);
	virtual void OnUpdate(CView* pSender, LPARAM lHint, CObject* pHint);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CNetmagicView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Generated message map functions
protected:
	//{{AFX_MSG(CNetmagicView)
	afx_msg LONG OnAsyncSelect(UINT wParam, LONG lParam);  
	afx_msg LONG OnAsyncGetHostByName(UINT wParam, LONG lParam);
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnOpenLocation();
	afx_msg LONG OnCombo(UINT wParam,LONG lParam);
	afx_msg LONG OnContinue(UINT wParam, LONG lParam);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg BOOL OnQueryNewPalette();
	afx_msg void OnPaletteChanged(CWnd* pFocusWnd);
	afx_msg void OnFileOpen();
	afx_msg void OnLButtonDown(UINT nFlags,CPoint point);
	afx_msg void OnBookmarksAdd();
	afx_msg void OnItem0();
	afx_msg void OnItem1();
	afx_msg void OnItem2();
	afx_msg void OnItem3();
	afx_msg void OnItem4();
	afx_msg void OnItem5();
	afx_msg void OnItem6();
	afx_msg void OnItem7();
	afx_msg void OnItem8();
	afx_msg void OnItem9();
	afx_msg void OnWindowPosChanged(WINDOWPOS FAR* lpwndpos);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

#ifndef _DEBUG  // debug version in netmavw.cpp
inline CNetmagicDoc* CNetmagicView::GetDocument()
   { return (CNetmagicDoc*)m_pDocument; }
#endif

/////////////////////////////////////////////////////////////////////////////
#define WM_USER_ASYNC_SELECT (WM_USER+1)
#define WM_USER_ASYNCGETHOSTBYNAME (WM_USER + 2)
#define WM_USER_COMBO		(WM_USER + 3 )
#define WM_USER_CONTINUE     (WM_USER + 4 ) 

#endif



