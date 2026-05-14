/*
    dib.c

    DIB routines

*/

#include "global.h"

PDIB LoadDIB(LPSTR pszPath)
{
    char szFile[_MAX_PATH];
    int fd;
    OFSTRUCT os;
    BITMAPFILEHEADER BmpFileHdr;
    BITMAPINFOHEADER BmpInfoHdr;
    BITMAPCOREHEADER BmpCoreHdr;
    WORD wColors, wColorTableSize, wBytes, w;
    DWORD dwBISize, dwBitsSize, dwBytes, dwSize;
    LPBITMAPINFO pBmpInfo = NULL;
    HPSTR pBits = NULL;
    BOOL bIsPM = FALSE;
    RGBTRIPLE rgbt;
    LPRGBQUAD lpRGB;

    if (!pszPath || !lstrlen(pszPath)) {
        if (!PromptForFileName(hwndMain, 
                               hAppInstance, 
                               szFile,
                               sizeof(szFile), 
                               "Open File", 
                               szOpenFilter,
                               "dib",
                               PFFN_OPENFILE | PFFN_UPPERCASE)) {
            return NULL;
        }

    } else {

        lstrcpy(szFile, pszPath);

    }

    fd = OpenFile(szFile, &os, OF_READ);
    if (fd < 1) {
        goto $abort;
    }

    wBytes = _lread(fd, (LPSTR)&BmpFileHdr, sizeof(BmpFileHdr)); 
    if (wBytes != sizeof(BmpFileHdr)) {
        goto $abort;
    }

    if (BmpFileHdr.bfType != 0x4D42) {
        goto $abort;
    }

    wBytes = _lread(fd, (LPSTR)&BmpInfoHdr, sizeof(BmpInfoHdr)); 
    if (wBytes != sizeof(BmpInfoHdr)) {
        goto $abort;
    }

    if (BmpInfoHdr.biSize != sizeof(BITMAPINFOHEADER)) {
        if (BmpInfoHdr.biSize != sizeof(BITMAPCOREHEADER)) {
            goto $abort;
        }

        bIsPM = TRUE;

        _llseek(fd, sizeof(BITMAPFILEHEADER), SEEK_SET);

        wBytes = _lread(fd, (LPSTR)&BmpCoreHdr, sizeof(BmpCoreHdr)); 
        if (wBytes != sizeof(BmpCoreHdr)) {
            goto $abort;
        }

        BmpInfoHdr.biSize = sizeof(BITMAPINFOHEADER);
        BmpInfoHdr.biWidth = (DWORD) BmpCoreHdr.bcWidth;
        BmpInfoHdr.biHeight = (DWORD) BmpCoreHdr.bcHeight;
        BmpInfoHdr.biPlanes = BmpCoreHdr.bcPlanes;
        BmpInfoHdr.biBitCount = BmpCoreHdr.bcBitCount;
        BmpInfoHdr.biCompression = BI_RGB;
        BmpInfoHdr.biSizeImage = 0;
        BmpInfoHdr.biXPelsPerMeter = 0;
        BmpInfoHdr.biYPelsPerMeter = 0;
        BmpInfoHdr.biClrUsed = 0;
        BmpInfoHdr.biClrImportant = 0;

    }

    wColors = NumDIBColorEntries((LPBITMAPINFO) &BmpInfoHdr);
    wColorTableSize = wColors * sizeof(RGBQUAD);
    dwBitsSize = BmpFileHdr.bfSize - BmpFileHdr.bfOffBits;
    dwBISize = (DWORD) sizeof(BITMAPINFOHEADER)    
           + (DWORD) wColorTableSize;
    dwSize = dwBISize + dwBitsSize;

    if (dwSize > 65536L) {
    }

    pBmpInfo = (LPBITMAPINFO) ALLOCATE(dwSize);
    if (!pBmpInfo) {
        goto $abort;
    }

    hmemcpy((HPSTR) pBmpInfo, (HPSTR) &BmpInfoHdr, sizeof(BITMAPINFOHEADER));

    if (bIsPM == FALSE) {
        wBytes = _lread(fd,
                        ((LPSTR) pBmpInfo) + sizeof(BITMAPINFOHEADER),
                        wColorTableSize);
    
        if (wBytes != wColorTableSize) {
            goto $abort;
        }

    } else {
        lpRGB = (LPRGBQUAD) ((LPSTR) pBmpInfo + sizeof(BITMAPINFOHEADER));
        for (w=0; w<wColors; w++) {
            wBytes = _lread(fd, (LPSTR) &rgbt, sizeof(RGBTRIPLE));
            if (wBytes != sizeof(RGBTRIPLE)) {
                goto $abort;
            }
            lpRGB->rgbBlue = rgbt.rgbtBlue;
            lpRGB->rgbGreen = rgbt.rgbtGreen;
            lpRGB->rgbRed = rgbt.rgbtRed;
            lpRGB->rgbReserved = 0;
            lpRGB++;
        }
    }

    pBits = (LPSTR) pBmpInfo 
          + sizeof(BITMAPINFOHEADER)
          + wColors * sizeof(RGBQUAD);

    _llseek(fd, BmpFileHdr.bfOffBits, SEEK_SET);

    dwBytes = _hread(fd, pBits, dwBitsSize);
    if (dwBytes != dwBitsSize) {
        goto $abort;
    }

    _lclose(fd);

    if (pBmpInfo->bmiHeader.biBitCount != 8) {
        Message(0, "%u bit DIBs are not supported", (UINT)pBmpInfo->bmiHeader.biBitCount);
        goto $abort;
    }

    if (pBmpInfo->bmiHeader.biCompression != BI_RGB) {
        Message(0, "Compressed (RLE) DIBs are not supported");
        goto $abort;
    }

    return (PDIB) pBmpInfo;


$abort: 

    if (pBmpInfo) FREE(pBmpInfo);
    if (fd >= 1) _lclose(fd);

    Message(0, "Unable to load file");

    return NULL;
}

