// insertdl.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CInsertDlg dialog

class CInsertDlg : public CDialog
{
// Construction
public:
	CInsertDlg(CWnd* pParent = NULL);	// standard constructor

// Dialog Data
	//{{AFX_DATA(CInsertDlg)
	enum { IDD = IDD_DIALOG13 };
	CVBControl*	m_pVbc;
	//}}AFX_DATA


// Overrides
public:

protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CInsertDlg)
		// NOTE: the ClassWizard will add member functions here
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};
