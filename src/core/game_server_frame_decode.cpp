#include "game_server_frame_decode.h"

namespace nr2003::core {
// NR2003.exe 005A2D70, 56 bytes. Both packet pointers precede the first output store.
__declspec(noinline) std::uint32_t __cdecl decode_extended_frame_005a2d70(void* output, const void* input) {
    struct Capture { std::uint8_t* output; const std::uint8_t* input; } volatile saved;
    __asm {
        mov eax, output
        mov saved.output, eax
        mov eax, input
        mov saved.input, eax
    }
    const auto bank = track_reset_field<std::uint32_t>(saved.input, 0x38);
    __asm {
        mov esi, saved.input
        mov edi, saved.output
        lea ecx, [esi + 4]
        push ecx
        push edi
    }
    track_reset_field<std::uint32_t>(saved.output, 0x54) = bank;
    std::uint32_t result;
    __asm {
        call forward_track_position_005f5a30
        mov esi, saved.input
        mov edi, saved.output
        lea edx, [esi + 010h]
        push edx
        push edi
        call write_track_quaternion_005f5a60
        lea eax, [esi + 02ch]
        add esi, 020h
        push eax
        push esi
        push edi
        call set_track_velocity_005f5ac0
        add esp, 01ch
        mov result, eax
    }
    return result;
}

// Original five-byte tail glue, not another recovered body.
__declspec(naked) void __cdecl forward_track_position_005f5a30(void*, const void*) {
    __asm jmp write_track_position_005f58d0
}
}
