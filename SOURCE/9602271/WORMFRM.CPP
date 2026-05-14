//==========================================================================
// WormFrame.cpp : implementation of the CWormHoleFrame class
//

#include "stdafx.h"
#include "MASO.h"

#include "WormFrm.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


/////////////////////////////////////////////////////////////////////////////
// CWormHoleFrame

IMPLEMENT_DYNCREATE(CWormHoleFrame, CFrameWnd)

BEGIN_MESSAGE_MAP(CWormHoleFrame, CFrameWnd)
	//{{AFX_MSG_MAP(CWormHoleFrame)
	ON_WM_CREATE()
	ON_COMMAND(ID_START_GAME, OnStartGame)
	ON_UPDATE_COMMAND_UI(ID_START_GAME, OnUpdateStartGame)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CWormHoleFrame construction/destruction
CWormHoleFrame::CWormHoleFrame()
{
	lpDD = NULL;
	lpDDSPrimary = NULL;
	lpDDSOne = NULL;
	lpDDPal = NULL;
	bInit = FALSE;
}

CWormHoleFrame::~CWormHoleFrame()
{
	FiniObjects();
}

BOOL CWormHoleFrame::PreCreateWindow(CREATESTRUCT& cs)
{
	cs.style = WS_POPUP;
	cs.cx = GetSystemMetrics(SM_CXSCREEN);
    cs.cy = GetSystemMetrics(SM_CYSCREEN);
	cs.x  = 0;
	cs.y  = 0;

	return CFrameWnd::PreCreateWindow(cs);
}


/////////////////////////////////////////////////////////////////////////////
// CWormHoleFrame diagnostics

#ifdef _DEBUG
void CWormHoleFrame::AssertValid() const
{
	CFrameWnd::AssertValid();
}

void CWormHoleFrame::Dump(CDumpContext& dc) const
{
	CFrameWnd::Dump(dc);
}

#endif //_DEBUG


/////////////////////////////////////////////////////////////////////////////
// CWormHoleFrame message handlers

int CWormHoleFrame::OnCreate(LPCREATESTRUCT lpCreateStruct) 
{
	if(-1 == CFrameWnd::OnCreate(lpCreateStruct))
		return -1;

	return 0;
}



void CWormHoleFrame::OnStartGame() 
{
	if( !lpDD )
	{
		if(-1 == InitDDraw())
			return;
	}
	bInit = TRUE;
	ReadBMPIntoSurfaces();
	UpdateFrame();
	lpDDPal->GetEntries(0,0,256,pe);
	PALETTEENTRY peBuf[256];
	lpDDPal->GetEntries(0,0,256,peBuf);

	for(int i=0;  i < 400;  i++)
	{
		CyclePalette();
	}
	bInit = FALSE;

	lpDDPal->SetEntries(0,0,256,peBuf);
}



void CWormHoleFrame::OnUpdateStartGame(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(bInit == FALSE);
}


//==========================================================================
// DirectDraw 객체 초기화를 위한 함수
//
int CWormHoleFrame::InitDDraw()
{
	DDSURFACEDESC    ddsd;
	HRESULT          ddrval;

    // DirectDraw 객체 생성
	ddrval = DirectDrawCreate(NULL,&lpDD,NULL);

    if(DD_OK != ddrval)
        return InitFail();

	// 배타모드 설정 및 화면모드 전환
    ddrval = lpDD->SetCooperativeLevel(GetSafeHwnd(), 
		                               DDSCL_EXCLUSIVE|DDSCL_FULLSCREEN);
    ddrval = lpDD->SetDisplayMode(640, 480, 8);

    if(DD_OK != ddrval)
        return InitFail();

	// 일차표면 생성
    ddsd.dwSize  = sizeof(ddsd);
    ddsd.dwFlags = DDSD_CAPS;
    ddsd.ddsCaps.dwCaps=DDSCAPS_PRIMARYSURFACE;

    ddrval = lpDD->CreateSurface(&ddsd, &lpDDSPrimary, NULL);

    if(DD_OK != ddrval)
        return InitFail();

	// 스프라이트 처리를 위한 Offscreen Surface 생성
    ddsd.dwSize  = sizeof(ddsd);
    ddsd.dwFlags = DDSD_CAPS|DDSD_HEIGHT|DDSD_WIDTH;
    ddsd.ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN;
    ddsd.dwWidth = 640;
    ddsd.dwHeight = 480;

    lpDD->CreateSurface(&ddsd, &lpDDSOne, NULL);    
    if(NULL == lpDDSOne)
        return InitFail();

    return 1;
}


