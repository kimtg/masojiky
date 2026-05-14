#ifndef _LSK_MYCOMBO_H
#define _LSK_MYCOMBO_H

// mycombo.h : header file

/////////////////////////////////////////////////////////////////////////////
// Mycombo window

#include "global.h"

class Mycombo : public CComboBox
{
// Construction
public:
	Mycombo();
// Attributes
public:

// Operations
public:
	int flag ;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(Mycombo)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~Mycombo();

	// Generated message map functions
protected:
	//{{AFX_MSG(Mycombo)
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////
#endif


