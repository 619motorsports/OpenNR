#include "../platform/ptr32.h"
#include "crt_float_backends.h"

namespace nr2003::core {

#pragma optimize("", off)
// NR2003.exe 006D6C20..006D6C3A, 27 bytes. Copy forward through overlapping words.
__declspec(noinline) std::uint32_t __cdecl crt_copy_mantissa_006d6c20(
    std::uint32_t* volatile destination_home, const std::uint32_t* volatile source_home) {
    auto source = nr::platform::ptr_to_u32(source_home);
    auto destination = nr::platform::ptr_to_u32(destination_home);
    for (unsigned index = 0; index != 3; ++index) {
        const auto word = *reinterpret_cast<const volatile std::uint32_t*>(source);
        *reinterpret_cast<volatile std::uint32_t*>(destination) = word;
        source += 4;
        destination += 4;
    }
    return source;
}
#pragma optimize("", on)

}
