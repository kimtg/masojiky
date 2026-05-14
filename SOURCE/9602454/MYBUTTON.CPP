// mybutton.cpp : implementation file
//

#include "stdafx.h"
#include "netmagic.h"
#include "mybutton.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CMybutton

CMybutton::CMybutton()
{
}

CMybutton::~CMybutton()
{
}


BEGIN_MESSAGE_MAP(CMybutton, CBitmapButton)
	//{{AFX_MSG_MAP(CMybutton)
		// NOTE - the ClassWizard will add and remove mapping macros here.
		ON_COMMAND(ID_LSY_BUTTON, OnBitmapBtn)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CMybutton message handlers

BOOL CMybutton::PreTranslateMessage(MSG* pMsg) 
{
	// TODO: Add your specialized code here and/or call the base class
	
	return CBitmapButton::PreTranslateMessage(pMsg);
}

void CMybutton::OnBitmapBtn()
{
	AfxMessageBox("¿Ô´Ù!");
}
