param(
  [Parameter(Mandatory=$true)][string]$SourceDir,
  [Parameter(Mandatory=$true)][string]$OutputDir,
  [Parameter(Mandatory=$true)][string]$Version
)
$ErrorActionPreference = 'Stop'
if ($Version -notmatch '^\d+\.\d+\.\d+$') { throw 'Invalid version' }
$source = (Resolve-Path -LiteralPath $SourceDir).Path
New-Item -ItemType Directory -Force -Path $OutputDir | Out-Null
$output = (Resolve-Path -LiteralPath $OutputDir).Path
$bundle = Join-Path $source 'VST3\MAGNETO LEGENDS.vst3'
$binary = Join-Path $bundle 'Contents\x86_64-win\MAGNETO LEGENDS.vst3'
$metadata = Join-Path $bundle 'Contents\Resources\moduleinfo.json'
foreach ($file in @($binary,$metadata)) {
  if (!(Test-Path -LiteralPath $file -PathType Leaf)) { throw "Missing $file" }
}
$candidates = @(
  (Join-Path $env:ProgramFiles 'Inno Setup 6\ISCC.exe'),
  (Join-Path ${env:ProgramFiles(x86)} 'Inno Setup 6\ISCC.exe')
)
$iscc = $candidates | Where-Object { Test-Path -LiteralPath $_ -PathType Leaf } | Select-Object -First 1
if (!$iscc) {
  & choco install innosetup --version=6.4.3 --yes --no-progress
  if ($LASTEXITCODE -ne 0) { throw 'Inno Setup installation failed' }
  $iscc = $candidates | Where-Object { Test-Path -LiteralPath $_ -PathType Leaf } | Select-Object -First 1
}
if (!$iscc) { throw 'Inno Setup compiler not found' }
$script = Join-Path $PSScriptRoot 'MagnetoLegends.iss'
& $iscc "/DSourceRoot=$source" "/DOutputRoot=$output" "/DBuildVersion=$Version" $script
if ($LASTEXITCODE -ne 0) { throw "ISCC failed: $LASTEXITCODE" }
$exeName = "MagnetoLegends-$Version-Windows-x64-test.exe"
$zipName = "MagnetoLegends-$Version-Windows-x64-test.zip"
$exe = Join-Path $output $exeName
if (!(Test-Path -LiteralPath $exe -PathType Leaf)) { throw 'Missing installer' }
$lines = foreach ($name in @($zipName,$exeName)) {
  $hash = (Get-FileHash -Algorithm SHA256 -LiteralPath (Join-Path $output $name)).Hash.ToLowerInvariant()
  "$hash  $name"
}
$lines | Set-Content -Encoding ascii (Join-Path $output 'SHA256SUMS.txt')
Write-Host "Windows test installer generated: $exe"
