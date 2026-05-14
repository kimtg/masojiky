// tabledlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CTableDlg dialog

class CTableDlg : public CDialog
{
// Construction
public:
	CTableDlg(CWnd* pParent = NULL);	// standard constructor

// Dialog Data
	//{{AFX_DATA(CTableDlg)
	enum { IDD = IDD_DIALOG12 };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
public:

protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CTableDlg)
		// NOTE: the ClassWizard will add member functions here
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};
