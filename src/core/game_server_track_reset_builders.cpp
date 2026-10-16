#include "game_server_track_reset_providers.h"

namespace nr2003::core {
// NR2003.exe 005A2BC0, 77 bytes. The original virtual receiver supplies the frame.
__declspec(noinline) std::uint32_t __cdecl build_track_reset_three_005a2bc0(void*, volatile std::uint32_t*, void*, void* model) {
    void* frame;
    volatile std::uint32_t* incoming;
    __asm {
        lea edx, [ebp + 8]
        mov incoming, edx
        mov ecx, model
        mov eax, [ecx]
        call dword ptr [eax + 01ch]
        mov frame, eax
    }
    track_reset_field<std::uint32_t>(reinterpret_cast<void*>(incoming[0]), 0) =
        quantize_track_reset_position_00516dfa(track_reset_field<float>(frame, 0x3C));
    std::uint32_t output;
    __asm {
        mov esi, frame
        fld dword ptr [track_reset_scale_00e0b6f4]
        fmul dword ptr [esi + 040h]
        call ftol_006c5018
        mov output, eax
    }
    *reinterpret_cast<volatile std::uint32_t*>(incoming[1]) = output;
    __asm {
        mov esi, frame
        fld dword ptr [esi + 064h]
        fld dword ptr [esi + 058h]
        fpatan
        fmul dword ptr [track_reset_scale_00e0b6bc]
        call ftol_006c5018
        mov output, eax
    }
    track_reset_field<std::uint32_t>(reinterpret_cast<void*>(incoming[2]), 0) = output;
    return output;
}

// NR2003.exe 005A2C10, 52 bytes. The original virtual receiver supplies the frame.
__declspec(noinline) std::uint32_t __cdecl build_track_reset_two_005a2c10(void*, volatile std::uint32_t*, void* model) {
    void* frame;
    volatile std::uint32_t* incoming;
    __asm {
        lea edx, [ebp + 8]
        mov incoming, edx
        mov ecx, model
        mov eax, [ecx]
        call dword ptr [eax + 01ch]
        mov frame, eax
    }
    track_reset_field<std::uint32_t>(reinterpret_cast<void*>(incoming[0]), 0) =
        quantize_track_reset_position_00516dfa(track_reset_field<float>(frame, 0x3C));
    std::uint32_t output;
    __asm {
        mov esi, frame
        fld dword ptr [track_reset_scale_00e0b6f4]
        fmul dword ptr [esi + 040h]
        call ftol_006c5018
        mov output, eax
    }
    *reinterpret_cast<volatile std::uint32_t*>(incoming[1]) = output;
    return output;
}

}
