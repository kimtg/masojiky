// dbasedlg.cpp : implementation file
//

#include "stdafx.h"
#include "split.h"

#include "d4all.h"
#include "drdlg.h"
#include "dbasedlg.h"

#include "usedlg.h"
#include "dbcredlg.h"

//#include "d4all.h"

#include "header.h"
#include "code.h"
#include "sel.h"

#include "splitdoc.h"
#include "sssview.h"
#include <direct.h>

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDbaseDlg dialog


CDbaseDlg::CDbaseDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CDbaseDlg::IDD, pParent)
{
	m_pParent = pParent ;
	buttonflag = 0;
	//{{AFX_DATA_INIT(CDbaseDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CDbaseDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDbaseDlg)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CDbaseDlg, CDialog)
	//{{AFX_MSG_MAP(CDbaseDlg)
	ON_BN_CLICKED(IDC_CREATE, OnCreate)
	ON_BN_CLICKED(IDC_DROP, OnDrop)
	ON_BN_CLICKED(IDC_BUTTON1, OnButton1)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CDbaseDlg message handlers

void CDbaseDlg::OnCreate() 
{
	// TODO: Add your control notification handler code here
	CDbcreDlg  * dlg = new CDbcreDlg (this);
    dlg->DoModal ();
    
    delete  dlg;
}

void CDbaseDlg::OnDrop() 
{
	// TODO: Add your control notification handler code here
	CDrDlg  dlg ( this );
    CListBox  *pLB = ( CListBox * ) GetDlgItem ( IDC_LIST1 );
	char   buf[10] ;
	
	if ( pLB->GetCurSel () == LB_ERR ) return ;
	
	pLB->GetText ( pLB->GetCurSel(), buf ); 
    
    MyGetTablename (  buf, & dlg, 1  );
    
    dlg.DoModal();
    
}

void CDbaseDlg::OnCancel() 
{
	// TODO: Add extra cleanup here
	
	CDialog::OnCancel();
}

void CDbaseDlg::OnOK() 
{
	// TODO: Add extra validation here
	
	if ( buttonflag= 1 ) {
		( ( CSssView * ) m_pParent ) -> m_sql_string = m_sql_string;
		( ( CSssView * ) m_pParent )->Run(); 
	}
	CDialog::OnOK();

}

BOOL CDbaseDlg::OnInitDialog()                 
{
	CDialog::OnInitDialog();
	 
	POSITION ps = DbName.GetHeadPosition ();
	
	CListBox  *pLB = ( CListBox * ) GetDlgItem ( IDC_LIST1 );
	
	while ( ps != NULL ) {
		pLB ->AddString ( DbName.GetNext (ps ) );
	}
	// TODO: Add extra initialization here
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

int CDbaseDlg :: MyGetTablename ( char * DbName, CWnd  *  dlg , int cond_index )
{
	CODE4    code_base ;
	DATA4   * data_file  ;
	d4init ( & code_base );
	code_base.open_error = 0;
	code_base.safety = 0;
	
	char            m_File01Name [13];
	char            directory[21];
	
    
    strcpy ( m_File01Name, DbName);      
    for ( int i = 0 ; i < 13 ; i ++ ){
    	if( m_File01Name[i] == ' ' ) { m_File01Name [i]= NULL; break; }
    }
    strcat ( m_File01Name,"00000000");
    m_File01Name[7] = NULL ;
    strcat ( m_File01Name, "1.dbf" );
    m_File01Name[12] = NULL;
    
    
	strcpy ( directory, "c:\\database\\" );
	strcat ( directory, DbName ); 
    
    //rectory [14] = NULL ;
	_chdir ( directory);
	
	if ( ( data_file= d4open ( &code_base ,m_File01Name ) )==NULL ) return FALSE;
	
	for ( int rc = d4top ( data_file ) ; rc == r4success ; rc = d4skip ( data_file,1L )) {
		
		FIELD4 *  field_ref;
                
        field_ref = d4field_j( data_file ,1);
        char buf[15];        
        strcpy ( buf, f4str ( field_ref ) );
				
		if ( cond_index == 1 ) {			
			(( CDrDlg  * ) dlg )->m_table_name.AddTail (buf) ;
	        (( CDrDlg  * ) dlg )->m_sql_string = DbName ;
	    }
	    else {                                             
			(( CUseDlg * ) dlg ) ->m_table_name.AddTail (buf) ;
	        (( CUseDlg * ) dlg ) ->m_sql_string = DbName ;
	    }    
	}				
    
    d4close ( data_file );
    return TRUE;
}

void CDbaseDlg::OnButton1()  //OnUSe......
{
	// TODO: Add your control notification handler code here
	CUseDlg dlg (this );
	
	CListBox  *pLB = ( CListBox * ) GetDlgItem ( IDC_LIST1 );
	
	char   buf[10] ;
	
	if ( pLB->GetCurSel () == LB_ERR ) return ;
	
	pLB->GetText ( pLB->GetCurSel(), buf ); 
    
    MyGetTablename (  buf, & dlg , 2 );
    
	dlg.DoModal();
}
