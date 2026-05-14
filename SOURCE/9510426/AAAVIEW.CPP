// aaaview.cpp : implementation file
//

#include "stdafx.h"
#include "d4all.h"
#include "header.h"
#include "split.h"
#include "code.h"
#include "sel.h"
#include "splitdoc.h"
#include "aaaview.h"
#include "infodlg.h"
#include "bitmapdlg.h"

#include "gene.h"

#include  < direct.h >

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CAaaView

IMPLEMENT_DYNCREATE(CAaaView, CFormView)

CAaaView::CAaaView()
	: CFormView(CAaaView::IDD)
{
	//{{AFX_DATA_INIT(CAaaView)
	m_vbcont = NULL;
	m_pCols = 0;
	m_pRows = 0;
	//}}AFX_DATA_INIT
    m_bInitialized = FALSE ;
    
    m_pDisplayMemDC = new CDC;

}

CAaaView::~CAaaView()
{
	delete m_pDisplayMemDC->SelectObject ( CBitmap::FromHandle(m_hOldDisplayBitmap ) );
    delete m_pDisplayMemDC;
}

void CAaaView :: OnInitialUpdate ()
{
	
	CODE4    code_base ;
	DATA4   * data_file  ;
	d4init ( & code_base );
	code_base.open_error = 0;
	code_base.safety = 0;
	
	CSplitDoc*  pDoc = GetDocument (); 
	
	CFormView :: OnInitialUpdate ();
	
	HWND hWndGrid = m_vbcont->GetSafeHwnd();
	DWORD dwStyles = ::GetWindowLong(hWndGrid, GWL_STYLE);
	::SetWindowLong(hWndGrid, GWL_STYLE, dwStyles | WS_CLIPSIBLINGS);
	
	_chdir ( "c:\\database" );
	if ( ( data_file= d4open ( &code_base ,"user_db.dbf" ) )==NULL ) return ;
	
	 
	
	m_pCols = d4num_fields ( data_file ) + 1 ;
	
	m_pRows = d4reccount( data_file  ) +1;
	 
	for ( int i1 = 1 ; i1 < m_pCols ; i1 ++ ) {
		m_vbcont->SetNumProperty("ColWidth", 1200,i1);	
	}
	
	UpdateData ( FALSE ); 
	
	if (!m_bInitialized )
	{
		char buf [80];
		m_vbcont->SetNumProperty("Col", 0);
		for ( int nRow = 1 ; nRow <= d4reccount( data_file  ) ; nRow ++ ){
			wsprintf ( buf , "%d", nRow );
		    m_vbcont->SetNumProperty("Row", nRow);
			m_vbcont->SetStrProperty("Text", buf);
		}
	    m_vbcont->SetNumProperty("Row", 0);
		for (int nCol = 1; nCol <= d4num_fields ( data_file ) ; nCol++)
		{
			strcpy ( buf, f4name ( d4field_j( data_file, nCol )) );
			m_vbcont->SetNumProperty("Col", nCol);
			m_vbcont->SetStrProperty("Text", buf);
		}

	    m_vbcont->SetNumProperty("Row", 1);
		m_vbcont->SetNumProperty("Col", 1);      // force edit to reposition
		
	    nRow = 1;
	    for ( int rc = d4top ( data_file ) ; rc == r4success ; rc = d4skip ( data_file,1L )) {
			
			m_vbcont->SetNumProperty("Row", nRow);
			
			for (nCol = 1; nCol <= d4num_fields ( data_file ) ; nCol++)
			{
				m_vbcont->SetNumProperty("Col", nCol);
                FIELD4 *  field_ref;
                
                field_ref = d4field_j( data_file ,nCol);
                
                if ( f4type ( field_ref ) == 'C'){ 
                	strcpy ( buf, f4str ( field_ref ) );
				}
				else {
					wsprintf ( buf , "%d", f4int (field_ref  ) );
				}
				
				if ( nCol == 1  ) {
					for ( int i2 = 0; i2 < 15 ; i2 ++ ){
						if ( buf [i2] == ' ' ) {  buf[i2] = NULL;  break; }
						if ( buf [i2] == NULL ) break;
					}	
					pDoc->Dbname.AddTail (buf);
				}
				m_vbcont->SetStrProperty("Text", buf);
			}
		    nRow ++;
		}
		//////////////////////////////////
	}
    d4close( data_file );

} 

