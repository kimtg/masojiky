/*
    image.c

    Sprite and Background image routines
*/

#include "global.h"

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
