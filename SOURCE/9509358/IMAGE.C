/*
    image.c

    Sprite and Background image routines
*/

#include "global.h"

PSPRITE pDlgSprite;

void LoadBackground(LPSTR pszPath, BOOL bUpdateScreen)
{
    RECT rcWnd;
    LPWORD pIndex;
    int i;

    DeleteSpriteList();
    DeleteDIB(pdibBkGnd);

    pdibBkGnd = LoadDIB(pszPath);
    if (!pdibBkGnd) {
        return;
    }

    if (hpalCurrent) DeleteObject(hpalCurrent);
    hpalCurrent = CreateDIBPalette(pdibBkGnd);
    SetSysPalColors(hpalCurrent);

    rcWnd.top = 0;
    rcWnd.left = 0;
    rcWnd.right = max (DIB_WIDTH(pdibBkGnd), 150);
    rcWnd.bottom = max(DIB_HEIGHT(pdibBkGnd), 100);
    AdjustWindowRect(&rcWnd, WS_OVERLAPPEDWINDOW, TRUE);
    SetWindowPos(hwndMain,
                 NULL,
                 0,
                 0,
                 rcWnd.right-rcWnd.left,
                 rcWnd.bottom-rcWnd.top,
                 SWP_NOACTIVATE | SWP_NOMOVE);

    if (hdcOffScreen) {
        DeleteDC(hdcOffScreen);
        hdcOffScreen = NULL;
    }

    DeleteDIB(pdibOffScreen);

    pdibOffScreen = CreateCompatibleDIB(pdibBkGnd);
    if (!pdibOffScreen) {
        return;
    }

    hdcOffScreen = CreateDC("DIB", NULL, NULL, (LPSTR)pdibOffScreen);

    if (!pPalClrTable) {
        pPalClrTable = (LPBITMAPINFO) ALLOCATE(sizeof(BITMAPINFOHEADER)
                                               + 256 * sizeof(WORD));
        if (!pPalClrTable) {
            return;
        }
    }

    _fmemcpy(pPalClrTable,
             pdibOffScreen,
             sizeof(BITMAPINFOHEADER));

    pIndex = (LPWORD)((LPSTR)pPalClrTable + sizeof(BITMAPINFOHEADER));
    for (i=0; i<256; i++) {
        *pIndex++ = (WORD) i;
    }
    Redraw(NULL, bUpdateScreen);
}


PSPRITE LoadSprite(LPSTR pszPath, BOOL bRedraw)
{
    PSPRITE pSprite;
    RECT rc;

    pSprite = (PSPRITE) ALLOCATE(sizeof(SPRITE));
    if (!pSprite) {
        return NULL;
    }

    pSprite->pDIB = LoadDIB(pszPath);
    if (!pSprite->pDIB) {
        goto $abort;
    }

    pSprite->width = (int) DIB_WIDTH(pSprite->pDIB);
    pSprite->height = (int) DIB_HEIGHT(pSprite->pDIB);
    pSprite->x = 0;
    pSprite->y = 0;
    pSprite->z = 0;
    pSprite->vx = 0;
    pSprite->vy = 0;
    pSprite->bSelectable = TRUE;
    pSprite->pNext = NULL;
    pSprite->pPrev = NULL;

    MapDIBColorTable(pSprite->pDIB, pdibBkGnd);

    pSprite->bTopLeft = GetDIBPixelValue(pSprite->pDIB, 0, 0);
    pSprite->rgbTopLeft = GetDIBPixelColor(pSprite->pDIB, 0, 0);

    if (pSpriteList) {
        pSpriteList->pPrev = pSprite;
        pSprite->pNext = pSpriteList;
    }
    pSpriteList = pSprite;

    SetSpriteZOrder(pSprite, 50, NO_UPDATE);

    if (bRedraw != NO_UPDATE) {
        GetSpriteRect(pSprite, &rc);
        Redraw(&rc, UPDATE_SCREEN);
    }

    return pSprite;

$abort:
    if (pSprite) FREE(pSprite);

    return NULL;
}

void DeleteSprite(PSPRITE pSprite)
{
    PSPRITE pPrev, pNext;

    pPrev = pSprite->pPrev;
    pNext = pSprite->pNext;

    DeleteDIB(pSprite->pDIB);

    if (pPrev) {
        pPrev->pNext = pNext;
    } else {
        pSpriteList = pNext;
    }
    if (pNext) {
        pNext->pPrev = pPrev;
    }
}

void DeleteSpriteList()
{
    PSPRITE pSprite, pNext;

    pSprite = pSpriteList;
    while (pSprite) {
        pNext = pSprite->pNext;
        DeleteSprite(pSprite);
        pSprite = pNext;
    }
    pSpriteList = NULL;
}

PSPRITE SpriteHitTest(int x, int y)
{
    PSPRITE pSprite;
    int dx, dy;

    pSprite = pSpriteList;
    while (pSprite) {

        if ((x > pSprite->x) 
        && (x < pSprite->x + (int) pSprite->width)
        && (y > pSprite->y)
        && (y < pSprite->y + (int) pSprite->height)) {
    
            dx = x - pSprite->x;
            dy = y - pSprite->y;
    
            if (GetDIBPixelValue(pSprite->pDIB, dx, dy) 
               != pSprite->bTopLeft) {
                break;
            }
        }

        pSprite = pSprite->pNext;
    }

    return pSprite;
}

