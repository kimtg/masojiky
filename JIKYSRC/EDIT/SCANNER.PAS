unit Scanner;

interface


uses
 sysutils;
type
  TLangType = ( LC, LPascal, LBasic, LOther);
  TTokenType = ( TNone, TPre, TSpace, TReserved, TIdenty, TSymbol, TComment, TString, TNumber);
  TScanner = class(TObject)
    public
    Token, LineString : string;
    Position, StartPos, LineLength : word;
    TokenType : TTokenType;
    Language : TLangType;
    linenum : integer;
    ignore : boolean;
    process : boolean;
    check : boolean;

    isline : array[0..12000] of integer;

    constructor Create(lang : TLangType);

    procedure SetLanguage(lang : TLangType);
    function IsKeyWord(str : String) : boolean;
    procedure SetLine(num : integer; line : string);
    procedure Next;
    function Iscontinued : boolean;
  end;
const
  keystrc : array[1..40] of string[9] =
  ('asm', 'auto', 'break', 'case', 'catch', 'char', 'class', 'const', 'continue', 'default', 'delete',
  'do', 'double', 'else', 'enum', 'extern', 'float', 'for', 'friend', 'goto', 'if', 'inline','int',
  'long', 'new', 'operator','overload', 'private', 'protected', 'public', 'register',
  'return', 'short', 'sizeof', 'static', 'struct', 'switch', 'template', 'this', 'typedef');
  keystrpas : array[1..60] of string[14] =
   ('and', 'as', 'asm', 'array', 'begin', 'case', 'class', 'const', 'constructor',
    'destructor', 'div', 'do', 'downto',
   'else', 'end', 'except', 'exports', 'file', 'finally', 'for', 'function', 'goto', 'if', 'implementation',
   'in', 'inherited', 'inline', 'initialization', 'interface', 'is', 'label', 'library', 'mod', 'nil',
   'not', 'object', 'of', 'or', 'packed', 'procedure', 'program', 'property', 'raise', 'record', 'repeat',
   'set', 'shl', 'shr', 'string', 'then', 'to', 'try', 'type', 'unit', 'until', 'uses', 'var', 'while', 'with',
   'xor');
implementation

constructor TScanner.Create(lang : TLangType);
var
  i : integer;
begin
  Language := lang;
  for i := 0 to 12000 do isline[i] := 0;
end;

procedure TScanner.SetLanguage(lang : TLangType);
begin
   Language := lang;
end;

function TScanner.IsContinued : boolean;
var
  row : integer;
begin
  Result := false;
  row := linenum;
  dec(row);
  while(row >= 1) and (isline[row] = 0) do dec(row);
  if (row >= 1) and (isline[row] = 1) then Result := true;
end;

procedure TScanner.SetLine(num : integer; line : string);
begin
  LineString := line;
  LineLength := length(line);
  Position := 1;
  StartPos := 1;
  linenum := num;
  Token := '';
  ignore := true;
  check := false;
  isline[num] := 0;
  process := false;
end;

procedure TScanner.Next;
var
  pos : word;
