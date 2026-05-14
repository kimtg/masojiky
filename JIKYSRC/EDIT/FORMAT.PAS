unit Format;

interface

uses
  SysUtils, WinTypes, WinProcs, Messages, Classes, Graphics, Controls,
  Forms, Dialogs, StdCtrls, Spin, Buttons;

type
  TTScreenFormat = class(TForm)
    GroupBox1: TGroupBox;
    langc: TRadioButton;
    langdelphi: TRadioButton;
    langvb: TRadioButton;
    OKBtn: TBitBtn;
    CancelBtn: TBitBtn;
    GroupBox2: TGroupBox;
    autoindenty: TCheckBox;
    langother: TRadioButton;
  private
    { Private declarations }
  public
    { Public declarations }
  end;

var
  TScreenFormat: TTScreenFormat;

implementation

{$R *.DFM}

end.
