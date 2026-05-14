#ifndef  _BJRADIO_H
#define  _BJRADIO_H

// radiobut.h : header file
//

/////////////////////////////////////////////////////////////////////////////

#include "global.h"
// CRadio window

class CRadio : public CWnd
{
// Construction
public:
	CRadio();

// Attributes
private:
	CButton* radio;
	CRect rect1;

public:
	CSize Locat;
	CSize Maxsize;
//	CString str;
	int m_radio;

public:
	CString CREATE(CDC *pDC);
	
	void Setbool(int bool);
	void Setxy(CSize temp);
	void Setsize(CSize size);
//	void Setstr(CString rastr);		
	void Show(CSize temp);
	void SetRect(CDC *pDC);
	CRect GetRect();
		
	CSize Getxy();
	CSize Getsize();
	int Getbool();
//	CString Getstr();

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CRadio)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CRadio();

	// Generated message map functions
protected:
	//{{AFX_MSG(CRadio)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

#endif



