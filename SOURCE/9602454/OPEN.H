#ifndef _LSK_OPEN_H
#define _LSK_OPEN_H 

// open.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// Open dialog

class Open : public CDialog
{
// Construction
public:
	Open(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(Open)
	enum { IDD = IDD_DIALOG2 };
	CString	m_Open;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(Open)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(Open)
		// NOTE: the ClassWizard will add member functions here
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

#endif

	
