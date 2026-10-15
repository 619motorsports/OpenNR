#include "audio_device_lifetime.h"

namespace nr2003::menus {

std::uint8_t __cdecl audio_device_started_004ee910() {
    return *static_cast<volatile std::uint8_t*>(&audio_started_00a6c240);
}

std::uint32_t __cdecl audio_queues_pending_004ef720() {
    auto* completed_tail = *static_cast<AudioReferenceRingNode* volatile*>(&audio_completed_tail_00a6bf84);
    auto* completed_head = *static_cast<AudioReferenceRingNode* volatile*>(&audio_completed_head_00a6bf80);
    if (completed_tail != completed_head) return 1;
    auto* registration_tail = *static_cast<AudioReferenceRingNode* volatile*>(&audio_registration_tail_00a6c1f4);
    auto* registration_head = *static_cast<AudioReferenceRingNode* volatile*>(&audio_registration_head_00a6c1f0);
    if (registration_tail != registration_head) return 1;
    return static_cast<volatile AudioChannelList*>(audio_registration_lists_00a6bfb8)->previous != audio_registration_lists_00a6bfb8;
}

void __cdecl drain_completed_audio_ring_004ef680() {
    void* retained = nullptr;
    auto* cursor = *static_cast<AudioReferenceRingNode* volatile*>(&audio_completed_tail_00a6bf84);
    while (cursor != *static_cast<AudioReferenceRingNode* volatile*>(&audio_completed_head_00a6bf80)) {
        auto* value = static_cast<volatile AudioReferenceRingNode*>(cursor)->payload;
        if (retained != value) {
            if (retained && --reinterpret_cast<volatile std::uint32_t*>(retained)[1] == 0) {
                using Destroy = void* (__fastcall*)(void*, void*, std::uint8_t);
                reinterpret_cast<Destroy>((*reinterpret_cast<void***>(retained))[0])(retained, nullptr, 1);
            }
            retained = value;
            retain_audio_voice_reference_00483be0(&retained);
            cursor = *static_cast<AudioReferenceRingNode* volatile*>(&audio_completed_tail_00a6bf84);
        }
        auto* queued = static_cast<volatile AudioReferenceRingNode*>(cursor)->payload;
        if (queued) {
            release_audio_reference_004c0e30(queued);
            static_cast<volatile AudioReferenceRingNode*>(cursor)->payload = nullptr;
            cursor = *static_cast<AudioReferenceRingNode* volatile*>(&audio_completed_tail_00a6bf84);
        }
        cursor = static_cast<volatile AudioReferenceRingNode*>(cursor)->next;
        *static_cast<AudioReferenceRingNode* volatile*>(&audio_completed_tail_00a6bf84) = cursor;
    }
    if (retained && --reinterpret_cast<volatile std::uint32_t*>(retained)[1] == 0) {
        using Destroy = void* (__fastcall*)(void*, void*, std::uint8_t);
        reinterpret_cast<Destroy>((*reinterpret_cast<void***>(retained))[0])(retained, nullptr, 1);
    }
}

void __cdecl prune_registered_audio_voices_004eec20() {
    for (std::uint32_t group = 0; group < 3; ++group) {
        auto* storage = &audio_registration_lists_00a6bfb8[group];
        auto* list = static_cast<volatile AudioChannelList*>(storage);
        auto* sentinel = reinterpret_cast<AudioChannelNode*>(storage);
        AudioChannelNode* node;
        registered_audio_list_begin_004efec0(storage, nullptr, &node);
        while (node != sentinel) {
            auto* voice = static_cast<std::uint8_t*>(static_cast<volatile AudioChannelNode*>(node)->payload);
            bool remove = false;
            bool enqueue = false;
            if (voice) {
                if (group == 0) {
                    if ((*reinterpret_cast<volatile std::int32_t*>(voice + 0x4c) == 3 &&
                        *reinterpret_cast<volatile std::uint8_t*>(voice + 0x154)) ||
                        !static_cast<std::uint8_t>(audio_voice_time_active_004f0810(voice))) {
                        remove = true;
                        enqueue = true;
                    }
                } else if (*reinterpret_cast<volatile std::int32_t*>(voice + 4) <= 1 &&
                    !static_cast<std::uint8_t>(audio_voice_time_active_004f0810(voice))) {
                    remove = true;
                    enqueue = group == 3;
                }
            }
            if (remove) {
                if (enqueue) {
                    auto* head = *static_cast<AudioReferenceRingNode* volatile*>(&audio_completed_head_00a6bf80);
                    auto* tail = *static_cast<AudioReferenceRingNode* volatile*>(&audio_completed_tail_00a6bf84);
                    if (static_cast<volatile AudioReferenceRingNode*>(head)->next != tail) {
                        auto* old = static_cast<volatile AudioReferenceRingNode*>(head)->payload;
                        auto* input = static_cast<volatile AudioChannelNode*>(node)->payload;
                        if (old != input) {
                            if (old && --reinterpret_cast<volatile std::uint32_t*>(old)[1] == 0) {
                                using Destroy = void* (__fastcall*)(void*, void*, std::uint8_t);
                                reinterpret_cast<Destroy>((*reinterpret_cast<void***>(old))[0])(old, nullptr, 1);
                            }
                            input = static_cast<volatile AudioChannelNode*>(node)->payload;
                            static_cast<volatile AudioReferenceRingNode*>(head)->payload = input;
                            if (input) ++reinterpret_cast<volatile std::uint32_t*>(input)[1];
                        }
                        head = *static_cast<AudioReferenceRingNode* volatile*>(&audio_completed_head_00a6bf80);
                        *static_cast<AudioReferenceRingNode* volatile*>(&audio_completed_head_00a6bf80) =
                            static_cast<volatile AudioReferenceRingNode*>(head)->next;
                    }
                }
                auto* previous = node;
                if (node != sentinel && list->count != 0) {
                    auto* fields = static_cast<volatile AudioChannelNode*>(node);
                    previous = fields->previous;
                    auto* next = fields->next;
                    static_cast<volatile AudioChannelNode*>(next)->previous = previous;
                    auto* preceding = fields->previous;
                    next = fields->next;
                    static_cast<volatile AudioChannelNode*>(preceding)->next = next;
                    fields->previous = nullptr;
                    fields->next = nullptr;
                    auto* value = fields->payload;
                    if (value) release_audio_reference_004c0e30(value);
                    auto* head = reinterpret_cast<AudioChannelNode* volatile*>(static_cast<std::uint8_t*>(list->pool) + 0x3000);
                    auto* first = *head;
                    fields->next = first;
                    *head = node;
                    list->count = list->count - 1;
                }
                node = static_cast<volatile AudioChannelNode*>(previous)->next;
            }
            node = static_cast<volatile AudioChannelNode*>(node)->previous;
        }
    }
}

}
