#include "rts_loading_head.h"
#include "rts_loading_registry.h"
#include "rts_persistent_fields.h"
#include <intrin.h>

// === src/physics/rts_loading_head.cpp ===
#pragma runtime_checks("", off)
#pragma optimize("gt", on)
namespace nr::physics {
// rts.dll 10001AC0..10001AC5. Return the shared loading-head word.
void** __cdecl rts_loading_info_head_10001ac0() {
    return reinterpret_cast<void**>(rts_loading_abort_state_1002fd8c);
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/physics/rts_loading_registry.cpp ===
namespace nr::physics {
using namespace persistent_detail;

// RTS 100018C0..100018E1. Capture both arguments before receiver stores.
#pragma optimize("", off)
void* __thiscall RtsLoadingRegistryEntry::construct_100018c0(
    const char* name, RtsPersistentFactory factory) {
    const auto* captured_name = name;
    const auto captured_factory = factory;
    word(this, 4) = address(captured_name);
    word(this, 8) = reinterpret_cast<std::uintptr_t>(captured_factory);
    auto* head = rts_loading_info_head_10001ac0();
    const auto previous = word(head);
    word(head) = address(this);
    word(this) = previous;
    return this;
}
#pragma optimize("", on)

// RTS 100018F0..100018F3.
const char* __thiscall RtsLoadingRegistryEntry::class_name_100018f0() {
    return reinterpret_cast<const char*>(word(this, 4));
}

// RTS 10001900..10001903.
RtsPersistentFactory __thiscall RtsLoadingRegistryEntry::factory_10001900() {
    return reinterpret_cast<RtsPersistentFactory>(word(this, 8));
}
}
#pragma optimize("", on)

// === src/physics/rts_loading_abort_state.cpp ===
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
