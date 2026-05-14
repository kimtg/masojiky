unit Mainform;

interface

uses
  SysUtils, WinTypes, WinProcs, Messages, Classes, Graphics, Controls,
  Forms, Dialogs, ExtCtrls, Buttons, Menus, StdCtrls, about;

type
  TSyntaxHighlight = record
    fore, back  : array[1..8] of integer;
    bold, italic : array[1..8] of boolean;
     end;

  VarPrint = record
    header, wrap, layer, linenum : array[0..1] of boolean;
    leftmargin, maxline, line : array[0..1] of integer;
    index : integer;
  end;

  VarScreen = record
    tabsize, wrapsize : integer;
    autoindenty, wrap : boolean;
  end;

  VarSyntax = record
     form : array[0..1] of TSyntaxHighlight;
     index : integer;
  end;

  TTMDIDecFrame = class(TForm)
    toolbar1: TPanel;
    statusbar1: TPanel;
    spnew: TSpeedButton;
    spopen: TSpeedButton;
    spsave: TSpeedButton;
    spgotoline: TSpeedButton;
    spfind: TSpeedButton;
    colrow: TPanel;
    editmode: TPanel;
    MainMenu1: TMainMenu;
    File1: TMenuItem;
    Exit1: TMenuItem;
    N1: TMenuItem;
    Open1: TMenuItem;
    New1: TMenuItem;
    Window1: TMenuItem;
    ArrangeAll1: TMenuItem;
    Cascade1: TMenuItem;
    Tile1: TMenuItem;
    Help1: TMenuItem;
    OpenDialog1: TOpenDialog;
    about1: TMenuItem;
    spreplace: TSpeedButton;
    SpeedButton7: TSpeedButton;
    spagain: TSpeedButton;
    SpeedButton9: TSpeedButton;
    spprint: TSpeedButton;
    spfont: TSpeedButton;
    spshowline: TSpeedButton;
    lineinfo: TPanel;
    toolbar2: TPanel;
    spnew2: TSpeedButton;
    spopen2: TSpeedButton;
    splangc: TSpeedButton;
    splangvb: TSpeedButton;
    splangpas: TSpeedButton;
    splangother: TSpeedButton;
    procedure New1Click(Sender: TObject);
    procedure Open1Click(Sender: TObject);
    procedure Exit1Click(Sender: TObject);
    procedure Tile1Click(Sender: TObject);
    procedure Cascade1Click(Sender: TObject);
    procedure ArrangeAll1Click(Sender: TObject);
    procedure about1Click(Sender: TObject);
    procedure spnewClick(Sender: TObject);
    procedure spopenClick(Sender: TObject);
    procedure spsaveClick(Sender: TObject);
    procedure spgotolineClick(Sender: TObject);
    procedure spfindClick(Sender: TObject);
    procedure spreplaceClick(Sender: TObject);
    procedure spagainClick(Sender: TObject);
    procedure spprintClick(Sender: TObject);
    procedure spfontClick(Sender: TObject);
    procedure spshowlineClick(Sender: TObject);
    procedure splangcClick(Sender: TObject);
    procedure splangpasClick(Sender: TObject);
    procedure splangvbClick(Sender: TObject);
    procedure FormCreate(Sender: TObject);
    procedure FormClose(Sender: TObject; var Action: TCloseAction);
    procedure FormActivate(Sender: TObject);
    procedure splangotherClick(Sender: TObject);

  private
    { Private declarations }
  public
    { Public declarations }
  procedure varprintinit;
  procedure varscreeninit;
  procedure varsyntaxinit;

  end;

var
  TMDIDecFrame: TTMDIDecFrame;
  realcolor : array [0..15] of longint;
  varprint1 : varprint;
  varscreen1 : varscreen;
  varsyntax1 : varsyntax; {모든 자식 윈도에서 공용으로 접근할수 있다.}
  editfont : TFont;
  mode : boolean;  {t : insert, f : edit}
  ed : boolean;
  findstr, replacestr : string;
  showlinechecked : boolean;
  implementation
uses proedit, scanner;
{$R *.DFM}


procedure TTMDIDecFrame.New1Click(Sender: TObject);
var
  ChildForm : TTChildWindow;
begin
  childForm := TTChildWindow.Create(self);
  childForm.mem.addline('');
  if toolbar2.visible then
  begin
    toolbar2.visible := false;
    toolbar1.visible := true;
    statusbar1.visible := true;
  end;
  childform.show;
end;

procedure TTMDIDecFrame.Open1Click(Sender: TObject);
var
  ChildForm : TTChildWindow;
begin
  if Opendialog1.execute then
  begin
    childForm := TTChildWindow.Create(self);
    childform.open(OpenDialog1.filename);
    childform.show;
    if toolbar2.visible then
    begin
      toolbar2.visible := false;
      toolbar1.visible := true;
      statusbar1.visible := true;
    end;
  end;
end;

procedure TTMDIDecFrame.Exit1Click(Sender: TObject);
begin
  close;
end;

