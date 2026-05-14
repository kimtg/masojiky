unit Maso;

interface

uses
  SysUtils, WinTypes, WinProcs, Messages, Classes, Graphics, Controls,
  Forms, Dialogs, Grids, Outline, ExtCtrls, DBCtrls, DBTables, DB,
  StdCtrls, Buttons, DBGrids, FileCtrl;

type
  TSort = (byyear, bylanguage, bytheme, bysearch, bywriter);
  TMasojiky = class(TForm)
    Header1: THeader;
    content: TPanel;
    DataSource1: TDataSource;
    Table1: TTable;
    Query1: TQuery;
    DataSource2: TDataSource;
    toolbar: TPanel;
    spexpand: TSpeedButton;
    spcollapse: TSpeedButton;
    spbyyear: TSpeedButton;
    spbylanguage: TSpeedButton;
    spbytheme: TSpeedButton;
    spbysearch: TSpeedButton;
    Panel2: TPanel;
    Panel3: TPanel;
    spbywriter: TSpeedButton;
    brief: TDBMemo;
    Panel1: TPanel;
    Image1: TImage;
    Panel4: TPanel;
    subtitle: TLabel;
    writer: TLabel;
    DirSource: TDirectoryListBox;
    FileSource: TFileListBox;
    Image3: TImage;
    copy: TBitBtn;
    view: TBitBtn;
    year: TLabel;
    page: TLabel;
    Outline1: TOutline;
    Image4: TImage;
    Image5: TImage;
    title: TLabel;
    Image2: TImage;
    SpeedButton1: TSpeedButton;
    procedure FormCreate(Sender: TObject);
    procedure spexpandClick(Sender: TObject);
    procedure spcollapseClick(Sender: TObject);
    procedure spbyyearClick(Sender: TObject);
    procedure spbylanguageClick(Sender: TObject);
    procedure spbythemeClick(Sender: TObject);
    procedure spbysearchClick(Sender: TObject);
    procedure Header1Sized(Sender: TObject; ASection, AWidth: Integer);
    procedure Outline1DblClick(Sender: TObject);
    procedure copyClick(Sender: TObject);
    procedure viewClick(Sender: TObject);
    procedure FileSourceDblClick(Sender: TObject);
    procedure spbywriterClick(Sender: TObject);
    procedure SpeedButton1Click(Sender: TObject);
  private
    { Private declarations }
  public
    { Public declarations }
    itemindex : array[0..1000] of integer;
    sortmethod : TSort;
    procedure changesortmethod(sort : TSort);
    function GetCDRom : string;
    function CopyFile(source, target : string) : integer;
    procedure drawitem(item : integer);
    procedure linkitem(item : integer);
  end;

var
  Masojiky: TMasojiky;
  pathinstall : string;
  pathexec : string;
  pathroot : string;
  pathdatabase : string;
  pathsource : string;


const
  itemtitle : array[1..38] of string =
  ('1995년 1월', '1995년 2월', '1995년 3월', '1995년 4월', '1995년 5월', '1995년 6월',
   '1995년 7월', '1995년 8월', '1995년 9월', '1995년 10월', '1995년 11월', '1995년 12월',
   '1996년 1월', '1996년 2월',
   'C/C++', '비주얼베이직', '델파이','어셈블리', '기타언어', '특정언어와 상관없음',
   '마소쉘', '특집', '편집자노트', '이슈좌담', '신기술탐험',
   '이슈취재', '기타나눔터', '전문가로큰다', '테크닉', '최적화',
   '원리구현', '툴리뷰', '특별기획', '통신',
   '하드웨어', '운영체제', '멀티OA', 'CD-ROM부록');
  automata : array[0..4, 0..4] of integer =
  ((0, 4, 0, 0, 4), (3, 3, 4, 3, 4), (4, 2, 4, 2, 4), (1, 4, 1, 4, 4), (4, 4, 4, 4,4));

implementation
uses diacopy, diasear, diasplas, about;
{$R *.DFM}
procedure TMasojiky.changesortmethod(sort : TSort);
var
  i, j, k, old : longint;
  searchfield : string;
