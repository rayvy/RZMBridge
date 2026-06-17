# qt_editor_bridge

Standalone bridge application for the future `qt_editor`.

This repository is intentionally separate from Blender. The goal is to keep the editor runnable as:

- a standalone executable
- a local bridge server for Blender
- a future GPU-accelerated editor shell

## What this repo is

- Windows-only
- Qt 6 / C++20
- bridge-first architecture
- Vulkan-oriented future renderer path

## What this repo is not

- not a Blender addon
- not DirectX-based
- not Linux-supported

## Current scope

- application shell
- config parsing
- JSON line protocol
- TCP bridge server
- minimal Qt main window
- document model skeleton

## Dependencies

- Visual Studio 2022 with C++ workload
- CMake 3.24+
- Ninja
- Qt 6.6+ with MSVC 2022 64-bit kit
- Vulkan SDK, when renderer work starts
- Git

## Recommended stack

- compiler: MSVC v143
- language: C++20
- UI: Qt Widgets for the first phase
- transport: localhost TCP with JSON messages
- renderer: Vulkan later, behind an abstraction layer

## Build

```powershell
cmake -S . -B build -G Ninja -DCMAKE_PREFIX_PATH="C:\\Qt\\6.11.0\\msvc2022_64"
cmake --build build
```

If you want Vulkan later:

```powershell
cmake -S . -B build -G Ninja -DCMAKE_PREFIX_PATH="C:\\Qt\\6.11.0\\msvc2022_64" -DQT_EDITOR_ENABLE_VULKAN=ON
```

## Bridge protocol

The first protocol version is line-delimited JSON:

- one JSON object per line
- UTF-8
- no binary framing
- easy to debug from Python, C++, or Blender add-ons

Example:

```json
{"type":"handshake","client":"blender-addon","version":"0.1"}
```

## Repo layout

```text
src/
  app/
  bridge/
  core/
  ui/
docs/
```

