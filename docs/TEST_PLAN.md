# Test Plan

This is the first verification plan for the standalone bridge app.

## 1. Build verification

- configure with CMake
- build with Ninja
- confirm the executable launches
- confirm there are no unresolved Qt symbols

## 2. Startup tests

- launch without arguments
- launch with explicit host and port
- confirm the status bar shows listening state
- confirm closing the window stops the server

## 3. Protocol tests

- connect with a simple TCP client
- send a valid JSON line
- send malformed JSON
- send a very long JSON line
- send multiple messages back to back

Expected behavior:

- valid messages are parsed and logged
- malformed messages are rejected without crashing
- server remains alive after bad input

## 4. Blender bridge tests

- connect from Blender addon
- perform handshake
- request a document snapshot
- send a selection change
- send an undo/redo event

Expected behavior:

- messages arrive in order
- no blocking on the UI thread
- reconnect works after server restart

## 5. Regression tests

- open and close the app repeatedly
- connect and disconnect repeatedly
- resize the main window repeatedly
- keep server alive for long idle sessions

## 6. Future renderer tests

When the Vulkan backend lands:

- create and destroy the rendering surface
- validate device initialization
- validate resize handling
- validate frame loop shutdown

## 7. Manual smoke checklist

- app starts
- window renders
- server binds to localhost
- client handshake works
- log shows received messages
- app exits cleanly

