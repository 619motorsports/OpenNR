#include "crt_math_startup.h"
#include <intrin.h>

namespace nr2003::core {

#pragma optimize("", off)
// NR2003.exe 006D6964..006D6979, 22 bytes. Read the mask home before the value home.
__declspec(noinline) std::uint32_t __cdecl crt_control_fp_006d6964(std::uint32_t, std::uint32_t) {
    auto* homes = static_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    const auto mask = homes[1] & 0xFFF7FFFFu;
    const auto value = homes[0];
    return crt_control_x87_006d692f(value, mask);
}
#pragma optimize("", on)

}
