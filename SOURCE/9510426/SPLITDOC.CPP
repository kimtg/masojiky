// splitdoc.cpp : implementation of the CSplitDoc class
//

#include "stdafx.h"
#include "split.h"

#include "d4all.h"

#include "header.h"
#include "code.h"
#include "sel.h"
#include "splitdoc.h"

#include <windowsx.h>

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CSplitDoc

IMPLEMENT_DYNCREATE(CSplitDoc, CDocument)

BEGIN_MESSAGE_MAP(CSplitDoc, CDocument)
	//{{AFX_MSG_MAP(CSplitDoc)
		// NOTE - the ClassWizard will add and remove mapping macros here.
		//    DO NOT EDIT what you see in these blocks of generated code!
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CSplitDoc construction/destruction

CSplitDoc::CSplitDoc()
{
	// TODO: add one-time construction code here
    tab_info  = ( TAB_INFO  * ) GlobalAllocPtr ( GMEM_MOVEABLE, sizeof ( TAB_INFO ) );
    flag_info = ( FLAG_INFO * ) GlobalAllocPtr ( GMEM_MOVEABLE, sizeof ( FLAG_INFO ) * 109 );
	tag_info  = ( TAG_INFO  * ) GlobalAllocPtr ( GMEM_MOVEABLE, sizeof ( TAG_INFO  ) * 109 ) ;
	fieldname_buf = ( char __far * ) GlobalAllocPtr ( GMEM_MOVEABLE, 99L );
	field_string  = ( char __far * ) GlobalAllocPtr ( GMEM_MOVEABLE, 109*30L);
	update_info = ( UPDATE_INFO  * ) GlobalAllocPtr ( GMEM_MOVEABLE, sizeof ( UPDATE_INFO )*6 );
   
	sel = new CSelect(this);
	m_sizeDoc = CSize (100,1000 );
}

CSplitDoc::~CSplitDoc()
{
	GlobalFreePtr ( tab_info  );
    GlobalFreePtr ( flag_info );   
	GlobalFreePtr ( tag_info );   
    GlobalFreePtr ( fieldname_buf );
	GlobalFreePtr ( field_string );                      
	GlobalFreePtr ( update_info );                      
	
	delete sel;	
}

BOOL CSplitDoc::OnNewDocument()
{
	if (!CDocument::OnNewDocument())
		return FALSE;

	// TODO: add reinitialization code here
	// (SDI documents will reuse this document)

	return TRUE;
}

/////////////////////////////////////////////////////////////////////////////
// CSplitDoc serialization

void CSplitDoc::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{
		// TODO: add storing code here
	    //ar << line_number ;
	    //for ( int loop_index =0; loop_index < line_number ; loop_index ++ ){
	    //	ar << data_string [loop_index];
	    //}
	}
	else
	{
		//ar >> line_number ;
		//for ( int loop_index = 0; loop_index < line_number ; loop_index ++ ){
		//    ar >> data_string [loop_index];
		//}
		// TODO: add loading code here
	}
}

/////////////////////////////////////////////////////////////////////////////
// CSplitDoc diagnostics

#ifdef _DEBUG
void CSplitDoc::AssertValid() const
{
	CDocument::AssertValid();
}

void CSplitDoc::Dump(CDumpContext& dc) const
{
	CDocument::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CSplitDoc commands
