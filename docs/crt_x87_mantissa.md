# CRT x87 mantissa helper

`x87 ST0` is the floating-point return register in this 32-bit build.

`crt_x87_set_exponent_006cd59d` at `006CD59D` replaces the exponent bits in a `double`. It keeps the sign and fraction bits and returns the value in ST0.

The C++ code uses unsigned 32-bit arithmetic. This keeps the wrap in the stock `ADD` and `SHL` instructions. `crt_x87_decompose_006cd684` calls the helper through assembly.

The Release object uses integer masks and shifts, then loads the result through x87. The C++ code does not model the status effects from the stock input load and store. No runtime check was run.

Static instruction evidence is in `.local/core/crt-x87-set-exponent-006cd59d-evidence.txt`. The Release object is `build/nr2003_recovered.dir/Release/crt_x87_mantissa.obj`.
