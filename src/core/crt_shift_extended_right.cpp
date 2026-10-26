#include "crt_float_producer.h"

namespace nr2003::core {

#pragma optimize("", off)
// NR2003.exe 006D85F3..006D861F, 45 bytes. Publish the middle word before reading the low word.
__declspec(noinline) std::uint32_t __cdecl crt_shift_extended_right_006d85f3(std::uint32_t* volatile value_home) {
    auto* value = static_cast<volatile std::uint32_t*>(value_home);
    const auto high = value[2];
    const auto middle = value[1];
    value[1] = (middle >> 1) | (high << 31);
    const auto low = value[0];
    value[2] = high >> 1;
    value[0] = (low >> 1) | (middle << 31);
    return reinterpret_cast<std::uint32_t>(value);
}
#pragma optimize("", on)

}
