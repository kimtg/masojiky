// mycombo.cpp : implementation file
//

#include "stdafx.h"
#include "netmagic.h"
#include "mycombo.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Mycombo

Mycombo::Mycombo()
{
 	flag = FALSE ;
}

Mycombo::~Mycombo()
{
}


BEGIN_MESSAGE_MAP(Mycombo, CComboBox)
	//{{AFX_MSG_MAP(Mycombo)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()




BOOL Mycombo::PreTranslateMessage(MSG* pMsg) 
{
	char*   strBuffer = new char[100];

	if ((pMsg->message != WM_KEYDOWN) || (pMsg->wParam != VK_RETURN))
		return CComboBox::PreTranslateMessage(pMsg);

	// 사용자가 콤보박스에 처리할 데이터를 넣고 엔터키를 쳤을때
	// 고것을 리스트의 꼭대기로 넣고 반전한다.
	// 리스트에 저장될 스트링 갯수를 15개로 한정한다.
	if ((pMsg->lParam & 0x40000000) == 0)   // 반복되는 스트링을 걸러냄 
	{


		m_combo.Empty();
		CString strText;
		GetWindowText(strText);
		m_combo = strText;
		InsertString(0, strText);
		SetCurSel(0);
		if (GetCount() > 15)
			DeleteString(GetCount()-1);

		::SetFocus(m_wnd->m_hWnd);
		m_wnd->PostMessage((WM_USER + 3),NULL,NULL);
	}

	return CComboBox::PreTranslateMessage(pMsg);
}


