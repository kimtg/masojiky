unit Scropt;

interface

uses
  SysUtils, WinTypes, WinProcs, Messages, Classes, Graphics, Controls,
  Forms, Dialogs, StdCtrls, Buttons, Tabs, ColorGrd, ExtCtrls;

type
  TTSyntaxOption = class(TForm)
    colorgrid1: TColorGrid;
    element: TListBox;
    Tab: TTabSet;
    Label1: TLabel;
    Label2: TLabel;
    OKBtn: TBitBtn;
    CancelBtn: TBitBtn;
    procedure elementClick(Sender: TObject);
    procedure FormPaint(Sender: TObject);
    procedure TabChange(Sender: TObject; NewTab: Integer;
      var AllowChange: Boolean);
    procedure FormActivate(Sender: TObject);
    procedure colorgrid1Click(Sender: TObject);
    procedure colorgrid1Change(Sender: TObject);
  private
    { Private declarations }
  public
    tr : boolean;
    procedure Drawpage;
    { Public declarations }
  end;

var
  TSyntaxOption: TTSyntaxOption;

implementation
uses mainform,proedit, scanner;
{$R *.DFM}

procedure TTSyntaxOption.elementClick(Sender: TObject);
begin
  FormPaint(Sender);
end;

procedure TTSyntaxOption.Drawpage;
begin
  {예제파일을 출력한다.}
end;

procedure TTSyntaxOption.FormPaint(Sender: TObject);
var
 itemindex : integer;
begin
 if visible then
 begin
   tr := false;
   itemindex := element.itemindex + 1;
   colorgrid1.foregroundindex :=
      varsyntax1.form[varsyntax1.index].fore[itemindex];
   colorgrid1.backgroundindex :=
      varsyntax1.form[varsyntax1.index].back[itemindex];
   tr := true;
 end;
end;

procedure TTSyntaxOption.TabChange(Sender: TObject; NewTab: Integer;
  var AllowChange: Boolean);
begin
 varsyntax1.index := newtab;
 formpaint(sender);
end;

procedure TTSyntaxOption.FormActivate(Sender: TObject);
begin
 element.itemindex := 0;
 formpaint(sender);
 tr := true;
end;

procedure TTSyntaxOption.colorgrid1Click(Sender: TObject);
begin
 { varsyntax1.form[tab.tabindex].fore[element.itemindex + 1] := colorgrid1.foregroundindex;
  varsyntax1.form[tab.tabindex].back[element.itemindex + 1] := colorgrid1.backgroundindex;}
end;

procedure TTSyntaxOption.colorgrid1Change(Sender: TObject);
begin
  if tr then
  begin
   varsyntax1.form[tab.tabindex].fore[element.itemindex + 1] := colorgrid1.foregroundindex;
   varsyntax1.form[tab.tabindex].back[element.itemindex + 1] := colorgrid1.backgroundindex;
  end;
end;

end.
