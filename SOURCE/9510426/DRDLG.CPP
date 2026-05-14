// drdlg.cpp : implementation file
//

#include "stdafx.h"
#include "split.h"
#include "drdlg.h"

#include "dbasedlg.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDrDlg dialog


CDrDlg::CDrDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CDrDlg::IDD, pParent)
{
	m_pParent = pParent ;
	//{{AFX_DATA_INIT(CDrDlg)
	//}}AFX_DATA_INIT
}


void CDrDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDrDlg)
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CDrDlg, CDialog)
	//{{AFX_MSG_MAP(CDrDlg)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CDrDlg message handlers

BOOL CDrDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	POSITION ps = m_table_name.GetHeadPosition ();
	
	CListBox * pLB  = ( CListBox * ) GetDlgItem ( IDC_LIST1 );
	CListBox * pLB2 = ( CListBox * ) GetDlgItem ( IDC_LIST2 );
	
	CString buf = m_sql_string ;
	
	m_sql_string.Empty();
	m_sql_string = "drop database " ;
	m_sql_string += buf ;
	
	pLB2->AddString ( m_sql_string );
	
	while ( ps != NULL ) {
	 	pLB->AddString ( m_table_name.GetNext (ps) );
	// TODO: Add extra initialization here
	}
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CDrDlg::OnOK() 
{
	// TODO: Add extra validation here
	
	( ( CDbaseDlg * ) m_pParent) -> m_sql_string = m_sql_string;
	( ( CDbaseDlg * ) m_pParent ) ->buttonflag = 1;
	CDialog::OnOK();


}

void CDrDlg::OnCancel() 
{
	// TODO: Add extra cleanup here
	
	CDialog::OnCancel();
}