void CAaaView :: mydraw ()
{
	CSplitDoc*  pDoc = GetDocument ();
	
	char buf [80];
	
	m_pCols =  pDoc->sel->m_pTotbuf->colptr.ColCount1 + 1 ;
	
	m_pRows =  pDoc->sel->m_index +1  ;
	
	for ( int i1 = 1 ; i1 < m_pCols ; i1 ++ ) {
		m_vbcont->SetNumProperty("ColWidth", 1200,i1);	
	}
	
	UpdateData( FALSE );
	
	m_vbcont->SetNumProperty("Col", 0);
	

	for ( int nRow = 1 ; nRow <= m_pRows-1  ; nRow ++ ){
			
		wsprintf ( buf , "%d", nRow );
		m_vbcont->SetNumProperty("Row", nRow);
		m_vbcont->SetStrProperty("Text", buf);
	}
	    
	m_vbcont->SetNumProperty("Row", 0);
		
    for (int nCol = 1; nCol <= m_pCols-1  ; nCol++)
	{   
			strcpy ( buf , pDoc->sel->m_pTotbuf->colptr.ColList[nCol-1].ColName );
			m_vbcont->SetNumProperty("Col", nCol);
			m_vbcont->SetStrProperty("Text", buf);
	}

	m_vbcont->SetNumProperty("Row", 1);
	m_vbcont->SetNumProperty("Col", 1);      // force edit to reposition
	
	int pointer ;
	int m_index = 0;
	//int index   = 0;
	
	for (  nRow = 1 ; nRow <= m_pRows-1 ; nRow ++ ) {
			
			pointer = 2 * ( ( m_index) / 100 ) + 1 ;
	
			m_vbcont->SetNumProperty("Row", nRow);
			
			int index   = 0;
			for ( nCol = 1; nCol < m_pCols ; nCol++)
			{
				//if ( nCol ==1 )
				strcpy  ( buf ,  (char *)( (pDoc->sel->m_pMeminfo->ptr[pointer])+m_index*(pDoc->sel->m_length)+index )  );
				//else 
				  // strcpy  ( buf ,  (char *)((pDoc->sel->m_pMeminfo->ptr[pointer])+m_index*(pDoc->sel->m_length)+index ) ) ;
			
				m_vbcont->SetNumProperty("Col", nCol);
				m_vbcont->SetStrProperty("Text", buf);
			    
			    index += (pDoc->sel->m_len[nCol-1])  ;
			}
            
            m_index ++;
            
            if ( m_index  >= 99 ) m_index =( pDoc->sel->m_index ) % 100; 
    
    }
    
} 

void CAaaView::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CAaaView)
	DDX_VBControl(pDX, IDC_GRID1, m_vbcont);
	DDX_VBInt(pDX, IDC_GRID1, 24, m_pCols);
	DDX_VBInt(pDX, IDC_GRID1, 23, m_pRows);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CAaaView, CFormView)
	//{{AFX_MSG_MAP(CAaaView)
	ON_WM_CHAR()
	ON_VBXEVENT(VBN_DBLCLICK, IDC_GRID1, OnDblclickGrid1)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()



/////////////////////////////////////////////////////////////////////////////
// CAaaView diagnostics

#ifdef _DEBUG
void CAaaView::AssertValid() const
{
	CFormView::AssertValid();
}

void CAaaView::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CAaaView message handlers


