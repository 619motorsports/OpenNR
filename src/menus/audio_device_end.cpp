#include "audio_device_lifetime.h"

namespace nr2003::menus {

void __cdecl end_audio_device_004ee920() {
    for (std::uint32_t index = 0; index < 3; ++index) {
        auto* list = &audio_registration_lists_00a6bfb8[index];
        AudioChannelNode* node;
        registered_audio_list_begin_004efec0(list, nullptr, &node);
        while (node != reinterpret_cast<AudioChannelNode*>(list)) {
            AudioChannelNode* output;
            node = *erase_registered_audio_node_004efda0(list, nullptr, &output, node);
        }
        auto* roots = &audio_root_lists_00a6bf88[index];
        AudioRootNode* root_node;
        registered_audio_root_begin_004eff30(roots, nullptr, &root_node);
        while (root_node != reinterpret_cast<AudioRootNode*>(roots)) {
            AudioRootNode* output;
            root_node = *erase_registered_audio_root_004efe20(roots, nullptr, &output, root_node);
        }
    }
    void* retained = nullptr;
    auto* cursor = *static_cast<AudioReferenceRingNode* volatile*>(&audio_registration_tail_00a6c1f4);
    while (cursor != *static_cast<AudioReferenceRingNode* volatile*>(&audio_registration_head_00a6c1f0)) {
        assign_audio_voice_reference_004f0000(&retained, nullptr, &cursor->payload);
        void* empty = nullptr;
        retain_audio_voice_reference_00483be0(&empty);
        cursor = *static_cast<AudioReferenceRingNode* volatile*>(&audio_registration_tail_00a6c1f4);
        assign_audio_voice_reference_004f0000(&cursor->payload, nullptr, &empty);
        release_audio_channel_reference_004f0040(&empty);
        cursor = *static_cast<AudioReferenceRingNode* volatile*>(&audio_registration_tail_00a6c1f4);
        cursor = static_cast<volatile AudioReferenceRingNode*>(cursor)->next;
        *static_cast<AudioReferenceRingNode* volatile*>(&audio_registration_tail_00a6c1f4) = cursor;
    }
    std::int32_t index = 0;
    if (*static_cast<volatile std::int32_t*>(&audio_channel_count_00a6c1f8) > 0) {
        for (;;) {
            const auto offset = static_cast<std::uint32_t>(index) * 53u + 0x10u;
            auto* storage = reinterpret_cast<AudioChannelList*>(reinterpret_cast<std::uintptr_t>(audio_channels_00a68880) + offset);
            auto* list = static_cast<volatile AudioChannelList*>(storage);
            auto* sentinel = reinterpret_cast<AudioChannelNode*>(storage);
            if (list->count != 0) {
                do {
                    auto* node = static_cast<AudioChannelNode*>(list->previous);
                    if (node != sentinel) {
                        auto* value = static_cast<volatile AudioChannelNode*>(node)->payload;
                        if (value) {
                            using Destroy = void* (__fastcall*)(void*, void*, std::uint8_t);
                            reinterpret_cast<Destroy>((*reinterpret_cast<void***>(value))[0])(value, nullptr, 1);
                        }
                        if (node != sentinel) {
                            const auto count = list->count;
                            if (count != 0) {
                                auto* fields = static_cast<volatile AudioChannelNode*>(node);
                                auto* next = fields->next;
                                auto* previous = fields->previous;
                                static_cast<volatile AudioChannelNode*>(next)->previous = previous;
                                previous = fields->previous;
                                next = fields->next;
                                static_cast<volatile AudioChannelNode*>(previous)->next = next;
                                auto* head = reinterpret_cast<AudioChannelNode* volatile*>(static_cast<std::uint8_t*>(list->pool) + 0x300);
                                fields->previous = nullptr;
                                fields->next = nullptr;
                                auto* first = *head;
                                list->count = count - 1;
                                fields->next = first;
                                *head = node;
                            }
                        }
                    }
                } while (list->count != 0);
            }
            const auto limit = *static_cast<volatile std::int32_t*>(&audio_channel_count_00a6c1f8);
            index = static_cast<std::int32_t>(static_cast<std::uint32_t>(index) + 1);
            if (index >= limit) break;
        }
    }
    reset_audio_channel_capacity_004efc60(0);
    auto* backend = *static_cast<AudioBackend* volatile*>(&audio_backend_00a6c244);
    if (backend) {
        using Dispose = void (__fastcall*)(AudioBackend*);
        reinterpret_cast<Dispose>((*reinterpret_cast<void***>(backend))[0])(backend);
    }
    auto* root = *static_cast<AudioRoot* volatile*>(&audio_root_current_00a6bfe8);
    *static_cast<AudioBackend* volatile*>(&audio_backend_00a6c244) = nullptr;
    if (root) {
        release_audio_reference_004c0e30(root);
        *static_cast<AudioRoot* volatile*>(&audio_root_current_00a6bfe8) = nullptr;
        retain_audio_root_reference_004f0120(reinterpret_cast<void**>(&audio_root_current_00a6bfe8));
    }
    *static_cast<volatile std::uint8_t*>(&audio_started_00a6c240) = 0;
    release_audio_channel_reference_004f0040(&retained);
}

}
