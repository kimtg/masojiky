program Pmaso;

uses
  Forms,
  Maso in 'MASO.PAS' {Masojiky},
  Diacopy in 'DIACOPY.PAS' {DialogCopy},
  Diasear in 'DIASEAR.PAS' {DialogSearch},
  Diasplas in 'DIASPLAS.PAS' {Splash},
  About in 'ABOUT.PAS' {diaabout};

{$R *.RES}
var
 splashscreen : TSplash;
begin

  Application.CreateForm(TMasojiky, Masojiky);
  Application.CreateForm(TDialogCopy, DialogCopy);
  Application.CreateForm(TDialogSearch, DialogSearch);
  Application.CreateForm(Tdiaabout, diaabout);
  SplashScreen := TSplash.Create(Application);
  SplashScreen.Show;
  SplashScreen.Update; {Process any pending Windows paint messages}
  Application.CreateForm(Tdialogcopy, dialogcopy);
  Application.CreateForm(TDialogSearch, DialogSearch);
  Application.Run;
end.
