// submit.cpp : implementation file
//

#include "stdafx.h"
#include "netmagic.h"
#include "submit.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

#define ID_SUB 3000
/////////////////////////////////////////////////////////////////////////////
// CSubmit

CSubmit::CSubmit()
{
	m_submit = NULL;
	Locat.cx = 0;
	Locat.cy = 0;
	Maxsize = 0;		
}

CSubmit::~CSubmit()
{
	if(m_submit != NULL) delete m_submit;
}


BEGIN_MESSAGE_MAP(CSubmit, CWnd)
	//{{AFX_MSG_MAP(CSubmit)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CSubmit message handlers
// submit button 
// <INPUT TYPE="submit" (NAME="--" VALUE="---------")> ()는 option
// value가 있는 경우는  value의 string 처리 
// value가 없는 경우는  default value 처리

void CSubmit::SetRect(CDC *pDC)
{
	CSize size ;
	size = pDC->GetTextExtent(str,str.GetLength());
	rect1.SetRect(Locat.cx ,Locat.cy ,Locat.cx + size.cx + 15 , Locat.cy + size.cy + 13);
}

void CSubmit::CREATE(CDC *pDC)
{
	if ( m_submit == NULL )
	{
		m_submit = new CButton;
		str = "Submit";
		SetRect(pDC);
		m_submit->Create(str,WS_VISIBLE | WS_CHILD 
				| WS_BORDER	| BS_PUSHBUTTON 
				| BS_DEFPUSHBUTTON, rect1, m_wnd, ID_SUB);
	}
	else
	{
		delete m_submit ;
		m_submit = NULL ;
		m_submit = new CButton;
		if(str.IsEmpty()) str = "Submit";
		SetRect(pDC);
		m_submit->Create(str,WS_VISIBLE | WS_CHILD 
				| WS_BORDER	| BS_PUSHBUTTON 
				| BS_DEFPUSHBUTTON, rect1, m_wnd, ID_SUB);
	}
	
}


void CSubmit::Setxy(CSize temp)
{
	Locat.cx = temp.cx;
	Locat.cy = temp.cy;
}


void CSubmit::Setsize(int size)
{
	Maxsize = size;
}

void CSubmit::Setstr(CString substr)
{
	str = substr;
}


CSize CSubmit::Getxy()
{
	return Locat;
}

void CSubmit::Show(CSize temp)
{
	if ( m_submit != NULL )
	m_submit->ShowWindow(SW_SHOW);
}

CRect CSubmit::GetRect()
{
	return rect1;
}

int CSubmit::Getsize()
{
	return Maxsize;
}

CString CSubmit::Getstr()
{
	return str;
}
