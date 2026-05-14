// splitvw.h : interface of the CSplitView class
//
/////////////////////////////////////////////////////////////////////////////

class CSplitView :  public CView 
{
protected: // create from serialization only
	CSplitView();
	DECLARE_DYNCREATE(CSplitView)

// Attributes
public:
	CSplitDoc* GetDocument();
    
    CPoint caret_location ;
    CPoint origin_location ;
    CSize  string_size ;
    
    int i ;

    
// Operations
public:

// Implementation
public:
	virtual ~CSplitView();
	virtual void OnDraw(CDC* pDC);  // overridden to draw this view

    void parse ( CString sql_string );
    

#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

	// Printing support
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);

// Generated message map functions
protected:
	//{{AFX_MSG(CSplitView)
	afx_msg void OnChar(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnSetFocus(CWnd* pOldWnd);
	afx_msg void OnKillFocus(CWnd* pNewWnd);
	afx_msg void OnInformationDatabase();
	afx_msg void OnInformationTable();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

#ifndef _DEBUG  // debug version in splitvw.cpp
inline CSplitDoc* CSplitView::GetDocument()
   { return (CSplitDoc*)m_pDocument; }
#endif

///////////////////////////////////////////////////////////////////////////

//////////my class .......
/*
class Codebse 
{
public:
    char m_DbName[9];
    char m_User[8];
    unsignd char m_IfUseDb;

public:
	Codebase();
	~Codebase();
protected:
}

class Database :: Codebase 
{
public:
	char m_TableName[9];
	int  m_ColCnt;
	char m_Col[12][9] ;
public:
	Database(char * tablename);
	~Database();
protected:
} 
*/