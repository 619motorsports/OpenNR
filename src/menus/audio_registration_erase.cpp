#include "audio_device_lifetime.h"

namespace nr2003::menus {

AudioChannelNode* __fastcall allocate_registered_audio_node_004eff80(AudioChannelNode** head, void*,
    std::uint32_t, std::uint32_t, const char*) {
    auto* node = *static_cast<AudioChannelNode* volatile*>(head);
    if (node) *static_cast<AudioChannelNode* volatile*>(head) = static_cast<volatile AudioChannelNode*>(node)->next;
    return node;
}

AudioChannelNode** __fastcall erase_registered_audio_node_004efda0(AudioChannelList* storage, void*,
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
    static_cast<volatile AudioChannelNode*>(next)->previous = previous;
    auto* preceding = fields->previous;
    next = fields->next;
    static_cast<volatile AudioChannelNode*>(preceding)->next = next;
    fields->previous = nullptr;
    fields->next = nullptr;
    auto* value = fields->payload;
    if (value && --reinterpret_cast<volatile std::uint32_t*>(value)[1] == 0) {
        using Destroy = void* (__fastcall*)(void*, void*, std::uint8_t);
        reinterpret_cast<Destroy>((*reinterpret_cast<void***>(value))[0])(value, nullptr, 1);
    }
    auto* head = reinterpret_cast<AudioChannelNode* volatile*>(static_cast<std::uint8_t*>(list->pool) + 0x3000);
    list->count = count - 1;
    auto* first = *head;
    *head = node;
    fields->next = first;
    *output = previous;
    return output;
}

AudioRootNode** __fastcall erase_registered_audio_root_004efe20(AudioRootList* storage, void*,
    AudioRootNode** output, AudioRootNode* node) {
    auto* list = static_cast<volatile AudioRootList*>(storage);
    if (node == reinterpret_cast<AudioRootNode*>(storage)) {
        *output = node;
        return output;
    }
    const auto count = list->count;
    if (!count) {
        *output = node;
        return output;
    }
    auto* fields = static_cast<volatile AudioRootNode*>(node);
    auto* next = fields->next;
    auto* previous = fields->previous;
    static_cast<volatile AudioRootNode*>(next)->previous = previous;
    auto* preceding = fields->previous;
    next = fields->next;
    static_cast<volatile AudioRootNode*>(preceding)->next = next;
    fields->previous = nullptr;
    fields->next = nullptr;
    auto* root = fields->root;
    if (root && --static_cast<volatile AudioRoot*>(root)->references == 0) {
        using Destroy = void* (__fastcall*)(AudioRoot*, void*, std::uint8_t);
        reinterpret_cast<Destroy>(static_cast<volatile AudioRoot*>(root)->table[0])(root, nullptr, 1);
    }
    auto* pool = static_cast<volatile AudioRootNodePool*>(list->pool);
    list->count = count - 1;
    auto* first = pool->head;
    pool->head = node;
    fields->next = first;
    *output = previous;
    return output;
}

}
