// netmadoc.cpp : implementation of the CNetmagicDoc class
//

#include "stdafx.h"
#include "netmagic.h"

#include "netmadoc.h"
#include "pics32.h"
#include "anchor.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CNetmagicDoc

IMPLEMENT_DYNCREATE(CNetmagicDoc, CDocument)

BEGIN_MESSAGE_MAP(CNetmagicDoc, CDocument)
	//{{AFX_MSG_MAP(CNetmagicDoc)
		// NOTE - the ClassWizard will add and remove mapping macros here.
		//    DO NOT EDIT what you see in these blocks of generated code!
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CNetmagicDoc construction/destruction

CNetmagicDoc::CNetmagicDoc()
{
	display = NULL ;							   
	graphicslist = NULL ;
	anchorlist = NULL ;
	pStatus = NULL ;
	urllist = NULL ;
	list = NULL ;
	control = NULL ;
	connected = FALSE;
	using = 0 ;
}

CNetmagicDoc::~CNetmagicDoc()
{

	if ( display != NULL )
		Deletelist(display);
	if ( graphicslist != NULL )
		Deletelist(graphicslist);
	if ( anchorlist != NULL )
		Deletelist(anchorlist);
	if ( urllist != NULL )
		Deletelist(urllist);
	if ( list != NULL )
		Deletelist(list);
	if ( control != NULL )
		Deletelist(control);
}
void CNetmagicDoc::Deletelist(CObList *list)
{
	int i = list->GetCount(); // 파싱 해서 달려 있는 것의 갯수 
	POSITION position ;
	CObject  *ele;
	
	for (int j = 0 ; j < i ; j ++ )
	{
		position = list->FindIndex(j);
		ele = list->GetAt(position);
		delete ele ;	 // 다시 장소를 열니까 있는 것 싹 지우기 
	}
	list->RemoveAll();
	delete list;
	list = NULL ;
}


BOOL CNetmagicDoc::OnNewDocument()
{
	if (!CDocument::OnNewDocument())
		return FALSE;

	// TODO: add reinitialization code here
	// (SDI documents will reuse this document)

	return TRUE;
}

/////////////////////////////////////////////////////////////////////////////
// CNetmagicDoc serialization

void CNetmagicDoc::Serialize(CArchive& ar)
{
	CString temp;
	CString count ;
	if (ar.IsStoring())
	{
		// TODO: add storing code here
		count = bookmark.GetSize();
		ar << count;
		for ( int i = 0 ; i < count ; i ++ )
		{
			ar << bookmark.GetAt(i);
		}
	}
	else
	{
		// TODO: add loading code here
		ar >> count;
		for (  int i = 0 ; i < atoi(count) ; i ++ )
		{
			ar >> temp;
			bookmark.Add(temp);
		} 
	}
}

/////////////////////////////////////////////////////////////////////////////
// CNetmagicDoc diagnostics

#ifdef _DEBUG
void CNetmagicDoc::AssertValid() const
{
	CDocument::AssertValid();
}

void CNetmagicDoc::Dump(CDumpContext& dc) const
{
	CDocument::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CNetmagicDoc commands


