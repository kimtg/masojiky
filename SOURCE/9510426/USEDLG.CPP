// usedlg.cpp : implementation file
//

#include "stdafx.h"
#include "split.h"
#include "usedlg.h"
#include "d4all.h"

#include <direct.h>
#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CUseDlg dialog


CUseDlg::CUseDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CUseDlg::IDD, pParent)
{
	m_pParent = pParent ;
	//{{AFX_DATA_INIT(CUseDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CUseDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CUseDlg)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CUseDlg, CDialog)
	//{{AFX_MSG_MAP(CUseDlg)
	ON_LBN_DBLCLK(IDC_LIST1, OnDblclkList1)
	ON_LBN_DBLCLK(IDC_LIST2, OnDblclkList2)
	ON_BN_CLICKED(IDC_ADD, OnAdd)
	ON_BN_CLICKED(IDC_DELETE, OnDelete)
	ON_BN_CLICKED(IDC_JOIN, OnJoin)
	ON_LBN_KILLFOCUS(IDC_LIST2, OnKillfocusList2)
	ON_LBN_SETFOCUS(IDC_LIST2, OnSetfocusList2)
	ON_LBN_KILLFOCUS(IDC_LIST3, OnKillfocusList3)
	ON_LBN_SETFOCUS(IDC_LIST3, OnSetfocusList3)
	ON_LBN_SETFOCUS(IDC_LIST1, OnSetfocusList1)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CUseDlg message handlers

BOOL CUseDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	POSITION ps = m_table_name.GetHeadPosition ();
	
	CListBox * pLB  = ( CListBox * ) GetDlgItem ( IDC_LIST1 );
	CListBox * pLB3  = ( CListBox * ) GetDlgItem ( IDC_LIST3 );
	
	m_sql_string.Empty();
	m_sql_string = "select " ;
	//m_sql_string += 
	//pLB3->GetText ( , TableName );
	
	while ( ps != NULL ) {
	 	pLB->AddString ( m_table_name.GetNext (ps) );
	// TODO: Add extra initialization here
	}
	
	// TODO: Add extra initialization here
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CUseDlg::OnCancel() 
{
	// TODO: Add extra cleanup here
	
	CDialog::OnCancel();
}

void CUseDlg::OnOK() 
{
	// TODO: Add extra validation here
	
	CDialog::OnOK();
}

void CUseDlg::OnDblclkList1() 
{
	// TODO: Add your control notification handler code here
	CListBox * pLB  = ( CListBox * ) GetDlgItem ( IDC_LIST1 );
	
	char TableName [15] ;
	
	pLB->GetText ( pLB->GetCurSel(), TableName );
    
    for ( int i = 0; i < 15 ; i ++ ){
    	if ( TableName [i] == ' ' ) { TableName [i]= NULL ; break; }
    }
    
    MyGetFieldName ( TableName ) ;
     
    CListBox * pLB2  = ( CListBox * ) GetDlgItem ( IDC_LIST2 );
     
    POSITION ps = m_field_name.GetHeadPosition ();
	pLB2->ResetContent ();
    
    while ( ps != NULL ) {
	 	pLB2->AddString ( m_field_name.GetNext (ps) );
	}
}

int CUseDlg :: MyGetFieldName  ( char * TableName)
{
	CODE4    code_base ;
	DATA4   * data_file  ;
	d4init ( & code_base );
	code_base.open_error = 0;
	code_base.safety = 0;
	
	char           TableFileName [13];
	char           directory[21];
	
    strcpy ( TableFileName, TableName);      
    strcat ( TableFileName, ".dbf" );
    
    char DbName [15];
    strcpy ( DbName ,  (LPSTR) ( const char * ) m_sql_string);
	strcpy ( directory, "c:\\database\\" );
	strcat ( directory,  DbName); 
    
	_chdir ( directory);
	
	if ( ( data_file= d4open ( &code_base ,TableFileName ) )==NULL ) return FALSE;
	m_field_name.RemoveAll();
	
	for ( int  i = 1 ; i <  d4num_fields( data_file ) ;  i ++ ){
    	    
    	    char field_name [25];
    	    for ( int index = 0; index < 20 ; index ++ ){
    	    	field_name [index ] = ' ';
    	    }
    	    strcpy ( field_name, TableName );
    	    strcat ( field_name, "." );
    	    strcat ( field_name ,f4name ( d4field_j ( data_file, i ))); 
            for ( index = 0;index < 15 ; index ++ ) {
            	if ( field_name [ index ] == NULL  )  { field_name [index] = ' ' ;break; } 
            } 
            //field_name [15] = f4type ( d4field_j ( data_file, i )) ;
            //_itoa ( f4len  ( d4field_j ( data_file, i )), &field_name[23] , 10 );
            m_field_name.AddTail ( field_name );
           
    }
    
    d4close ( data_file );
    return TRUE;
}

void CUseDlg::OnDblclkList2() 
{
	// TODO: Add your control notification handler code here
	CListBox * pLB2  = ( CListBox * ) GetDlgItem ( IDC_LIST2 );
	CListBox * pLB3  = ( CListBox * ) GetDlgItem ( IDC_LIST3 );
	
	char  FieldName[20];
	pLB2 -> GetText ( pLB2 ->GetCurSel(), FieldName );
    pLB3 -> AddString ( FieldName );

}


void CUseDlg::OnAdd() 
{
	// TODO: Add your control notification handler code here
	
	CListBox * pLB2  = ( CListBox * ) GetDlgItem ( IDC_LIST2 );
	CListBox * pLB3  = ( CListBox * ) GetDlgItem ( IDC_LIST3 );
	
	char  FieldName[20];
	if ( pLB2 -> GetCurSel() == LB_ERR ) return ;
	pLB2 -> GetText ( pLB2 ->GetCurSel(), FieldName );
    pLB3 -> AddString ( FieldName );
}

void CUseDlg::OnDelete() 
{
	 //TODO: Add your control notification handler code here
	
	CListBox * pLB3  = ( CListBox * ) GetDlgItem ( IDC_LIST3 );
	if ( pLB3 -> GetCurSel() == LB_ERR ) return ;
	pLB3 -> DeleteString  ( pLB3 -> GetCurSel() );
	
}

void CUseDlg::OnJoin() 
{
	// TODO: Add your control notification handler code here
	CListBox * pLB2  = ( CListBox * ) GetDlgItem ( IDC_LIST2 );
	CListBox * pLB3  = ( CListBox * ) GetDlgItem ( IDC_LIST3 );
	
	CString string ;
	char FieldName [20];
	
	if ( pLB2->GetCurSel () == LB_ERR ) return ;
	
	if ( pLB3->GetCurSel () == LB_ERR ) return ;
	
	
	pLB2 -> GetText ( pLB2 ->GetCurSel(), FieldName );
    pLB3 -> GetText ( pLB3 -> GetCurSel(), string  );
	
	string += "  =   "  ;
	string += FieldName ;  
    
    pLB3 -> DeleteString  ( pLB3 -> GetCurSel()  );
    pLB3 -> InsertString  ( pLB3 -> GetCurSel(), string  );
}




void CUseDlg::OnKillfocusList2() 
{
	// TODO: Add your control notification handler code here
	CButton  * pB2  = ( CButton * ) GetDlgItem ( IDC_JOIN );
	CButton  * pB3  = ( CButton * ) GetDlgItem ( IDC_ADD );
	
	pB2-> SetButtonStyle ( WS_DISABLED, TRUE ) ;
	pB3-> SetButtonStyle ( WS_DISABLED, TRUE ) ; 
}

void CUseDlg::OnSetfocusList2() 
{
	// TODO: Add your control notification handler code here
	CButton  * pB2  = ( CButton * ) GetDlgItem ( IDC_JOIN );
	CButton  * pB3  = ( CButton * ) GetDlgItem ( IDC_ADD );
	
	pB2-> SetButtonStyle ( WS_VISIBLE, TRUE ) ;
	pB3-> SetButtonStyle ( WS_VISIBLE, TRUE ) ;
}

void CUseDlg::OnKillfocusList3() 
{
	// TODO: Add your control notification handler code here
	/*CButton  * pB1  = ( CButton * ) GetDlgItem ( IDC_DELETE );
	
	pB1-> EnableWindow ( FALSE ) ;*/
	
}

void CUseDlg::OnSetfocusList3() 
{
	// TODO: Add your control notification handler code here
	/*CButton  * pB1  = ( CButton * ) GetDlgItem ( IDC_DELETE );
	
	pB1-> EnableWindow ( TRUE ) ;  */
	
}

void CUseDlg::OnSetfocusList1() 
{
	// TODO: Add your control notification handler code here
	/*CButton  * pB2  = ( CButton * ) GetDlgItem ( IDC_JOIN );
	CButton  * pB3  = ( CButton * ) GetDlgItem ( IDC_ADD );
	CButton  * pB1  = ( CButton * ) GetDlgItem ( IDC_DELETE );
	
	pB1-> EnableWindow ( FALSE ) ;
	pB2-> EnableWindow ( FALSE ) ;
	pB3-> EnableWindow ( FALSE ) ;*/
}
