# Recovery status

The complete game remains unrecovered.
The current build contains source bodies for 499 original functions.
Several bodies still require unresolved function and state dependencies before they can link into an executable.
It does not produce the game executable.
All original assets and decompiler output remain local.
No files from this work went to GitHub.

## Recovered source

| Area | Original bodies | Recovered behavior | Evidence |
| --- | --- | --- | --- |
| Graphics | 118 | Clone archive, graph, lifetime, and tables, module setup, BMP codecs, and renderer surfaces | [Graphics](graphics.md) |
| Physics | 44 | Category coefficients, pit-lane profiles, coefficient loader, damage input, and snapshots | [Physics](physics.md) |
| Menus | 101 | Font draw and vertical metrics, view lifecycle and registry, BFF input, and resource trees | [Menus](menus.md) |
| Core logic | 134 | Original string search and comparison, bounded copy, exit registration, scheduler, and game entry | [Core logic](core.md), [Application](application.md) |
| Networking | 102 | Transfer receive and timeout chain, packet processing, protocol handlers, and socket service | [Networking](networking.md) |

Five agents handled these five areas.
The shared MSVC Win32 Debug build passed on October 13, 2026.
Both `pixels_check.exe` and `recovery_check.exe` passed.
The checks cover synthetic inputs and independent recovered behavior.
The model fixture calls the actual damage-update chain, without a substitute model-total function.
The tree fixture uses recovered rotations, removal, and balancing code without an allocator mock.
The argument fixture checks the original Windows entry loop without starting a window or process.
The category fixture calls the actual native table entries and preserves 32-bit arithmetic overflow.
The network fixture checks context iteration, fallback selection, message text, and both task-rate branches.
The model initializer fixture checks all written and untouched bytes across both 48-record arrays.
The classification fixture calls the real damage chain and covers packed flags, thresholds, and unordered floating-point comparisons.
The BFF fixture covers original node initialization, partial glyph initialization, and key comparisons.
The task fixture covers atomic signal acquisition, release, and 32-bit overflow.
The clock fixture covers the original x87 integer conversion and CPU sample selection.
The font fixture covers the original default-character fallback without a replacement glyph.
The network fixture covers configuration limits and all 44 contiguous context records.
The physics input fixture calls the actual condition and damage-update chain.
Its snapshot checks cover all 104 bytes, the interrupt counter, and context mask restoration.
The thread fixture covers actual critical-section initialization, rotation, wrap, and cleanup without workers.
The font metric fixture uses the original x87 conversion and glyph lookup without a replacement renderer.
The BMP pixel fixture covers all channel values across seven formats, strides, and adjacent memory.
The network query and parser fixtures cover counter wrap and original parsing edge cases without network calls.
The model fixture covers both iterators and the original lap-state bounds.
The view fixture checks every initialized byte, adjacent guards, and the original return widths.
The feedback fixture checks the actual reset and rate clamp without running worker threads.
The protocol fixture checks packed state fields, counter wrap, and packet-count bits without a socket replacement.
The view fixture covers resource-list rotation and missing registry removal without replacement virtual methods.
The packet fixture covers every 16-bit header value, size limits, and the shared background signal.
The coefficient fixture checks all 144 metadata records and their original values with an independent content hash.
The existing physics methods now read and write the actual relocated coefficient table.
The copy fixture covers four byte alignments, lengths and terminators through 64, zero padding, and adjacent guards.
The vertical font fixture covers signed maxima, full-width default metrics, character fallback, and unsigned byte conversion.
The transfer fixture covers real fragment receive, buffered flush, completion, cancellation, progress, rewind, and latency without replacement sockets.
The profile dependency fixture checks exact category and pit-lane metadata and initial state without native profile calls.
The string fixture covers byte alignments, overlapping patterns, high bytes, empty patterns, and all 256 character values.
The font draw objects match all 443 original instruction bytes except ten checked call relocations.
The focused executables contain no original game DLL imports.
The runtime bindings passed a link-only check against local DLL exports.
That executable did not run. See [Runtime bindings](runtime.md).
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
The Windows procedure at `0x005F54D0` and socket sender at `0x005C5770` also received boundary recovery.
The initial export counts exclude these additions.
No original game executable ran.

## Next recovery work

Recover the remaining profile, filesystem, allocator, and parser dependencies of the series and car loader.
Recover wave creation and the remaining font, view, and resource integration.
Recover later writes and configuration for the model record arrays.
Recover native profile parsing, pit-lane index writers, and later coefficient writes.
Recover native locale helpers, protocol packet dependencies, adapter discovery, and remaining network session state.
Recover the renderer interfaces, contexts, textures, and geometry.
Recover original exit-array heap and lock dependencies and remaining subsystem initialization.
Recover and compile the runtime library and dedicated server from their static exports.

The game loop, full menus, full physics, graphics integration, and network sessions remain incomplete.
The final executable also requires recovered data layouts, imports, resources, and module interfaces.
