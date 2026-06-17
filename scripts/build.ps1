param(
    [string]$BuildDir = "build",
    [switch]$Clean
)

$root = Split-Path -Parent $PSScriptRoot
. "$PSScriptRoot\env.ps1" | Out-Null

if ($Clean -and (Test-Path $BuildDir)) {
    Remove-Item -Recurse -Force $BuildDir
}

if (-not $env:CMAKE_PREFIX_PATH) {
    throw "Qt kit not found. Install Qt 6 under C:\Qt."
}

if ($env:QT_CMAKE -and (Test-Path $env:QT_CMAKE)) {
    $cmake = $env:QT_CMAKE
} elseif (Get-Command cmake -ErrorAction SilentlyContinue) {
    $cmake = (Get-Command cmake).Source
} else {
    throw "cmake.exe not found in PATH."
}

& $cmake -S $root -B $BuildDir -G Ninja -DCMAKE_PREFIX_PATH="$env:CMAKE_PREFIX_PATH" -DCMAKE_CXX_COMPILER="$env:CMAKE_CXX_COMPILER"
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

& $cmake --build $BuildDir
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

& "$PSScriptRoot\deploy.ps1" -BuildDir $BuildDir
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

exit $LASTEXITCODE
