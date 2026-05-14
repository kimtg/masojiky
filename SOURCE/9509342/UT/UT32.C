/* 
Universal Thunk 예제 
-------------------
각각 <리스트 1>부터 <리스트 5>까지이다.
sample1.c : 32비트 프로그램으로 UT를 쓰는 예제 메인 프로그램
ut32.c    : 32비트 UT쪽 DLL
ut16.c    : 16비트 UT쪽 DLL
ut16.def  : 16비트 모듈 정의 파일
ut32.def  : 32비트 ut쪽 정의 파일

Generic Thunk 예제 
-------------------
각각 <리스트 7>부터 <리스트 12>까지이다. 
sample2.c : 16비트 프로그램으로 GT를 쓰는 예제 메인 프로그램
sample2.def: 16비트 모듈정의 파일
gt32.c     : 32비트 GT DLL
gt32.def   : 32비트 GT쪽 모듈정의 파일

*/
//
//      for Universal Thunking for Utility ...
//      originally written for HWP 3.0 by Kim jong won
//
//      rewritten substantially by stjohn for HTEX 1.5

#define W32SUT_32

#include <windows.h>
#ifndef APIENTRY
#define APIENTRY
#endif

#include <conio.h>
#include "w32sut.h"

#define UT_MESSAGEBOX 100

#define DllExport __declspec( dllexport) 

/*------------------------------------------------------------------
*                               16 bit UT function, for WINNLS.DLL
*-----------------------------------------------------------------*/

typedef DWORD (WINAPI * UT32PROC)(LPVOID lpBuff, DWORD dwUserDefined, LPVOID *lpTranslationList);
typedef BOOL (WINAPI * PUTREGISTER) (HANDLE hModule, LPCSTR lpsz16BitDLL, LPCSTR lpszInitName,
				LPCSTR lpszProcName, UT32PROC * ppfn32Thunk, FARPROC pfnUT32Callback, LPVOID lpBuff);
typedef VOID (WINAPI * PUTUNREGISTER) (HANDLE hModule);

// for later...
BOOL WINAPI UTRegister(HANDLE hModule, LPCSTR lpsz16BitDLL, LPCSTR lpszInitName, LPCSTR lpszProcName,
			UT32PROC * ppfn32Thunk, FARPROC pfnUT32Callback, LPVOID lpBuff);
VOID WINAPI UTUnRegister(HANDLE hModule);

static BOOL InitUT16DLL(HINSTANCE hInst);
static void FreeUT16DLL(HINSTANCE hInst);

BOOL WINAPI UTMessageBox32(HINSTANCE hInst, char* str);	// One to Export 

static UT32PROC         pfnUTProc = NULL;
static PUTREGISTER      pUTRegister = NULL;
static PUTUNREGISTER    pUTUnRegister = NULL;
static UT32PROC thunk;
static int      isreg = 0;

				  
BOOL WINAPI     DllInit(HINSTANCE inst, DWORD reason, LPVOID junk)
{
	BOOL ret_val=FALSE;
	switch (reason) { 

		case DLL_PROCESS_ATTACH:
			if (isreg++)
				break;

			// 16비트 DLL의 초기화과정이 필요하면 여기서 해낸다.
			//
			ret_val = InitUT16DLL(inst);
			return ret_val;

		case DLL_PROCESS_DETACH:
			if (--isreg)
				break;
			
			// 16비트 DLL의 종료과정이 필요하면 여기서 해낸다.
			//
			FreeUT16DLL(inst);
			break;
		default:
			break;
	}
	return TRUE;
}

static BOOL InitUT16DLL(HINSTANCE hInst)
{
	BOOL            ret_val;
	HMODULE		hKernel32;

	// Kernel32.dll의 핸들은 이미 메모리상에 있으므로, 
	// 굳이 LoadLibrary로 얻어낼 필요가 없다.
	hKernel32 = GetModuleHandle("kernel32.dll");	
	pUTRegister = (PUTREGISTER)GetProcAddress(hKernel32, "UTRegister");
	if (!pUTRegister) 
		return FALSE;

	pUTUnRegister = (PUTUNREGISTER)GetProcAddress(hKernel32, "UTUnRegister");
	if (!pUTUnRegister) 
		return FALSE;

	ret_val  = (*pUTRegister)(hInst, "UT16.DLL", "UTInit", "UTProc", &pfnUTProc, NULL, NULL);
	if (!ret_val)           // UT가 실패한 경우 
			return FALSE;

	return ret_val;
}

// UT UnRegister in close time
static void FreeUT16DLL(HINSTANCE hInst)
{
	if (pUTUnRegister)
		(*pUTUnRegister)(hInst);
}

BOOL WINAPI UTMessageBox32(HINSTANCE hInst, char* str)
{
	DWORD Args[2];
	PVOID TransList[1];
	BOOL ret_val;

#ifdef _DEBUG
	{
	char szTemp[256];

	wsprintf(szTemp, "ut32:hInst = %4x\n", (DWORD) hInst);
	OutputDebugString(szTemp);
	wsprintf(szTemp, "ut32:str = '%s'\n", str);
	OutputDebugString(szTemp);
	}
#endif
	Args[0] = (DWORD)hInst;
	Args[1] = (DWORD)str;
	TransList[0] = 0;
	ret_val = (*pfnUTProc)(Args, UT_MESSAGEBOX, TransList);
	return ret_val;
}
