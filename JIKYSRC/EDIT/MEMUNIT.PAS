unit Memunit;

interface
uses sysutils;
const
  MaxLimitLine = 10000;
type
  TLine = record
      ptr : pchar;
      len : byte;
  end;
  largelist = array[1..MaxLimitLine] of TLine;
  plargelist = ^largelist;
  MemoryContent = class(TObject)
  public
    Buffer : largelist;
    Filename : string;
    TopLine : Word;

    constructor Create;
    destructor Free;

    function GetString(num : word) : string;
    function GetLength(num : word) : word;
    function SetString(num : word; line : string) : boolean;

    function Addline(line : string): boolean;

    function DelLine(num : Word) : boolean;
    function InsLine(num : Word; line : string) : boolean;

    function Open(filename : string) : boolean;
    function Save(filename : string) : boolean;

    function FindStr(var line, col : word; target : string) : boolean;
    function ReplaceStr(var line, col : word; replace, target : string;
        isall : boolean) : boolean;
  end;

implementation
{ 유닛 정의 시작함}
constructor MemoryContent.Create;
var
  i : word;
begin
  TopLine := 0;
  for i := 1 to Maxlimitline do begin Buffer[i].ptr := nil; end;
end;

destructor MemoryContent.Free;
var
 i : word;
begin
 for i := 1 to TopLine do strdispose(Buffer[i].Ptr);
end;

function MemoryContent.Getstring(num : word) : string;
begin
 if (num >= 1) and (num <= TopLine) then
  Result := StrPas(Buffer[num].ptr)
end;

function MemoryContent.Getlength(num : word) : word;
begin
  if (num >= 1) and (num <= TopLine) then
    Result := Buffer[num].len
  else Result := 0;
end;

{  기존에 있던 라인을 재편집 하기 위해서 사용한다. }
function MemoryContent.SetString(num : word; line : string) : boolean;
var
 len : word;
 tmp : pchar;
begin
  if (num >= 1) and (num <= TopLine) then
  begin
    len := length(line);
    if len <> Buffer[num].len  then  {len은 실제길이를 가지고 있다.}
    begin
      tmp := stralloc(len + 1);
      strpcopy(tmp, line);
      strdispose(Buffer[num].ptr);
      Buffer[num].ptr := tmp;
      Buffer[num].len := len;
    end else {같으면 그렁 복사하면 된다.}  StrPCopy(Buffer[num].ptr, line);
    { strpcopy(null, pas)은 pas를 null스트링으로 만든다.
      pas := strpas(null)은 null을 pas로 만든다. }
    Result := true;
  end
  else Result := false;
end;

{  맨 뒤에 한 라인을 추가시킨다.  }
function MemoryContent.Addline(line : string): boolean;
var
 len : byte;
 tmp : pchar;
begin
  len := length(line);
  inc(TopLine);
  tmp :=  stralloc(len+1);
  strpcopy(tmp, line);
  Buffer[Topline].ptr := tmp;
  Buffer[TopLine].len := len;
  Result := true;
end;

{   임의의 라이을 제거한다.  }
function MemoryContent.DelLine(num : Word) : boolean;
var
 i : word;
begin
  if (num >= 1) and (num <= TopLine) then
  begin
    strdispose(Buffer[num].ptr);
    for i := num to TopLine - 1 do Buffer[i] := Buffer[i + 1];
    Dec(TopLine);
    Result := true;
  end else Result := false;
end;

function MemoryContent.InsLine(num : Word; line : string) : boolean;
var
 tmp : TLine;
 i : word;
begin
  if  (num >= 1 ) and ( num <= TopLine) then  {중간에 삽입한다.}
  begin
    if AddLine(line) then
    begin
      tmp := Buffer[TopLine];
      for i := TopLine downto num + 1 do Buffer[i] := Buffer[i - 1];
      Buffer[num] := tmp;
      Result := true;
    end else Result := false;
  end
  else
  if TopLine + 1 = num  then  {맨 끝라인에 추가한다.}
    if AddLine(line) then Result := true
    else Result := false;
end;

function MemoryContent.Open(filename : string) : boolean;
var
  tmp : string;
  error : boolean;
  file1 : Text;
begin
  error := false;
  assign(file1, filename);
  reset(file1);
  while not eof(file1) and not error do
  begin
    readln(file1, tmp);
    if not AddLine(tmp) then error := true;
  end;
  close(file1);
  if error then Open := true; {'파일의 크기가 너무큽니다'메시지 출력 }
end;

function MemoryContent.Save(filename : string) : boolean;
var
 i : word;
 file1 : Text;
begin
  assign(file1, filename);
  rewrite(file1);
  { 쓰기 할수 없을때도 있는데 이를 어떻게 처리해야 하는가?}
  for i := 1 to TopLine do writeln(file1, Getstring(i));
  close(file1);
end;

function MemoryContent.FindStr(var line,col : word; target : string) : boolean;
var
 tmpline, len, index : word;
 tmp : string;
begin
if line <= topline  then
begin
 if getlength(line) < col then
 begin inc(line); col := 1; end;
 Result := false;
 tmpline := line;
 len := getlength(tmpline);
 tmp := getstring(tmpline);
 tmp := copy(tmp, col, len - col + 1);  {  col뒤의 문자부터 끝까지 복사한다.}
 while ( not Result ) and (Topline >= tmpline) do
 begin
   index := pos(target, tmp);
   if index <> 0 then
   begin
     Result := true;
     if tmpline = line then inc(col, index - 1)
     else col := index;
     line := tmpline;
   end
   else
   begin
     inc(tmpline);
     if tmpline <= Topline then tmp := Getstring(tmpline);
   end;
 end;
end;
end;

function MemoryContent.ReplaceStr(var line, col : word;
   replace, target : string; isall : boolean) : boolean;
var
 tmp : string;
 cont : boolean;
 tline, tcol : word;
begin
  cont := true;
  result := false;
  tline := line;
  tcol := col;
  while cont and findstr(tline, tcol, target) do
  begin
     tmp := getstring(tline);
     delete(tmp, tcol, length(target));
     insert(replace, tmp, tcol);
     setstring(tline, tmp);
     result := true;
     line := tline;
     col := tcol;
     if isall then begin inc(tcol, length(replace));end
     else cont := false;
  end;
end;

{   유닛 끝 }
end.
