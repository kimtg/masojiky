#ifndef _LSK_MAIN_H
#define _LSK_MAIN_H

// mainfrm.h : interface of the CMainFrame class
//
/////////////////////////////////////////////////////////////////////////////
#include "mybar.h"
#include "netmadoc.h"

class CMainFrame : public CFrameWnd
{
protected: // create from serialization only
	CMainFrame();
	DECLARE_DYNCREATE(CMainFrame)

// Attributes
public:
int urlcount;  //기억하고 있는 유알엘 갯수 
// Operations

CNetmagicDoc *pDoc;

public:
	int back; // 뒤로 온 수 
// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMainFrame)
	protected:
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CMainFrame();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

public:  // control bar embedded members
	CStatusBar  m_wndStatusBar;
	CToolBar    m_wndToolBar;
	CMybar  	m_wndMyBar;

// Generated message map functions
protected:
	//{{AFX_MSG(CMainFrame)
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnGoBack();
	afx_msg void OnGoForward();
	afx_msg void OnGoHome();
	afx_msg void OnGoStop();
	afx_msg void OnViewReload();
	afx_msg void OnUpdateGoBack(CCmdUI* pCmdUI);
	afx_msg void OnUpdateGoForward(CCmdUI* pCmdUI);
	afx_msg void OnUpdateGoHome(CCmdUI* pCmdUI);
	afx_msg void OnUpdateGoStop(CCmdUI* pCmdUI);
	afx_msg void OnBookmarksAdd();
	afx_msg void OnUpdateBookmarksAdd(CCmdUI* pCmdUI);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////
#endif

