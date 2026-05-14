unit Execute;

interface

uses
  SysUtils, WinTypes, WinProcs, Messages, Classes, Graphics, Controls,
  Forms, Dialogs, StdCtrls, Buttons;

type
  TTExecute = class(TForm)
    OkBtn: TBitBtn;
    CancelBtn: TBitBtn;
    Command: TEdit;
    Browser: TButton;
    Label1: TLabel;
    procedure BrowserClick(Sender: TObject);
  private
    { Private declarations }
  public
    { Public declarations }
  end;

var
  TExecute: TTExecute;

implementation
uses proedit, mainform;
{$R *.DFM}


procedure TTExecute.BrowserClick(Sender: TObject);
begin
 if TMDIDecframe.OpenDialog1.execute then
 begin
  command.text := TMDIDecframe.OpenDialog1.filename;
 end
end;

end.