begin
 j := 0;
 old := -1;
 outline1.clear;
 query1.close;
 query1.sql.clear;
 case sort of
   byyear :
    begin
     k := 1;
     searchfield := 'byyear';
     query1.sql.add('select * from data order by byyear, serial');
    end;
   bylanguage :
    begin
     k := 15;
     searchfield := 'bylanguage';
     query1.sql.add('select * from data order by bylanguage, serial');
    end;
   bytheme :
    begin
     k := 21;
     searchfield := 'bytheme';
     query1.sql.add('select * from data order by bytheme, serial');
    end;
 end;
 query1.open;
 query1.first;
 for i := 1 to  query1.recordcount do
 begin
   if  query1.fieldbyname(searchfield).asinteger <> old then
   begin
     outline1.lines.add(itemtitle[k]);
     itemindex[j + 1] := 0;
     inc(j); inc(k);
   end;
   outline1.lines.add(' ' + query1.fieldbyname('title').asstring);
   itemindex[j + 1] := query1.fieldbyname('serial').asinteger;
   old := query1.fieldbyname(searchfield).asinteger;
   inc(j);
   query1.next;
 end;
 sortmethod := sort;
end;

procedure TMasojiky.FormCreate(Sender: TObject);
var
 i : char;
begin
  pathinstall := 'c:';
  pathexec := ExtractFilePath(paramstr(0));
  pathroot := '\masojiky';
  pathdatabase := '\database';
  pathsource := '\source';
  i := 'c';
  pathinstall := i + ':';
  while (i <= 'z') and (not fileexists(pathinstall + pathroot + pathdatabase + '\data.db'))
    do begin inc(i); pathinstall := i + ':'; end;
  if (not fileexists(pathexec + 'data.db')) or (not fileexists(pathinstall + pathroot + pathdatabase + '\data.db')) then
  begin
     messagedlg('데이타파일이 없습니다.', mterror, [mbok], 0);
    close;
  end;
  table1.close;
  table1.databasename := pathexec;
  table1.tablename := 'data.db';
  query1.databasename := table1.databasename;
  sortmethod := byyear;
  changesortmethod(sortmethod);
  header1.sectionwidth[0] := clientwidth div 3;
  outline1.width := header1.sectionwidth[0];
  content.width := header1.sectionwidth[1];
  image1.picture.loadfromfile(pathinstall + pathroot + pathdatabase + '\199602.bmp');
  year.visible := false;
  page.visible := false;
  writer.visible := false;
end;

procedure TMasojiky.spexpandClick(Sender: TObject);
begin
 outline1.fullexpand;
end;

procedure TMasojiky.spcollapseClick(Sender: TObject);
begin
 outline1.fullcollapse;
end;

procedure TMasojiky.spbyyearClick(Sender: TObject);
begin
 if sortmethod <> byyear then changesortmethod(byyear);
end;

procedure TMasojiky.spbylanguageClick(Sender: TObject);
begin
 if sortmethod <> bylanguage then changesortmethod(bylanguage);
end;

procedure TMasojiky.spbythemeClick(Sender: TObject);
begin
 if sortmethod <> bytheme then changesortmethod(bytheme);
end;

procedure TMasojiky.spbysearchClick(Sender: TObject);
var
 old, i, bal : integer;
 s1, s2, s3, s4, k, tmp : string;
