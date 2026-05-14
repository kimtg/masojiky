#include <owl\owlpch.h>
#include <owl\applicat.h>
#include <owl\framewin.h>
#include <owl\dialog.h>
#include <owl\opensave.h>
#include <owl\dc.h>
#include <owl\inputdia.h>
#include <owl\findrepl.h>
#include <fcntl.h>
#include <io.h>
#include <string.h>
#include <alloc.h>
#include <memory.h>
#include <sys\types.h>
#include <sys\stat.h>
#include <owl\choosefo.h>
#include <owl\chooseco.h>
#include <owl\printer.h>
#include <owl\preview.h>
#include <stdio.h>
#include <owl\statusba.h>
#include <owl\controlb.h>
#include <owl\buttonga.h>

#define OFF                   0
#define ON                    1
#define YES                   1
#define NO                    0
#define ERROR                 0
#define NOESC                 0
#define YESESC 					1
#define INESC 						2
#define ESC                  27

// 블럭부분을 보이게 할것인가 그렇지 않을것인가하는 것을 제어한다.

#define DISABLEBLOCK              1
#define ENABLEBLOCK					 2

//  메뉴 처리를 위한 상수 부분

#define EDIT_MENU           0x100

#define IDM_FILENEW         0x101
#define IDM_FILEOPEN        0x102
#define IDM_FILESAVE        0x103
#define IDM_FILESAVEAS      0x104
#define IDM_FILEPRINT       0x105
#define IDM_FILEPREVIEW     0x106
#define IDM_FILESETUP       0x107
#define IDM_FILEEXIT        0x108
#define IDM_EDITCUT         0x111
#define IDM_EDITCOPY			 0x112
#define IDM_EDITPASTE		 0x113
#define IDM_SEARCHFIND      0x121
#define IDM_SEARCHREPLACE   0x122
#define IDM_SEARCHFINDNEXT  0x123
#define IDM_SEARCHGOTOLINE  0x124
#define IDM_FONTCHANGE      0x131
#define IDM_FONTFOURGROUND  0x132
#define IDM_FONTBACKGROUND  0x133
#define IDM_FONTDELETE      0x134
#define IDM_PICTUREINSERT   0x141
#define IDM_PICTUREOFF      0x142

#define ALLOCATEMEMORY    20000

// 현재 여기서 ctrl + home(문서 처음)과
// ctrl + end(문서 끝)은 아직 지원하고 있지 않습니다.

#define EK_LEFT            31
#define EK_RIGHT           32
#define EK_UP              33
#define EK_DOWN            34
#define EK_DEL             35
#define EK_BACK            36
#define EK_TAB             37
#define EK_CTRLLEFT        38
#define EK_CTRLRIGHT       39
#define EK_HOME            40
#define EK_END             41
#define EK_CTRLHOME        42
#define EK_CTRLEND         43
#define EK_PAGEDOWN        44
#define EK_PAGEUP          45
#define EK_CTRLDEL         46
#define EK_CTRLY           47
#define EK_SHIFTLEFT       48
#define EK_SHIFTRIGHT      49
#define EK_SHIFTHOME			50
#define EK_SHIFTEND        51
#define EK_SHIFTCTRLLEFT   52
#define EK_SHIFTCTRLRIGHT  53
#define EK_CTRLKK          54
#define EK_CTRLKH          55
#define EK_CTRLKB          56
#define EK_CTRLKC          57


#define KEYCTRL            11
#define KEYSHIFT           12
#define KEYSHIFTCTRL       13
#define KEYCTRLK           14

#define VK_A               65
#define VK_B               66
#define VK_C               67
#define VK_H               72
#define VK_K               75
#define VK_Y               89
#define VK_Z 					90

#define DS_NORMAL           1
#define DS_CHAR 				 2
#define DS_SETCARET         3

typedef struct {
	UINT start;
	UINT end;
	} block_struct;

