# Core game logic

`src/core` contains the C++ source for `NR2003.exe` and `server.exe` startup, game state, model services, telemetry, and C runtime (CRT) support.
Both executables compile and link in Win32 Release with zero unresolved externals and all 287 named exports.
Full runtime compatibility remains untested.
See [component status](components.md) for component-level build boundaries.

## Windows application entry

Main recovers the Windows entry body at `0x005F5180`, the window procedure at `0x005F54D0`, and the game entry body at `0x0043E5A0`.
The original entry uses the `stdcall` calling convention, registers window class `PapyWin`, and creates a 640-by-480 window titled `Papyrus Window`.
`ApplicationState` preserves the storage span from `0x00F6E8C8` through `0x00F6EAE3`, including the show mode at `0x00755504`.
`command_line.cpp` implements the original argument loop from `0x005F5277` through `0x005F52E8`, which accepts up to 128 arguments and 4,095 output bytes.

| Address | Behavior |
| --- | --- |
| `0x005F50B0` | Returns the window handle at `0x00F6E8C8`. |
| `0x005F50C0` | Returns the instance handle at `0x00F6E8CC`. |
| `0x005F50D0` | Returns the show mode at `0x00755504`. |
| `0x005F5110` | Reads the first launch-path byte at `0x00F6E8D0`. |
| `0x005F5120` | Copies the launch path and arguments with original null terminators. |
| `0x005F5180` | Registers the window class, creates the window, starts the runtime, and calls `0x0043E5A0`. |
| `0x005F5390` | Starts a requested process or calls `ShellExecuteA` with the recovered formatter at `0x006C4F81`. |
| `0x005F5470` | Records and disables an active screensaver. |
| `0x005F54B0` | Restores the screensaver after shutdown. |
| `0x005F54D0` | Handles window creation, painting, destruction, and system commands. |

Server uses its own process entry at `0x006C6110` and `WinMain` at `0x005F4C90`.
Server window lifecycle source covers the resource manager (`0x006125D0`, `0x006125E0`) and image load and release (`0x0060E1C0`, `0x0060E310`).
It also covers view cleanup (`0x0060E760`), registry cleanup (`0x00611490`), and dialog teardown (`0x006039E0`).
Server also recovers the custom BMP decoders (`0x005D5130`, `0x005D5180`) and TGA decoders (`0x005D5290`, `0x005D52E0`).
Server window-mode selectors cover startup (`0x0060E130`) and runtime switching (`0x0060E8E0`).

## Model trees, pools, and embedded cars

Main and Server recover the model-tree routines, protected pools, and auxiliary model packets in C++:

- `0x00547E20` implements the model-type predicate with extended 80-bit x87 floating-point math. The x87 unit is the legacy x86 floating-point processor.
- `0x0040C1F0` initializes the protected double pool by clearing the header, reading the home slot, and linking 8-byte cells into 12-byte buckets.
- `0x0056EA60` compares two 16-bit fields and one 32-bit float with x87 instructions. It returns zero only when all fields match.
- `0x005A0030` and `0x005A01E0` supply `ShortModelAuxiliary` packet copies of 38 words forward to `receiver + 4`.
- Main `0x0055C420` and `0x005B0E60` receive single-model and grouped phase-four packets.
- Main `0x00557CB0` and Server `0x005577C0` share vehicle setup logic (`0x004233F0`) across 184 rows and 52 descriptors.

Embedded car tables live in read-only C++ storage at Main `0x006F3DC4` and Server `0x006F2DC4`.
Main embedded car routines cover packet enable (`0x005A1E30`), motion selection (`0x00551950`), rate scaling (`0x00554F10`), and mode selection (`0x005A1DE0`).
They also cover ratio predicates (`0x005A1E40`) and the 64-byte packet builder (`0x005A2040`).
Server supplies matching helpers (`0x00554A20` through `0x00554BD0`, `0x005A18F0`, `0x005A1950`, `0x005A1A10`, `0x005A1B50`, and `0x005A1D60`).

## Telemetry and race state

Main (`0x0055C830`, `0x005743F0`) and Server (`0x0055C340`, `0x00573F00`) publish race and driver telemetry records `0x80` through `0x86` through Win32 memory-mapped views.
Lap publication uses Main `0x0053C440` and Server `0x0053BF50` for record `0x88`.
Main `0x0053AB70` sends the 32-byte `SessionInfo` record `0x87`, and `0x0053ADD0` sends the `0x4B4`-byte `Standings` record `0x89` through converter `0x0053AFE0`.

Core game-state tables cover all 111 task update callbacks in both Main and Server.
Main and Server include C++ startup tables and state handlers for race, limp, pacing, and garage states.
They also cover pit entry, pit stall entry and exit, pit exit, pace car, and race ranking.
Main audio flag setters (`0x004548D0`, `0x004548E0`), flag bridges (`0x004531F0`, `0x00453200`), and the bounded volume setter (`0x004F37C0`) are in C++.

## C runtime and math helpers

`src/core` recovers the Main and Server CRT startup, termination, memory, heap, multibyte, and x87 support routines in C++:

- Float and text helpers: `0x006CBD11` returns one for inputs greater than or equal to zero and zero for negative values or NaN. `0x006CC06A` shifts a NUL-terminated string by `offset` bytes using `0x006CBB00` and `0x006C5390`.
- Heap size helper: `0x006CC3BE` reports allocation size across heap modes 2 and 3 and the Windows `HeapSize` fallback. Both small-heap paths hold lock 9 in `__finally`.
- Multibyte support: `0x006D61C8` maps code pages 932, 936, 949, and 950 to Windows locale identifiers. `0x006D617E` resolves code pages `-2`, `-3`, and `-4`. `0x006D61FB` resets the 257-byte type table and multibyte fields.
- x87 mantissa helpers: `0x006CD59D` replaces the exponent bits of a `double` in `ST0`. `0x006CD684` normalizes a mantissa (the scaled fraction of a floating-point value) in `ST0` and writes the exponent.
- x87 status helpers: `0x006CD762` reads and updates the x87 control word. `0x006CD745` reads the x87 status word, and `0x006CD753` reads and clears it.

## Known limits

Static analysis and clean linking do not prove full runtime compatibility for `NR2003.exe` or `server.exe`.
Zero no-op UI screen or control bindings remain, but some UI paths stay partial.
Online session glue for `multi.win` and `flipside.win`, garage physics mutators in `carsetup.win`, and the `paint.win` subscriber callback bridge still need completion.
Original game executables never run during recovery.
