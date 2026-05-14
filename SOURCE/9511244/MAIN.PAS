{*******************************************************}
{                                                       }
{       Main Unit for Delphi THDBGrid Test Program      }
{                                                       }
{       by  Jo, Byung-Chul   ( email : drjbc )          }
{       Copyright (c) 1995   Jo, Byung-Chul             }
{       TaeBaek Soft inc.                               }
{                                                       }
{*******************************************************}

unit Main;

interface

uses
   SysUtils, WinTypes, WinProcs, Messages, Classes, Graphics,
   Controls, Forms, Dialogs, Grids,
   HDBGrids, DB, DBTables, StdCtrls;

type
   TForm1 = class(TForm)
      DataSource1 : TDataSource;
      Table1      : TTable;
      HDBGrid1    : THDBGrid;
      Button1     : TButton;
      Button2     : TButton;
      Label1      : TLabel;
      procedure Button1Click(Sender: TObject);
      procedure Button2Click(Sender: TObject);
      procedure FormCreate(Sender: TObject);
      procedure MyOnMessage(var Msg: TMsg; var Handled: Boolean);
  end;

var
  Form1: TForm1;

implementation

{$R *.DFM}

procedure TForm1.MyOnMessage(var Msg: TMsg; var Handled: Boolean);
begin
   if HDBGrid1.HangulMode then
      Label1.Caption := '한글상태'
   else
      Label1.Caption := '영문상태';
end;

procedure TForm1.Button1Click(Sender: TObject);
begin
   HDBGrid1.HangulMode := TRUE;
   ActiveControl       := HDBGrid1;
end;

procedure TForm1.Button2Click(Sender: TObject);
begin
   HDBGrid1.HangulMode := FALSE;
   ActiveControl       := HDBGrid1;
end;

procedure TForm1.FormCreate(Sender: TObject);
begin
   Application.OnMessage := MyOnMessage;
   if HDBGrid1.HangulMode then
      Label1.Caption := '한글상태'
   else
      Label1.Caption := '영문상태';
   ActiveControl       := HDBGrid1;
end;

end.
