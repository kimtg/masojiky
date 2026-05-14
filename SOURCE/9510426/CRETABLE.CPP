// cretable.cpp : implementation file
//

#include "stdafx.h"
#include "split.h"
#include "cretable.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CCreTableDlg dialog


CCreTableDlg::CCreTableDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CCreTableDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CCreTableDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CCreTableDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CCreTableDlg)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CCreTableDlg, CDialog)
	//{{AFX_MSG_MAP(CCreTableDlg)
		// NOTE: the ClassWizard will add message map macros here
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CCreTableDlg message handlers
