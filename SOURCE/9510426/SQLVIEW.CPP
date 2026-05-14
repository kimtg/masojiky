// sqlview.cpp : implementation file
//

#include "stdafx.h"
#include "split.h"
#include "d4all.h"

#include "header.h"
#include "code.h"
#include "sel.h"
#include "splitdoc.h"

#include "sqlview.h"

#include "dbasedlg.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CSqlView

IMPLEMENT_DYNCREATE(CSqlView, CScrollView)

CSqlView::CSqlView()
{
	origin_location.x = 0;
    origin_location.y = 0;
    
    i = 0;

}

CSqlView::~CSqlView()
{
}


BEGIN_MESSAGE_MAP(CSqlView, CScrollView)
	//{{AFX_MSG_MAP(CSqlView)
	ON_WM_CHAR()
	ON_WM_CREATE()
	ON_WM_KEYDOWN()
	ON_WM_SIZE()
	ON_WM_SETFOCUS()
	ON_WM_KILLFOCUS()
	ON_COMMAND(ID_INFORMATION_DATABASE, OnInformationDatabase)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CSqlView drawing

void CSqlView::OnInitialUpdate()
{
	CScrollView::OnInitialUpdate();

	CSize sizeTotal;
	// TODO: calculate the total size of this view
	sizeTotal.cx = sizeTotal.cy = 100;
	SetScrollSizes(MM_TEXT, sizeTotal);
}

void CSqlView::OnDraw(CDC* pDC)
{
	CSplitDoc * pDoc = GetDocument();
	// TODO: add draw code here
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
// CSqlView diagnostics

#ifdef _DEBUG
void CSqlView::AssertValid() const
{
	CScrollView::AssertValid();
}

void CSqlView::Dump(CDumpContext& dc) const
{
	CScrollView::Dump(dc);
}

CSplitDoc* CSplitView::GetDocument() // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CSplitDoc)));
	return (CSplitDoc*)m_pDocument;
}


#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CSqlView message handlers


void CSqlView::OnChar(UINT nChar, UINT nRepCnt, UINT nFlags) 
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
	
	
	
	CScrollView::OnChar(nChar, nRepCnt, nFlags);
}

int CSqlView::OnCreate(LPCREATESTRUCT lpCreateStruct) 
{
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

void CSqlView::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags) 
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
    
    
	CScrollView::OnKeyDown(nChar, nRepCnt, nFlags);
}

void CSqlView::OnSize(UINT nType, int cx, int cy) 
{
	CScrollView::OnSize(nType, cx, cy);
	
	// TODO: Add your message handler code here
	
	RECT rect;
	rect.right = cx;
	rect.left  = cy;
	
	UpdateWindow () ;
	
	
}

void CSqlView::OnSetFocus(CWnd* pOldWnd) 
{
	CScrollView::OnSetFocus(pOldWnd);
	
	// TODO: Add your message handler code here
	TEXTMETRIC tm ;
	
	CClientDC dc ( this ) ;
    
	dc.GetTextMetrics ( &tm ) ;
	
	CreateSolidCaret( tm.tmAveCharWidth/8, tm.tmHeight);
	SetCaretPos (caret_location );
    ShowCaret ();
	
	
}

void CSqlView::OnKillFocus(CWnd* pNewWnd) 
{
	CScrollView::OnKillFocus(pNewWnd);
	
	HideCaret ();
	DestroyCaret();
	// TODO: Add your message handler code here
	
}

void CSqlView::OnInformationDatabase() 
{
	// TODO: Add your command handler code here
	
}
