// gene.h : header file
//


/////////////////////////////////////////////////////////////////////////////
// CGene window

#include "cdib.h"

class CGene : public CWnd
{
// Construction
public:
	CGene(LPSTR FileName);

// Attributes
public:
    BOOL  create (DWORD dwExStyle, LPCSTR lpszClassName, LPCSTR lpszWindowName, DWORD dwStyle, int x, int y, int nWidth, int nHeight, HWND hwndParent, HMENU nIDorHMenu, LPSTR lpParam=NULL);
    char* FileName;
    BYTE huge *lpDib;
// Operations
public:
	CDib * m_pDib;
    
    CDC* m_pDisplayMemDC;
	HBITMAP m_hOldDisplayBitmap;
	
// Overrides
public:
   
   int mydraw ();

// Implementation
public:
	virtual ~CGene();

	// Generated message map functions
protected:
	//{{AFX_MSG(CGene)
	afx_msg void OnPaint();
	afx_msg void OnDrawItem(int nIDCtl, LPDRAWITEMSTRUCT lpDrawItemStruct);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	DWORD GetSize (BYTE huge* );
    WORD  GetWidth (BYTE huge * );
    WORD  GetHeight (BYTE huge * );
    BYTE huge  *GetAdd (BYTE huge * );
    BYTE huge * ReadDib ( );   
};

/////////////////////////////////////////////////////////////////////////////
