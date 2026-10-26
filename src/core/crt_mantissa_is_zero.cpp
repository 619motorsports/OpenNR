#include "crt_float_backends.h"

namespace nr2003::core {

#pragma optimize("", off)
// NR2003.exe 006D6C47..006D6C61, 27 bytes. Stop after the first nonzero word.
__declspec(noinline) std::uint32_t __cdecl crt_mantissa_is_zero_006d6c47(const std::uint32_t* volatile source_home) {
    auto* source = static_cast<const volatile std::uint32_t*>(source_home);
    for (unsigned index = 0; index != 3; ++index) {
        if (source[index] != 0) return 0;
    }
    return 1;
}
#pragma optimize("", on)

}
