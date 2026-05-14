// splitdoc.h : interface of the CSplitDoc class
//
/////////////////////////////////////////////////////////////////////////////


class CSelect;

class CSplitDoc : public CDocument
{
protected: // create from serialization only
	CSplitDoc();
	DECLARE_DYNCREATE(CSplitDoc)
    CSize m_sizeDoc;

// Attributes
public:

   CStringList  data_string ;
   
   CString       sql_string ;
   
   
   Codebase database ;
   CSelect* sel;
   
   CStringList Dbname;
   CStringList Tablename ;
   
   CString      OpenDbName;
   
public:
   CSize GetDocSize () { return m_sizeDoc ; }
   
   
// Operations        
public:
   
   TAB_INFO * tab_info ;
   FLAG_INFO * flag_info;
   TAG_INFO * tag_info ;
   UPDATE_INFO * update_info;
   char far * fieldname_buf ;
   char far * field_string ;
   
   
   
// Implementation
public:
	virtual ~CSplitDoc();
	virtual void Serialize(CArchive& ar);   // overridden for document i/o
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:
	virtual BOOL OnNewDocument();

// Generated message map functions
protected:
	//{{AFX_MSG(CSplitDoc)
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////
