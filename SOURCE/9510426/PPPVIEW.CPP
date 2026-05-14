// pppview.cpp : implementation file
//

#include "stdafx.h"
#include "split.h"
#include "pppview.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPppView

IMPLEMENT_DYNCREATE(CPppView, CView)

CPppView::CPppView()
{
}

CPppView::~CPppView()
{
}


BEGIN_MESSAGE_MAP(CPppView, CView)
	//{{AFX_MSG_MAP(CPppView)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CPppView drawing

void CPppView::OnDraw(CDC* pDC)
{
	CDocument* pDoc = GetDocument();
	// TODO: add draw code here
}

/////////////////////////////////////////////////////////////////////////////
// CPppView diagnostics

#ifdef _DEBUG
void CPppView::AssertValid() const
{
	CView::AssertValid();
}

void CPppView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CPppView message handlers
 
