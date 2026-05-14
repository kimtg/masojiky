#include <windows.h>	
#include <windowsx.h>	
#include <dsound.h>		// 다이렉트 사운드 헤더
#include "resource.h"	// 리소스 헤더
#include "dsutil.h"		// 다이렉트 사운드 유틸리티 헤더

LPDIRECTSOUND gpDS=NULL;				// 다이렉트 사운드 오브젝트
LPDIRECTSOUNDBUFFER gpDSB;				// 최종적인 1차 버퍼
LPDIRECTSOUNDBUFFER gpDSB_AIRPLANE[5];	// 비행 소리 2차 버퍼
LPDIRECTSOUNDBUFFER gpDSB_BANGBANG;		// 포탄 소리 2차 버퍼
LPDIRECTSOUNDBUFFER gpDSB_MUSIC;		// 음악 소리 2차 버퍼
LPDIRECTSOUNDBUFFER gpDSB_EXPLODE[5];	// 폭발 소리 2차 버퍼

LRESULT APIENTRY WndProc (HWND,UINT,UINT,LONG);

//	일반적인 WinMain 함수이다.
//	보통의 어플리케이션과 다를바 없다.
int PASCAL WinMain (HANDLE hInst,HANDLE hPrevInst,LPSTR lpszCmdLine,int nCmdShow)
{
	MSG msg;
	HWND hwnd;
	WNDCLASS wc;

	wc.lpszClassName= "MAIN";
	wc.hInstance	= hInst;
	wc.lpfnWndProc	= WndProc;
	wc.style		= CS_HREDRAW|CS_VREDRAW;
	wc.cbClsExtra	= 0;
	wc.cbWndExtra	= 0;
	wc.hIcon		= LoadIcon (NULL,IDI_APPLICATION);
	wc.hCursor		= LoadCursor (hInst,MAKEINTRESOURCE(IDC_TARGET));
	wc.hbrBackground= GetStockObject (WHITE_BRUSH);
	wc.lpszMenuName = NULL;
	RegisterClass (&wc);

	hwnd = CreateWindow ("MAIN","Direct Sound Test",WS_OVERLAPPEDWINDOW,
						CW_USEDEFAULT,CW_USEDEFAULT,
						CW_USEDEFAULT,CW_USEDEFAULT,
						NULL,(HMENU)NULL,hInst,NULL);

	ShowWindow (hwnd,nCmdShow);
	UpdateWindow (hwnd);

	while (GetMessage(&msg,NULL,0,0))
	{
		TranslateMessage (&msg);
		DispatchMessage  (&msg);
	}

	return msg.wParam;
}

