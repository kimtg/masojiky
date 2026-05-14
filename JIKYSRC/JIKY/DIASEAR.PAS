unit Diasear;

interface

uses WinTypes, WinProcs, Classes, Graphics, Forms, Controls, Buttons,
  StdCtrls;

type
  TDialogSearch = class(TForm)
    OKBtn: TBitBtn;
    CancelBtn: TBitBtn;
    Label1: TLabel;
    Edit1: TEdit;
    andbtn: TBitBtn;
    orbtn: TBitBtn;
    leftbtn: TBitBtn;
    rightbtn: TBitBtn;
    GroupBox1: TGroupBox;
    byyear: TRadioButton;
    bylanguage: TRadioButton;
    bytheme: TRadioButton;
    bywriter: TRadioButton;
    procedure orbtnClick(Sender: TObject);
    procedure leftbtnClick(Sender: TObject);
    procedure rightbtnClick(Sender: TObject);
    procedure andbtnClick(Sender: TObject);
  private
    { Private declarations }
  public
    { Public declarations }
  end;

var
  DialogSearch: TDialogSearch;

implementation

{$R *.DFM}



procedure TDialogSearch.orbtnClick(Sender: TObject);
begin
 edit1.text := edit1.text + ' | ';
end;

procedure TDialogSearch.leftbtnClick(Sender: TObject);
begin
 edit1.text := edit1.text + ' ( ';
end;

procedure TDialogSearch.rightbtnClick(Sender: TObject);
begin
 edit1.text := edit1.text + ' ) ';
end;

procedure TDialogSearch.andbtnClick(Sender: TObject);
begin
 edit1.text := edit1.text + ' & ';
end;

end.
