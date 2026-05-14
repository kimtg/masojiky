/*
   sample1.c

   To Describe Thunk Functions How to work in real
   application 

   (C) 1995 by Stjohn and gives give full permission to 
   copy, modify, use this code as described in GPL.

   이코드의 저작권은 GPL규약을 따릅니다. 즉, 이코드의 저작권은 
   류성준에게 있으며, 이 코드를 이용하거나,수정할 수 있는 모든 
   권리를 모두에게 부여합니다.

   이 코드는 Visual C++ 2.0에서 컴파일된 32비트 Windows용 
   Code로써, Win 32s on Windows 3.1에서 사용할 수 있습니다.
*/

#include        <windows.h>
#include        <string.h>
#define    LANGUNKNOWN      0
#define    LANGKOREAN       1
#define    LANGJAPANESE     2
#define    LANGENGLISH      3
#define    LANGCHINESE      4
#define    LANGTAIWAN       5

#define    WIN_UNKNOWN      0
#define    WIN_32S          1
#define    WIN_NT35         2
#define    WIN_95           3
#define    WIN_NT31         4

// Global variables

int     WinLanguage=LANGUNKNOWN;
int     Win32System=WIN_UNKNOWN;
DWORD   MajorVersion=0;
DWORD   MinorVersion=0;
DWORD   BuildNumber=0;
char    szMessage[256];
char    szLang[256];
char    szSystem[256];
char    appname[]="Sample1";
int CheckWinLanguage(void);
int CheckWin32System(void);
typedef BOOL (*LPFNGETVERSIONEX) (LPOSVERSIONINFO);
// To Call MessageBox in through Thunk
BOOL (WINAPI *TMessageBox32)(HINSTANCE hInst, char* str);
HMODULE hUTinst;

// WinMain function.
int PASCAL      WinMain(HINSTANCE inst, HINSTANCE previnst, LPSTR cmdln, int cmdshow)
{
    MSG     msg;
    HWND    wnd;


    // 어떤 작업이던지 시작하기전에 현재 실행된 환경이 어느 환경인지부터
    // 먼저 정확히 체크한다.

    Win32System = CheckWin32System();
	// 엉뚱한 곳으로 점프하는 일이 없도록 펑션포인터를 미리
	// NULL로 초기화시켜 놓는다.
	TMessageBox32 = NULL;

    // 어떤 WIN32시스템에서 실행시켰는지에 따라 달라지는 사항은
    // IME관련 함수를 부를때나 16비트 DLL을 로딩할 때등인데, 
    // 여기서 해당 부분별로 Universal Thunking 이나 Generic Thunking
    // 등을 이용하겠지만, 여기서는 역시 메시지만 보이도록 하자.

    switch(Win32System)
    {
    case   WIN_32S:
		// 유니버설 썽크를 이용해서, 16비트 DLL을 불러 출력한다.
		{

		hUTinst = LoadLibrary("ut32.dll");
		if (hUTinst == NULL) {
	        wsprintf(szMessage, "Cannot find ut32.dll!");
    		MessageBox (NULL,
        	      (LPCTSTR) szMessage,
            	  (LPCTSTR) appname,
              	MB_OK | MB_ICONEXCLAMATION);
        	return FALSE;
			}

     		TMessageBox32 = (void*)GetProcAddress(hUTinst, "UTMessageBox32");
		}
        break;
    default:
	MessageBox(inst, "Not an win32s System", "Sample", MB_OK);
        return 0;
    }

       if (TMessageBox32) 
		(*TMessageBox32) (inst, "Hello, World");


	FreeLibrary(hUTinst);

    return 0;
    
}


