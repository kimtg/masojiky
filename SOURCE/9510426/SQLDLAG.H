// sqldlag.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CSqlDlag dialog

class CSqlDlag : public CDialog
{
// Construction
public:
	CSqlDlag(CWnd* pParent = NULL);	// standard constructor

// Dialog Data
	//{{AFX_DATA(CSqlDlag)
	enum { IDD = IDD_DIALOG14 };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
public:

protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CSqlDlag)
		// NOTE: the ClassWizard will add member functions here
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};
