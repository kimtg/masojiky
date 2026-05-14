unit Lineinpu;

interface

uses WinTypes, WinProcs, Classes, Graphics, Forms, Controls, Buttons,
  StdCtrls, Spin;

type
  TTLineInput = class(TForm)
    OKBtn: TBitBtn;
    CancelBtn: TBitBtn;
    Label1: TLabel;
    linenum: TSpinEdit;
  private
    { Private declarations }
  public
    { Public declarations }
  end;

var
  TLineInput: TTLineInput;

implementation

{$R *.DFM}

end.
