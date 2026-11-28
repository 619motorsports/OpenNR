#include "session_renderer_resources.h"
#include "game_session_lifecycle.h"
#include "../graphics/main_renderer.h"

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
std::uint32_t __cdecl create_session_renderer_resource_005d4000(void**);
#else
namespace nr2003::core {
#endif
namespace {
void release_resource(void* resource) {
    auto* table = *reinterpret_cast<void** volatile*>(resource);
    auto target = reinterpret_cast<void* volatile*>(table)[1];
    reinterpret_cast<void (__thiscall*)(void*)>(target)(resource);
}

using ResourceSlots = void* volatile[255];

template<std::uint32_t (__cdecl* Create)(void**)>
std::uint32_t begin_session_resources(ResourceSlots& slots) {
    for (auto& resource : slots) resource = nullptr;
    for (unsigned i = 0; i != 255; ++i) {
        if (Create(const_cast<void**>(&slots[i])) == 0) {
            // Both images repeat the failed slot instead of visiting prior slots.
            for (unsigned remaining = i; remaining != 0; --remaining) release_resource(slots[i]);
            return 0;
        }
    }
    return 1;
}

void end_session_resources(ResourceSlots& slots) {
    for (auto& slot : slots) {
        if (auto* const resource = slot) release_resource(resource);
        slot = nullptr;
    }
}

#if defined(NR2003_SERVER_FOREGROUND)
ResourceSlots& server_resource_slots() {
    return *reinterpret_cast<ResourceSlots*>(server_zero_state_00760000 + (0x00d69238 - 0x00760000));
}
#endif
}

#if defined(NR2003_SERVER_FOREGROUND)
// Server 00582C80..00582CD5 and 00582CE0..00582D03.
std::uint32_t __cdecl begin_session_resources_00582c80() {
    return begin_session_resources<create_session_renderer_resource_005d4000>(server_resource_slots());
}

void __cdecl end_session_resources_00582ce0() {
    end_session_resources(server_resource_slots());
}
#else
// Main 00583170..005831C5 and 005831D0..005831F3.
std::uint32_t __cdecl begin_session_resources_00583170() {
    return begin_session_resources<menus::create_session_renderer_resource_005d44f0>(
        session_renderer_resources_00d6a1c8);
}

void __cdecl end_session_resources_005831d0() {
    end_session_resources(session_renderer_resources_00d6a1c8);
}
#endif
}
