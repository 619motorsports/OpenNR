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
    prune_audio_registration_lists(audio_registration_lists_00a6bfb8,
        audio_completed_head_00a6bf80, audio_completed_tail_00a6bf84,
        audio_voice_time_active_004f0810, release_audio_reference_004c0e30);
}

}
