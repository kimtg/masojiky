#ifndef _BJSUB_H
#define _BJSUB_H

#include "global.h"
#include "scroll.h"
// submit.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CSubmit window

class CSubmit : public CWnd
{
// Construction
public:
	CSubmit();

private:
	CButton* m_submit;
	CRect rect1;

// Attributes
public:
	CSize Locat;
	int Maxsize;
	CString str;

// Operations
public:
	void CREATE(CDC *pDC);
	void Setxy(CSize temp);
	void Setsize(int size);
	void Setstr(CString substr);
	void Show(CSize temp);
	void SetRect(CDC *pDC);
	CRect GetRect();

	CSize Getxy();
	int Getsize();
	CString Getstr();

public:
// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CSubmit)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CSubmit();

	// Generated message map functions
protected:
	//{{AFX_MSG(CSubmit)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////
#endif




