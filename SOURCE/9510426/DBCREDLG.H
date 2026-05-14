// dbcredlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDbcreDlg dialog

class CDbcreDlg : public CDialog
{
// Construction
public:
	CDbcreDlg(CWnd* pParent = NULL);	// standard constructor

// Dialog Data
	//{{AFX_DATA(CDbcreDlg)
	enum { IDD = IDD_DIALOG10 };
	CString	m_dbname;
	//}}AFX_DATA


// Overrides
public:
    CWnd * m_pParent ;
    CString     m_sql_string ;
protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CDbcreDlg)
	virtual void OnOK();
	virtual void OnCancel();
	afx_msg void OnButton1();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};
