#include "communication.h"

#include <cstring>

namespace nr2003::network {

std::int32_t __cdecl communication_query_005c3220() {
    if (contexts_initialized_00f45ed8 == 0) return 0;
    auto* context = primary_context_005c2d50();
    if (context == nullptr || context_state_005c2d40(context) != 2) return 0;
    std::uint32_t baseline;
    std::uint32_t adjustment;
    std::memcpy(&baseline, context + 0x1D, 4);
    const auto current = count16_005cebe0(static_cast<std::uint32_t>(interrupt_count_005f7cd0()));
    const auto elapsed = difference16_005cebc0(current, baseline);
    const auto elapsed_with_byte = static_cast<std::uint32_t>(elapsed) +
        static_cast<const volatile std::uint8_t*>(context)[0x22];
    std::memcpy(&adjustment, context + 0x19, 4);
    const auto target = count16_005cebe0(elapsed_with_byte + adjustment);
    const auto next_background = count10_005cebb0(static_cast<std::uint32_t>(background_count_005f7cb0()) + 1);
    return difference10_005ceb90(next_background, target);
}

}
