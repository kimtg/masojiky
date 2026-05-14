UNIT Proedit;

interface

uses
  SysUtils, WinTypes, WinProcs, Messages, Classes, Graphics, Controls,
  Forms, Dialogs, memunit, scanner, Menus, ExtCtrls, StdCtrls, printers;

type
  Global = class(TObject)
  public
    StartLine, StartCol, LinePerPage, CharPerLine,
    Width, height
     : Word;
    Caret : TPoint;
    constructor Create;
  end;
  TTChildWindow = class(TForm)
    MainMenu1: TMainMenu;
    file1: TMenuItem;
    exit1: TMenuItem;
    N1: TMenuItem;
    print1: TMenuItem;
    N3: TMenuItem;
    close1: TMenuItem;
    saveas1: TMenuItem;
    save1: TMenuItem;
    open1: TMenuItem;
    new1: TMenuItem;
    edit1: TMenuItem;
    gotoline1: TMenuItem;
    N5: TMenuItem;
    again1: TMenuItem;
    replace1: TMenuItem;
    find1: TMenuItem;
    option1: TMenuItem;
    editor1: TMenuItem;
    N6: TMenuItem;
    showstatus1: TMenuItem;
    showtool1: TMenuItem;
    N7: TMenuItem;
    screen1: TMenuItem;
    SaveDialog1: TSaveDialog;
    FontDialog1: TFontDialog;
    FindDialog1: TFindDialog;
    ReplaceDialog1: TReplaceDialog;
    font1: TMenuItem;
    showline1: TMenuItem;
    procedure FormCreate(Sender: TObject);
    procedure FormResize(Sender: TObject);
    procedure FormActivate(Sender: TObject);
    procedure FormDeactivate(Sender: TObject);
    procedure FormPaint(Sender: TObject);
    procedure FormKeyDown(Sender: TObject; var Key: Word;
      Shift: TShiftState);
    procedure FormMouseDown(Sender: TObject; Button: TMouseButton;
      Shift: TShiftState; X, Y: Integer);
    procedure FormKeyPress(Sender: TObject; var Key: Char);
    procedure FormClose(Sender: TObject; var Action: TCloseAction);
    procedure new1Click(Sender: TObject);
    procedure open1Click(Sender: TObject);
    procedure save1Click(Sender: TObject);
    procedure saveas1Click(Sender: TObject);
    procedure close1Click(Sender: TObject);
    procedure print1Click(Sender: TObject);
    procedure exit1Click(Sender: TObject);
    procedure find1Click(Sender: TObject);
    procedure replace1Click(Sender: TObject);
    procedure again1Click(Sender: TObject);
    procedure gotoline1Click(Sender: TObject);
    procedure screen1Click(Sender: TObject);
    procedure showtool1Click(Sender: TObject);
    procedure showstatus1Click(Sender: TObject);
    procedure editor1Click(Sender: TObject);
    procedure font1Click(Sender: TObject);
    procedure FormCloseQuery(Sender: TObject; var CanClose: Boolean);
    procedure FontDialog1Apply(Sender: TObject; Wnd: Word);
    procedure FindDialog1Find(Sender: TObject);
    procedure ReplaceDialog1Replace(Sender: TObject);
    procedure FormDestroy(Sender: TObject);
    procedure fontchange(font : Tfont);
    procedure formact;
    procedure formdeact;
    procedure showline1Click(Sender: TObject);
  private
    procedure custsetfocus(var Message: TWMSYSCOMMAND); Message WM_setfocus;
    procedure custkillfocus(var Message: TWMSYSCOMMAND); Message WM_killfocus;
    { Private declarations }
  public

   Mem : MemoryContent;
   Cur : Global;
   scan : TScanner;
   isedited : boolean;
   Language : TLangType;

   findmode : boolean;
   clos : boolean;
   procedure DrawLine(row : word; line : string; index : word);
   procedure ScrollLine(st, en, alpha : integer);
   procedure DrawPage;

   procedure MoveCaretPos(x, y : integer);

   procedure KeyChar(key : char);
   procedure KeyLeft;
   procedure KeyRight;
   procedure KeyUp;
   procedure KeyDn;
   procedure KeyHome;
   procedure KeyEnd;
   procedure KeyPgup;
   procedure KeyPgDn;
   procedure KeyIns;
   procedure KeyDel;
   procedure KeyBack;
   procedure KeyRet;

   procedure KeyCtlHome;
   Procedure KeyCtlEnd;
   procedure KeyCtlPgUp;
   procedure KeyCtlPgDn;

   procedure KeyCtlY;

   procedure KeyShLeft;
   procedure KeyShRight;
   procedure KeyShUp;
   procedure KeyShDn;
   procedure KeyShHome;
   procedure KeyShEnd;
   procedure KeyShPgup;
   procedure KeyShPgDn;
   procedure KeyShCtlHome;
   Procedure KeyShCtlEnd;
   procedure KeyShCtlPgUp;
   procedure KeyShCtlPgDn;

{   function GetSpace(line : string; col : byte) : word;}

   { 다른 메뉴처리에서는 함수거치지 않고 바로 메뉴이벤트에 의해서 작동된다. }
   procedure open(filename : string);  {open메뉴클릭시 호출된다. 대화상자표시}

   procedure languagechange(lang : TLangType);   {메뉴에는 없지만 스피트바에만 있는 명령처리 }
   procedure showline;         {메뉴에는 없지만 스피트바에만 있는 명령처리}

    { Public declarations }
  end;
var
  TChildWindow : TTChildWindow;
implementation

uses mainform, format, lineinpu, prndia, scropt;
{$R *.DFM}

constructor Global.Create;
begin
  StartLine := 1;
  StartCol := 1;
  LinePerPage := 0;
  CharPerLine :=0;
  Width := 0;
  height := 0;
  Caret :=Point(1, 1);
end;

