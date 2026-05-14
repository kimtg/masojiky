#include "word.h"

TWindow *win;
int __printing;

static OPENFILENAME ofn;
static CHOOSECOLOR cc;
static DWORD dwcust[16];
static LOGFONT logfont;
static CHOOSEFONT cf;

DEFINE_RESPONSE_TABLE1(TEditWin, TWindow)
  EV_WM_CHAR,
  EV_WM_KEYDOWN,
  EV_WM_VSCROLL,
  EV_WM_HSCROLL,
  EV_WM_KILLFOCUS,
  EV_WM_SETFOCUS,
  EV_WM_SIZE,
  EV_WM_LBUTTONDOWN,
  EV_WM_LBUTTONUP,
  EV_WM_RBUTTONDOWN,
  EV_WM_MOUSEMOVE,
  EV_COMMAND(IDM_FILENEW, CmEditNew),
  EV_COMMAND(IDM_FILEOPEN, CmEditOpen),
  EV_COMMAND(IDM_FILESAVE, CmEditSave),
  EV_COMMAND(IDM_FILESAVEAS, CmEditSaveAs),
  EV_COMMAND(IDM_FILEPRINT, CmEditPrint),
  EV_COMMAND(IDM_FILEPREVIEW, CmEditPreview),
  EV_COMMAND(IDM_FILESETUP, CmEditSetup),
  EV_COMMAND(IDM_FILEEXIT, CmExit),
  EV_COMMAND(IDM_EDITCUT, CmEditCut),
  EV_COMMAND(IDM_EDITCOPY, CmEditCopy),
  EV_COMMAND(IDM_EDITPASTE, CmEditPaste),
  EV_COMMAND(IDM_SEARCHFIND, CmSearchFind),
  EV_COMMAND(IDM_SEARCHREPLACE, CmSearchReplace),
  EV_COMMAND(IDM_SEARCHFINDNEXT, CmSearchFindNext),
  EV_COMMAND(IDM_SEARCHGOTOLINE, CmSearchGotoLine),
  EV_COMMAND(IDM_FONTCHANGE, CmFontChange),
  EV_COMMAND(IDM_FONTFOURGROUND, CmFontFourground),
  EV_COMMAND(IDM_FONTBACKGROUND, CmFontBackground),
  EV_COMMAND(IDM_PICTUREINSERT, CmPictureInsert),
  EV_COMMAND(IDM_PICTUREOFF, CmPictureOff),
  EV_REGISTERED(FINDMSGSTRING, EvFindReplaceMsg),
END_RESPONSE_TABLE;


//  이 클래스의 생성자에서는 common 대화 상자를 위한 초기화및
//  메모리를 할당받는다.
TEditWin::TEditWin(char far *filename, TWindow *parent)
{
  Init(parent, 0, 0);
  __textbuffer = (char*)farmalloc(ALLOCATEMEMORY);
  for(int i=0; i < ALLOCATEMEMORY; i++) __textbuffer[i] = 0;
	 // 파일 이름이 명시되어 있을경우 파일명을 보호 멤버에 복사한다.
  if ( filename != 0 ) strcpy(__filename, filename);
  else strcpy(__filename,"");
  FindReplaceDialog = 0;
  Attr.Style |= WS_HSCROLL | WS_VSCROLL;
  InitVariable();
  Printer = new TPrinter;
  win = this;
  __printing = NO;
}

TEditWin::~TEditWin()
{
	farfree(__textbuffer);
	delete Printer;
}

// 이 함수는 TEditWin 클래스를 사용하는데 있어서 필요한 보호 멤버의
// 초기화를 행한다.
void TEditWin::InitVariable()
{
  __block.start = __block.end = 0;
  __blockmode = DISABLEBLOCK;
  __keystroke = 0;
  __commandmode = 0;
  __drawstate = DS_NORMAL;
  __tabsize = 8;
  __isedited = NO;
  __picturemode = OFF;
  __viewport.x = __viewport.y = 0;
  __startindex = __currentindex = __lastindex = 0;
  __gotoxy.x = 0;
  __gotoxy.y = 0;
  __max_height = 0;
  __scrollpos.y = __scrollpos.x = 0;
  __mousemode = 0;
  __WFont = new WFont();

}

BOOL TEditWin::CanClose()
{
  if ( __isedited == YES)
	 if (MessageBox("저장할까요?", "프로그램 끝내기", MB_YESNO) == IDYES)
		CmEditSave();
  return TRUE;
}

void TEditWin::EvKillFocus(HWND)
{
  DestroyCaret();
}

void TEditWin::EvSetFocus(HWND)
{
  ::CreateCaret(HWindow,0, 3, __caretheight);
  SetCaretPos(__gotoxy.x, __gotoxy.y);
  ::ShowCaret(HWindow);
}

void TEditWin::EvSize(UINT , TSize& size)
{
  //  윈도우의 크기가 변겨될때마다 __clientsieze크기가 다시 설정되는데
  //  이 변수는 스크롤과 페이지 이동시에 쓰이게 된다.
  //  이 부분에서 현재 화면으로 몇 라인을 출력시킬수 있을 것인가 하는것을
  //  계산할수 있다.
  __clientsize = size;
  TClientDC dc(*this);
  dc.SelectObject(__WFont->GetTFont());
  char ch[2] = {'I', 0};
  TSize temp;
  temp = dc.GetTextExtent(ch, 1);
  __lineperpage = (int) __clientsize.cy / temp.cy;

}

void TEditWin::EvLButtonDown(UINT, TPoint& point)
{

	//   정보를 알아내는 함수 중에서 대개는 커런트부터 문서 끝까지
	//   검사하거나 __startindex로부터 문서 끝까지 검사하는데 이것을
	//   적당하게 바꿈으로서 빠르게 할수 있습니다.
	__mousemode = 1;
	__currentindex = GetMouseIndex(point);
	__block.start = __currentindex;
	__block.end = __currentindex;
	AdjustCaret();
	if ( __blockmode == ENABLEBLOCK)
	{
		__blockmode = DISABLEBLOCK;
		__drawstate = DS_NORMAL;
		Invalidate();
	}
}

void TEditWin::EvLButtonUp(UINT, TPoint&)
{
	__mousemode = 0;
}

//  마우스를 가지고 블럭을 처리하고자 할때 마우스의
//  이동에 따른 블럭 처리를 책임지는 함수
void TEditWin::EvMouseMove(UINT, TPoint& point)
{
	 UINT index;
	 if ( __mousemode == 1 )
	 {
		 index = GetMouseIndex(point);
		 __block.end = index;
		 if ( __block.start > __block.end )
		 {
			 UINT tmp;
			 tmp = __block.end;
			 __block.end = __block.start;
			 __block.start = tmp;
		 }
		 __blockmode = ENABLEBLOCK;
		 __drawstate = DS_NORMAL;
		 __currentindex = index;
		 AdjustCaret();
		 Invalidate();
	 }

}

//   문자 메시지가 들어왔을때 처리한다.

void TEditWin::EvChar(UINT key, UINT, UINT)
{
  if ( 32 <= key && key <= 126 || key == VK_TAB || key == VK_RETURN)
	{
	  __isedited = YES;
	  if ( __currentindex == __lastindex )
	  {
		 __textbuffer[__currentindex] = ((key == VK_RETURN) ? 10: (char)key);
		 __lastindex++;
		 __currentindex++;
		 __drawstate = DS_NORMAL;
		 Invalidate();
		 AdjustCaret();
	  }
	  else  //  한문자를 삽입시킬려고 할때
	  {
		 char buf[2] = {0,0};
		 buf[0] = ((key == VK_RETURN)?10:(char)key);
		 insertion(__currentindex, buf, 1);
		 __drawstate = DS_NORMAL;
		 __currentindex++;
		 Invalidate();
		 AdjustCaret();
	  }
	}
}

//   키보드가 눌리워 졌을때 편집상수를 만들어 내고 그 편집 상수를
//   처리한다.
void TEditWin::EvKeyDown(UINT key, UINT , UINT flags)
{

	int editkey;
	editkey = MakeEditKey(key, flags, 0);
	if ( editkey != 1 )
	{
	  ProcessEditKey(editkey);
	  if ( editkey == EK_DEL || editkey == EK_BACK  || editkey == EK_CTRLDEL ||
			 editkey == EK_CTRLY || editkey == EK_PAGEUP ||
			 editkey == EK_PAGEDOWN )
	  {
		  __drawstate = DS_NORMAL;
		  Invalidate();
	  }
	  AdjustCaret();
	}
}


void TEditWin::SetupWindow()
{

		  TWindow::SetupWindow();
		  // 초기의 __max_height을 구한다.
		  TEXTMETRIC tm;
		  TClientDC dc(*this);
		  dc.SelectObject(__WFont->GetTFont());
		  dc.GetTextMetrics(tm);
		  __max_height = tm.tmHeight;
		  __caretheight = __max_height;
		  SetCaretPos(__gotoxy.x, __gotoxy.y);
		  ShowCaret();
}

//  이 프로그램에서 화면으로의 출력에 대한 책임은 이 함수가 모두
//  책임진다. 다양한 상황하에서 이 함수가 발생될수 있지만 식별자
//  를 통해서 어떤 상황하에서 호출되었는지 판단할수 있다.
void TEditWin::Paint(TDC& dc, BOOL, TRect&)
{
		  __drawstate = DS_NORMAL;
		  ScrollScreen(dc);}

