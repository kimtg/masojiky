// wqlview.cpp : implementation file
//

#include "stdafx.h"
#include "split.h"
#include "wqlview.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CWqlView

IMPLEMENT_DYNCREATE(CWqlView, CScrollView)

CWqlView::CWqlView()
{
}

CWqlView::~CWqlView()
{
}


BEGIN_MESSAGE_MAP(CWqlView, CScrollView)
	//{{AFX_MSG_MAP(CWqlView)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CWqlView drawing

void CWqlView::OnInitialUpdate()
{
	CScrollView::OnInitialUpdate();

	CSize sizeTotal;
	// TODO: calculate the total size of this view
	sizeTotal.cx = sizeTotal.cy = 100;
	SetScrollSizes(MM_TEXT, sizeTotal);
}

void CWqlView::OnDraw(CDC* pDC)
{
	CDocument* pDoc = GetDocument();
	// TODO: add draw code here
}

/////////////////////////////////////////////////////////////////////////////
// CWqlView diagnostics

#ifdef _DEBUG
void CWqlView::AssertValid() const
{
	CScrollView::AssertValid();
}

void CWqlView::Dump(CDumpContext& dc) const
{
	CScrollView::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CWqlView message handlers

