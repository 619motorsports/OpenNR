# CRT float adjustment

The routine at `006CBD11` returns one when its input is greater than or equal to zero. It returns zero for negative values and NaN.

The stock code compares the input with zero. Its branch sends negative and unordered comparisons to zero. It returns one otherwise.

The C++ replacement uses `*value >= 0.0`. The Release object uses `COMISD` and `SETAE` for this comparison. It is not byte-identical to stock and uses SSE instead of x87.

The existing check source covers positive zero, negative zero, positive one, negative one, both infinities, and quiet NaN. The check was not run. Floating-point status effects and full linking and runtime behavior remain unverified.

Evidence: `.local/core/crt-float-adjust-006cbd11-evidence.txt`.