/* 
 * Check Windows Language
 *
 * 윈도우즈의 언어를 참조하는 방법 
 * 
 * 방법 1: 
 * Windows 3.1에서 win.ini파일의 [intl] 섹션의 sCountry를 참조하는 방법이 있다. 
 * 그러나, 이 방법은 제어판에서 국가표시를 바꿀 수가 있기 때문에 맞지 않을 수가 있다.
 * Win95에서도 적용된다.  그러나, Windows NT에서는 win.ini에 이런 내용을 적지 않는다.
 * win95에서는 Win3.1과의 호환성을 위해 남겨 두었지만, 새로운 32비트 응용프로그램은
 * 모두 Registry를 이용하도록 하고 있다.
 * 방법 2:
 * Windows 3.1에서는 setup.inf의 [data] 섹션에서 deflang을 참조하는 방법이 있다.
 * Windows 3.1에서는 가장 정확한 방법이다.  setup.inf는 system디렉토리에 있다.
 * 그러나, windows 95나 NT등에서 사용할 수 없고, setup.inf를 읽는 루틴은 새로 만들어야 한다.
 * 방법 3:
 * Version Stamp를 이용하는 방법이다.  Windows 3.1이후로는 모든 DLL에 Version Info가 
 * 들어가게 되어 있는데, 이 내용을 읽는 방법이다.
 * 이것이 여기에서 사용한 방법이다.  그러나, 어떤 DLL을 읽을 것인지가 문제가 된다.  
 * Win32s에서는 최근 버전에서는 Kernel32.dll이 없어지고 User32.dll로 통합되는등 
 * 계속 변화하고 있어서 버전별로 어떤 파일을 읽을지가 틀려진다.  또 하나, Win32s에서 이 방법을
 * 사용하지 않은 이유는 한글버전의 Win32s등이 발표되지 않는데 있다. (일본어판 Win32s는 
 * 계속 발표되고 있다.)   그래서 한글윈도우3.1에 영문용 Win32s를 깔고 이 API를 부를경우,
 * 영문으로 인식된다.
 * 
 */
int CheckWinLanguage(void)
{
    int ret_val = LANGUNKNOWN;
    DWORD size = 0;
    char *versioninfo, *lpversioninfo;
    DWORD idLang, idCharSet;
    UINT  len;

    
    if (Win32System == WIN_NT35 || Win32System == WIN_95) {
        size = GetFileVersionInfoSize("SHELL32.DLL", NULL);
        versioninfo = malloc(sizeof(size));
        GetFileVersionInfo("SHELL32.DLL", 0, size, versioninfo);
        VerQueryValue(versioninfo, "\\VarFileInfo\\Translation", &lpversioninfo, &len);
        idLang = *((WORD *) lpversioninfo);
        idCharSet = *((WORD *) lpversioninfo +2);
    
        // VerLanguageName() API를 쓰는게 더 낳을수도 있다.
        switch(idLang)
        {
        case 0x412:
            ret_val = LANGKOREAN;
            break;
        case 0x411:
            ret_val = LANGJAPANESE;
            break;
        case 0x404:
            ret_val = LANGTAIWAN;
            break;
        case 0x804:
            ret_val = LANGCHINESE;
            break;
        case 0x409: // US
        case 0x809: // UK
            ret_val = LANGENGLISH;
            break;
        default:
            ret_val = LANGUNKNOWN;
        }
    } else if (Win32System == WIN_32S) {
        char szTemp[MAX_PATH];
        // 예전에 박은식의 tinclock.c에서 사용했던 것처럼, 
        // system.ini의 [boot.description]에서 language.dll=을 읽기로 한다.
        // 이 부분은 제어판에서 변경해도 바뀌지 않으니까...
        // 그런데, 시간이 없어서 중국어버전과 대만버전의 윈도우즈 3.1을 다시 
        // 깔아서 그 부분은 넣지 못했다.

        GetPrivateProfileString("boot.description", "language.dll", "not found",
            szTemp, sizeof(szTemp), "system.ini");
        if (!strncmp(szTemp, "english", 5))
            ret_val = LANGENGLISH;
        else if (!strncmp(szTemp, "korean", 6))
            ret_val = LANGKOREAN;
        else if (!strncmp(szTemp, "japanese", 8))
            ret_val = LANGJAPANESE;
        else
            ret_val = LANGUNKNOWN;
    }
    
        return ret_val;
}

