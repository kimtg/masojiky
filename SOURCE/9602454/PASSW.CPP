// passw.cpp : implementation file
//

#include "stdafx.h"
#include "netmagic.h"
#include "passw.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

#define	ID_PASS 2800

/////////////////////////////////////////////////////////////////////////////
// CPass

CPass::CPass()
{
	m_Pass = NULL;
	Locat.cx = 0;
	Locat.cy = 0;
	Maxsize.cx = 0;
	Maxsize.cy = 0;
}

CPass::~CPass()
{
	if(m_Pass != NULL) delete m_Pass;
}


BEGIN_MESSAGE_MAP(CPass, CWnd)
	//{{AFX_MSG_MAP(CPass)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CPass message handlers

void CPass::SetRect(CDC *pDC)
{
	CSize size;
	size = pDC->GetTextExtent(str,str.GetLength());
	rect1.SetRect(Locat.cx ,Locat.cy ,Locat.cx + size.cx ,Locat.cy + size.cy );
}	
void CPass::CREATE(CDC *pDC)
{
	m_Pass = new CEdit;
	SetRect(pDC);

	m_Pass->Create(WS_VISIBLE | WS_CHILD | WS_BORDER
							| ES_PASSWORD, rect1,m_wnd, ID_PASS);
	
	m_Pass->SetPasswordChar('*');		 // PASSWORD화 할 경우 사용
}

void CPass::Show(CSize temp)
{
	if ( m_Pass!= NULL )
	m_Pass->ShowWindow(SW_SHOW);
}

void CPass::Setxy(CSize temp)
{
	Locat.cx = temp.cx;
	Locat.cy = temp.cy;
}

CRect CPass::GetRect()
{
	CRect rect;
	if ( m_Pass != NULL )
	m_Pass->GetWindowRect(&rect);
	return rect;
}

void CPass::Setsize(CSize size)
{
	Maxsize = size;
}
void CPass::Setsize(int size)
{
	Maxsize.cx = size;
}

void CPass::Setstr(CString temp)
{
	str = temp;
}

CString CPass::Getstr()
{
	return str;
}


CSize CPass::Getxy()
{
	return Locat;
}

CSize CPass::Getsize()
{
	return Maxsize;
}


