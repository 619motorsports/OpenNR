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
The current static-only workflow does not establish runtime compatibility.
Do not run original game executables or load original game DLLs during recovery.

## Build recovered source

Use the 32-bit MSVC compiler from Visual Studio 2026.
With LLVM tools on the command path, run `powershell -File tools\make-rts-import-library.ps1`.
This command reads the local runtime exports and creates an import library in `.local/runtime`.
Run `cmake -S . -B build -G "Visual Studio 18 2026" -A Win32`.
Run `cmake --build build --config Debug`.

The build produces `nr2003_recovered.lib`, a library of recovered functions.
It does not produce a playable game.
Some source bodies still reference unrecovered functions and state.
Calls to these bodies cannot link until their dependencies exist.
Runtime bindings use the original `rts.dll` exports, including archive-aware file access.
These bindings do not replace runtime source recovery.
Do not run an executable that imports the original DLL during static recovery.
The physics source uses x87 instructions to retain the original arithmetic precision.
The tire wear calculation calls the recovered original power intrinsic.
The focused checks do not prove complete runtime equivalence.

Run `cmake --build build --config Debug --target nr2003_main_timestamp_boundary` to build the opt-in Main timestamp boundary.
Use `--config Release` for its optimized build.
This object target stays outside the recovered archive and focused checks. It does not produce a replacement executable.
The eventual Main link must select it instead of the intrinsic counter, not combine both providers.

For checks of recovered behavior, run `cmake --build build --config Debug --target pixels_check recovery_check`.
Run `build\Debug\pixels_check.exe`.
Run `build\Debug\recovery_check.exe`.
These checks use synthetic data and execute only the recovered source.
Their import tables contain no original game DLL.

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