begin
 pos := Position;

 while (pos <= LineLength) and (LineString[pos] = ' ') do inc(pos);
 StartPos := pos;
 Token := LineString[pos];
 if ( pos <= linelength) then
 begin
   if (check) or (iscontinued and not process and ignore) then
    case Language  of
      LPascal :
        begin
         TokenType := TComment;
          inc(pos);
          while (pos <= LineLength) and (LineString[pos] <> '}') do
          begin AppendStr(Token, LineString[pos]); inc(pos); end;
          if LineString[pos] = '}' then begin AppendStr(Token, '}');inc(pos);
            isline[linenum] := 2; process := true;end
       end;
     LC :
       begin
         TokenType := TComment;
         inc(pos); {pos-1범위를 검사하므로 최소한 pos가 2부터시작해야한다.}
         while (pos <= LineLength) and ((LineString[pos] <> '/') or
         (LineString[pos - 1] <> '*')) do
         begin AppendStr(Token, LineString[pos]); inc(pos); end;
         if (pos  <= linelength) and (LineString[pos] = '/') and (LineString[pos - 1] = '*') then
         begin AppendStr(Token, '/'); inc(pos); isline[linenum] := 2; process := true; end
       end;
    end
 else
  begin
    case LineString[pos] of
      'A'..'Z', '_', 'a'..'z' : {일반적인경우와 e, E는 숫자로분석}
         begin
           inc(pos);
           while (pos <= LineLength) and
             (LineString[pos] in ['A'..'Z', '_', 'a'..'z', '0'..'9' ]) do
             begin AppendStr(Token, LineString[pos]); inc(pos) end;
           if IsKeyword(Token) then TokenType := TReserved
                               else TokenType := TIdenty;
           if Token = '_' then TokenType := TSymbol;
         end;
      '0'..'9' : {c에서 16진수 처리더해야함, a~f까지도 나올수 있다.}
         begin
           TokenType := TNumber;
           inc(pos);
           if (pos <= linelength) and ( linestring[pos] in ['x', 'X']) then
           begin appendstr(token, linestring[pos]); inc(pos); end;
           while (pos <= LineLength) and (LineString[pos] in ['0'..'9', 'a'..'f', 'A'..'F']) do
             begin AppendStr(Token, LineString[pos]); inc(pos) end;

           if (pos <= LineLength) and (linestring[pos] ='.') and
              (pos + 1  <= linelength ) and (linestring[pos+1] <> '.') then
           begin
             appendstr(Token, '.');
             inc(pos);
             while (pos <= LineLength) and (LineString[pos] in ['0'..'9' ]) do
             begin AppendStr(Token, LineString[pos]); inc(pos) end;
           end;
           if linestring[pos] in ['e', 'E'] then
           begin
             appendstr(Token, linestring[pos]);
             if (pos < linelength) and (linestring[pos + 1] in ['-', '+']) then
             begin  inc(pos); appendstr(token, linestring[pos]); end;
             inc(pos);
             while (pos <= LineLength) and (LineString[pos] in ['0'..'9' ]) do
             begin AppendStr(Token, LineString[pos]); inc(pos) end;
           end;
         end;

      '{' :    {파스칼에서는 주석, 나머지에서는 마크로}
         begin
           inc(pos);
           TokenType := TSymbol;
           if Language = LPascal then
           begin
             TokenType := TComment;
             while (pos <= LineLength) and (LineString[pos] <> '}') do
             begin AppendStr(Token, LineString[pos]); inc(pos); end;
             if LineString[pos] = '}' then begin AppendStr(Token, '}');
               inc(pos);isline[linenum] := 0; end
             else isline[linenum] := 1;
           end;
         end;
      '#' :
          if (language = lc) and (position = 1) then
          begin
           TokenType := TPre;
           Token := Copy(LineString, pos, LineLength - pos + 1);
           pos := LineLength + 1;
          end
          else begin inc(pos);TokenType := TSymbol; end;
     '}' :
          if language <> lpascal then
          begin
            inc(pos);
            TokenType := TSymbol;
          end
          else
          begin
            inc(pos);
            TokenType := TSymbol;
          end;
      '/' :  {/* 와 // 분리하기}
         begin
           if (pos > 1)  and (linestring[pos - 1] = '*') then
              if language = lc then
                if isline[linenum] = 1 then isline[linenum] := 0
                else isline[linenum] := 2;
           inc(pos);
           TokenType := TSymbol;
           if Language = LC then
             case LineString[pos] of
               '/' :
                 begin
                  TokenType := TComment;
                  Token := Copy(LineString, pos - 1, LineLength - pos + 2);
                  pos := LineLength + 1;
                 end;
               '*' :
                 begin
                   isline[linenum] := 1;
                   TokenType := TComment;
                   inc(pos);
                   Token := '/*';
                   while (pos <= LineLength) and ((LineString[pos] <> '/') or
                   (LineString[pos-1] <> '*')) do
                   begin AppendStr(Token, LineString[pos]); inc(pos); end;
                   if (pos  <= linelength) and (LineString[pos] = '/') and
                     (LineString[pos - 1] = '*') then
                   begin AppendStr(Token, '/'); inc(pos); isline[linenum] := 0;end
                 end;
             end;
         end;
      #39 :{'를 뜻한다.  베이직에서 주석, 나머지에서는 문자열}
         begin
             Token :=#39;
             if Language = LBasic then
             begin    {주석으로 해석}
              TokenType := TComment;
              Token := copy(LineString, pos, LineLength - pos + 1);
              pos := LineLength + 1;
             end
             else
             begin  {문자열로 해서}
              TokenType := TString;
              inc(pos);
              while (pos <= LineLength) and (LineString[pos] <> #39) do
                   begin AppendStr(Token, LineString[pos]); inc(pos); end;
              if pos <= linelength then AppendStr(Token, #39);
              inc(pos);
             end;
         end;
      '"' :  {"다시 나올때까지 검색}
         begin
           inc(pos);
           TokenType := TString;
           while (pos <= LineLength) and (LineString[pos] <> '"') do
                 begin AppendStr(Token, LineString[pos]); inc(pos); end;
           if (pos <= linelength )and (LineString[pos] = '"') then
             begin AppendStr(Token, '"'); inc(pos);end;
         end;
      '.' :
         begin
           inc(pos);
           if (linestring[pos-1] <> '.') and (pos <= linelength) and
             (linestring[pos] in ['0'..'9']) then
           begin
             tokentype := TNumber;
             while (pos <= LineLength) and (LineString[pos] in ['0'..'9' ]) do
             begin AppendStr(Token, LineString[pos]); inc(pos) end;
             if (pos <= LineLength) and (linestring[pos] in ['e', 'E']) then
             begin
               appendstr(Token, linestring[pos]);
               if (pos < linelength) and (linestring[pos + 1] in ['-', '+']) then
               begin  inc(pos); appendstr(token, linestring[pos]); end;
               inc(pos);
               while (pos <= LineLength) and (LineString[pos] in ['0'..'9' ]) do
               begin AppendStr(Token, LineString[pos]); inc(pos) end;
             end;
           end else TokenType :=  TSymbol;
         end
      else {그밖의 마크일경우}
         begin
           Token := LineString[pos];
           TokenType := TSymbol;
           inc(pos);
           while (pos <= LineLength) and
             (not (LineString[pos] in
                ['A'..'Z', 'a'..'z', '0'..'9','/', '#', '{', #39, '"','.', '_' ])) do
                 begin AppendStr(Token, LineString[pos]); inc(pos); end;
         end;
    end;  { case of 끝낸다.}
  end;
    Position := pos;
 end
 else TokenType := TNone;
end;

function TScanner.IsKeyword(str : string) : boolean;
var
  len, i, sum : integer;
begin
  result := false;
  case language of
    lc :
      begin
        i := 1;
        while (i <= 40) and ( not result) do
         if comparestr(str, keystrc[i]) = 0 then result := true
         else inc(i);
      end;
    lpascal:
      begin
        i := 1;
        while (i <= 60) and ( not result) do
         if comparestr(str, keystrpas[i]) = 0 then result := true
         else inc(i);
      end;
  end;
end;

end.
