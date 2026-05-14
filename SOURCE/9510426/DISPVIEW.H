// dispview.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// dispview view

class dispview : public CView
{
protected:
	dispview();			// protected constructor used by dynamic creation
	DECLARE_DYNCREATE(dispview)

// Attributes
public:
   CSplitDoc* GetDocument()
   {
		ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CSplitDoc)));
		return (CSplitDoc*)m_pDocument;
   }


// Operations
public:

// Overrides
public:

protected:
	virtual	void OnDraw(CDC* pDC);		// overridden to draw this view

// Implementation
protected:
	virtual ~dispview();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

	// Generated message map functions
protected:
	//{{AFX_MSG(dispview)
	afx_msg void OnChar(UINT nChar, UINT nRepCnt, UINT nFlags);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/*#ifndef _DEBUG  // debug version in splitvw.cpp
inline CSplitDoc* CSplitView::GetDocument()
   { return (CSplitDoc*)m_pDocument; }
#endif
  */

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
// CDispView view

class CDispView : public CView
{
protected:
	CDispView();			// protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CDispView)

// Attributes
public:

// Operations
public:

// Overrides
public:

protected:
	virtual	void OnDraw(CDC* pDC);		// overridden to draw this view

// Implementation
protected:
	virtual ~CDispView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

	// Generated message map functions
protected:
	//{{AFX_MSG(CDispView)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////
