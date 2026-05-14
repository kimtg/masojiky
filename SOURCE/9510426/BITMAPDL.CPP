// bitmapdl.cpp : implementation file
//

#include "stdafx.h"
#include "split.h"
#include "bitmapdl.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CBitmapDlg dialog


CBitmapDlg::CBitmapDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CBitmapDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CBitmapDlg)
	m_pPic = NULL;
	m_List = _T("");
	//}}AFX_DATA_INIT
}


void CBitmapDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CBitmapDlg)
	DDX_VBControl(pDX, IDC_PIX1, m_pPic);
	DDX_VBTextRO(pDX, IDC_PIX1, 0, m_Name);
	DDX_VBText(pDX, IDC_PIX1, 12, m_List);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CBitmapDlg, CDialog)
	//{{AFX_MSG_MAP(CBitmapDlg)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CBitmapDlg message handlers

void CBitmapDlg::OnCancel() 
{
	// TODO: Add extra cleanup here
	
	CDialog::OnCancel();
}
