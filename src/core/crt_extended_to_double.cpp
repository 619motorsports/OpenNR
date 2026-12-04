#include "crt_float_backends.h"

namespace nr2003::core {

#pragma optimize("", off)
// NR2003.exe 006D6E5B..006D6E70, 22 bytes. Capture the output home before the input home.
__declspec(noinline) std::uint32_t __cdecl crt_extended_to_double_006d6e5b(
    const void* volatile input_home, double* volatile output_home) {
    auto* output = output_home;
    const auto* input = input_home;
    return crt_convert_extended_006d6cef(input, output, crt_double_format_00760440);
}
#pragma optimize("", on)

}
