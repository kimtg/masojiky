// aaaview.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CAaaView form view

#ifndef __AFXEXT_H__
#include <afxext.h>
#endif

class CAaaView : public CFormView
{
protected:
	CAaaView();			// protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CAaaView)

// Form Data
public:
	//{{AFX_DATA(CAaaView)
	enum { IDD = IDD_DIALOG1 };
	CVBControl*	m_vbcont;
	int		m_pCols;
	int		m_pRows;
	
	int m_pField;
	//}}AFX_DATA

// Attributes
public:
	CDC * m_pDisplayMemDC;
	HBITMAP m_hOldDisplayBitmap;
	int m_nSWidth, m_nSHeight, m_nDWidth, m_nDHeight;
public:
	BOOL m_bInitialized;
   
public:
   
   CSplitDoc* GetDocument()
   {
		ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CSplitDoc)));
		return (CSplitDoc*)m_pDocument;
   }

   
// Operations
public:
   void mydraw();
   int mydbdraw();
   int  mytabledraw();
   int myfielddraw ();
// Overrides
public:

protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support

// Implementation
protected:
	virtual ~CAaaView();

////....MY CODE ...
protected:
	virtual void OnInitialUpdate ();

//////////FROM NOW ON.....

#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

	// Generated message map functions
	//{{AFX_MSG(CAaaView)
	afx_msg void OnChar(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnDblclickGrid1(UINT, int, CWnd*, LPVOID);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////