procedure TTChildWindow.DrawLine(row : word; line : string; index : word);
var
  alpha : integer;
  fore, back : Tcolor;
  tmp : string;
begin
 HideCaret(handle);
 scan.Setline(index, line);
 canvas.pen.color := realcolor[varsyntax1.form[varsyntax1.index].back[ord(TSpace)]];
 canvas.rectangle(0, (row - 1) * cur.Height, clientwidth, row * cur.Height);
 scan.next;
 if showlinechecked then
 begin
   SetTextColor(canvas.handle,
      realcolor[varSyntax1.form[varsyntax1.index].fore[ord(TIdenty)]]);
   Setbkcolor(canvas.handle,
      realcolor[varSyntax1.form[varsyntax1.index].back[ord(TSpace)]]);
   tmp := inttostr(index);
   while length(tmp) < length(inttostr(mem.topline)) do tmp := '0' + tmp; 
   tmp := tmp + ':';
   canvas.textout(- (cur.startcol-1) * cur.Width ,
      (row - 1) * cur.Height, tmp);
   alpha := (length(inttostr(mem.topline)) + 2) * cur.width;
 end else alpha := 0;
{ t := canvas.font.style;}

 if language <> lother then
   while scan.Tokentype <> TNone do
   begin
{   if varSyntax1.form[varsyntax1.index].bold[ord(scan.TokenType)] then
     canvas.font.style := canvas.font.style + [fsbold]
   else canvas.font.style := canvas.font.style - [fsbold];
   if varSyntax1.form[varsyntax1.index].italic[ord(scan.TokenType)] then
      canvas.font.style := canvas.font.style + [fsitalic]
   else canvas.font.style := canvas.font.style - [fsitalic];}
     back := realcolor[varSyntax1.form[varsyntax1.index].back[ord(scan.TokenType)]];
     fore := realcolor[varsyntax1.form[varsyntax1.index].fore[ord(scan.TokenType)]];

     SetBkColor(canvas.handle, back);
     SetTextColor(canvas.handle, fore);
     canvas.TextOut(alpha - (cur.startcol-1) * cur.Width +
        (scan.Startpos - 1) * cur.Width, (row - 1) * cur.Height,
         scan.Token);
     scan.next;
   end
else
begin   {일반에디터면}
   back := realcolor[varSyntax1.form[varsyntax1.index].back[ord(TSpace)]];
   fore := realcolor[varsyntax1.form[varsyntax1.index].fore[ord(TIdenty)]];
   SetBkColor(canvas.handle, back);
   SetTextColor(canvas.handle, fore);
   canvas.TextOut(alpha - (cur.startcol-1) * cur.Width , (row - 1) * cur.Height, line);
end;
{ canvas.font.style := t;}
 ShowCaret(handle);
end;

procedure TTChildWindow.ScrollLine(st, en, alpha : integer);
var
 r1, r2, r3 : TRect;
begin
  r1 := Rect(0, (st - 1) * cur.Height, ClientWidth, en  * cur.Height);
  r2 := Rect(0, 0, clientwidth, clientheight);
{  r2 := Rect(0, (st - 1 - alpha) * cur.height, clientwidth,
             (en - alpha) * cur.height);}
  r3 := Rect(0, 0, 0, 0);
  HideCaret(handle);

{  scrollwindow(handle, 0, - alpha * cur.height, @r1, @r1);}
  scrolldc(canvas.handle, 0, - alpha * cur.height, r1, r2, 0, @r3);
{  canvas.CopyRect(r2, canvas, r1);}
  ShowCaret(handle);
end;

procedure TTChildWindow.DrawPage;
var
  i : word;
begin
 canvas.pen.color := realcolor[varsyntax1.form[varsyntax1.index].back[ord(TSpace)]];
 canvas.rectangle(0, 0, clientwidth, clientheight);
 for i := 1 to cur.LinePerPage do  { 마지막 짤리는 라인은  그리지 않는다. }
    if cur.StartLine + i - 1 <= mem.TopLine then
      DrawLine(i, mem.GetString(cur.StartLine + i - 1), cur.StartLine + i - 1 );
end;

procedure TTChildWindow.MoveCaretPos(x, y : integer);
var
 alpha : integer;
begin
 if  (not clos) and (1 <= x) and (x <= 300) and (1 <= y) and (y <= cur.lineperpage) then
 begin
  cur.caret.x := x;
  cur.caret.y := y;
  if showlinechecked then alpha :=
     (length(inttostr(mem.topline)) + 2) * cur.width else alpha := 0;
  SetCaretPos( alpha + (cur.caret.x - 1) * cur.width - (cur.startcol - 1) * cur.width,
     (cur.caret.y - 1) * cur.height);
  tmdidecframe.colrow.caption :=  inttostr(cur.startline + y - 1) +' : ' + inttostr(x);
 end;
end;

procedure TTChildWindow.KeyChar(key : char);
var
  curline, i, old : word;
  tmp2 : string;
begin
  {251문자가 넘어갔을 경우 처리해야 한다.}
 if cur.caret.x < 256 then
 begin
 if not isedited then begin tmdidecframe.spsave.enabled := true; save1.enabled := true; end;
  isedited := true;
  curline := cur.startline + cur.caret.y - 1;
  tmp2 := mem.GetString(curline);
  if length(tmp2) < cur.caret.x then {캐럿이 문자열끝이후에 있으면  수정 삽입 구분필요없다.}
  begin
    for i := 1 to cur.caret.x - length(tmp2) - 1 do
       appendstr(tmp2, ' ');
    appendstr(tmp2, key);
    mem.SetString(curline, tmp2);
    KeyRight;
  end
  else  {캐럿이 문자열 도중에 있으면 }
  begin
    if mode = false then {수정모드} delete(tmp2, cur.caret.x, 1);
    Insert(key, tmp2, cur.caret.x);
    mem.SetString(curline, tmp2);
    KeyRight;
  end;

  old := scan.isline[curline];
  scan.SetLine(curline, tmp2);
  scan.Next;
  while scan.TokenType <> TNone do scan.Next;
  if old <> scan.isline[curline] then drawpage;

  DrawLine(cur.caret.y, tmp2, curline);{index가 0이면 mem유닛을 참조하지 않음}
 end;
