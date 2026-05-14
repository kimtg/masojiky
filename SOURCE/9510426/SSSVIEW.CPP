// sssview.cpp : implementation file
//


#include "stdafx.h"
#include "split.h"

#include "d4all.h"

#include "header.h"
#include "code.h"
#include "sel.h"

#include "splitdoc.h"

#include "sssview.h"

#include "aaaview.h"

#include "parse.h"

#include "dbasedlg.h"

#include < windowsx.h >


#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif


/////////////////////////////////////////////////////////////////////////////
// CSssView

IMPLEMENT_DYNCREATE(CSssView, CScrollView)



CSssView::CSssView()
{
	//origin_location.x = 0;
    //origin_location.y = 0;
    caret_location.x= 0;
    caret_location.y= 0;
    string = "sql>";
    i = 0;
}

CSssView::~CSssView()
{
}


BEGIN_MESSAGE_MAP(CSssView, CScrollView)
	//{{AFX_MSG_MAP(CSssView)
	ON_WM_CHAR()
	ON_COMMAND(ID_INFORMATION_DATABASE, OnInformationDatabase)
	ON_WM_CREATE()
	ON_WM_KEYDOWN()
	ON_WM_SIZE()
	ON_WM_KILLFOCUS()
	ON_WM_SETFOCUS()
	ON_WM_VSCROLL()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CSssView drawing

void CSssView::OnInitialUpdate()
{
	CScrollView::OnInitialUpdate();

	CSize sizeTotal;
	// TODO: calculate the total size of this view
	sizeTotal.cx = sizeTotal.cy = 100;
	
	SetScrollSizes(MM_TEXT, GetDocument()->GetDocSize ());
    
    CString prompt= "sql>";
    CClientDC dc(this);
    dc.TextOut ( 0, 0, prompt); 
    
    string_size = dc.GetTextExtent ( string, string.GetLength () );
    caret_location.x = origin_location.x + string_size.cx;
    
    SetCaretPos ( caret_location );
    ShowCaret ();
}

void CSssView::OnDraw(CDC* pDC)
{
	CSplitDoc* pDoc = GetDocument();
	
	HideCaret () ;
    
    TEXTMETRIC tm ;
    
    pDC-> GetTextMetrics (&tm ) ;  //
    
    int yval = 0 ;
    
    int loop_index ;
    
    POSITION ps;
	
	CString String ;
	///
	CStringList na;
//	char* buffer;
	
//	na.RemoveAll();
//	na.AddHead("jdfjdjdj$fkdfjfj");
	
//	ps = na.GetHeadPosition();
//	buffer = strtok((char*)na.GetAt(ps).GetBuffer(na.GetAt(ps).GetLength()),"$");
	
	for ( ps = pDoc->data_string.GetHeadPosition (); ps != NULL ;)	{ 
	     
	     String = ( CString ) ( pDoc->data_string.GetNext (ps)) ;
	     int value =  ( pDC -> TextOut ( 1, yval, String )); //,  String.GetLength () ) ); 
         yval += tm.tmHeight;
//         pDC->TextOut(0,5,buffer);
	} 
    if ( ! string.IsEmpty() ) pDC -> TextOut ( 0, yval, string );//, string.GetLength () );
    //caret_location.y = yval;
    SetCaretPos ( caret_location );
    ShowCaret ();
}

/////////////////////////////////////////////////////////////////////////////
// CSssView diagnostics

#ifdef _DEBUG
void CSssView::AssertValid() const
{
	CScrollView::AssertValid();
}

