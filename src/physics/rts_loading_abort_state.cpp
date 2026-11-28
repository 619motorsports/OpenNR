#include "rts_loading_registry.h"
#include "rts_persistent_fields.h"
#include <intrin.h>

namespace nr::physics {
using namespace persistent_detail;

// The unsized anchor has no local owner. word() adds 32-bit integer addresses.

// RTS 10002CC0..10002CDB: signed upper guard, with no lower bound.
__declspec(noinline) void __cdecl abort_push_10002cc0(std::uint32_t) {
    const auto count = word(rts_loading_abort_state_1002fd8c, 68);
    if (static_cast<std::int32_t>(count) < 16) {
        const auto* homes = static_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
        const auto callback = homes[0];
        word(rts_loading_abort_state_1002fd8c, 4u + count * 4u) = callback;
        word(rts_loading_abort_state_1002fd8c, 68) = count + 1u;
    }
}

// RTS 10002CE0..10002CFA: count zero compares the loading-head word.
__declspec(noinline) void __cdecl abort_pop_10002ce0(std::uint32_t) {
    const auto count = word(rts_loading_abort_state_1002fd8c, 68);
    const auto top = word(rts_loading_abort_state_1002fd8c, count * 4u);
    const auto* homes = static_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    const auto callback = homes[0];
    if (top == callback) {
        const auto current = word(rts_loading_abort_state_1002fd8c, 68);
        word(rts_loading_abort_state_1002fd8c, 68) = current - 1u;
    }
}

// RTS 10002D00..10002D22: callbacks use fresh targets and the captured loop index.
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
