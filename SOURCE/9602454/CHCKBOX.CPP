// chckbox.cpp : implementation file
//

#include "stdafx.h"
#include "netmagic.h"
#include "chckbox.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

#define	ID_CHECK 2900

/////////////////////////////////////////////////////////////////////////////
// CCheck

CCheck::CCheck()
{
	m_check = NULL;	// object
	Locat.cx = 0;	// 좌표를 지정
	Locat.cy = 0;
	Maxsize = 0;	// 전체길이 결정
	m_check = 0;     // 처음 시작시 check 여부 결정
}

CCheck::~CCheck()
{
	if(m_check != NULL) delete m_check;
}


BEGIN_MESSAGE_MAP(CCheck, CWnd)
	//{{AFX_MSG_MAP(CCheck)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CCheck message handlers
void CCheck::SetRect(CDC *pDC)
{
//	CSize size;
//	size = pDC->GetTextExtent(str,str.GetLength());
	rect1.left = Locat.cx ;
	rect1.top = Locat.cy ;
	rect1.right = Locat.cx + 12 ;
	rect1.bottom = Locat.cy + 12 ;

//	rect1.right = Locat.cx + size.cx;
//	rect1.bottom = Locat.cy + size.cy;
}

CString CCheck::CREATE(CDC *pDC) 
{
	m_check = new CButton;

	SetRect(pDC);
	CString str;
	
	if( Getbool())
	{
	 	m_check->Create(str, WS_VISIBLE | WS_CHILD 
	 				| BS_AUTOCHECKBOX,	rect1,m_wnd, ID_CHECK);
		
		m_check->SetCheck(1);
	} 
	
	else 
	{
	 	m_check->Create(str, WS_VISIBLE | WS_CHILD 
					|BS_AUTOCHECKBOX,rect1,m_wnd, ID_CHECK);
	}
	return str;
}

CRect CCheck::GetRect()
{
	CRect rect;
	if ( m_check != NULL )
	m_check->GetWindowRect(&rect);
	return rect;
}

void CCheck::Setbool(int bool)
{
	check = bool;	
}

void CCheck::Show(CSize temp)
{
	if ( m_check != NULL )
	m_check->ShowWindow(SW_SHOW);
}


void CCheck::Setxy(CSize temp)
{
	Locat.cx = temp.cx;
	Locat.cy = temp.cy;
}

void CCheck::Setsize(int size)
{
	Maxsize = size;
}
/*
void CCheck::Setstr(CString chstr)
{
	str = chstr;
}
*/

CSize CCheck::Getxy()
{
	return Locat;
}

int CCheck::Getsize()
{
	return Maxsize;
}

int CCheck::Getbool()
{
	return check;
}
/*
CString CCheck::Getstr()
{
	return str; 	
}	 		 
*/