//  식별자를 가지고 상황에 맞추어 화면으로 출력을 담당한다.
//  스크롤을 처리하기 위해서는 __startindex만을 잘 계산해주면 된다.
//  역시 스크롤을 직관적으로 하기 위해서 라인단위 상하 스크롤 함수가
//  하나 필요하고 페이지 단위는 이미 만들어져 있다. 그리고 좌우로
//  한 칸씩스크롤 스크롤 할수 있는 함수가 필요하다
void TEditWin::ScrollScreen(TDC& dc)
{
  char ch[2] = { 0, 0 };
  int x, y,num;
  x = y = 0;
  if ( __drawstate == DS_NORMAL )
  {
	for( int i = __startindex; i < __lastindex; i++)
	{
	  if ( IsEscCode(i) ==  YESESC)
	  {
		 if ( __textbuffer[i+2] == '#' )
		 {
		  UINT num;
		  char buf[80];
		  short int hei;
		  DWORD tc, bc;
		  num = NextText(i);
		  for(int j=0; j < num-4; j++) buf[j] = __textbuffer[i+j+4];
		  buf[j] = 0;
		  sscanf(buf, "%ld %ld %d", &tc, &bc, &hei);
		  i = i + num - 1;
		  TColor text(tc);
		  TColor back(bc);
		  __WFont->SetHeight(hei);
		  __WFont->SetTextColor(text);
		  __WFont->SetBackColor(back);
		  dc.SetTextColor(text);
		  dc.SetBkColor(back);
		  dc.SelectObject(__WFont->GetTFont());
		 } else
		 if ( __textbuffer[i+2] == '@' )
		 {
			  UINT num;
			  char buf[255];
			  int hei, wid;
			  char filename[80];
			  num = NextText(i);
			  for(int j = 0; j < num - 4; j++) buf[j] = __textbuffer[i+j+4];
			  buf[j] = 0;
			  sscanf(buf, "%d %d %s", &hei, &wid, filename);
			  i = i + num - 1;
			  TClientBitmapDC bdc( *this );

			  HFILE tmp;
			  tmp = open(filename, O_RDONLY | O_BINARY);
			  close(tmp);
			  if ( tmp != -1 )
			  {
				 TDib dib(filename);
				 TBitmap bitmap(dib);
				 if ( __printing == NO )
				 {
					 if ( __picturemode )
						bdc.DrawBitmap( __viewport.x + x, __viewport.y + y
						, bitmap );
					 else bdc.Rectangle(__viewport.x + x, __viewport.y + y,
					  __viewport.x+x+bitmap.Width(),
					  __viewport.y+y+bitmap.Height());
				 }
				 else   //   인쇄 하려고 할때
				 {
					 TMemoryDC mdc(dc);
					 mdc.SelectObject(bitmap);
					 dc.BitBlt(__viewport.x + x, __viewport.y + y,
						 bitmap.Width(), bitmap.Height(), mdc, 0,0);
				 }
			  }
			  else
			  {
				  bdc.Rectangle(__viewport.x + x, __viewport.y + y,
					  __viewport.x+x+wid,
					  __viewport.y+y+hei);
			  }
			  x += wid ;
		 }
	  }
	  else
	  {
		ch[0] = __textbuffer[i];
		if ( i == 0 )
		{
			delete __WFont;
			__WFont = new WFont();
			dc.SetTextColor(__WFont->GetTextColor());
			dc.SetBkColor(__WFont->GetBackColor());
			dc.SelectObject(__WFont->GetTFont());
		}
		if ( 32 <= ch[0] && ch[0] <= 126 )
		{
			TSize temp;
			temp = dc.GetTextExtent(ch, 1);
			dc.SetTextColor(__WFont->GetTextColor());
			dc.SetBkColor(__WFont->GetBackColor());
			if ( __blockmode == ENABLEBLOCK &&
				  __block.start <= i && i <= __block.end )
			{
				dc.SetBkColor(TColor(0,0,255));
				dc.SetTextColor(TColor(255,255,255));
			}
			dc.TextOut(__viewport.x + x, __viewport.y + y, ch);
			x += temp.cx;
		}
		if ( ch[0] == '\n' )
		{
			TSize temp;
			temp = dc.GetTextExtent(ch, 1);
			x = 0;
			y += temp.cy;
		}
		if ( ch[0] == '\t' )
		{
			TSize temp;
			char buf;
			buf = ch[0];
			ch[0] = ' ';
			temp = dc.GetTextExtent(ch, 1);
			x += temp.cx * __tabsize;
			ch[0] = buf;
		}
	  }
	} // for
 } // if
 if ( __drawstate == DS_CHAR )
 {
		ch[0] = __textbuffer[__currentindex - 1];
		if ( 32 <= ch[0] && ch[0] <= 126 )
		{
			TSize temp;
			dc.SelectObject(__WFont->GetTFont());
			dc.SetTextColor(__WFont->GetTextColor());
			dc.SetBkColor(__WFont->GetBackColor());
			temp = dc.GetTextExtent(ch, 1);
			dc.TextOut(__viewport.x + __gotoxy.x, __viewport.y + __gotoxy.y, ch);
		}
		if ( ch[0] == '\n' )
		{
			TSize temp;
			temp = dc.GetTextExtent(ch, 1);
			__gotoxy.x = 0;
			__gotoxy.y += temp.cy;
		}
		if ( ch[0] == '\t' )
		{
			TSize temp;
			char buf;
			buf = ch[0];
			ch[0] = ' ';
			temp = dc.GetTextExtent(ch, 1);
			__gotoxy.x += temp.cx * __tabsize;
			ch[0] = buf;
		}
 }
 AdjustCaret();
}

//  캐럿에 대한 모든 제어는 여기서 담당하게 됨
//  문자의 높이가 다를 경우 즉 서식 지원에 따른 글의 높이를 현재는 처리
//  해주지 않지만 몇군대만 고치면 캐럿의 크기를 변경시킬수 있다.
int TEditWin::AdjustCaret()
{
	int x, y;
	x = y = 0;
	char ch[2] = { 0, 0 };
	TClientDC dc(*this);
	TSize temp;
	for(UINT i = __startindex; i < __currentindex; i++)
	{
	  if ( IsEscCode(i) ==  YESESC)
	  {
		 if( __textbuffer[i+2] == '#' )
		 {
		  int num;
		  short int hei;
		  DWORD tc, bc;
		  char buf[80];
		  num = NextText(i);
		  for(int j=0; j < num-4; j++) buf[j] = __textbuffer[i+j+4];
		  buf[j] = 0;
		  sscanf(buf, "%ld %ld %d", &tc, &bc, &hei);
		  WFont font;
		  font.SetHeight(hei);
		  dc.SelectObject(font.GetTFont());
		  i = i + num - 1;  //  ESC 부분 건너뜀
		  char ch[2] = {0,0};
		  ch[0] = ' ';
		  TSize tmp;
		  tmp = dc.GetTextExtent(ch, 1);
		  __caretheight = tmp.cy;
		  EvSetFocus(HWindow);
		 }  else
		 if ( __textbuffer[i+2] == '@' )
		 {
			UINT num;
			char buf[255];
			int hei, wid;
			char filename[80];
			num = NextText(i);
			for(int j = 0; j < num - 4; j++) buf[j] = __textbuffer[i+j+4];
			buf[j] = 0;
			sscanf(buf, "%d %d %s", &hei, &wid, filename);
			i = i + num - 1;
			x+= wid;
			__caretheight = hei;
			EvSetFocus(HWindow);
		 }
	  } //  ESC 코드라면
	  else
	  { //  ESC 코드가 아니라면
		 ch[0] = __textbuffer[i];
		 if ( i == 0 )
		 {
			 WFont font;
			 dc.SelectObject(font.GetTFont());
			 __caretheight = font.GetHeight();
			 EvSetFocus(HWindow);
		 }
		 temp = dc.GetTextExtent(ch, 1);

		 if ( temp.cy != __caretheight )
		 {
			 __caretheight = temp.cy;
			 EvSetFocus(HWindow);
		 }
		 if ( 32 <= ch[0] && ch[0] <= 126)
		 {
		  x += temp.cx;
		 }
		 if ( ch[0] == '\n' )
		 {
		  x = 0;
		  y += temp.cy;
		 }
		 if ( ch[0] == '\t' )
		 {
			char te;
			TSize tmp;
			te = ch[0];
			ch[0] = ' ';
			tmp = dc.GetTextExtent(ch, 1);
			x += tmp.cx * __tabsize;
			ch[0] = te;
		 }
	  }
	} //  커런트 인덱스까지계산한다.
	//  __currentindex가 0일경우
	__gotoxy.x = x;
	__gotoxy.y = y;
	SetCaretPos(__viewport.x + __gotoxy.x, __viewport.y + __gotoxy.y);
	return 1;
}



// 메뉴의 New 명령에 응답한다.
void TEditWin::CmEditNew()
{
  if ( __isedited == YES )
	 if ( MessageBox("저장할까요?", "문서가 변경되었습니다.",
			 MB_YESNO) == IDYES) CmEditSaveAs();
  FNew();
}

//  메뉴의 Open에 응답한다.
void TEditWin::CmEditOpen()
{
  if (  __isedited == YES )
		if ( MessageBox("저장할까요?", "문서가 변경되었습니다.",
			 MB_YESNO) == IDYES) CmEditSaveAs();
  TFileOpenDialog::TData FilenameData(OFN_FILEMUSTEXIST|OFN_HIDEREADONLY|
						  OFN_PATHMUSTEXIST,
					  "All Files (*.*)|*.*|Text Files (*.txt)|*.txt|",
					  0, "", "*");
  if ( TFileOpenDialog(this, FilenameData).Execute() == IDOK)
  {
		strcpy(__filename, FilenameData.FileName);
		FOpen(FilenameData.FileName);
  }

}

