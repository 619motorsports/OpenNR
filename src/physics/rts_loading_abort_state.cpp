#include "rts_loading_registry.h"
#include "rts_persistent_fields.h"

namespace nr::physics {
using namespace persistent_detail;

// RTS 1002FD8C..1002FDD3: head, sixteen callback words, then signed count.
alignas(4) std::uint8_t rts_loading_abort_state_1002fd8c[72]{};

void __cdecl abort_push_10002cc0(std::uint32_t callback) {
    const auto count = word(rts_loading_abort_state_1002fd8c, 68);
    if (static_cast<std::int32_t>(count) < 16) {
        word(rts_loading_abort_state_1002fd8c, 4u + count * 4u) = callback;
        word(rts_loading_abort_state_1002fd8c, 68) = count + 1u;
    }
}
void __cdecl abort_pop_10002ce0(std::uint32_t callback) {
    const auto count = word(rts_loading_abort_state_1002fd8c, 68);
    if (word(rts_loading_abort_state_1002fd8c, count * 4u) == callback) {
        const auto current = word(rts_loading_abort_state_1002fd8c, 68);
        word(rts_loading_abort_state_1002fd8c, 68) = current - 1u;
    }
}
void __cdecl abort_run_10002d00() {
    auto index = word(rts_loading_abort_state_1002fd8c, 68) - 1u;
    while (static_cast<std::int32_t>(index) >= 0) {
        using Callback = void (__cdecl*)();
        const auto target = word(rts_loading_abort_state_1002fd8c, 4u + index * 4u);
        reinterpret_cast<Callback>(target)();
        --index;
    }
    word(rts_loading_abort_state_1002fd8c, 68) = 0;
}
}
