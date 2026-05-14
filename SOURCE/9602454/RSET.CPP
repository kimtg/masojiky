// rset.cpp : implementation file
//

#include "stdafx.h"
#include "netmagic.h"
#include "rset.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

#define ID_RESET 3100
/////////////////////////////////////////////////////////////////////////////
// CRset

CRset::CRset()
{
	m_reset = NULL;
	Locat.cx = 0;
	Locat.cy = 0;
	Maxsize = 0;	
}

CRset::~CRset()
{
	if(m_reset != NULL) delete m_reset;
}


BEGIN_MESSAGE_MAP(CRset, CWnd)
	//{{AFX_MSG_MAP(CRset)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CRset message handlers
// reset button 
// <INPUT TYPE="reset" (NAME="--" VALUE="---------")> ()는 option
// value가 있는 경우는  value의 string 처리 
// value가 없는 경우는  default value 처리

void CRset::SetRect(CDC *pDC)
{
	CSize size;
	size = pDC->GetTextExtent(str,str.GetLength());
	rect1.SetRect(Locat.cx ,Locat.cy ,Locat.cx + size.cx  + 15 ,Locat.cy + size.cy + 13);
}

void  CRset::CREATE(CDC *pDC)
{
	if ( m_reset == NULL )
	{
		m_reset = new CButton;
		SetRect(pDC);
		if(str.IsEmpty()) str = "Reset";
		m_reset->Create(str,WS_VISIBLE | WS_CHILD 
				| WS_BORDER	| BS_PUSHBUTTON | 
				BS_DEFPUSHBUTTON, rect1,m_wnd, ID_RESET);
	}
	else 
	{
		delete m_reset;
		m_reset = NULL ;
		m_reset = new CButton;
		SetRect(pDC);
		if(str.IsEmpty()) str = "Reset";
		m_reset->Create(str,WS_VISIBLE | WS_CHILD 
				| WS_BORDER	| BS_PUSHBUTTON | 
				BS_DEFPUSHBUTTON, rect1,m_wnd, ID_RESET);
	}
}


void  CRset::Setxy(CSize temp)
{
	Locat.cx = temp.cx;
	Locat.cy = temp.cy;
}

void CRset::Show(CSize temp)
{
	if ( m_reset != NULL )
	m_reset->ShowWindow(SW_SHOW);
}

CRect CRset::GetRect()
{
	return rect1;
}

void  CRset::Setsize(int size)
{
	Maxsize = size;
}

void  CRset::Setstr(CString restr)
{
	str = restr;
}


CSize  CRset::Getxy()
{
	return Locat;
}


int  CRset::Getsize()
{
	return Maxsize;
}

CString  CRset::Getstr()
{
	return str;
}