void CAaaView::OnChar(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
	// TODO: Add your message handler code here and/or call default
	
	CSplitDoc*  pDoc = GetDocument ();
	
	m_pCols = pDoc->sel->m_pTotbuf->colptr.ColCount1;
	
	m_pRows = pDoc->sel->m_index ;
	
	UpdateData ( FALSE ); 
	
	CFormView :: OnInitialUpdate ();
	
	HWND hWndGrid = m_vbcont->GetSafeHwnd();
	DWORD dwStyles = ::GetWindowLong(hWndGrid, GWL_STYLE);
	::SetWindowLong(hWndGrid, GWL_STYLE, dwStyles | WS_CLIPSIBLINGS);
	
	
	if (!m_bInitialized )
	{
		char buf [80];
		m_vbcont->SetNumProperty("Col", 0);
		for ( int nRow = 1 ; nRow <= pDoc->sel->m_index ; nRow ++ ){
			wsprintf ( buf , "%d", nRow );
		    m_vbcont->SetNumProperty("Row", nRow);
			m_vbcont->SetStrProperty("Text", buf);
		}
	    m_vbcont->SetNumProperty("Row", 0);
		int i=0;
		
		for (int nCol = 1; nCol <= m_pCols ; nCol++)
		{   
		    int k=0;
			buf[k++] = pDoc->sel->m_ptr2[0][i] ;
			
			for ( int j = 0 ; pDoc->sel->m_ptr2[0][++i]!= '*' ; j ++ ){
			     buf[k++]=pDoc->sel->m_ptr2[0][i] ;
			}
			buf[k]=0;
			
			m_vbcont->SetNumProperty("Col", nCol);
			m_vbcont->SetStrProperty("Text", buf);
		}

	    /*m_vbcont->SetNumProperty("Row", 1);
		m_vbcont->SetNumProperty("Col", 1);      // force edit to reposition
		
	    nRow = 1;
	    for ( int rc = d4top ( data_file ) ; rc == r4success ; rc = d4skip ( data_file,1L )) {
			
			m_vbcont->SetNumProperty("Row", nRow);
			
			for (nCol = 1; nCol <= d4num_fields ( data_file ) ; nCol++)
			{
				m_vbcont->SetNumProperty("Col", nCol);
                FIELD4 *  field_ref;
                
                field_ref = d4field_j( data_file ,nCol);
                
                if ( f4type ( field_ref ) == 'C'){ 
                	strcpy ( buf, f4str ( field_ref ) );
				}
				else {
					wsprintf ( buf , "%d", f4int (field_ref  ) );
				}
				m_vbcont->SetStrProperty("Text", buf);
			}
		    nRow ++;
		}*/
		//////////////////////////////////
	}
	
	CFormView::OnChar(nChar, nRepCnt, nFlags);
}



void CAaaView::OnDblclickGrid1(UINT, int, CWnd* pW, LPVOID) 
{
	// TODO: Add your VBX event notification handler code here
    CSplitDoc*  pDoc = GetDocument (); 
    
    m_vbcont->GetNumProps ();
	CString  FileName = m_vbcont->GetStrProperty ( "Text" );		
    
    
    if ( FileName .Find ( ".bmp" ) < 0) return;  
	
	_chdir ( pDoc->database.directory );
	
	CString WndClass = AfxRegisterWndClass ( CS_DBLCLKS, 0, (HBRUSH)::GetStockObject(WHITE_BRUSH));
	
	char* buffer;
	int len = FileName.GetLength();
	buffer = new char[len+1];
	strncpy(buffer,(const char*)FileName,len+1);
	
	
	CGene * pWnd = new CGene(buffer) ;
	
	CRect  rect; 
	
	pWnd -> create ( NULL, WndClass, "bmp file",
	        WS_POPUP|WS_CAPTION|WS_BORDER|WS_SYSMENU|WS_THICKFRAME,//|WS_VSCROLL|WS_HSCROLL,
	        10 ,10 ,300, 300,
	        m_hWnd, NULL ); 
	
	delete buffer;
	pWnd -> ShowWindow ( SW_SHOWNORMAL );
}