int CWormHoleFrame::InitFail()
{
    FiniObjects();
    MessageBox("DirectDraw Init FAILED","WormHole",MB_OK);
    return -1;
} 



void CWormHoleFrame::FiniObjects()
{
    if(NULL != lpDD)
    {
        if(NULL != lpDDSPrimary)
        {
            lpDDSPrimary->Release();
            lpDDSPrimary = NULL;
        }
        if(NULL != lpDDSOne)
        {
            lpDDSOne->Release();
            lpDDSOne = NULL;
        }
        if(NULL != lpDDPal)
        {
            lpDDPal->Release();
            lpDDPal = NULL;
        }
        lpDD->Release();
        lpDD = NULL;
    }
} 


//==========================================================================
// 비트맵 화일 불러오기 및 팔레트 객체생성
//
BOOL CWormHoleFrame::ReadBMPIntoSurfaces()
{
    HRESULT             ddrval;
    RGBQUAD             Palette[256];
	PALETTEENTRY	    pe[256];
    DDSURFACEDESC       DDSDesc;
    LPSTR               lpBits;
    LPSTR               lpSrc;
    BYTE                *lpBMP;
	CFile               cf;
	LONG                lOffset = 54L;

	DWORD dwSize = 640L*480L + 1L;
	lpBMP = (BYTE *)new BYTE[dwSize];

	if( !cf.Open("wormhole.bmp", CFile::modeRead|CFile::typeBinary) )
		return FALSE;
	cf.Seek(lOffset, CFile::begin);
	cf.Read((LPVOID *)Palette, sizeof(Palette)); 

	lOffset = 1078L;
	cf.Seek(lOffset, CFile::begin);
	cf.Read((LPVOID *)lpBMP, dwSize); 
	cf.Close();

    for(int i=0; i < 256; i++)
    {
        pe[i].peRed = Palette[i].rgbRed;
        pe[i].peGreen = Palette[i].rgbGreen;
        pe[i].peBlue = Palette[i].rgbBlue;
    }   

	// 팔레트 생성 및 선택
	ddrval = lpDD->CreatePalette(DDPCAPS_8BIT, pe, &lpDDPal, NULL);
    if(DD_OK != ddrval)
        return FALSE;
    lpDDSPrimary->SetPalette(lpDDPal);

	// Offscreen 표면에 비트맵 복사
    DDSDesc.dwSize = sizeof(DDSDesc);
    ddrval=lpDDSOne->Lock(NULL, &DDSDesc, 0, NULL);
    if(DD_OK != ddrval)
        return FALSE;

    lpBits = (LPSTR)DDSDesc.lpSurface;
    lpSrc = (LPSTR)(&lpBMP[640L*480L]);
    for(i=0; i < 480; i++)
    {
        memcpy(lpBits, lpSrc, 640L);
        lpBits += DDSDesc.lPitch;
        lpSrc -= 640L;
    }
	lpDDSOne->Unlock(NULL);

	delete lpBMP;

    return TRUE;
}


void CWormHoleFrame::UpdateFrame()
{
    CRect               rcRect;
    CRect               destRect;
    HRESULT             ddrval;
    CPoint              pt;

    GetClientRect(destRect);
    rcRect.left=0;
    rcRect.top=0;
    rcRect.right=640;
    rcRect.bottom=480;

    pt.x=pt.y=0;
    ClientToScreen(&pt);
    destRect.OffsetRect(pt.x, pt.y);

    while(1)
    {
        ddrval = lpDDSPrimary->Blt(destRect, lpDDSOne, rcRect, 0, NULL);

        if(DD_OK == ddrval)   break;
        else if(DDERR_SURFACELOST == ddrval)
        {
            if(!RestoreAll())
                return;
        }
        else if(DDERR_WASSTILLDRAWING != ddrval)
            return;
    }
} 


BOOL CWormHoleFrame::RestoreAll(void)
{
    BOOL bResult;

    bResult = lpDDSPrimary->Restore() == DD_OK &&
              lpDDSOne->Restore()     == DD_OK;

    ReadBMPIntoSurfaces();

    return bResult;
}



