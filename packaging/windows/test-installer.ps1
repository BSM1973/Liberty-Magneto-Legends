param(
  [Parameter(Mandatory=$true)][string]$SourceDir,
  [Parameter(Mandatory=$true)][string]$InstallerPath
)
$ErrorActionPreference = 'Stop'
$source = Join-Path (Resolve-Path -LiteralPath $SourceDir).Path 'VST3\MAGNETO LEGENDS.vst3'
$installer = (Resolve-Path -LiteralPath $InstallerPath).Path
$destination = Join-Path $env:CommonProgramFiles 'VST3\MAGNETO LEGENDS.vst3'
$appDir = Join-Path $env:ProgramFiles 'Liberty Music Software\MAGNETO LEGENDS'
$uninstaller = Join-Path $appDir 'unins000.exe'
if (Test-Path -LiteralPath $destination) { throw 'Test requires clean plugin directory' }
if (Test-Path -LiteralPath $appDir) { throw 'Test requires clean application directory' }

function Get-BundleManifest([string]$Root) {
  if (!(Test-Path -LiteralPath $Root -PathType Container)) { throw "Missing bundle: $Root" }
  $base = (Resolve-Path -LiteralPath $Root).Path.TrimEnd('\')
  @(Get-ChildItem -LiteralPath $base -File -Recurse -Force | ForEach-Object {
    $relative = $_.FullName.Substring($base.Length+1)
    $hash = (Get-FileHash -Algorithm SHA256 -LiteralPath $_.FullName).Hash
    "$relative $hash"
  } | Sort-Object)
}
$expected = Get-BundleManifest $source
if ($expected.Count -lt 2) { throw 'Incomplete source VST3 bundle' }

$installLog = Join-Path $env:RUNNER_TEMP 'magneto-install.log'
$p = Start-Process -FilePath $installer -ArgumentList @('/VERYSILENT','/SUPPRESSMSGBOXES','/NORESTART','/SP-',"/LOG=""$installLog""") -Wait -PassThru
if ($p.ExitCode -ne 0) { if (Test-Path $installLog) { Get-Content $installLog -Tail 60 }; throw "Installer exit $($p.ExitCode)" }
$actual = Get-BundleManifest $destination
if (Compare-Object -ReferenceObject $expected -DifferenceObject $actual) { throw 'Installed VST3 bundle differs from source' }
if (!(Test-Path -LiteralPath $uninstaller -PathType Leaf)) { throw 'Uninstaller missing' }
Write-Host "Installed VST3: $($actual.Count) files verified by SHA256"

$uninstallLog = Join-Path $env:RUNNER_TEMP 'magneto-uninstall.log'
$p = Start-Process -FilePath $uninstaller -ArgumentList @('/VERYSILENT','/SUPPRESSMSGBOXES','/NORESTART',"/LOG=""$uninstallLog""") -Wait -PassThru
if ($p.ExitCode -ne 0) { if (Test-Path $uninstallLog) { Get-Content $uninstallLog -Tail 60 }; throw "Uninstaller exit $($p.ExitCode)" }
if (Test-Path -LiteralPath $destination) { throw 'VST3 bundle remains after uninstall' }
if (Test-Path -LiteralPath $uninstaller) { throw 'Uninstaller remains after uninstall' }
Write-Host 'Windows installer and uninstaller validation succeeded.'