int  CAaaView :: mydbdraw ()
{
	
	CODE4    code_base ;
	DATA4   * data_file  ;
	d4init ( & code_base );
	code_base.open_error = 0;
	code_base.safety = 0;
	
	CSplitDoc*  pDoc = GetDocument (); 
	
	//CFormView :: OnInitialUpdate ();
	
	//HWND hWndGrid = m_vbcont->GetSafeHwnd();
	//DWORD dwStyles = ::GetWindowLong(hWndGrid, GWL_STYLE);
	//::SetWindowLong(hWndGrid, GWL_STYLE, dwStyles | WS_CLIPSIBLINGS);
	
	_chdir ( "c:\\database" );
	
	if ( ( data_file= d4open ( &code_base ,"user_db.dbf" ) )==NULL ) return FALSE;
	
	m_pCols = d4num_fields ( data_file ) + 1 ;
	
	m_pRows = d4reccount( data_file  ) +1;
	 
	for ( int i1 = 1 ; i1 < m_pCols ; i1 ++ ) {
		m_vbcont->SetNumProperty("ColWidth", 1200,i1);	
	}
	
	UpdateData ( FALSE ); 
	
	//if (!m_bInitialized )
	//{
		char buf [80];
		m_vbcont->SetNumProperty("Col", 0);
		for ( int nRow = 1 ; nRow <= d4reccount( data_file  ) ; nRow ++ ){
			wsprintf ( buf , "%d", nRow );
		    m_vbcont->SetNumProperty("Row", nRow);
			m_vbcont->SetStrProperty("Text", buf);
		}
	    m_vbcont->SetNumProperty("Row", 0);
		for (int nCol = 1; nCol <= d4num_fields ( data_file ) ; nCol++)
		{
			strcpy ( buf, f4name ( d4field_j( data_file, nCol )) );
			m_vbcont->SetNumProperty("Col", nCol);
			m_vbcont->SetStrProperty("Text", buf);
		}

	    m_vbcont->SetNumProperty("Row", 1);
		m_vbcont->SetNumProperty("Col", 1);      // force edit to reposition
		
	    nRow = 1;
	    for ( int rc = d4top ( data_file ) ; rc == r4success ; rc = d4skip ( data_file,1L )) {
			
			m_vbcont->SetNumProperty("Row", nRow);
                
			for (nCol = 1; nCol < m_pCols ; nCol++)
			{
				m_vbcont->SetNumProperty("Col", nCol);
                FIELD4 *  field_ref;
                
                field_ref = d4field_j( data_file ,nCol);
                
                if ( f4type ( field_ref ) == 'C'){ 
                	strcpy ( buf, f4str ( field_ref ) );
				}
				else {
					wsprintf ( buf , "%d", f4int (field_ref  ) );
				}
				
				m_vbcont->SetStrProperty("Text", buf);
			}
		    nRow ++;
		}
		//////////////////////////////////
	//}
    d4close( data_file );
    return TRUE;
}

int CAaaView :: mytabledraw ()
{
	
	CODE4    code_base ;
	DATA4   * data_file  ;
	d4init ( & code_base );
	code_base.open_error = 0;
	code_base.safety = 0;
	
	CSplitDoc*  pDoc = GetDocument (); 
	
	_chdir ( pDoc->database.directory );
	
	if ( ( data_file= d4open ( &code_base ,pDoc->database.m_File01Name ) )==NULL ) return FALSE;
	int colnum=0 ;
	
	for ( int rc = d4top ( data_file ) ; rc == r4success ; rc = d4skip ( data_file,1L ) ){
		if ( colnum < f4int ( d4field_j ( data_file,2 ) ) ) colnum = f4int ( d4field_j ( data_file,2 ) ); 	
	}
	
	
	m_pCols = colnum+3;
	
	m_pRows = d4reccount( data_file  ) +1;
	 
	for ( int i1 = 1 ; i1 < m_pCols ; i1 ++ ) {
		m_vbcont->SetNumProperty("ColWidth", 1200,i1);	
	}
	
	UpdateData ( FALSE ); 
	
	char buf [30];
	
	m_vbcont->SetNumProperty("Col", 0);
	for ( int nRow = 1 ; nRow <= d4reccount( data_file  ) ; nRow ++ ){
			wsprintf ( buf , "%d", nRow );
		    m_vbcont->SetNumProperty("Row", nRow);
			m_vbcont->SetStrProperty("Text", buf);
	}
	    
	m_vbcont->SetNumProperty("Row", 0);
	
	for (int nCol = 1; nCol < m_pCols ; nCol++)
	{
			strcpy ( buf, f4name ( d4field_j( data_file, nCol )) );
			m_vbcont->SetNumProperty("Col", nCol);
			m_vbcont->SetStrProperty("Text", buf);
	}

	    m_vbcont->SetNumProperty("Row", 1);
		m_vbcont->SetNumProperty("Col", 1);      // force edit to reposition
		
	    nRow = 1;
	    for (  rc = d4top ( data_file ) ; rc == r4success ; rc = d4skip ( data_file,1L )) {
			
			m_vbcont->SetNumProperty("Row", nRow);
			
			for ( nCol = 1; nCol < m_pCols  ; nCol++ )
			{
				m_vbcont->SetNumProperty("Col", nCol);
                FIELD4 *  field_ref;
                
                field_ref = d4field_j( data_file ,nCol);
                
                if ( f4type ( field_ref ) == 'C'){ 
                	strcpy ( buf, f4str ( field_ref ) );
				}
				else {
					wsprintf ( buf , "%d", f4int (field_ref  ) );
				}
				
				m_vbcont->SetStrProperty("Text", buf);
			    buf[0] = NULL;
			}
		    nRow ++;
		}
		//////////////////////////////////
    d4close( data_file );
    return TRUE;
} 

