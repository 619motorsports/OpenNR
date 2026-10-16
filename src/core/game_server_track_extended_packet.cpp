#include "game_server_track_extended.h"

namespace nr2003::core {
// NR2003.exe 005A2530, 489 bytes. The first two incoming words also hold rounded outputs.
__declspec(noinline) std::uint32_t __cdecl build_track_reset_extended_005a2530(void* packet, void*, void*) {
    struct Capture { void* output; void* input; void* frame; volatile std::uint32_t* incoming; } volatile saved;
    __asm {
        mov eax, packet
        mov saved.output, eax
        lea eax, [ebp + 8]
        mov saved.incoming, eax
    }
    network::set_packet_count_005c3670(static_cast<std::uint8_t*>(saved.output), 0);
    saved.input = reinterpret_cast<void*>(saved.incoming[1]);
    auto word = track_reset_field<std::uint16_t>(saved.output, 0);
    const auto old_four = track_reset_field<std::uint32_t>(saved.output, 4);
    std::uint32_t input = track_reset_field<std::uint16_t>(saved.input, 2);
    auto bits = track_reset_field<std::uint32_t>(saved.output, 8);
    track_reset_field<std::uint16_t>(saved.output, 0) = static_cast<std::uint16_t>(((input * 2u ^ word) & 0x7FEu) ^ word);
    input = track_reset_field<std::uint32_t>(saved.input, 0x3C);
    track_reset_field<std::uint32_t>(saved.output, 8) = (((input >> 9) ^ bits) & 0xFFC00u) ^ bits;
    input = track_reset_field<std::uint16_t>(saved.input, 2);
    auto next = ((input << 16) ^ old_four) & 0x7FFFFFFFu;
    input = track_reset_field<std::uint16_t>(saved.input, 2);
    next ^= input << 16;
    track_reset_field<std::uint32_t>(saved.output, 4) = next;
    input = track_reset_field<std::uint32_t>(saved.input, 0x3C);
    next = (((input << 24) ^ next) & 0x7F000000u) ^ next;
    track_reset_field<std::uint32_t>(saved.output, 4) = next;
    input = static_cast<std::uint16_t>(track_reset_field<std::uint16_t>(saved.input, 2) * 2u);
    word = track_reset_field<std::uint16_t>(saved.output, 0);
    track_reset_field<std::uint16_t>(saved.output, 0) = static_cast<std::uint16_t>(((word ^ input) & 0x7FFu) ^ input);
    input = track_reset_field<std::uint32_t>(saved.input, 0x3C) << 13;
    bits = track_reset_field<std::uint32_t>(saved.output, 8);
    track_reset_field<std::uint32_t>(saved.output, 8) = ((bits ^ input) & 0x3FFFFFFFu) ^ input;
    input = track_reset_field<std::uint32_t>(saved.input, 0x3C);
    word = track_reset_field<std::uint16_t>(saved.output, 2);
    input = static_cast<std::uint32_t>(static_cast<std::int32_t>(input << 18) >> 25) << 10;
    bits = track_reset_field<std::uint32_t>(saved.output, 8);
    track_reset_field<std::uint16_t>(saved.output, 2) = static_cast<std::uint16_t>(((word ^ input) & 0x3FFu) ^ input);
    input = static_cast<std::uint32_t>(track_reset_field<std::int32_t>(saved.input, 0x3C) >> 11);
    next = ((input ^ bits) & 0x100000u) ^ bits;
    bits = track_reset_field<std::uint32_t>(saved.output, 0x0C);
    track_reset_field<std::uint32_t>(saved.output, 8) = next;
    input = track_reset_field<std::uint32_t>(saved.input, 0x3C) << 15;
    track_reset_field<std::uint32_t>(saved.output, 0x0C) = ((bits ^ input) & 0x1FFFFFFFu) ^ input;
    __asm {
        mov eax, saved.incoming
        mov ecx, [eax + 8]
        mov edx, [ecx]
        call dword ptr [edx + 01ch]
        mov saved.frame, eax
    }
    volatile std::uint32_t angles[2];
    extract_track_frame_angles_005f74c0(const_cast<std::uint32_t*>(saved.incoming),
        const_cast<std::uint32_t*>(angles), const_cast<std::uint32_t*>(angles + 1),
        static_cast<std::uint8_t*>(saved.frame) + 0x58);
    std::uint32_t packed, old_last;
    __asm {
        mov eax, saved.incoming
        fld dword ptr [eax]
        fmul dword ptr [track_reset_literal_006f6f1c]
        mov eax, saved.output
        mov eax, [eax + 0ch]
        mov old_last, eax
        call ftol_006c5018
        mov packed, eax
    }
    const auto second_angle = angles[0];
    track_reset_field<std::uint32_t>(saved.output, 0x0C) = ((packed ^ old_last) & 0xFFFu) ^ old_last;
    __asm {
        push second_angle
        push offset track_reset_descriptor_00e0b65c
        call pack_track_reset_value_005beac0
        add esp, 8
        mov packed, eax
    }
    word = track_reset_field<std::uint16_t>(saved.output, 2);
    const auto third_angle = angles[1];
    track_reset_field<std::uint16_t>(saved.output, 2) = static_cast<std::uint16_t>(((word ^ packed) & 0x3FFu) ^ word);
    __asm {
        push third_angle
        push offset track_reset_descriptor_00e0b6a4
        call pack_track_reset_value_005beac0
        add esp, 8
        mov packed, eax
    }
    bits = track_reset_field<std::uint32_t>(saved.output, 8);
    track_reset_field<std::uint32_t>(saved.output, 8) = ((bits ^ packed) & 0x3FFu) ^ bits;
    input = track_reset_field<std::uint32_t>(saved.frame, 0x3C);
    __asm {
        push input
        call quantize_track_reset_position_00516dfa
        add esp, 4
        mov packed, eax
    }
    bits = track_reset_field<std::uint32_t>(saved.output, 4);
    track_reset_field<std::uint32_t>(saved.output, 4) = ((bits ^ packed) & 0xFFFFFFu) ^ bits;
    input = track_reset_field<std::uint32_t>(saved.frame, 0x40);
    __asm {
        push input
        push offset track_reset_descriptor_00e0b68c
        call pack_track_reset_value_005beac0
        add esp, 8
        mov packed, eax
    }
    bits = track_reset_field<std::uint32_t>(saved.output, 0x0C);
    track_reset_field<std::uint32_t>(saved.output, 0x0C) = (((packed << 12) ^ bits) & 0x1FFFF000u) ^ bits;
    __asm {
        mov eax, saved.frame
        mov edx, saved.incoming
        fld dword ptr [eax + 8]
        fsub dword ptr [eax + 020h]
        fstp dword ptr [edx + 4]
        push dword ptr [edx + 4]
        push offset track_reset_descriptor_00e0b640
        call pack_track_reset_value_005beac0
        add esp, 8
        mov packed, eax
    }
    bits = track_reset_field<std::uint32_t>(saved.output, 8);
    const auto result = (((packed << 21) ^ bits) & 0x3FE00000u) ^ bits;
    track_reset_field<std::uint32_t>(saved.output, 8) = result;
    return result;
}
}