//  그림 데이타를 지원하기 위해서 추가되는 클래스.
//  분문의 내용과 크게 달라지지는 않지만 생성자 부분이
//  조금 바뀌었습니다.


//  서식 지원을 통합적으로 관리 하기 위한 클래스
//  분문의 내용과 크게 달라지지는 않지만 생성자 부분이
//  조금 바뀌었습니다.

class WFont
{
	public:
	  WFont();
	  WFont(LOGFONT);
	  ~WFont();
	  void SetHeight(short int);
	  void SetWidth(short int);
	  void SetEscapement(short int);
	  void SetOrientation(short int);
	  void SetWeight(short int);
	  void SetItalic(short int);
	  void SetUnderline(short int);
	  void SetStrikeout(short int);
	  void SetFaceName(char *);

	  void SetFont(short int, short int, short int, short int, short int,
			 short int, short int, short int, char*);

	  void SetBackColor(TColor);
	  void SetTextColor(TColor);
	  TFont GetTFont();

	  short int GetHeight();
	  short int GetWidth();
	  short int GetEscapement();
	  short int GetOrientation();
	  short int GetWeight();
	  short int GetItalic();
	  short int GetUnderline();
	  short int GetStrikeout();
	  char* GetFaceName();
	  TColor GetBackColor();
	  TColor GetTextColor();

	 short int Height;
	 short int Width;
	 short int Escape;
	 short int Orient;
	 short int Weight;
	 short int Italic;
	 short int Under;
	 short int Strike;
	 char Facename[80];
	 TFont* Font;
	 TColor Backcolor;
	 TColor Textcolor;
};

//   파일로 부터 비트맵을 읽기 위한 클래스


// 비트맵을 출력하기 위해서 파생된 DC 정의
class TClientBitmapDC : public TClientDC
{
	public :
		 TClientBitmapDC(HWND wnd): TClientDC(wnd){}
		 UINT DrawBitmap(UINT x, UINT Y, TBitmap bitmap);
		 UINT DrawBitmap(TPoint point, TBitmap bitmap);
};

class TEditWin : public TWindow {
  public:

	 TEditWin(char far *filename = 0, TWindow *parent = 0);
	 ~TEditWin();
	 void InitVariable();
	 BOOL CanClose();

	 void EvKillFocus(HWND);
	 void EvSetFocus(HWND);
	 void EvSize(UINT, TSize&);
	 void EvLButtonDown(UINT, TPoint&);
	 void EvLButtonUp(UINT, TPoint&);
	 void EvMouseMove(UINT, TPoint&);
	 void EvChar(UINT, UINT, UINT);
	 void EvKeyDown(UINT, UINT, UINT);

	 void SetupWindow();

	 void Paint(TDC&, BOOL, TRect&);
	 void ScrollScreen(TDC& dc);
	 int AdjustCaret();

	 void CmEditNew();
	 void CmEditOpen();
	 void CmEditSave();
	 void CmEditSaveAs();
	 void CmExit();
	 void CmEditPrint();
	 void CmEditPreview();
	 void CmEditSetup();

	 void CmSearchFind();
	 void CmSearchReplace();
	 void CmSearchFindNext();
	 void CmSearchGotoLine();

	 void CmEditCut();
	 void CmEditCopy();
	 void CmEditPaste();

	 void CmFontChange();
	 void CmFontFourground();
	 void CmFontBackground();
	 void CmPictureInsert();
	 void CmPictureOff();

	 void FNew();
	 void FOpen(char far *filename);
	 void FSave();
	 void FSaveAs(char far *filename);

