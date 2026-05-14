
#include <windows.h>
// #include <commdlg.h>
#include <direct.h>
#include <stdio.h>
#include <stdlib.h>
#include "opendlg.h"

LONG APIENTRY MainDlgProc(HWND hwnd, UINT message, UINT wParam, LONG lParam);
BOOL APIENTRY OpenDlgProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam);
BOOL MyGetOpenFileName(HWND hwnd, char* fileName);
DWORD WINAPI FileAddProc(LPVOID hwnd);

HANDLE 	hInst;
BOOL	fDirectory = TRUE;
HANDLE  hThread = NULL;
char    szNewPath[_MAX_PATH];

int APIENTRY WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance,
                     LPSTR lpCmdLine, int nCmdShow)
{
	int ret;

    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);
    UNREFERENCED_PARAMETER(nCmdShow);

    hInst = hInstance;

    ret = DialogBox(hInstance, "TestOpenDlg", NULL, (DLGPROC)MainDlgProc);
    return ret;
}

VOID doCreate (HWND hwnd)
{
    char buffer[MAXCHARS];
    char bufferLB[MAXCHARS];
    STARTUPINFO          sui;
    PROCESS_INFORMATION  pi;
    DWORD ret;

    buffer[0] = 0;

    if (!MyGetOpenFileName(hwnd, buffer))
		return;

    /* set up the STARTUPINFO structure,
     *  then call CreateProcess to try and start the new exe.
     */
    sui.cb               = sizeof (STARTUPINFO);
    sui.lpReserved       = 0;
    sui.lpDesktop        = NULL;
    sui.lpTitle          = NULL;
    sui.dwX              = 0;
    sui.dwY              = 0;
    sui.dwXSize          = 0;
    sui.dwYSize          = 0;
    sui.dwXCountChars    = 0;
    sui.dwYCountChars    = 0;
    sui.dwFillAttribute  = 0;
    sui.dwFlags          = 0;
    sui.wShowWindow      = 0;
    sui.cbReserved2      = 0;
    sui.lpReserved2      = 0;

    /**********************************************/
    ret = CreateProcess (buffer, NULL, NULL, NULL,
                   FALSE, DETACHED_PROCESS,
                   NULL, NULL, &sui, &pi );
    /**********************************************/


    if (ret == TRUE){
      /* Put the data about the new process in the list box. */
      wsprintf (bufferLB, "%08lx \t%08lx \t%d  \t%d \t%s",
                  (LONG) pi.hProcess,    (LONG) pi.hThread,
                  (DWORD)pi.dwProcessId, (DWORD)pi.dwThreadId, buffer);
      SendDlgItemMessage (hwnd, DID_LISTBOX, LB_ADDSTRING, 0, (LONG) bufferLB);
    } else {
      /* report failure to the user. */
      ret = GetLastError ();
      sprintf (buffer, "0x%lx", (int)ret);
      MessageBox (hwnd, buffer, "GetLastError...", MB_ICONSTOP | MB_OK);
    }

    return;
}


VOID doTerminate(HWND hwnd)
{
    char buffer [MAXCHARS];
    int  sel;
    DWORD ret;
    HANDLE hProcess;

    sel= SendDlgItemMessage (hwnd, DID_LISTBOX, LB_GETCURSEL, 0, 0);
    if (sel == LB_ERR) {
      	MessageBox (hwnd, "No listbox item is selected.",
                  	"Incorrect use", MB_ICONSTOP | MB_OK);
      	return;
    }
    SendDlgItemMessage (hwnd, DID_LISTBOX, LB_GETTEXT, sel, (LONG)buffer);

    /* pick the process handle out of the string. */
    sscanf (buffer, "%lx", &hProcess);

    /**********************************************/
    ret = TerminateProcess (hProcess, 0);
    /**********************************************/

    if (ret == TRUE){
      	SendDlgItemMessage (hwnd, DID_LISTBOX, LB_DELETESTRING, sel, 0);
    } else {
      	ret = GetLastError ();
      	sprintf (buffer, "0x%lx", (int)ret);
      	MessageBox (hwnd, buffer, "GetLastError...", MB_ICONSTOP | MB_OK);
    }

  	return ;
}

LONG APIENTRY MainDlgProc(HWND hwnd, UINT message, UINT wParam, LONG lParam)
{
  	UNREFERENCED_PARAMETER(lParam);

  	switch (message) {
    	case WM_INITDIALOG: {
      		DWORD  tabs[4];

      		tabs[0] =           (WORD)(sizeof("00000000 ") *4);
      		tabs[1] = tabs[0] + (WORD)(sizeof("00000000 ") *4);
      		tabs[2] = tabs[1] + (WORD)(sizeof("dwProcessID ") *4);
      		tabs[3] = tabs[2] + (WORD)(sizeof("dwThreadID ") *4);

      		SendDlgItemMessage (hwnd, DID_LISTBOX, LB_SETTABSTOPS, 4, (LONG) tabs);
      		SendDlgItemMessage (hwnd, DID_HEADER,  LB_SETTABSTOPS, 4, (LONG) tabs);

      		SendDlgItemMessage (hwnd, DID_HEADER,  LB_ADDSTRING,   0, (LONG)
            		"hProcess \thTread \tdwProcessID \tdwThreadID \tImage file");

    	}
		return TRUE;

    	case WM_SYSCOMMAND:
      		if (wParam == SC_CLOSE) {
        		EndDialog (hwnd, TRUE);
        		return TRUE;
      		} else
        		return FALSE;
    	break;


    	case WM_COMMAND:
	      	if (LOWORD(wParam)==DID_LISTBOX)
				return TRUE;
      		switch (LOWORD(wParam)) {
        		case DID_CREATE :
					doCreate (hwnd);
					break;
        		case DID_TERMINATE :
					doTerminate(hwnd);
					break;
      		} 
      		return TRUE;
    	break; 					// end WM_COMMAND 

	    default:
			return FALSE;
  	} 							// end switch(message) 
  	return 0;
}

