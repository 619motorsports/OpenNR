#include "game_server_track_reset_providers.h"

namespace nr2003::core {
// NR2003.exe 005A1F80, 73 bytes.
__declspec(noinline) std::uint32_t __cdecl track_reset_mode_005a1f80(void* model) {
    auto* frame = track_reset_field<void*>(model, 0x5AE);
    auto* model_interface = nr::physics::model_interface_00538ab0();
    if (!track_reset_field<std::uint8_t>(model_interface, 0x10327)
        || !track_reset_supported_005a1fd0(model)
        || !track_reset_ratio_valid_005a1fe0(model))
        return 2;
    return track_reset_frame_mode_005a1f00(frame);
}

// NR2003.exe 005A1FD0, three bytes. The original provider always sets AL to one.
__declspec(noinline) std::uint8_t __cdecl track_reset_supported_005a1fd0(void*) { return 1; }

// NR2003.exe 005A1FE0, 82 bytes. Each status branch retains the original pending ST0.
__declspec(noinline) std::uint8_t __cdecl track_reset_ratio_valid_005a1fe0(void* model) {
    if (track_reset_field<std::int32_t>(model, 0x18F6) < 2) return 0;
    std::uint16_t status;
    __asm {
        mov ecx, model
        fld dword ptr [ecx + 01906h]
        fcomp dword ptr [nr2003::menus::audio_percent_scale_006ea4a4]
        fnstsw ax
        mov status, ax
    }
    if (status & 0x4100u) return 0;
    __asm {
        mov ecx, model
        fld dword ptr [ecx + 01902h]
        fdiv dword ptr [ecx + 01906h]
        fcom dword ptr [track_reset_literal_006f49dc]
        fnstsw ax
        mov status, ax
    }
    if (status & 0x4100u) {
        __asm fstp st(0)
        return 0;
    }
    __asm {
        fcomp dword ptr [track_reset_literal_006f6f0c]
        fnstsw ax
        mov status, ax
    }
    return (status & 0x500u) == 0x100u || (status & 0x500u) == 0x400u;
}

// NR2003.exe 005A1F00, 52 bytes.
__declspec(noinline) std::uint32_t __cdecl track_reset_frame_mode_005a1f00(void* frame) {
    if (!track_reset_frame_aligned_005a1f40(frame)) return 2;
    std::uint16_t status;
    __asm {
        mov esi, frame
        fld dword ptr [esi + 8]
        fsub dword ptr [esi + 020h]
        fmul dword ptr [esi + 02ch]
        fcomp dword ptr [track_reset_literal_006f6f14]
        fnstsw ax
        mov status, ax
    }
    return ((status & 0x500u) == 0x100u || (status & 0x500u) == 0x400u) ? 1u : 2u;
}

// NR2003.exe 005A1F40, 50 bytes.
__declspec(noinline) std::uint32_t __cdecl track_reset_frame_aligned_005a1f40(void* frame) {
    std::uint16_t status;
    __asm {
        mov eax, frame
        fld dword ptr [eax + 078h]
        fmul dword ptr [eax + 02ch]
        fld dword ptr [eax + 06ch]
        fmul dword ptr [eax + 028h]
        faddp st(1), st(0)
        fld dword ptr [eax + 060h]
        fmul dword ptr [eax + 024h]
        faddp st(1), st(0)
        fcomp dword ptr [track_reset_literal_006f6f18]
        fnstsw ax
        mov status, ax
    }
    return (status & 0x4100u) == 0;
}
}
