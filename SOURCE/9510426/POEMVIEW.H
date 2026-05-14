// poemview.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CPoemView view

class CPoemView : public CView
{
protected:
	CPoemView();			// protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CPoemView)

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
	virtual ~CPoemView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

	// Generated message map functions
protected:
	//{{AFX_MSG(CPoemView)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////