// 메뉴의 Save에 응답한다.
void TEditWin::CmEditSave()
{
  if ( __isedited == NO ) return;
  if ( strcmp(__filename, "") == 0 ) CmEditSaveAs();
	else  FSave();
}

// 메뉴의 SaveAs에 응답한다.
void TEditWin::CmEditSaveAs()
{
  char file[256]={0};
  char title[256]={0};
  ofn.lStructSize = sizeof(OPENFILENAME);
  ofn.hwndOwner = HWindow;
  ofn.hInstance = 0;
  ofn.lpstrFilter = 0;
  ofn.lpstrCustomFilter = 0;
  ofn.nMaxCustFilter = 0;
  ofn.nFilterIndex = 0;
  ofn.lpstrFile = file;
  ofn.nMaxFile = _MAX_PATH;
  ofn.lpstrFileTitle = title;
  ofn.nMaxFileTitle = _MAX_FNAME + _MAX_EXT;
  ofn.lpstrInitialDir = 0;
  ofn.lpstrTitle = title;
  ofn.Flags = OFN_CREATEPROMPT | OFN_HIDEREADONLY |
				  OFN_PATHMUSTEXIST;
  ofn.nFileOffset = 0;
  ofn.nFileExtension = 0;
  ofn.lpstrDefExt = 0;
  ofn.lCustData = 0l;
  ofn.lpfnHook = 0;
  ofn.lpTemplateName = 0;
  if ( ::GetSaveFileName(&ofn) == IDOK);
  {
	 strcpy(__filename, ofn.lpstrFile);
	 FSaveAs(__filename);
  }
}

// 프로그램을 끝낸다.
void TEditWin::CmExit()
{
  CloseWindow();
}

void TEditWin::CmEditPrint()
{
  Print print("타이틀");
  print.SetBanding(TRUE);
  Printer->Print(this, print, TRUE);
}

void TEditWin::CmEditPreview()
{
  TLayoutWindow* layout = new TLayoutWindow(0);
  layout->SetBkgndColor(GetSysColor(COLOR_APPWORKSPACE));
  TLayoutMetrics metrics;
  metrics.X.Set(lmLeft, lmRightOf, lmParent, lmLeft, 15);
  metrics.Y.Set(lmTop, lmBelow, lmParent, lmTop, 15);

  Print* print = new Print("타이틀");
  TPrintDialog::TData& data = Printer->GetSetup();
  TPrintDC *PrnDC = new TPrintDC(data.GetDriverName(),
								 data.GetDeviceName(),
								 data.GetOutputName(),
								 data.GetDevMode());
  TSize* PrintExtent = new TSize(PrnDC->GetDeviceCaps(HORZRES),
	  PrnDC->GetDeviceCaps(VERTRES));

  TPreviewPage* preview = new
		 TPreviewPage(layout, *print, *PrnDC, *PrintExtent);
  if (PrintExtent->cx > PrintExtent->cy) {
		metrics.Width.Set(lmRight, lmLeftOf, lmParent, lmRight, 15);
		metrics.Height.PercentOf(preview, int((long(PrintExtent->cy)*100)/PrintExtent->cx),
										 lmWidth);
	 } else {
		metrics.Height.Set(lmBottom, lmAbove, lmParent, lmBottom, 15);
		metrics.Width.PercentOf(preview, int((long(PrintExtent->cx)*100)/PrintExtent->cy),
										lmHeight);
	 }
  layout->SetChildLayoutMetrics(*preview, metrics);

  TFrameWindow* frame = new TFrameWindow(this, "Preview", layout);
  frame->Create();
  frame->ShowWindow(SW_SHOWNORMAL);
}

void TEditWin::CmEditSetup()
{
  Printer->Setup(this);
}


//  Find메뉴에 응답하는 함수이다.
void TEditWin::CmSearchFind()
{
  if( !FindReplaceDialog)
  {
		  FindReplaceData.Flags |= FR_DOWN;
		  FindReplaceDialog = new TFindDialog(this, FindReplaceData);
		  FindReplaceDialog->Create();
  }
}

//  Replace메뉴에 응답하는 함수이다.
void TEditWin::CmSearchReplace()
{
  if( !FindReplaceDialog)
  {
		  FindReplaceData.Flags |= FR_DOWN;
		  FindReplaceDialog = new TReplaceDialog(this, FindReplaceData);
		  FindReplaceDialog->Create();
  }
}

//  계속해서 찾는다.
void TEditWin::CmSearchFindNext()
{
  if ( FindReplaceDialog )
  {
		  FindReplaceDialog->UpdateData();
		  FindReplaceData.Flags |= FR_FINDNEXT;
		  DoFind();
		  __drawstate = DS_NORMAL;
		  Invalidate();
  }
}

// 특정한 라인으로 옮겨 간다.
void TEditWin::CmSearchGotoLine()
{
  char gotoline[33] = "";
  TInputDialog(this, "Goto Line", "Enter the goto line : ",
			  gotoline, sizeof(gotoline) ).Execute();
  int linenum;
  linenum = atoi(gotoline);
  if ( linenum == 0 && gotoline[0] != '0' ) return;
  if ( 0 <= linenum && linenum <= GetLastLine() )
  {
	 //  찾아갈 라인이 현재 페이지에 없을 경우 이에 대한 적절한 처리가
	 //  필요하다. 현재 여기서는 찾아갈 라인이 5칸 밑에서 나타나도록 하고
	 //  있다. 물론 출력할 라인이 5보다작으면 추력 라인을 0으로 해준다.

	 int line;
	 __currentindex = GetLineIndex(linenum);
	 line = GetLinePosition( __currentindex);
	 if ( line > 5 ) line -= 5;
	 else line = 0;
		__startindex = GetLineIndex(line);
  }
}


void TEditWin::CmEditCut()
{
	//  CmEditCopy()를 호출한 다음에 블럭설정한 부분을 화면으로
	//  부터 제거하면 된다.
	CmEditCopy();
	deletesubtext(__block.start, __block.end);
	__block.start = 0;
	__block.end = 0;
	__blockmode = DISABLEBLOCK;
	__drawstate = DS_NORMAL;
	Invalidate();
}

void TEditWin::CmEditCopy()
{
	 // 블럭 부분을 메모리에 잡아서 SetClipboardText를 호출하면 된다.
	 UINT j=0;
	 char far* buffer;
	 buffer = (char far*)farmalloc(__block.end - __block.start + 1);
	 for( int i = __block.start; i <= __block.end ;i++)
		 buffer[j++] = __textbuffer[i];
	 HGLOBAL hglobal;
	 char far* lpmemory;
	 hglobal = GlobalAlloc(GHND, __block.end - __block.start + 1);
	 lpmemory = (char far*)GlobalLock(hglobal);
	 for( i=0; i < __block.end - __block.start + 1; i++)
		  *(lpmemory+i) = *(buffer+i);
	 GlobalUnlock(hglobal);
	 TClipboard clip = OpenClipboard();
	 clip.OpenClipboard(HWindow);
	 clip.EmptyClipboard();
	 clip.SetClipboardData(CF_TEXT, hglobal);
	 clip.CloseClipboard();
	 farfree(buffer);
}

void TEditWin::CmEditPaste()
{
	// 블럭 부분을 메모리에 잡아서 GetClipboardText를 호출해주고
	// insertion 함수를 호출해주면 된다.

	HGLOBAL hglobal;
	HGLOBAL hmyglobal;
	char far* lpmemory;
	char far* lpmymemory;

	 TClipboard clip = OpenClipboard();
	 clip.OpenClipboard(HWindow);
	 if ( clip.IsClipboardFormatAvailable(CF_TEXT) == TRUE)
	 {
		 hglobal = clip.GetClipboardData(CF_TEXT);
		 DWORD tmp;
		 tmp = GlobalSize(hglobal);
		 hmyglobal = GlobalAlloc(GHND, tmp);
		 lpmemory =(char far*) GlobalLock(hglobal);
		 lpmymemory = (char far*) GlobalLock(hmyglobal);
		 lstrcpy(lpmymemory, lpmemory);
		 GlobalUnlock(hglobal);
		 GlobalUnlock(hmyglobal);
	 }
	 clip.CloseClipboard();
	insertion(__currentindex, lpmymemory, strlen(lpmymemory));
	__block.start = __currentindex;
	__block.end = __currentindex + strlen(lpmymemory);
	__blockmode = ENABLEBLOCK;
	__drawstate = DS_NORMAL;
	Invalidate();
	AdjustCaret();
	GlobalFree(hmyglobal);
}
void TEditWin::CmFontChange()
{
  cf.lStructSize = sizeof(CHOOSEFONT);
  cf.hwndOwner = HWindow;
  cf.hDC = 0;
  cf.lpLogFont = &logfont;
  cf.Flags = CF_INITTOLOGFONTSTRUCT | CF_SCREENFONTS | CF_EFFECTS;
  cf.rgbColors = 0l;
  cf.lCustData = 0l;
  cf.lpfnHook = NULL;
  cf.lpTemplateName = NULL;
  cf.hInstance = NULL;
  cf.lpszStyle = NULL;
  cf.nFontType = 0;
  cf.nSizeMin = 0;
  cf.nSizeMax = 0;
  if ( ::ChooseFont(&cf) )
  {
	 TColor back;
	 back = __WFont->GetBackColor();
	 delete __WFont;
	 __WFont = new WFont(*cf.lpLogFont);
	 __WFont->Textcolor = TColor(cf.rgbColors);
	 __WFont->SetBackColor(back);
	 UINT len;
	 len = EncodeForm(__currentindex);
	 __currentindex += len;
	 __drawstate = DS_NORMAL;
	 Invalidate();
	 AdjustCaret();
  }
}

