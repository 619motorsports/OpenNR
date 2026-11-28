#pragma once
#include "background_state_release.h"
#include <cstdint>
namespace nr2003::core {
struct BackgroundStateAcquireView {
    BackgroundStateServicePrefix* __thiscall initialize_0059b690();
    void __thiscall set_snapshot_0059bd50(void*);

    // Main 0059B690 / Server 0059B1A0. Leave the two snapshot words alone.
    static BackgroundStateServicePrefix* initialize_layout(void* storage) {
#pragma pack(push, 1)
        struct Layout {
            std::uint8_t flags[3];
            std::uint32_t words[13];
        };
#pragma pack(pop)
        static_assert(sizeof(Layout) == 0x37);
        auto* const layout = static_cast<volatile Layout*>(storage);
        layout->flags[0] = 0;
        layout->flags[1] = 0;
        layout->flags[2] = 0;
        for (unsigned i = 0; i != 8; ++i) layout->words[i] = 0;
        layout->words[5] = reinterpret_cast<std::uintptr_t>(storage) + 0x13u;
        for (unsigned i = 8; i != 13; ++i) layout->words[i] = 0;
        layout->words[10] = reinterpret_cast<std::uintptr_t>(storage) + 0x27u;
        return static_cast<BackgroundStateServicePrefix*>(storage);
    }
};
BackgroundStateServicePrefix* __cdecl acquire_background_state_service_0059b7a0();
}

namespace nr2003::server {
core::BackgroundStateServicePrefix* __cdecl acquire_background_state_service_0059b2b0();
}
