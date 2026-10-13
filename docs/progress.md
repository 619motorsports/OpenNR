# Recovery status

The complete game remains unrecovered.
The current build contains source bodies for 36 original functions.
Several bodies still require unresolved function and state dependencies before they can link into an executable.
It does not produce the game executable.
All original assets and decompiler output remain local.
No files from this work went to GitHub.

## Recovered source

| Area | Original bodies | Recovered behavior | Evidence |
| --- | --- | --- | --- |
| Graphics | 4 | Pixel read, write, and seven-format dispatch | [Graphics](graphics.md) |
| Physics | 8 | Drag, tire wear, suspension condition, and damage update | [Physics](physics.md) |
| Menus | 4 | Menu flag and series selection | [Menus](menus.md) |
| Core logic | 16 | Shared series state, class registry, access, selection, and profile change | [Core logic](core.md) |
| Networking | 4 | CRC, packet writer, packet reader, and timer | [Networking](networking.md) |

Five agents handled these five areas.
The shared MSVC Win32 Debug build passed on October 13, 2026.
Both `pixels_check.exe` and `recovery_check.exe` passed.
The checks cover synthetic inputs and independent recovered behavior.
The unresolved caller chains have compile and instruction evidence, with no replacement runtime checks.
The installed power runtime has the original calling convention, but its rounding equivalence remains unproven.
They do not prove complete game compatibility.

## Static exports

The initial Ghidra analysis recognized 16816 functions in the main executable.
The initial export contains 16578 function bodies with no reported decompiler failures.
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
Static analysis and exports also finished for these support binaries:

| Binary | Recognized functions | Exported bodies | Reported failures |
| --- | --- | --- | --- |
| `rts.dll` | 1102 | 1091 | 0 |
| `server.exe` | 16814 | 16576 | 0 |
| `PapyRes.dll` | 94 | 93 | 0 |

Their project is `analysis-local/support/GameSupport.gpr`.
Their reports remain in `.local/support/exports`.
These exports require manual type and dependency recovery before they can compile.
The selected-function script recovered missing boundaries at `0x005AEF50`, `0x005AF160`, and `0x00488D00`.
Their new evidence remains in `.local/selected`.
The initial export counts exclude these three additions.
No original game executable ran.

## Next recovery work

Recover the series loader, car cleanup, category state, and profile car resource methods.
Recover the menu resource manager and its image loading and release methods.
Recover model damage totals at `0x004101C0` and their model table state.
Recover the remaining physics caller at `0x0052FAD0` and the configuration loader.
Recover network socket handling and session state beyond the packet CRC chain.
Recover the renderer interfaces, contexts, textures, and geometry.
Recover and compile the runtime library and dedicated server from their static exports.

The game loop, full menus, full physics, graphics integration, and network sessions remain incomplete.
The final executable also requires recovered data layouts, imports, resources, and module interfaces.
