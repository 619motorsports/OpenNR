#include "audio_tick.h"

#if !defined(NR2003_SERVER_AUDIO)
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
#endif

// These stock bodies are byte-identical, with no image-relative references.
#if defined(NR2003_SERVER_AUDIO)
namespace nr2003::server {

using menus::AudioChannelList;
using menus::AudioChannelNode;
using menus::AudioRegistrationNodePool;

AudioChannelNode** __fastcall insert_registered_audio_voice_004ef9e0(AudioChannelList* storage, void*,
#else

AudioChannelNode** __fastcall insert_registered_audio_voice_004efed0(AudioChannelList* storage, void*,
#endif
    AudioChannelNode** output, AudioChannelNode* const* position, void* const* input) {
    auto* list = static_cast<volatile AudioChannelList*>(storage);
    auto& head = static_cast<volatile AudioRegistrationNodePool*>(list->pool)->head;
    auto* node = head;
    if (!node) {
        *output = reinterpret_cast<AudioChannelNode*>(storage);
        return output;
    }
    auto* fields = static_cast<volatile AudioChannelNode*>(node);
    auto* next = fields->next;
    fields->next = nullptr;
    head = next;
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

}

namespace nr2003 {
namespace {

using menus::AudioChannelList;
using menus::AudioChannelNode;
using menus::AudioChannelNodeQueue;
using menus::AudioChannelQueuePool;

volatile AudioChannelNodeQueue& priority_queue(const volatile AudioChannelList& list) {
    return static_cast<volatile AudioChannelQueuePool*>(list.pool)->queue;
}

volatile std::int32_t& priority_capacity(AudioChannelList* storage) {
    // The capacity word immediately follows the pending list in the channel record.
    return *reinterpret_cast<volatile std::int32_t*>(
        reinterpret_cast<std::uint8_t*>(storage) + sizeof(AudioChannelList));
}

void release_priority_payload(void* value) {
    if (value && --reinterpret_cast<volatile std::uint32_t*>(value)[1] == 0) {
        using Destroy = void* (__fastcall*)(void*, void*, std::uint32_t);
        reinterpret_cast<Destroy>((*reinterpret_cast<void***>(value))[0])(value, nullptr, 1);
    }
}

AudioChannelNode* detach_priority_node(volatile AudioChannelNode& fields) {
    auto* next = fields.next;
    auto* previous = fields.previous;
    fields.previous = nullptr;
    fields.next = nullptr;
    static_cast<volatile AudioChannelNode*>(next)->previous = previous;
    static_cast<volatile AudioChannelNode*>(previous)->next = next;
    return previous;
}

AudioChannelNode* allocate_priority_node(AudioChannelNodeQueue* storage) {
    auto& queue = *static_cast<volatile AudioChannelNodeQueue*>(storage);
    auto* node = queue.head;
    if (node == queue.tail) return nullptr;
    queue.head = static_cast<volatile AudioChannelNode*>(node)->next;
    return node;
}

void recycle_priority_node(volatile AudioChannelList& list, std::uint32_t old_count, AudioChannelNode* node) {
    auto& queue = priority_queue(list);
    list.count = old_count - 1;
    auto* tail = queue.tail;
    queue.tail = node;
    static_cast<volatile AudioChannelNode*>(tail)->next = node;
}

AudioChannelNode** erase_priority_node(AudioChannelList* storage, AudioChannelNode** output, AudioChannelNode* node) {
    auto& list = *static_cast<volatile AudioChannelList*>(storage);
    auto* previous = node;
    if (node != reinterpret_cast<AudioChannelNode*>(storage)) {
        const auto count = list.count;
        if (count) {
            auto& fields = *static_cast<volatile AudioChannelNode*>(node);
            previous = detach_priority_node(fields);
            release_priority_payload(fields.payload);
            recycle_priority_node(list, count, node);
        }
    }
    *static_cast<AudioChannelNode* volatile*>(output) = previous;
    return output;
}

void limit_priority_list(AudioChannelList* storage, std::int32_t limit) {
    auto& list = *static_cast<volatile AudioChannelList*>(storage);
    auto count = static_cast<std::int32_t>(list.count);
    if (count > limit) {
        auto* const node = static_cast<AudioChannelNode*>(list.next);
        auto* const sentinel = reinterpret_cast<AudioChannelNode*>(storage);
        // The stock loop keeps its first node and local count even across
        // destruction. A sentinel or zero count does not advance the loop.
        do {
            if (node != sentinel && count != 0) {
                auto& fields = *static_cast<volatile AudioChannelNode*>(node);
                detach_priority_node(fields);
                release_priority_payload(fields.payload);
                auto& queue = priority_queue(list);
                count = static_cast<std::int32_t>(static_cast<std::uint32_t>(count) - 1);
                auto* tail = queue.tail;
                static_cast<volatile AudioChannelNode*>(tail)->next = node;
                queue.tail = node;
            } else {
                __asm { nop }
            }
        } while (count > limit);
        list.count = static_cast<std::uint32_t>(count);
    }
    priority_capacity(storage) = limit;
}

void remove_priority_voice(AudioChannelList* storage, void* const* input) {
    auto& list = *static_cast<volatile AudioChannelList*>(storage);
    auto* node = static_cast<AudioChannelNode*>(list.previous);
    auto* const sentinel = reinterpret_cast<AudioChannelNode*>(storage);
    if (node == sentinel) return;
    auto* const sought = *static_cast<void* const volatile*>(input);
    do {
        auto& fields = *static_cast<volatile AudioChannelNode*>(node);
        if (fields.payload == sought) {
            const auto count = list.count;
            if (count) {
                auto* next = fields.next;
                auto* previous = fields.previous;
                static_cast<volatile AudioChannelNode*>(next)->previous = previous;
                previous = fields.previous;
                next = fields.next;
                static_cast<volatile AudioChannelNode*>(previous)->next = next;
                fields.previous = nullptr;
                fields.next = nullptr;
                release_priority_payload(fields.payload);
                // A destructor can reenter: use the old count but reload the pool.
                recycle_priority_node(list, count, node);
            }
            return;
        }
        node = fields.previous;
    } while (node != sentinel);
}

} // namespace

#if !defined(NR2003_SERVER_AUDIO)
namespace menus {

AudioChannelNode* __fastcall allocate_audio_priority_node_004f3bc0(AudioChannelNodeQueue* storage, void*,
    std::uint32_t, std::uint32_t, const char*) {
    return allocate_priority_node(storage);
}

AudioChannelNode** __fastcall erase_audio_priority_node_004f3b40(AudioChannelList* storage, void*,
    AudioChannelNode** output, AudioChannelNode* node) {
    return erase_priority_node(storage, output, node);
}

void __fastcall limit_audio_priority_list_004f3830(AudioChannelList* storage, void*, std::int32_t limit) {
    limit_priority_list(storage, limit);
}

void __fastcall remove_audio_priority_voice_004f3ab0(AudioChannelList* storage, void*, void* const* input) {
    remove_priority_voice(storage, input);
}

}
#else
namespace server {

AudioChannelNode** __fastcall pending_audio_list_begin_004ef9c0(AudioChannelList* storage, void*, AudioChannelNode** output) {
    *static_cast<AudioChannelNode* volatile*>(output) =
        static_cast<AudioChannelNode*>(static_cast<volatile AudioChannelList*>(storage)->previous);
    return output;
}

AudioChannelNode* __fastcall initialize_registered_audio_node_004efa50(AudioChannelNode* node, void*,
    void* const* input, AudioChannelNode* next, AudioChannelNode* previous) {
    auto& fields = *static_cast<volatile AudioChannelNode*>(node);
    fields.next = next;
    fields.previous = previous;
    auto* value = *static_cast<void* const volatile*>(input);
    fields.payload = value;
    if (value) ++reinterpret_cast<volatile std::uint32_t*>(value)[1];
    return node;
}

AudioChannelNode* __fastcall allocate_audio_priority_node_004f36d0(AudioChannelNodeQueue* storage, void*,
    std::uint32_t, std::uint32_t, const char*) {
    return allocate_priority_node(storage);
}

AudioChannelNode** __fastcall erase_audio_priority_node_004f3650(AudioChannelList* storage, void*,
    AudioChannelNode** output, AudioChannelNode* node) {
    return erase_priority_node(storage, output, node);
}

void __fastcall limit_audio_priority_list_004f3340(AudioChannelList* storage, void*, std::int32_t limit) {
    limit_priority_list(storage, limit);
}

void __fastcall remove_audio_priority_voice_004f35c0(AudioChannelList* storage, void*, void* const* input) {
    remove_priority_voice(storage, input);
}

}
#endif

}
