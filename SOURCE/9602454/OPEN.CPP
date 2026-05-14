// open.cpp : implementation file
//

#include "stdafx.h"
#include "netmagic.h"
#include "open.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Open dialog


Open::Open(CWnd* pParent /*=NULL*/)
	: CDialog(Open::IDD, pParent)
{
	//{{AFX_DATA_INIT(Open)
	m_Open = _T("");
	//}}AFX_DATA_INIT
}


void Open::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(Open)
	DDX_Text(pDX, IDC_EDIT1, m_Open);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(Open, CDialog)
	//{{AFX_MSG_MAP(Open)
		// NOTE: the ClassWizard will add message map macros here
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// Open message handlers