void TEditWin::CmFontFourground()
{

  cc.lStructSize = sizeof(CHOOSECOLOR);
  cc.hwndOwner = HWindow;
  cc.hInstance = 0;
  cc.rgbResult = RGB(0x80, 0x80, 0x80);
  cc.lpCustColors = dwcust;
  cc.Flags = CC_RGBINIT | CC_FULLOPEN;
  cc.lCustData = 0l;
  cc.lpfnHook = 0;
  cc.lpTemplateName = 0;

  if ( ::ChooseColor(&cc))
  {
	 __WFont->Textcolor = TColor(cc.rgbResult);
	 UINT len;
	 len = EncodeForm(__currentindex);
	 __currentindex += len;
  }
	 __drawstate = DS_NORMAL;
	 Invalidate();
	 AdjustCaret();
}

void TEditWin::CmFontBackground()
{
  cc.lStructSize = sizeof(CHOOSECOLOR);
  cc.hwndOwner = HWindow;
  cc.hInstance = 0;
  cc.rgbResult = RGB(0x80, 0x80, 0x80);
  cc.lpCustColors = dwcust;
  cc.Flags = CC_RGBINIT | CC_FULLOPEN;
  cc.lCustData = 0l;
  cc.lpfnHook = 0;
  cc.lpTemplateName = 0;
  if (::ChooseColor(&cc))
  {
	 __WFont->Backcolor = TColor(cc.rgbResult);
	 UINT len;
	 len = EncodeForm(__currentindex);
	 __currentindex += len;
  }
	 __drawstate = DS_NORMAL;
	 Invalidate();
	 AdjustCaret();
}

void TEditWin::CmPictureInsert()
{

  TFileOpenDialog::TData FilenameData(OFN_FILEMUSTEXIST|OFN_HIDEREADONLY|
						  OFN_PATHMUSTEXIST,
					  "All Files (*.*)|*.*|Text Files (*.txt)|*.txt|",
					  0, "", "*");
  if ( TFileOpenDialog(this, FilenameData).Execute() == IDOK)
  {
	  UINT len=0;
	  len = EncodePicture(__currentindex, FilenameData.FileName);
	  __currentindex += len;
	  __drawstate = DS_NORMAL;
	  Invalidate();
  }
}

void TEditWin::CmPictureOff()
{
  __drawstate = DS_NORMAL;
  __picturemode = __picturemode ? OFF: ON;
  Invalidate();
}

//  새문서를 만들기 위한 초기화를 행한다.
void TEditWin::FNew()
{
  InitVariable();
  strcpy(__filename, "");
  GetApplication()->MainWindow->SetCaption("No File Name");
  Invalidate();
}


// 실제 파일을 열기 위해서 사용된다.
void TEditWin::FOpen(char * filename)
{
  UINT length;
  UINT  len;
  for(UINT i=0; i < ALLOCATEMEMORY; i++) __textbuffer[i] = 0;
  __handle = open(filename, O_RDONLY | O_BINARY);
  length =(UINT)filelength(__handle);
  len =(unsigned int)read(__handle, (char far*)__textbuffer,length);
  close(__handle);
  GetApplication()->MainWindow->SetCaption(__filename);
  // 파일을 열어서 메모리속으로 읽어들인후 여러 변수에 대한 초기화를 한다.
  InitVariable();
  EvSetFocus(HWindow);
  SetupWindow();
  __lastindex = len;
  __drawstate = DS_NORMAL;
  Invalidate();
}

// 실제 파일을 저장한다.
void TEditWin::FSave()
{
  __handle = open(__filename, O_CREAT | O_BINARY);
  write(__handle, (char far*)__textbuffer, (unsigned)__lastindex);
  close(__handle);
  __isedited = NO;
}


//  이름을 가지고 파일을 다시 저장한다.
void TEditWin::FSaveAs(char far* filename)
{
  __handle = open(filename, O_CREAT | O_BINARY);
  if ( __handle ==  -1 ) MessageBeep(-1);
  write(__handle, (char far*)__textbuffer, (unsigned)__lastindex);
  close(__handle);
  strcpy(__filename, filename);
  __isedited = NO;
  GetApplication()->MainWindow->SetCaption(filename);
}



// 왼쪽 화살표키가 눌러짓을때 상황을 처리한다.
int TEditWin::EditKeyLeft()
{
  // 스크롤 되었을때 다음화면에서 왼쪽 누르면 원래는 스크롤 일어나야 하지만
  // 현재여기서는 캐럿이 고정되어 있도록 하고 있다.
  // 라인 단위 스크롤 함수가 만들어 지면 이 부분이 올바르게 바뀔수 있다.
  if( IsStartIndex() == TRUE ) return 0;
  __currentindex--;
 agi:
  if ( __textbuffer[__currentindex] == ESC )
  {
	 UINT index;
	 index = __currentindex - 2;
	 while( __textbuffer[index] != ESC )
	 {
	  index--;
	  if ( index <= 0 )
	  {
	     __currentindex ++;
		  return 1;
	  }
	 }
	 if ( __textbuffer[__currentindex - 2 ] == '#' )
		__currentindex = index - 1;
	 else if ( __textbuffer[__currentindex - 2 ] == '@' )
		__currentindex = index;
  }
  if ( __textbuffer[__currentindex] == ESC  &&
		 __textbuffer[__currentindex-2] == '#' ) goto agi;
  // 맨처음 인덱스가 아니라면 성공의 의미로 1을 반환한다.
  return 1;
}

// 오른쪽 화살표키가 눌러졌을때 상황을 처리한다.
int TEditWin::EditKeyRight()
{
	if ( IsEndIndex() == TRUE ) return 0;
	if (  __textbuffer[__currentindex] == ESC )
	{
		UINT index;
		index = __currentindex+1;
		while( __textbuffer[index] != ESC ) index++;
		__currentindex = index + 1;
		return 1;
	}
	__currentindex++;
	if ( __textbuffer[__currentindex] == ESC )
	{
	 UINT index;
	 index = __currentindex + 1;
	 while( __textbuffer[index] != ESC ) index++;
	 if ( __textbuffer[__currentindex + 2 ] == '#' )
		__currentindex = index+1;
	 else if ( __textbuffer[__currentindex + 2 ] == '@' )
		__currentindex = __currentindex;
	}

	//  맨 끝이 아니라면 성공의 의미로 1을 반환한다.
	return 1;
}

// 위 화살표키가 눌러졌을때 상황을 처리한다.
int TEditWin::EditKeyUp()
{
//  위에서 마찬가지로 아무런 일도 일어나지 않도록 하고 있다.
//  if ( GetLinePosition(__currentindex) == GetLinePosition(__startindex) )
//		 return 0;
  if ( IsStartLine() == TRUE ) return 0;
  __currentindex = GetLineIndex( GetCurrentLine() - 1 );
	// 첫 라인이 아나라면 성공의 의미로 1을 반환한다.
	return 1;
}

// 아래 화살표키가 눌러졌을때 상황을 처리한다.
int TEditWin::EditKeyDown()
{

  if ( IsEndLine() == TRUE ) return 0;
  __currentindex = GetLineIndex( GetCurrentLine() + 1 );
  // 마지막 라인이 아니라면 성공의 의미로 1을 반환한다.
  return 1;
}

// 현재 커서 위치를 글자를 하나 지운다.
int TEditWin::EditKeyDel()
{
  if ( __currentindex == __lastindex)
			 return 1;

  //  이 부분에서는 그림 제어를 합니다.
  if ( __textbuffer[__currentindex] == ESC)
  {
	 UINT index;
	 index = __currentindex+1;
	 while( __textbuffer[index] != ESC ) index++;
	 deletesubtext(__currentindex, index);
  } else
  deletesubtext(__currentindex, __currentindex);

  //  한자 지우고 나서 당겨진 __currentindex가 서식 문자열을 가리키지
  //  않도록 하기 위해서 이 부분이 필요하다.
  if ( __textbuffer[__currentindex] == ESC &&
		 __textbuffer[__currentindex + 2 ] == '#' )
  {
	 UINT index;
	 index = __currentindex + 1;
	 while( __textbuffer[index] != ESC ) index++;
	 __currentindex = index+1;
  }
  // 현재 인덱스를 유지해야 하므로 __currentindex를 변경시키지 않는다.
 return 1;
}

// 현재 커서의 앞 문자를 하나 지운다.
int TEditWin::EditKeyBack()
{
	EditKeyLeft();
	EditKeyDel();
	return 1;
}

// 텝키를 처리를 하는데 화면으로 텝의 효과를 실제로 처리해주는 것은
// ScrollScreen()에서 해준다.


// 커서를 한 단어 왼쪽으로 이동시킨다.
int TEditWin::EditKeyCtrlLeft()
{
  UINT i;
  i = GetWordStartIndex(__currentindex);
  __currentindex = i;
  return 1;
}

// 커서를 한 단어 오른쪽으로 이동시킨다.
int TEditWin::EditKeyCtrlRight()
{
  UINT i, len;
  i = GetWordStartIndex(__currentindex);
  len = GetWordLength(i);
  __currentindex = i  + len;
  return 1;
}

// 커서를 그 라인의 처음으로 이동시킨다.
int TEditWin::EditKeyHome()
{
	UINT i;
	i = GetLineIndex(GetCurrentLine());
	__currentindex = i;
  return 1;
}

// 커서를 그 라인의 끝으로 이동시킨다.
int TEditWin::EditKeyEnd()
{
	UINT i;
	i = GetLineIndex(GetCurrentLine());
	i = i + GetLineChar(GetCurrentLine() );
	__currentindex = i-1;
	return 1;
}

// 커서를 현재 페이지의 맨 앞으로 이동시킨다.
int TEditWin::EditKeyCtrlHome()
{
	__currentindex = __startindex;
		  return 1;
}

