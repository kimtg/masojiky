#ifndef _BJAREA_H
#define _BJAREA_H

#include "global.h"
// textarea.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CTextarea window

class CTextarea : public CWnd
{
// Construction
public:
	CTextarea();

// Attributes
private:
	CString str;
	CEdit *m_area;
	CSize  Locat;
	CSize Maxsize;
	CRect rect1;

public:
	void Initial();
	void CREATE(CDC *pDC);
	void Setxy(CSize temp);
	void SetRC(CSize size);	void Setsize(int size);
	void Setstr(CString temp);
	void Show(CSize temp);
	void SetRect(CDC *pDC);
	void SetCol(int size);
	void SetRow(int size);

	CRect GetRect();
	CSize Getxy();
	CString Getstr();

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTextarea)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CTextarea();

	// Generated message map functions
protected:
	//{{AFX_MSG(CTextarea)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////
#endif










