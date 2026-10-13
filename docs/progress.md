# Recovery status

The complete game remains unrecovered.
The current build produces a 32-bit library with seven recovered functions.
It does not produce the game executable.
All original assets and decompiler output remain local.
No files from this work went to GitHub.

## Recovered source

| Area | Recovered behavior | Evidence |
| --- | --- | --- |
| Graphics | RGB565 pixel read and write | [Graphics](graphics.md) |
| Physics | Mechanical drag and its lookup tables | [Physics](physics.md) |
| Menus | Main-menu byte setter | [Menus](menus.md) |
| Core logic | Series class query and first-class selection | [Core logic](core.md) |
| Networking | Packet CRC calculation | [Networking](networking.md) |

Five agents handled these five areas.
The shared MSVC Win32 Debug build passed on October 13, 2026.
Both `pixels_check.exe` and `recovery_check.exe` passed.
The checks cover synthetic inputs and specific recovered behavior.
They do not prove complete game compatibility.

## Static exports

Ghidra recognized 16816 functions in the main executable.
It exported 16578 function bodies with no reported decompiler failures.
The exporter skips external functions and thunks.
A thunk transfers control to another function.
These counts describe recognized functions, not complete source recovery.
Ghidra can miss function boundaries or infer incorrect types.
The networking recovery already corrected an incorrect Ghidra function signature.

The main project is `analysis-local/main/NR2003.gpr`.
The main exports are in `.local/main/exports/NR2003.exe`.
The renderer project is physically in `.local/graphics`.
Ghidra accesses it through the junction `H:/OpenNR2003LocalGraphics`.
The full renderer exports are in `.local/graphics/full`.
Static analysis and exports finished for `rend_ogl.dll`, `rend_dxg.dll`, and `rendserv.dll`.
No original game executable ran.

## Next recovery work

Recover the series loader at `0x0056BD60` and connect its records to the class query.
Recover the main-menu series selection methods at `0x00489400`, `0x00489430`, and `0x00489460`.
Recover the physics callers at `0x0052EEA0` and `0x0052FAD0`, plus their configuration loader.
Recover the packet writer at `0x005C5890` and reader at `0x005C5A00`, including their state updates.
Recover the renderer interfaces, contexts, textures, and geometry.
Analyze the remaining game libraries and the dedicated server.

The game loop, full menus, full physics, graphics integration, and network sessions remain incomplete.
The final executable also requires recovered data layouts, imports, resources, and module interfaces.
