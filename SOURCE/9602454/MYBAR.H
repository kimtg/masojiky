#ifndef _LSK_MYBAR_H
#define _LSK_MYBAR_H

#include "resource.h"
#include "mycombo.h"
#include "mybutton.h"
// mybar.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CMybar dialog

class CMybar : public CDialogBar
{
// Construction
public:
	CMybar(CWnd* pParent = NULL);   // standard constructor
	Mycombo combo;
	CMybutton my_button;

public:
	BOOL Init(CWnd *pParentwnd,UINT nIdTemplate,UINT nStyle,UINT nId);

// Dialog Data
	//{{AFX_DATA(CMybar)
	enum { IDD = IDD_DIALOG3 };
	CString	m_combo;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMybar)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CMybar)
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};
#endif

