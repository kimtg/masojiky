#ifndef _LSK_NETMADOC_H
#define _LSK_NETMADOC_H

#include "element.h"
// netmadoc.h : interface of the CNetmagicDoc class
//
/////////////////////////////////////////////////////////////////////////////

class CNetmagicDoc : public CDocument
{
protected: // create from serialization only
	CNetmagicDoc();
	DECLARE_DYNCREATE(CNetmagicDoc)

// Attributes
public:

// Operations
public:
CObList *display;
CObList *graphicslist;
CObList *anchorlist;
CObList *urllist;
CObList *list;
CObList *control;
CStatusBar * pStatus;

int  connected;
int  using;

public:
	void Deletelist(CObList *list);
	CStringArray bookmark;

//char *data_string;
//int  data_size;
// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CNetmagicDoc)
	public:
	virtual BOOL OnNewDocument();
	//}}AFX_VIRTUAL

// Implementation
public:					   
	virtual ~CNetmagicDoc();
	virtual void Serialize(CArchive& ar);   // overridden for document i/o
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Generated message map functions
protected:
	//{{AFX_MSG(CNetmagicDoc)
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////
#endif

