# Windows application recovery

The source recovers the Windows entry body at `NR2003.exe` address `0x005F5180`.
It also recovers the window procedure and eight related state, launch, and screensaver methods.
The source does not provide a replacement game loop.
The entry calls the recovered game body at `0x0043E5A0`, whose full startup dependencies remain incomplete.
The original call passes through the jump thunk at `0x005F5600`.

The executable SHA-256 is `abe08ca80b2eb94e571a2e5228a5f16cf226c140a5fbca0e9a893e6a2d43a6f2`.
LLVM instruction listings and local Ghidra exports supply the evidence.
The entry uses `stdcall` and removes four arguments from the stack at its return.
The source preserves the first and fourth arguments and the original Windows API calls.

## Entry and state

| Address | Source behavior |
| --- | --- |
| `0x005F50B0` | Returns the window handle at `0x00F6E8C8`. |
| `0x005F50C0` | Returns the instance at `0x00F6E8CC`. |
| `0x005F50D0` | Returns the show mode at `0x00755504`. |
| `0x005F5110` | Checks the first launch-path byte at `0x00F6E8D0`. |
| `0x005F5120` | Copies the launch path and arguments, with the original termination bytes. |
| `0x005F5180` | Registers the class, creates the window, starts the runtime, and calls the game body. |
| `0x005F5390` | Starts a requested process or uses `ShellExecuteA`, with the original error text. |
| `0x005F5470` | Records and disables an active screensaver. |
| `0x005F54B0` | Restores the screensaver after the entry path. |
| `0x005F54D0` | Handles window creation, painting, destruction, and system commands. |

`ApplicationState` preserves the span from `0x00F6E8C8` through `0x00F6EAE3`.
Its storage starts at zero, as the original zero-filled data section does.
The show mode starts at one, as the original file data at offset `0x00355504` does.
Compile-time assertions check the state offsets.
The path setter writes its terminator at `0x00F6E9D4`.
The argument setter writes its terminator at `0x00F6EADC`, after its 260-byte array.
The source retains this extra byte explicitly.

The window class is `PapyWin` and its initial title is `Papyrus Window`.
The entry creates a 640-by-480 window with styles `0x86000000` and `0x40000`.
It returns `0xFF` for a class-registration failure and `0xFE` for a window-creation failure.
It preserves the original cleanup and launch order.
The process method retains the original handle lifetime behavior.
The source does not add handle cleanup or change the original settings operations.

## Command-line loop

`command_line.cpp` extracts the original loop at `0x005F5277` through `0x005F52E8`.
This extraction is part of the entry body, not another original function.
The original loop accepts at most 128 arguments and 4095 output bytes.
It does not append a null argument pointer after the argument array.
It treats signed input bytes less than or equal to 32 as separators.
Inside quotes, it replaces these bytes with a space.
It retains empty quoted arguments and accepts an unfinished quote.
Backslashes have no special escape behavior.
The source does not use the Windows standard argument parser.

The focused check covers quoted control bytes, empty arguments, unfinished quotes, signed bytes, and both limits.
Only this independent loop ran during verification.
The Windows entry, settings methods, and process methods did not run.

## Remaining dependencies

The game body now matches all 984 original bytes and 91 relocated targets in its primary Debug object.
Its full subsystem and game-loop dependencies remain incomplete.
It also needs runtime imports at `0x006C3938` and `0x006C3932`.
The source declares these real dependencies without replacement bodies.
The window procedure boundary is now in the Ghidra project.
Its instruction and decompiler reports remain in `.local/application`.
A compiled archive does not prove that the complete application can link or run.

The launch-error caller now uses the recovered formatter at `0x006C4F81` instead of host `sprintf`.
The original call references are at `0x005F53FF` and `0x005F544B`.
The focused fixture checks the error text with a literal sample path, without a process launch or message box.
This caller update adds no recovered-body count.
