unit Diacopy;

interface

uses WinTypes, WinProcs, Classes, Graphics, Forms, Controls, Buttons,
  StdCtrls, FileCtrl, ExtCtrls, Gauges, dialogs;

type
  TDialogCopy = class(TForm)
    DirTarget: TDirectoryListBox;
    DriTarget: TDriveComboBox;
    Gauge1: TGauge;
    copybtn: TBitBtn;
    FileSource: TFileListBox;
    DirSource: TDirectoryListBox;
    source: TLabel;
    target: TLabel;
    Label1: TLabel;
    Label2: TLabel;
    Filetarget: TFileListBox;
    Label3: TLabel;
    Label4: TLabel;
    procedure FiletargetDragOver(Sender, Source: TObject; X, Y: Integer;
      State: TDragState; var Accept: Boolean);
    procedure FiletargetDragDrop(Sender, Source: TObject; X, Y: Integer);
  private
    { Private declarations }
  public
    { Public declarations }
  end;

var
  DialogCopy: TDialogCopy;

implementation
uses maso;
{$R *.DFM}

procedure TDialogCopy.FiletargetDragOver(Sender, Source: TObject; X,
  Y: Integer; State: TDragState; var Accept: Boolean);
begin
  Accept := source is TFileListBox;
end;

procedure TDialogCopy.FiletargetDragDrop(Sender, Source: TObject; X,
  Y: Integer);
var
 i : integer;
 tmp1, tmp2 : string;
begin
   gauge1.visible := true;
   gauge1.maxvalue :=  filesource.selcount - 1;
   for i := 0 to filesource.items.count - 1 do
    if filesource.selected[i] then
    begin
      tmp1 := dirsource.directory;
      if length(tmp1) <> 3 then tmp1 := tmp1 + '\';
      tmp1 := tmp1 + filesource.items[i];
      tmp2 := dirtarget.directory;
      if length(tmp2) <> 3 then tmp2 := tmp2 + '\';
      tmp2 := tmp2 + filesource.items[i];
      if sysutils.fileexists(tmp2) then
      begin
       if messagedlg('이미 파일이 존재합니다. 겹쳐쓸까요?', mtinformation,
         [mbyes, mbno], 0) = mryes then
        begin
          masojiky.copyfile(tmp1, tmp2);
          gauge1.progress := i + 1;
          Application.ProcessMessages;
        end
      end
      else
      begin
        masojiky.copyfile(tmp1, tmp2);
        gauge1.progress := i + 1;
        Application.ProcessMessages;
      end;
    end;
  gauge1.visible := false;
  dirtarget.visible := false;
  tmp1 := dirtarget.directory;
  dirtarget.directory := 'c:\';
  dirtarget.directory := tmp1;
  dirtarget.visible := true;
 end;

end .
