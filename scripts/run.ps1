param(
    [string]$BuildDir = "build"
)

. "$PSScriptRoot\env.ps1" | Out-Null

$qtBin = $null
if ($env:CMAKE_PREFIX_PATH) {
    $qtBin = Join-Path $env:CMAKE_PREFIX_PATH "bin"
}

if ($qtBin -and (Test-Path $qtBin)) {
    $env:Path = "$qtBin;$env:Path"
}

if ($env:CMAKE_CXX_COMPILER) {
    $mingwBin = Split-Path $env:CMAKE_CXX_COMPILER -Parent
    if (Test-Path $mingwBin) {
        $env:Path = "$mingwBin;$env:Path"
    }
}

$exe = Join-Path $BuildDir "qt_editor_bridge.exe"
if (-not (Test-Path $exe)) {
    throw "Executable not found: $exe"
}

& $exe
