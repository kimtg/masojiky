// drdlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDrDlg dialog

class CDrDlg : public CDialog
{
// Construction
public:
	CDrDlg(CWnd* pParent = NULL);	// standard constructor

// Dialog Data
	//{{AFX_DATA(CDrDlg)
	enum { IDD = IDD_DIALOG6 };
	CStringList m_table_name;
	CString m_sql_string;
	//}}AFX_DATA
    
    CWnd * m_pParent ;

// Overrides
public:

protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CDrDlg)
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	virtual void OnCancel();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};
