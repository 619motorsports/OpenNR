#include "track_graphics_profile_lifetime.h"
#include "crt_startup.h"
#include "physics/coefficient_loader.h"

namespace nr2003::core {
namespace {
std::uint32_t initialize_profile(std::uint8_t* profile) {
    *reinterpret_cast<void** volatile*>(profile) = nr::physics::float_profile_table_006ed6e8;
    *reinterpret_cast<volatile std::uint32_t*>(profile + 8) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(profile + 12) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(profile + 16) = 0;
    *reinterpret_cast<volatile std::uint8_t*>(profile + 28) = 0;
    *reinterpret_cast<volatile std::uint8_t*>(profile + 29) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(profile + 30) = 0;
    return 0;
}
}

// Main 00572AE0 and 00572B40, 43 bytes each.
std::uint32_t __cdecl initialize_track_shadow_profile_00572ae0() { return initialize_profile(track_shadow_profile_00c71f58); }
std::uint32_t __cdecl initialize_track_light_profile_00572b40() { return initialize_profile(track_light_profile_00c71f98); }

// Keep the native exit argument packets and destructor tail frames.
__declspec(naked) std::int32_t __cdecl start_track_shadow_profile_00572ad0() {
    __asm { call initialize_track_shadow_profile_00572ae0
            jmp register_track_shadow_profile_exit_00572b10 }
}
__declspec(naked) std::int32_t __cdecl register_track_shadow_profile_exit_00572b10() {
    __asm { push offset destroy_track_shadow_profile_00572b20
            call register_exit_006c4f40
            pop ecx
            ret }
}
__declspec(naked) void __cdecl destroy_track_shadow_profile_00572b20() {
    __asm { mov ecx, offset track_shadow_profile_00c71f58
            jmp SeriesProfileValue::destroy_005cfcd2 }
}
__declspec(naked) std::int32_t __cdecl start_track_light_profile_00572b30() {
    __asm { call initialize_track_light_profile_00572b40
            jmp register_track_light_profile_exit_00572b70 }
}
__declspec(naked) std::int32_t __cdecl register_track_light_profile_exit_00572b70() {
    __asm { push offset destroy_track_light_profile_00572b80
            call register_exit_006c4f40
            pop ecx
            ret }
}
__declspec(naked) void __cdecl destroy_track_light_profile_00572b80() {
    __asm { mov ecx, offset track_light_profile_00c71f98
            jmp SeriesProfileValue::destroy_005cfcd2 }
}
}
