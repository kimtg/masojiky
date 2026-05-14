{*******************************************************}
{                                                       }
{       Delphi Visual Component Library Register Unit   }
{                                                       }
{                    for THDBGrid                       }
{                                                       }
{       by  Jo, Byung-Chul   ( email : drjbc )          }
{       Copyright (c) 1995   Jo, Byung-Chul             }
{       TaeBaek Soft inc.                               }
{                                                       }
{*******************************************************}

unit Hdb1reg;

interface

uses Classes, DsgnIntf;

procedure Register;

implementation

uses LibConst, SysUtils, HDBGrids;

procedure Register;
begin
   RegisterComponents(LoadStr(srDControls), [THDBGrid]);
end;

end.