void CSssView::Dump(CDumpContext& dc) const
{
	CScrollView::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CSssView message handlers



void CSssView::OnChar(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
	// TODO: Add your message handler code here and/or call default
	int len;
	
	TEXTMETRIC tm ;
	
	CSplitDoc*  pDoc = GetDocument ();       
	
	ASSERT_VALID ( pDoc  );
	
	CClientDC dc ( this );
	
	OnPrepareDC (&dc);
	
	dc.GetTextMetrics ( &tm ) ;
    
    HideCaret ();
    
    CString prompt = "sql>";
    int  flag =0;
    
    switch(nChar)  {
    	 
    	 case VK_RETURN :           
    	           
    	           origin_location.x = caret_location.x = 0;
    	           caret_location.y /*= origin_location.y*/ += tm.tmHeight;
   				   
    	           //dc.TextOut ( 0, origin_location.y , prompt); 
   				   
   				   pDoc -> sql_string = &((( const char * ) string)[4]) ;
   				               
   				   pDoc -> data_string.AddTail ( ( char const *)string ) ; 
   				   
   				   string.Empty ();
   				   
   				   //string ="sql>";
   				   
   				   flag = 1;
   				   break;
     
     	 case VK_BACK :
    		       
    		       len = string.GetLength();
    		       
    		       if(len>=5)
    		       {
    		       		string.GetBufferSetLength(len-1);
    		       
    		       		/*dc.TextOut ( origin_location.x, origin_location.y, 
    		                    		string, 
            	                		string.GetLength () );
                          */
                        dc.TextOut ( 0, caret_location.y, 
    		                    		string, 
            	                		string.GetLength () );
                 
    		       		string_size = dc.GetTextExtent ( string, 
    		       		                                 string.GetLength () );
    		       		
    		       		dc.TextOut( string_size.cx, caret_location.y, "   ");
    
    		       		caret_location.x = origin_location.x + string_size.cx;
     			   }
     			   break;
     default:
    		       string  += nChar ;          
    		       //pDoc -> sql_string = pDoc -> data_string[line_number] ;  
    		       
    		       dc.TextOut ( 0, caret_location.y, 
    		                    string, 
            	                string.GetLength () );
                 
    		       //parse( pDoc -> sql_string )    ;
    		       
    		       
    		       string_size = dc.GetTextExtent ( string, 
    		                                        string.GetLength () );
    
    		       caret_location.x = origin_location.x + string_size.cx;
    			   
    			   break;
    }       
    
	if ( flag  ==  1 ){
		    
                   
		    CMystring statement ( pDoc->tab_info, pDoc->flag_info, pDoc->fieldname_buf, pDoc->tag_info, pDoc->field_string,pDoc->update_info);
	        
	        statement.parse ( pDoc->sql_string, pDoc );
			CView * pView ;
			
			switch ( statement.m_codenum ) {
				
				case DATABASE :   if ( !pDoc->database.opendb   (statement.db_name) ){string = "....codebase error" ; break; }
				                  string = "...open db success" ;
				                  break;
				
				case CREATEDB :   if ( !pDoc->database.createdb (statement.db_name)){string = "....codebase error" ; break; }
			                      string = "...create db success" ;
			                      pDoc->Dbname.AddTail ( (const char far * )&(statement.db_name) );
			                      break;
			    
			    case CREATETB :   if ( !pDoc->database.createtb (statement.m_tab_info, statement.m_flag_info, statement.m_tag_info) ){string = "....codebase error" ; break; }
			                      string =  "...create table success" ;
			                      break;
			    
			    case INSERT   :   if ( !pDoc->database.insert (statement.m_tab_info, statement.m_fieldname_buf, statement.m_field_string ) ) {string = "....codebase error" ; break; }
			                      string = "...insert  success"  ;
			                      break;
			    
			    case DROPDB   :   if ( !pDoc->database.dropdb   ( statement.db_name ) ){string = "....codebase error" ; break; }
			                      
			                      string = "...dropdb  success" ;
			                      
			                      POSITION ps ;
			                      if (  ( ps = pDoc->Dbname.Find ( statement.db_name ))== NULL  ) break; 
			                      pDoc->Dbname.RemoveAt (ps) ;
			                      
			                      break;
			    
			    case DROPTB   :   if ( !pDoc->database.droptb   ( statement.m_tab_info) ) {string = "....codebase error" ; break; } 
			                      string = "...droptb  success" ;
			                      break;
			    
			    case UPDATE   :   if (! pDoc->database.update   (statement.m_tab_info, statement.m_fieldname_buf, statement.m_update_info)) {string = "....codebase error" ; break; } 
			                      string = "...update  success" ;
			                      break;
			    
			    case DELETE   :   if ( !pDoc->database.delrecord   (statement.m_tab_info, statement.m_fieldname_buf, statement.m_update_info)){string = "....codebase error" ; break; } 
			                      string = "...delete  success" ;
			                      break;
			    
			    
			    case SELECT   :   
			                      if ( ! pDoc->sel->Run (  statement.pTotbuf ) ){string = "....codebase error" ; break; }
			                      string =  "...select  success" ;
			                      //////////
			                      ps = pDoc->GetFirstViewPosition ();
			                      //CView * pView ;//= pDoc->GetNextView(ps);
			                      do {
			                      	   pView = pDoc->GetNextView(ps);
			                      } while (! pView -> IsKindOf (  RUNTIME_CLASS( CAaaView) ));
			                      
			                      ((CAaaView*)pView)->mydraw();
			                      
			                      /////////////////
			                      break;
			    case LISTDB:      ps = pDoc->GetFirstViewPosition ();
			                      //CView * pView ;//= pDoc->GetNextView(ps);
			                      do {
			                      	   pView = pDoc->GetNextView(ps);
			                      } while (! pView -> IsKindOf (  RUNTIME_CLASS( CAaaView) ));
			                      
			                      if ( ! ((CAaaView*)pView)->mydbdraw() ) {string = "....codebase error" ; break; }
			                      string = ".....listdb success";
			                      break;
			    case LISTTB:     ps = pDoc->GetFirstViewPosition ();
			                      //CView * pView ;//= pDoc->GetNextView(ps);
			                      do {
			                      	   pView = pDoc->GetNextView(ps);
			                      } while (! pView -> IsKindOf (  RUNTIME_CLASS( CAaaView) ));
			                      
			                      if ( !((CAaaView*)pView)->mytabledraw() ){string = "....codebase error" ; break; }
			                      string = ".....listtable success";
			                      break;
			    case LISTFD:      if ( ! pDoc->database.listfield ( statement.m_tab_info)  ){string = "....codebase error" ; break; }
			                      ps = pDoc->GetFirstViewPosition ();
			                      //CView * pView ;//= pDoc->GetNextView(ps);
			                      do {
			                      	   pView = pDoc->GetNextView(ps);
			                      } while (! pView -> IsKindOf (  RUNTIME_CLASS( CAaaView) ));
			                      
			                      if ( !((CAaaView*)pView)->myfielddraw() ){string = "....codebase error" ; break; }
			                      string = ".....listfield success";
			                      break;
			    
			    case CLOSEDB :   if ( !pDoc->database.closedb () ){string = "....codebase error" ; break; } 
			                     string = "...close  success" ;
			                     break;
			    
			    
			    case ERRORCODE    :   
			                      string = "...error founded.." ;
			                      break;
			
			}
	    /*    dc.TextOut ( origin_location.x, origin_location.y, 
    		                    string , 
            	                string.GetLength () );*/
            
            dc.TextOut ( 0, caret_location.y, 
    		                    string , 
            	                string.GetLength () ); 
            
            caret_location.x = 0;
    	    caret_location.y  /*=origin_location.y */+= tm.tmHeight;
            
            pDoc->data_string.AddTail ( (const char far *)string );
            
            //dc.TextOut ( 0, origin_location.y , prompt);          
            dc.TextOut ( 0, caret_location.y , prompt);          
            
            origin_location.x = 0; 
            caret_location.x = 30;
            //caret_location.y = origin_location.y += tm.tmHeight;
            
            string.Empty ();   
	        string = "sql>";
	}
	
	
	SetCaretPos (caret_location );
    ShowCaret ();
	
	//pDoc->SetModifiedFlag ();
	CScrollView::OnChar(nChar, nRepCnt, nFlags);
}


void CSssView::OnInformationDatabase() 
{
	// TODO: Add your command handler code here
	m_sql_string.Empty ();
	
	CSplitDoc* pDoc = GetDocument ();
	
	CDbaseDlg dlg ( this );
	
	POSITION ps;
	for ( ps = pDoc->Dbname.GetHeadPosition (); ps != NULL ;)	{ 
		 dlg.DbName.AddTail ( pDoc->Dbname.GetNext (ps));
	     
	}
	dlg.DoModal();
    

}    
void CSssView::Run() 
{
    CSplitDoc* pDoc = GetDocument ();
    if ( m_sql_string.IsEmpty () ) return ;
    
    pDoc->sql_string = m_sql_string ;  
    
    sqlcommand ();
}

int CSssView::OnCreate(LPCREATESTRUCT lpCreateStruct) 
{
	int i = 1;
	if (CScrollView::OnCreate(lpCreateStruct) == -1)
		return -1;
	
	// TODO: Add your specialized creation code here
	TEXTMETRIC tm ;
	
	CClientDC dc ( this ) ;
    
	dc.GetTextMetrics ( &tm ) ;
	
	CreateSolidCaret ( tm.tmAveCharWidth/8, tm.tmHeight );
	caret_location.x = caret_location.y = 0;
	
	SetCaretPos (caret_location );
	ShowCaret ();
	
	return 0;
}

void CSssView::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
	// TODO: Add your message handler code here and/or call default
	TEXTMETRIC tm ;
    
    CSplitDoc* pDoc = GetDocument ();
    
    CClientDC dc ( this );
    
    dc.GetTextMetrics ( &tm ) ;
    
    
    switch ( nChar ) {
    
           case VK_LEFT :
                   
                   origin_location.x = caret_location.x = max ( caret_location.x - tm.tmAveCharWidth, 0);                   
                   //pDoc -> data_string.Empty ();
                   break;
                   
					
           case VK_RIGHT :
                   
                   origin_location.x = caret_location.x = min ( caret_location.x + tm.tmAveCharWidth, tm.tmAveCharWidth * 80) ;
                   //pDoc -> data_string.Empty ();
                   break;
                   
           case VK_UP :
                   
                   origin_location.y = caret_location.y = max ( caret_location.y - tm.tmHeight, 0) ;
                   origin_location.x = caret_location.x;
                   //pDoc -> data_string.Empty ();
                   break;
                   
           case VK_DOWN :
           
                   origin_location.y = caret_location.y += tm.tmHeight ;
                   origin_location.x = caret_location.x ;
                   //pDoc -> data_string.Empty ();
                   break;
              
           case VK_HOME :
           
                   origin_location.x = caret_location.x = 0;
                   //pDoc -> data_string.Empty ();
                   break;
                   
           case VK_END :
                   
                   origin_location.x = caret_location.x = origin_location.x + string_size.cx ;
                   break;
                   
    }       
    
    SetCaretPos (caret_location );
    ShowCaret ();
    
	CScrollView::OnKeyDown(nChar, nRepCnt, nFlags);
}

