#include "game_server_track_geometry.h"

namespace nr2003::core {
// NR2003.exe 00415210, 6 bytes. The complete rules object remains undefined.
TrackSessionRules* __cdecl track_session_rules_00415210() {
    return reinterpret_cast<TrackSessionRules*>(track_session_rules_0076b230);
}

// NR2003.exe 00417FC0, 7 bytes.
std::int32_t __thiscall TrackSessionRules::mode_00417fc0() {
    return server_packet_field<std::int32_t>(reinterpret_cast<std::uint8_t*>(this), 0x3F54);
}

// NR2003.exe 00535490, 26 bytes. Only AL carries the result.
std::uint8_t __cdecl track_model_special_00535490(void* model) {
    auto* state = server_packet_field<std::uint8_t*>(static_cast<std::uint8_t*>(model), 0x5AE);
    return state != nullptr && server_packet_field<std::uint32_t>(state, 0x50) == 1;
}

// NR2003.exe 00516F1A, 48 bytes. Retain the wrapped 1550h-byte row calculation.
void __cdecl track_segment_radius_00516f1a(std::uint32_t index) {
    auto* segment = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(
        *reinterpret_cast<std::uint8_t* volatile*>(&nr::physics::track_segments_00bcf734)) + index * 0x1550u);
    if (server_packet_field<std::uint32_t>(segment, 0) == 2) {
        __asm {
            mov eax, segment
            fld dword ptr [eax + 044h]
        }
    } else {
        __asm fld dword ptr [nr::physics::track_zero_006ea454]
    }
}

// NR2003.exe 00527560, 23 bytes. The first incoming argument is unused.
void __thiscall TrackPairDefault::limit_00527560(void*, std::uint32_t index) {
    auto* rows = server_packet_field<std::uint8_t*>(reinterpret_cast<std::uint8_t*>(this), 0xC);
    auto* value = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(rows) + index * 28u);
    __asm {
        mov eax, value
        fld dword ptr [eax + 018h]
    }
}

// NR2003.exe 00527970, 37 bytes.
void __thiscall TrackPairDefault::scale_00527970(void* model) {
    auto* fields = static_cast<std::uint8_t*>(model);
    const auto index = server_packet_field<std::uint32_t>(fields, 0x186E);
    auto* rows = server_packet_field<std::uint8_t*>(reinterpret_cast<std::uint8_t*>(this), 0xC);
    auto* value = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(rows) + index * 28u);
    __asm {
        mov eax, value
        mov edx, fields
        fld dword ptr [eax + 018h]
        fdivr dword ptr [edx + 01872h]
    }
}
}

namespace nr2003::server {
struct StartupTrackRules;
extern StartupTrackRules startup_track_rules_0076a2a0;

// server.exe 00415210, six bytes.
StartupTrackRules* __cdecl track_session_rules_00415210() {
    return &startup_track_rules_0076a2a0;
}
}
