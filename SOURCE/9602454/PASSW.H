#ifndef _BJPASS_H
#define _BJPASS_H


#include "global.h"
#include "scroll.h"
// passw.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CPass window

class CPass : public CWnd
{
// Construction
public:
	CPass();

// Attributes
private:
	CEdit* m_Pass;
	CString str;
	CRect rect1;
	
public:
	CSize Locat;
	CSize Maxsize;

// Operations
public:
	void CREATE(CDC *pDC);
	void Setxy(CSize temp);
	void Setsize(CSize size);
	void Setsize(int size);
	void Setstr(CString temp);
	void Show(CSize temp);
	void SetRect(CDC *pDC);

	CRect GetRect();

	CSize Getxy();
	CString Getstr();
	CSize Getsize();
		

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CPass)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CPass();

	// Generated message map functions
protected:
	//{{AFX_MSG(CPass)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

#endif