void CSssView::OnSize(UINT nType, int cx, int cy) 
{
	CScrollView::OnSize(nType, cx, cy);
	
	RECT rect;
	rect.right = cx;
	rect.left  = cy;
	
	UpdateWindow () ;
	
	// TODO: Add your message handler code here
	
}

void CSssView::OnKillFocus(CWnd* pNewWnd) 
{
	CScrollView::OnKillFocus(pNewWnd);
	
	HideCaret ();
	DestroyCaret();
	// TODO: Add your message handler code here
	
}

void CSssView::OnSetFocus(CWnd* pOldWnd) 
{
	CScrollView::OnSetFocus(pOldWnd);
	
	TEXTMETRIC tm ;
	
	CClientDC dc ( this ) ;
    
	dc.GetTextMetrics ( &tm ) ;
	
	CreateSolidCaret( tm.tmAveCharWidth/8, tm.tmHeight);
	SetCaretPos (caret_location );
    ShowCaret ();
	
	
	// TODO: Add your message handler code here
	
}

void CSssView::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
{
	// TODO: Add your message handler code here and/or call default
	TEXTMETRIC tm ;
	
	CClientDC dc ( this ) ;
	
	OnPrepareDC (&dc);  //append..
	
	dc.GetTextMetrics ( &tm ) ;
    CPoint  point = CScrollView::GetDeviceScrollPosition ();
    int nMap;
    SIZE sT, sP, sL;
    CScrollView :: GetDeviceScrollSizes (nMap, sT, sP, sL);
    /*switch ( nSBCode ) {
    	
    		case SB_LINEUP:     if ( point.y == 0 ) break; 
    							caret_location.y += sL.cy;
    		              		break;
    		case SB_LINEDOWN:  	caret_location.y -= sL.cy;
    						   	break;
    		case SB_PAGEUP:     if ( point.y == 0 ) break; 
    							caret_location.y += sP.cy;
    							break;
    		case SB_PAGEDOWN: 	caret_location.y -= sP.cy;
    							break;
    	    default : caret_location.y += sT.cy;
    }*/ 
	HideCaret ();
    SetCaretPos (caret_location );
    ShowCaret ();
	
	CScrollView::OnVScroll(nSBCode, nPos, pScrollBar);
}


