#include "game_server_track_reset_providers.h"

namespace nr2003::core {
// NR2003.exe 005A2980, 575 bytes. The first incoming argument word is also an output.
__declspec(noinline) void __cdecl build_track_reset_packet_005a2980(void* packet, void* model) {
    struct Capture {
        void* output;
        void* model;
        volatile std::uint32_t* incoming;
    } volatile saved;
    __asm {
        mov eax, packet
        mov saved.output, eax
        lea eax, [ebp + 8]
        mov saved.incoming, eax
    }
    network::set_packet_count_005c3670(static_cast<std::uint8_t*>(saved.output), 0);
    const auto old_header = track_reset_field<std::uint16_t>(saved.output, 0);
    const auto tick = server_simulation_tick_00546840();
    const auto old_last = track_reset_field<std::uint32_t>(saved.output, 0x0C);
    saved.model = reinterpret_cast<void*>(saved.incoming[1]);
    track_reset_field<std::uint16_t>(saved.output, 0) =
        static_cast<std::uint16_t>(((tick & 0x3FFu) * 2u) ^ (old_header & 0xF801u));
    auto bits = track_reset_field<std::uint32_t>(saved.output, 4);
    auto input = track_reset_field<std::uint32_t>(saved.model, 0x5B2);
    track_reset_field<std::uint32_t>(saved.output, 4) = ((input << 24 ^ bits) & 0x7F000000u) ^ bits;
    std::uint32_t packed;
    __asm {
        mov edi, saved.model
        fld dword ptr [edi + 018aah]
        fmul dword ptr [track_reset_literal_006f6f1c]
        call ftol_006c5018
        mov packed, eax
    }
    track_reset_field<std::uint32_t>(saved.output, 0x0C) = ((packed ^ old_last) & 0xFFFu) ^ old_last;
    packed = pack_track_reset_value_005beac0(track_reset_descriptor_00e0b65c,
        track_reset_field<float>(saved.model, 0x18CA));
    auto word = track_reset_field<std::uint16_t>(saved.output, 2);
    track_reset_field<std::uint16_t>(saved.output, 2) = static_cast<std::uint16_t>(((word ^ packed) & 0x3FFu) ^ word);
    packed = pack_track_reset_value_005beac0(track_reset_descriptor_00e0b6a4,
        track_reset_field<float>(saved.model, 0x18CE));
    bits = track_reset_field<std::uint32_t>(saved.output, 8);
    track_reset_field<std::uint32_t>(saved.output, 8) = ((bits ^ packed) & 0x3FFu) ^ bits;
    packed = quantize_track_reset_position_00516dfa(track_reset_field<float>(saved.model, 0x186A));
    bits = track_reset_field<std::uint32_t>(saved.output, 4);
    track_reset_field<std::uint32_t>(saved.output, 4) = ((bits ^ packed) & 0xFFFFFFu) ^ bits;
    packed = pack_track_reset_value_005beac0(track_reset_descriptor_00e0b68c,
        track_reset_field<float>(saved.model, 0x1886));
    bits = track_reset_field<std::uint32_t>(saved.output, 0x0C);
    track_reset_field<std::uint32_t>(saved.output, 0x0C) = (((packed << 12) ^ bits) & 0x1FFFF000u) ^ bits;

    auto* frame = track_reset_field<void*>(saved.model, 0x5AE);
    if (frame) {
        __asm {
            mov eax, frame
            mov edx, saved.incoming
            fld dword ptr [eax + 8]
            fsub dword ptr [eax + 020h]
            fstp dword ptr [edx]
        }
    } else {
        *saved.incoming = track_reset_field<std::uint32_t>(saved.model, 0x18B6);
    }
    // Preserve the original writable argument word and its exact float rounding.
    const auto distance = *saved.incoming;
    __asm {
        push distance
        push offset track_reset_descriptor_00e0b640
        call pack_track_reset_value_005beac0
        add esp, 8
        mov packed, eax
    }
    bits = track_reset_field<std::uint32_t>(saved.output, 8);
    track_reset_field<std::uint32_t>(saved.output, 8) = (((packed << 21) ^ bits) & 0x3FE00000u) ^ bits;
    std::uint32_t angle;
    __asm {
        mov edi, saved.model
        fld dword ptr [edi + 019b6h]
        fld dword ptr [edi + 0199eh]
        fmul dword ptr [track_reset_literal_006ee598]
        fxch st(1)
        fmul dword ptr [nr::physics::track_edge_constant_006ecfc8]
        faddp st(1), st(0)
        fstp angle
        push angle
        push offset track_reset_descriptor_00e0b6dc
        call pack_track_reset_value_005beac0
        add esp, 8
        mov packed, eax
    }
    word = track_reset_field<std::uint16_t>(saved.output, 2);
    bits = track_reset_field<std::uint32_t>(saved.output, 8);
    track_reset_field<std::uint16_t>(saved.output, 2) = static_cast<std::uint16_t>((word & 0x3FFu) ^ (packed << 10));
    input = track_reset_field<std::uint32_t>(saved.model, 0x21EC);
    track_reset_field<std::uint32_t>(saved.output, 8) = (((input << 20) ^ bits) & 0x100000u) ^ bits;
    packed = pack_track_reset_value_005beac0(track_reset_descriptor_00e0b6c0,
        track_reset_field<float>(saved.model, 0x1902));
    bits = track_reset_field<std::uint32_t>(saved.output, 8);
    track_reset_field<std::uint32_t>(saved.output, 8) = ((packed << 10 ^ bits) & 0xFFC00u) ^ bits;
    input = track_reset_field<std::uint32_t>(saved.model, 0x19C2);
    *saved.incoming = input;
    __asm {
        push input
        push offset track_reset_descriptor_00e0b704
        call pack_track_reset_value_005beac0
        add esp, 8
        mov packed, eax
    }
    word = track_reset_field<std::uint16_t>(saved.output, 0);
    track_reset_field<std::uint16_t>(saved.output, 0) = static_cast<std::uint16_t>((word & 0x7FFu) ^ (packed << 11));
    input = 1;
    if (track_reset_field<std::int32_t>(saved.model, 0x18FA) <= 0)
        input = track_reset_field<std::uint32_t>(saved.model, 0x18F6);
    bits = track_reset_field<std::uint32_t>(saved.output, 0x0C);
    track_reset_field<std::uint32_t>(saved.output, 0x0C) = ((bits ^ (input << 29)) & 0x1FFFFFFFu) ^ (input << 29);
    input = reinterpret_cast<TrackResetModelPredicate*>(saved.model)->flags_0052e210();
    bits = track_reset_field<std::uint32_t>(saved.output, 8);
    track_reset_field<std::uint32_t>(saved.output, 8) = ((bits ^ (input << 30)) & 0x3FFFFFFFu) ^ (input << 30);
    const auto positive = track_reset_field<std::int32_t>(saved.model, 0x1B2A) > 0 ? 0x80000000u : 0u;
    bits = track_reset_field<std::uint32_t>(saved.output, 4);
    track_reset_field<std::uint32_t>(saved.output, 4) = ((bits ^ positive) & 0x7FFFFFFFu) ^ positive;
}
}
