// gene.cpp : implementation file
//

#include "stdafx.h"
#include "split.h"
#include "gene.h"
//#include "cdib.h"

#include <windowsx.h>
#include <windows.h>
#include <stdlib.h>

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CGene

CGene::CGene(LPSTR mFileName)
{
	m_pDib = new CDib ;
	m_pDisplayMemDC = new CDC;  // DC lasts for the life of the view
    
	int len = strlen(mFileName);
	FileName = new char[len+1];
	strncpy ( FileName,  mFileName,len+1);
	
}

CGene::~CGene()
{
	delete m_pDib;
	
	delete m_pDisplayMemDC->SelectObject
           (CBitmap::FromHandle(m_hOldDisplayBitmap));
    delete m_pDisplayMemDC;
	
	//if (lpDib){
	//	GlobalFreePtr(lpDib);
	//	lpDib = NULL;
	//}
}


BEGIN_MESSAGE_MAP(CGene, CWnd)
	//{{AFX_MSG_MAP(CGene)
	ON_WM_PAINT()
	ON_WM_DRAWITEM()
	ON_WM_CREATE()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

BOOL CGene:: create (DWORD dwExStyle, LPCSTR lpszClassName, LPCSTR lpszWindowName, DWORD dwStyle, 
						int x, int y, int nWidth, int nHeight, HWND hwndParent, 
						HMENU nIDorHMenu, LPSTR lpParam)
{
	return CreateEx(dwExStyle, lpszClassName, lpszWindowName, dwStyle, x, y, nWidth, nHeight, hwndParent, nIDorHMenu);
}	
	
/////////////////////////////////////////////////////////////////////////////
// CGene message handlers


void CGene::OnPaint() 
{
	CPaintDC DC(this ); // device context for painting
	//pDC = new CPaintDC(this) ;
	 /////////////////////////////
	CFile f ( FileName, CFile :: modeRead );
	 
	m_pDib->Read ( &f );
     
    CRect clientRect;
    
    GetClientRect(clientRect); // device coords
    DC.DPtoLP(clientRect);   // logical
    

#if DRAW_ALT == 2
    TRACE("Drawing alternative 2 - BitBlt from bitmap\n");
    if (m_pDib->GetMonoColors(dwFore, dwBack)) {
        DC->SetBkColor(dwBack);
        DC->SetTextColor(dwFore);
    }
    DC->BitBlt(0, 0, m_bmSize.cx, m_bmSize.cy,
                m_pDisplayMemDC, 0, 0, SRCCOPY);  
#endif

    
    //CSize size ;
    //size.cx =100;
    //size.cy =100;
    
    //m_pDib->Stretch(pDC, CPoint(0, 0), size );//m_bmSize);

//f DRAW_ALT == 4
    // CPoint origin: +y = down
    //TRACE("Drawing alternative 4 - Display DIB\n");
    m_pDib->Display(&DC, CPoint(0, 0));
//#endif
/*
#if (DRAW_ALT == 2) || (DRAW_ALT == 4)
    // print the filename at the bottom of the screen/paper
    CFont titleFont;
    titleFont.CreateFont(50, 0, 0, 0, 400, FALSE, FALSE, 0,
                         ANSI_CHARSET, OUT_DEFAULT_PRECIS,
                         CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY,
                         DEFAULT_PITCH | FF_SWISS, "Arial");
    pDC->SelectObject(&titleFont);
    pDC->TextOut(0, 1000, GetDocument()->GetTitle());
    pDC->SelectStockObject(SYSTEM_FONT);
#endif 
    // shows bits-per-pixel in status bar (subject to overwrite by menu code)
    char text[40];
    int nBits = GetDocument()->m_pDib->GetColorBits();
    wsprintf(text, "Bits per pixel = %d", nBits);
    CStatusBar* pStatus = (CStatusBar*)
        AfxGetApp()->m_pMainWnd->GetDlgItem(AFX_IDW_STATUS_BAR);
    if (pStatus && nBits) {
        pStatus->SetPaneText(0, text);
    } */
   // delete pDC;
}

int  CGene :: mydraw ()
{
	if ( lpDib ) {
		GlobalFreePtr(lpDib);
		lpDib = NULL;
	}
	
	lpDib = ReadDib();
	if(!lpDib){
		MessageBox("Could not open DIB file");
		return 0;
	}
	//::InvalidateRect(GetSafeHwnd(),NULL,TRUE);

	BYTE huge * lpDibBits=GetAdd(lpDib);
	short cxDib=GetWidth(lpDib) ;
	short cyDib=GetHeight(lpDib) ;

	HDC hdc=::GetDC(GetSafeHwnd());
	CClientDC dc(this);
	StretchDIBits(hdc,0,0,500,300, 0,0,cxDib,cyDib,
		(LPSTR)lpDibBits,(LPBITMAPINFO)lpDib,DIB_RGB_COLORS,SRCCOPY) ;
	//dc1.SelectObject(&back2);
	//dc1.BitBlt(0,0,160,300,&dc,0,0,SRCCOPY);
	::ReleaseDC(GetSafeHwnd(),hdc);
	
	return 1;	
	
}

