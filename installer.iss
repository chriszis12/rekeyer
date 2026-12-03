[Setup]
AppName=Rekeyer
AppVersion=0.1.0
DefaultDirName={commoncf64}\VST3\Rekeyer.vst3
DisableDirPage=yes
DisableProgramGroupPage=yes
UninstallFilesDir={commonappdata}\Rekeyer
PrivilegesRequired=admin
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
OutputDir=installer-out
OutputBaseFilename=Rekeyer-Setup

[Files]
Source: "build\Rekeyer_artefacts\Release\VST3\Rekeyer.vst3\*"; DestDir: "{app}"; Flags: recursesubdirs ignoreversion