end;

procedure  TTChildWindow.KeyLeft;
begin
 if cur.caret.x > 1 then
 begin
   if cur.caret.x = cur.startcol then
   begin
     if cur.startcol > 10 then dec(cur.startcol, 10)
     else cur.startcol := 1;
     drawpage;
   end;
   dec(cur.caret.x);
   movecaretpos(cur.caret.x, cur.caret.y);
 end;
end;

procedure TTChildWindow.KeyRight;
begin
 if cur.caret.x < 256 then  {  1 ~ 250까지만 갈수 있다.}
 begin
   if cur.caret.x = cur.charperline + cur.startcol - 1 then
   begin
     inc(cur.startcol, 10);
     drawpage;
   end;
   inc(cur.caret.x, 1);
   movecaretpos(cur.caret.x, cur.caret.y);
 end;

end;

procedure TTChildWindow.KeyUp;
begin
  if (cur.startline > 1) and (cur.caret.y = 1) then
  {스타트라인인 2이상고   화면 첫라인이면}
  begin
    dec(cur.startline);
    ScrollLine(1, cur.LinePerPage, -1);
    DrawLine(1, mem.GetString(cur.Startline),cur.Startline );
    movecaretpos(cur.caret.x, cur.caret.y);
 end
 else if cur.caret.y > 1 then
    begin {일반적인 위 화살표}
      dec(cur.caret.y);
      movecaretpos(cur.caret.x, cur.caret.y);
    end
end;

procedure TTChildWindow.KeyDn;
begin
  if cur.startline + cur.caret.y - 1< mem.TopLine then  {마지막 라인이 아니면}
   if cur.caret.y = cur.lineperpage then
   {최소한 탑라인보다 1적고, 현페이지의 마지막 라인이면}
   begin
     inc(cur.startline);
     ScrollLine(2, cur.lineperpage, 1);{위로 스크롤 시키기}
     { 잘리기 마지막 라인출력  }
     DrawLine(cur.lineperpage, mem.GetString(cur.startline +
         cur.lineperpage - 1),cur.startline + cur.lineperpage - 1 );
     {아래 if는 잘리는 라인이 탑라인을 넘어가지 않도록 하기 위한 조치이다.}
     if cur.startline + cur.lineperpage <= mem.Topline then   { 잘리는 라인출력  }
     DrawLine(cur.lineperpage + 1, mem.GetString(cur.startline + cur.lineperpage - 1 + 1),
          cur.startline + cur.lineperpage - 1 + 1 )
     else DrawLine(cur.lineperpage + 1, '', 0); {최소한 이전 잘리는 라인을 공백으로 채워야한다.}
     movecaretpos(cur.caret.x, cur.caret.y);
   end
   else   {일반적인 아래화살표일경우}
   begin
      inc(cur.caret.y);
      movecaretpos(cur.caret.x, cur.caret.y);
   end;
end;

procedure TTChildWindow.KeyHome;
begin
  if cur.startcol <> 1 then
  begin
    cur.startcol := 1;
    drawpage;
  end;
  movecaretpos(1, cur.caret.y);
end;

procedure TTChildWindow.KeyEnd;
begin
  if cur.charperline < mem.GetLength(cur.startline + cur.caret.y - 1) then
  begin
    cur.startcol := mem.GetLength(cur.startline + cur.caret.y - 1) - 10;
    drawpage;
  end;
  cur.caret.x := mem.GetLength(cur.StartLine + cur.caret.y - 1) + 1;
  {여기서  + 1은 마지막 문자뒤로 캐럿을 ㅇ위치시키기 위해서이다.}
  movecaretpos(cur.caret.x, cur.caret.y);
end;

procedure TTChildWindow.KeyPgup;
begin
  if cur.startline > 1 then
  begin
    if cur.startline > cur.lineperpage then
     dec(cur.startline, cur.lineperpage)
    else cur.startline := 1;
    drawpage;
  end
  else if (cur.startline = 1) and (cur.caret.y <> 1) then
    movecaretpos(1, 1);
  movecaretpos(cur.caret.x, cur.caret.y);
end;

procedure TTChildWindow.KeyPgDn;
begin
  if (mem.TopLine > cur.lineperpage) and {한페이지이상이고 마지막라인이 탑라인보다작으면    }
     (cur.startline + cur.lineperpage - 1 < mem.TopLine) then
  begin
    inc(cur.startline, cur.lineperpage);
    drawpage;
    if Mem.TopLine - cur.startline < cur.lineperpage then
      if cur.caret.y > mem.TopLine - cur.startline + 1 then
        movecaretpos(cur.caret.x, mem.TopLine - cur.startline + 1);
  end
  {더이상 다음페이지 없는데 캐럿이 끝아니면, 그리고 첫페이지아니면}
  else if (cur.startline + cur.lineperpage >= mem.Topline) and
          (cur.startline + cur.caret.y - 1  <> mem.TopLine ) and (cur.startline <> 1)then
    movecaretpos(cur.caret.x, mem.Topline - cur.startline + 1);
  movecaretpos(cur.caret.x, cur.caret.y);
end;

procedure TTChildWindow.KeyIns;
begin
  if Mode = true then mode := false else mode := true;
  if mode = true then tmdidecframe.editmode.caption := '끼워넣기'
  else tmdidecframe.editmode.caption := '겹쳐쓰기';
end;

procedure TTChildWindow.KeyDel;
var
  tmp, tmp2 : string;
  curline, curcol, old, i : word;
  ch : char;