void  CSssView :: sqlcommand ()
{
    CSplitDoc*  pDoc = GetDocument ();    
	
	CMystring statement ( pDoc->tab_info, pDoc->flag_info, pDoc->fieldname_buf, pDoc->tag_info, pDoc->field_string,pDoc->update_info);
	        
	        statement.parse ( pDoc->sql_string, pDoc );
			CView * pView ;
			
			switch ( statement.m_codenum ) {
				
				case DATABASE :   if ( !pDoc->database.opendb   (statement.db_name) ){break; }
				                  //string = "...open db success" ;
				                  break;
				
				case CREATEDB :   if ( !pDoc->database.createdb (statement.db_name)){ break; }
			                      //string = "...create db success" ;
			                      pDoc->Dbname.AddTail ( (const char far * )&(statement.db_name) );
			                      break;
			    
			    case CREATETB :   if ( !pDoc->database.createtb (statement.m_tab_info, statement.m_flag_info, statement.m_tag_info) ){ break; }
			                      //string =  "...create table success" ;
			                      break;
			    
			    case INSERT   :   if ( !pDoc->database.insert (statement.m_tab_info, statement.m_fieldname_buf, statement.m_field_string ) ) { break; }
			                      //string = "...insert  success"  ;
			                      break;
			    
			    case DROPDB   :   if ( !pDoc->database.dropdb   ( statement.db_name ) ){ break; }
			                      
			                      //string = "...dropdb  success" ;
			                      
			                      POSITION ps ;
			                      if (  ( ps = pDoc->Dbname.Find ( statement.db_name ))== NULL  ) break; 
			                      pDoc->Dbname.RemoveAt (ps) ;
			                      
			                      break;
			    
			    case DROPTB   :   if ( !pDoc->database.droptb   ( statement.m_tab_info) ) { break; } 
			                      //string = "...droptb  success" ;
			                      break;
			    
			    case UPDATE   :   if (! pDoc->database.update   (statement.m_tab_info, statement.m_fieldname_buf, statement.m_update_info)) { break; } 
			                      //string = "...update  success" ;
			                      break;
			    
			    case DELETE   :   if ( !pDoc->database.delrecord   (statement.m_tab_info, statement.m_fieldname_buf, statement.m_update_info)){ break; } 
			                      //string = "...delete  success" ;
			                      break;
			    
			    
			    case SELECT   :   
			                      if ( ! pDoc->sel->Run (  statement.pTotbuf ) ){ break; }
			                      //string =  "...select  success" ;
			                      //////////
			                      ps = pDoc->GetFirstViewPosition ();
			                      //CView * pView ;//= pDoc->GetNextView(ps);
			                      do {
			                      	   pView = pDoc->GetNextView(ps);
			                      } while (! pView -> IsKindOf (  RUNTIME_CLASS( CAaaView) ));
			                      
			                      ((CAaaView*)pView)->mydraw();
			                      
			                      /////////////////
			                      break;
			    /*case LISTDB:      ps = pDoc->GetFirstViewPosition ();
			                      //CView * pView ;//= pDoc->GetNextView(ps);
			                      do {
			                      	   pView = pDoc->GetNextView(ps);
			                      } while (! pView -> IsKindOf (  RUNTIME_CLASS( CAaaView) ));
			                      
			                      if ( ! ((CAaaView*)pView)->mydbdraw() ) {string = "....codebase error" ; break; }
			                      string = ".....listdb success";
			                      break;
			    case LISTTB:     ps = pDoc->GetFirstViewPosition ();
			                      //CView * pView ;//= pDoc->GetNextView(ps);
			                      do {
			                      	   pView = pDoc->GetNextView(ps);
			                      } while (! pView -> IsKindOf (  RUNTIME_CLASS( CAaaView) ));
			                      
			                      if ( !((CAaaView*)pView)->mytabledraw() ){string = "....codebase error" ; break; }
			                      string = ".....listtable success";
			                      break;
			    case LISTFD:      if ( ! pDoc->database.listfield ( statement.m_tab_info)  ){string = "....codebase error" ; break; }
			                      ps = pDoc->GetFirstViewPosition ();
			                      //CView * pView ;//= pDoc->GetNextView(ps);
			                      do {
			                      	   pView = pDoc->GetNextView(ps);
			                      } while (! pView -> IsKindOf (  RUNTIME_CLASS( CAaaView) ));
			                      
			                      if ( !((CAaaView*)pView)->myfielddraw() ){string = "....codebase error" ; break; }
			                      string = ".....listfield success";
			                      break; */
			    
			    case CLOSEDB :   if ( !pDoc->database.closedb () ){ break; } 
			                     //string = "...close  success" ;
			                     break;
			    
			    
			    case ERRORCODE    :   
			                      //string = "...error founded.." ;
			                      break;
			
			}    
		return;	
}			