#include "audio_tick.h"
#include "../network/socket_service.h"

namespace nr2003::server {
extern std::uint8_t audio_started_00a6b2b0;
extern unsigned char server_zero_state_00760000[0x84f000];
extern menus::AudioRoot* audio_root_current_00a6b058;
extern menus::AudioRootList audio_root_lists_00a6aff8[3];
extern menus::AudioChannelList audio_registration_lists_00a6b028[3];
extern menus::AudioReferenceRingNode* audio_registration_head_00a6b260;
extern menus::AudioReferenceRingNode* audio_registration_tail_00a6b264;

std::int32_t __cdecl task_get_rate_005f7760();
void __cdecl update_audio_backend_mode_004ef290();
void __cdecl update_audio_channel_mode_004ef840();
void __cdecl process_audio_channels_004ee870(std::int32_t, menus::AudioRoot*);
void __fastcall retain_audio_voice_reference_00483bb0(void**);
void** __fastcall initialize_audio_voice_reference_004efaf0(void**, void*, void*);
void** __fastcall assign_audio_voice_reference_004efb10(void**, void*, void* const*);
void __fastcall release_audio_channel_reference_004efb50(void**);
void __fastcall retain_audio_root_reference_004efc30(menus::AudioRoot**);
void __fastcall release_audio_root_reference_004efb90(menus::AudioRoot**);
menus::AudioChannelNode** __fastcall registered_audio_list_begin_004ef9d0(
    menus::AudioChannelList*, void*, menus::AudioChannelNode**);
menus::AudioChannelNode** __fastcall insert_registered_audio_voice_004ef9e0(
    menus::AudioChannelList*, void*, menus::AudioChannelNode**, menus::AudioChannelNode* const*, void* const*);
menus::AudioRootNode** __fastcall registered_audio_root_begin_004efa40(
    menus::AudioRootList*, void*, menus::AudioRootNode**);
}

