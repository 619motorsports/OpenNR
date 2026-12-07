#pragma once
#include "../platform/msvc_alias.h"

#include "game_background.h"
#include "../network/rts_ring.h"

#include <cstring>
#include <string_view>

namespace nr2003::core::background_detail {

#pragma pack(push, 1)
struct VoiceHeader {
    DWORD version;
    volatile BYTE sender_active, receiver_active;
};

struct VoiceHeaderSlot {
    VoiceHeader* volatile view;
};

struct VoiceChannel {
    char names[7][128];
    HANDLE volatile begun;
    HANDLE events[4], mapping;
    VoiceHeader* mapped;
    volatile network::SharedRingDescriptor incoming, outgoing;
};
#pragma pack(pop)

NR_ASSERT_LAYOUT_32((offsetof(VoiceChannel, begun) == 0x380 && offsetof(VoiceChannel, mapped) == 0x398 &&
              offsetof(VoiceChannel, incoming) == 0x39c && offsetof(VoiceChannel, outgoing) == 0x3c0 &&
              sizeof(VoiceChannel) == 0x3e4 && offsetof(VoiceHeader, receiver_active) == 5), "");

// Main 005B6CE0 / Server 005B67F0.
inline bool make_voice_names(VoiceChannel& channel, const char* product, const char* instance) {
    if (!product) return false;
    constexpr char prefix[] = "@Papyrus@";
    constexpr std::string_view suffixes[]{"Begun", "SimActive", "Ring0", "Ring1", "Ring2", "Ring3", "Data"};
    constexpr auto max_base = sizeof channel.names[0] - sizeof "SimActive";
    const auto product_size = std::strlen(product);
    const auto instance_size = instance ? std::strlen(instance) : 0;
    constexpr auto prefix_size = sizeof prefix - 1;
    if (product_size > max_base - prefix_size - 1 ||
        (instance_size && instance_size >= max_base - prefix_size - 1 - product_size)) return false;

    auto* const first = channel.names[0];
    std::memcpy(first, prefix, prefix_size);
    std::memcpy(first + prefix_size, product, product_size);
    auto length = prefix_size + product_size;
    first[length++] = '@';
    if (instance_size) {
        std::memcpy(first + length, instance, instance_size);
        length += instance_size;
        first[length++] = '@';
    }
    for (std::size_t i = 1; i != sizeof suffixes / sizeof *suffixes; ++i) {
        auto* const name = channel.names[i];
        std::memcpy(name, first, length);
        std::memcpy(name + length, suffixes[i].data(), suffixes[i].size() + 1);
    }
    std::memcpy(first + length, "Begun", sizeof "Begun");
    return true;
}

inline void bind_voice_ring(volatile network::SharedRingDescriptor& ring, std::uint8_t* page,
                            std::int32_t capacity, HANDLE data_event, HANDLE overflow_event) {
    ring.head = reinterpret_cast<volatile std::int32_t*>(page);
    ring.tail = reinterpret_cast<const volatile std::int32_t*>(page + 4);
    ring.overflow = page + 8;
    ring.storage = page + 9;
    ring.item_size = 1;
    ring.capacity = capacity;
    ring.data_event = data_event;
    ring.overflow_event = overflow_event;
}

// Main 005B0370 / Server 005AFE80: attach to the sender's version-3 mapping.
inline bool attach_primary_voice(VoiceChannel& state, VoiceHeaderSlot& slot,
                                 const char* product, const char* instance) {
    if (!make_voice_names(state, product, instance)) return false;
    state.begun = OpenEventA(SYNCHRONIZE, FALSE, state.names[0]);
    if (state.begun) {
        unsigned opened = 0;
        for (; opened != 4; ++opened) {
            auto& event = state.events[opened];
            event = OpenEventA(SYNCHRONIZE, FALSE, state.names[opened + 2]);
            if (!event) break;
        }
        if (opened == 4) {
            constexpr DWORD access = FILE_MAP_READ | FILE_MAP_WRITE;
            state.mapping = OpenFileMappingA(access, FALSE, state.names[6]);
            if (state.mapping) {
                state.mapped = static_cast<VoiceHeader*>(MapViewOfFile(state.mapping, access, 0, 0, 0x12000));
                if (state.mapped) {
                    slot.view = state.mapped;
                    if (state.mapped->version == 3) {
                        auto* const data = reinterpret_cast<std::uint8_t*>(state.mapped);
                        bind_voice_ring(state.outgoing, data + 0x2000, 0xfff7, state.events[0], state.events[1]);
                        bind_voice_ring(state.incoming, data + 0x1000, 0xff7, state.events[2], state.events[3]);
                        state.mapped->receiver_active = 1;
                        return true;
                    }
                    UnmapViewOfFile(state.mapped);
                    state.mapped = nullptr;
                }
                CloseHandle(state.mapping);
                state.mapping = nullptr;
            }
            for (auto& event : state.events) {
                CloseHandle(event);
                event = nullptr;
            }
        } else {
            for (int i = static_cast<int>(opened); i >= 0; --i) {
                CloseHandle(state.events[i]);
                state.events[i] = nullptr;
            }
        }
        CloseHandle(state.begun);
        state.begun = nullptr;
    }
    GetLastError();
    return false;
}

inline void close_primary_voice(VoiceChannel& state, const VoiceHeaderSlot& slot) {
    slot.view->receiver_active = 0;
    release_voice_state(reinterpret_cast<std::uint8_t*>(&state));
}

} // namespace nr2003::core::background_detail
