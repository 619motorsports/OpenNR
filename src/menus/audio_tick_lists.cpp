#include "audio_tick.h"

namespace nr2003::menus {

AudioChannelNode** __fastcall active_audio_list_begin_004efea0(AudioChannelList* list, void*, AudioChannelNode** output) {
    *output = static_cast<AudioChannelNode*>(static_cast<volatile AudioChannelList*>(list)->previous);
    return output;
}

AudioChannelNode** __fastcall pending_audio_list_begin_004efeb0(AudioChannelList* list, void*, AudioChannelNode** output) {
    *output = static_cast<AudioChannelNode*>(static_cast<volatile AudioChannelList*>(list)->previous);
    return output;
}

AudioChannelNode** __fastcall registered_audio_list_begin_004efec0(AudioChannelList* list, void*, AudioChannelNode** output) {
    *output = static_cast<AudioChannelNode*>(static_cast<volatile AudioChannelList*>(list)->previous);
    return output;
}

AudioRootNode** __fastcall registered_audio_root_begin_004eff30(AudioRootList* list, void*, AudioRootNode** output) {
    *output = static_cast<volatile AudioRootList*>(list)->previous;
    return output;
}

AudioChannelNode* __fastcall initialize_registered_audio_node_004eff40(AudioChannelNode* node, void*,
    void* const* input, AudioChannelNode* next, AudioChannelNode* previous) {
    auto* fields = static_cast<volatile AudioChannelNode*>(node);
    fields->next = next;
    fields->previous = previous;
    auto* value = *static_cast<void* const volatile*>(input);
    fields->payload = value;
    if (value) ++reinterpret_cast<volatile std::uint32_t*>(value)[1];
    return node;
}

AudioChannelNode** __fastcall insert_registered_audio_voice_004efed0(AudioChannelList* storage, void*,
    AudioChannelNode** output, AudioChannelNode* const* position, void* const* input) {
    auto* list = static_cast<volatile AudioChannelList*>(storage);
    auto* head = reinterpret_cast<AudioChannelNode* volatile*>(static_cast<std::uint8_t*>(list->pool) + 0x3000);
    auto* node = *head;
    if (!node) {
        *output = reinterpret_cast<AudioChannelNode*>(storage);
        return output;
    }
    auto* fields = static_cast<volatile AudioChannelNode*>(node);
    auto* next = fields->next;
    fields->next = nullptr;
    *head = next;
    fields->previous = nullptr;
    auto* value = *static_cast<void* const volatile*>(input);
    fields->payload = value;
    if (value) ++reinterpret_cast<volatile std::uint32_t*>(value)[1];
    auto* before = *static_cast<AudioChannelNode* const volatile*>(position);
    fields->previous = before;
    auto* following = static_cast<volatile AudioChannelNode*>(before)->next;
    static_cast<volatile AudioChannelNode*>(before)->next = node;
    const auto count = list->count;
    fields->next = following;
    static_cast<volatile AudioChannelNode*>(following)->previous = node;
    list->count = count + 1;
    *output = node;
    return output;
}

AudioChannelNode* __fastcall allocate_audio_priority_node_004f3bc0(AudioChannelNodeQueue* storage, void*,
    std::uint32_t, std::uint32_t, const char*) {
    auto* queue = static_cast<volatile AudioChannelNodeQueue*>(storage);
    auto* node = queue->head;
    if (node == queue->tail) return nullptr;
    queue->head = static_cast<volatile AudioChannelNode*>(node)->next;
    return node;
}

AudioChannelNode** __fastcall erase_audio_priority_node_004f3b40(AudioChannelList* storage, void*,
    AudioChannelNode** output, AudioChannelNode* node) {
    auto* list = static_cast<volatile AudioChannelList*>(storage);
    if (node == reinterpret_cast<AudioChannelNode*>(storage)) {
        *output = node;
        return output;
    }
    const auto count = list->count;
    if (!count) {
        *output = node;
        return output;
    }
    auto* fields = static_cast<volatile AudioChannelNode*>(node);
    auto* next = fields->next;
    auto* previous = fields->previous;
    fields->previous = nullptr;
    fields->next = nullptr;
    static_cast<volatile AudioChannelNode*>(next)->previous = previous;
    static_cast<volatile AudioChannelNode*>(previous)->next = next;
    auto* value = fields->payload;
    if (value && --reinterpret_cast<volatile std::uint32_t*>(value)[1] == 0) {
        using Destroy = void* (__fastcall*)(void*, void*, std::uint8_t);
        reinterpret_cast<Destroy>((*reinterpret_cast<void***>(value))[0])(value, nullptr, 1);
    }
    auto* queue = reinterpret_cast<volatile AudioChannelNodeQueue*>(static_cast<std::uint8_t*>(list->pool) + 0x3018);
    list->count = count - 1;
    auto* tail = queue->tail;
    queue->tail = node;
    static_cast<volatile AudioChannelNode*>(tail)->next = node;
    *output = previous;
    return output;
}

void __fastcall limit_audio_priority_list_004f3830(AudioChannelList* storage, void*, std::int32_t limit) {
    auto* list = static_cast<volatile AudioChannelList*>(storage);
    auto count = static_cast<std::int32_t>(list->count);
    if (count > limit) {
        auto* node = static_cast<AudioChannelNode*>(list->next);
        do {
            if (node != reinterpret_cast<AudioChannelNode*>(storage) && count != 0) {
                auto* fields = static_cast<volatile AudioChannelNode*>(node);
                auto* next = fields->next;
                auto* previous = fields->previous;
                fields->previous = nullptr;
                fields->next = nullptr;
                static_cast<volatile AudioChannelNode*>(next)->previous = previous;
                static_cast<volatile AudioChannelNode*>(previous)->next = next;
                auto* value = fields->payload;
                if (value && --reinterpret_cast<volatile std::uint32_t*>(value)[1] == 0) {
                    using Destroy = void* (__fastcall*)(void*, void*, std::uint8_t);
                    reinterpret_cast<Destroy>((*reinterpret_cast<void***>(value))[0])(value, nullptr, 1);
                }
                auto* queue = reinterpret_cast<volatile AudioChannelNodeQueue*>(static_cast<std::uint8_t*>(list->pool) + 0x3018);
                count = static_cast<std::int32_t>(static_cast<std::uint32_t>(count) - 1);
                auto* tail = queue->tail;
                static_cast<volatile AudioChannelNode*>(tail)->next = node;
                queue->tail = node;
            }
        } while (count > limit);
        list->count = static_cast<std::uint32_t>(count);
    }
    *reinterpret_cast<volatile std::int32_t*>(reinterpret_cast<std::uint8_t*>(storage) + 0x10) = limit;
}

void __fastcall remove_audio_priority_voice_004f3ab0(AudioChannelList* storage, void*, void* const* input) {
    auto* list = static_cast<volatile AudioChannelList*>(storage);
    auto* node = static_cast<AudioChannelNode*>(list->previous);
    auto* sentinel = reinterpret_cast<AudioChannelNode*>(storage);
    if (node == sentinel) return;
    auto* sought = *static_cast<void* const volatile*>(input);
    while (node != sentinel) {
        auto* fields = static_cast<volatile AudioChannelNode*>(node);
        if (fields->payload == sought) {
            const auto count = list->count;
            if (count) {
                auto* next = fields->next;
                auto* previous = fields->previous;
                static_cast<volatile AudioChannelNode*>(next)->previous = previous;
                previous = fields->previous;
                next = fields->next;
                static_cast<volatile AudioChannelNode*>(previous)->next = next;
                fields->previous = nullptr;
                fields->next = nullptr;
                auto* value = fields->payload;
                if (value && --reinterpret_cast<volatile std::uint32_t*>(value)[1] == 0) {
                    using Destroy = void* (__fastcall*)(void*, void*, std::uint8_t);
                    reinterpret_cast<Destroy>((*reinterpret_cast<void***>(value))[0])(value, nullptr, 1);
                }
                auto* queue = reinterpret_cast<volatile AudioChannelNodeQueue*>(static_cast<std::uint8_t*>(list->pool) + 0x3018);
                list->count = count - 1;
                auto* tail = queue->tail;
                queue->tail = node;
                static_cast<volatile AudioChannelNode*>(tail)->next = node;
            }
            return;
        }
        node = fields->previous;
    }
}

}