// 커서를 현재 페이지의 맨 뒤로 이동시킨다.
// 문서의 양이 한페이지가 채 되지 않을때는 문서의 맨 끝으로
// 이동 시켜야 한다.

int TEditWin::EditKeyCtrlEnd()
{
  UINT index, line, lastline;
  line = GetLinePosition(__startindex);
  lastline = GetLinePosition(__lastindex);
  line += __lineperpage;
  if ( line > lastline ) line = lastline;
  index = GetLineIndex(line);
  index = index + GetLineChar( line )  - 1;
  __currentindex = index;
  return 1;
}

// 화면을 한 페이지 아래로 옮긴다.
// 역시 현재 화면에 모든 문서가 나타났을 경우 한페이지를 어떻게
// 처리해야 할지 고려해야 한다. 여기서는 문서의 맨 끝라인으로 이동
// 하고 캐럿의 그 라인의 첫 번째 위치에 있게 된다.
int TEditWin::EditKeyPageDown()
{
	UINT line, index, last;
	line = GetLinePosition(__startindex);
	last = GetLinePosition(__lastindex - 1);
	line += __lineperpage;
	line;
	if ( line > last ) line = last ;
	index = GetLineIndex(line);
	__currentindex = __startindex = index;
	return 1;
}

// 화면을 한 페이지 위로 옮긴다.
// 다음 보여줄 한 페이지가 너무 작아서 한페이지에 나타낼수 있다면
// line 에 lineperpage를 빼는 것은 음의 값을 유도한다.
// 따라서 이런 상황이 발생하지 않도록 해주면 된다.
int TEditWin::EditKeyPageUp()
{
  UINT line, index;
  line = GetLinePosition(__startindex);
  // 이 부분이 위에서 설명한 상황을 해결하기 위한 것이다.
  // 즉 현재 화면보다 출력할 라인이 작으면 0 번째 라인을 출력
  // 해주면 된다.
  if ( line > __lineperpage ) line -= __lineperpage;
	 else line = 0;
  index = GetLineIndex(line);
  __currentindex = __startindex = index;
  return 1;
}

// 현재 커서 위치에 있는 단어를 하나 지운다.
int TEditWin::EditKeyCtrlDel()
{
	 UINT index;
	 index = GetWordStartIndex(__currentindex-1);
	 deleteword(index);
	 return 1;
}

// 현재 커서가 있는 라인을 지운다.
int TEditWin::EditKeyCtrlY()
{
	UINT line;
	line = GetCurrentLine();
	deleteline(line);
	return 1;
}

//   블럭 처리에 대한 각종 편집 키를을 처리한다.

int TEditWin::BlockKeyShiftLeft()
{

  EditKeyLeft();
  __block.start = __currentindex;
  __blockmode = ENABLEBLOCK;
  if ( __block.end == 0 ) __block.start = __currentindex;
  if ( __block.start > __block.end )
  {
	 UINT temp;
	 temp = __block.end;
	 __block.end = __block.start;
	 __block.start = temp;
  }
  __drawstate = DS_NORMAL;
  Invalidate();
			return 1;
}

int TEditWin::BlockKeyShiftRight()
{
	 EditKeyRight();
	__block.end = __currentindex;
  __blockmode = ENABLEBLOCK;
  if ( __block.start == 0 ) __block.start = __currentindex;
  if ( __block.start > __block.end )
  {
	 UINT temp;
	 temp = __block.end;
	 __block.end = __block.start;
	 __block.start = temp;
  }
  __drawstate = DS_NORMAL;
  Invalidate();
			return 1;
}


int TEditWin::BlockKeyShiftHome()
{

  __block.end = __currentindex;
  __blockmode = ENABLEBLOCK;
  EditKeyHome();
  __block.start = __currentindex;
  __drawstate = DS_NORMAL;
  Invalidate();
	 return 1;
}

int TEditWin::BlockKeyShiftEnd()
{
	__block.start = __currentindex;
	__blockmode = ENABLEBLOCK;
	EditKeyEnd();
	__block.end = __currentindex;
  __drawstate = DS_NORMAL;
  Invalidate();
		  return 1;
}

int TEditWin::BlockKeyShiftCtrlLeft()
{
  __block.end = __currentindex;
  EditKeyCtrlLeft();
  __block.start = __currentindex;
  __blockmode = ENABLEBLOCK;
  __drawstate = DS_NORMAL;
  Invalidate();
		  return 1;
}

int TEditWin::BlockKeyShiftCtrlRight()
{
  __block.start = __currentindex;
  EditKeyCtrlRight();
  __block.end = __currentindex;
  __blockmode = ENABLEBLOCK;
  __drawstate = DS_NORMAL;
  Invalidate();

  return 1;
}

int TEditWin::BlockKeyCtrlKK()
{
  __block.end = __currentindex;
  __blockmode = ENABLEBLOCK;
  if ( __block.start == 0 ) __block.start = __currentindex;
  if ( __block.start > __block.end )
  {
	 UINT temp;
	 temp = __block.end;
	 __block.end = __block.start;
	 __block.start = temp;
  }
  __drawstate = DS_NORMAL;
  Invalidate();
  return 1;
}

int TEditWin::BlockKeyCtrlKH()
{
  // 전체 영역을 그릴것이 아니라 블럭으로 지정되었던 부분만을
  // 다시 일반영역으로 그려주면된다.
  __blockmode = DISABLEBLOCK;
  __drawstate = DS_NORMAL;
  Invalidate();
  return 1;
}

int TEditWin::BlockKeyCtrlKB()
{

  __blockmode = ENABLEBLOCK;
	 __block.start = __currentindex;
	 if ( __block.end == 0 ) __block.end = __currentindex;
	 if ( __block.start > __block.end )
	 {
		 UINT temp;
		 temp = __block.end;
		 __block.end = __block.start;
		 __block.start = temp;
	 }
	 __drawstate = DS_NORMAL;
	 Invalidate();
	 return 1;
}

int TEditWin::BlockKeyCtrlKC()
{
  CmEditPaste();
  return 1;
}

//  아래 4개 함수는 마우스를 사용한 블럭 설정용 함수이지만
//  여기서는 마우스 메시지에서 모두 처리하기 때문에 아직 작성되지는
//  않았지만 확장을 위해서는 필요한 함수이다.
int TEditWin::BlockMousePress()
{
  return 1;
}

int TEditWin::BlockMouseRelease()
{
		  return 1;
}

int TEditWin::BlockMouseIndex()
{
		  return 1;
}

int TEditWin::BlockMouseMove()
{
			return 1;
}


//  현재의 인덱스 위치에 주어진 문자열을 삽입한다.
//  문자열이 삽입되었을 경우 메모리 overflow가 일어날지에 대한
//  체크는 따로 하지 않는다. 그리고 __lastindex도 여기서 처리
//  해주는 부분이 필요하다. __currentindex는 그자리에 계속남아있는다.
int TEditWin::insertion(UINT pos, char *strings, int length)
{
		  UINT i;
		  for(i = 0; i < __lastindex - pos; i++)
			__textbuffer[ __lastindex-1-i+length] =__textbuffer[__lastindex-1-i];
		  for( i = 0; i < length; i++) __textbuffer[ pos+ i ] = strings[i];
		  __lastindex += length;
		  return 1;
}


//  common 대화상자에 날아오는 메시지를 처리한다.
LRESULT TEditWin::EvFindReplaceMsg(WPARAM, LPARAM lParam)
{
	 if ( FindReplaceDialog )
	 {
			FindReplaceDialog->UpdateData(lParam);

			// 대화상자로 날라오는 메시지를 직접처리한다.
			// 찾기와 바꾸기 대화상자의 메시지 둘다 처리한다.

			if( FindReplaceData.Flags & FR_DIALOGTERM)
			{
					 FindReplaceDialog = 0;
					__drawstate = DS_NORMAL;
					Invalidate();
			}
			if ( FindReplaceData.Flags & FR_FINDNEXT )
			{
				 DoFind();
				 SetFocus();
				 __drawstate = DS_NORMAL;
				 Invalidate();
			}

			if ( FindReplaceData.Flags & FR_REPLACE)
			{
				 DoReplace();
				 SetFocus();
				 __drawstate = DS_NORMAL;
				 Invalidate();
			}
			if ( FindReplaceData.Flags & FR_REPLACEALL)
			{
			  DoReplaceAll();
			  SetFocus();
			  __drawstate = DS_NORMAL;
			  Invalidate();
			}
	 }
		  return 0;
}


// 연속적인 Find를 처리한다.
void TEditWin::DoFind()
{
		  static char *ptr = (__textbuffer + __currentindex);
		  ptr = strstr(ptr, FindReplaceData.FindWhat);
		  if ( ptr == NULL )
		  {
			ptr = __textbuffer;
		  }
		  else
		  {
			 //  찾은 문자열이 현재 페이지에 없을 경우 이에 대한 적절한 처리가
			 //  필요하다. 현재 여기서는 찾은 문자열이 5칸 밑에서 나타나도록 하고
			 //  있다. 물론 출력할 라인이 5보다작으면 추력 라인을 0으로 해준다.



			 int line;
			 __currentindex =(UINT)( ptr - __textbuffer);
			 line = GetLinePosition( __currentindex);
			 if ( line > 5 ) line -= 5;
			 else line = 0;
			 __startindex = GetLineIndex(line);
			 //  다음 찾기를 위해서 포인터를 현재 찾은 문자 다음으로 이동시킨다.
			 ptr += strlen(FindReplaceData.FindWhat);
		  }
}

