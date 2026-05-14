// dbasedlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDbaseDlg dialog
class CDrDlg ;

class CDbaseDlg : public CDialog
{
// Construction
public:
	CDbaseDlg(CWnd* pParent = NULL);	// standard constructor

// Dialog Data
	//{{AFX_DATA(CDbaseDlg)
	enum { IDD = IDD_DIALOG3 };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
public:
    
    CStringList DbName ;
    
    CString     m_sql_string;
    CWnd  *      m_pParent ;
    
    int    buttonflag;
protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support
    int MyGetTablename (char *, CWnd *, int  );
// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CDbaseDlg)
	afx_msg void OnCreate();
	afx_msg void OnDrop();
	virtual void OnCancel();
	virtual void OnOK();
	virtual BOOL OnInitDialog();
	afx_msg void OnButton1();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};
