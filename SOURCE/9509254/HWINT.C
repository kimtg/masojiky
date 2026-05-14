#include <windows.h>
#include <conio.h>
#include "interupt.h"

// I/O 카드 초기화 함수
extern void initComport(void);

// 인터럽트 서비스 루틴 함수를 가리키는 포인터
typedef void (__cdecl __interrupt __far *fpISR)();

// 전역변수들
static fpISR  fpOldISR = 0;
unsigned short	cOldMask;

// 인터럽트에 필요한 함수 선언 
void DOS_Setvect(unsigned, fpISR);
void (__cdecl __interrupt __far *DOS_Getvect(unsigned))();
void __interrupt __far __loadds InterruptHandler(void);

// 테스트를 위한 타이머 제어함수
static void     StartCheapSound(unsigned);
static void     StopCheapSound(void);
static short    StartOrStopSound(void);

// 외부함수인 DOS3Call 함수 선언
extern void FAR PASCAL DOS3Call(void);


// 일반적인 WinMain
int PASCAL WinMain (HANDLE hInstance, HANDLE hPrevInstance, LPSTR spszCmdLine, int nCmdShow)
{
	MSG	msg;
	if(!hPrevInstance)
		if(!InitApplication(hInstance))
			return FALSE;
	if(!InitInstance(hInstance, nCmdShow))
		return FALSE;
	while(GetMessage(&msg, NULL, NULL, NULL)) {
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}
	return msg.wParam;
}

// 윈도우 클래스 등록
BOOL InitApplication(HANDLE hInstance)
{
	WNDCLASS	wc;
	wc.style = NULL;
	wc.lpfnWndProc = MainWndProc;
	wc.cbClsExtra = 0;
	wc.cbWndExtra = 0;
	wc.hInstance = hInstance;
	wc.hIcon = LoadIcon(NULL, IDI_APPLICATION);
	wc.hCursor = LoadCursor(NULL,IDC_ARROW);
	wc.hbrBackground = GetStockObject(WHITE_BRUSH);
	wc.lpszMenuName = "ESCMENU";
	wc.lpszClassName = "EscClass";
	return RegisterClass(&wc);
}

// 인스턴스 초기화
BOOL InitInstance(HANDLE hInstance, int nCmdShow)
{
	HWND	hWnd;

	hWnd = CreateWindow("EscClass",
		"노 정 민",
		WS_OVERLAPPEDWINDOW,
		CW_USEDEFAULT,
		CW_USEDEFAULT,
		600,
		150,
		NULL,
		NULL,
		hInstance,
		NULL
	);
	if(!hWnd) return FALSE;
    ShowWindow(hWnd, nCmdShow);
	UpdateWindow(hWnd);
	return TRUE;
}

// 위도우 프로시져
long FAR PASCAL MainWndProc(HWND hWnd, WORD Message, WPARAM wParam, LPARAM lParam)
{
    char	szStr[]="Hello! world";
	switch(Message) {
		case WM_CREATE:
			// I/O 카드 초기화
			initComport();
			break;
		case WM_DESTROY :
			PostQuitMessage(0);
			break;
		case WM_COMMAND :
			switch(wParam) {
				case IDM_INSTALL:
					// IVT Hooking
					InstallInterruptHandler();
					break;
				case IDM_DEINSTALL:
					// IVT 복구
					DeInstallInterruptHandler();
					break;
				case IDM_QUIT :
					SendMessage(hWnd, WM_DESTROY, 0, 0);
					return(NULL);
				default :
					break;
			}
			break;
		default :
			return(DefWindowProc(hWnd, Message, wParam, lParam));
	}
	return(NULL);
}


// 사용자가 정의한 인터럽트 핸들러(ISR)
void __interrupt __far  __loadds InterruptHandler(void)
{
	inp(0x308);	// I/O 카드에서 데이터 읽음
	outp(MPIC_EOI_PORT, EOI);
	outp(SPIC_EOI_PORT, EOI);
	StartOrStopSound();	// 테스트 용의 타이머 제어 함수
}

// IVT 후킹 - 인터럽트 핸들러 설치
void InstallInterruptHandler(void)
{
    if (fpOldISR==0) {
		fpOldISR = DOS_Getvect(IRQ10);	// 가져오지만 사용하지 않는다.
		DOS_Setvect(IRQ10, InterruptHandler);
		cOldMask=inp(SPIC_MASK_PORT);
		outp(SPIC_MASK_PORT, cOldMask & ~IRQ10_MASK);
	}
}

// IVT 복구
void DeInstallInterruptHandler(void)
{
    if (fpOldISR!=0) {
		_asm { cli }
		outp(SPIC_MASK_PORT, cOldMask);
		DOS_Setvect(IRQ10, fpOldISR);
		fpOldISR = 0;
		_asm { sti }
		StopCheapSound();
	}
}

// dos의 getvect 함수 구현
static void DOS_Setvect(unsigned uIntNo, fpISR fpIntHandler)
{
    _asm {
		push    ds
		lds dx, fpIntHandler
		mov ah, 25h
		mov     al, byte ptr uIntNo
		call    DOS3Call
		pop ds
	}
}

// dos의 setvect 함수 구현
static void (__cdecl __interrupt __far *DOS_Getvect(unsigned uIntNo))()
{
	fpISR     oldVector;
    _asm {
		mov ah, byte ptr 35h
		mov al, byte ptr uIntNo
		call    DOS3Call
		mov     word ptr [oldVector], bx
		mov     word ptr [oldVector + 2], es
	}
	return oldVector;
}


// 여기서 부터는 테스트를 위한 타이머 제어 함수
// 타이머와 내부 스피커를 사용하여 인터럽트가 발생할 때마다
// 다른 주파수의 소리를 발생시킴
static void StartCheapSound(unsigned frequency)
{
    outp(0x43, 0xb6);

    if (frequency > 0)
        frequency = (unsigned) (1193180L/frequency);

    outp(0x42, frequency);
    outp(0x42, frequency >> 8);
    outp(0x61, inp(0x61) | 0x3);
}

static void StopCheapSound(void)
{
    outp(0x61, inp(0x61) & ~0x3);
}

static short StartOrStopSound(void)
{
	static unsigned soundOn = 0, frequency = 100;

    if (soundOn)
        StopCheapSound();
    else
        {
        StartCheapSound(frequency);
        frequency += 300;
        if (frequency > 6000)
            frequency = 100;
        }

    soundOn = !soundOn;

    return soundOn;
}
