// sqldlag.cpp : implementation file
//

#include "stdafx.h"
#include "split.h"
#include "sqldlag.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CSqlDlag dialog


CSqlDlag::CSqlDlag(CWnd* pParent /*=NULL*/)
	: CDialog(CSqlDlag::IDD, pParent)
{
	//{{AFX_DATA_INIT(CSqlDlag)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CSqlDlag::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CSqlDlag)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CSqlDlag, CDialog)
	//{{AFX_MSG_MAP(CSqlDlag)
		// NOTE: the ClassWizard will add message map macros here
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CSqlDlag message handlers
