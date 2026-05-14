/*
    draw.c

    Drawing routines

*/

#include "global.h"

#define CYAN RGB(0,255,255)
#define MAGENTA RGB(255,0,255)

static DRAWRECTLIST DrawList;

static void DrawRect(HDC hDC, int x1, int y1, int x2, int y2, COLORREF col);
HPALETTE CreateWinDIBPalette(LPBITMAPINFO lpBmpInfo);
HPALETTE CreatePMDIBPalette(LPBITMAPINFO lpBmpInfo);

void RenderDIBOffScreen(PDIB pDIB, int iX, int iY, LPRECT prcClip)
{
    int xs, ys, xd, yd, w, h;

    if (!hdcOffScreen) return;

    w = DIB_WIDTH(pDIB);
    xd = iX;
    xs = 0;
    if (prcClip) {
        if (prcClip->left > iX) {
            xd += prcClip->left - iX;
            xs += prcClip->left - iX;
            w -= prcClip->left - iX;
        }
        if (xd+w > prcClip->right) {
            w -= xd+w - prcClip->right;    
        }
    }

    h = DIB_HEIGHT(pDIB);
    yd = iY;
    ys = 0;
    if (prcClip) {
        if (prcClip->top > iY) {
            yd += prcClip->top - iY;
            h -= prcClip->top - iY;
        }
        if (iY+h > prcClip->bottom) {
            ys = iY+h - prcClip->bottom;
            h -= iY+h - prcClip->bottom;
        }
    }


    StretchDIBits(hdcOffScreen,
                xd,                     // dest x
                yd,                     // dest y
                w,                      // dest width
                h,                      // dest height
                xs,                     // src x
                ys,                     // src y
                w,                      // src width
                h,                      // src height
                DIB_PBITS(pDIB),        // bits
                DIB_PBI(pDIB),          // BITMAPINFO
                DIB_RGB_COLORS,
                SRCCOPY);               // rop
}

void RenderSpriteOffScreen(PSPRITE pSprite, LPRECT prcClip)
{
    RECT rc;

    if (!hdcOffScreen) return;

    if (prcClip) {
        GetSpriteRect(pSprite, &rc);
        if (!IntersectRect(&rc, &rc, prcClip)) {
            return;
        }
    }

    SetBkColor(hdcOffScreen, pSprite->rgbTopLeft);
    SetBkMode(hdcOffScreen, NEWTRANSPARENT);

    RenderDIBOffScreen(pSprite->pDIB,
                       pSprite->x,
                       pSprite->y,
                       prcClip);
              
    SetBkMode(hdcOffScreen, OPAQUE);
}

void Paint(HDC hDC, LPRECT prcClip)
{
    int w, h, xs, ys, xd, yd;
    HPALETTE hOldPal;

    if (!hdcOffScreen) {
        return;
    }

    if (prcClip) {
        w = prcClip->right - prcClip->left;
        h = prcClip->bottom - prcClip->top;
        xs = xd = prcClip->left;
        yd = prcClip->top;
        ys = DIB_HEIGHT(pdibOffScreen) - prcClip->bottom;
    } else {
        w = DIB_WIDTH(pdibOffScreen);
        h = DIB_HEIGHT(pdibOffScreen);
        xs = xd = ys = yd = 0;
    }

    if (hpalCurrent) {
        hOldPal = SelectPalette(hDC, hpalCurrent, 0);
        RealizePalette(hDC);
    }

    StretchDIBits(hDC,              // dest dc
                xd,                 // dest x
                yd,                 // dest y
                w,                  // dest width
                h,                  // dest height
                xs,                 // src x
                ys,                 // src y
                w,                  // src width
                h,                  // src height
                DIB_PBITS(pdibOffScreen), // bits
                pPalClrTable,       // BITMAPINFO
                DIB_PAL_COLORS,     // options
                SRCCOPY);           // rop

    if (hOldPal) SelectPalette(hDC, hOldPal, 0);

}

static void DrawRect(HDC hDC, int x1, int y1, int x2, int y2, COLORREF col)
{
    HPEN hpenCol, hpenOld;
    HBRUSH hbrOld;

    hpenCol = CreatePen(PS_SOLID, 2, col);
    hpenOld = SelectObject(hDC, hpenCol);
    hbrOld = SelectObject(hDC, GetStockObject(NULL_BRUSH));
    Rectangle(hDC, x1, y1, x2, y2);
    SelectObject(hDC, hpenOld);
    SelectObject(hDC, hbrOld);
    DeleteObject(hpenCol);
}