begin
 if not isedited then begin tmdidecframe.spsave.enabled := true; save1.enabled := true;end;
 isedited := true;
 curline := cur.startline + cur.caret.y - 1;
 curcol := cur.caret.x;{채럿좌표가 cur.starcol을 고려한 값이다.}
  if (mem.getlength(1) >= 1 ) and ((curline <> mem.TopLine)
  {첫라인이 1보다 크거나 마지막라인의 끝이아니면}
      or (curcol  <= mem.getlength(mem.Topline))) then
  begin
    if curcol <= mem.getlength(curline) then
    begin  { 라인안에서 한문자 지우기 }
      tmp2 := mem.GetString(curline);
      ch := tmp2[curcol];
      Delete(tmp2, curcol, 1);
      mem.setstring(curline, tmp2);

     {이 코드는 많은 부분에서 참조되는데 커맨트에 대한 변경이 있는지 조사한다.}
      if language <> LOther then
      begin
        old := scan.isline[curline];
        scan.SetLine(curline, tmp2);
        scan.check := true;
        scan.Next;
        while scan.TokenType <> TNone do scan.Next;
        if old <> scan.isline[curline] then drawpage;
            {화면전체를 하지 말고 필요한 부분만 할수있는 방법있을 것이다.}
        DrawLine(cur.caret.y, mem.getstring(curline), curline);
      end;
    end
    else
    begin  { 라인 끝에서면 아랫라인을 합쳐서 지우기 }
      if mem.Topline  > 1 then
      begin
        tmp := mem.GetString(curline) +mem.GetString(curline + 1);
        mem.SetString(curline, tmp);
        mem.DelLine(curline + 1);

        {scan의 isline값을 변경시켜야한다.}
        for i := curline + 1 to mem.Topline do scan.isline[i] := scan.isline[i + 1];
        old := scan.isline[curline];
        scan.setline(curline, tmp);
        scan.process := true;
        scan.next;
        while scan.tokentype <> TNone do scan.next;
        if old <> scan.isline[curline] then drawpage;

        ScrollLine(cur.caret.y + 2, cur.lineperpage, 1);
        DrawLine(cur.caret.y, tmp,0);
        if cur.startline+cur.lineperpage-1 <= mem.Topline then
         DrawLine(cur.lineperpage, mem.getstring(cur.startline+cur.lineperpage-1),
           cur.startline+cur.lineperpage-1) {잘리기전마지막라인}
        else DrawLine(cur.lineperpage, '',0);
        if cur.startline+cur.lineperpage <= mem.Topline then
        DrawLine(cur.lineperpage + 1, mem.getstring(cur.startline+cur.lineperpage),
          cur.startline+cur.lineperpage){잘리는 라인출력}
        else DrawLine(cur.lineperpage + 1, '',0);
      end;
    end;
  end;
end;

procedure TTChildWindow.KeyBack;
begin
  KeyLeft;
  KeyDel;
end;

procedure TTChildWindow.KeyRet;
var
  curline, curcol, i, j, old, k : word;
  tmp, tmp1, tmp2 : string;
begin
 if not isedited then begin tmdidecframe.spsave.enabled := true;save1.enabled := true;end;
 isedited := true;
 curline := cur.startline + cur.caret.y - 1;
 curcol := cur.caret.x;
 if mode = true then  {십입모드면}
 begin
  if curcol <= mem.getlength( curline ) then  {라인 중에서 리턴이 눌려짐}
  begin
     tmp := mem.Getstring(curline);
     tmp1 := copy(tmp, curcol, length(tmp) - curcol + 1);  {   curcol ~ 리인끝까지 얻기;}
     tmp2 := copy(tmp, 1, curcol - 1);{1 ~ curcol - 1 까지 얻기;}
     mem.InsLine(curline , '');

     {중간에 한라인 추가되었기 때문에 scan의 isline위치변경해야한다. }
     for i := mem.topline downto curline + 2 do scan.isline[i] := scan.isline[i-1];

     mem.SetString(curline, tmp2);
     k := 1;
     if varscreen1.autoindenty then
         while tmp2[k] = ' ' do
         begin
           tmp1 := ' ' + tmp1;inc(k);
         end;
     mem.SetString(curline + 1, tmp1);
 {     scan.isline[curline] := 0;
     scan.isline[curline + 1] := 0;}

     if cur.caret.y = cur.lineperpage then
     begin
      KeyDn;{페이지 마지막이면 한라인 스크롤}
      drawline(cur.lineperpage - 1, tmp2, curline - 1);
      drawline(cur.lineperpage, tmp, curline);
      movecaretpos(1, cur.caret.y);
     end
     else
     begin
      ScrollLine(cur.caret.y + 1, cur.lineperpage - 1, - 1);
      DrawLine(cur.caret.y, tmp2, curline);
      DrawLine(cur.caret.y + 1, tmp1, curline + 1);
      movecaretpos(1, cur.caret.y + 1);
     end;
  end
  else   {라인끝에서 리턴이 눌려짐}
  begin
     mem.InsLine(curline + 1, '');
     {중간에 한라인 추가되었기 때문에 scan의 isline위치변경해야한다. }
     for i := mem.topline downto curline + 2 do scan.isline[i] := scan.isline[i-1];
     scan.isline[curline + 1] := 0;
     if cur.caret.y = cur.lineperpage then KeyDn;{페이지 마지막이면 한라인 스크롤}
     ScrollLine(cur.caret.y + 1, cur.lineperpage, - 1);
     drawline(cur.caret.y + 1, '', curline + 1);
     if cur.caret.y = cur.lineperpage then movecaretpos(1, cur.caret.y)
     else movecaretpos(1, cur.caret.y + 1);
  end;
 end { 십입모드 끝}
 else {수정모드면}
 begin
   if curline = mem.topline then{마지막라인이면 수정모드라도 한라인추가해야 한다.}
    mem.Addline('');
    if cur.caret.y = cur.lineperpage then KeyDn; {페이지 마지막이면 한라인 스크롤}
    if cur.caret.y = cur.lineperpage then movecaretpos(1, cur.caret.y)
    else movecaretpos(1, cur.caret.y + 1);
 end;
  if cur.startcol <> 1 then begin cur.startcol := 1; drawpage; end;
  if varscreen1.autoindenty then
  begin
    tmp := mem.getstring(cur.startline + cur.caret.y - 2);
    i := 1;
    j := mem.getlength(cur.startline + cur.caret.y - 2);
    while (i <= j) and (tmp[i] = ' ') do inc(i);
    movecaretpos(i, cur.caret.y);
  end;
  if language <> LOther then
     begin
       old := scan.isline[curline];
       scan.SetLine(curline, tmp2);
       scan.check := true;
       scan.Next;
       while scan.TokenType <> TNone do scan.Next;
       if old <> scan.isline[curline] then drawpage;
       {화면전체를 하지 말고 필요한 부분만 할수있는 방법있을 것이다.}

       old := scan.isline[curline + 1];
       scan.SetLine(curline + 1, tmp1);
       scan.check := true;
       scan.Next;
       while scan.TokenType <> TNone do scan.Next;
       if old <> scan.isline[curline + 1] then drawpage;
       {화면전체를 하지 말고 필요한 부분만 할수있는 방법있을 것이다.}
  end;
  if showlinechecked then drawpage;
