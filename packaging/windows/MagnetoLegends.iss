; Internal test installer. Authenticode signing is not performed.
#ifndef SourceRoot
  #error SourceRoot is required
#endif
#ifndef OutputRoot
  #error OutputRoot is required
#endif
#ifndef BuildVersion
  #error BuildVersion is required
#endif

[Setup]
AppId={{BA4219B4-EFD3-47D6-8326-5EC1B94D84AA}
AppName=Liberty MAGNETO LEGENDS
AppVersion={#BuildVersion}
AppPublisher=Liberty Music Software
DefaultDirName={autopf}\Liberty Music Software\MAGNETO LEGENDS
DisableDirPage=yes
DisableProgramGroupPage=yes
DisableReadyMemo=no
PrivilegesRequired=admin
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
MinVersion=10.0
OutputDir={#OutputRoot}
OutputBaseFilename=MagnetoLegends-{#BuildVersion}-Windows-x64-test
Compression=lzma2
SolidCompression=yes
WizardStyle=modern
UninstallDisplayName=Liberty MAGNETO LEGENDS (VST3)
CloseApplications=yes
RestartApplications=no
VersionInfoVersion={#BuildVersion}
VersionInfoCompany=Liberty Music Software
VersionInfoDescription=MAGNETO LEGENDS VST3 test installer

[Languages]
Name: "french"; MessagesFile: "compiler:Languages\French.isl"
Name: "english"; MessagesFile: "compiler:Default.isl"

[Files]
Source: "{#SourceRoot}\VST3\MAGNETO LEGENDS.vst3\*"; DestDir: "{commoncf64}\VST3\MAGNETO LEGENDS.vst3"; Flags: ignoreversion recursesubdirs createallsubdirs

[Dirs]
Name: "{app}"