int CAaaView :: myfielddraw ()
{
	CODE4    code_base ;
	DATA4   * data_file  ;
	d4init ( & code_base );
	code_base.open_error = 0;
	code_base.safety = 0;
	char buf [80];
	
	CSplitDoc*  pDoc = GetDocument (); 
	
	_chdir ( pDoc->database.directory );
	
	if ( ( data_file= d4open ( &code_base ,pDoc->database.m_TableFileName ) )==NULL ) return FALSE;
	
	m_pCols = 4 ;
	
	m_pRows = d4num_fields ( data_file )  ;
	 
	for ( int i1 = 1 ; i1 < m_pCols ; i1 ++ ) {
		m_vbcont->SetNumProperty("ColWidth", 1200,i1);	
	}
	
	UpdateData ( FALSE ); 
	
	m_vbcont->SetNumProperty("Row", 0);
	
	strcpy ( buf , "fieldname" );
    m_vbcont->SetNumProperty("Col", 1);
    m_vbcont->SetStrProperty("Text", buf);
	
    strcpy  ( buf ,  "type" );
    m_vbcont->SetNumProperty("Col", 2);
	m_vbcont->SetStrProperty("Text", buf);
	
	strcpy ( buf , "length" );
    m_vbcont->SetNumProperty("Col", 3);
	m_vbcont->SetStrProperty("Text", buf);
	
	m_vbcont->SetNumProperty("Col", 0);
	
	for (int nRow = 1; nRow < m_pRows ; nRow++)
	{
			wsprintf ( buf , "%d", nRow );
		    m_vbcont->SetNumProperty("Row", nRow);
			m_vbcont->SetStrProperty("Text", buf);
	}

	m_vbcont->SetNumProperty("Row", 1);
    m_vbcont->SetNumProperty("Col", 1);      // force edit to reposition
	
	for (  nRow = 1; nRow < m_pRows ; nRow++)
	{
			m_vbcont->SetNumProperty("Row", nRow);
			
			strcpy ( buf,  f4name ( d4field_j( data_file, nRow )) );
			m_vbcont->SetNumProperty("Col", 1);
			m_vbcont->SetStrProperty("Text", buf);
	        
	        if ( f4type ( d4field_j( data_file, nRow )) == 'C' ) strcpy ( buf,  "char" );
			else  strcpy ( buf, "numeric" );
			m_vbcont->SetNumProperty("Col", 2);
			m_vbcont->SetStrProperty("Text", buf);
	        
	        wsprintf ( buf , "%d",  f4len ( d4field_j( data_file, nRow )) );
			m_vbcont->SetNumProperty("Col", 3);
			m_vbcont->SetStrProperty("Text", buf);
	
	}
	
	d4close ( data_file );
	
	return TRUE;
}