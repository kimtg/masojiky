// splitvw.cpp : implementation of the CSplitView class
//

#include "stdafx.h"
#include "split.h"

#include "d4all.h"

#include "header.h"
#include "code.h"
#include "sel.h"
#include "splitdoc.h"
#include "splitvw.h"

//#include "infodlg.h"
#include "dbasedlg.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CSplitView

IMPLEMENT_DYNCREATE(CSplitView, CView)

BEGIN_MESSAGE_MAP(CSplitView, CView)
	//{{AFX_MSG_MAP(CSplitView)
	ON_WM_CHAR()
	ON_WM_CREATE()
	ON_WM_KEYDOWN()
	ON_WM_SIZE()
	ON_WM_SETFOCUS()
	ON_WM_KILLFOCUS()
	ON_COMMAND(ID_INFORMATION_DATABASE, OnInformationDatabase)
	ON_COMMAND(ID_INFORMATION_TABLE, OnInformationTable)
	//}}AFX_MSG_MAP
	// Standard printing commands
	ON_COMMAND(ID_FILE_PRINT, CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, CView::OnFilePrintPreview)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CSplitView construction/destruction

CSplitView::CSplitView()
{
	// TODO: add construction code here
    origin_location.x = 0;
    origin_location.y = 0;
    
    i = 0;

    
}

CSplitView::~CSplitView()
{
}

/////////////////////////////////////////////////////////////////////////////
// CSplitView drawing

void CSplitView::OnDraw(CDC* pDC)
{
	CSplitDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	// TODO: add draw code for native data here
    HideCaret () ;
    
    pDC -> TextOut ( origin_location.x, origin_location.y, 
                     pDoc->data_string,
                     pDoc->data_string.GetLength () );
    
    CSize string_size = pDC-> GetTextExtent ( pDoc->data_string, pDoc->data_string.GetLength () );
    
    caret_location.x = origin_location.x + string_size.cx;
    
    SetCaretPos (caret_location );
    ShowCaret ();
    
    
    
}

/////////////////////////////////////////////////////////////////////////////
// CSplitView printing

BOOL CSplitView::OnPreparePrinting(CPrintInfo* pInfo)
{
	// default preparation
	return DoPreparePrinting(pInfo);
}

void CSplitView::OnBeginPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add extra initialization before printing
}

void CSplitView::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add cleanup after printing
}

/////////////////////////////////////////////////////////////////////////////
// CSplitView diagnostics

#ifdef _DEBUG
void CSplitView::AssertValid() const
{
	CView::AssertValid();
}

void CSplitView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

CSplitDoc* CSplitView::GetDocument() // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CSplitDoc)));
	return (CSplitDoc*)m_pDocument;
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CSplitView message handlers

void CSplitView::OnChar(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
	// TODO: Add your message handler code here and/or call default
	int len;
	TEXTMETRIC tm ;
	
	CSplitDoc* pDoc = GetDocument ();
    ASSERT_VALID ( pDoc );
    
    pDoc -> data_string += nChar ;
    
    CClientDC dc ( this );
    
    dc.GetTextMetrics ( &tm ) ;
    
    HideCaret ();
   //if(len <0);    
    switch(nChar)
    	{
    //if ( nChar == VK_RETURN ) {
    	case VK_RETURN :           
    	           origin_location.x = caret_location.x = 0;
    	           caret_location.y = origin_location.y += tm.tmHeight;
                   
                   //pDoc -> sql_string = pDoc -> data_string ;  
                   pDoc -> data_string.Empty ();
                   /*dc.TextOut ( 500, origin_location.y,
                   				 pDoc -> data_string, 
                   				 pDoc ->data_string.GetLength());
                   
                   
                   if ( ! pDoc -> sql_string.Compare ( "create" )  ) {
                        dc.TextOut ( origin_location.x, origin_location.y, "ok.......",10 );
                   }*/
   				break;
   //  }                       
     
     case VK_BACK :
    		       len = pDoc->data_string.GetLength();
    		       
    		       if(len>1)
    		       {
    		       	pDoc -> sql_string = pDoc -> data_string ;  
    		       	pDoc->data_string.Left(len-1);
    		       	pDoc->data_string.GetBufferSetLength(len-2);
    		       
    		       dc.TextOut ( origin_location.x, origin_location.y, 
    		                    pDoc->data_string, 
            	                pDoc->data_string.GetLength () );
                 
    		       parse( pDoc -> sql_string )    ;
    		       
    		       
    		       string_size = dc.GetTextExtent ( pDoc->data_string, pDoc->data_string.GetLength () );
    		       dc.TextOut(string_size.cx,origin_location.y,"  ");
    
    		       caret_location.x = origin_location.x + string_size.cx;
     			     }
     			break;
     default:
    		       pDoc -> sql_string = pDoc -> data_string ;  
    		       
    		       dc.TextOut ( origin_location.x, origin_location.y, 
    		                    pDoc->data_string, 
            	                pDoc->data_string.GetLength () );
                 
    		       parse( pDoc -> sql_string )    ;
    		       
    		       
    		       string_size = dc.GetTextExtent ( pDoc->data_string, pDoc->data_string.GetLength () );
    
    		       caret_location.x = origin_location.x + string_size.cx;
    			break;
    }       
    
    SetCaretPos (caret_location );
    ShowCaret ();
	
	
	CView::OnChar(nChar, nRepCnt, nFlags);
}

