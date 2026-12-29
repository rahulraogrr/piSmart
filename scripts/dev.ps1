param([ValidateSet('debug', 'release')][string]$Preset = 'debug')
$ErrorActionPreference = 'Stop'
$ucrtBin = 'C:\msys64\ucrt64\bin'
if (Test-Path "$ucrtBin\cmake.exe") { $env:Path = "$ucrtBin;$env:Path" }
Push-Location (Join-Path $PSScriptRoot '..')
try {
    cmake --preset $Preset
    if ($LASTEXITCODE) { exit $LASTEXITCODE }
    cmake --build --preset $Preset
    if ($LASTEXITCODE) { exit $LASTEXITCODE }
    ctest --preset $Preset
    exit $LASTEXITCODE
} finally { Pop-Location }
