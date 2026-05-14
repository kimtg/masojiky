// textbox.cpp : implementation file
//

#include "stdafx.h"
#include "netmagic.h"
#include "textbox.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

#define	ID_TEXT 2700

/////////////////////////////////////////////////////////////////////////////
// CTextbox

CTextbox::CTextbox()
{
	m_Text = NULL;
	Locat.cx = 0;
	Locat.cy = 0;
	Maxsize.cx = 0;
	Maxsize.cy = 0;
}

CTextbox::~CTextbox()
{
	if ( m_Text !=NULL ) delete m_Text;
}


BEGIN_MESSAGE_MAP(CTextbox, CWnd)
	//{{AFX_MSG_MAP(CTextbox)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CTextbox message handlers

void CTextbox::Initial()
{
}

void CTextbox::SetRect(CDC *pDC)
{
	CSize size;
	size = pDC->GetTextExtent("A",1);
	size.cx = size.cx  * Maxsize.cx ; 
	rect1.SetRect(Locat.cx , Locat.cy , Locat.cx + size.cx , Locat.cy + size.cy + 2);
}

void CTextbox::CREATE(CDC *pDC)
{
	m_Text = new CEdit;
	SetRect(pDC);
	m_Text->Create(WS_VISIBLE | WS_CHILD | WS_BORDER,
			 	rect1,m_wnd, ID_TEXT);
}


void CTextbox::Setxy(CSize temp)
{
	Locat.cx = temp.cx;
	Locat.cy = temp.cy;
}

void CTextbox::Setsize(int size)  
{
	Maxsize.cx = size;
}
void CTextbox::Setsize(CSize size)  
{
	Maxsize.cx = size.cx;
}

void CTextbox::Setstr(CString temp)
{
	str = temp;
}

CString CTextbox::Getstr()
{
	return str;
}

void CTextbox::Show(CSize temp)
{
	if ( m_Text != NULL )
	m_Text->ShowWindow(SW_SHOW);
}

CRect CTextbox::GetRect()
{
	CRect rect;
	if ( m_Text != NULL )
	m_Text->GetWindowRect(&rect);
	return rect;
}

CSize CTextbox::Getxy()
{
	return Locat;
}

CSize CTextbox::Getsize()
{
	return Maxsize;
}