//  문자열을 replace 한다.
void TEditWin::DoReplace()
{
  char *ptr;
  ptr = strsub(__textbuffer, FindReplaceData.FindWhat,
					FindReplaceData.ReplaceWith);

  //  바꿀 문자열이 현재 페이지에 없을 경우 이에 대한 적절한 처리가
  //  필요하다. 현재 여기서는 찾은 문자열이 5칸 밑에서 나타나도록 하고
  //  있다. 물론 출력할 라인이 5보다작으면 추력 라인을 0으로 해준다.

  int line;
  __currentindex =(UINT)(ptr - __textbuffer);
  line = GetLinePosition( __currentindex);
  if ( line > 5 ) line -= 5;
  else line = 0;
  __startindex = GetLineIndex(line);
}


void TEditWin::DoReplaceAll()
{
	 int line;
	 char *ptr;
	 while( (ptr = strsub(__textbuffer, FindReplaceData.FindWhat,
					FindReplaceData.ReplaceWith)) != NULL)
	{
		//  바꿀 문자열이 현재 페이지에 없을 경우 이에 대한 적절한 처리가
		//  필요하다. 현재 여기서는 찾은 문자열이 5칸 밑에서 나타나도록 하고
		//  있다. 물론 출력할 라인이 5보다작으면 추력 라인을 0으로 해준다.
		__currentindex =(UINT)(ptr - __textbuffer);
	}
	line = GetLinePosition( __currentindex);
		if ( line > 5 ) line -= 5;
		else line = 0;
		__startindex = GetLineIndex(line);
}



// 편집 상수를 만들어 낸다.
int TEditWin::MakeEditKey(UINT key, UINT                                                                                                                          , int )
{

  __keystroke = 0;
  if ( GetKeyState(VK_SHIFT) < 0 ) __keystroke |= 2;
  if ( GetKeyState(VK_CONTROL) < 0 ) __keystroke |= 1;

  // 하나의 키가 눌리워졌을때 처리한다.
  if ( __keystroke == 0 )
			switch( key )
			{
			  case VK_LEFT:      return EK_LEFT;
			  case VK_RIGHT:     return EK_RIGHT;
			  case VK_UP:        return EK_UP;
			  case VK_DOWN:      return EK_DOWN;
			  case VK_DELETE:    return EK_DEL;
			  case VK_BACK:      return EK_BACK;
			  case VK_HOME:      return EK_HOME;
			  case VK_END:       return EK_END;
			  case VK_NEXT:      return EK_PAGEDOWN;
			  case VK_PRIOR:     return EK_PAGEUP;
			 }
  //  이전 키가 컨트롤 키였을때 처리한다.
  if ( __keystroke == 1 )
			switch ( key )
			{
			  case VK_LEFT:      return EK_CTRLLEFT;
			  case VK_RIGHT:     return EK_CTRLRIGHT;
			  case VK_HOME:      return EK_CTRLHOME;
			  case VK_END:       return EK_CTRLEND;
			  case VK_DELETE:    return EK_CTRLDEL;
			  case VK_Y:         return EK_CTRLY;
			}
  // 이전키가 shift키였을때 처리한다.
  if ( __keystroke == 2 )
		  switch( key )
		  {
			  case VK_LEFT : return EK_SHIFTLEFT;
			  case VK_RIGHT : return EK_SHIFTRIGHT;
			  case VK_HOME  : return EK_SHIFTHOME;
			  case VK_END :  return EK_SHIFTEND;
		  }
  // 이전키가 커트롤과 쉬프트키일때 처리한다.
  if ( __keystroke == 3 )
		  switch ( key )
		  {
			  case VK_LEFT : return EK_SHIFTCTRLLEFT;
			  case VK_RIGHT : return EK_SHIFTCTRLRIGHT;
		  }
  // 명령어 모드를 처리한다.
  if ( __commandmode == KEYCTRLK  )
		  if ( VK_A <= key && key <= VK_Z)
		  {
			 switch( key )
			 {
			  case VK_B : return EK_CTRLKB;
			  case VK_C : return EK_CTRLKC;
			  case VK_H : return EK_CTRLKH;
			  case VK_K : return EK_CTRLKK;
			 }
		  }
  if ( GetKeyState(VK_CONTROL) < 0  && GetKeyState(VK_K) < 0 )
		__commandmode = KEYCTRLK;

  return 1;
}

void TEditWin::ProcessEditKey(UINT EditKey)
{
		  switch( EditKey )
		  {
			case EK_LEFT : EditKeyLeft(); break;
			case EK_RIGHT : EditKeyRight(); break;
			case EK_UP: EditKeyUp(); break;
			case EK_DOWN : EditKeyDown(); break;
			case EK_DEL: EditKeyDel(); break;
			case EK_BACK : EditKeyBack(); break;
			case EK_CTRLLEFT: EditKeyCtrlLeft(); break;
			case EK_CTRLRIGHT : EditKeyCtrlRight(); break;
			case EK_HOME :  EditKeyHome(); break;
			case EK_END : EditKeyEnd(); break;
			case EK_CTRLHOME : EditKeyCtrlHome(); break;
			case EK_CTRLEND: EditKeyCtrlEnd(); break;
			case EK_PAGEDOWN : EditKeyPageDown(); break;
			case EK_PAGEUP : EditKeyPageUp(); break;
			case EK_CTRLDEL : EditKeyCtrlDel(); break;
			case EK_CTRLY : EditKeyCtrlY(); break;
			case EK_SHIFTLEFT : BlockKeyShiftLeft(); break;
			case EK_SHIFTRIGHT : BlockKeyShiftRight(); break;
			case EK_SHIFTHOME  : BlockKeyShiftHome(); break;
			case EK_SHIFTEND : BlockKeyShiftEnd(); break;
			case EK_SHIFTCTRLLEFT :  BlockKeyShiftCtrlLeft(); break;
			case EK_SHIFTCTRLRIGHT : BlockKeyShiftCtrlRight(); break;
			case EK_CTRLKK:  BlockKeyCtrlKK(); break;
			case EK_CTRLKH:  BlockKeyCtrlKH(); break;
			case EK_CTRLKB:  BlockKeyCtrlKB(); break;
			case EK_CTRLKC:  BlockKeyCtrlKC(); break;
		  }
}

// 주언진 문자열에서 한 라인을 삭제한다.
int TEditWin::deleteline(int line)
{
	UINT startpos, endpos;
	startpos = GetLineIndex(line);
	endpos = GetLineLength(line) -1 ;
	deletesubtext(startpos, endpos);
	return 1;
}

// 문자열에서 현재 블럭으로 설정되어 있는 부분을 삭제한다.
int TEditWin::deleteselection()
{
		  UINT startpos, endpos;
		  startpos = __block.start;
		  endpos = __block.end;
		  deletesubtext(startpos, endpos);
	return 1;
}

//  문자열에서 시작점과 끝점을 가지고 삭제한다.
//  이 함수가 가장 기본이 되는 함수로 나머지 지우는
//  또는 세로 추가되어지는 함수들은 이 함수를 베이스
//  로 한다.
int TEditWin::deletesubtext(UINT startpos, UINT endpos)
{
  UINT i, j;
  i = startpos, j = endpos;
  while( j+1 != __lastindex )
  {
	__textbuffer[i] = __textbuffer[j+1];
	i++;
	j++;
  }
  __lastindex -= ( endpos - startpos + 1 );
  return 1;
}


// 한단어 지운다.
int TEditWin::deleteword(UINT startpos)
{
  UINT j;
  j = GetWordLength(startpos);
  deletesubtext(startpos, startpos + j);
  return 1;
}

// 현재 커런트 인덱스를 리턴한다.
UINT TEditWin::GetCurrentIndex()
{
	return __currentindex;
}

// 현재 커런트 인덱스를 주어진 위치로 셋한다.
void TEditWin::SetCurrentIndex(UINT pos)
{
  __currentindex = pos;
}

// 문서의 끝을 나타내는 마직막 인덱스를 리턴한다.
UINT TEditWin::GetLastIndex()
{
		  return __lastindex;
}

// 문서의 끝을 나타내는 마직막 인덱스를 주어진 위치로 셋한다.
void TEditWin::SetLastIndex(UINT pos)
{
		  __lastindex = pos;
}

// 문서의 출력 위치를 리턴한다.
UINT TEditWin::GetStartIndex()
{
		  return __startindex;
}

// 문서의 출력 위치를 주어진 위치로 설정한다.
void TEditWin::SetStartIndex(UINT pos)
{
  __startindex = pos;
}

// 주언진 위치가 문서내에서 몇번째 라인에 속하는지 알아낸다.
UINT TEditWin::GetLinePosition(UINT pos)
{
  UINT i, linenumber = 0;
  for(i=0; i <= pos; i++)
  {
	if ( __textbuffer[i] == ESC )
	{
	  while( __textbuffer[i+1] != ESC ) i++;
          i+= 1;
	}
	if( __textbuffer[i] == 10 ) linenumber++;
  }
  return linenumber;
}

// 주어진 라인에 대해서 그 라인의 시작 인덱스를 리턴한다.
UINT TEditWin::GetLineIndex(UINT line)
{
  UINT i = 0, linenum = 0;
  while( linenum != line )
  {
	if ( __textbuffer[i] == ESC )
	{
	  while( __textbuffer[i+1] != ESC )
	  {
		 i++;
		 if ( i >= __lastindex )
		 {
        MessageBeep(-1);
		  TClientDC dd(*this);
		  dd.TextOut(0, 300,"GetLineInex");
		  return i;
		 }
	  }
	  i+=1;
	}
  if ( __textbuffer[i] == 10 ) linenum++;
  i++;
  }
  return i;
}