LRESULT APIENTRY WndProc (HWND hwnd,UINT message,UINT wParam,LONG lParam)
{
	HANDLE hModule = (HANDLE) GetWindowLong (hwnd,GWL_HINSTANCE);
	static HBITMAP shbmpAir[6];		// 비행기 비트맵 
	static INT sAir_cx,sAir_cy;		// 비행기 크기
	static INT sAir_x[5]={-50,};	// 비행기 5대의 각 x 좌표
	static BOOL sAir_Danger[5]={0,};// 비행기의 상태
	static BOOL sFlying=0;			// 비행기가 비행중인지 체크
	INT i;

	switch (message)
	{
		//	윈도가 생성되는 시점에 다이렉트 사운드를 초기화 한다.
		case WM_CREATE:
		{
		    DSBUFFERDESC DSB_desc;
			BITMAP bm;

			//	윈도 배경 색상을 녹색으로 바꾼다.
			DeleteObject ((HBRUSH)SetClassLong(hwnd,GCL_HBRBACKGROUND,(LONG)CreateSolidBrush(RGB(0,0,127))));

			//	다이렉트 사운드 오브젝트를 생성한다.
			if (DirectSoundCreate(NULL,&gpDS,NULL)!=DS_OK)
			{
				MessageBox (hwnd,"DS init failed","Error",MB_OK|MB_ICONSTOP);
				PostMessage (hwnd,WM_CLOSE,0,0L);
			}

			//	Cooperative Level을 정한다.
			if (gpDS->lpVtbl->SetCooperativeLevel(gpDS,hwnd,DSSCL_PRIORITY)!=DS_OK)
			{
				MessageBox (hwnd,"DS cooperative level failed","Error",MB_OK|MB_ICONSTOP);
				PostMessage (hwnd,WM_CLOSE,0,0L);
			}

			//	DSBUFFERDESC 구조체에 만들고자 하는 버퍼를 설명한다.
		    memset(&DSB_desc,0,sizeof(DSBUFFERDESC));
			DSB_desc.dwSize = sizeof(DSBUFFERDESC);
			DSB_desc.dwFlags = DSBCAPS_PRIMARYBUFFER;

			//	1차 사운드 버퍼 오브젝트를 생성한다.
		    if (gpDS->lpVtbl->CreateSoundBuffer(gpDS,&DSB_desc,&gpDSB,NULL)!=DS_OK)
			{
				MessageBox(hwnd, "Cannot create 1st buffer","Direct Sound Error",MB_OK|MB_ICONSTOP);
				PostMessage (hwnd,WM_CLOSE,0,0L);
		    }

			//	각 2차 사운드 버퍼들을 리소스에서 읽어 생성한다.
			for (i=0;i<5;i++)
			{
				gpDSB_AIRPLANE[i] = DSLoadSoundBuffer (gpDS,MAKEINTRESOURCE(IDW_AIRPLANE));
				gpDSB_EXPLODE[i]  = DSLoadSoundBuffer (gpDS,MAKEINTRESOURCE(IDW_EXPLODE));
			}
			gpDSB_BANGBANG = DSLoadSoundBuffer (gpDS,MAKEINTRESOURCE(IDW_BANGBANG));
			gpDSB_MUSIC    = DSLoadSoundBuffer (gpDS,MAKEINTRESOURCE(IDW_MUSIC));

			//	1차 버퍼의 최종 볼륨을 최대로 한다.
			gpDSB->lpVtbl->SetVolume (gpDSB,0);

			//	1차 버퍼의 좌우 밸런스를 가운데로 맞춘다.
			gpDSB->lpVtbl->SetPan (gpDSB,0);

			//	게임이 시작하면서 음악을 반복 연주한다.
			IDirectSoundBuffer_Play (gpDSB_MUSIC,0,0,DSBPLAY_LOOPING);

			//	적 비행기 그림을 읽어 오고, 크기를 알아 낸다.
			shbmpAir[0] = LoadBitmap (hModule,MAKEINTRESOURCE(IDB_AIRPLANE1));
			shbmpAir[1] = LoadBitmap (hModule,MAKEINTRESOURCE(IDB_AIRPLANE2));
			shbmpAir[2] = LoadBitmap (hModule,MAKEINTRESOURCE(IDB_AIRPLANE3));
			shbmpAir[3] = LoadBitmap (hModule,MAKEINTRESOURCE(IDB_AIRPLANE4));
			shbmpAir[4] = LoadBitmap (hModule,MAKEINTRESOURCE(IDB_AIRPLANE5));
			shbmpAir[5] = LoadBitmap (hModule,MAKEINTRESOURCE(IDB_AIRPLANE6));
			GetObject (shbmpAir[0],sizeof(BITMAP),&bm);
			sAir_cx = bm.bmWidth;
			sAir_cy = bm.bmHeight;

			//	타이머를 세기 시작한다.
			SetTimer (hwnd,1,5,NULL);
			return 0;
		}
		//	사운드 오브젝트 및 사운드 버퍼 오브젝트를 해제한다.
		case WM_CLOSE:
		{
			for (i=0;i<5;i++)
			{
				IDirectSoundBuffer_Release (gpDSB_AIRPLANE[i]);
				IDirectSoundBuffer_Release (gpDSB_EXPLODE[i]);
			}
			IDirectSoundBuffer_Release (gpDSB_BANGBANG);
			IDirectSoundBuffer_Release (gpDSB_MUSIC);
	        gpDS->lpVtbl->Release(gpDS);
	        gpDS = NULL;

			// 비행기 비트맵을 해제한다.
			for (i=0;i<6;i++) DeleteObject (shbmpAir[i]);

			// 타이머를 해제한다.
			KillTimer (hwnd,1);
			break;
		}
		case WM_DESTROY:	
		{
			PostQuitMessage (0);
			return 0;
		}
		//	마우스 왼쪽 버튼을 누르면 비행기를 공격한다.
		case WM_LBUTTONDOWN:
		{
			HDC hdc = GetDC (hwnd);
			POINT pt;
			RECT rc;

			pt.x = LOWORD (lParam);
			pt.y = HIWORD (lParam);

			Ellipse (hdc,pt.x-50,pt.y-50,pt.x+50,pt.y+50);
			ReleaseDC (hwnd,hdc);
			//	포의 소리를 낸다.
			IDirectSoundBuffer_Play (gpDSB_BANGBANG,0,0,0);
			GetClientRect (hwnd,&rc);
			//	비행기에 명중하면, 비행기를 맞은 상태로 하고, 
			//	폭발음이 나온다.
			for (i=0;i<5;i++)
			{
				if (abs(pt.x-(sAir_x[i]+sAir_cx/2))<50&&
					abs(pt.y-(rc.bottom*(i+1))/6)<50)
				{
					sAir_Danger[i]=1;
				}
			}
			SetRect (&rc,pt.x-90,pt.y-90,pt.x+90,pt.y+90);
			InvalidateRect (hwnd,&rc,TRUE);
			return 0;
		}
		//	시간에 따라 비행기를 움직여 날아가는 것처럼 한다.
		case WM_TIMER:
		{
			HDC hdc = GetDC (hwnd);
			HDC hdcAir;
			RECT rc;

			GetClientRect (hwnd,&rc);

			for (i=0;i<5;i++)
			{
				hdcAir = CreateCompatibleDC (hdc);
				if (!sAir_Danger[i])
				{
					if (sAir_x[i]/10%2)	SelectObject (hdcAir,shbmpAir[0]);
					else SelectObject (hdcAir,shbmpAir[1]);
				}
				else if (sAir_Danger[i]<26)
				{
					if (sAir_x[i]/10%2)	SelectObject (hdcAir,shbmpAir[2]);
					else SelectObject (hdcAir,shbmpAir[3]);
					sAir_x[i]-=sAir_Danger[i]/4;
					sAir_Danger[i]++;
				}
				else 
				{
					if (sAir_x[i]/10%2)	SelectObject (hdcAir,shbmpAir[4]);
					else SelectObject (hdcAir,shbmpAir[5]);
					sAir_x[i]-=sAir_Danger[i]/4;
					sAir_Danger[i]++;
				}
				sAir_x[i]+=9+abs(2-i);
				BitBlt (hdc,sAir_x[i],(rc.bottom*(i+1))/6,sAir_cx,sAir_cy,hdcAir,0,0,SRCCOPY);
				if (sAir_Danger[i]>30)
				{
					RECT rcAir;

					sAir_Danger[i]=0;
					//	비행기 폭발 소리를 낸다.
					IDirectSoundBuffer_Play (gpDSB_EXPLODE[i],0,0,0);
					//	비행기 소리를 멈춘다.
					IDirectSoundBuffer_Stop (gpDSB_AIRPLANE[i]);
					SetRect (&rcAir,sAir_x[i],(rc.bottom*(i+1))/6,
						sAir_x[i]+sAir_cx,(rc.bottom*(i+1))/6+sAir_cy);
//					Rectangle (hdc,rcAir.left,rcAir.top,rcAir.right,rcAir.bottom);
					InvalidateRect (hwnd,&rcAir,TRUE);
//					UpdateWindow (hwnd);
					sAir_x[i]=-500;
				}
				if (sAir_x[i]==-10)
				{
					IDirectSoundBuffer_SetCurrentPosition (gpDSB_AIRPLANE[i],0);
					IDirectSoundBuffer_Play (gpDSB_AIRPLANE[i],0,0,0);
				}
				if (sAir_x[i]>rc.right) 
				{
					//	비행기 소리를 멈춘다.
					IDirectSoundBuffer_Stop (gpDSB_AIRPLANE[i]);
					sAir_x[i]=-300;
				}
				DeleteDC (hdcAir);
			}
			ReleaseDC (hwnd,hdc);
			return 0;
		}
	}
	return DefWindowProc (hwnd,message,wParam,lParam);
}

