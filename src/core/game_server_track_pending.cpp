#include "game_server_track_providers.h"

namespace nr2003::core {
// NR2003.exe 0050D780, 89 bytes.
void __cdecl release_track_slot_0050d780(std::uint32_t slot) {
    std::uint8_t* row;
    std::uint32_t count;
    if (static_cast<std::int32_t>(slot) < 13) {
        row = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(track_pending_short_rows_00b8f3f0) + slot * 80u);
        count = 20;
    } else {
        row = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(track_pending_long_rows_00b8f930) + (slot - 13u) * 148u);
        count = 37;
    }
    for (std::uint32_t index = 0; index < count; ++index) {
        auto* object = server_packet_field<std::uint8_t*>(row, index * 4u);
        if (object != nullptr) {
            release_track_object_00583aa0(object);
            server_packet_field<std::uint32_t>(row, index * 4u) = 0;
        }
    }
}

// NR2003.exe 00583AA0, 142 bytes.
void __cdecl release_track_object_00583aa0(void* pointer) {
    const auto count = server_packet_field<std::uint32_t>(track_object_count_00d6a5dc, 0);
    auto* object = static_cast<std::uint8_t*>(pointer);
    auto* head = server_packet_field<std::uint8_t*>(track_object_head_00d6a5e0, 0);
    server_packet_field<std::uint32_t>(track_object_count_00d6a5dc, 0) = count - 1u;
    if (object == head) {
        if (object == server_packet_field<std::uint8_t*>(track_object_tail_00d6a5e4, 0))
            server_packet_field<std::uint32_t>(track_object_tail_00d6a5e4, 0) = 0;
        auto* next = server_packet_field<std::uint8_t*>(object, 0xA8);
        server_packet_field<std::uint8_t*>(track_object_head_00d6a5e0, 0) = next;
        if (next != nullptr) server_packet_field<std::uint32_t>(next, 0xAC) = 0;
    } else {
        auto* next = server_packet_field<std::uint8_t*>(object, 0xA8);
        auto* previous = server_packet_field<std::uint8_t*>(object, 0xAC);
        server_packet_field<std::uint8_t*>(previous, 0xA8) = next;
        previous = server_packet_field<std::uint8_t*>(object, 0xAC);
        if (next != nullptr) server_packet_field<std::uint8_t*>(next, 0xAC) = previous;
        else server_packet_field<std::uint8_t*>(track_object_tail_00d6a5e4, 0) = previous;
    }
    server_packet_field<std::uint32_t>(object, 0x28) = 0xFFFFFFFFu;
    auto* free = server_packet_field<std::uint8_t*>(track_object_free_00d6a5d8, 0);
    server_packet_field<std::uint8_t*>(object, 0xA8) = free;
    server_packet_field<std::uint8_t*>(track_object_free_00d6a5d8, 0) = object;
}
}
