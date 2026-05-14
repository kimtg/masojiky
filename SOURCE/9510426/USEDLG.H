// usedlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CUseDlg dialog

class CUseDlg : public CDialog
{
// Construction
public:
	CUseDlg(CWnd* pParent = NULL);	// standard constructor
    
    CWnd * m_pParent ;
// Dialog Data
	//{{AFX_DATA(CUseDlg)
	enum { IDD = IDD_DIALOG7 };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
public:
    
    CString  m_sql_string;
    CStringList m_table_name;
    CStringList m_field_name;

protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support
    
    int MyGetFieldName  ( char * TableName);
// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CUseDlg)
	virtual BOOL OnInitDialog();
	virtual void OnCancel();
	virtual void OnOK();
	afx_msg void OnDblclkList1();
	afx_msg void OnDblclkList2();
	afx_msg void OnAdd();
	afx_msg void OnDelete();
	afx_msg void OnJoin();
	afx_msg void OnKillfocusList2();
	afx_msg void OnSetfocusList2();
	afx_msg void OnKillfocusList3();
	afx_msg void OnSetfocusList3();
	afx_msg void OnSetfocusList1();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};
