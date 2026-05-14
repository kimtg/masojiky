unit Prndia;

interface

uses
  SysUtils, WinTypes, WinProcs, Messages, Classes, Graphics, Controls,
  Forms, Dialogs, ExtCtrls, Tabs, StdCtrls, Buttons, Spin;

type
  TTPrintDia = class(TForm)
    GroupBox1: TGroupBox;
    outfile: TLabel;
    GroupBox2: TGroupBox;
    header: TCheckBox;
    linenum: TCheckBox;
    left: TLabel;
    marginspin: TSpinEdit;
    OKBtn: TBitBtn;
    CancelBtn: TBitBtn;
    procedure FormCreate(Sender: TObject);
  private
    { Private declarations }
  public
    { Public declarations }
  end;

var
  TPrintDia: TTPrintDia;

implementation
uses mainform, proedit;
{$R *.DFM}


procedure TTPrintDia.FormCreate(Sender: TObject);
begin
if visible then
begin
 header.checked := varprint1.header[varprint1.index];
 linenum.checked := varprint1.linenum[varprint1.index];
 marginspin.value := varprint1.leftmargin[varprint1.index];
end;
end;

end.