procedure TTMDIDecFrame.Tile1Click(Sender: TObject);
begin
 tile;
end;

procedure TTMDIDecFrame.Cascade1Click(Sender: TObject);
begin
 cascade;
end;

procedure TTMDIDecFrame.ArrangeAll1Click(Sender: TObject);
begin
 ArrangeIcons;
end;

procedure TTMDIDecFrame.about1Click(Sender: TObject);
begin
 TAbout.ShowModal;
end;

procedure TTMDIDecFrame.spnewClick(Sender: TObject);
begin
  New1Click(Sender);
end;

procedure TTMDIDecFrame.spopenClick(Sender: TObject);
begin
  Open1Click(Sender);
end;

procedure TTMDIDecFrame.spsaveClick(Sender: TObject);
begin
    (ActiveMDIChild as TTChildWindow).save1click(Sender);
end;

procedure TTMDIDecFrame.spgotolineClick(Sender: TObject);
begin
    (ActiveMDIChild as TTChildWindow).gotoline1click(Sender);
end;

procedure TTMDIDecFrame.spfindClick(Sender: TObject);
begin
    (ActiveMDIChild as TTChildWindow).find1click(Sender);
end;

procedure TTMDIDecFrame.spreplaceClick(Sender: TObject);
begin
    (ActiveMDIChild as TTChildWindow).replace1click(Sender);
end;

procedure TTMDIDecFrame.spagainClick(Sender: TObject);
begin
    (ActiveMDIChild as TTChildWindow).again1click(Sender);
end;

procedure TTMDIDecFrame.spprintClick(Sender: TObject);
begin
    (ActiveMDIChild as TTChildWindow).print1click(Sender);
end;

procedure TTMDIDecFrame.spfontClick(Sender: TObject);
begin
    (ActiveMDIChild as TTChildWindow).font1click(Sender);
end;

procedure TTMDIDecFrame.spshowlineClick(Sender: TObject);
begin
    (ActiveMDIChild as TTChildWindow).showline;
end;

procedure TTMDIDecFrame.splangcClick(Sender: TObject);
begin
  (ActiveMDIChild as TTChildWindow).languagechange(LC);
end;

procedure TTMDIDecFrame.splangpasClick(Sender: TObject);
begin
  (ActiveMDIChild as TTChildWindow).languagechange(LPascal);
end;

procedure TTMDIDecFrame.splangvbClick(Sender: TObject);
begin
  (ActiveMDIChild as TTChildWindow).languagechange(LBasic);
end;

procedure TTMDIDecFrame.FormCreate(Sender: TObject);
begin
   realcolor[0] := $00000000;
   realcolor[1] := $00000080;
   realcolor[2] := $00008000;
   realcolor[3] := $00008080;
   realcolor[4] := $00800000;
   realcolor[5] := $00800080;
   realcolor[6] := $00808000;
   realcolor[7] := $00c0c0c0;
   realcolor[8] := $00808080;
   realcolor[9] := $000000ff;
   realcolor[10] := $0000ff00;
   realcolor[11] := $0000ffff;
   realcolor[12] := $00ff0000;
   realcolor[13] := $00ff00ff;
   realcolor[14] := $00ffff00;
   realcolor[15] := $00ffffff;
   varprintinit;
   varscreeninit;
   varsyntaxinit;
   editmode.caption := '끼워넣기';
   lineinfo.caption :='';
   spsave.enabled := false;
   varsyntax1.index := 0;
   editfont := TFont.Create;
   editfont.name := '굴림체';
   editfont.size := 10;
   editfont.pitch := fpfixed;
   mode := true;
   ed := false;
   showlinechecked := false;
   if 80 * canvas.textwidth('A')  < GetDeviceCaps(canvas.handle,horzres) then
      clientwidth := 80 * canvas.textwidth('A')
   else windowstate := wsMaximized;
end;

procedure TTMdidecframe.varprintinit;
var
  i : integer;
begin
  for i := 0 to 1 do
  begin
    varprint1.header[i] := false; varprint1.wrap[i] := false;
    varprint1.linenum[i] := true; varprint1.layer[i] := false;
    varprint1.line[i] := 0;
    varprint1.leftmargin[i] := 5; varprint1.maxline[i] := 80;
  end;
  varprint1.index := 0;
end;

procedure TTMdidecframe.varscreeninit;
begin
 varscreen1.tabsize := 5; varscreen1.wrapsize := 80;
 varscreen1.autoindenty := true; varscreen1.wrap := true;
end;

