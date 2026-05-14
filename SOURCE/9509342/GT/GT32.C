// Generic Thunk 32Bit DLL Sample
#include <windows.h>
#include <stdio.h>

BOOL WINAPI DllMain( HANDLE hDLL, DWORD dwReason, LPVOID lpReserved )
{
   switch (dwReason)
   {
      case DLL_PROCESS_ATTACH:
         break;

      case DLL_THREAD_ATTACH:
         break;

      case DLL_THREAD_DETACH:
         break;

      case DLL_PROCESS_DETACH:
         break;
   }

   return TRUE;
}


void WINAPI GTMessageBox32( LPTSTR lpString , HANDLE hWnd)
{
   MessageBox( hWnd, lpString, "GT32 DLL Message", MB_OK );
}
