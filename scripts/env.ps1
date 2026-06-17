param(
    [string]$QtRoot = "C:\Qt"
)

. "$PSScriptRoot\detect-qt.ps1"

$qtKit = Find-QtKit -QtRoot $QtRoot
if (-not $qtKit) {
    throw "Qt kit not found under $QtRoot."
}

$mingwRoot = $null
if ($qtKit -match '\\mingw_64$') {
    $mingwRoot = Find-MingwRoot -QtRoot $QtRoot
    if (-not $mingwRoot) {
        throw "MinGW toolchain not found under $QtRoot\Tools."
    }

    $env:Path = "$(Join-Path $mingwRoot 'bin');$env:Path"
    $env:CMAKE_CXX_COMPILER = Join-Path $mingwRoot 'bin\g++.exe'
}

$qtToolsRoot = Join-Path $QtRoot "Tools"
$cmakeFromQt = Join-Path $qtToolsRoot "CMake_64\bin\cmake.exe"
if (Test-Path $cmakeFromQt) {
    $env:Path = "$(Split-Path $cmakeFromQt -Parent);$env:Path"
    $env:QT_CMAKE = $cmakeFromQt
}

$env:QT_DIR = Split-Path $qtKit -Parent
$env:CMAKE_PREFIX_PATH = $qtKit

Write-Output "QtKit=$qtKit"
Write-Output "QT_DIR=$env:QT_DIR"
Write-Output "CMAKE_PREFIX_PATH=$env:CMAKE_PREFIX_PATH"
if ($mingwRoot) {
    Write-Output "MINGW_ROOT=$mingwRoot"
}