end;

procedure TTChildWindow.KeyCtlHome;
begin
 if (mem.topline <> 0) and (cur.startline <> 1) then
 begin
    cur.startline := 1;
    drawpage;
    movecaretpos(1, 1);
 end else if cur.startline = 1 then movecaretpos(1, 1);
end;

procedure TTChildWindow.KeyCtlEnd;
var
 i : integer;
begin
  if mem.topline > cur.lineperpage then
  begin
    i := cur.startline;
    cur.startline := mem.topline - (cur.lineperpage div 2);
    {전체화면의 반크기에 차도록 시작라인을 조절한다.}
    if i <> cur.startline then drawpage;
    movecaretpos(mem.GetLength(mem.topline) + 1, cur.lineperpage div 2 + 1);
  end
  else {탑라이이 한페이지도 안되면}
   movecaretpos(mem.GetLength(mem.topline) + 1, mem.topline);
end;

procedure TTChildWindow.KeyCtlPgUp;
begin
  movecaretpos(cur.caret.x, 1);
end;

procedure TTChildWindow.KeyCtlPgDn;
var
 y : integer;
begin
 if mem.topline > 0 then
 begin
   y := cur.lineperpage;
   if mem.TopLine < cur.startline + cur.lineperpage - 1 then
     y := mem.TopLine - cur.startline + 1;
   movecaretpos(cur.caret.x, y);
 end;
end;

procedure TTChildWindow.KeyCtlY;
begin
  if not isedited then begin tmdidecframe.spsave.enabled := true; save1.enabled := true;end;
  isedited := true;
  if cur.startline + cur.caret.y - 1 = mem.topline then
    mem.addline('');
  mem.delline(cur.startline + cur.caret.y - 1);
  {delline에서 범위체크하므로 여기서 이중으로 할필요없다.}
  {scan의 isline값을 변경해야한다.}
  drawpage;
end;

procedure TTChildWindow.KeyShLeft;
begin
end;

procedure TTChildWindow.KeyShRight;
begin
end;

procedure TTChildWindow.KeyShUp;
begin
end;

procedure TTChildWindow.KeyShDn;
begin
end;

procedure TTChildWindow.KeyShHome;
begin
end;

procedure TTChildWindow.KeyShEnd;
begin
end;

procedure TTChildWindow.KeyShPgup;
begin
end;

procedure TTChildWindow.KeyShPgDn;
begin
end;

procedure TTChildWindow.KeyShCtlHome;
begin
end;

Procedure TTChildWindow.KeyShCtlEnd;
begin
end;

procedure TTChildWindow.KeyShCtlPgUp;
begin
end;

procedure TTChildWindow.KeyShCtlPgDn;
begin
end;

{function TTChildWindow.GetSpace(line : string; col : byte) : word;
begin
  Result := varscreen1.tabsize;
end;}

procedure TTChildWindow.open(filename : string);
var
 tmp : string;
 line, col : word;
