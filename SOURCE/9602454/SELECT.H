#ifndef _LSK_SELECT_H
#define _LSK_SELECT_H
// select.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CSelect window

class CSelect : public CWnd
{
// Construction
public:
	CSelect();

private:
	CListBox* select;
	CSize  lo;
	int    size;

// Attributes
public:
	CSize Locat;
	int linecnt;	// 처음 보여질 line의 수
	int Maxsize;
	CString str;

public:
	CString CREATE();
	void Setxy(CSize temp);
	void Setline(int m_size);
	void Setsize(int size);
	void SetOption(CString str);
	 // select에서 option이 오는 경우 option의 
	 // string을 처리 하기위한 함수 
	CSize Getxy();
	int Getsize();
	int Getline();
//	CString GetOption();
//	잠시 보류 multisel에서 해당 위치의 string을 
//  얻기 위한 처리 필요
	 
// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CSelect)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CSelect();

	// Generated message map functions
protected:
	//{{AFX_MSG(CSelect)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////
#endif

