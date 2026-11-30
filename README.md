# OpenNR2003

This project reconstructs NASCAR Racing 2003 Season from static binary analysis.
The complete game does not compile yet.

## Final compatibility target

The final target is source-built, drop-in replacements for all original game components, including the executable and DLLs.
Each replacement must preserve the filenames, exports, calling conventions, data layouts, and behavior required at its component boundaries.
The replacements must work with the existing game assets, configuration, file formats, and network protocols.
Original game files and assets remain local and unchanged during recovery.

Recovered libraries, focused checks, and bindings to original DLLs do not satisfy this target.
Compatibility needs evidence for each component and for the complete game.
The [component status](docs/components.md) records the current inventory and remaining replacement requirements.
Static analysis does not establish runtime compatibility.
Do not run original game executables or load original game DLLs during recovery.

## Build status

The default build targets three EXEs and twenty DLLs in the original game folder structure.
`NR2003.exe` and `server.exe` still have unresolved linker symbols. The targets `nr2003_main` and `nr2003_server` are outside the default build.
The default build excludes the separate recovery library and checks unless an EXE or DLL needs them.

Use a 32-bit MSVC build, LLVM Clang, and Python with `pefile`:

```powershell
cmake -S . -B build -A Win32 -DPython3_EXECUTABLE=C:/Python313/python.exe
cmake --build build --config Release
```

The EXEs and DLLs are under `build/Release/Papyrus/NASCAR Racing 2003 Season`. The eight Paintkit DLLs stay in its `paintkit` subfolder.
Build `SierraPt` and `SierraUp` by name. The Release outputs match the stock export names, ordinals, and resource payloads.
The first `oggenc` build downloads three public source archives. CMake keeps the archives and their licenses under `.local/oggenc-build`.
The `shader_libraries` target fetches a pinned public DirectX Shader Compiler revision using Git. It needs the Visual Studio C++ ATL and DIA SDK components. Both configurations use its Release DLLs.
Config keeps its local dialogs, icons, and strings. Its 42 named RTS imports bind to the rebuilt `rts.dll`. The Config dialogs remain untested.
PapyRes resources stay local. Ogg and Vorbisfile retain their export names, ordinals, and provider bindings. Vorbis retains its 29 exports; compiler support and math lowering differ from stock.
PSAPI keeps its 19 exports and seven delayed imports. It calls Windows for process information.
The rebuilt validator, encoder, Paintkit extensions, and shader DLLs passed checks with synthetic inputs. No original game code ran.
Paintkit Script runs synthetic bytecode in a test host. FileTool passes file operations with the rebuilt Script and Convert DLLs.
The playback compiler rule uses SSE2 only for raw bit copies and retains 80-bit x87 arithmetic.
It targets the current Windows host, not pre-SSE2 processors.
Ogg also uses integer SSE2 vector loops.
RTS provides 333 exports with their original names and numbers. Tests cover loading, version queries, shared profile data, and one stream lifecycle.
The [component status](docs/components.md#current-build-and-remaining-requirements) records the remaining requirements.

Original game files stay in `NR_stock`.
The main Ghidra project stays in `analysis-local`.
The renderer Ghidra project stays in `.local/graphics`.
Binary extracts and decompiler output stay in `.local`.
Git ignores these three directories.

## Static analysis

Use Ghidra 12.1.4 at `H:\ghidra_12.1.4_PUBLIC`.
Run `powershell -File tools\analyze-main.ps1`.
If the project is open in Ghidra, close it before this command.
Do not start a second analysis while the first analysis runs.

The script imports the main executable and analyzes its code.
For an existing project, the script exports the previous analysis.
The export contains function addresses, string references, and a C file for each function that Ghidra decompiles.
The file `decompile.tsv` records failures.
Decompiler output needs manual recovery of types, data, and dependencies before it can compile.
`compile_flags.txt` gives clangd the common Win32, C++17, and source-include context.
Per-unit extended-precision options remain in CMake.

`tools/publish-coff-views.py` adds strong data symbols to a compiled Win32 object without adding storage.
Its recipe records the input SHA-256, whole compiled section owners, and view offsets.
Section bytes, relocations, and existing symbol indices stay unchanged.
The recipe does not prove native ownership or final PE placement.

## Private resource bundles

The resource helper needs Python and the `pefile` module.
A RES file holds resources for the Windows linker.
This command copies all resources from the local component into one private RES file:

```powershell
python tools/make-component-resources.py "NR_stock/Papyrus/NASCAR Racing 2003 Season/PapyRes.dll" .local/papyres-component-v1/PapyRes.res
```

The helper also writes a manifest of resource names, languages, sizes, and hashes.
It reads only files under `NR_stock` and writes only under `.local`.
Do not upload the generated files. They contain original game assets.
This resource bundle does not replace the DLL's startup code or produce a complete replacement DLL.

`tools/make-rts-image-data.py` writes the recovered RTS data owner under `.local`.
It compares every initialized byte and all 325 pointer targets, preserves real zero-fill storage, and checks strong data views.
The `rts` target links this owner with the recovered startup and export code.

`tools/make-papyres-data.py --output .local/papyres-build/manual/resource_image_data.cpp` writes the PapyRes data source from the exact local stock DLL.
It retains native data, symbolic pointers, and readonly strings. The 288-byte zero tail stays in the same physical owner as stored zeros.
Generated source and objects stay private. The DLL target uses this same generator.

`tools/make-main-data.py` writes three proved Main RTTI windows, five pit-table cells, and nine category-table cells under `.local`.
The CMake rule binds their real code and keeps the cached-name fields writable. Both tables use static readonly data, not host initializers.
This does not recover the full Main data section or further class/table extents.

The `--zero-views` build mode publishes two zero-filled ranges per EXE: file-backed startup data and the loader-zero tail.
The view recipes are `tools/main-data-views.json` and `tools/server-data-views.json`. A view shares storage with its range and does not set an object size.
Generated objects stay under `.local/main-build` and `.local/server-build`.