begin
   mem.open(filename);
   line := 1;
   col := 1;
   mem.replacestr(line, col, '     ', #9, true);
   mem.filename := filename;
   Caption := filename;
   tmp := extractfileext(filename);
   tmp := lowercase(tmp);
   if (tmp = '.cpp') or (tmp = '.c') or (tmp = '.h') or (tmp = '.hpp') then languagechange(lc)
   else if tmp = '.pas' then languagechange(lpascal)
     else if (tmp = '.bas') or (tmp = '.dfm') then languagechange(lbasic)
       else languagechange(lOther);
{   drawpage;}
end;

procedure TTChildWindow.languagechange(lang : TLangType);
begin
   language := lang;
   case language of
     lc : tmdidecframe.splangc.down := true;
     lpascal : tmdidecframe.splangpas.down := true;
     lbasic : tmdidecframe.splangvb.down := true;
     lother : tmdidecframe.splangother.down := true;
   end;
   scan.setlanguage(language);
   cur.startline := 1;
   cur.StartCol := 1;
   drawpage;
   movecaretpos(1,1);
end;

procedure TTChildWindow.showline;
var
 i : integer;
begin
  if showlinechecked then showlinechecked := false
  else showlinechecked := true;
  tmdidecframe.spshowline.down := showlinechecked;
  showline1.checked := showlinechecked;
  for i := 0 to tmdidecframe.mdichildcount - 1  do
        (tmdidecframe.mdichildren[i] as TTChildWindow).drawpage;
  setfocus;
  movecaretpos(cur.caret.x, cur.caret.y);
  if showlinechecked then tmdidecframe.lineinfo.caption := '문번호보이기'
  else tmdidecframe.lineinfo.caption := '';
end;

procedure TTChildWindow.FormCreate(Sender: TObject);
begin
  mem := MemoryContent.create;
  cur := Global.create;
  scan := TScanner.Create(language);
  color := realcolor[varsyntax1.form[varsyntax1.index].back[ord(TSpace)]];
  language := LOther;
  findmode := false;
  clos := false;
  save1.enabled := false;
  if isedited then begin tmdidecframe.spsave.enabled := false; save1.enabled := false;end;
  isedited := false;
  canvas.font := editfont;
  cur.height := canvas.textheight(' ');
  cur.width := canvas.textwidth  (' ');
  cur.lineperpage := clientHeight div cur.height;
  cur.charperline := clientWidth div cur.width;
  windowstate := wsmaximized;
end;

procedure TTChildWindow.FormResize(Sender: TObject);
begin
  cur.lineperpage := clientHeight div cur.height;
  cur.charperline := clientWidth div cur.width;
end;

procedure TTChildWindow.FormActivate(Sender: TObject);
begin
  FormAct;
  languagechange(language);
  tmdidecframe.spsave.enabled := isedited;
  save1.enabled := isedited;
end;

procedure TTChildWindow.FormDeactivate(Sender: TObject);
begin
  formdeact;
end;

procedure TTChildWindow.FormAct;
begin
  CreateCaret(handle, 0, 3, cur.height);
  movecaretpos(cur.caret.x, cur.caret.y);
  showcaret(handle);
end;

procedure TTChildWindow.FormDeact;
begin
  hidecaret(handle);
  destroycaret;
end;

procedure TTChildWindow.FormPaint(Sender: TObject);
begin
  drawpage;
end;

procedure TTChildWindow.FormKeyDown(Sender: TObject; var Key: Word;
  Shift: TShiftState);
begin
  case key of
    vk_left : KeyLeft;
    vk_right : KeyRight;
    vk_up : KeyUp;
    vk_down : KeyDn;
    vk_home : if GetKeyState(vk_control)  < 0 then KeyCtlHome
              else KeyHome;
    vk_end :  if GetKeyState(vk_control)  < 0 then KeyCtlEnd
              else KeyEnd;
    vk_next : if GetKeyState(vk_control) < 0 then KeyCtlPgDn
              else KeyPgDn;
    vk_prior : if GetKeyState(vk_control) < 0 then KeyCtlPgUp
              else KeyPgUp;
    vk_insert : KeyIns;
    vk_delete : KeyDel;
    vk_back : KeyBack;
    vk_Return : KeyRet;
    vk_f11 :
      key := vk_f11;
{    vk_Tab : if GetKeyState(vk_menu) >=0 then KeyTab;}
    89 : if GetKeyState(vk_control) < 0 then KeyCtlY; {89 = vk_y}
  end;
  if findmode then begin drawpage; findmode := false; end;
end;

procedure TTChildWindow.FormMouseDown(Sender: TObject; Button: TMouseButton;
  Shift: TShiftState; X, Y: Integer);
var
  tx, ty : integer;
  newline : word;
begin
  tx := (x div cur.width) + 1;
  ty := (y div cur.height) + 1;
  newline := cur.startline + ty - 1;
  if newline > mem.TopLine then
    movecaretpos(tx + cur.startcol - 1, mem.TopLine - cur.startline + 1)
  else movecaretpos(tx + cur.startcol - 1, ty);
  if findmode then begin drawpage; findmode := false; end;
end;

procedure TTChildWindow.custsetfocus(var Message: TWMSYSCOMMAND);
begin
 if canfocus then formact;
end;

procedure TTChildWindow.custkillfocus(var Message: TWMSYSCOMMAND);
begin
 formdeact;
end;

procedure TTChildWindow.FormKeyPress(Sender: TObject; var Key: Char);
begin
 {라인의 끝을 벗어난 곳에서 스페이스는 오른쪽 화살표와 같은 의미여야한다.}
 if ord(key)  >= 32 then
   if (ord(key)=32 )and (cur.startline + cur.caret.y - 1  <= mem.topline) and
   (mem.getlength(cur.startline + cur.caret.y - 1) < cur.caret.x) then
     KeyRight
   else KeyChar(key);
end;

procedure TTChildWindow.FormClose(Sender: TObject;
  var Action: TCloseAction);
begin
    if TMDIDecFrame.MDIChildCount = 1 then
    begin
     TMDIDecFrame.toolbar1.visible := false;
     TMDIDecFrame.toolbar2.visible := true;
     TMDIDecFrame.statusbar1.visible := false;
    end;
    Action := caFree;
    clos := true;
end;

procedure TTChildWindow.new1Click(Sender: TObject);
begin
 TMDIDecFrame.New1Click(Sender);
end;

procedure TTChildWindow.open1Click(Sender: TObject);
begin
 TMDIDecFrame.Open1Click(Sender);
end;

procedure TTChildWindow.save1Click(Sender: TObject);
begin
   if comparestr(caption, '이름없음') = 0 then
     saveas1click(Sender)
   else mem.save(mem.filename);
   if isedited then begin tmdidecframe.spsave.enabled := false;save1.enabled := false;end;
   isedited := false;
end;

procedure TTChildWindow.saveas1Click(Sender: TObject);
begin
  if Savedialog1.execute then
  begin
    mem.save(savedialog1.filename);
    caption := savedialog1.filename;
    if isedited then begin tmdidecframe.spsave.enabled := false;save1.enabled := false;end;
    isedited := false;
  end;
end;

procedure TTChildWindow.close1Click(Sender: TObject);
begin
 Close;
end;

procedure TTChildWindow.print1Click(Sender: TObject);
var
  Varprint2 : varprint;
  header, toplength, maxlength, i, startline, lineperpage, charperline,
     charwidth, pagenum, x, y, ne  : integer;
  morepage : boolean;
  str : string;
begin
  TPrintDia.outfile.caption := mem.filename;
  if mem.filename = '' then TPrintDia.outfile.caption := '이름없음';
  TPrintDia.showmodal;
  if TPrintDia.ModalResult = mrok then
  begin
    printer.canvas.font.name := '굴림체';
    toplength := length(inttostr(mem.topline));
    printer.canvas.font.height := (printer.pageheight) div 75;
    header := printer.canvas.font.height;
    charwidth := printer.canvas.textwidth(' ');

    maxlength := 0;
    for i := 1 to mem.topline do
       if maxlength < mem.getlength(i) then maxlength := mem.getlength(i);
    if tprintDia.linenum.checked then inc(maxlength, toplength + 2);
    maxlength := maxlength + tprintdia.marginspin.value;
    if maxlength * charwidth > printer.pagewidth then ne :=
          trunc(printer.pagewidth / maxlength )
    else ne := charwidth;
    printer.canvas.font.height := trunc(printer.canvas.font.height * (ne / charwidth)) ;
    printer.canvas.font.pitch := fpfixed;

    lineperpage := (printer.pageheight - header) div printer.canvas.font.height;
    charperline := printer.pagewidth div charwidth;
    if tprintDia.linenum.checked then
       charperline := charperline - (toplength + 2);
    charperline := charperline - tprintdia.marginspin.value;

    startline := 1;
    pagenum := 1;
    morepage := true;
    Printer.BeginDoc;
    while morepage do
    begin
      if TPrintDia.header.checked then
      begin
        str := extractfilename(mem.filename);
        if str = '' then str := '이름없습';
        printer.canvas.textout(0, 0, str);
        str := '페이지 ' + inttostr(pagenum);
        printer.canvas.textout(printer.pagewidth - (8+ toplength) *
           charwidth - 4*charwidth, 0, str);
      end;
      for i := startline to startline + lineperpage - 1 do
        if i <= mem.topline then
        begin
           x := tprintdia.marginspin.value * charwidth;
           y := (i - startline) * printer.canvas.font.height + header;
           if tprintdia.linenum.checked then
           begin
             str := inttostr(i);
             while length(str) < toplength do str := '0' + str;
             printer.canvas.textout(x, y , str+':');
             inc(x, (toplength + 2)  * charwidth);
           end;
           printer.canvas.textout(x, y , mem.getstring(i));
        end;
      morepage := false;
      if startline + lineperpage <= mem.topline then
      begin printer.newpage; startline := startline + lineperpage; morepage := true ;inc(pagenum);end;
    end;
  Printer.EndDoc;
 end
 else varprint1 := varprint2;
end;

procedure TTChildWindow.exit1Click(Sender: TObject);
begin
  TMDIDecFrame.Exit1Click(Sender);
end;

procedure TTChildWindow.find1Click(Sender: TObject);
begin
 finddialog1.findtext := mainform.findstr;
 FindDialog1.execute;
end;

procedure TTChildWindow.replace1Click(Sender: TObject);
begin
 replacedialog1.findtext := mainform.findstr;
 replacedialog1.replacetext := mainform.replacestr;
 ReplaceDialog1.execute;
 drawpage;
end;

procedure TTChildWindow.again1Click(Sender: TObject);
begin
  FindDialog1Find(FindDialog1);
  drawpage;
end;

procedure TTChildWindow.gotoline1Click(Sender: TObject);
begin
  TLineInput.linenum.minvalue := 0;
  TLineInput.linenum.maxvalue := mem.Topline;
  TLineInput.ShowModal;

  if TLineinput.modalresult = mrok then
  begin
     if (1 <= TLineInput.linenum.value) and (TLineInput.linenum.value <= mem.topline) then
     begin
      if (tlineinput.linenum.value < cur.startline)or
       (tlineinput.linenum.value > cur.startline + cur.lineperpage - 1) then
         cur.startline := TLineInput.linenum.value - cur.lineperpage +
         ( cur.lineperpage div 2);
      cur.startcol := 1;
      movecaretpos(1, tlineinput.linenum.value - cur.startline + 1);
      drawpage;
     end;
  end;
end;

procedure TTChildWindow.screen1Click(Sender: TObject);
var
  varscreen2 : varscreen;
begin
 varscreen2 := varscreen1;
 TScreenformat.autoindenty.checked := varscreen1.autoindenty;
 case language of
   LC : TScreenformat.langc.checked := true;
   LPascal: TScreenformat.langdelphi.checked := true;
   LBasic: TScreenformat.langvb.checked := true;
   LOther : TScreenformat.langother.checked := true;
 end;
 TScreenFormat.ShowModal;
 if TScreenFormat.ModalResult = mrok then
 begin
    if TScreenFormat.langc.checked then languagechange(LC)
    else if TScreenFormat.langdelphi.checked then languagechange(LPascal)
     else if TScreenFormat.langvb.checked then languagechange(LBasic)
       else if TScreenformat.langother.checked then languagechange(LOther);
    varscreen1.autoindenty := TScreenFormat.autoindenty.checked;
 end else varscreen1 := varscreen2;
end;

procedure TTChildWindow.showtool1Click(Sender: TObject);
begin
 if showtool1.checked then showtool1.checked := false
 else showtool1.checked := true;
 Tmdidecframe.toolbar1.visible := showtool1.checked;
end;

procedure TTChildWindow.showstatus1Click(Sender: TObject);
begin
 if showstatus1.checked then showstatus1.checked := false
 else showstatus1.checked := true;
 Tmdidecframe.statusbar1.visible := showstatus1.checked;
end;

procedure TTChildWindow.editor1Click(Sender: TObject);
var
  varsyntax2 : varsyntax;
  i : integer;
begin
  varsyntax2 := varsyntax1;
  TSyntaxOption.element.itemindex := 0;
  TSyntaxOption.showModal;
  if TSyntaxOption.ModalResult = mrok then
  begin
    for i := 0 to tmdidecframe.mdichildcount - 1  do
    begin
      (tmdidecframe.mdichildren[i] as TTChildWindow).color :=
          realcolor[varsyntax1.form[varsyntax1.index].back[ord(TSpace)]];
      (tmdidecframe.mdichildren[i] as TTChildWindow).drawpage;
    end;
  end
  else varsyntax1 := varsyntax2;
end;

procedure TTChildWindow.font1Click(Sender: TObject);
var
 i : integer;
begin
 fontdialog1.font := canvas.font;
 if fontdialog1.Execute then
 begin
   editfont := fontdialog1.font;
   for i:= 0 to tmdidecframe.mdichildcount -1 do
     (tmdidecframe.mdichildren[i] as TTChildWindow).fontchange(fontdialog1.font);
 end;
 formdeact;
 formact;
end;

procedure TTChildWindow.fontchange(font : TFont);
begin
   canvas.font := font;
   canvas.font.pitch := fpfixed;
   canvas.font.style := canvas.font.style - [fsBold, fsItalic, fsUnderline, fsStrikeOut];
   cur.startline := 1;
   cur.startcol := 1;
   movecaretpos(1,1);
   cur.height := canvas.textheight(' ');
   cur.width := canvas.textwidth  (' ');
   cur.lineperpage := clientHeight div cur.height;
   cur.charperline := clientWidth div cur.width;
   drawpage;
end;

procedure TTChildWindow.FormCloseQuery(Sender: TObject;
  var CanClose: Boolean);
var
  DialogValue: Integer;
begin
  if isedited then
  begin
    DialogValue := MessageDlg(mem.filename + '변경되었습니다. 저장할까요?',
              mtConfirmation, [mbYes, mbNo, mbCancel], 0);
    case DialogValue of
      id_Yes: Save1Click(Self);
      id_Cancel: CanClose := False;
    end;
  end;
end;

procedure TTChildWindow.FontDialog1Apply(Sender: TObject; Wnd: Word);
begin
 font1Click(Sender);
end;

procedure TTChildWindow.FindDialog1Find(Sender: TObject);
var
  x, y, value : word;
  lop : boolean;
begin
  x := cur.startline + cur.caret.y - 1;
  y := cur.caret.x;
  lop := true;
  mainform.findstr := findDialog1.findtext;
  while lop do
  begin
    lop := false;
    if mem.findstr(x, y, finddialog1.findtext) then
    begin
  {    cur.startline := x;}  {x는  라인을 y는 컬럼을 뜻한다.}
      if x > cur.startline + cur.lineperpage - 1 then
         cur.startline := x - cur.lineperpage + (cur.lineperpage div 2);
      if y > cur.charperline then begin cur.startcol := y - cur.charperline +
          ( cur.charperline div 2) ; drawpage; end
      else cur.startcol := 1;
      cur.caret.x := y + length(finddialog1.findtext);
      cur.caret.y := x - cur.startline + 1;
      movecaretpos(cur.caret.x, cur.caret.y);
      drawpage;
      SetBkColor(canvas.handle, $000111dd);
      SetTextColor(canvas.handle, 0);
      canvas.textout( -(cur.startcol - 1) * cur.width  + (y - 1) * cur.width,
        (x - cur.startline + 1 - 1) * cur.height
        , finddialog1.findtext);
      findmode := true;
      Finddialog1.closedialog;
    end
    else
    if MessageDlg('찾는 문자열이 없습니다. 처음부터 다시 찾을까요?',
              mtConfirmation, [mbYes, mbNo], 0) = id_yes then
    begin   x := 1; y := 1; lop := true; cur.startline := 1; cur.startcol := 1;end
  end;
end;

procedure TTChildWindow.ReplaceDialog1Replace(Sender: TObject);
var
 lin, col : word;
 all : boolean;
begin
  lin := cur.startline + cur.caret.y - 1;
  col := cur.caret.x;
  mainform.findstr := ReplaceDialog1.findtext;
  mainform.replacestr := ReplaceDialog1.replacetext;
  if frreplaceall in replacedialog1.options then all := true
  else all := false;
  if mem.replacestr(lin, col, replacedialog1.replacetext,replacedialog1.findtext, all) then
  begin
     if lin > cur.startline + cur.lineperpage - 1 then
         cur.startline := lin - cur.lineperpage + (cur.lineperpage div 2);
     if col > cur.charperline then begin cur.startcol := col - cur.charperline + ( cur.charperline div 2) ;
        drawpage; end
     else cur.startcol := 1;
     cur.caret.x := col + length(replacedialog1.replacetext);
     cur.caret.y := lin - cur.startline + 1;
     movecaretpos(cur.caret.x, cur.caret.y);
     drawpage;
     SetBkColor(canvas.handle, $000111dd);
     SetTextColor(canvas.handle, 0);
     canvas.textout( -(cur.startcol - 1) * cur.width  + (col - 1) * cur.width,
        (lin - cur.startline + 1 - 1) * cur.height
        , replacedialog1.replacetext);
     findmode := true;
     if not isedited then begin tmdidecframe.spsave.enabled := true; save1.enabled := true; end;
     isedited := true;
     ReplaceDialog1.closedialog;
  end else MessageDlg('바꿀 문자열이 없습니다.', mtConfirmation, [mbYes], 0);
end;

procedure TTChildWindow.FormDestroy(Sender: TObject);
begin
   mem.free;
   cur.free;
end;

procedure TTChildWindow.showline1Click(Sender: TObject);
begin
 showline;
end;

end.
