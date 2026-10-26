#include "background_state_acquire.h"
#include "menus/view_object_initialize.h"
#include <cstdint>
#include <intrin.h>

namespace nr2003::core {
// Main 0059B690..0059B6CD, 62 bytes. Leave both trailing snapshot words untouched.
__declspec(noinline) BackgroundStateServicePrefix* __thiscall BackgroundStateAcquireView::initialize_0059b690() {
    auto* bytes = reinterpret_cast<volatile std::uint8_t*>(this);
    bytes[0] = 0;
    bytes[1] = 0;
    bytes[2] = 0;
    auto* words = reinterpret_cast<volatile std::uint32_t*>(bytes + 3);
    for (unsigned index = 0; index != 8; ++index) words[index] = 0;
    words[5] = reinterpret_cast<std::uint32_t>(this) + 0x13u;
    for (unsigned index = 8; index != 13; ++index) words[index] = 0;
    words[10] = reinterpret_cast<std::uint32_t>(this) + 0x27u;
    return reinterpret_cast<BackgroundStateServicePrefix*>(this);
}

// Main 0059B7A0..0059B7D9, 58 bytes. Publish only the genuine initializer's result.
__declspec(noinline) BackgroundStateServicePrefix* __cdecl acquire_background_state_service_0059b7a0() {
    auto* slot = reinterpret_cast<BackgroundStateServicePrefix* volatile*>(background_state_service_00daceb0);
    auto* cached = *slot;
    if (cached) return cached;
    void* volatile allocation = nullptr;
    const auto status = menus::mem_allocate_005cfce4(const_cast<void**>(&allocation), 0x3F);
    if (status != 0) {
        auto* allocated = allocation;
        if (allocated) {
            auto* initialized = static_cast<BackgroundStateAcquireView*>(allocated)->initialize_0059b690();
            *slot = initialized;
            return initialized;
        }
    }
    *slot = nullptr;
    return nullptr;
}

// Main 0059BD50..0059BD59, 10 bytes. Read the original pointer home before publication.
__declspec(noinline) void __thiscall BackgroundStateAcquireView::set_snapshot_0059bd50(void*) {
    const auto* home = static_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    const auto snapshot = home[0];
    *reinterpret_cast<volatile std::uint32_t*>(reinterpret_cast<std::uint8_t*>(this) + 0x37) = snapshot;
}
}
