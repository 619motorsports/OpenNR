#pragma once
#include "../platform/msvc_alias.h"

#include "audio_channel_lifetime.h"

namespace nr2003::menus {

struct AudioRegistrationNodePool {
    AudioChannelNode nodes[1024];
    AudioChannelNode* head;
    AudioChannelNode* begin;
    std::uint32_t bytes;
    std::uint32_t stride;
};
NR_ASSERT_LAYOUT_32((offsetof(AudioRegistrationNodePool, head) == 0x3000), "");
NR_ASSERT_LAYOUT_32((offsetof(AudioRegistrationNodePool, begin) == 0x3004), "");
NR_ASSERT_LAYOUT_32((offsetof(AudioRegistrationNodePool, bytes) == 0x3008), "");
NR_ASSERT_LAYOUT_32((offsetof(AudioRegistrationNodePool, stride) == 0x300c), "");
NR_ASSERT_LAYOUT_32((sizeof(AudioRegistrationNodePool) == 0x3010), "");
struct AudioReferenceRingNode { void* payload; AudioReferenceRingNode* next; };
NR_ASSERT_LAYOUT_32((offsetof(AudioReferenceRingNode, next) == 4), "");
NR_ASSERT_LAYOUT_32((sizeof(AudioReferenceRingNode) == 8), "");

inline void initialize_audio_reference_ring(AudioReferenceRingNode (&ring)[64],
    AudioReferenceRingNode* volatile& head, AudioReferenceRingNode* volatile& tail) {
    auto* cells = static_cast<volatile AudioReferenceRingNode*>(ring);
    for (unsigned i = 0; i < 64; ++i) {
        cells[i].payload = nullptr;
        cells[i].next = nullptr;
    }
    for (unsigned i = 0; i < 63; ++i) cells[i].next = ring + i + 1;
    cells[63].next = ring;
    tail = ring;
    head = ring;
}

inline void dispose_audio_reference_ring(AudioReferenceRingNode (&ring)[64]) {
    auto* cells = static_cast<volatile AudioReferenceRingNode*>(ring);
    for (unsigned i = 64; i != 0; --i) {
        auto* value = cells[i - 1].payload;
        if (value && --reinterpret_cast<volatile std::uint32_t*>(value)[1] == 0) {
            using Destroy = void* (__fastcall*)(void*, void*, std::uint8_t);
            reinterpret_cast<Destroy>((*reinterpret_cast<void***>(value))[0])(value, nullptr, 1);
        }
    }
}

// Main 004EEC20 and Server 004EE730 use separate images of these queues.
template<class TimeActive, class Release>
void prune_audio_registration_lists(AudioChannelList (&lists)[3],
    AudioReferenceRingNode* volatile& ring_head, AudioReferenceRingNode* volatile& ring_tail,
    TimeActive time_active, Release release) {
    for (unsigned group = 0; group != 3; ++group) {
        auto& list = static_cast<volatile AudioChannelList&>(lists[group]);
        auto* const sentinel = reinterpret_cast<AudioChannelNode*>(&lists[group]);
        auto* node = static_cast<AudioChannelNode*>(list.previous);
        while (node != sentinel) {
            auto& fields = *static_cast<volatile AudioChannelNode*>(node);
            auto* const voice = static_cast<std::uint8_t*>(fields.payload);
            const bool remove = voice && (group == 0
                ? ((*reinterpret_cast<volatile std::int32_t*>(voice + 0x4c) == 3 &&
                      static_cast<volatile std::uint8_t*>(voice)[0x154]) ||
                      !static_cast<std::uint8_t>(time_active(voice)))
                : (*reinterpret_cast<volatile std::int32_t*>(voice + 4) <= 1 &&
                      !static_cast<std::uint8_t>(time_active(voice))));
            if (remove) {
                if (group == 0) {
                    auto* const head = static_cast<volatile AudioReferenceRingNode*>(ring_head);
                    auto* const tail = ring_tail;
                    if (head->next != tail) {
                        auto* const old = head->payload;
                        if (old != fields.payload) {
                            if (old) release(old);
                            auto* const current = fields.payload;
                            head->payload = current;
                            if (current) ++reinterpret_cast<volatile std::uint32_t*>(current)[1];
                        }
                        ring_head = static_cast<volatile AudioReferenceRingNode*>(ring_head)->next;
                    }
                }
                auto* previous = node;
                if (list.count) {
                    previous = fields.previous;
                    static_cast<volatile AudioChannelNode*>(fields.next)->previous = previous;
                    auto* const preceding = static_cast<volatile AudioChannelNode*>(fields.previous);
                    preceding->next = fields.next;
                    fields.previous = nullptr;
                    fields.next = nullptr;
                    if (auto* const payload = fields.payload) release(payload);
                    auto& pool = *static_cast<volatile AudioRegistrationNodePool*>(list.pool);
                    fields.next = pool.head;
                    pool.head = node;
                    --list.count;
                }
                node = static_cast<volatile AudioChannelNode*>(previous)->next;
            }
            node = static_cast<volatile AudioChannelNode*>(node)->previous;
        }
    }
}

extern AudioChannelList audio_registration_lists_00a6bfb8[3];
extern AudioRegistrationNodePool audio_registration_node_pool_00fa5d40;
extern std::uint8_t audio_registration_nodes_once_00fa5d30;
extern AudioReferenceRingNode audio_registration_ring_00a6bff0[64];
extern AudioReferenceRingNode audio_completed_ring_00a6bd80[64];
extern AudioReferenceRingNode* audio_completed_head_00a6bf80;
extern AudioReferenceRingNode* audio_completed_tail_00a6bf84;
extern AudioReferenceRingNode* audio_registration_head_00a6c1f0;
extern AudioReferenceRingNode* audio_registration_tail_00a6c1f4;

std::int32_t __cdecl start_audio_registration_lists_004ee260();
void __cdecl initialize_audio_registration_lists_004ee270();
std::int32_t __cdecl register_audio_registration_lists_exit_004ee310();
void __cdecl dispose_audio_registration_lists_004ee320();
void __cdecl finalize_audio_registration_nodes_004f00c0();
std::int32_t __cdecl start_audio_registration_ring_004ee6d0();
void __cdecl initialize_audio_registration_ring_004ee6e0();
std::int32_t __cdecl register_audio_registration_ring_exit_004ee730();
void __cdecl dispose_audio_registration_ring_004ee740();
std::int32_t __cdecl start_audio_completed_ring_004ee770();
void __cdecl initialize_audio_completed_ring_004ee780();
std::int32_t __cdecl register_audio_completed_ring_exit_004ee7d0();
void __cdecl dispose_audio_completed_ring_004ee7e0();

}
