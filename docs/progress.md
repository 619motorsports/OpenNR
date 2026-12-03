# Recovery status

All 26 in-scope executables and dynamic-link libraries (DLLs) build and link in the default Win32 Release configuration.
A replacement `binkw32.dll` is out of scope, and the build links `NR2003.exe` and `server.exe` against a generated import library for the original `binkw32.dll`.
Static analysis and clean linking do not prove full runtime compatibility.
No original game executable or DLL runs during recovery.

## Component builds

The default Win32 Release build writes all 26 in-scope binaries under `build/Release/Papyrus/NASCAR Racing 2003 Season`.
Those outputs match the original folder layout in `NR_stock/Papyrus/NASCAR Racing 2003 Season`:

- Root executables (6): `NR2003.exe`, `server.exe`, `config.exe`, `oggenc.exe`, `SierraUp.exe`, `validate.exe`.
- Root DLLs (12): `rts.dll`, `rendserv.dll`, `rend_ogl.dll`, `rend_dxg.dll`, `PapyRes.dll`, `ogg.dll`, `vorbis.dll`, `vorbisfile.dll`, `psapi.dll`, `SierraPt.dll`, `dxcompiler.dll`, `dxil.dll`.
- Paintkit DLLs under `paintkit/` (8): `convert.dll`, `filetool.dll`, `play50.dll`, `script.dll`, `soundext.dll`, `spriteeng.dll`, `sprstuff.dll`, `vectorgfx.dll`.

The 18-line `CMakeLists.txt` and 11 `cmake/*.cmake` modules build only the 26 in-scope binaries with no standalone test targets.
The `src/` tree contains 1,939 C++ source files and zero standalone assembly files.
Only 78 files retain minimal inline assembly for x87 math, structured exception handling (SEH), stack probes, and custom calling conventions.
Internal object libraries stay outside the default build unless a game executable or DLL links them.
See [component status](components.md) for the export counts and runtime limits of each binary.

## Main and Server link status

Both `nr2003_main` (`NR2003.exe`) and `nr2003_server` (`server.exe`) build in the default Win32 Release configuration.
Both targets link with zero compile errors and zero unresolved external symbols.
Each target preserves all 287 named exports from `src/core/main_exports.def` and `src/core/server_exports.def`.
Server links with zero Main object dependencies.

| Target | Output | Compile errors | Unresolved externals | Named exports |
| --- | --- | ---: | ---: | ---: |
| `nr2003_main` | `NR2003.exe` | 0 | 0 | 287 |
| `nr2003_server` | `server.exe` | 0 | 0 | 287 |

Main and Server use `tools/main-data-views.json` and `tools/server-data-views.json` to publish typed address views inside each image zero-filled storage range.
An address view shares storage with its enclosing range and does not define a class or array size.

## Subsystem coverage

Each subsystem directory under `src/` contributes C++ source to the 26 binaries:

- Core (`src/core`): Windows entry, model trees, pools, pace car, race ranking, input, telemetry, pit and garage tables, Server BMP/TGA decoders, 111 task callbacks, and CRT support.
- Graphics (`src/graphics`): `rendserv.dll` (50 exports), `rend_ogl.dll` (41 exports), and `rend_dxg.dll` (41 exports). RenderServer and OpenGL create and release scenes in isolated hosts with rebuilt RTS. DirectX parses and compiles effects, while Direct3D 8 drawing remains untested.
- Physics (`src/physics`): Track descriptors, section profiles, collision bounds, contact tables, drafting, material initialization (`0x00579CD0`), and the force solver (`0x00579F10`).
- Networking (`src/network`): All 42 recording callback bodies, recording history, serial and modem records, protocol frames, and Server background car and damage queue providers. Live multiplayer and full replay playback remain untested.
- Menus and Paintkit (`src/menus`): `config.exe` (18 exports, nine resources), Main layout controls with zero no-op bindings, sound banks, and all eight Paintkit DLLs. Isolated hosts exercise Script bytecode, FileTool I/O, Play50 startup and text, SpriteEngine bitmap decoding, VectorGfx drawing, and SpriteStuff image paths.
- Runtime (`src/runtime`): `rts.dll` (333 exports), `psapi.dll` (19 exports), `SierraPt.dll` (32 exports), `SierraUp.exe`, `PapyRes.dll`, `ogg.dll`, `vorbis.dll`, `vorbisfile.dll`, `validate.exe`, `oggenc.exe`, `dxcompiler.dll`, and `dxil.dll`.

## Limits of current evidence

The [core](core.md), [graphics](graphics.md), [physics](physics.md), [menus](menus.md), [networking](networking.md), and [runtime](runtime.md) pages record exact binary addresses and known gaps.
Several partial areas still need work before full runtime use:

- Live Direct3D 8 and OpenGL runtime testing across full game sessions.
- Online session glue for `multi.win` and `flipside.win`.
- Garage physics mutators in `carsetup.win`.
- The subscriber callback bridge in `paint.win`.

Original game files stay unchanged in `NR_stock`.
Private extracts and Ghidra projects stay in `.local` and `analysis-local`.
Clean links and isolated host tests do not prove full-game runtime compatibility.