int CSplitView::OnCreate(LPCREATESTRUCT lpCreateStruct) 
{
	if (CView::OnCreate(lpCreateStruct) == -1)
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

void CSplitView::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
	// TODO: Add your message handler code here and/or call default
	TEXTMETRIC tm ;
    
    CSplitDoc* pDoc = GetDocument ();
    
    CClientDC dc ( this );
    
    dc.GetTextMetrics ( &tm ) ;
    
    
    switch ( nChar ) {
    
           case VK_LEFT :
                   
                   origin_location.x = caret_location.x = max ( caret_location.x - tm.tmAveCharWidth, 0);                   
                   pDoc -> data_string.Empty ();
                   break;
                   
					
           case VK_RIGHT :
                   
                   origin_location.x = caret_location.x = min ( caret_location.x + tm.tmAveCharWidth, tm.tmAveCharWidth * 80) ;
                   pDoc -> data_string.Empty ();
                   break;
                   
           case VK_UP :
                   
                   origin_location.y = caret_location.y = max ( caret_location.y - tm.tmHeight, 0) ;
                   origin_location.x = caret_location.x;
                   pDoc -> data_string.Empty ();
                   break;
                   
           case VK_DOWN :
           
                   origin_location.y = caret_location.y += tm.tmHeight ;
                   origin_location.x = caret_location.x ;
                   pDoc -> data_string.Empty ();
                   break;
           
           case VK_HOME :
           
                   origin_location.x = caret_location.x = 0;
                   pDoc -> data_string.Empty ();
                   break;
                   
           case VK_END :
                   
                   origin_location.x = caret_location.x = origin_location.x + string_size.cx ;
                   break;
                   
    }       
    
    SetCaretPos (caret_location );
    ShowCaret ();
    
    
	CView::OnKeyDown(nChar, nRepCnt, nFlags);
}

void CSplitView::OnSize(UINT nType, int cx, int cy) 
{
	CView::OnSize(nType, cx, cy);
	RECT rect;
	rect.right = cx;
	rect.left  = cy;
	
	UpdateWindow () ;
	
	// TODO: Add your message handler code here
	
}

void CSplitView :: parse ( CString sql_string )
{
        CClientDC dc ( this);
        //if ( ! sql_string.Compare ( "create" )  ) {
          //              dc.TextOut ( 20,20, "ok........",10 );
            //       }
    		       
} 


/*void CCheckView::PutLine(char *str,int n) 
{
	int i;
	
	for(i=0;i<n;i++)PutChar(str[i]);
	PutChar('\n');
}


void CCheckView::PutChar(UINT nChar) 
{
	int i;
	CClientDC dc(this);
	dc.SelectObject(GetStockObject(SYSTEM_FIXED_FONT));
	
	switch(nChar){
		case '\n':
			str[ptr][cnt]=0;
			cnt=0;
			if(++ptr==33)ptr=0;
			for(i=0;i<100;i++)str[ptr][i]=0;
			cury++;
			if(cury>=maxy-1){
				CWnd::ScrollWindow(0,-cyChar,&r1,&r1);
				cury--;
			}
			curx=0;
			break;
			
		default : // else 
			if(cnt<99)
			{
				str[ptr][cnt++]=nChar;
				dc.TextOut(cxChar*curx++ +1,cyChar*cury+1,(const char __far *)&nChar,1);
			} 
		break;
	}			
}  */

/*Codebase :: Codebase()
{

}

Codebase :: ~Codebase()
{
}


Database::Database()
{
}


Database::~Database()
{
}
*/
 
void CSplitView::OnSetFocus(CWnd* pOldWnd) 
{
	CView::OnSetFocus(pOldWnd);
	
	TEXTMETRIC tm ;
	
	CClientDC dc ( this ) ;
    
	dc.GetTextMetrics ( &tm ) ;
	
	CreateSolidCaret( tm.tmAveCharWidth/8, tm.tmHeight);
	SetCaretPos (caret_location );
    ShowCaret ();
	
	// TODO: Add your message handler code here
	
}

void CSplitView::OnKillFocus(CWnd* pNewWnd) 
{
	CView::OnKillFocus(pNewWnd);
	
	HideCaret ();
	DestroyCaret();
}

void CSplitView::OnInformationDatabase() 
{
	// TODO: Add your command handler code here
	CSplitDoc* pDoc = GetDocument ();
	
	CDbaseDlg dlg;
	
	POSITION ps;
	for ( ps = pDoc->Dbname.GetHeadPosition (); ps != NULL ;)	{ 
		 dlg.DbName.AddTail ( pDoc->Dbname.GetNext (ps));
	     
	}
	dlg.DoModal();
}

void CSplitView::OnInformationTable() 
{
	// TODO: Add your command handler code here
	
}
