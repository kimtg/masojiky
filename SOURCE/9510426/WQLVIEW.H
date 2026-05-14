// wqlview.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CWqlView view

class CWqlView : public CScrollView
{
protected:
	CWqlView();			// protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CWqlView)

// Attributes
public:

// Operations
public:

// Overrides
public:

protected:
	virtual	void OnDraw(CDC* pDC);		// overridden to draw this view
	virtual	void OnInitialUpdate();		// first time after construct

// Implementation
protected:
	virtual ~CWqlView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

	// Generated message map functions
	//{{AFX_MSG(CWqlView)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////