// 주어진 라인이 몇개의 문자로 이루어져 있는지 리턴한다.
UINT TEditWin::GetLineChar(UINT line)
{
  UINT i, j;
  i = GetLineIndex(line);
  j = i;
  while( i != __lastindex && __textbuffer[i] != 10 )
  {
	 if ( __textbuffer[i] == ESC )
	 {
		while( __textbuffer[i+1] != ESC )i++;
		i++;
	 }
	 i++;
  }
  return i - j + 1;
}

// 현재 라인이 몇번째에 해당하는지 리턴한다.
UINT TEditWin::GetCurrentLine()
{
  return GetLinePosition(__currentindex);
}

// 마지막 라인수를 계산한다.
UINT TEditWin::GetLastLine()
{
  UINT i, linenum = 0;
  for( i = 0; i < __lastindex; i++)
  {
	if ( __textbuffer[i] == ESC)
	{
	while( __textbuffer[i+1] != ESC)
	{
	  i++;
	  if ( i >= __lastindex )
	  {
		  MessageBeep(-1);
		  TClientDC dd(*this);
		  dd.TextOut(0, 300, "GetLastLine");
		  return linenum;
	  }
	}
	i+=1;
	}
	if ( __textbuffer[i] == 10 ) linenum++;
  }
  return linenum;
}

// 현재 라인의 시작 인덱스로부터 커런트 까지의 길이를 리턴한다.
UINT TEditWin::GetLineCurrentIndex()
{
  UINT i;
  i = GetLineIndex(GetCurrentLine());
  return __currentindex - i + 1;
}

//  현재 마우스의 위치와 가장 가까이 있는 텍스트의 인덱스를
//  리턴하는 함수로 왼쪽 버튼을 눌렀을 경우를 처리함
UINT TEditWin::GetMouseIndex(TPoint point)
{
	int i, con= 1;
	int x=0, y=0;
	char ch[2] = { 0, 0};
	TSize temp;
	TClientDC dc(*this);
		dc.SelectObject(__WFont->GetTFont());
		i = __startindex;
	while( con && i != __lastindex)
	{
		if ( __textbuffer[i] == ESC )
		{
		  while( __textbuffer[i+1] != ESC )
		  {
			  i++;
			  if (  i <= __lastindex )
			  {
				  MessageBeep(-1);
				  TClientDC dd(*this);
				  dd.TextOut(0,300, "GetMouseIndex");
				  return i;
			  }
		  }
		  i++;
		}
		ch[0] = __textbuffer[i];
		temp = dc.GetTextExtent(ch, 1);
		if ( ch[0] == 10 )
		{
		  y += temp.cy;
		  x = 0;
		}
		if ( 32<= ch[0] && ch[0] <= 126) x+= temp.cx;
		if ( ch[0] == '\t' )
		{
			char te;
			TSize tmp;
			te = ch[0];
			ch[0] = ' ';
			temp = dc.GetTextExtent(ch, 1);
			x += __tabsize * temp.cx;
			ch[0] =  te;
		}

		if ( abs(x + __viewport.x - point.x ) < temp.cx &&
			  abs(y + __viewport.y - point.y ) < temp.cy )
		{
			 con = 0;
		}
		i++;
	}
	return i;
}

// 캐럿이 문서의 맨 처음인가?
BOOL TEditWin::IsStartIndex()
{
  if ( __currentindex == 0 ) return TRUE;
  else return FALSE;
}

// 캐럿이 문서의 맨 끝에 있는가?
BOOL TEditWin::IsEndIndex()
{
  if ( __currentindex == __lastindex ) return TRUE;
  else return FALSE;
}

// 캐럿이 위치하고 있는 문장이 첫 라인인가?
BOOL TEditWin::IsStartLine()
{
  if ( GetCurrentLine() == 0 ) return TRUE;
  else return FALSE;
}

// 캐럿이 위치하고 있는 라인이 마지막 라인인가?
BOOL TEditWin::IsEndLine()
{
  if ( GetCurrentLine() == GetLastLine() ) return TRUE;
  else return FALSE;
}

// 주어진 위치가 문서의 맨 처음인가?
BOOL TEditWin::IsStartIndex(UINT pos)
{
		  if ( pos == 0 ) return TRUE;
		  else return FALSE;
}

// 주어진 위치가 문서의 맨 끝인가?
BOOL TEditWin::IsEndIndex(UINT pos)
{
		  if ( pos == __lastindex ) return TRUE;
	else return FALSE;
}

// 주어진 라인이 문서의 첫 라인인가?
BOOL TEditWin::IsStartLine(UINT line)
{
  if ( line == 0 ) return TRUE;
  else return FALSE;
}

// 주어진 라인이 문서의 맨 끝라인인가?
BOOL TEditWin::IsEndLine(UINT line)
{
  if ( line == GetLastLine() ) return TRUE;
  else return FALSE;
}

// 주어진 위치내에 있는 단어의 시작 위치를 리턴한다.
UINT TEditWin::GetWordStartIndex(UINT index)
{
	UINT i;
	i = index;
	while( __textbuffer[i] != ' ') i--;
	return i + 1;
}

// 주어진 위치내에 있는 단어의 길이를 리턴한다.
UINT TEditWin::GetWordLength(UINT index)
{
  UINT i, j;
  i = GetWordStartIndex(index);
  j = i;
  while( i != __lastindex && __textbuffer[i] != ' ' ) i++;
  return i - j;
}

// 문자열을 치환한다.
char *TEditWin::strsub(char *s, char *pat, char *rep)
{
 char *ptr, *tptr;
 int plen, rlen;
 tptr = ptr = s;
 plen = strlen(pat);
 rlen = strlen(rep);
 if ( ( ptr = strstr(s, pat)) == NULL )
 {
		  return NULL;
 }
 tptr = (char *) malloc( (strlen(ptr)+1)*sizeof(char) );
 if ( tptr == NULL ) return NULL;
 strcpy(tptr, ptr + plen);
 while(rlen--)
		  *ptr ++ = *rep++;
 strcpy(ptr, tptr);
 free(tptr);
 return ptr - plen;
}



UINT TEditWin::IsEscCode(UINT pos)
{
	 if ( pos < 0 || pos > __lastindex)
	 {
		MessageBeep(-1);
		return 0;
	 }
	 if ( __textbuffer[pos] == ESC ) return YESESC;
	 for(int i = 0; i < 10 && pos - i >0  ; i++)
		 if ( __textbuffer[pos+i] == ESC || __textbuffer[pos-i] == ESC )
			return INESC;
	 return NOESC;
}

UINT TEditWin::GetEscLength(UINT pos)
{
  if ( __textbuffer[pos] != ESC ) return ERROR;
  for(int i = 2; __textbuffer[ pos + i ] != '#'
					 && __textbuffer[ pos + i ] != '@'; i++);
  if( __textbuffer[pos+i] == '#' || __textbuffer[pos+i] == '@' ) return i+1;
  return 0;
}

//  GetLineMaxHeight()와 GetExtendeight()함수는 특정 텍스트에 영향을 미치는
//  서식 인덱스의 값을 알수 있어야 한다.
//   이 함수를 쉽게 구하기 위해서는 그래픽서식들의 최대 높이를 구하고,
//   서식 문자열의 최대 높이를 구하고, 그리고 맨 앞문자의 문자 높이, 이렇게
//   3개의 값을 비교해서 이중 최대 값을 리턴하도록 하면 된다.



UINT TEditWin::NextText(UINT pos)
{
	//  __currentindex를 변경시키지 않는다.
	UINT i;
	if ( 32<= __textbuffer[pos] && __textbuffer[pos] <= 126 ||
			__textbuffer[pos] == '\t' || __textbuffer[pos] == '\n' ) return 0;
	if ( __textbuffer[pos] == ESC )
	{
	  i = 3;
	  while( __textbuffer[ pos+i] != ESC ) i++;
	}
	return i+1;
}

UINT TEditWin::NextText()
{
	//  currentindex를 가지고 작업하기 때문에 그 값이 변경된다.
	int i;
	if ( 32<= __textbuffer[__currentindex] &&
		  __textbuffer[__currentindex] <= 126 ||
		  __textbuffer[__currentindex] == '\t' ||
		  __textbuffer[__currentindex] == '\n' ) return 0;
	if ( __textbuffer[__currentindex] == ESC)
	{
	  i = 2;
	  while( __textbuffer[ __currentindex+i] != '@' &&
		  __textbuffer[__currentindex+i] != '#' );
	  __currentindex += (i + 1);
	}
	return i+1;
}

UINT TEditWin::GetLineLength(UINT line)
{
	UINT start, num;
	start = GetLineIndex(line);
	while( __textbuffer[start] != '\n' )
	{
		num = NextText(start);
		if ( num == 0 ) start++;
		 else start+= (num+1);
		if ( start >= __lastindex )
		{
			TClientDC dd(*this);
			dd.TextOut(0, 300, "GetLineLength");
			return start;
		}
	}
	return start;
}

UINT TEditWin::EncodeForm(UINT index)
{
  char buffer[80];
  sprintf(buffer, "%c %c %ld %ld %d %d %d %d %d %d %d %d %s %c %c",
	 ESC, '#', COLORREF(__WFont->GetTextColor()),
				COLORREF(__WFont->GetBackColor()),
				__WFont->GetHeight(), __WFont->GetWidth(),
			  __WFont->GetEscapement(), __WFont->GetOrientation(),
			  __WFont->GetWeight(), __WFont->GetItalic(),
			  __WFont->GetUnderline(), __WFont->GetStrikeout(),
			  __WFont->GetFaceName(), '#', ESC);
  insertion(index, buffer, strlen(buffer) );
  return strlen(buffer);
}


