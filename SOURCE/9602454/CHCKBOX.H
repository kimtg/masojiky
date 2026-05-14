#ifndef _BJCHECK_H
#define _BJCHECK_H

#include "global.h"
#include "scroll.h"
// chckbox.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CCheck window

class CCheck : public CWnd
{
// Construction
public:
	CCheck();

// Attributes
private:
	CButton* m_check;
	
public:
	CSize Locat;
	int Maxsize;
//	CString str;
	int check;
	CRect  rect1;

// Operations
public:
	CString CREATE(CDC *pDC);
	
	void Setbool(int bool);
	void Setxy(CSize temp);
	void Setsize(int size);
//	void Setstr(CString chstr);
	void SetRect(CDC *pDC);
	CRect GetRect();

	void Show(CSize temp);
	
	CSize Getxy();
	int Getsize();
	int Getbool();
//	CString Getstr();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CCheck)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CCheck();

	// Generated message map functions
protected:
	//{{AFX_MSG(CCheck)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////


#endif

