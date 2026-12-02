#pragma once

namespace nr2003::network {
// Main 006C522A: x87 stack-register entry (_CIfmod); ST(1) = dividend, ST(0) = divisor.
void __cdecl model_render_binary_math_006c522a();
}

namespace nr2003::server {
long double __cdecl crt_remainder_006c4d3a(long double value, long double divisor);
}
