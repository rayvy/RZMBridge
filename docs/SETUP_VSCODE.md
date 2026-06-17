# VS Code setup

You can work on this project without opening Visual Studio Community.

## What you still need

- Qt 6 installed under `C:\Qt`
- Ninja
- no separate Visual Studio GUI required

## What you do not need

- you do not need to use the VS Community GUI
- you do not need `cl.exe` at all if you use the bundled MinGW kit

## How it works

The repo uses a PowerShell bootstrap script:

- it detects your Qt kit under `C:\Qt`
- it prefers `msvc2022_64` if present
- otherwise it uses `mingw_64`
- it prepends the matching compiler `bin` directory when using MinGW
- it uses Qt's bundled `CMake_64` if available
- it passes the Qt prefix path to CMake

## In VS Code

1. Open this folder in VS Code
2. Run the `build` task
3. Run the `Run qt_editor_bridge` debugger config

## If Qt is installed elsewhere

Set `QT_DIR` before building:

```powershell
$env:QT_DIR = "C:\Qt"
```

If needed, point it directly at the Qt root that contains the kit folder.

With your install, the useful kit is:

- `C:\Qt\6.11.1\mingw_64`
- compiler: `C:\Qt\Tools\mingw1310_64\bin\g++.exe`
- CMake: `C:\Qt\Tools\CMake_64\bin\cmake.exe`

## Runtime DLL note

The executable may not start unless Qt DLLs are reachable.

Practical options:

- run through `scripts/run.ps1`
- build with `scripts/build.ps1`, which now runs `windeployqt` automatically
