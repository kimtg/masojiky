// dispview.cpp : implementation file
//

#include "stdafx.h"
#include "split.h"

#include "splitdoc.h"
#include "dispview.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// dispview

IMPLEMENT_DYNCREATE(dispview, CView)

dispview::dispview()
{
}

dispview::~dispview()
{
}


BEGIN_MESSAGE_MAP(dispview, CView)
	//{{AFX_MSG_MAP(dispview)
	ON_WM_CHAR()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// dispview drawing

void dispview::OnDraw(CDC* pDC)
{
	CSplitDoc* pDoc = GetDocument();
	// TODO: add draw code here
}

/////////////////////////////////////////////////////////////////////////////
// dispview diagnostics

#ifdef _DEBUG
void dispview::AssertValid() const
{
	CView::AssertValid();
}

void dispview::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// dispview message handlers
 
/////////////////////////////////////////////////////////////////////////////
// CDispView

IMPLEMENT_DYNCREATE(CDispView, CView)

CDispView::CDispView()
{
}

CDispView::~CDispView()
{
}


BEGIN_MESSAGE_MAP(CDispView, CView)
	//{{AFX_MSG_MAP(CDispView)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CDispView drawing

void CDispView::OnDraw(CDC* pDC)
{
	//CSplitDoc* pDoc = GetDocument();
	// TODO: add draw code here
}

/////////////////////////////////////////////////////////////////////////////
// CDispView diagnostics

#ifdef _DEBUG
void CDispView::AssertValid() const
{
	CView::AssertValid();
}

void CDispView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

/*CSplitDoc* CDispView::GetDocument() // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CSplitDoc)));
	return (CSplitDoc*)m_pDocument;
}*/


#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CDispView message handlers
 

void dispview::OnChar(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
	// TODO: Add your message handler code here and/or call default
	
	CSplitDoc*  pDoc = GetDocument ();
	
	ASSERT_VALID ( pDoc  );
	
	CClientDC dc ( this );
	
	if ( nChar == VK_RETURN ){
		   
		   if ( !pDoc->sql_string.Compare ( "create" )){
		   		dc.TextOut ( 20,20, "ok......", 10 );
		   }
	}
	CView::OnChar(nChar, nRepCnt, nFlags);
}
