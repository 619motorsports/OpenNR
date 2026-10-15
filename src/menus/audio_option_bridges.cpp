#include "audio_startup.h"
#include "../core/task_clock_math.h"

namespace nr2003::menus {

std::int32_t __cdecl apply_audio_device_00557210(std::int32_t value) {
    return set_audio_requested_mode_004ef760(value == 1 || value == 2 || value == 3 ? value : 0);
}

std::int32_t __cdecl apply_audio_mode_00557270(std::int32_t value) {
    return set_audio_channel_mode_004efd10(value == 1 || value == 2 ? value : 0);
}

std::int32_t __cdecl configure_audio_channels_005572c0(std::int32_t voices) {
    using nr2003::core::ftol_006c5018;
    std::int32_t extra;
    __asm {
        fild voices
        fmul dword ptr [audio_extra_voice_scale_006f4a2c]
        call ftol_006c5018
        mov extra, eax
    }
    reset_audio_channel_capacity_004efc60(static_cast<std::int32_t>(
        static_cast<std::uint32_t>(extra) + static_cast<std::uint32_t>(voices) + 4));
    register_audio_channel_004ef940(static_cast<std::int32_t>(static_cast<std::uint32_t>(voices) - 1), 1, 12, 2);
    audio_channel_handle_00c01504 = register_audio_channel_004ef940(1, 0, 54, 48);
    audio_channel_handle_00c01508 = register_audio_channel_004ef940(extra, 1, 12, 2);
    return register_audio_special_channel_004ef9e0(4, 1, 12, 2);
}

// Keep the native raw argument moves and tail-call boundaries.
__declspec(naked) void __cdecl apply_audio_volume_00557340(float) {
    __asm {
        mov eax, [esp + 4]
        mov [esp + 4], eax
        jmp set_audio_volume_bridge_006c4aa0
    }
}
__declspec(naked) void __cdecl set_audio_volume_bridge_006c4aa0(float) {
    __asm {
        mov eax, [esp + 4]
        mov [esp + 4], eax
        jmp set_audio_volume_004f37c0
    }
}
__declspec(naked) void __cdecl apply_audio_flag_004531f0(std::uint32_t) {
    __asm {
        mov eax, [esp + 4]
        mov [esp + 4], eax
        jmp set_audio_flag_004548d0
    }
}
__declspec(naked) void __cdecl apply_audio_flag_00453200(std::uint32_t) {
    __asm {
        mov eax, [esp + 4]
        mov [esp + 4], eax
        jmp set_audio_flag_004548e0
    }
}

}
