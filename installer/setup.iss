[Setup]
AppId={{9205DA23-95C8-43F8-88B3-738DF13E4EC4}
AppName=eblaGram
AppVersion=7.5.1
VersionInfoVersion=7.5.1.0
AppPublisher=eblaGram
DefaultDirName={localappdata}\Programs\eblaGram
DisableProgramGroupPage=yes
PrivilegesRequired=lowest
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
UninstallDisplayIcon={app}\eblaGram.exe
OutputDir=out
OutputBaseFilename=eblaGram-Setup-x64
Compression=lzma2/fast
SolidCompression=yes
WizardStyle=modern
SetupLogging=yes
CloseApplications=yes
RestartApplications=no
UsePreviousTasks=yes

[Languages]
Name: "ru"; MessagesFile: "compiler:Languages\Russian.isl"
Name: "en"; MessagesFile: "compiler:Default.isl"

[CustomMessages]
ru.Conflict=В этой папке уже есть другой клиент. Выберите отдельную папку для eblaGram.
en.Conflict=Another client is installed here. Choose a separate folder for eblaGram.
ru.Options=Настройки eblaGram
ru.Ayu=Включить AyuGram Features (режим призрака и сохранение удалённых сообщений на этом устройстве)
ru.Note=Настройки AyuGram применяются только к новому профилю. Их можно изменить в приложении.
ru.Desktop=Создать ярлык на рабочем столе
en.Options=eblaGram preferences
en.Ayu=Enable AyuGram Features (ghost mode and local storage of deleted messages)
en.Note=AyuGram preferences apply only to new profiles. You can change them in the app.
en.Desktop=Create a desktop shortcut

[Tasks]
Name: "ayu"; Description: "{cm:Ayu}"; GroupDescription: "{cm:Options}"; Flags: unchecked
Name: "desktopicon"; Description: "{cm:Desktop}"; GroupDescription: "{cm:Options}"

[Files]
Source: "dist\*"; DestDir: "{app}"; Flags: ignoreversion recursesubdirs createallsubdirs
Source: "ayu.json"; DestDir: "{app}\tdata"; DestName: "exd.json"; Tasks: ayu; Flags: onlyifdoesntexist uninsneveruninstall; Check: FreshProfile

[Icons]
Name: "{userprograms}\eblaGram"; Filename: "{app}\eblaGram.exe"; WorkingDir: "{app}"
Name: "{userdesktop}\eblaGram"; Filename: "{app}\eblaGram.exe"; WorkingDir: "{app}"; Tasks: desktopicon

[Run]
Filename: "{app}\eblaGram.exe"; WorkingDir: "{app}"; Description: "{cm:LaunchProgram,eblaGram}"; Flags: nowait postinstall skipifsilent

[Code]
function FreshProfile: Boolean;
begin
  Result := not FileExists(ExpandConstant('{app}\tdata\exd.json'))
        and not FileExists(ExpandConstant('{app}\tdata\extera.json'))
        and not FileExists(ExpandConstant('{app}\tdata\key_data'))
        and not FileExists(ExpandConstant('{app}\tdata\key_datas'));
end;

procedure InitializeWizard;
begin
  WizardForm.SelectTasksLabel.Caption := CustomMessage('Note');
end;

function PrepareToInstall(var NeedsRestart: Boolean): String;
begin
  Result := '';
  if FileExists(ExpandConstant('{app}\Telegram.exe')) or
     FileExists(ExpandConstant('{app}\exDesktop.exe')) or
     FileExists(ExpandConstant('{app}\OwpenGram.exe')) then
    Result := CustomMessage('Conflict');
end;
