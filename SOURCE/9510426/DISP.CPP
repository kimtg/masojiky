// disp.cpp : implementation file
//

#include "stdafx.h"
#include "split.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// disp

IMPLEMENT_DYNCREATE(disp, CView)

disp::disp()
{
}

disp::~disp()
{
}


BEGIN_MESSAGE_MAP(disp, CView)
	//{{AFX_MSG_MAP(disp)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// disp drawing

void disp::OnDraw(CDC* pDC)
{
	CDocument* pDoc = GetDocument();
	// TODO: add draw code here
}

/////////////////////////////////////////////////////////////////////////////
// disp diagnostics

#ifdef _DEBUG
void disp::AssertValid() const
{
	CView::AssertValid();
}

void disp::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// disp message handlers
 
