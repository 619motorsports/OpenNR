#include "game_server_track_frame.h"

namespace nr2003::core {
using nr::physics::track_zero_006ea454;
using nr::physics::track_half_006ea44c;
using nr::physics::surface_quarter_006ea50c;

// NR2003.exe 0054B4F0, 89 bytes. Capture the original flags before the accumulator store.
__declspec(noinline) std::uint8_t __thiscall TrackFrameDamage::accumulate_0054b4f0(std::uint32_t) {
    auto* damage = reinterpret_cast<std::uint8_t*>(this);
    const auto flags = server_packet_field<std::uint32_t>(damage, 12);
    if ((flags & 0x02000000u) == 0) return 0;
    std::uint16_t status;
    __asm {
        fld dword ptr [track_zero_006ea454]
        fcomp dword ptr [ebp + 8]
        fnstsw status
    }
    if ((status & 0x4100u) == 0) {
        __asm fld dword ptr [track_zero_006ea454]
    } else {
        __asm fld dword ptr [ebp + 8]
    }
    __asm {
        mov ecx, damage
        fadd dword ptr [ecx + 064h]
        fst dword ptr [ecx + 064h]
        fcomp dword ptr [track_frame_damage_limit_006f5878]
        fnstsw status
    }
    if ((status & 0x4100u) != 0) return 0;
    server_packet_field<std::uint32_t>(damage, 0x64) = 0;
    server_packet_field<std::uint32_t>(damage, 12) = flags & 0xFDFFFFFFu;
    return 1;
}

// NR2003.exe 0054B550, 22 bytes. The actual source word loads only after the active gate.
__declspec(noinline) void __thiscall TrackFrameDamage::copy_accumulator_0054b550(void*) {
    auto* damage = reinterpret_cast<std::uint8_t*>(this);
    if ((server_packet_field<std::uint32_t>(damage, 12) & 0x02000000u) == 0) return;
    std::uint8_t* source;
    __asm {
        mov eax, dword ptr [ebp + 8]
        mov source, eax
    }
    server_packet_field<std::uint32_t>(damage, 0x64) = server_packet_field<std::uint32_t>(source, 0x64);
}

// NR2003.exe 0054BA90, 107 bytes. The complete total returns extended in ST0.
__declspec(noinline) void __thiscall TrackFrameDamage::total_0054ba90() {
    auto* damage = reinterpret_cast<std::uint8_t*>(this);
    __asm fld dword ptr [track_zero_006ea454]
    for (std::uint32_t index = 0; index < 11; ++index) {
        auto* component = damage + 0x10 + index * 4;
        __asm {
            mov eax, component
            fld dword ptr [eax]
            fmul dword ptr [track_frame_damage_scale_006f587c]
            faddp st(1), st(0)
        }
    }
    std::uint8_t flag;
    __asm {
        mov ecx, damage
        fld dword ptr [ecx + 058h]
        mov al, byte ptr [ecx + 0fh]
        mov flag, al
        fmul dword ptr [track_half_006ea44c]
        faddp st(1), st(0)
    }
    if (flag & 1) {
        __asm {
            mov ecx, damage
            fld dword ptr [ecx + 054h]
        }
    } else {
        __asm fld dword ptr [track_zero_006ea454]
    }
    __asm fmul dword ptr [track_half_006ea44c]
    const auto fields = server_packet_field<std::uint16_t>(damage, 2) & 0xFFFu;
    __asm faddp st(1), st(0)
    for (std::uint32_t index = 0; index < 4; ++index) {
        if (((fields >> (index * 2)) & 3) != 0) {
            __asm fadd dword ptr [surface_quarter_006ea50c]
        }
    }
}
}
