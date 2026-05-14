unit Linenum;

interface

uses
  SysUtils, WinTypes, WinProcs, Messages, Classes, Graphics, Controls,
  Forms, Dialogs, StdCtrls, Buttons, Spin;

type
  TTLinenum = class(TForm)
    OKBtn: TBitBtn;
    CancelBtn: TBitBtn;
    GroupBox2: TGroupBox;
    linenum: TCheckBox;
  private
    { Private declarations }
  public
    { Public declarations }
  end;

var
  TLinenum: TTLinenum;

implementation
uses mainform, proedit;
{$R *.DFM}


end.
