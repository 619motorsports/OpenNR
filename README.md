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

## Build status

The project does not yet define complete replacement EXE or DLL targets.
The default build excludes the historical recovered archive, focused checks, and separate boundary objects.
They remain available as explicit targets for historical analysis.
They do not match the required game structure.

Current recovery uses private 32-bit compiler objects and static instruction checks.
It does not build or run the historical archive or check executables.
Complete component builds require recovered entry points, exports, state, initialization, shutdown, and dependencies.
Some current bindings still require the original `rts.dll` import library.
These bindings do not qualify as recovered RTS providers.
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
