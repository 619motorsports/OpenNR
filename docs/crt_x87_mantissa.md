# CRT x87 mantissa helpers

`x87 ST0` is the floating-point return register in this 32-bit build.

A mantissa is the scaled fraction in a floating-point value. A normalized mantissa has an absolute value of at least 0.5 and less than 1.0.

`crt_x87_set_exponent_006cd59d` at `0x006CD59D` replaces the exponent bits in a `double`. It keeps the sign and fraction bits and returns the value in `ST0`. The C++ code uses unsigned 32-bit arithmetic to preserve the wrap in the stock `ADD` and `SHL` operations.

The x87 `ST0` register is the top entry in the x87 floating-point stack. `crt_x87_decompose_006cd684` at `0x006CD684` returns a normalized mantissa in `ST0`. It writes the exponent through its second argument.

If the x87 comparison completes, the routine returns positive zero and exponent zero for zero or NaN input. For a normal value or infinity, it keeps the sign and fraction, sets the exponent field to `0x3FE`, and returns the input exponent field minus `0x3FE`.

A subnormal value has a zero exponent field and a nonzero fraction. The routine shifts its fraction until bit 52 is set. It clears that bit, keeps the sign, and starts the exponent at `-1021`, then decrements it once per shift. The C++ code keeps both x87 comparisons and uses integer operations for the bit changes.

The isolated Win32 Release check passed for both helpers and for zero, negative zero, normal values, positive and negative subnormal values, infinity, and a quiet NaN. The stock game was not run.

Evidence for `crt_x87_set_exponent_006cd59d` is in `.local/core/crt-x87-set-exponent-006cd59d-evidence.txt`. Evidence for `crt_x87_decompose_006cd684` is in `.local/core/x87-decompose-006cd684-evidence.txt`.
