# CRT x87 control word

The x87 control word is a 16-bit CPU setting for floating-point operations.

`crt_x87_control_006cd762` at `0x006CD762` returns the old control word as a signed 32-bit value. It then updates the word with `(old & ~mask) | (bits & mask)`. The C++ code uses `FSTCW` to read the old word and `FLDCW` to write the new word.

The isolated Win32 Release harness passed. The full `recovery_check` target did not link because it has 969 unresolved references. The stock game was not run.

Static and object evidence is in `.local/core/x87-control-word-006cd762-evidence.txt`.
