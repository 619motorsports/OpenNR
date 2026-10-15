#include "game_server_track_providers.h"
#include "../network/packet_text.h"

namespace nr2003::core {
// NR2003.exe 0055A680, 6 bytes.
std::uint8_t* __cdecl background_configuration_0055a680() {
    return background_track_configuration_00c0692a;
}

// NR2003.exe 005954C0, 6 bytes.
std::int32_t __cdecl configuration_track_count_005954c0() {
    return server_packet_field<std::int32_t>(configuration_track_count_00d95460, 0);
}

// NR2003.exe 005954D0, 68 bytes.
std::uint32_t __cdecl configuration_track_index_005954d0(void* name) {
    auto count = server_packet_field<std::int32_t>(configuration_track_count_00d95460, 0);
    if (count > 0) {
        std::uint32_t index = 0;
        auto* row = configuration_track_rows_00d8c450;
        do {
            if (network::compare_packet_text_006d8090(row, static_cast<const char*>(name), 0x20) == 0) return index;
            count = server_packet_field<std::int32_t>(configuration_track_count_00d95460, 0);
            ++index;
            row += 0x120;
        } while (static_cast<std::int32_t>(index) < count);
    }
    return 0xFFFFFFFFu;
}

// NR2003.exe 00595520, 34 bytes.
std::uint8_t* __cdecl configuration_track_name_00595520(std::int32_t index) {
    if (index >= 0 && index < server_packet_field<std::int32_t>(configuration_track_count_00d95460, 0))
        return reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(configuration_track_rows_00d8c450)
            + static_cast<std::uint32_t>(index) * 0x120u);
    return configuration_track_fallback_00d95465;
}

// NR2003.exe 00595830, 25 bytes.
std::int32_t __thiscall TrackTargetMap::find_00595830(std::uint32_t value) {
    auto* map = reinterpret_cast<std::uint8_t*>(this);
    for (std::int32_t index = 0; index < 0x80; ++index)
        if (server_packet_field<std::uint32_t>(map, static_cast<std::uint32_t>(index) * 4u) == value) return index;
    return -1;
}
}
