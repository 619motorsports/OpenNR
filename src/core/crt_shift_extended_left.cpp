#include "crt_float_producer.h"

namespace nr2003::core {

#pragma optimize("", off)
// NR2003.exe 006D85C5..006D85F2, 46 bytes. Read the high word after the low store.
__declspec(noinline) std::uint32_t __cdecl crt_shift_extended_left_006d85c5(std::uint32_t* volatile value_home) {
    auto* value = static_cast<volatile std::uint32_t*>(value_home);
    const auto low = value[0];
    const auto middle = value[1];
    value[0] = low << 1;
    const auto shifted_middle = (middle << 1) | (low >> 31);
    const auto high = value[2];
    value[1] = shifted_middle;
    value[2] = (high << 1) | (middle >> 31);
    return reinterpret_cast<std::uint32_t>(value);
}
#pragma optimize("", on)

}
