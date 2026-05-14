#ifndef _LSK_MYBUTTON_H
#define _LSK_MYBUTTON_H

#include "resource.h"

// mybutton.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CMybutton window

class CMybutton : public CBitmapButton
{
// Construction
public:
	CMybutton();

// Attributes
public:
// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMybutton)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CMybutton();

	// Generated message map functions
protected:
	//{{AFX_MSG(CMybutton)
		// NOTE - the ClassWizard will add and remove member functions here.
	afx_msg void OnBitmapBtn();
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////
#endif

