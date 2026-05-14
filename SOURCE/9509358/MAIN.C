/*
    main.c
	
	Main window routine
*/

#include "global.h"

static BOOL bCaptured = FALSE;
static PSPRITE pCapturedSprite = NULL;
static int iDX, iDY;
static PSPRITE pSelectedSprite = NULL;
char *szOpenFilter = "DIB Files (*.dib)\0*.dib\0"
                     "Bitmap files (*.bmp)\0*.bmp\0"
                     "All Files (*.*)\0*.*\0"
                     "\0";

static void Command(HWND hWnd, WPARAM wParam, LPARAM lParam);

int PASCAL WinMain(HINSTANCE hInstance,
                   HINSTANCE hPrevInstance,
                   LPSTR lpszCmdLine,
                   int cmdShow)
{
    MSG msg;

    hAppInstance = hInstance;
    szAppName = "Sprites";

    if (!hPrevInstance) {
        if (!InitFirstInstance(hInstance)) {
            return 1;
        }
    }

    if (!InitCurrentInstance(hInstance, lpszCmdLine, cmdShow)) {
        return 1;
    }

    do {
        if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) break;
            TranslateMessage(&msg);
            DispatchMessage(&msg);

        } else {
            if (bAutoUpdate && !bCaptured) {
                UpdatePositions();
            } else {
                WaitMessage();
            }
        }
    } while (1);

    return (msg.wParam);
}
    
LRESULT CALLBACK MainWndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    PAINTSTRUCT ps;

    switch(msg) {

    case WM_LBUTTONDOWN:

        if (!bCaptured) {
            pCapturedSprite = SpriteHitTest(LOWORD(lParam), HIWORD(lParam));
            if (pCapturedSprite && IsSpriteSelectable(pCapturedSprite)) {
                bCaptured = TRUE;
                SetCapture(hWnd);
                iDX = LOWORD(lParam) - pCapturedSprite->x;
                iDY = HIWORD(lParam) - pCapturedSprite->y;
            }
        }
        break;

    case WM_MOUSEMOVE:

        if (bCaptured) {
            SetSpritePosition(pCapturedSprite, 
                              LOWORD(lParam)-iDX, 
                              HIWORD(lParam)-iDY,
                              UPDATE_SCREEN);

        }
        break;

    case WM_LBUTTONUP:

        if (bCaptured) {
            ReleaseCapture();
            bCaptured = FALSE;
            pCapturedSprite = NULL;
        }
        break;

    case WM_LBUTTONDBLCLK:

        pSelectedSprite = SpriteHitTest(LOWORD(lParam), HIWORD(lParam));
        if (pSelectedSprite) {
            SpriteDialog(pSelectedSprite);
        } else {
            MessageBeep(NULL);
        }
        break;


    case WM_COMMAND:
        Command(hWnd, wParam, lParam); 
        break;
        
	case WM_INITMENUPOPUP :
	    EnableMenuItem(GetMenu(hWnd),
                   IDM_LOADSPRITE,
                   pdibBkGnd ? MF_ENABLED : MF_DISABLED | MF_GRAYED);
        break;           

    case WM_PAINT:
        BeginPaint(hWnd, &ps);
        Paint(ps.hdc, &(ps.rcPaint));
        EndPaint(hWnd, &ps);
        break;

    case WM_QUERYNEWPALETTE:
    case WM_PALETTECHANGED:
        return PaletteMessage(hWnd, msg, wParam, lParam);
        break;

    case WM_DESTROY:
        Terminate();
        PostQuitMessage(0);
        break;

    default:
        return DefWindowProc(hWnd, msg, wParam, lParam);
        break;
    }
    return NULL;
}

static void Command(HWND hWnd, WPARAM wParam, LPARAM lParam) 
{
    switch (wParam) {
    
    case IDM_LOADBKGND:
        LoadBackground(NULL, UPDATE_SCREEN);
        break;

    case IDM_LOADSPRITE:
        LoadSprite(NULL, UPDATE_SCREEN);
        break;

    case IDM_EXIT:
        PostMessage(hWnd, WM_CLOSE, 0, 0l);
        break;

    case IDM_ABOUT:
        About(hWnd);
        break;

    default:
        break;
    }
}

BOOL InitFirstInstance(HANDLE hInstance)
{
    WNDCLASS wc;

    wc.lpszClassName    = szAppName;
    wc.style            = CS_HREDRAW | CS_VREDRAW | CS_DBLCLKS;
    wc.hCursor          = LoadCursor(NULL, IDC_ARROW);
    wc.hIcon            = LoadIcon(hInstance,MAKEINTRESOURCE(IDI_APP));
    wc.lpszMenuName     = "Menu";
    wc.hbrBackground    = GetStockObject(WHITE_BRUSH);
    wc.hInstance        = hInstance;
    wc.lpfnWndProc      = MainWndProc;
    wc.cbClsExtra       = 0;
    wc.cbWndExtra       = 0;
    
    if (!RegisterClass(&wc)) {
        return FALSE;
    }
}