begin
   dialogsearch.showmodal;
   if Dialogsearch.modalresult = mrok then
   begin
     old := 0;
     bal := 0;
     i := 1;
     s1 := '';
     s2 := '';
     s3 := '';
     s4 := '';
     tmp := Dialogsearch.edit1.text;
     while i <= length(tmp) do
     begin
       k := '';
       while (i <= length(tmp)) and (tmp[i] = ' ') do inc(i);  
       while (i <= length(tmp)) and (not (tmp[i] in ['&', '|', '(', ')'])) do
       begin k := k + tmp[i]; inc(i); end;
       if k <> '' then
       begin
          old := automata[3, old];
          while (ord(k[0]) > 1) and (k[1] = ' ') do delete(k, 1, 1);
          if k[1] = ' ' then old := 4
          else while k[length(k)] = ' ' do delete(k, length(k), 1);
          s1 := s1 + ' keyword like "%' + k + '%"';
          s2 := s2 + ' title like "%' + k + '%"';
          s3 := s3 + ' subtitle like "%' + k + '%"';
          s4 := s4 + ' brief like "%' + k + '%"';
       end;
       if i  <= length(tmp) then
         case tmp[i] of
           '&' :
             begin
               s1 := s1 + ' and';
               s2 := s2 + ' and';
               s3 := s3 + ' and';
               s4 := s4 + ' and';
               old := automata[2, old];
             end;
           '|' :
             begin
               s1 := s1 + ' or';
               s2 := s2 + ' or';
               s3 := s3 + ' or';
               s4 := s4 + ' or';
               old := automata[2, old];
             end;
           '(' :
             begin
               s1 := s1 + '(';
               s2 := s2 + '(';
               s3 := s3 + '(';
               s4 := s4 + '(';
               old := automata[0, old];
               inc(bal);
             end;
           ')' :
             begin
               s1 := s1 + ')';
               s2 := s2 + ')';
               s3 := s3 + ')';
               s4 := s4 + ')';
               old := automata[1, old];
               dec(bal);
             end;
         end;
         inc(i);
     end;
     if (bal = 0) and ((old = 3) or (old = 1)) then
     begin
       query1.close;
       query1.sql.clear;
       query1.sql.add('select * from data where ');
       query1.sql.add('( ' + s1 + ' ) or ');
       query1.sql.add('( ' + s2 + ' ) or ');
       query1.sql.add('( ' + s3 + ' ) or ');
       query1.sql.add('( ' + s4 + ' ) ');
       query1.sql.add('order by ');
       if dialogsearch.byyear.checked then query1.sql.add('byyear')
         else if dialogsearch.bylanguage.checked then query1.sql.add('bylanguage')
           else if dialogsearch.bytheme.checked then query1.sql.add('bytheme')
             else if dialogsearch.bywriter.checked then query1.sql.add('writer');
       query1.sql.add(', serial');
       query1.open;
       query1.first;
       if query1.recordcount = 0 then
          messagedlg('조건에 맞는 기사가하나도 없습니다.', mterror, [mbok], 0)
       else
       begin
         outline1.clear;
         for i := 1 to query1.recordcount do
         begin
           outline1.lines.add(query1.fieldbyname('title').asstring);
           itemindex[i] := query1.fieldbyname('serial').asinteger;
           query1.next;
         end;
         if not table1.active then table1.active := true;
         sortmethod := bysearch;
       end;
     end
     else messagedlg('표현식이 잘못되었습니다.', mterror, [mbok], 0);
   end;
end;

procedure TMasojiky.Header1Sized(Sender: TObject; ASection, AWidth: Integer);
begin
  outline1.width := header1.sectionwidth[0];
  content.width := header1.sectionwidth[1];
end;

procedure TMasojiky.Outline1DblClick(Sender: TObject);
begin
 if itemindex[outline1.selecteditem] <> 0 then
   drawitem(itemindex[outline1.selecteditem]);
end;

procedure TMasojiky.drawitem(item : integer);
var
 tmp, tmp2 : string;
 i, num : integer;
