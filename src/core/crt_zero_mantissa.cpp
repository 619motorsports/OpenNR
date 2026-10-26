#include "crt_float_backends.h"

namespace nr2003::core {

#pragma optimize("", off)
// NR2003.exe 006D6C3B..006D6C46, 12 bytes. Keep three ordered DWORD stores.
__declspec(noinline) std::uint32_t __cdecl crt_zero_mantissa_006d6c3b(std::uint32_t* volatile destination_home) {
    auto* destination = static_cast<volatile std::uint32_t*>(destination_home);
    destination[0] = 0;
    destination[1] = 0;
    destination[2] = 0;
    return 0;
}
#pragma optimize("", on)

}
