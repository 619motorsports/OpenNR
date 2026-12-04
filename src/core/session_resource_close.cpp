#include "session_resource_close.h"
#include "game_session_lifecycle.h"

namespace nr2003::core {
// Main 00463D00..00463D2B clears the file word on both status routes.
std::uint32_t __cdecl close_session_profile_file_00463d00() {
    auto* file = session_profile_file_008b5a10;
    const auto result = file == nullptr || file_close_005cfd08(file) != 0;
    session_profile_file_008b5a10 = nullptr;
    return result;
}

// Main 00463B40..00463B68 resamples the object after the file callback.
void __cdecl close_session_profile_resource_00463b40() {
    if (session_profile_resource_008b5908 == nullptr) return;
    close_session_profile_file_00463d00();
    auto* object = session_profile_resource_008b5908;
    if (object != nullptr) {
        auto* table = *static_cast<void** volatile*>(object);
        reinterpret_cast<void(__thiscall*)(void*, std::uint32_t)>(table[0])(object, 1);
    }
    session_profile_resource_008b5908 = nullptr;
}

// Main 004C1590..004C15AB uses the captured object and vtable slot four.
void __cdecl close_session_shared_resource_004c1590() {
    auto* object = session_shared_resource_008d1220;
    if (object == nullptr) return;
    auto* table = *static_cast<void** volatile*>(object);
    reinterpret_cast<void(__thiscall*)(void*, std::uint32_t)>(table[1])(object, 1);
    session_shared_resource_008d1220 = nullptr;
}
}