void GetSpriteRect(PSPRITE pSprite, LPRECT prcSprite)
{
    prcSprite->left = pSprite->x;
    prcSprite->right = pSprite->x + pSprite->width;
    prcSprite->top = pSprite->y;
    prcSprite->bottom = pSprite->y + pSprite->height;
}

void SetSpritePosition(PSPRITE pSprite, int x, int y, BOOL bUpdate)
{
    RECT rcOld, rcNew, rcChange;

    GetSpriteRect(pSprite, &rcOld);

    pSprite->x = x;
    pSprite->y = y;
    GetSpriteRect(pSprite, &rcNew);

    CopyRect(&rcChange, &rcOld);
    UnionRect(&rcChange, &rcChange, &rcNew);

    if (bUpdate != NO_UPDATE) {
        Redraw(&rcChange, bUpdate);
    }
}

void SetSpriteZOrder(PSPRITE pSprite, WORD z, BOOL bUpdate)
{
    RECT rcChange;
    PSPRITE pNew, pLast;

    pSprite->z = z;

    GetSpriteRect(pSprite, &rcChange);

    if (pSprite->pPrev) {
        pSprite->pPrev->pNext = pSprite->pNext;
    } else {
        pSpriteList = pSprite->pNext;
    }
    if (pSprite->pNext) {
        pSprite->pNext->pPrev = pSprite->pPrev;
    }
    pSprite->pNext = pSprite->pPrev = NULL;

    pNew = pLast = pSpriteList;
    while (pNew) {
        if (pNew->z > pSprite->z) break;
        pLast = pNew;
        pNew = pNew->pNext;
    }

    if (!pNew) {
        if (pLast) {
            pLast->pNext = pSprite;
        } else {
            pSpriteList = pSprite;
        }
        pSprite->pPrev = pLast;

    } else {
        if (pNew->pPrev) {
            pSprite->pNext = pNew;
            pSprite->pPrev = pNew->pPrev;
            pNew->pPrev->pNext = pSprite;
            pNew->pPrev = pSprite;
        } else {
            pSprite->pNext = pNew;
            pSpriteList = pSprite;
            pNew->pPrev = pSprite;
        }
    }

    if (bUpdate != NO_UPDATE) {
        Redraw(&rcChange, bUpdate);
    }
}

int CALLBACK SpriteDlgProc(HWND hDlg, UINT msg, WPARAM wParam, LPARAM lParam)
{
    switch (msg) {
    case WM_INITDIALOG:
        SetDlgItemInt(hDlg, IDDS_X, pDlgSprite->x, TRUE);
        SetDlgItemInt(hDlg, IDDS_Y, pDlgSprite->y, TRUE);
        SetDlgItemInt(hDlg, IDDS_W, pDlgSprite->width, TRUE);
        SetDlgItemInt(hDlg, IDDS_H, pDlgSprite->height, TRUE);
        SetDlgItemInt(hDlg, IDDS_VX, pDlgSprite->vx, TRUE);
        SetDlgItemInt(hDlg, IDDS_VY, pDlgSprite->vy, TRUE);
        SetDlgItemInt(hDlg, IDDS_Z, pDlgSprite->z, TRUE);
        CheckDlgButton(hDlg, IDDS_SEL, pDlgSprite->bSelectable);
        break;

    case WM_COMMAND:
        switch (wParam) {
        case IDOK:
            SetSpritePosition(pDlgSprite,
                              GetDlgItemInt(hDlg, IDDS_X, NULL, TRUE),
                              GetDlgItemInt(hDlg, IDDS_Y, NULL, TRUE),
                              NO_UPDATE);
            pDlgSprite->vx = GetDlgItemInt(hDlg, IDDS_VX, NULL, TRUE);
            pDlgSprite->vy = GetDlgItemInt(hDlg, IDDS_VY, NULL, TRUE);
            SetSpriteZOrder(pDlgSprite, 
                            GetDlgItemInt(hDlg, IDDS_Z, NULL, TRUE),
                            NO_UPDATE);
            pDlgSprite->bSelectable = IsDlgButtonChecked(hDlg, IDDS_SEL);
            Redraw(NULL, UPDATE_SCREEN);
            bAutoUpdate = TRUE;
            EndDialog(hDlg, TRUE);
            break;

        case IDCANCEL:
            EndDialog(hDlg, FALSE);
            break;

        default:
            break;
        }
        break;

    default:
        return FALSE; // say we didn't handle it
        break;
    }

    return TRUE; // say we handled it
}

void SpriteDialog(PSPRITE pSprite)
{
    FARPROC fpDlg;

    pDlgSprite = pSprite;
    fpDlg = MakeProcInstance((FARPROC)SpriteDlgProc, hAppInstance);
    DialogBox(hAppInstance, 
              MAKEINTRESOURCE(IDD_SPRITE), 
              hwndMain,
              (DLGPROC)fpDlg);
    FreeProcInstance(fpDlg);
}

BOOL IsSpriteSelectable(PSPRITE pSprite)
{
    return pSprite->bSelectable;
}

