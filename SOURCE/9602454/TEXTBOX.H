#ifndef _BJTEXT_H
#define _BJTEXT_H

#include "global.h"
#include "scroll.h"

// textbox.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CTextbox window

class CTextbox : public CWnd
{
// Construction
public:
	CTextbox();

// Attributes
private:
	CString   str;
	CEdit* 	  m_Text;
	CSize	Locat;
	CSize Maxsize;
//	int Maxsize;
	CRect  rect1;


public:
	void Initial();
	void CREATE(CDC *pDC);
	void Setxy(CSize temp);
	void Setsize(CSize size);
	void Setsize(int size);
	void Setstr(CString temp);
	void Show(CSize temp);
	void SetRect(CDC *pDC);
	CRect GetRect();
		
	CSize Getxy();
	CSize Getsize();
//	int Getsize();
	CString Getstr();

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTextbox)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CTextbox();

	// Generated message map functions
protected:
	//{{AFX_MSG(CTextbox)
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////
#endif