void CWormHoleFrame::CyclePalette()
{
    BYTE      reg[15];
    int       k;
       
    for(k=0; k < 15; k++)
    {
        reg[k] = pe[k+30].peRed;
    }
    for(k=45; k < 255; k++)
    {                                                            
        pe[k-15].peRed = pe[k].peRed;
    }
    for(k=0; k < 15; k++)
    {
        pe[k+240].peRed = reg[k];
    }
    for(k=0; k < 15; k++)
    {
        reg[k] = pe[k+30].peGreen;
    }
    for(k=45; k < 255; k++)
    {
        pe[k-15].peGreen = pe[k].peGreen;
    }
    for(k=0; k < 15; k++)
    {
        pe[k+240].peGreen = reg[k];
    }
    for(k=0; k<15; k++)
    {
        reg[k] = pe[k+30].peBlue;
    }
    for(k=45; k < 255; k++)
    {
        pe[k-15].peBlue = pe[k].peBlue;
    }
    for(k=0; k < 15; k++)
    {
        pe[k+240].peBlue = reg[k];
    }

    for(k=2;k<17;k++)
    {
        reg[k-2] = pe[15*k+14].peRed;
        pe[15*k+14].peRed=pe[15*k+13].peRed;
        pe[15*k+13].peRed=pe[15*k+12].peRed;
        pe[15*k+12].peRed=pe[15*k+11].peRed;
        pe[15*k+11].peRed=pe[15*k+10].peRed;
        pe[15*k+10].peRed=pe[15*k+9].peRed;
        pe[15*k+9].peRed=pe[15*k+8].peRed;
        pe[15*k+8].peRed=pe[15*k+7].peRed;
        pe[15*k+7].peRed=pe[15*k+6].peRed;
        pe[15*k+6].peRed=pe[15*k+5].peRed;
        pe[15*k+5].peRed=pe[15*k+4].peRed;
        pe[15*k+4].peRed=pe[15*k+3].peRed;
        pe[15*k+3].peRed=pe[15*k+2].peRed;
        pe[15*k+2].peRed=pe[15*k+1].peRed;
        pe[15*k+1].peRed=pe[15*k].peRed;
        pe[15*k].peRed=reg[k-2];
        reg[k-2]=pe[15*k+14].peGreen;
        pe[15*k+14].peGreen=pe[15*k+13].peGreen;
        pe[15*k+13].peGreen=pe[15*k+12].peGreen;
        pe[15*k+12].peGreen=pe[15*k+11].peGreen;
        pe[15*k+11].peGreen=pe[15*k+10].peGreen;
        pe[15*k+10].peGreen=pe[15*k+9].peGreen;
        pe[15*k+9].peGreen=pe[15*k+8].peGreen;
        pe[15*k+8].peGreen=pe[15*k+7].peGreen;
        pe[15*k+7].peGreen=pe[15*k+6].peGreen;
        pe[15*k+6].peGreen=pe[15*k+5].peGreen;
        pe[15*k+5].peGreen=pe[15*k+4].peGreen;
        pe[15*k+4].peGreen=pe[15*k+3].peGreen;
        pe[15*k+3].peGreen=pe[15*k+2].peGreen;
        pe[15*k+2].peGreen=pe[15*k+1].peGreen;
        pe[15*k+1].peGreen=pe[15*k].peGreen;
        pe[15*k].peGreen=reg[k-2];
        reg[k-2]=pe[15*k+14].peBlue;
        pe[15*k+14].peBlue=pe[15*k+13].peBlue;
        pe[15*k+13].peBlue=pe[15*k+12].peBlue;
        pe[15*k+12].peBlue=pe[15*k+11].peBlue;
        pe[15*k+11].peBlue=pe[15*k+10].peBlue;
        pe[15*k+10].peBlue=pe[15*k+9].peBlue;
        pe[15*k+9].peBlue=pe[15*k+8].peBlue;
        pe[15*k+8].peBlue=pe[15*k+7].peBlue;
        pe[15*k+7].peBlue=pe[15*k+6].peBlue;
        pe[15*k+6].peBlue=pe[15*k+5].peBlue;
        pe[15*k+5].peBlue=pe[15*k+4].peBlue;
        pe[15*k+4].peBlue=pe[15*k+3].peBlue;
        pe[15*k+3].peBlue=pe[15*k+2].peBlue;
        pe[15*k+2].peBlue=pe[15*k+1].peBlue;
        pe[15*k+1].peBlue=pe[15*k].peBlue;
        pe[15*k].peBlue=reg[k-2];
    }
            
    if(DD_OK != lpDD->WaitForVerticalBlank(DDWAITVB_BLOCKBEGIN,NULL))
	{
        return;
	}
	if(DD_OK != lpDDPal->SetEntries(0,0,256,pe))
	{
        return;
	}
}