int CheckWin32System(void)
{
  DWORD             dwGetVer;
  HMODULE           hKernel32;
  OSVERSIONINFO     ver;
  LPFNGETVERSIONEX  lpfnGetVersionEx;
  int               ret_val = WIN_UNKNOWN;

  // GetVersion()함수를 부른다.
  dwGetVer = GetVersion();
  if (!(dwGetVer & 0x80000000))
  {
     //  최상위 비트가 세팅되어 있으면, NT이다. 
     // NT 3.5에서는 GetVersion에서 버전넘버도 함께 돌려준다.
     // 어쨌든 NT 3.5이후의 버전임이 확실하다.
     ret_val = WIN_NT35;
  }
  else if (LOBYTE(LOWORD(dwGetVer))< 4)
  {
    // 최하위 바이트가 0-3 이면, WIN32s일 가능성이 있다.
    // 물론, 이방식을 지원하는 Win32s는 1.15이후의 버전이다.
    // 그 이전 버전의 Win32s는 다시 체크해야 한다.
    ret_val = WIN_32S;
  }
  else {
     // Windows 95 is loaded
     // Note, GetVersion will also return version number on Windows 95
     ret_val = WIN_95;
  }

  hKernel32 = GetModuleHandle("Kernel32");
  if (hKernel32)
  {
    lpfnGetVersionEx = (LPFNGETVERSIONEX)GetProcAddress(hKernel32,"GetVersionExA");
    if (lpfnGetVersionEx)
        {
        ver.dwOSVersionInfoSize = sizeof(OSVERSIONINFO);
        if ((*lpfnGetVersionEx)((LPOSVERSIONINFO) &ver)) {
              MajorVersion = ver.dwMajorVersion;
              MinorVersion = ver.dwMinorVersion;
              BuildNumber = (WORD) ver.dwBuildNumber;
              }
        }
    else
        {
        // GetVersion()함수만 있고, GetVersionEx()  함수가 존재하지 않는 경우라면
        // 두가지 경우가 있다.
        // 1. NT에서는 NT 3.1버전일 가능성이 있다.  왜냐하면, GetVersionEx()함수는
        //    NT3.5이후에만 implement되었기 때문이다.
        // 2. Windows 3.1이라면, Win32s 1.0이나 1.1과 같은 초기버전이 세팅되었을 것이다.
        //
        // 구현: 여기서는 NT 3.1과 Win3.1을 구별할 수 있는 확실한 방법을 찾지 못했다....
        // 필자는 무조건 새버전으로 업그레이드하라는 메시지만 보이고 마는데..
        // 하지만 Windows 3.1이 확실하다면, 16비트쪽으로 Universal Thunking을 이용해 
        // Thunk down한다음, 
        // 
        // hWin32sys = LoadLibrary("W32SYS.DLL");
        // if (hWin32sys > HINSTANCE_ERROR) {
        //    pfnInfo = GetProcAddress(hWin32sys, "GETWIN32SINFO");
        //    if (pfnInfo) {
        //      Win32s 1.1이후 버전
        //      }
        // else {
        //      그 아득한 고대의 Win32s 1.0 
        //      }
        // 하는 식으로 구분하면 된다.

        ret_val = WIN_UNKNOWN;
        MessageBox(NULL, 
            "Can't find which system you want to run this program!\r\n"
            "If this is Windows NT 3.1 system, upgrade to Windows NT 3.5!\r\n"
            "Or If it is Win32s, upgrade to lastest version!", 
            appname, MB_OK | MB_ICONEXCLAMATION);

        }
    }
  
  return (ret_val);

}


#if 0
    // 이 함수는 16비트쪽으로 Thunking했을때, 사용할 수 있는 
    // Win32s 1.0과 1.1이후의 버전들을 구별하는 부분이다.
    // 32비트 프로그램이라도 대부분 호환성을 위해 설치프로그램은
    // 16비트로 작성하는 경우가 많은데, 그때 사용할 수 있는 
    // 함수이다.
    // 16비트쪽 코드에서만 사용하기 때문에 여기서는 if 0로 
    // 묶어 놓았다.
BOOL FAR PASCAL IsWin32sLoaded(LPSTR szVersion)
{
    BOOL              fWin32sLoaded = FALSE;
    FARPROC           pfnInfo;
    HANDLE            hWin32sys;
    WIN32SINFO        Info;

    hWin32sys = LoadLibrary("W32SYS.DLL");

    if (hWin32sys > HINSTANCE_ERROR) {
        pfnInfo = GetProcAddress(hWin32sys, "GETWIN32SINFO");
        if (pfnInfo) {
            // Win32s version 1.1 is installed
            if (!(*pfnInfo)((LPWIN32SINFO) &Info)) {

                fWin32sLoaded = TRUE;
                wsprintf(szVersion, "%d.%d.%d.0",
                         Info.bMajor, Info.bMinor, Info.wBuildNumber);
            } else
                fWin32sLoaded = FALSE;    // Win32s VxD not loaded.
        } else {
            // Win32s version 1.0 is installed.
            fWin32sLoaded = TRUE;
            lstrcpy( szVersion, "1.0.0.0" );
        }
        FreeLibrary( hWin32sys );
    } else                                // Win32s not installed.
        fWin32sLoaded = FALSE;


    return fWin32sLoaded;
}

#endif