void UpdatePositions()
{
    PSPRITE pSprite;
    BOOL bChanged = FALSE;
    RECT rcPos;

    pSprite = pSpriteList;
    while (pSprite) {

        if (pSprite->vx || pSprite->vy) {

            GetSpriteRect(pSprite, &rcPos);
            Redraw(&rcPos, NO_UPDATE);

            pSprite->x += pSprite->vx;
            if ((pSprite->vx < 0) && (pSprite->x + pSprite->width < 0)) {
                pSprite->x = DIB_WIDTH(pdibBkGnd);
            } else if ((pSprite->vx > 0) && (pSprite->x > DIB_WIDTH(pdibBkGnd))) {
                pSprite->x = - (int)pSprite->width;
            }

            pSprite->y += pSprite->vy;
            if ((pSprite->vy < 0) && (pSprite->y + pSprite->height < 0)) {
                pSprite->y = DIB_HEIGHT(pdibBkGnd);
            } else if ((pSprite->vy > 0) && (pSprite->y > DIB_HEIGHT(pdibBkGnd))) {
                pSprite->y = - (int) pSprite->height;
            }

            GetSpriteRect(pSprite, &rcPos);
            Redraw(&rcPos, NO_UPDATE);

            bChanged = TRUE;
        }

        pSprite = pSprite->pNext;
    }

    if (bChanged) {
        Redraw(&rcPos, UPDATE_SCREEN);
    }
}

void Redraw(LPRECT prcClip, BOOL bUpdate)
{
    PSPRITE pSprite, pLastSprite;
    HDC hDC;
    PDRAWRECT pDrawRect;
    RECT rcAll;

    if (prcClip) {
        AddDrawRectItem(&DrawList, prcClip);
    } else {
        if (pdibBkGnd) {
            rcAll.left = rcAll.top = 0;
            rcAll.right = DIB_WIDTH(pdibBkGnd);
            rcAll.bottom = DIB_HEIGHT(pdibBkGnd);
            AddDrawRectItem(&DrawList, &rcAll);
        }

    }

    if (bUpdate == NO_UPDATE) return;
    if (!pdibBkGnd || !hdcOffScreen) return;

    MergeDrawRectList(&DrawList);

    pLastSprite = pSpriteList;
    if (pLastSprite) {
        while (pLastSprite->pNext) pLastSprite = pLastSprite->pNext;
    }

    if (bUpdate == UPDATE_SCREEN) {
        hDC = GetDC(hwndMain);
    }

    pDrawRect = DrawList.pHead;

    while (pDrawRect) {
        RenderDIBOffScreen(pdibBkGnd, 0, 0, &(pDrawRect->rc));

        pSprite = pLastSprite;
        while (pSprite) {
            RenderSpriteOffScreen(pSprite, &(pDrawRect->rc));
            pSprite = pSprite->pPrev;
        }
    
        if (bUpdate == UPDATE_SCREEN) {
            Paint(hDC, &(pDrawRect->rc));
        }

        pDrawRect = pDrawRect->pNext;
    }

    if (bUpdate == UPDATE_SCREEN) {
        ReleaseDC(hwndMain, hDC);
    }

    EmptyDrawRectList(&DrawList);
}

void DeleteDrawRectListItem(PDRAWRECTLIST pList, PDRAWRECT pItem)
{
    PDRAWRECT pPrev, pNext;

    pPrev = pItem->pPrev;
    pNext = pItem->pNext;

    if (pNext) {
        pNext->pPrev = pPrev;
    }

    if (pPrev) {
        pPrev->pNext = pNext;
    } else {
        pList->pHead = pNext;
    }

    LocalFree((HANDLE)(pItem));
}

void EmptyDrawRectList(PDRAWRECTLIST pList)
{
    while (pList->pHead) DeleteDrawRectListItem(pList, pList->pHead);
}

void AddDrawRectItem(PDRAWRECTLIST pList, LPRECT pRect)
{
    PDRAWRECT pItem;

    pItem = (PDRAWRECT) LocalAlloc(LPTR, sizeof(DRAWRECT));
    if (pItem) {
        pItem->rc = *pRect;
        pItem->pNext = pList->pHead;
        pItem->pPrev = NULL;
        pList->pHead = pItem;
        if (pItem->pNext) {
            pItem->pNext->pPrev = pItem;
        }
    }
}

void MergeDrawRectList(PDRAWRECTLIST pList)
{
    PDRAWRECT pItem1, pItem2, pNext;
    BOOL bChanged;
    RECT rcNew;

    if (!pList || !pList->pHead) return;

    do {
        bChanged = FALSE;

        pItem1 = pList->pHead;
        while (pItem1) {

            pItem2 = pItem1->pNext;
            while (pItem2) {

                if (IntersectRect(&rcNew, &(pItem1->rc), &(pItem2->rc))) {
                    UnionRect(&(pItem1->rc), &(pItem1->rc), &(pItem2->rc));
                    pNext = pItem2->pNext;
                    DeleteDrawRectListItem(pList, pItem2);
                    bChanged = TRUE;
                    break;
                }
                pItem2 = pItem2->pNext;
            }
            if (bChanged) break;
            pItem1 = pItem1->pNext;
        }
    } while (bChanged);
}

