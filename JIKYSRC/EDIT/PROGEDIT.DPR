program Progedit;

uses
  Forms,
  Mainform in 'MAINFORM.PAS' {TMDIDecFrame},
  Proedit in 'PROEDIT.PAS' {TChildWindow},
  Format in 'FORMAT.PAS' {TScreenFormat},
  Prndia in 'PRNDIA.PAS' {TPrintDia},
  Scropt in 'SCROPT.PAS' {TSyntaxOption},
  Scanner in 'SCANNER.PAS',
  Memunit in 'MEMUNIT.PAS',
  About in 'ABOUT.PAS' {TAbout},
  Lineinpu in 'LINEINPU.PAS' {TLineInput};

{$R *.RES}

begin
  Application.Title := '멀티프로그램에디터';
  Application.CreateForm(TTMDIDecFrame, TMDIDecFrame);
  Application.CreateForm(TTScreenFormat, TScreenFormat);
  Application.CreateForm(TTPrintDia, TPrintDia);
  Application.CreateForm(TTSyntaxOption, TSyntaxOption);
  Application.CreateForm(TTAbout, TAbout);
  Application.CreateForm(TTLineInput, TLineInput);
  Application.Run;
end.
