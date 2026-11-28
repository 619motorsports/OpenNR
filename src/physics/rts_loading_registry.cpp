#include "rts_loading_registry.h"
#include "rts_persistent_fields.h"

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
