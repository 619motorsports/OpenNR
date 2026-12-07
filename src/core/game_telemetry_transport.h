#pragma once
#include "../platform/msvc_alias.h"

#include "game_voice_transport.h"

namespace nr2003::core::background_detail {

#pragma pack(push, 1)
struct TelemetryField {
    std::uint8_t pending;
    std::uint16_t flags, size;
    std::uint8_t* data;
};

struct TelemetryState {
    VoiceChannel channel;
    TelemetryField fields[255];
    std::uint8_t payload[0x1048];
    VoiceHeaderSlot slot;
};

struct TelemetryPeer {
    VoiceChannel channel;
    std::uint8_t active, option;
    std::int32_t frame_bytes;
    std::uint8_t enabled[255];
    VoiceHeaderSlot slot;
};
#pragma pack(pop)

NR_ASSERT_LAYOUT_32((sizeof(TelemetryField) == 9 && offsetof(TelemetryState, slot) == 0x1d23), "");
NR_ASSERT_LAYOUT_32((offsetof(TelemetryPeer, active) == 0x3e4 && offsetof(TelemetryPeer, slot) == 0x4e9), "");

struct TelemetryFieldLayout { std::uint8_t index; std::uint16_t size; };
inline constexpr TelemetryFieldLayout telemetry_fields[]{
    {0, 0x14}, {1, 0x4c}, {2, 0x40}, {3, 0x40}, {4, 0xc}, {5, 0x14},
    {64, 0x19}, {65, 0x840}, {128, 0xa5}, {129, 1}, {130, 1}, {131, 0xc4},
    {132, 0x28}, {133, 0x70}, {134, 4}, {135, 0x20}, {136, 0x14}, {137, 0x4b4},
};

inline void initialize_telemetry_fields(TelemetryState& state) {
    std::memset(state.fields, 0, sizeof state.fields);
    auto* data = state.payload;
    for (const auto field : telemetry_fields) {
        state.fields[field.index].size = field.size;
        state.fields[field.index].data = data;
        std::memset(data, 0, field.size);
        data += field.size;
    }
}

// Main 005B7030 / Server 005B6B40. Publish Begun only after both rings are ready.
inline bool start_telemetry(TelemetryState& state, const char* product, const char* instance) {
    auto& channel = state.channel;
    if (!make_voice_names(channel, product, instance)) return false;
    initialize_telemetry_fields(state);
    if (const auto existing = OpenEventA(SYNCHRONIZE, FALSE, channel.names[2])) {
        CloseHandle(existing);
        return false;
    }
    unsigned opened = 0;
    for (; opened != 4; ++opened) {
        auto& event = channel.events[opened];
        event = CreateEventA(nullptr, FALSE, FALSE, channel.names[opened + 2]);
        if (!event) {
            for (int i = static_cast<int>(opened); i >= 0; --i) {
                CloseHandle(channel.events[i]);
                channel.events[i] = nullptr;
            }
            GetLastError();
            return false;
        }
    }
    channel.mapping = CreateFileMappingA(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 0, 0x12000, channel.names[6]);
    if (channel.mapping) {
        channel.mapped = static_cast<VoiceHeader*>(
            MapViewOfFile(channel.mapping, FILE_MAP_READ | FILE_MAP_WRITE, 0, 0, 0x12000));
        if (channel.mapped) {
            state.slot.view = channel.mapped;
            channel.mapped->version = 3;
            channel.mapped->sender_active = 1;
            channel.mapped->receiver_active = 0;
            auto* const mapping = reinterpret_cast<std::uint8_t*>(channel.mapped);
            bind_voice_ring(channel.outgoing, mapping + 0x2000, 0xfff7, channel.events[0], channel.events[1]);
            bind_voice_ring(channel.incoming, mapping + 0x1000, 0xff7, channel.events[2], channel.events[3]);
            *channel.outgoing.head = *reinterpret_cast<volatile std::int32_t*>(mapping + 0x2004) = 0;
            *channel.incoming.head = *reinterpret_cast<volatile std::int32_t*>(mapping + 0x1004) = 0;
            channel.begun = CreateEventA(nullptr, TRUE, TRUE, channel.names[0]);
            if (channel.begun) return true;
            UnmapViewOfFile(channel.mapped);
            channel.mapped = nullptr;
        }
        CloseHandle(channel.mapping);
        channel.mapping = nullptr;
    }
    for (auto& event : channel.events) {
        CloseHandle(event);
        event = nullptr;
    }
    GetLastError();
    return false;
}

// Main 005B79E0 / Server 005B74F0.
inline void write_telemetry_bytes(volatile network::SharedRingDescriptor& ring, const std::uint8_t* bytes,
                                  std::int32_t size, bool notify) {
    const auto head = *ring.head;
    const auto capacity = ring.capacity;
    auto* const storage = ring.storage;
    network::ring_copy_memory_10012e50(storage + head, storage, capacity, bytes, bytes, size, size);
    *ring.head = (head + size) % capacity;
    if (notify && ring.data_event) PulseEvent(ring.data_event);
}

inline bool write_telemetry_command(TelemetryState& state, std::uint8_t command,
                                    const std::uint8_t* bytes, std::int32_t size) {
    // Channel names are from the game's side: commands enter on page 0x1000.
    auto& ring = state.channel.incoming;
    if (network::ring_available_indices_10012e30(*ring.head, *ring.tail, ring.capacity) <= size + 1) return false;
    write_telemetry_bytes(ring, &command, 1, false);
    write_telemetry_bytes(ring, bytes, size, true);
    return true;
}

inline bool publish_telemetry_fields(TelemetryState& state, std::int32_t count, const std::int32_t* indices) {
    std::uint8_t enabled[255]{};
    for (std::int32_t i = 0; i < count; ++i) {
        const auto index = static_cast<std::uint32_t>(indices[i]);
        if (index < sizeof enabled && index != 0x7f) enabled[index] = 1;
    }
    return write_telemetry_command(state, 1, enabled, sizeof enabled);
}

inline std::int32_t collect_telemetry_fields(std::int32_t (&fields)[96], const volatile std::uint32_t* masks) {
    std::int32_t count = 0;
    for (int word = 0; word != 3; ++word) {
        const auto mask = masks[word];
        for (int bit = 0; bit != 32; ++bit)
            if (mask & (1u << bit)) fields[count++] = bit + (word ? 0x80 : 0);
    }
    return count;
}

// Main 005B06D0 / Server 005B01E0.
inline void select_telemetry_fields(TelemetryPeer& peer, const std::uint8_t* requested) {
    std::memset(peer.enabled, 0, sizeof peer.enabled);
    std::int32_t frame_size = 0;
    for (const auto field : telemetry_fields) {
        if (!requested[field.index]) continue;
        peer.enabled[field.index] = 1;
        if (field.index < 0x80) frame_size += 4 + field.size;
    }
    peer.frame_bytes = frame_size ? frame_size + 4 : 0;
}

// Main 005B05C0 / Server 005B00D0.
inline void receive_telemetry_commands(TelemetryPeer& peer) {
    auto& ring = peer.channel.incoming;
    for (;;) {
        const auto capacity = ring.capacity;
        auto& tail = *const_cast<volatile std::int32_t*>(ring.tail);
        const auto cursor = tail;
        const auto count = network::ring_used_indices_10012df0(*ring.head, cursor, capacity);
        if (count <= 0) return;
        auto* const storage = ring.storage;
        const auto command = storage[cursor];
        const auto payload = cursor + 1 == capacity ? 0 : cursor + 1;
        if (command == 0 || command == 2) {
            if (count < 2) return;
            tail = payload;
            const bool enabled = storage[payload] != 0;
            tail = payload + 1 == capacity ? 0 : payload + 1;
            (command == 0 ? peer.active : peer.option) = enabled;
        } else if (command == 1 && count >= 256) {
            std::uint8_t mask[255];
            tail = payload;
            network::ring_copy_memory_10012e50(mask, mask, sizeof mask,
                storage + payload, storage, capacity, sizeof mask);
            const auto next = payload + static_cast<std::int32_t>(sizeof mask);
            tail = next < capacity ? next : next - capacity;
            select_telemetry_fields(peer, mask);
        }
        if (*ring.overflow) *ring.overflow = 0;
    }
}

// Main 005B0900 / Server 005B0410.
inline bool telemetry_field_enabled(const TelemetryPeer& peer, std::int32_t index) {
    return static_cast<std::uint32_t>(index) < sizeof peer.enabled &&
           (peer.frame_bytes != 0 || index >= 0x80) && peer.enabled[index] != 0;
}

// Main 005B0980 / Server 005B0490.
inline bool send_telemetry_record(TelemetryPeer& peer, std::uint8_t field, std::int32_t size,
                                  const void* bytes, bool notify) {
    auto& ring = peer.channel.outgoing;
    const auto record_size = static_cast<std::int32_t>(static_cast<std::uint32_t>(size) + 4u);
    if (network::ring_available_indices_10012e30(*ring.head, *ring.tail, ring.capacity) < record_size) {
        *ring.overflow = 1;
        if (ring.overflow_event) PulseEvent(ring.overflow_event);
        return false;
    }
    const std::uint8_t header[]{field, 0, static_cast<std::uint8_t>(size), static_cast<std::uint8_t>(size >> 8)};
    const auto include_bytes = size > 0 && bytes;
    write_telemetry_bytes(ring, header, sizeof header, !include_bytes && notify);
    if (include_bytes) write_telemetry_bytes(ring, static_cast<const std::uint8_t*>(bytes), size, notify);
    return true;
}

} // namespace nr2003::core::background_detail
