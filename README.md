# OpenNR2003

OpenNR2003 reconstructs NASCAR Racing 2003 Season from static binary analysis.
Static binary analysis examines compiled files without running them.
All 24 in-scope Windows executables and dynamic-link libraries (DLLs) compile and link in the Win32 Release configuration.
Full runtime compatibility remains untested.

## Compatibility target

The target is source-built drop-in replacements for 24 original game components.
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
