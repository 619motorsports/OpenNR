#include "game_server_track_reactions.h"

namespace nr2003::core {
using nr::physics::coefficient_records_0074aa70;

// NR2003.exe 0052BF80 and 0052C010, 138 bytes each. FISTP retains the current rounding mode.
void __thiscall SessionTrackModel::refresh_primary_0052bf80(void* input_owner) {
    auto* model = reinterpret_cast<std::uint8_t*>(this);
    auto* parent = static_cast<std::uint8_t*>(input_owner);
    auto* receiver = server_packet_field<std::uint8_t*>(parent, 0x13B3);
    using Query = std::uint32_t (__thiscall*)(void*, void*);
    const auto table = server_packet_field<std::uint8_t*>(receiver, 0);
    server_packet_field<std::uint32_t>(model, 0x1BCE) = server_packet_field<Query>(table, 0x4C)(receiver, parent);
    std::uint32_t sample, position;
    __asm {
        mov esi, model
        fld dword ptr [coefficient_records_0074aa70 + ai_offset_long_lookahead_offset]
        fmul dword ptr [esi + 01872h]
        fadd dword ptr [esi + 0186ah]
        push ecx
        fstp dword ptr [esp]
        call track_position_wrap_0051700a
        fld dword ptr [track_cache_wrap_00bd79d0]
        fmul st(0), st(1)
        add esp, 4
        fstp sample
        fstp st(0)
        fld sample
        fistp position
        fld dword ptr [coefficient_records_0074aa70 + ai_offset_lat_lookahead_offset]
        fmul dword ptr [esi + 0188ah]
        mov ecx, dword ptr [esi + 01bceh]
        mov eax, position
        push ecx
        fadd dword ptr [esi + 01886h]
        mov edx, dword ptr [ecx]
        fstp dword ptr [esp]
        push eax
        lea eax, [esi + 01bd6h]
        add esi, 01bd2h
        push eax
        push esi
        push parent
        call dword ptr [edx + 010h]
    }
}

void __thiscall SessionTrackModel::refresh_secondary_0052c010(void* input_owner) {
    auto* model = reinterpret_cast<std::uint8_t*>(this);
    auto* parent = static_cast<std::uint8_t*>(input_owner);
    auto* receiver = server_packet_field<std::uint8_t*>(parent, 0x13B3);
    using Query = std::uint32_t (__thiscall*)(void*, void*);
    const auto table = server_packet_field<std::uint8_t*>(receiver, 0);
    server_packet_field<std::uint32_t>(model, 0x1BDA) = server_packet_field<Query>(table, 0x4C)(receiver, parent);
    std::uint32_t sample, position;
    __asm {
        mov esi, model
        fld dword ptr [coefficient_records_0074aa70 + ai_offset_long_lookahead_offset]
        fmul dword ptr [esi + 01872h]
        fadd dword ptr [esi + 0186ah]
        push ecx
        fstp dword ptr [esp]
        call track_position_wrap_0051700a
        fld dword ptr [track_cache_wrap_00bd79d0]
        fmul st(0), st(1)
        add esp, 4
        fstp sample
        fstp st(0)
        fld sample
        fistp position
        fld dword ptr [coefficient_records_0074aa70 + ai_offset_lat_lookahead_offset]
        fmul dword ptr [esi + 0188ah]
        mov ecx, dword ptr [esi + 01bdah]
        mov eax, position
        push ecx
        fadd dword ptr [esi + 01886h]
        mov edx, dword ptr [ecx]
        fstp dword ptr [esp]
        push eax
        lea eax, [esi + 01be2h]
        add esi, 01bdeh
        push eax
        push esi
        push parent
        call dword ptr [edx + 0ch]
    }
}
}