void CGene::OnDrawItem(int nIDCtl, LPDRAWITEMSTRUCT lpDrawItemStruct) 
{
	// TODO: Add your message handler code here and/or call default
	
	CWnd::OnDrawItem(nIDCtl, lpDrawItemStruct);
}

DWORD CGene :: GetSize (BYTE huge* lpDib)
{
	return (( BITMAPINFOHEADER huge * ) lpDib ) ->biSize;
}

WORD CGene ::  GetWidth (BYTE huge * lpDib)
{
	if ( GetSize (lpDib) == sizeof ( BITMAPCOREHEADER) )
		return (WORD)  (( ( BITMAPCOREHEADER huge * )lpDib )->bcWidth );
	else 	
		return (WORD)  (( ( BITMAPINFOHEADER huge * )lpDib )->biWidth );
	
}

WORD CGene ::  GetHeight (BYTE huge * lpDib)
{
	if ( GetSize (lpDib) == sizeof ( BITMAPCOREHEADER) )
		return (WORD)  (( ( BITMAPCOREHEADER huge * )lpDib )->bcHeight );
	else 	
		return (WORD)  (( ( BITMAPINFOHEADER huge * )lpDib )->biHeight );
	
}

BYTE huge *CGene ::  GetAdd (BYTE huge * lpDib)
{
	DWORD col, size;
	WORD   count;
	if ( GetSize (lpDib) ==sizeof ( BITMAPCOREHEADER) )  
	{
		count = (( BITMAPCOREHEADER huge * )lpDib )->bcBitCount;
	    if ( count  != 24 ) col = 1L << count ;
	    else col = 0;
	    size = col * sizeof ( RGBTRIPLE );
	    
	}	
	else 
	{
		count = (( BITMAPCOREHEADER huge * )lpDib )->bcBitCount;
	    if ( GetSize (lpDib) >= 36 )
	    	col = ( ( BITMAPINFOHEADER huge * )lpDib )->biClrUsed;
	    else 
	    	col = 0;
	    if ( col == 0 ) 
	    {
	    	if ( count  != 24 ) col = 1L << count ;
	        else col = 0;
	    	
	    }	
	    size = col * sizeof ( RGBQUAD );
	}	
	return lpDib + GetSize (lpDib) + size ;
}

BYTE huge *CGene ::  ReadDib ( )
{
    BITMAPFILEHEADER bmfh;
	BYTE huge *      lpDib;
	DWORD            dwDibSize, dwOffset, dwHeaderSize;
	int              hFile;
	WORD             wDibRead;
    
    //FileName = "aaa.bmp";	
	
	if(-1==(hFile = _lopen ( FileName, OF_READ | OF_SHARE_DENY_WRITE)))return NULL;
	
	
	if(_lread(hFile,(LPSTR)&bmfh,sizeof(BITMAPFILEHEADER))!=sizeof (BITMAPFILEHEADER)){
		_lclose (hFile);
		return NULL;
	}
	
	if (bmfh.bfType != * (WORD *) "BM"){
		_lclose (hFile);
		return NULL;
	}
	
	dwDibSize = bmfh.bfSize - sizeof (BITMAPFILEHEADER);
	
	lpDib = (BYTE huge * ) GlobalAllocPtr (GMEM_MOVEABLE, dwDibSize);
	
	if (lpDib == NULL){
		_lclose (hFile);
		return NULL;
	}
	
	dwOffset = 0;
	
	while (dwDibSize > 0){
		wDibRead=(WORD)min(32768ul,dwDibSize);
		
		if (wDibRead != _lread (hFile, (LPSTR) (lpDib + dwOffset), wDibRead)){
			_lclose (hFile);
			GlobalFreePtr (lpDib);
			return NULL;
		}
		
		dwDibSize -= wDibRead;
		dwOffset  += wDibRead;
	}
	
	_lclose (hFile);
	
	dwHeaderSize = GetSize (lpDib);
	
	if (dwHeaderSize < 12 || (dwHeaderSize > 12 && dwHeaderSize < 16)){
		GlobalFreePtr (lpDib);
		return NULL;
	}
	
	return lpDib;
}   
int CGene::OnCreate(LPCREATESTRUCT lpCreateStruct) 
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;
	
	CClientDC dc(this);
    m_pDisplayMemDC->CreateCompatibleDC(&dc);
    CBitmap* pEmptyBitmap = new CBitmap;
    pEmptyBitmap->CreateCompatibleBitmap(&dc, 0, 0);
    CBitmap* pOldBitmap =
         (CBitmap*) m_pDisplayMemDC->SelectObject(pEmptyBitmap);
    // so we'll have an old bitmap to switch to at the end
    m_hOldDisplayBitmap = (HBITMAP) pOldBitmap->GetSafeHandle();
    
	// TODO: Add your specialized creation code here
	
	return 0;
}
