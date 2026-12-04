# Menus and Config

`src/menus` contains the C++ source for `config.exe`, all eight Paintkit DLLs, Main layout controls, and game sound banks.
See [component status](components.md) for export counts and build boundaries.

## Config executable

`nr2003_config` links `config.exe` in the original game folder layout with all 18 matching exports and nine local resources.
Its 42 named RTS imports bind to rebuilt `rts.dll`.
The stock entry point is `0x00424E82`.
Dialog execution and full Windows exception delivery remain untested.

Key recovered parts of `config.exe` include:

- Storage layout: zero-filled tail `0x00437000..0x00448598`, file-backed zero windows `0x00436618..0x00436C8C` and `0x00436D98..0x00437000`, and stream window `0x00433370..0x004335F0`.
- Startup tables: 16-byte C initializer table and 184-byte C++ initializer table with 45 non-null slots ending at `0x004320B4` (`0x00423B30`).
- Startup division: slot `0x004320AC` calls `0x00419AD0` and `0x00419AE0`. It divides read-only floats at `0x0042F850` and `0x0042F858` and stores the quotient at `0x00446C98`.
- Heap and exit support: heap resize (`0x0042A1E5`, `0x0042AAFF`), exit hooks (`0x00416A10..0x0041C600`), exit append (`0x00424A07`), quick exit (`0x0042548B`), stream shutdown (`0x00425651`), and output (`0x0042519B`).
- Descriptors: 39 descriptor registrations covering track (`0x00404520`, `0x004078A0`), scene, material, vertex, triangle, and geometry factories.

## Paintkit extensions

All eight Paintkit DLLs build from C++ under `paintkit/`, each preserving its three stock exports and local resources:

- `script.dll` runs synthetic bytecode in an isolated test host.
- `filetool.dll` passes file operations with rebuilt `script.dll` and `convert.dll`.
- `play50.dll` includes 20 resource payloads and runs built-in startup and text paths with rebuilt `script.dll`.
- `spriteeng.dll` registers 42 messages, decodes stock Paintkit bitmaps, and draws through rebuilt `play50.dll`.
- `vectorgfx.dll` stages paths, builds cubic curves (`0x10002C31`, `0x10002E6D`), splits curves (`0x10007530`), and rasterizes draw records (`0x10004BA0`).
- `sprstuff.dll` registers 21 messages, includes 20 resources, and handles raster, affine, outline, BMP, TGA, and JPEG (IJG 6a) paths.
- `convert.dll` and `soundext.dll` pass selected command and host call tests in isolation.

## Main layout controls

`src/menus` recovers Main UI layout controls, sprites, and view tables in C++ with zero no-op screen or control bindings:

- Repeat controls (`0x005FF7E0`, `0x005FF4F0`), resource string lookup (`0x005F9730`), and integer fit formatting (`0x00615600`).
- Base control table (`0x006F9A30`, 29 slots), rectangle (`0x006FA230`, 31 slots), empty (`0x006FA340`, 31 slots), and intermediate teardown table (`0x006FA1B0`).
- View and sprite tables for cached view (`0x006F8E40`), session view (`0x006FA8B0`), nine-image view (`0x006FA440`), and bitmap sprite (`0x006FA698`).
- Layout selectors 4 (text control `0x00600170`), 19 (column control `0x006086E0`), 23 (decimal control `0x00601BF0`, destructor `0x00602D20`), and 26 (editor control `0x006189A0`).

## Game sound banks and streams

Main and Server build separate sound bank objects with 45 table entries per image.
Server PCM initialization (`0x004ED680`) and sound bank initialization (`0x004EA320`) call Server voice base `0x004ECAA0`.
Main (`0x006C3B30`, `0x006C3BB0`, `0x004F4330`) and Server (`0x006C3640`, `0x006C36C0`, `0x004F3E40`) convert audio rate and pan using separate limit cells.
RTS streaming helpers cover reference retain (`0x10014360`), callback setter (`0x10013D80`), total setter (`0x100143F0`), and pending buffer copy (`0x10013D60`).

## Known limits

Isolated host tests do not prove full interactive menu, Paintkit, or Config dialog compatibility.
Online session glue for `multi.win` and `flipside.win`, garage physics mutators in `carsetup.win`, and the `paint.win` subscriber callback bridge remain partial.
Original executables and DLLs never run during recovery.
