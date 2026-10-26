#include "communication.h"

#include <cstring>

namespace nr2003::network {

// Main 005C2D50..005C2D5E. Test the complete unaligned state word.
#pragma runtime_checks("", off)
#pragma optimize("gt", on)
__declspec(noinline) std::uint8_t* __cdecl primary_context_005c2d50() {
    const auto state = *reinterpret_cast<const volatile std::uint32_t*>(socket_context_storage_00f0d698[0] + 1);
    return state != 0 ? socket_context_storage_00f0d698[0] : nullptr;
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)

std::int32_t __cdecl context_state_005c2d40(const std::uint8_t* context) {
    std::int32_t state;
    std::memcpy(&state, context + 1, 4);
    return state;
}

std::int32_t __cdecl background_count_005f7cb0() {
    return core::task_signals_007559b8.counter_bc;
}

std::uint32_t __cdecl count16_005cebe0(std::uint32_t value) {
    return value & 0xFFFF;
}

std::uint32_t __cdecl count10_005cebb0(std::uint32_t value) {
    return value & 0x3FF;
}

std::int32_t __cdecl difference16_005cebc0(std::uint32_t first, std::uint32_t second) {
    const auto difference = first - second;
    return static_cast<std::int32_t>(difference & 0x8000 ? difference | 0xFFFF0000 : difference & 0xFFFF);
}

std::int32_t __cdecl difference10_005ceb90(std::uint32_t first, std::uint32_t second) {
    const auto difference = first - second;
    return static_cast<std::int32_t>(difference & 0x200 ? difference | 0xFFFFFC00 : difference & 0x3FF);
}

}
