#pragma once

namespace nr2003::core {
// Internal entries use the original x87 stack, EDX descriptor, and shared EBP frame.
extern "C" {
void __cdecl crt_binary_remainder_006c5234();
void __cdecl crt_binary_intrinsic_006cd7e0();
void __cdecl crt_binary_classify_006cdab7();
void __cdecl crt_binary_postdispatch_006cd8aa();
void __cdecl crt_binary_zero_006cdb54();
void __cdecl crt_binary_nan_swap_006cdb8d();
void __cdecl crt_binary_nan_pair_006cdbb7();
void __cdecl crt_binary_indefinite_006cdbf6();
void __cdecl crt_binary_pentium_remainder_006ce62c();
void __cdecl crt_binary_pentium_kernel_006ce426();
}
}

namespace nr2003::server {
long double __cdecl crt_remainder_006c4d3a(long double value, long double divisor);
}