	 int EditKeyLeft();
	 int EditKeyRight();
	 int EditKeyUp();
	 int EditKeyDown();
	 int EditKeyDel();
	 int EditKeyBack();
	 int EditKeyCtrlLeft();
	 int EditKeyCtrlRight();
	 int EditKeyHome();
	 int EditKeyEnd();
	 int EditKeyCtrlHome();
	 int EditKeyCtrlEnd();
	 int EditKeyPageDown();
	 int EditKeyPageUp();
	 int EditKeyCtrlDel();
	 int EditKeyCtrlY();
	 int BlockKeyShiftLeft();
	 int BlockKeyShiftRight();
	 int BlockKeyShiftHome();
	 int BlockKeyShiftEnd();
	 int BlockKeyShiftCtrlLeft();
	 int BlockKeyShiftCtrlRight();
	 int BlockKeyCtrlKK();
	 int BlockKeyCtrlKH();
	 int BlockKeyCtrlKB();
	 int BlockKeyCtrlKC();
	 int BlockMousePress();
	 int BlockMouseRelease();
	 int BlockMouseIndex();
	 int BlockMouseMove();

	 LRESULT EvFindReplaceMsg(WPARAM, LPARAM lParam);
	 void DoFind();
	 void DoReplace();
	 void DoReplaceAll();

	 int MakeEditKey(UINT key, UINT flags, int keystate);
	 void ProcessEditKey(UINT EditKey);

	 int insertion(UINT pos, char *string, int length);
	 int deleteline(int line);
	 int deleteselection();
	 int deletesubtext(UINT, UINT);
	 int deleteword(UINT startpos);

	 UINT GetCurrentIndex();
	 void SetCurrentIndex(UINT pos);
	 UINT GetLastIndex();
	 void SetLastIndex(UINT pos);
	 UINT GetStartIndex();
	 void SetStartIndex(UINT pos);
	 UINT GetWordStartIndex(UINT index);
	 UINT GetWordLength(UINT index);
	 UINT GetLinePosition(UINT pos);
	 UINT GetLineIndex(UINT line);
	 UINT GetLineChar(UINT line);
	 UINT GetCurrentLine();
	 UINT GetLastLine();
	 UINT GetLineCurrentIndex();
	 UINT GetMouseIndex(TPoint);

	 BOOL IsStartIndex();
	 BOOL IsEndIndex();
	 BOOL IsStartLine();
	 BOOL IsEndLine();
	 BOOL IsStartIndex(UINT pos);
	 BOOL IsEndIndex(UINT pos);
	 BOOL IsStartLine(UINT line);
	 BOOL IsEndLine(UINT line);

	 UINT IsEscCode(UINT pos);
	 UINT GetEscLength(UINT pos);
	 UINT NextText(UINT);
	 UINT NextText();
	 UINT GetLineLength(UINT line);

	 char* strsub(char *s, char *pat, char *rep);

	 UINT EncodeForm(UINT);
	 UINT EncodePicture(UINT, char *);
	 UINT DecodeForm(UINT);
	 UINT DecodePicture();

	 protected:

	 WFont *__WFont;
	 int __caretheight;
	 int __commandmode;
	 int __picturemode;
	 int __drawstate;
	 char *__textbuffer;
	 TPoint __viewport, __gotoxy, __scrollpos;
	 TSize __clientsize;
	 BOOL __isedited;
	 int __tabsize;
	 int __handle, __max_height;
	 int __keystroke;
	 int __lineperpage;
	 unsigned int __startindex, __currentindex, __lastindex;
	 char __filename[80];
	 block_struct __block;
	 int __blockmode;
	 int __mousemode;

	 TFindReplaceDialog::TData FindReplaceData;
	 TFindReplaceDialog*  FindReplaceDialog;
	 TPrinter* Printer;
	 DECLARE_RESPONSE_TABLE(TEditWin);
};

class Print : public TPrintout
{
	public:
	 void GetDialogInfo(int& minPage, int& maxPage,
							  int& selFromPage, int& selToPage);
	 void SetBanding(BOOL b) {Banding = b;}
	 BOOL HasPage(int pageNumber) {return pageNumber == 1;}
	 Print(char *name);
	 void PrintPage(int page, TRect& rect, unsigned flags);
};


