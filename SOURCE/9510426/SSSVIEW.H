// sssview.h : header file
//

/////////////////////////////////////////////////////////////////////////////


// CSssView view

//////////////////////////////////


//#include "code.h"
//#include "c:\codebase\source\d4all.h"


/////////////////////////////////

/*typedef struct 
	{
		
		char far * FieldName;
		int  Attribute;  
		int  Length;
		int  Blank;

	}FLAG_INFO  ;
typedef struct
	{
		char far * tag_name;
		char far * field_name;
		char *  blank1;
		int  blank2;
		int  blank3;
	}TAG_INFO ;

typedef  struct
	{
		char        TableName[8];
		int         ColCnt;
		char        Col[3][9] ;
    
    }TAB_INFO;

typedef struct 
   {
		char  andor ;
		char  condstr[20] ;
   
   }UPDATE_INFO;    */


class CSssView : public CScrollView 
{
protected:
	CSssView();			// protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CSssView);

// Attributes
public:
   
   CSplitDoc *   GetDocument()    
   {
		ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CSplitDoc)));
		return (CSplitDoc*)m_pDocument;
   }   
   CPoint caret_location ;
   CPoint origin_location ;
   CSize  string_size ;
   CString string; 
   int i ;

   CString m_sql_string ;
// Operations
public:
   //int parse ( CString);
   //int  match  ( CString, CString ); 
// Overrides

public:  //ABOUT CODEBASE//////////
    void  sqlcommand ();
    void  Run();
    //Codebase database ;
protected:
	virtual	void OnDraw(CDC* pDC);		// overridden to draw this view
	virtual	void OnInitialUpdate();		// first time after construct

// Implementation
protected:
	virtual ~CSssView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

	// Generated message map functions
	//{{AFX_MSG(CSssView)
	afx_msg void OnChar(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnInformationDatabase();
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnKillFocus(CWnd* pNewWnd);
	afx_msg void OnSetFocus(CWnd* pOldWnd);
	afx_msg void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

