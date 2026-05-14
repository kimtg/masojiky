// dbcredlg.cpp : implementation file
//

#include "stdafx.h"
#include "split.h"
#include "dbcredlg.h"

#include "dbasedlg.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDbcreDlg dialog


CDbcreDlg::CDbcreDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CDbcreDlg::IDD, pParent)
{
	m_pParent = pParent;
	//{{AFX_DATA_INIT(CDbcreDlg)
	m_dbname = _T("");
	//}}AFX_DATA_INIT
}


void CDbcreDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDbcreDlg)
	DDX_Text(pDX, IDC_EDIT1, m_dbname);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CDbcreDlg, CDialog)
	//{{AFX_MSG_MAP(CDbcreDlg)
	ON_BN_CLICKED(IDC_BUTTON1, OnButton1)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CDbcreDlg message handlers

void CDbcreDlg::OnOK() 
{
	// TODO: Add extra validation here
	//m_sql_string = m_strStr;
	//m_sql_string = "create database ";
	//m_sql_string += m_dbname;
	
	if ( ! m_sql_string.IsEmpty () ) {
		( ( CDbaseDlg * ) m_pParent) -> m_sql_string = m_sql_string;
		( ( CDbaseDlg * ) m_pParent ) ->buttonflag = 1;
	}
	
	CDialog::OnOK();
}

void CDbcreDlg::OnCancel() 
{
	// TODO: Add extra cleanup here
	
	CDialog::OnCancel();
}

void CDbcreDlg::OnButton1() 
{
	// TODO: Add your control notification handler code here
	
}

/*void CDbcreDlg::OnChar(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
	// TODO: Add your message handler code here and/or call default
	m_strStr.Empty();
	
	char buf [20];
	//m_edit1.GetLine(1, buf) ;
	 
	m_strStr = "create database " ;
	//m_strStr += buf ;
	//m_edit2string = m_sql_string ;
	
	CDialog::OnChar(nChar, nRepCnt, nFlags);
}
 */
