// disp.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// disp view

class disp : public CView
{
protected:
	disp();			// protected constructor used by dynamic creation
	DECLARE_DYNCREATE(disp)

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
	virtual ~disp();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

	// Generated message map functions
protected:
	//{{AFX_MSG(disp)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////
