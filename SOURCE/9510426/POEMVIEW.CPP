// poemview.cpp : implementation file
//

#include "stdafx.h"
#include "split.h"
#include "poemview.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPoemView

IMPLEMENT_DYNCREATE(CPoemView, CView)

CPoemView::CPoemView()
{
}

CPoemView::~CPoemView()
{
}


BEGIN_MESSAGE_MAP(CPoemView, CView)
	//{{AFX_MSG_MAP(CPoemView)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CPoemView drawing

void CPoemView::OnDraw(CDC* pDC)
{
	CDocument* pDoc = GetDocument();
	// TODO: add draw code here
}

/////////////////////////////////////////////////////////////////////////////
// CPoemView diagnostics

#ifdef _DEBUG
void CPoemView::AssertValid() const
{
	CView::AssertValid();
}

void CPoemView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CPoemView message handlers
 
