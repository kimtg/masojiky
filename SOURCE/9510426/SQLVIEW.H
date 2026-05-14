// sqlview.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CSqlView view

class CSqlView : public CScrollView
{
protected:
	CSqlView();			// protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CSqlView)

// Attributes
public:
    CPoint caret_location ;
    CPoint origin_location ;
    CSize  string_size ;
    
    int i ;

    
// Operations
public:

// Overrides
public:

protected:
	virtual	void OnDraw(CDC* pDC);		// overridden to draw this view
	virtual	void OnInitialUpdate();		// first time after construct

// Implementation
protected:
	virtual ~CSqlView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

	// Generated message map functions
	//{{AFX_MSG(CSqlView)
	afx_msg void OnChar(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnSetFocus(CWnd* pOldWnd);
	afx_msg void OnKillFocus(CWnd* pNewWnd);
	afx_msg void OnInformationDatabase();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

#ifndef _DEBUG  // debug version in splitvw.cpp
inline CSplitDoc* CSplitView::GetDocument()
   { return (CSplitDoc*)m_pDocument; }
#endif

/////////////////////////////////////////////////////////////////////////////
