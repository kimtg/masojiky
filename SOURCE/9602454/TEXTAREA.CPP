// textarea.cpp : implementation file
//

#include "stdafx.h"
#include "textarea.h"
#include "scroll.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

#define ID_TEXTAREA	 3000
/////////////////////////////////////////////////////////////////////////////
// CTextarea

CTextarea::CTextarea()
{
	m_area = NULL;
	Locat.cx = 0;
	Locat.cy = 0;
	Maxsize.cx = 0;
	Maxsize.cy = 0;	
}

CTextarea::~CTextarea()
{
	if ( m_area != NULL )
		delete m_area;
}


BEGIN_MESSAGE_MAP(CTextarea, CWnd)
	//{{AFX_MSG_MAP(CTextarea)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CTextarea message handlers
void CTextarea::Initial()
{
}

void CTextarea::SetRect(CDC *pDC)
{
	CSize big = pDC->GetTextExtent("A",1);
	Maxsize.cx = big.cx * Maxsize.cx ;
	Maxsize.cy = big.cy * Maxsize.cy ;

	rect1.SetRect(Locat.cx , Locat.cy , Locat.cx + Maxsize.cx , Locat.cy + Maxsize.cy );
}


void CTextarea::CREATE(CDC *pDC)
{
	m_area = new CEdit;
	SetRect(pDC);
	m_area->Create(WS_VISIBLE | WS_CHILD |WS_BORDER
				|WS_HSCROLL | WS_VSCROLL |ES_MULTILINE
				| ES_AUTOHSCROLL | ES_AUTOVSCROLL, 
				rect1, m_wnd, ID_TEXTAREA);
}

void CTextarea::Setxy(CSize temp)
{
	Locat.cx = temp.cx;
	Locat.cy = temp.cy;
}

void CTextarea::SetCol(int size)
{
	Maxsize.cx = size;
}
void CTextarea::SetRow(int size)
{
	Maxsize.cy = size;
}

void CTextarea::Setsize(int size)
{
	Maxsize.cx = size;
}
void CTextarea::SetRC(CSize size)
{
	Maxsize.cx = size.cx;
	Maxsize.cy = size.cy;
}


void CTextarea::Setstr(CString temp)
{
	str = temp;
}

CString CTextarea::Getstr()
{
	return str;
}

void CTextarea::Show(CSize temp)
{
	if ( m_area != NULL )
	m_area->ShowWindow(SW_SHOW);
}

CRect CTextarea::GetRect()
{
	return rect1;
}

CSize CTextarea::Getxy()
{
	return Locat;
}