void DeleteDIB(PDIB pDIB)
{
    if (!pDIB) return;

    FREE(pDIB);

}

BOOL IsWinDIB(LPBITMAPINFOHEADER pBIH)
{
    if (pBIH->biSize != sizeof(BITMAPINFOHEADER)) {
        return FALSE;
    }
    return TRUE;
}

HPSTR GetDIBPixelAddress(PDIB pDIB, int x, int y)
{
    HPSTR p;
    long lWidth;

    if ((x < 0)
    || (y < 0)
    || (x >= DIB_WIDTH(pDIB)) 
    || (y >= DIB_HEIGHT(pDIB))) {
        return NULL;
    }

    lWidth = DIB_STORAGEWIDTH(pDIB);

    p = (HPSTR) DIB_PBITS(pDIB);
    p += (long)(DIB_HEIGHT(pDIB)-y-1) * lWidth + (long)x;

    return p;
}

BYTE GetDIBPixelValue(PDIB pDIB, int x, int y)
{
    HPSTR p;

    p = GetDIBPixelAddress(pDIB, x, y);

    if (!p) {

        return 0;
    }

    return *p;
}

COLORREF GetDIBPixelColor(PDIB pDIB, int x, int y)
{
    BYTE value;
    RGBQUAD quad;
    COLORREF clr;

    value = GetDIBPixelValue(pDIB, x, y);
    quad = (DIB_PCLRTAB(pDIB))[value];
    clr = RGB(quad.rgbRed, quad.rgbGreen, quad.rgbBlue);

    return clr;
}

WORD NumDIBColorEntries(LPBITMAPINFO lpBmpInfo) 
{
    LPBITMAPINFOHEADER lpBIH;
    LPBITMAPCOREHEADER lpBCH;
    WORD wColors, wBitCount;

    if (!lpBmpInfo) {
        return 0;
    }

    lpBIH = &(lpBmpInfo->bmiHeader);
    lpBCH = (LPBITMAPCOREHEADER) lpBIH;

    if (IsWinDIB(lpBIH)) {
        wBitCount = lpBIH->biBitCount;
    } else {
        wBitCount = lpBCH->bcBitCount;
    }

    switch (wBitCount) {
    case 1:
        wColors = 2;
        break;
    case 4:
        wColors = 16;
        break;
    case 8:
        wColors = 256;
        break;
    case 24:
    default:
        wColors = 0;
        break;
    }

    if (IsWinDIB(lpBIH)) {
        if (lpBIH->biClrUsed != 0) {
            wColors = (WORD)lpBIH->biClrUsed;
        }
    }

    return wColors;
}

PDIB CreateCompatibleDIB(PDIB pOld)
{
    PDIB pNew;

    pNew = ALLOCATE(SIZE(pOld));

    if (!pNew) {
        return NULL;
    }

    _fmemcpy(pNew,
             pOld, 
             DIB_BISIZE(pOld));

    return pNew;
}

void MapDIBColorTable(PDIB pdibObj, PDIB pdibRef)
{
    PDIB pdibOS;
    LPRGBQUAD pqOS, pqR;
    HDC hdcDIB;
    HPBYTE pBitsS, pBitsD;
    long lScanS;

    pdibOS = CreateCompatibleDIB(pdibObj);
    if (!pdibOS) return;

    pqOS = DIB_PCLRTAB(pdibOS);
    pqR = DIB_PCLRTAB(pdibRef);
    _fmemcpy(pqOS, pqR, 256 * sizeof(RGBQUAD));

    hdcDIB = CreateDC("DIB", NULL, NULL, (LPSTR)pdibOS);
    if (!hdcDIB) {
        return;
    }

    StretchDIBits(hdcDIB,
                0,                      // dest x
                0,                      // dest y
                DIB_WIDTH(pdibOS),      // dest width
                DIB_HEIGHT(pdibOS),     // dest height
                0,                      // src x
                0,                      // src y
                DIB_WIDTH(pdibObj),     // src width
                DIB_HEIGHT(pdibObj),    // src height
                DIB_PBITS(pdibObj),     // bits
                DIB_PBI(pdibObj),       // BITMAPINFO
                DIB_RGB_COLORS,
                SRCCOPY);               // rop
                
    pBitsS = DIB_PBITS(pdibOS);
    pBitsD = DIB_PBITS(pdibObj);

    lScanS = DIB_STORAGEWIDTH(pdibOS);

    hmemcpy(pBitsD, pBitsS, lScanS * DIB_HEIGHT(pdibOS));

    DeleteDC(hdcDIB);
    DeleteDIB(pdibOS);
}