namespace nr2003 {
namespace {
using namespace menus;

std::int32_t clock_step(std::int32_t rate) {
    std::int32_t step = 1, remainder;
    // Keep the hardware divide fault if the scheduler rate is zero.
    __asm__ volatile("cltd; idivl %2" : "+a"(step), "=&d"(remainder) : "r"(rate) : "cc");
    return step;
}

template<auto Assign, auto Initialize, auto Release, auto Begin, auto Insert>
void drain_registrations(void*& voice, AudioReferenceRingNode* volatile& head,
    AudioReferenceRingNode* volatile& tail, AudioChannelList* list) {
    for (;;) {
        auto* node = tail;
        if (node == head) break;
        Assign(&voice, nullptr, &node->payload);

        void* empty;
        Initialize(&empty, nullptr, nullptr);
        Assign(&tail->payload, nullptr, &empty);
        Release(&empty);
        tail = static_cast<volatile AudioReferenceRingNode*>(tail)->next;

        AudioChannelNode* nodePosition;
        AudioChannelNode* inserted;
        Begin(list, nullptr, &nodePosition);
        Insert(list, nullptr, &inserted, &nodePosition, &voice);
    }
}

template<class Root, auto Release>
AudioRootNode* remove_expired_root(AudioRootList& list, AudioRootNode* node) {
    auto& live = static_cast<volatile AudioRootList&>(list);
    auto* previous = node;
    if (live.count) {
        auto& links = *static_cast<volatile AudioRootNode*>(node);
        previous = links.previous;
        static_cast<volatile AudioRootNode*>(links.next)->previous = previous;
        static_cast<volatile AudioRootNode*>(links.previous)->next = links.next;
        links.previous = nullptr;
        links.next = nullptr;
        Release(reinterpret_cast<Root**>(&node->root));
        auto& pool = *static_cast<volatile AudioRootNodePool*>(live.pool);
        links.next = pool.head;
        pool.head = node;
        --live.count;
    }
    return static_cast<volatile AudioRootNode*>(previous)->next;
}

template<auto Begin, auto Retain, auto Release, class Root>
std::int32_t choose_audio_root(Root*& selected, AudioRootList (&lists)[3], std::int32_t group) {
    float bestGain = 0.0f;
    for (std::int32_t index = 0; index < 3; ++index) {
        auto& list = lists[index];
        auto* sentinel = reinterpret_cast<AudioRootNode*>(&list);
        AudioRootNode* node;
        Begin(&list, nullptr, &node);
        while (node != sentinel) {
            auto& links = *static_cast<volatile AudioRootNode*>(node);
            auto* root = static_cast<volatile AudioRoot*>(links.root);
            if (root) {
                if (static_cast<std::int32_t>(root->references) <= 1) {
                    node = remove_expired_root<Root, Release>(list, node);
                } else if (root->gain > bestGain) {
                    bestGain = root->gain;
                    if (selected != root) {
                        Release(&selected);
                        selected = links.root;
                        Retain(&selected);
                    }
                    group = index;
                }
            }
            node = static_cast<volatile AudioRootNode*>(node)->previous;
        }
    }
    return group;
}

}

#if !defined(NR2003_SERVER_AUDIO)
namespace menus {

// Main 004EF3F0.
void __cdecl update_audio_tick_004ef3f0() {
    if (!static_cast<volatile std::uint8_t&>(audio_started_00a6c240)) return;
    const auto step = clock_step(network::task_rate_005f7c50());
    auto& clock = *reinterpret_cast<volatile double*>(sound_bank_clock_00a6c238);
    clock = static_cast<double>(static_cast<long double>(step) + clock);

    update_audio_backend_mode_004ef780();
    update_audio_channel_mode_004efd30();
    reconcile_audio_channel_buffers_004efc90(0);
    void* queuedVoice = nullptr;
    retain_audio_voice_reference_00483be0(&queuedVoice);
    drain_registrations<assign_audio_voice_reference_004f0000, initialize_audio_voice_reference_004effe0,
        release_audio_channel_reference_004f0040, registered_audio_list_begin_004efec0,
        insert_registered_audio_voice_004efed0>(queuedVoice, audio_registration_head_00a6c1f0,
            audio_registration_tail_00a6c1f4, audio_registration_lists_00a6bfb8);

    void* selected = static_cast<AudioRoot* volatile&>(audio_root_current_00a6bfe8);
    retain_audio_root_reference_004f0120(&selected);
    const auto group = choose_audio_root<registered_audio_root_begin_004eff30, retain_audio_root_reference_004f0120,
        release_audio_root_reference_004f0080>(selected, audio_root_lists_00a6bf88,
            *reinterpret_cast<const volatile std::int32_t*>(audio_current_group_00a6c248));
    auto& liveBackend = static_cast<AudioBackend* volatile&>(audio_backend_00a6c244);
    if (auto* backend = liveBackend) {
        using Begin = void (__thiscall*)(AudioBackend*, void**);
        reinterpret_cast<Begin>((*reinterpret_cast<void***>(backend))[2])(backend, &selected);
    }
    retain_audio_root_reference_004f0120(&selected);
    process_audio_channels_004eed60(group, static_cast<AudioRoot*>(selected));
    if (auto* backend = liveBackend) {
        using End = void (__thiscall*)(AudioBackend*);
        reinterpret_cast<End>((*reinterpret_cast<void***>(backend))[3])(backend);
    }
    release_audio_root_reference_004f0080(&selected);
    release_audio_channel_reference_004f0040(&queuedVoice);
}

}

#else
namespace server {

// Server 004EEF00..004EF184.
void __cdecl update_audio_tick_004eef00() {
    if (!static_cast<volatile std::uint8_t&>(audio_started_00a6b2b0)) return;
    const auto step = clock_step(task_get_rate_005f7760());
    auto& clock = *reinterpret_cast<volatile double*>(server_zero_state_00760000 + (0x00a6b2a8 - 0x00760000));
    clock = static_cast<double>(static_cast<long double>(step) + clock);

    update_audio_backend_mode_004ef290();
    update_audio_channel_mode_004ef840();
    reconcile_audio_channel_buffers_004ef7a0(0);
    void* queuedVoice = nullptr;
    retain_audio_voice_reference_00483bb0(&queuedVoice);
    drain_registrations<assign_audio_voice_reference_004efb10, initialize_audio_voice_reference_004efaf0,
        release_audio_channel_reference_004efb50, registered_audio_list_begin_004ef9d0,
        insert_registered_audio_voice_004ef9e0>(queuedVoice, audio_registration_head_00a6b260,
            audio_registration_tail_00a6b264, audio_registration_lists_00a6b028);

    auto* selected = static_cast<AudioRoot* volatile&>(audio_root_current_00a6b058);
    retain_audio_root_reference_004efc30(&selected);
    const auto group = choose_audio_root<registered_audio_root_begin_004efa40, retain_audio_root_reference_004efc30,
        release_audio_root_reference_004efb90>(selected, audio_root_lists_00a6aff8,
            *reinterpret_cast<const volatile std::int32_t*>(server_zero_state_00760000 + (0x00a6b2b8 - 0x00760000)));
    auto& liveBackend = static_cast<AudioBackend* volatile&>(audio_backend_00a6b2b4);
    if (auto* backend = liveBackend) {
        using Begin = void (__thiscall*)(AudioBackend*, AudioRoot**);
        reinterpret_cast<Begin>(backend->table[2])(backend, &selected);
    }
    retain_audio_root_reference_004efc30(&selected);
    process_audio_channels_004ee870(group, selected);
    if (auto* backend = liveBackend) {
        using End = void (__thiscall*)(AudioBackend*);
        reinterpret_cast<End>(backend->table[3])(backend);
    }
    release_audio_root_reference_004efb90(&selected);
    release_audio_channel_reference_004efb50(&queuedVoice);
}

}
#endif
}
