# OpenNR2003

OpenNR2003 reconstructs NASCAR Racing 2003 Season from static binary analysis.
Static binary analysis examines compiled files without running them.
All 24 in-scope Windows executables and dynamic-link libraries (DLLs) compile and link in the Win32 Release configuration.
Full runtime compatibility remains untested.

## Compatibility target

The target is source-built drop-in replacements for 24 original game components.
Replacements for `binkw32.dll`, `SierraPt.dll`, and `SierraUp.exe` are out of scope for this project.
The Sierra updater components (`SierraPt.dll` and `SierraUp.exe`) targeted online services that shut down in 2007.
`NR2003.exe` and `server.exe` link against a generated import library so they use the original `binkw32.dll` at runtime.
Each replacement must keep the original filename, exported symbols, calling conventions, data layouts, and runtime behavior.
An exported symbol is a function or data address that a DLL makes available to other programs.
A calling convention is the rule that controls how functions pass arguments and return values.

The replacements must work with the original game assets, configuration files, data formats, and network protocols.
Original game files and assets stay local and unchanged during recovery.
Static analysis and clean linking do not prove full runtime compatibility.
Do not run original game executables or load original game DLLs during recovery.

## Build instructions

The 17-line `CMakeLists.txt` and 10 modules under `cmake/` build all 24 in-scope components in the original game folder layout.
Those outputs include five executables (`NR2003.exe`, `server.exe`, `config.exe`, `oggenc.exe`, and `validate.exe`) and 19 DLLs.
The build has no standalone test targets.
The `src/` tree contains 1,939 C++ source files and zero standalone assembly files.
Only 78 files keep minimal inline assembly for x87 math, structured exception handling (SEH), stack probes, and custom calling conventions.

Before you build, install these tools on Windows:

- Visual Studio with the 32-bit MSVC C++ toolset, C++ ATL, and the DIA SDK.
- LLVM Clang for 32-bit x86 extended-precision floating-point units.
- Python 3 with the `pefile` package.
- Git for fetching the pinned DirectX Shader Compiler revision.

Run these commands from the repository root to configure and build the Win32 Release configuration:

```powershell
cmake -S . -B build -A Win32 -DPython3_EXECUTABLE=C:/Python313/python.exe
cmake --build build --config Release
```

The build writes the 24 executables and DLLs under `build/Release/Papyrus/NASCAR Racing 2003 Season`.
The eight Paintkit DLLs stay in the `paintkit` subfolder.
The first `oggenc` build downloads three public Xiph source archives into `.local/oggenc-build`.
The `shader_libraries` target fetches a pinned public DirectX Shader Compiler revision with Git.

## Repository layout

Original game files, local extracts, and Ghidra projects stay outside version control.
Git ignores these local directories in `.gitignore`.

| Path | Purpose |
| --- | --- |
| `src/` | Recovered C++ source code grouped into `core`, `graphics`, `menus`, `network`, `physics`, and `runtime`. |
| `cmake/` | Ten modular CMake build files included by `CMakeLists.txt`. |
| `docs/` | Current-state documentation for components, build status, and each subsystem. |
| `tools/` | Python and PowerShell helpers for static analysis, resource extraction, and data-view generation. |
| `NR_stock/` | Local untouched copy of the original game files. Never upload this directory. |
| `.local/` | Local binary extracts, generated private resources, and decompiler output. Never upload this directory. |
| `analysis-local/` | Local Ghidra projects for static analysis. Never upload this directory. |
| `build/` | Generated CMake build outputs. |

## Static analysis and private data helpers

Static analysis uses Ghidra 12.1.4 at `H:\ghidra_12.1.4_PUBLIC`.
If the project is open in Ghidra, close it before you run the analysis script.
Do not start a second analysis while the first analysis runs.

Run this command from the repository root to export the main executable analysis:

```powershell
powershell -File tools\analyze-main.ps1
```

Several Python helpers under `tools/` read local stock binaries in `NR_stock` and write private build inputs under `.local`:

- `tools/make-component-resources.py` extracts original Windows resources into a private RES file (a binary resource container for the Windows linker).
- `tools/make-rts-image-data.py` generates the private `rts.dll` data image under `.local`.
- `tools/make-papyres-data.py` generates the private `PapyRes.dll` data source under `.local`.
- `tools/make-main-data.py` generates private read-only data views for `NR2003.exe` and `server.exe` from `tools/main-data-views.json` and `tools/server-data-views.json`.
- `tools/publish-coff-views.py` adds typed data symbols to a compiled Win32 object file without adding storage.

Do not upload generated files from `.local`. They contain original game assets or binary data.

## Documentation

Read these pages for the current status and binary address evidence of each part of the project:

- [Recovery status](docs/progress.md) summarizes the current build and subsystem coverage.
- [Component status](docs/components.md) lists all 24 in-scope components, their exports, and their current runtime boundaries.
- [Core](docs/core.md) covers `NR2003.exe` and `server.exe` startup, game logic, telemetry, and C runtime (CRT) support.
- [Graphics](docs/graphics.md) covers `rendserv.dll`, `rend_ogl.dll`, `rend_dxg.dll`, and renderer interfaces.
- [Physics](docs/physics.md) covers track descriptors, materials, collision routines, and vehicle dynamics.
- [Menus and Config](docs/menus.md) covers `config.exe`, layout controls, Paintkit extensions, and sound banks.
- [Networking and recording](docs/networking.md) covers transport, discovery, recording callbacks, and replay handling.
- [Runtime](docs/runtime.md) covers `rts.dll`, `psapi.dll`, `ogg.dll`, `vorbis.dll`, and `vorbisfile.dll`.
