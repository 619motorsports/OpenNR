#include "rts_profile_selector.h"
#include <intrin.h>

namespace nr::physics {
namespace {
#pragma pack(push, 1)
struct ClassifierWord { volatile std::uint16_t value; };
#pragma pack(pop)
static_assert(sizeof(ClassifierWord) == 2 && alignof(ClassifierWord) == 1);
}
// RTS 10019E2B: classification output occupies the original input slot's high word.
std::int32_t __cdecl rts_isctype(std::int32_t, std::int32_t) {
    using U = std::uint32_t;
    auto* const home = static_cast<volatile U*>(_AddressOfReturnAddress()) + 1;
    const U input = home[0];
    if (input + 1u <= 256u) {
        const U table = *reinterpret_cast<const volatile U*>(&rts_profile_character_pointer_1002c630);
        const U flags = reinterpret_cast<ClassifierWord*>(table + input * 2u)->value;
        const U mask = home[1];
        return static_cast<std::int32_t>(flags & mask);
    }
    const U table = *reinterpret_cast<const volatile U*>(&rts_profile_character_pointer_1002c630);
    const U high = (input >> 8u) & 0xffu;
    const auto flags = *reinterpret_cast<const volatile std::uint8_t*>(table + high * 2u + 1u);
    // Initial scratch bytes are outside the counted input contract.
    char input_bytes[4]{};
    auto* const bytes = reinterpret_cast<volatile std::uint8_t*>(input_bytes);
    std::int32_t count;
    if ((flags & 0x80u) != 0) {
        bytes[2] = bytes[2] & 0u;
        bytes[0] = static_cast<std::uint8_t>(high);
        bytes[1] = static_cast<std::uint8_t>(input);
        count = 2;
    } else {
        bytes[1] = bytes[1] & 0u;
        bytes[0] = static_cast<std::uint8_t>(input);
        count = 1;
    }
    const U output_address = reinterpret_cast<U>(home) + 2u;
    const auto status = rts_crtGetStringTypeA(1, input_bytes, count,
        reinterpret_cast<std::uint16_t*>(output_address), 0, 0, 1);
    if (status == 0)
        return 0;
    const U classification = reinterpret_cast<ClassifierWord*>(output_address)->value;
    const U mask = home[1];
    return static_cast<std::int32_t>(classification & mask);
}
}