UINT TEditWin::EncodePicture(UINT index, char *filename)
{
	char buffer[255];
	TDib temp(filename);
//	TFileBitmap temp(filename);
	sprintf(buffer, "%c %c %d %d %s %c %c", ESC, '@',
		 temp.Height(), temp.Width(), filename, '@', ESC);
	insertion(index, buffer, strlen(buffer));
	return strlen(buffer);
}

UINT TEditWin::DecodeForm(UINT index)
{
  char dumy;
  char buffer[80];
  UINT i;
  DWORD tc, bc;
  short int hei, wid, esc, ori, wei, ital, und, str;
  char *face;
  if ( __textbuffer[index] != ESC ) return ERROR;
  buffer[0] = ESC;
  i = 1;
  while(  __textbuffer[index + i] != ESC) buffer[i] = __textbuffer[index+i];
  buffer[i] = ESC;
  sscanf(buffer, "%c %c %ld %ld %d %d %d %d %d %d %d %d %s %c %c",
	&dumy, &dumy, &tc, &bc, &hei, &wid, &esc, &ori,
	  &wei, &ital, &und, str, &dumy, &dumy);
	__WFont->SetHeight(hei);
	__WFont->SetWidth(wid);
	__WFont->SetEscapement(esc);
	__WFont->SetOrientation(ori);
	__WFont->SetWeight(wei);
	__WFont->SetItalic(ital);
  __WFont->SetUnderline(und);
  __WFont->SetStrikeout(str);
  __WFont->SetFaceName(face);
  __WFont->SetTextColor(tc);
  __WFont->SetBackColor(bc);
 return sizeof(buffer);
}

UINT TEditWin::DecodePicture()
{
}


WFont::WFont()
{
  Height = -15;
  Width = Escape = Orient = Weight = 0;
  Italic = Under = Strike = 0;
  strcpy(Facename, "arial");
  Font = new TFont(Facename, Height);
  Backcolor = TColor(255,255,255);
  Textcolor = TColor(0,0,0);
}

WFont::WFont(LOGFONT logfont)
{
  Font = new TFont(&logfont);
  Height = logfont.lfHeight;
  Width = logfont.lfWidth;
  Escape = logfont.lfEscapement;
  Orient = logfont.lfOrientation;
  Weight = logfont.lfWeight;
  Italic = logfont.lfItalic;
  Under = logfont.lfUnderline;
  Strike = logfont.lfStrikeOut;
  strcpy(Facename, logfont.lfFaceName);
  Backcolor = TColor(255,255,255);
  Textcolor = TColor(0,0,0);
}

WFont::~WFont()
{
  delete Font;
}

void WFont::SetHeight(short int height)
{
  Height = height;
  SetFont(Height, Width, Escape, Orient, Weight, Italic,
	  Under, Strike, Facename);
}
void WFont::SetWidth(short int width)
{
	Width = width;
	SetFont(Height, Width, Escape, Orient, Weight, Italic,
	 Under, Strike, Facename);
}
void WFont::SetEscapement(short int escape)
{
	Escape = escape;
	SetFont(Height, Width, Escape, Orient, Weight, Italic,
	 Under, Strike, Facename);
}
void WFont::SetOrientation(short int orient)
{
  Orient = orient;
  SetFont(Height, Width, Escape, Orient, Weight, Italic,
	 Under, Strike, Facename);
}
void WFont::SetWeight(short int weight)
{
	Weight = weight;
	SetFont(Height, Width, Escape, Orient, Weight, Italic,
	 Under, Strike, Facename);
}
void WFont::SetItalic(short int italic)
{
	Italic = italic;
	SetFont(Height, Width, Escape, Orient, Weight, Italic,
	 Under, Strike, Facename);
}
void WFont::SetUnderline(short int under)
{
  Under = under;
  SetFont(Height, Width, Escape, Orient, Weight, Italic,
	Under, Strike, Facename);
}
void WFont::SetStrikeout(short int strike)
{
	Strike = strike;
	SetFont(Height, Width, Escape, Orient, Weight, Italic,
	  Under, Strike, Facename);
}
void WFont::SetFaceName(char *facename)
{
	strcpy(Facename, facename);
	SetFont(Height, Width, Escape, Orient, Weight, Italic,
		Under, Strike, Facename);
}
void WFont::SetFont(short int height, short int width, short int escape,
	short int orient, short int weight, short int italic, short int under,
	short int strike, char* facename)
{
	delete Font;
	Font = new TFont(facename, height, width, escape, orient, weight,
			DEFAULT_PITCH|FF_DONTCARE , italic, under, strike);
}

void WFont::SetBackColor(TColor color)
{
	Backcolor = color;
}
void WFont::SetTextColor(TColor color)
{
	Textcolor = color;
}

TFont WFont::GetTFont()
{
  return *Font;
}
short int WFont::GetHeight()
{
  return Height;
}
short int WFont::GetWidth()
{
  return Width;
}
short int WFont::GetEscapement()
{
  return Escape;
}
short int WFont:: GetOrientation()
{
  return Orient;
}
short int WFont::GetWeight()
{
	return Weight;
}
short int WFont::GetItalic()
{
  return Italic;
}
short int WFont::GetUnderline()
{
  return Under;
}
short int WFont::GetStrikeout()
{
  return Strike;
}
char* WFont::GetFaceName()
{
  return Facename;
}

TColor WFont::GetBackColor()
{
  return Backcolor;
}

TColor WFont::GetTextColor()
{
  return Textcolor;
}


UINT TClientBitmapDC::DrawBitmap(UINT x, UINT y, TBitmap bitmap)
{
	TMemoryDC mdc(*this);
	mdc.SelectObject(bitmap);
	BitBlt(x, y, bitmap.Width(), bitmap.Height(), mdc, 0, 0, SRCCOPY);
	return 0;
}


UINT TClientBitmapDC::DrawBitmap(TPoint point, TBitmap bitmap)
{
  DrawBitmap(point.x, point.y, bitmap);
  return 0;
}

void Print::GetDialogInfo(int& minPage, int& maxPage,
										 int& selFromPage, int& selToPage)
{
  minPage = 0;
  maxPage = 0;
  selFromPage = selToPage = 0;
}


Print::Print(char *name) : TPrintout(name)
{
}

void Print::PrintPage(int page, TRect& rect, unsigned flags)
{
  __printing = YES;
  win->Paint(*DC, FALSE, rect);
  __printing = NO;
  //  여기서 출력을 하면 된다.
}

class TMyApp : public TApplication {
  public:
		TMyApp() : TApplication() {}
		 void InitMainWindow()
		 {
			 TDecoratedFrame* frame = new TDecoratedFrame(
				 0, "No File Name", new TEditWin);
			 SetMainWindow(frame);
			 frame->AssignMenu(EDIT_MENU);
			 TControlBar* cb = new TControlBar(frame);
			 cb->Insert(*new TButtonGadget(IDM_FILENEW, IDM_FILENEW));
			 cb->Insert(*new TButtonGadget(IDM_FILEOPEN,IDM_FILEOPEN));
			 cb->Insert(*new TButtonGadget(IDM_FILESAVE,IDM_FILESAVE));
			 cb->Insert(*new TSeparatorGadget(6));
			 cb->Insert(*new TButtonGadget(IDM_FILEPRINT,IDM_FILEPRINT));
			 cb->Insert(*new TButtonGadget(IDM_FILEPREVIEW,IDM_FILEPREVIEW));
			 cb->Insert(*new TSeparatorGadget(6));
			 cb->Insert(*new TButtonGadget(IDM_EDITCUT,IDM_EDITCUT));
			 cb->Insert(*new TButtonGadget(IDM_EDITCOPY,IDM_EDITCOPY));
			 cb->Insert(*new TButtonGadget(IDM_EDITPASTE,IDM_EDITPASTE));
			 cb->Insert(*new TSeparatorGadget(6));
			 cb->Insert(*new TButtonGadget(IDM_SEARCHFIND,IDM_SEARCHFIND));
			 cb->Insert(*new TButtonGadget(IDM_SEARCHREPLACE,IDM_SEARCHREPLACE));
			 cb->Insert(*new TButtonGadget(IDM_SEARCHFINDNEXT,IDM_SEARCHFINDNEXT));
			 cb->Insert(*new TButtonGadget(IDM_SEARCHGOTOLINE,IDM_SEARCHGOTOLINE));
			 cb->Insert(*new TSeparatorGadget(6));
			 cb->Insert(*new TButtonGadget(IDM_FONTCHANGE,IDM_FONTCHANGE));
			 cb->Insert(*new TButtonGadget(IDM_FONTFOURGROUND,IDM_FONTFOURGROUND));
			 cb->Insert(*new TButtonGadget(IDM_FONTBACKGROUND,IDM_FONTBACKGROUND));
			 cb->Insert(*new TSeparatorGadget(6));
			 cb->Insert(*new TButtonGadget(IDM_PICTUREINSERT,IDM_PICTUREINSERT));
			 cb->Insert(*new TSeparatorGadget(6));
			 cb->Insert(*new TButtonGadget(IDM_PICTUREOFF,IDM_PICTUREOFF,
					 TButtonGadget::NonExclusive));
	 // Add fly-over help hints.
			 cb->SetHintMode(TGadgetWindow::EnterHints);
			 frame->Insert(*cb, TDecoratedFrame::Top);
			 TStatusBar *sb = new TStatusBar(frame, TGadget::Recessed,
												TStatusBar::CapsLock        |
												TStatusBar::NumLock         |
												TStatusBar::ScrollLock      |
												TStatusBar::Overtype);
			 frame->Insert(*sb, TDecoratedFrame::Bottom);
			 SetMainWindow(frame);
		}
};

int OwlMain(int , char* [])
{
  return TMyApp().Run();
}

