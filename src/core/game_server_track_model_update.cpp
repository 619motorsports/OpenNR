#include "game_server_track_model_update.h"

namespace nr2003::core {
using nr::physics::track_zero_006ea454;
using nr::physics::track_half_006ea44c;

// NR2003.exe 0052B930, 1278 bytes. The four scratch words retain their native aliases.
void __thiscall SessionTrackModel::update_0052b930() {
    auto* volatile captured = reinterpret_cast<std::uint8_t*>(this);
    struct Scratch { std::uint32_t capacity, value, second, first; };
    volatile Scratch scratch;
    std::uint16_t status;
    using Switch = void (__thiscall*)(void*, void*);
    auto* receiver = server_packet_field<std::uint8_t*>(captured, 0x13B3);
    if (server_packet_field<void*>(captured, 0x13B7) != receiver) {
        auto* table = server_packet_field<std::uint8_t*>(receiver, 0);
        server_packet_field<Switch>(table, 4)(receiver, captured);
        receiver = server_packet_field<std::uint8_t*>(captured, 0x13B7);
        server_packet_field<void*>(captured, 0x13B3) = receiver;
        if (server_packet_field<std::uint32_t>(receiver, 8) != 8)
            server_packet_field<void*>(captured, 0x1B91) = receiver;
        table = server_packet_field<std::uint8_t*>(receiver, 0);
        server_packet_field<Switch>(table, 0)(receiver, captured);
    }
    if (server_packet_field<std::uint32_t>(captured, 4) == 0 || nr::physics::race_mode_005099b0() == 5) goto clear_flag;
    {
        const auto index = server_packet_field<std::uint32_t>(captured, 0x5B2);
        server_packet_field<std::uint8_t>(captured, 0x16B7) = 1;
        const auto mark = (server_simulation_tick_00546840() << 8) + index;
        auto cursor = reinterpret_cast<std::uintptr_t>(captured) + 0x13DFu;
        for (std::uint32_t remaining = 8; remaining != 0; --remaining, cursor += 0x5Du) {
            if (*reinterpret_cast<volatile std::uint32_t*>(cursor - 12u) != 0) {
                auto* other = *reinterpret_cast<std::uint8_t* volatile*>(cursor);
                server_packet_field<std::uint32_t>(other, 0x16AB) = mark;
            }
        }
        using Notify = void (__thiscall*)(void*, void*, void*);
        auto* link = server_packet_field<std::uint8_t*>(captured, 4);
        auto* current = link ? reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(link) - 4u) : nullptr;
        scratch.capacity = 0;
        if (current != captured) {
            do {
                if (track_pair_speed_far_0052a3a0(current, captured) || static_cast<std::int32_t>(scratch.capacity) >= 6) break;
                if (reinterpret_cast<SessionTrackModel*>(captured)->accept_neighbor_0052bee0(current)) {
                    if (server_packet_field<std::uint32_t>(current, 0x16AB) != mark) {
                        server_packet_field<std::uint32_t>(current, 0x16AB) = mark;
                        receiver = server_packet_field<std::uint8_t*>(captured, 0x13A7);
                        auto* table = server_packet_field<std::uint8_t*>(receiver, 0);
                        server_packet_field<Notify>(table, 0x1C)(receiver, captured, current);
                    }
                    scratch.capacity = scratch.capacity + 1u;
                }
                link = server_packet_field<std::uint8_t*>(current, 4);
                current = link ? reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(link) - 4u) : nullptr;
            } while (current != captured);
            if (static_cast<std::int32_t>(scratch.capacity) < 2 && current != captured &&
                !track_pair_far_0052a360(current, captured) &&
                reinterpret_cast<SessionTrackModel*>(captured)->accept_neighbor_0052bee0(current) &&
                server_packet_field<std::uint32_t>(current, 0x16AB) != mark) {
                server_packet_field<std::uint32_t>(current, 0x16AB) = mark;
                receiver = server_packet_field<std::uint8_t*>(captured, 0x13A7);
                auto* table = server_packet_field<std::uint8_t*>(receiver, 0);
                server_packet_field<Notify>(table, 0x1C)(receiver, captured, current);
            }
        }
        link = server_packet_field<std::uint8_t*>(captured, 8);
        current = link ? reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(link) - 4u) : nullptr;
        scratch.capacity = 0;
        while (current != captured) {
            if (track_pair_speed_far_0052a3a0(captured, current) || static_cast<std::int32_t>(scratch.capacity) >= 4) break;
            if (reinterpret_cast<SessionTrackModel*>(captured)->accept_neighbor_0052bee0(current)) {
                if (server_packet_field<std::uint32_t>(current, 0x16AB) != mark) {
                    server_packet_field<std::uint32_t>(current, 0x16AB) = mark;
                    receiver = server_packet_field<std::uint8_t*>(captured, 0x13A7);
                    auto* table = server_packet_field<std::uint8_t*>(receiver, 0);
                    server_packet_field<Notify>(table, 0x20)(receiver, captured, current);
                }
                scratch.capacity = scratch.capacity + 1u;
            }
            link = server_packet_field<std::uint8_t*>(current, 8);
            current = link ? reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(link) - 4u) : nullptr;
        }
    }
    notify_neighbors_0052b420();
    clear_track_response_00533820(captured);
    prepare_track_response_00533830(captured);
    __asm {
        mov esi, captured
        mov ecx, dword ptr [esi + 013b3h]
        mov eax, dword ptr [esi + 0186eh]
        mov edx, dword ptr [ecx]
        push eax
        push esi
        call dword ptr [edx + 040h]
        fst scratch.capacity
        fld st(0)
        xor eax, eax
        fchs
        fstp dword ptr [esi + 01bb5h]
        mov dword ptr [esi + 01bb9h], eax
        mov dword ptr [esi + 01bbdh], eax
        mov al, byte ptr [esi + 01bcdh]
        fst dword ptr [esi + 01bc1h]
        fst dword ptr [esi + 01bc5h]
        fstp dword ptr [esi + 01bc9h]
        and al, 0fch
        mov byte ptr [esi + 01bcdh], al
    }
    {
        std::uint32_t last_eax, last_ecx;
        auto child = reinterpret_cast<std::uintptr_t>(captured) + 0x13C3u;
        for (std::uint32_t remaining = 8; remaining != 0; --remaining, child += 0x5Du) {
            __asm {
                mov esi, captured
                mov ecx, child
                push esi
                call SessionTrackFinishChild::update_00530ca0
                mov last_eax, eax
                mov last_ecx, ecx
            }
        }
        // The native packet retains the last callback's upper register bits.
        __asm {
            mov esi, captured
            mov eax, last_eax
            mov ecx, last_ecx
            mov al, byte ptr [esi + 01bcdh]
            mov edx, dword ptr [esi + 01bc1h]
            mov cl, al
            and al, 1
            shr cl, 1
            and cl, 1
            push ecx
            push eax
            mov eax, dword ptr [esi + 01bb5h]
            push edx
            push eax
            push esi
            call apply_track_response_00534050
            call track_response_value_00534650
            fstp scratch.value
            lea ecx, [esi + 01ba5h]
            lea edx, [esi + 01ba1h]
            push ecx
            push edx
            call track_response_pair_00534660
            mov ecx, dword ptr [esi + 013b3h]
            add esp, 01ch
            lea edx, scratch.second
            mov eax, dword ptr [ecx]
            push edx
            lea edx, scratch.first
            push edx
            mov edx, dword ptr [esi + 0186eh]
            push edx
            push esi
            call dword ptr [eax + 048h]
            fld scratch.value
            fcomp dword ptr [track_zero_006ea454]
            fnstsw status
        }
    }
    if (((status ^ (status >> 2)) & 0x100u) != 0) {
        __asm {
            mov esi, captured
            fld scratch.value
            fdiv scratch.second
            fstp dword ptr [esi + 01b95h]
            fld scratch.second
            fmul scratch.capacity
            fadd dword ptr [esi + 01bbdh]
            fst dword ptr [esi + 01b99h]
            fcomp dword ptr [track_zero_006ea454]
            fnstsw status
        }
        if (((status ^ (status >> 2)) & 0x100u) != 0) server_packet_field<std::uint32_t>(captured, 0x1B99) = 0;
    } else {
        __asm {
            mov esi, captured
            fld scratch.first
            fmul scratch.capacity
            fsubr dword ptr [esi + 01bb9h]
            fst dword ptr [esi + 01b95h]
            fcomp dword ptr [track_zero_006ea454]
            fnstsw status
        }
        if (((status ^ (status >> 2)) & 0x100u) != 0) server_packet_field<std::uint32_t>(captured, 0x1B95) = 0;
        __asm {
            mov esi, captured
            fld scratch.value
            fdiv scratch.first
            fstp dword ptr [esi + 01b99h]
        }
    }
    __asm {
        mov esi, captured
        fld dword ptr [esi + 01b95h]
        fcomp scratch.capacity
        fnstsw status
    }
    if ((status & 0x4100u) == 0) server_packet_field<std::uint32_t>(captured, 0x1B95) = scratch.capacity;
    __asm {
        mov esi, captured
        fld dword ptr [esi + 01b99h]
        fcomp scratch.capacity
        fnstsw status
    }
    if ((status & 0x4100u) == 0) server_packet_field<std::uint32_t>(captured, 0x1B99) = scratch.capacity;
    __asm {
        call track_response_limit_00534640
        mov esi, captured
        fstp dword ptr [esi + 01b9dh]
    }
    server_packet_field<std::uint32_t>(captured, 0x16AF) = 0;
    server_packet_field<std::uint32_t>(captured, 0x16B3) = 0;
    {
        auto child = reinterpret_cast<std::uintptr_t>(captured) + 0x13C3u;
        for (std::uint32_t remaining = 8; remaining != 0; --remaining, child += 0x5Du) {
            reinterpret_cast<SessionTrackFinishChild*>(child)->dispatch_00533540(captured);
            switch (*reinterpret_cast<volatile std::uint32_t*>(child + 0x10u)) {
            case 0: continue;
            case 6: server_packet_field<std::uint32_t>(captured, 0x16B3) += 2;
            case 3: case 4: case 5: case 7: server_packet_field<std::uint32_t>(captured, 0x16B3) += 1;
            default: server_packet_field<std::uint32_t>(captured, 0x16AF) += 1;
            }
        }
        const auto count = server_packet_field<std::uint32_t>(captured, 0x16AF);
        scratch.value = static_cast<std::uint32_t>(static_cast<std::int32_t>(count * count) / 64);
        __asm {
            mov esi, captured
            fild scratch.value
            fmul dword ptr [track_half_006ea44c]
            fadd dword ptr [esi + 01beah]
            fstp dword ptr [esi + 01beeh]
        }
        child = reinterpret_cast<std::uintptr_t>(captured) + 0x13C3u;
        for (std::uint32_t remaining = 8; remaining != 0; --remaining, child += 0x5Du)
            reinterpret_cast<SessionTrackFinishChild*>(child)->rank_00533560(captured);
        if (server_packet_field<std::uint8_t>(captured, 0x16B7) == 0) {
            auto cursor = reinterpret_cast<std::uintptr_t>(captured) + 0x13DFu;
            for (std::uint32_t index = 0; index < 8; ++index, cursor += 0x5Du) {
                if (*reinterpret_cast<volatile std::uint32_t*>(cursor - 12u) != 6) continue;
                auto* other = *reinterpret_cast<std::uint8_t* volatile*>(cursor);
                if ((server_packet_field<std::uint32_t>(other, 0x139F) & 0x200u) != 0 &&
                    (server_packet_field<std::uint32_t>(captured, 0x139F) & 0x200u) == 0) continue;
                if (track_pair_notify_0052abc0(captured, other)) {
                    server_packet_field<std::uint8_t>(captured, 0x16B7) = 1;
                    break;
                }
            }
        }
    }
    {
        const auto flags = server_packet_field<std::uint8_t>(captured, 0x16B7);
        server_packet_field<std::uint8_t>(captured, 0x16B8) = 0;
        if (flags != 0) goto clear_flag;
    }
    __asm {
        mov esi, captured
        mov ecx, dword ptr [esi + 01b91h]
        mov edi, dword ptr [esi + 0186eh]
        push esi
        mov edx, dword ptr [ecx]
        call dword ptr [edx + 04ch]
        mov edx, dword ptr [eax + 010h]
        lea ecx, [edi * 8]
        mov eax, dword ptr [eax + 014h]
        sub ecx, edi
        shl ecx, 2
        fld dword ptr [edx + ecx + 014h]
        fstp scratch.value
        fld dword ptr [eax + ecx + 014h]
        fstp scratch.capacity
        fld dword ptr [esi + 01886h]
        fcomp scratch.value
        fnstsw status
    }
    if (((status ^ (status >> 2)) & 0x100u) == 0) goto clear_flag;
    __asm {
        mov esi, captured
        fld dword ptr [esi + 01886h]
        fcomp scratch.capacity
        fnstsw status
    }
    if ((status & 0x4100u) != 0) goto clear_flag;
    __asm {
        mov esi, captured
        mov eax, dword ptr [esi + 01b99h]
        mov ecx, dword ptr [esi + 013b3h]
        push eax
        mov eax, dword ptr [esi + 01b95h]
        mov edx, dword ptr [ecx]
        push eax
        mov eax, dword ptr [esi + 0186eh]
        push eax
        push esi
        call dword ptr [edx + 018h]
        fcom scratch.value
        fnstsw status
    }
    if (((status ^ (status >> 2)) & 0x100u) == 0) {
        __asm fstp st(0)
        goto clear_flag;
    }
    __asm {
        mov esi, captured
        fcomp scratch.capacity
        mov byte ptr [esi + 016b9h], 0
        fnstsw status
    }
    if ((status & 0x4100u) == 0) server_packet_field<std::uint8_t>(captured, 0x16B8) = 1;
    return;
clear_flag:
    server_packet_field<std::uint8_t>(captured, 0x16B9) = 0;
}
}
