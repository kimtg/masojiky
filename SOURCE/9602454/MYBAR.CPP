// mybar.cpp : implementation file
//

#include "stdafx.h"
#include "netmagic.h"
#include "mybar.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CMybar dialog
CMybar::CMybar(CWnd* pParent /*=NULL*/)
	: CDialogBar(/*CMybar::IDD, pParent*/)
{
	//{{AFX_DATA_INIT(CMybar)
	m_combo = _T("");
	//}}AFX_DATA_INIT

}


void CMybar::DoDataExchange(CDataExchange* pDX)
{
	CDialogBar::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CMybar)
	DDX_CBString(pDX, IDC_COMBO1, m_combo);
	//}}AFX_DATA_MAP
}

BOOL CMybar::Init(CWnd *pParentWnd,UINT nIdTemplate,UINT nStyle, UINT nId)
{
	if(! Create(pParentWnd,nIdTemplate,nStyle,	nId))
	{
		return FALSE ;
	}
	RECT rect;
	rect.left =	87;
	rect.top = 13;
	rect.right = 500;
	rect.bottom = 39;

	if( !combo.Create(WS_CHILD | WS_VISIBLE | CBS_DROPDOWN | CBS_AUTOHSCROLL | 
					  WS_TABSTOP | WS_VSCROLL | CBS_HASSTRINGS,rect,this,IDC_COMBO1))
	{
		return FALSE ;
	}

	RECT button_rect;
	button_rect.left=505;
	button_rect.top =2;
	button_rect.right=600;
	button_rect.bottom=100;

	if( !my_button.Create("BUTTON",WS_CHILD | WS_VISIBLE|BS_OWNERDRAW|BS_DEFPUSHBUTTON|
					WS_THICKFRAME|BS_PUSHBUTTON,button_rect,(CWnd *)this,ID_LSY_BUTTON))
	{
	    return FALSE;
	}
	//my_button.LoadBitmaps(ID_LSY_BITMAP,ID_LSY_BITMAPD,NULL, NULL);
	my_button.LoadBitmaps(ID_LSY_BITMAP,ID_LSY_BITMAP,ID_LSY_BITMAP,ID_LSY_BITMAP);
	my_button.SizeToContent(); 
	return TRUE;
}


  




BEGIN_MESSAGE_MAP(CMybar, CDialogBar)
	//{{AFX_MSG_MAP(CMybar)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


///////////////////////////////////////////////////////////////////////////////////
// Message Handlers goes here!