BOOL InitCurrentInstance(HANDLE hInstance, LPSTR lpszCmdLine, int cmdShow)
{
    HDC hDC;

    hDC = GetDC(NULL); 
    GetTextMetrics(hDC, &tmSysFont);
    ReleaseDC(NULL, hDC);

    hwndMain = CreateWindow(szAppName,
                            szAppName,
                            WS_OVERLAPPEDWINDOW,
                            0,
                            0,
                            GetSystemMetrics(SM_CXSCREEN),
                            GetSystemMetrics(SM_CYSCREEN) * 3 / 4,
                            (HWND)NULL,
                            (HMENU)NULL,
                            hInstance,
                            (LPSTR)NULL
                            );
    
    if (!hwndMain) {
        return FALSE;
    }

    ShowWindow(hwndMain, cmdShow);
    UpdateWindow(hwndMain);

    uiCfSprite = RegisterClipboardFormat(SZ_SPRITE);

    return TRUE;
}

void Terminate()
{
    if (hdcOffScreen) {
        DeleteDC(hdcOffScreen);
        hdcOffScreen = NULL;
    }

    if (pdibOffScreen) {
        DeleteDIB(pdibOffScreen);
        pdibOffScreen = NULL;
    }

    if (pdibBkGnd) {
        DeleteDIB(pdibBkGnd);
        pdibBkGnd = NULL;
    }

    DeleteSpriteList();

    if (hpalCurrent) DeleteObject(hpalCurrent);
}

UINT cdecl Message(UINT uiBtns, LPSTR lpFormat, ...) 
{
    char buf[256];

    wvsprintf(buf, lpFormat, (LPSTR)(&lpFormat+1));
    MessageBeep(uiBtns ? uiBtns : MB_ICONEXCLAMATION);
    return (UINT) MessageBox(hwndMain, 
                             buf, 
                             szAppName, 
                             uiBtns ? uiBtns : MB_OK|MB_ICONEXCLAMATION);
}

BOOL 
PromptForFileName(hwndOwner, hInst, achFileName, cchFileName,
    szCaption, szFilter, szDefExt, dwFlags)
HWND        hwndOwner;        
HANDLE        hInst;          
LPSTR        achFileName;     
WORD        cchFileName;      
LPSTR       szCaption;        
LPSTR       szFilter;        
LPSTR       szDefExt;        
DWORD        dwFlags;        
{
    OPENFILENAME    ofname;  
    BOOL        f;

    if (!(dwFlags & PFFN_SHOWDEFAULT))
        achFileName[0] = 0;

    ofname.lpstrFilter = szFilter;
    ofname.lpstrTitle = szCaption;
    ofname.lpstrDefExt = szDefExt;
    ofname.lStructSize = sizeof(ofname);
    ofname.hwndOwner = hwndOwner;
    ofname.hInstance = hInst;
    ofname.lpstrCustomFilter = NULL;
    ofname.nMaxCustFilter = 0;
    ofname.nFilterIndex = 1;
    ofname.lpstrFile = achFileName;
    ofname.nMaxFile = cchFileName;
    ofname.lpstrFileTitle = NULL;
    ofname.nMaxFileTitle = 0;
    ofname.lpstrInitialDir = NULL;
    ofname.Flags = OFN_HIDEREADONLY |
        (dwFlags & PFFN_OVERWRITEPROMPT ? OFN_OVERWRITEPROMPT : 0);
    ofname.lCustData = NULL;
    ofname.lpfnHook = NULL;
    ofname.lpTemplateName = NULL;

    if (dwFlags & PFFN_OPENFILE)
        f = GetOpenFileName(&ofname);
    else
        f = GetSaveFileName(&ofname);

    if (f && (dwFlags & PFFN_UPPERCASE))
        AnsiUpper(achFileName);

    return f;
}

int CALLBACK AboutDlgProc(HWND hDlg, UINT msg, WPARAM wParam, LPARAM lParam)
{
    switch (msg) {
    case WM_INITDIALOG:
        break;

    case WM_COMMAND:
        switch (wParam) {
        case IDOK:
            EndDialog(hDlg, TRUE);
            break;
        default:
            break;
        }
        break;

    default:
        return FALSE; 
        break;
    }

    return TRUE; 
}

void About(HWND hWnd)
{
    FARPROC fpDlg;

    fpDlg = MakeProcInstance((FARPROC)AboutDlgProc, hAppInstance);
    DialogBox(hAppInstance, MAKEINTRESOURCE(IDD_ABOUT), hWnd, (DLGPROC)fpDlg);
    FreeProcInstance(fpDlg);
}
