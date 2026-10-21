#include "session_renderer_resources.h"
#include "game_session_lifecycle.h"
#include "../graphics/main_renderer.h"

namespace nr2003::core {
namespace {
void release_resource(void* resource) {
    auto* table = *reinterpret_cast<void** volatile*>(resource);
    auto target = reinterpret_cast<void* volatile*>(table)[1];
    reinterpret_cast<void (__thiscall*)(void*)>(target)(resource);
}
}

// Main 00583170..005831C5.
std::uint32_t __cdecl begin_session_resources_00583170() {
    for (auto& resource : session_renderer_resources_00d6a1c8) resource = nullptr;
    for (unsigned i = 0; i != 255; ++i) {
        if (menus::create_session_renderer_resource_005d44f0(
                const_cast<void**>(&session_renderer_resources_00d6a1c8[i])) == 0) {
            // Native cleanup repeats the failed slot instead of visiting prior slots.
            for (unsigned remaining = i; remaining != 0; --remaining)
                release_resource(session_renderer_resources_00d6a1c8[i]);
            return 0;
        }
    }
    return 1;
}

// Main 005831D0..005831F3.
void __cdecl end_session_resources_005831d0() {
    for (auto& slot : session_renderer_resources_00d6a1c8) {
        void* const resource = slot;
        if (resource != nullptr) release_resource(resource);
        slot = nullptr;
    }
}
}
