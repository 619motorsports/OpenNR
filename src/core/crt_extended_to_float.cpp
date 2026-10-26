#include "crt_float_backends.h"

namespace nr2003::core {

#pragma optimize("", off)
// NR2003.exe 006D6E71..006D6E86, 22 bytes. Capture the output home before the input home.
__declspec(noinline) std::uint32_t __cdecl crt_extended_to_float_006d6e71(
    const void* volatile input_home, float* volatile output_home) {
    auto* output = output_home;
    const auto* input = input_home;
    return crt_convert_extended_006d6cef(input, output, crt_single_format_00760458);
}
#pragma optimize("", on)

}
