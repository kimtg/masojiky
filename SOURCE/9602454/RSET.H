#ifndef _BJRESET_H
#define _BJRESET_H

#include "global.h"
#include "scroll.h"

// rset.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CRset window

class CRset : public CWnd
{
// Construction
public:
	CRset();

private:
	CButton* m_reset;
	CRect  rect1;

// Attributes
public:
	CSize Locat;
	int Maxsize;
	CString str;
		
public:
	void CREATE(CDC *pDC);
	void Setxy(CSize temp);
	void Setsize(int size);
	void Setstr(CString restr);
	void Show(CSize temp);
	void SetRect(CDC *pDC);
	CRect GetRect();

	CSize Getxy();
	int Getsize();
	CString Getstr();

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CRset)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CRset();

	// Generated message map functions
protected:
	//{{AFX_MSG(CRset)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////
#endif