HPALETTE CreateDIBPalette(LPBITMAPINFO lpBmpInfo)
{
    LPBITMAPINFOHEADER lpBmpInfoHdr;
    HANDLE hPalMem;
    LOGPALETTE *pPal;
    HPALETTE hPal;
    LPRGBQUAD lpRGB;
    int iColors, i;

    lpBmpInfoHdr = (LPBITMAPINFOHEADER) lpBmpInfo;
    if (!IsWinDIB(lpBmpInfoHdr)) {
        return NULL;
    }

    lpRGB = (LPRGBQUAD)((LPSTR)lpBmpInfoHdr + (WORD)lpBmpInfoHdr->biSize);
    iColors = NumDIBColorEntries(lpBmpInfo);

    if (!iColors) {
        return NULL;
    }

    hPalMem = LocalAlloc(LMEM_MOVEABLE, sizeof(LOGPALETTE) + iColors * sizeof(PALETTEENTRY));
    if (!hPalMem) {
        return NULL;
    }
    pPal = (LOGPALETTE *) LocalLock(hPalMem);
    pPal->palVersion = 0x300; // Windows 3.0
    pPal->palNumEntries = iColors; // table size
    for (i=0; i<iColors; i++) {
        pPal->palPalEntry[i].peRed = lpRGB[i].rgbRed;
        pPal->palPalEntry[i].peGreen = lpRGB[i].rgbGreen;
        pPal->palPalEntry[i].peBlue = lpRGB[i].rgbBlue;
        pPal->palPalEntry[i].peFlags = 0;
    }

    hPal = CreatePalette(pPal);
    LocalUnlock(hPalMem);
    LocalFree(hPalMem);

    return hPal;
}

HPALETTE CopyPalette(HPALETTE hSrcPal) 
{
    HANDLE hPalMem;
    LOGPALETTE *pPal;
    HPALETTE hDstPal;
    int iEntries;


    GetObject(hSrcPal, sizeof(iEntries), (LPSTR)&iEntries); // get no. of pal colors
    if (!iEntries) return NULL;

    hPalMem = LocalAlloc(LMEM_MOVEABLE, sizeof(LOGPALETTE) + iEntries * sizeof(PALETTEENTRY));
    if (!hPalMem) {
        return NULL;
    }
    pPal = (LOGPALETTE *) LocalLock(hPalMem);
    pPal->palVersion = 0x300; // Windows 3.0
    pPal->palNumEntries = iEntries; // table size
    GetPaletteEntries(hSrcPal, 0, iEntries, pPal->palPalEntry);

    hDstPal = CreatePalette(pPal);
    LocalUnlock(hPalMem);
    LocalFree(hPalMem);

    return hDstPal;
}

void SetSysPalColors(HPALETTE hPal)
{
    HANDLE hPalMem;
    LOGPALETTE *pPal;
    int iEntries;
    HDC hdcScreen;

    hPalMem = LocalAlloc(LMEM_MOVEABLE, 
                         sizeof(LOGPALETTE) + 256 * sizeof(PALETTEENTRY));
    if (!hPalMem) {
        return;
    }

    pPal = (LOGPALETTE *) LocalLock(hPalMem);
    pPal->palVersion = 0x300; // Windows 3.0
    GetObject(hPal, sizeof(iEntries), (LPSTR)&iEntries);
    pPal->palNumEntries = iEntries; // table size
    GetPaletteEntries(hPal, 0, iEntries, pPal->palPalEntry);

    hdcScreen = GetDC(NULL);
    GetSystemPaletteEntries(hdcScreen, 0, 10, pPal->palPalEntry);
    GetSystemPaletteEntries(hdcScreen, 246, 10, &(pPal->palPalEntry[246]));
    ReleaseDC(NULL, hdcScreen);

    SetPaletteEntries(hPal, 0, 256, pPal->palPalEntry);

    LocalUnlock(hPalMem);
    LocalFree(hPalMem);

}

LRESULT PaletteMessage(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) 
{
    HDC hDC;
    int i;
    HPALETTE hOldPal;


    switch (msg) {
    case WM_PALETTECHANGED:

        if ((HWND)wParam == hWnd) {
            return (LRESULT) 0; 
        }

    case WM_QUERYNEWPALETTE:

        if (hpalCurrent) {
            hDC = GetDC(hWnd);
            hOldPal = SelectPalette(hDC, hpalCurrent, 0);
            i = RealizePalette(hDC);
            ReleaseDC(hWnd, hDC);
            if (i > 0) {

                InvalidateRect(hWnd, NULL, TRUE); 
                return TRUE; 
            }
        }

        break;

    default:
        break;
    }

    return 0l;
}
