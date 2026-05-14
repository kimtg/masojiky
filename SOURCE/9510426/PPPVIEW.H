// pppview.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CPppView view

class CPppView : public CView
{
protected:
	CPppView();			// protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CPppView)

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
	virtual ~CPppView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

	// Generated message map functions
protected:
	//{{AFX_MSG(CPppView)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////