begin
  if not table1.active then
  begin
      table1.active := true;
      table1.setkey;
  end;

  page.visible := true;
  year.visible := true;
  writer.visible := true;
{  table1.fieldbyname('serial').asinteger := item ;}
  table1.Findnearest([item]);
  title.caption := table1.fieldbyname('title').asstring;
  tmp := table1.fieldbyname('subtitle').asstring;
  if tmp = '' then tmp := ' ';
  subtitle.caption := tmp;
  tmp := inttostr(table1.fieldbyname('byyear').asinteger);
  tmp2 := system.copy(tmp, 5, 2);
  if tmp2[1]= '0' then delete(tmp2, 1, 1);
  year.caption := system.copy(tmp, 1, 4) + '년 ' + tmp2 + '월';
  page.caption := inttostr(table1.fieldbyname('startpage').asinteger) + ' ~ ' +
    inttostr(table1.fieldbyname('endpage').asinteger);
  writer.caption := '필자: ' + table1.fieldbyname('writer').asstring;
  image1.picture.loadfromfile(pathinstall + pathroot + pathdatabase +
       '\' + tmp + '.bmp');
  brief.datafield := 'brief';
  if table1.fieldbyname('hassource').asboolean then
  begin
   tmp2 := pathinstall +  pathroot + pathsource + '\'
       + system.copy(tmp, 3, 4) + table1.fieldbyname('startpage').asstring;
   if table1.fieldbyname('byyear').asinteger > 199508 then
   begin
     dirsource.visible := true;
     filesource.visible := true;
     copy.visible := true;
     view.visible := true;
     image3.visible := true;
     image4.visible := false;
     image5.visible := false;
     dirsource.directory := tmp2
   end
   else
   begin
     dirsource.visible := false;
     filesource.visible := false;
     copy.visible := false;
     view.visible := false;
     image3.visible := false;
     image4.visible := true;
     image5.visible := false;
   end
  end
  else
  begin
   dirsource.visible := false;
   filesource.visible := false;
   copy.visible := false;
   view.visible := false;
   image3.visible := false;
   image4.visible := false;
   image5.visible := true;
  end;
end;

procedure TMasojiky.copyClick(Sender: TObject);
var
 i, j: integer;
 tmp1, tmp2 : string;
begin
 j := 0;
 dialogcopy.dirsource.directory := dirsource.directory;
 dialogcopy.filesource.directory := dirsource.directory;
 dialogcopy.gauge1.progress := 0;
 dialogcopy.showmodal;
end;

procedure TMasojiky.viewClick(Sender: TObject);
var
 i, j : integer;
 tmp : array[0..1000] of char;
 tmp2 : array[0..1000] of char;

begin
 if filesource.selcount < 10 then
 begin
   j := 0;
   strpcopy(tmp, '');
   for i := 0 to filesource.items.count - 1 do
   if filesource.selected[i] then
   begin
     strpcopy(tmp2, filesource.directory + '\' + filesource.items[i] + ' ');
     strcat(tmp, tmp2);
     inc(j);
   end;
   strpcopy(tmp2,pathexec + 'muledit.exe ');
   if fileexists(pathexec + 'muledit.exe') then
   begin
     strcat(tmp2, tmp);
     winexec(tmp2, sw_show);
   end
   else messagedlg(pathexec + 'muledit.exe 파일이 없습니다.', mterror, [mbok], 0);
 end
 else messagedlg('너무많은 파일을 선택했습니다.', mtinformation, [mbok], 0); 
end;

function TMasojiky.GetCDRom : string;
begin
 result := 'c:';
end;

function TMasojiky.CopyFile(source, target : string) : integer;
var
  FromF, ToF: file;
  NumRead, NumWritten: Word;
  Buf: array[1..2048] of Char;
begin
  AssignFile(FromF, source);
  Reset(FromF, 1);
  AssignFile(ToF, target);
  Rewrite(ToF, 1);
  repeat
    BlockRead(FromF, Buf, SizeOf(Buf), NumRead);
    BlockWrite(ToF, Buf, NumRead, NumWritten);

  until (NumRead = 0) or (NumWritten <> NumRead);
  CloseFile(FromF);
  CloseFile(ToF);
end;

procedure TMasojiky.linkitem(item : integer);
var
 tmp1, tmp2 : string;
 i : integer;
begin
 tmp1 := table1.fieldbyname('associate').asstring;
 tmp2 := system.copy(tmp1, (item - 1) * 4 + 1, 3);
 i := strtoint(tmp2);
 drawitem(i);
end;


procedure TMasojiky.FileSourceDblClick(Sender: TObject);
var
  tmp : array[0..400] of char;
  ext : string;
begin
 ext := extractfileext(Filesource.items[Filesource.itemindex]);
 ext := lowercase(ext);
 strpcopy(tmp, dirsource.directory + '\' +
   Filesource.items[Filesource.itemindex]);
 if (ext = '.exe') or (ext = '.com') or  ( ext = 'pif') then
   winexec(tmp, sw_show)
 else
  messagedlg('이 파일은 실행파일이 아닙니다.', mterror, [mbok], 0)
end;


procedure TMasojiky.spbywriterClick(Sender: TObject);
var
 i, j : integer;
 old : string;
begin
 old := '';
 j := 0;
 outline1.lines.clear;
 query1.sql.clear;
 query1.sql.add('select * from data order by writer');
 query1.open;
 query1.first;
 for i := 1 to  query1.recordcount do
 begin
   if  query1.fieldbyname('writer').asstring <> old then
   begin
     outline1.lines.add(query1.fieldbyname('writer').asstring) ;
     itemindex[j + 1] := 0;
     inc(j);
   end;
   outline1.lines.add(' ' + query1.fieldbyname('title').asstring);
   itemindex[j + 1] := query1.fieldbyname('serial').asinteger;
   old := query1.fieldbyname('writer').asstring;
   inc(j);
   query1.next;
 end;
 sortmethod := bywriter;
end;

procedure TMasojiky.SpeedButton1Click(Sender: TObject);
begin
  diaabout.showmodal;
end;

end.
