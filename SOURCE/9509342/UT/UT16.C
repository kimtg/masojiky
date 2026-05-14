//
// 유니버설 썽크 16비트 DLL의 예제..
// 
// 이 DLL은 주로, 다른 16비트 DLL의 기능을 중계해서 32비트DLL과 
// 대화하는 역할을 하게 된다.

#define W32SUT_16	1

#include <windows.h>
#ifndef APIENTRY
#define APIENTRY
#endif

#include <conio.h>
#include "w32sut.h"

#define UT_MESSAGEBOX 100		

int FAR PASCAL LibMain(HANDLE hLibInst, WORD wDataSeg,
			WORD cbHeapSize, LPSTR lpszCmdLine)
{
	return(1);
}

int FAR PASCAL WEP(int bSystemExit)
{
	return (1);
}


DWORD FAR PASCAL UTInit(UT16CBPROC lpfnUT16CallBack, LPVOID lpBuf)
{
	return 1;
}


////
////

DWORD FAR PASCAL UTProc(LPVOID lpBuf, DWORD dwFunc)
{
	DWORD ret_val=0;
	
	switch (dwFunc) {
		case UT_MESSAGEBOX:
			{
			LPSTR  lpStr;
			HINSTANCE   hInst;

			hInst = (HINSTANCE) ((LPDWORD)lpBuf)[0];

			lpStr = (LPSTR)UTLinearToSelectorOffset(
			    (LPBYTE) ((LPDWORD) lpBuf) [1]);

			ret_val = MessageBox(NULL, lpStr, "Universal Thunk", MB_OK);
			return(ret_val);
			}
		default:
			break;
			
	}                                                                
	return((DWORD)-1L);
}
