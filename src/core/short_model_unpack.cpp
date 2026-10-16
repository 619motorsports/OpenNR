#include "short_model_decode.h"

namespace nr2003::core {
// NR2003.exe 005A2CC0, 171 bytes. Output pointers remain late incoming-word reads.
__declspec(noinline) std::uint32_t __cdecl unpack_short_frame_005a2cc0(void*, void*, void*, void*, void*, void*, const void*) {
    struct Capture { volatile std::uint32_t* incoming; const void* packet; } volatile saved;
    __asm {
        lea eax, [ebp + 8]
        mov saved.incoming, eax
        mov eax, [eax + 018h]
        mov saved.packet, eax
    }
    auto bits = track_reset_field<std::uint32_t>(saved.packet, 4) & 0xFFFFFFu;
    __asm {
        push bits
        call unpack_track_position_00516e0a
        mov eax, saved.incoming
        mov ecx, [eax]
        fstp dword ptr [ecx]
    }
    auto signed_bits = static_cast<std::int32_t>(track_reset_field<std::uint32_t>(saved.packet, 12) << 3) >> 15;
    __asm {
        push signed_bits
        push offset track_reset_descriptor_00e0b68c
        call unpack_track_descriptor_005beaf0
        mov eax, saved.incoming
        mov eax, [eax + 4]
        fstp dword ptr [eax]
    }
    bits = (track_reset_field<std::uint32_t>(saved.packet, 8) >> 21) & 0x1FFu;
    volatile std::uint32_t* fourth;
    __asm {
        push bits
        push offset track_reset_descriptor_00e0b640
        call unpack_track_descriptor_005beaf0
        mov eax, saved.incoming
        mov edx, [eax + 8]
        mov ecx, [eax + 0ch]
        mov fourth, ecx
        fstp dword ptr [edx]
    }
    signed_bits = static_cast<std::int32_t>(track_reset_field<std::uint32_t>(saved.packet, 12) << 20) >> 20;
    saved.incoming[6] = static_cast<std::uint32_t>(signed_bits);
    __asm {
        mov eax, saved.incoming
        fild dword ptr [eax + 018h]
        fmul dword ptr [short_model_literal_006f6f20]
        mov ecx, fourth
        fstp dword ptr [ecx]
    }
    signed_bits = static_cast<std::int16_t>(track_reset_field<std::uint16_t>(saved.packet, 2) << 6) >> 6;
    __asm {
        push signed_bits
        push offset track_reset_descriptor_00e0b65c
        call unpack_track_descriptor_005beaf0
        mov eax, saved.incoming
        mov ecx, [eax + 010h]
        fstp dword ptr [ecx]
    }
    signed_bits = static_cast<std::int32_t>(track_reset_field<std::uint32_t>(saved.packet, 8) << 22) >> 22;
    std::uint32_t result;
    __asm {
        push signed_bits
        push offset track_reset_descriptor_00e0b6a4
        call unpack_track_descriptor_005beaf0
        mov eax, saved.incoming
        mov eax, [eax + 014h]
        add esp, 024h
        fstp dword ptr [eax]
        mov result, eax
    }
    return result;
}
}
