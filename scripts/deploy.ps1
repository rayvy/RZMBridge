param(
    [string]$BuildDir = "build"
)

. "$PSScriptRoot\env.ps1" | Out-Null

$exe = Join-Path $BuildDir "qt_editor_bridge.exe"
if (-not (Test-Path $exe)) {
    throw "Executable not found: $exe"
}

$qtBin = $null
if ($env:CMAKE_PREFIX_PATH) {
    $qtBin = Join-Path $env:CMAKE_PREFIX_PATH "bin"
}

if (-not $qtBin -or -not (Test-Path $qtBin)) {
    throw "Qt bin folder not found."
}

$windeployqt = Join-Path $qtBin "windeployqt.exe"
if (-not (Test-Path $windeployqt)) {
    throw "windeployqt.exe not found."
}

& $windeployqt --dir $BuildDir --compiler-runtime $exe
exit $LASTEXITCODE

