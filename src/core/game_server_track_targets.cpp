#include "game_server_track_providers.h"

namespace nr2003::core {
// NR2003.exe 00459380, 31 bytes.
std::int32_t __cdecl remap_track_target_00459380(std::uint32_t index) {
    auto* name = configuration_track_name_00595520(static_cast<std::int32_t>(index));
    const auto canonical = configuration_track_index_005954d0(name);
    return reinterpret_cast<TrackTargetMap*>(track_target_map_008b1e58)->find_00595830(canonical);
}

// NR2003.exe 00459060, 26 bytes.
std::int32_t __thiscall TrackTargetBank::count_00459060() {
    const auto mode = server_packet_field<std::int32_t>(reinterpret_cast<std::uint8_t*>(this), 0);
    if (mode == -2) return 0;
    if (mode == -1) return configuration_track_count_005954c0();
    return 1;
}

// NR2003.exe 004593A0, 59 bytes.
std::uint32_t __thiscall TrackTargetBank::resolve_004593a0(std::int32_t* output, std::int32_t index) {
    if (index == -2) {
        const auto mode = server_packet_field<std::int32_t>(reinterpret_cast<std::uint8_t*>(this), 0);
        if (mode == -1 || mode < 0) return 0;
        index = 0;
    } else if (index < 0) return 0;
    if (index >= count_00459060()) return 0;
    *reinterpret_cast<volatile std::int32_t*>(output) = index;
    return 1;
}

// NR2003.exe 00459100, 50 bytes.
std::int32_t __thiscall TrackTargetBank::read_count_00459100(std::int32_t index) {
    if (resolve_004593a0(&index, index) != 1) return 0;
    auto* row = server_packet_field<std::uint8_t*>(reinterpret_cast<std::uint8_t*>(this),
        0x55u + *reinterpret_cast<volatile std::uint32_t*>(&index) * 4u);
    return row == nullptr ? 0 : server_packet_field<std::int32_t>(row, 0x54);
}

// NR2003.exe 00459240, 52 bytes.
void __thiscall TrackTargetBank::write_target_00459240(std::uint32_t value, std::int32_t index) {
    if (resolve_004593a0(&index, index) != 1) return;
    auto* bank = reinterpret_cast<std::uint8_t*>(this);
    auto* row = server_packet_field<std::uint8_t*>(bank, 0x55u + *reinterpret_cast<volatile std::uint32_t*>(&index) * 4u);
    if (row != nullptr) {
        const auto captured = *reinterpret_cast<volatile std::uint32_t*>(&value);
        server_packet_field<std::uint8_t>(bank, 4) = 1;
        server_packet_field<std::uint32_t>(row, 0x2C) = captured;
    }
}

// NR2003.exe 00459280, 52 bytes.
void __thiscall TrackTargetBank::write_count_00459280(std::uint32_t value, std::int32_t index) {
    if (resolve_004593a0(&index, index) != 1) return;
    auto* bank = reinterpret_cast<std::uint8_t*>(this);
    auto* row = server_packet_field<std::uint8_t*>(bank, 0x55u + *reinterpret_cast<volatile std::uint32_t*>(&index) * 4u);
    if (row != nullptr) {
        const auto captured = *reinterpret_cast<volatile std::uint32_t*>(&value);
        server_packet_field<std::uint8_t>(bank, 4) = 1;
        server_packet_field<std::uint32_t>(row, 0x54) = captured;
    }
}

// NR2003.exe 0045AD40, 41 bytes.
void __cdecl write_track_target_0045ad40(std::uint32_t, std::uint32_t, std::uint32_t index, std::uint32_t value) {
    const auto slot = remap_track_target_00459380(index);
    if (slot >= 0 && slot < 0x80)
        reinterpret_cast<TrackTargetBank*>(track_target_bank_008b1c00)->write_target_00459240(
            *reinterpret_cast<volatile std::uint32_t*>(&value), slot);
}

// NR2003.exe 0045AD70, 39 bytes.
std::int32_t __cdecl read_track_target_count_0045ad70(std::uint32_t, std::uint32_t, std::uint32_t index) {
    const auto slot = remap_track_target_00459380(index);
    if (slot >= 0 && slot < 0x80)
        return reinterpret_cast<TrackTargetBank*>(track_target_bank_008b1c00)->read_count_00459100(slot);
    return 0;
}

// NR2003.exe 0045ADA0, 41 bytes.
void __cdecl write_track_target_count_0045ada0(std::uint32_t, std::uint32_t, std::uint32_t index, std::uint32_t value) {
    const auto slot = remap_track_target_00459380(index);
    if (slot >= 0 && slot < 0x80)
        reinterpret_cast<TrackTargetBank*>(track_target_bank_008b1c00)->write_count_00459280(
            *reinterpret_cast<volatile std::uint32_t*>(&value), slot);
}
}
