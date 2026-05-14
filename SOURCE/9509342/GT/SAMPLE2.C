/*
   sample2.c

   To Describe Generic Thunk Functions How to work in real
   application 

   (C) 1995 by Stjohn and gives give full permission to 
   copy, modify, use this code as described in GPL.

   이코드의 저작권은 GPL규약을 따릅니다. 즉, 이코드의 저작권은 
   류성준에게 있으며, 이 코드를 이용하거나,수정할 수 있는 모든 
   권리를 모두에게 부여합니다.

   이 코드는 Visual C++ 1.52에서 컴파일된 16비트 Windows용 
   Code로써, Windows 95와 Windows NT에서 사용할 수 있습니다.
*/

#include <windows.h>

typedef void (FAR PASCAL *GTMESSAGEBOX32)(LPSTR);

DWORD ghLib;
GTMESSAGEBOX32 Proc;

LRESULT WINAPI MainWndProc( HWND, UINT, WPARAM, LPARAM );

// DEF파일에서 아래 펑션들을 Kernel.DLL에서 직접 IMPORT해줘야 한다.
DWORD FAR PASCAL LoadLibraryEx32W( LPCSTR, DWORD, DWORD );
BOOL FAR PASCAL FreeLibrary32W( DWORD );
DWORD FAR PASCAL GetProcAddress32W( DWORD, LPCSTR );
DWORD FAR PASCAL CallProc32W( DWORD, DWORD, LPVOID, DWORD, DWORD );

int PASCAL WinMain( HINSTANCE hInstance,
		    HINSTANCE hPrevInstance,
		    LPSTR lpszCmdLine,
		    int nCmdShow )
{
   WNDCLASS wc;
   MSG msg;
   HWND hWnd;
   DWORD temp;

   if( NULL == (ghLib = LoadLibraryEx32W( "GT32.DLL", NULL, 0 )) ) {
      MessageBox( NULL, "Cannot load GT32.DLL", "sample2", MB_OK );
      return 0;
   }

   hWnd = NULL;
   Proc = (GTMESSAGEBOX32) GetProcAddress32W( ghLib, "GTMessageBox32" );
   if( Proc != NULL ) {
       temp = (DWORD) hWnd | 0xffff0000;
       CallProc32W( (DWORD) "Hello, World", (DWORD) temp, Proc, 2, 2 );
   }
   else 
	MessageBox( NULL, "Cannot call DLL function", "sample2", MB_OK );

   FreeLibrary32W( ghLib );
   return 0;
}

