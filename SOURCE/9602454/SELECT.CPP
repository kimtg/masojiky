// select.cpp : implementation file
//

#include "stdafx.h"
#include "select.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

#define ID_SELECT 3500
/////////////////////////////////////////////////////////////////////////////
// CSelect

CSelect::CSelect()
{
	select = NULL;
	linecnt = 0;
	Maxsize = 0;

}

CSelect::~CSelect()
{
	if(select != NULL) delete select;
}


BEGIN_MESSAGE_MAP(CSelect, CWnd)
	//{{AFX_MSG_MAP(CSelect)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

// CSelect message handlers
// INPUT을 위한 처리 (SELECT에서 사용)
// <SELECT NAME="----" MULTIPLE SIZE=X>
// MULTIPLE SIZE는 화면에 나타날 LINE 갯수
 

CString CSelect:: CREATE() 
{

	select = new CListBox;
	RECT rect;
	rect.left = lo.cx;
	rect.top = lo.cy;
	rect.right = lo.cx + size; 
	rect.bottom = lo.cy + linecnt; 
									 			 
	select->Create(WS_VISIBLE | WS_CHILD | WS_BORDER
				| WS_VSCROLL | LBS_HASSTRINGS 
				| LBS_EXTENDEDSEL | LBS_STANDARD 
				| LBS_MULTIPLESEL, rect, this, ID_SELECT);

	select->InsertString(-1, str);	
	
	
return str;
}

void CSelect::Setxy(CSize temp)
{
	Locat.cx = temp.cx;
	Locat.cy = temp.cy;
}

void CSelect::Setline(int m_size)
{
	linecnt = m_size;
}

void CSelect::Setsize(int size)
{
 	size = 100;				 //임시로 size를 정의 
 	Maxsize = size;
}

void CSelect::SetOption(CString m_str)
{
	str = m_str;	
}		

CSize CSelect::Getxy()
{
	return Locat;
}

int CSelect::Getsize()
{
	return Maxsize;
}

int CSelect::Getline()
{
	return linecnt;
}

/*
CString CSelect::GetOption()
{
	return str;
}
*/

/////////////////////////////////////////////////////////////////////////////