void RefreshListBoxes(HWND hwnd)
{
	char    szPath[_MAX_PATH];
	char    szDrive[_MAX_DRIVE];
	char	szDir[_MAX_DIR];
	char	szFileName[_MAX_FNAME];
	char	szExt[_MAX_EXT];
	DWORD   ID;

	SendDlgItemMessage(hwnd, ID_LISTBOX, LB_RESETCONTENT, 0, 0);
	GetWindowText(GetDlgItem(hwnd, ID_EDIT), szPath, sizeof(szPath));
    fDirectory = TRUE;
	_splitpath(szPath, szDrive, szDir, szFileName, szExt);
	if (!szDir[0]) {
		GetCurrentDirectory(sizeof(szPath), szPath);
		if (szDir[0] != '\\')
			strcat(szPath, "\\*.exe");
		else
			strcat(szPath, "*.exe");
		strcpy(szNewPath, szPath);
	} else {
		_makepath(szNewPath, szDrive, szDir, NULL, NULL);
		SetCurrentDirectory(szNewPath);
		strcat(szNewPath, "\\*.exe");
	}

	hThread = CreateThread(NULL, 0, FileAddProc, (LPVOID)hwnd, 0, &ID);

	if (!hThread)
		GetLastError();
	return;

}

DWORD WINAPI FileAddProc(LPVOID hwnd)
{
	WIN32_FIND_DATA ffd;
	HANDLE 	hFile, res;

	hFile = res = FindFirstFile((char*) szNewPath, &ffd);
	if (res == INVALID_HANDLE_VALUE) 
		ExitThread(0);

	while (res) {
		if (!(ffd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
			SendMessage(GetDlgItem((HWND)hwnd, ID_LISTBOX), LB_ADDSTRING, 0, ffd.cFileName);
		}
		res = FindNextFile(hFile, &ffd) ;
	}
	FindClose(hFile);
	ExitThread(1);
}

BOOL MyGetOpenFileName(HWND hwnd, char* fileName)
{
    return DialogBoxParam(hInst, "Open", hwnd, (DLGPROC)OpenDlgProc, (LPARAM)fileName);
}

BOOL APIENTRY OpenDlgProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
static 	char *szPath;
		char szSel[_MAX_PATH];
		DWORD status;

	switch (message) {
		case WM_INITDIALOG:
			fDirectory = TRUE;
			szPath = (char*)lParam;
			SetFocus(GetDlgItem(hDlg, ID_EDIT));
			SetWindowText(GetDlgItem(hDlg, ID_EDIT), "*.*");
			SendMessage(hDlg, WM_COMMAND, IDOK, 0);
			return FALSE;

		case WM_COMMAND:
			switch (LOWORD(wParam)) {
				case IDOK:
 					GetExitCodeThread(hThread, &status);
					if (status == STILL_ACTIVE)
						TerminateThread(hThread, 0);

					GetDlgItemText(hDlg, ID_EDIT, szPath, _MAX_PATH);
					if (strchr(szPath, '*') || strchr(szPath, '?')) {
					 	RefreshListBoxes(hDlg);
						SendDlgItemMessage(hDlg, ID_EDIT, EM_SETSEL, 0, -1);
						return TRUE;
					}
					if (fDirectory) {
						RefreshListBoxes(hDlg);
						return TRUE;
					}
					EndDialog(hDlg, TRUE);
					break;

				case IDCANCEL:
 					GetExitCodeThread(hThread, &status);
					if (status == STILL_ACTIVE)
						TerminateThread(hThread, 0);
					EndDialog(hDlg, FALSE);
					break;

				case ID_LISTBOX:
					switch(HIWORD(wParam)) {
						case LBN_SELCHANGE:
							SendDlgItemMessage(hDlg, ID_LISTBOX, LB_GETTEXT,
								SendDlgItemMessage(hDlg, ID_LISTBOX, LB_GETCURSEL, 0, 0), (LPARAM)szSel);
							SetWindowText(GetDlgItem(hDlg, ID_EDIT), szSel);
							fDirectory = FALSE;
							break;
						case LBN_DBLCLK:
							SendMessage(hDlg, WM_COMMAND, (WPARAM)IDOK, 0);
							break;
						default:
							return FALSE;
					}  // end of switch
				default:
					return FALSE;
			}	// end of case WM_COMMAND
			break;

		default:
			return FALSE;
	}
	return TRUE;
}
