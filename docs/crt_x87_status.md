# CRT x87 status

The x87 status word reports floating-point status flags.

`crt_x87_control_006cd762` at `0x006CD762` returns the old control word as a signed 32-bit value. It then applies `(old & ~mask) | (bits & mask)`. The C++ code uses `FSTCW` to read the word and `FLDCW` to write the new word.

`crt_x87_status_006cd745` at `0x006CD745` reads the status word with `FSTSW` and returns its signed 16-bit value. `crt_x87_clear_status_006cd753` at `0x006CD753` reads the word with `FNSTSW`, clears the x87 status with `FNCLEX`, then returns the saved value.

The isolated Win32 Release harness passed its control-word and status checks. The full `recovery_check` target did not link because it has 969 unresolved references. The stock game was not run.

Evidence is in `.local/core/x87-control-word-006cd762-evidence.txt` and `.local/core/x87-status-006cd745-006cd753-evidence.txt`.