procedure TTMdidecframe.varsyntaxinit;
begin
  varsyntax1.index := 0;

  varsyntax1.form[0].fore[ord(TSpace)] := 15;
  varsyntax1.form[0].back[ord(TSpace)] := 15;
  varsyntax1.form[0].bold[ord(TSpace)] := false;
  varsyntax1.form[0].italic[ord(TSpace)] := false;

  varsyntax1.form[0].fore[ord(TPre)] := 13;
  varsyntax1.form[0].back[ord(TPre)] := 15;
  varsyntax1.form[0].bold[ord(TPre)] := false;
  varsyntax1.form[0].italic[ord(TPre)] := false;

  varsyntax1.form[0].fore[ord(TReserved)] := 12;
  varsyntax1.form[0].back[ord(TReserved)] := 15;
  varsyntax1.form[0].bold[ord(TReserved)] := true;
  varsyntax1.form[0].italic[ord(TReserved)] := false;;

  varsyntax1.form[0].fore[ord(TIdenty)] := 0;
  varsyntax1.form[0].back[ord(TIdenty)] := 15;
  varsyntax1.form[0].bold[ord(TIdenty)] := false;
  varsyntax1.form[0].italic[ord(TIdenty)] := false;

  varsyntax1.form[0].fore[ord(TSymbol)] := 4;
  varsyntax1.form[0].back[ord(TSymbol)] := 15;
  varsyntax1.form[0].bold[ord(TSymbol)] := false;
  varsyntax1.form[0].italic[ord(TSymbol)] := false;

  varsyntax1.form[0].fore[ord(TComment)] := 6;
  varsyntax1.form[0].back[ord(TComment)] := 15;
  varsyntax1.form[0].bold[ord(TComment)] := false;
  varsyntax1.form[0].italic[ord(TComment)] := true;

  varsyntax1.form[0].fore[ord(TString)] := 9;
  varsyntax1.form[0].back[ord(TString)] := 15;
  varsyntax1.form[0].bold[ord(TString)] := false;
  varsyntax1.form[0].italic[ord(TString)] := false;

  varsyntax1.form[0].fore[ord(TNumber)] := 7;
  varsyntax1.form[0].back[ord(TNumber)] := 15;
  varsyntax1.form[0].bold[ord(TNumber)] := false;
  varsyntax1.form[0].italic[ord(TNumber)] := false;

  varsyntax1.form[1].fore[ord(TSpace)] := 4;
  varsyntax1.form[1].back[ord(TSpace)] := 4;
  varsyntax1.form[1].bold[ord(TSpace)] := false;
  varsyntax1.form[1].italic[ord(TSpace)] := false;

  varsyntax1.form[1].fore[ord(TPre)] := 13;
  varsyntax1.form[1].back[ord(TPre)] := 4;
  varsyntax1.form[1].bold[ord(TPre)] := false;
  varsyntax1.form[1].italic[ord(TPre)] := false;

  varsyntax1.form[1].fore[ord(TReserved)] := 14;
  varsyntax1.form[1].back[ord(TReserved)] := 4;
  varsyntax1.form[1].bold[ord(TReserved)] := false;
  varsyntax1.form[1].italic[ord(TReserved)] := false;;

  varsyntax1.form[1].fore[ord(TIdenty)] := 11;
  varsyntax1.form[1].back[ord(TIdenty)] := 4;
  varsyntax1.form[1].bold[ord(TIdenty)] := false;
  varsyntax1.form[1].italic[ord(TIdenty)] := false;

  varsyntax1.form[1].fore[ord(TSymbol)] := 15;
  varsyntax1.form[1].back[ord(TSymbol)] := 4;
  varsyntax1.form[1].bold[ord(TSymbol)] := false;
  varsyntax1.form[1].italic[ord(TSymbol)] := false;

  varsyntax1.form[1].fore[ord(TComment)] := 7;
  varsyntax1.form[1].back[ord(TComment)] := 4;
  varsyntax1.form[1].bold[ord(TComment)] := false;
  varsyntax1.form[1].italic[ord(TComment)] := false;

  varsyntax1.form[1].fore[ord(TString)] := 9;
  varsyntax1.form[1].back[ord(TString)] := 4;
  varsyntax1.form[1].bold[ord(TString)] := false;
  varsyntax1.form[1].italic[ord(TString)] := false;

  varsyntax1.form[1].fore[ord(TNumber)] := 10;
  varsyntax1.form[1].back[ord(TNumber)] := 4;
  varsyntax1.form[1].bold[ord(TNumber)] := false;
  varsyntax1.form[1].italic[ord(TNumber)] := false;
end;

procedure TTMDIDecFrame.FormClose(Sender: TObject;
  var Action: TCloseAction);
begin
  action := cafree;
end;


procedure TTMDIDecFrame.FormActivate(Sender: TObject);
var
 i : integer;
 ChildForm : TTChildWindow;
begin
 if not ed then
 begin
   for i := 1 to paramcount do
   begin
     if fileexists(paramstr(i)) then
     begin
       if toolbar2.visible then
       begin
        toolbar2.visible := false;
        toolbar1.visible := true;
        statusbar1.visible := true;
       end;
       childForm := TTChildWindow.Create(self);
       childform.open(paramstr(i));
       childform.show;
     end;
   end;
   ed := true;
 end;
end;

procedure TTMDIDecFrame.splangotherClick(Sender: TObject);
begin
  (ActiveMDIChild as TTChildWindow).languagechange(LOther);
end;

end.
