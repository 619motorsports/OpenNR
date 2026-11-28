#include "game_server_track_model_update.h"

namespace nr2003::core {
using nr::physics::track_zero_006ea454;

// NR2003.exe 0052A360, 54 bytes.
std::uint32_t __cdecl track_pair_far_0052a360(void* first, void* second) {
    std::uint16_t status;
    __asm {
        mov eax, first
        mov edx, second
        mov ecx, dword ptr [eax + 0186ah]
        mov eax, dword ptr [edx + 0186ah]
        push ecx
        push eax
        call track_pair_forward_wrap_00516daa
        fcomp dword ptr [track_neighbor_distance_006f514c]
        add esp, 8
        fnstsw status
    }
    return (status & 0x4100u) == 0;
}

// NR2003.exe 0052A3A0, 97 bytes. The second incoming word becomes the rounded distance threshold.
std::uint32_t __cdecl track_pair_speed_far_0052a3a0(void* first, void* second) {
    struct Receivers { std::uint8_t* first; std::uint8_t* second; };
    volatile Receivers captured = {nullptr, static_cast<std::uint8_t*>(second)};
    std::uint16_t status;
    __asm {
        mov ecx, captured.second
        fld dword ptr [ecx + 01862h]
        fmul dword ptr [track_neighbor_speed_scale_006f5150]
        fld dword ptr [controller_step_constant_006ed000]
        fcomp
        fnstsw status
    }
    if ((status & 0x4100u) == 0) {
        __asm {
            fstp st(0)
            mov second, 042480000h
        }
    } else {
        __asm fstp second
    }
    captured.first = static_cast<std::uint8_t*>(*reinterpret_cast<void* volatile*>(&first));
    __asm {
        mov eax, captured.first
        mov ecx, captured.second
        mov edx, dword ptr [eax + 0186ah]
        mov eax, dword ptr [ecx + 0186ah]
        push edx
        push eax
        call track_pair_forward_wrap_00516daa
        fcomp second
        add esp, 8
        fnstsw status
    }
    return (status & 0x4100u) == 0;
}

// NR2003.exe 0052BEE0, 155 bytes. Only AL has a defined result on every native path.
std::uint8_t __thiscall SessionTrackModel::accept_neighbor_0052bee0(void* other) {
    auto* model = reinterpret_cast<std::uint8_t*>(this);
    auto* fields = static_cast<std::uint8_t*>(other);
    auto* state = server_packet_field<std::uint8_t*>(fields, 0x5AE);
    if (!state) return 0;
    const auto kind = server_packet_field<std::uint32_t>(state, 0x50);
    if ((server_packet_field<std::uint32_t>(model, 0x16BA) & (1u << (kind & 31u))) == 0) return 0;
    if (kind == 1) return 1;
    std::uint16_t status;
    __asm {
        mov edx, model
        fld dword ptr [edx + 01886h]
        fcomp dword ptr [track_zero_006ea454]
        fnstsw status
    }
    if ((status & 0x100u) == 0) {
        __asm {
            mov esi, fields
            fld dword ptr [esi + 01886h]
            fcomp dword ptr [track_zero_006ea454]
            fnstsw status
        }
        if ((status & 0x100u) == 0) return 1;
    }
    __asm {
        mov edx, model
        fld dword ptr [edx + 01886h]
        fcomp dword ptr [track_zero_006ea454]
        fnstsw status
    }
    if (((status ^ (status >> 6)) & 0x100u) == 0) return 0;
    __asm {
        mov esi, fields
        fld dword ptr [esi + 01886h]
        fcomp dword ptr [track_zero_006ea454]
        fnstsw status
    }
    return ((status ^ (status >> 6)) & 0x100u) != 0;
}

// NR2003.exe 0052ABC0, 139 bytes. The virtual query precedes late state reads and raw absolute value.
std::uint8_t __cdecl track_pair_notify_0052abc0(void* input_first, void* input_second) {
    struct Receivers { std::uint8_t* first; std::uint8_t* second; };
    volatile Receivers captured = {static_cast<std::uint8_t*>(input_first), nullptr};
    if (server_packet_field<std::uint8_t>(captured.first, 0x59B) == 0) return 0;
    captured.second = static_cast<std::uint8_t*>(*reinterpret_cast<void* volatile*>(&input_second));
    if (server_packet_field<std::uint8_t>(captured.second, 0x59B) != 0) {
        auto* receiver = server_packet_field<std::uint8_t*>(captured.second, 0x13A7);
        using Query = std::uint8_t (__thiscall*)(void*, void*);
        auto* table = server_packet_field<std::uint8_t*>(receiver, 0);
        if (server_packet_field<Query>(table, 0x2C)(receiver, captured.second)) return 1;
    }
    auto* second_state = server_packet_field<std::uint8_t*>(captured.second, 0x5AE);
    auto* first_state = server_packet_field<std::uint8_t*>(captured.first, 0x5AE);
    const auto second_kind = server_packet_field<std::uint32_t>(second_state, 0x50);
    const auto first_kind = server_packet_field<std::uint32_t>(first_state, 0x50);
    if (second_kind != first_kind) return 0;
    __asm {
        mov esi, captured.second
        mov ecx, dword ptr [esi + 018a6h]
        mov input_first, ecx
        mov eax, input_first
        and eax, 07fffffffh
        mov input_second, eax
        fld input_second
        fcomp dword ptr [track_neighbor_lateral_006f5184]
    }
    std::uint16_t status;
    __asm fnstsw status
    if ((status & 0x4100u) == 0) return 1;
    return track_pair_lateral_gate_0052a6e0(captured.first, captured.second) != 0;
}

// NR2003.exe 0052B420, 156 bytes. Walk the live backward links after each callback pair.
void __thiscall SessionTrackModel::notify_neighbors_0052b420() {
    auto* volatile captured = reinterpret_cast<std::uint8_t*>(this);
    if (!track_model_notify_enabled_0052ab90(captured) || nr::physics::race_mode_005099b0() == 5) return;
    auto* link = server_packet_field<std::uint8_t*>(captured, 8);
    auto* current = link ? link - 4 : nullptr;
    while (current != captured) {
        if (track_pair_far_0052a360(captured, current)) return;
        if (reinterpret_cast<SessionTrackModel*>(captured)->accept_neighbor_0052bee0(current) &&
            track_pair_notify_gate_0052a860(current, captured)) {
            using Notify = void (__thiscall*)(void*, void*, void*);
            if (server_packet_field<std::uint8_t>(current, 0x59B) != 0) {
                auto* receiver = server_packet_field<std::uint8_t*>(current, 0x13A7);
                auto* table = server_packet_field<std::uint8_t*>(receiver, 0);
                server_packet_field<Notify>(table, 0x18)(receiver, current, captured);
            }
            if (server_packet_field<std::uint8_t>(captured, 0x59B) != 0) {
                auto* receiver = server_packet_field<std::uint8_t*>(captured, 0x13A7);
                auto* table = server_packet_field<std::uint8_t*>(receiver, 0);
                server_packet_field<Notify>(table, 0x24)(receiver, captured, current);
            }
        }
        link = server_packet_field<std::uint8_t*>(current, 8);
        current = link ? link - 4 : nullptr;
    }
}
}
