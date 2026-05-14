// radiobut.cpp : implementation file
//

#include "stdafx.h"
#include "netmagic.h"
#include "radiobut.h"
#include "scroll.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

#define ID_RADIO 3000
/////////////////////////////////////////////////////////////////////////////
// CRadio

CRadio::CRadio()
{
	radio = NULL;
	Locat.cx = 0;
	Locat.cy = 0;
	Maxsize.cx = 0;
	Maxsize.cy = 0;
	m_radio = 0;
}

CRadio::~CRadio()
{
	if(radio != NULL) delete radio;
}


BEGIN_MESSAGE_MAP(CRadio, CWnd)
	//{{AFX_MSG_MAP(CRadio)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CRadio message handlers

void CRadio::SetRect(CDC *pDC)
{
//	CSize size ;
//	size = pDC->GetTextExtent(str,str.GetLength());
	rect1.SetRect(Locat.cx ,Locat.cy ,Locat.cx + 12 , Locat.cy + 12 );	
//	rect1.SetRect(Locat.cx,Locat.cy,Locat.cx + size.cx, Locat.cy + size.cy);
}

CString CRadio::CREATE(CDC *pDC) 
{
	//	cx, cy는 radio button이 찍힐 위치 
	//	str은 radio button에 따라올 string을 가짐
	//	m_radio는  default로 radio button이 check되었는지  1은 check
	
	radio = new CButton;

	SetRect(pDC);

	CString str;
	if(Getbool())
	{
		radio->Create(str, WS_VISIBLE | WS_CHILD 
					|BS_AUTORADIOBUTTON, 
					rect1, m_wnd, ID_RADIO);
		radio->SetCheck(1);
	}
	else
	{
		radio->Create(str, WS_VISIBLE | WS_CHILD 
					|BS_AUTORADIOBUTTON, 
					rect1, m_wnd, ID_RADIO);
	}
	return str;	
}


void CRadio::Setbool(int bool)
{
	m_radio = bool;
}


void CRadio::Setxy(CSize temp)
{
	Locat.cx = temp.cx;
	Locat.cy = temp.cy;
}

void CRadio::Show(CSize temp)
{
	if ( radio != NULL );
	radio->ShowWindow(SW_SHOW);
}


CRect CRadio::GetRect()
{			  
	CRect rect;
	if ( radio != NULL )
	radio->GetWindowRect(&rect);
	return rect;
}

void CRadio::Setsize(CSize size)
{
	Maxsize = size;
}

/*
void CRadio::Setstr(CString rastr)
{
	str = rastr;
}
*/

CSize CRadio::Getxy()
{
	return Locat;
}

CSize CRadio::Getsize()
{
	return Maxsize;
}


int CRadio::Getbool()
{
	return m_radio;
}

/*
CString CRadio::Getstr()
{
	return str;
}
*/
