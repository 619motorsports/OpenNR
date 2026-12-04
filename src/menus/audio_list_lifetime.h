#pragma once

#include "audio_channel_lifetime.h"

#include <type_traits>

namespace nr2003::menus {

#pragma pack(push, 1)
template <class Node>
struct AudioLinkFields { Node* next; Node* previous; };
#pragma pack(pop)

template <class Node>
auto& audio_links(Node* node) {
    return *reinterpret_cast<volatile AudioLinkFields<Node>*>(node);
}

template <class Pool>
void initialize_audio_node_pool(Pool& storage) {
    auto& pool = static_cast<volatile Pool&>(storage);
    using Node = std::remove_pointer_t<decltype(Pool::begin)>;
    auto cursor = reinterpret_cast<std::uintptr_t>(storage.nodes);
    const auto end = cursor + sizeof(storage.nodes);
    std::uint32_t stride = sizeof(Node);
    pool.begin = storage.nodes;
    pool.bytes = sizeof(storage.nodes);
    pool.stride = stride;
    do {
        audio_links(reinterpret_cast<Node*>(cursor)).next = reinterpret_cast<Node*>(cursor + stride);
        stride = pool.stride;
        cursor += stride;
    } while (cursor < end);
    audio_links(reinterpret_cast<Node*>(cursor - stride)).next = nullptr;
    pool.head = pool.begin;
}

template <auto Register, auto Finish, class List, class Pool>
void initialize_audio_lists(List (&lists)[3], Pool& storage, volatile std::uint8_t& guard) {
    for (auto& list_storage : lists) {
        const auto flags = guard;
        auto& list = static_cast<volatile List&>(list_storage);
        auto* const sentinel = reinterpret_cast<decltype(List::next)>(&list_storage);
        list.next = sentinel;
        list.previous = sentinel;
        list.count = 0;
        if ((flags & 1) == 0) {
            guard = flags | 1;
            initialize_audio_node_pool(storage);
            Register(Finish);
        }
        list.pool = &storage;
    }
}

template <class Pool, auto Payload, auto Release, class List>
void dispose_audio_lists(List (&lists)[3]) {
    using Node = std::remove_pointer_t<decltype(Pool::begin)>;
    for (unsigned i = 3; i != 0; --i) {
        auto& list = static_cast<volatile List&>(lists[i - 1]);
        auto* const sentinel = reinterpret_cast<Node*>(&lists[i - 1]);
        auto* current = static_cast<Node*>(list.previous);
        while (current != sentinel) {
            if (!list.count) continue;
            auto& node = *static_cast<volatile Node*>(current);
            auto* const previous = node.previous;
            auto* const next = node.next;
            audio_links(next).previous = previous;
            auto* const preceding = node.previous;
            audio_links(preceding).next = node.next;
            node.previous = nullptr;
            node.next = nullptr;
            if (auto* value = node.*Payload) Release(value);
            auto& pool = *static_cast<volatile Pool*>(list.pool);
            node.next = pool.head;
            pool.head = current;
            list.count = list.count - 1;
            current = previous;
        }
    }
}

inline void initialize_audio_node_queue(AudioChannelNodeQueue& storage) {
    auto& queue = static_cast<volatile AudioChannelNodeQueue&>(storage);
    auto* const begin = queue.begin;
    auto cursor = reinterpret_cast<std::uintptr_t>(begin);
    const auto end = cursor + queue.bytes;
    if (cursor < end) {
        const auto stride = queue.stride;
        do {
            const auto next = cursor + stride;
            audio_links(reinterpret_cast<AudioChannelNode*>(cursor)).next = reinterpret_cast<AudioChannelNode*>(next);
            cursor = next;
        } while (cursor < end);
    }
    auto* const last = reinterpret_cast<AudioChannelNode*>(cursor - queue.stride);
    queue.head = begin;
    queue.tail = last;
    audio_links(last).next = nullptr;
}

template <auto Register, auto FinishPool, auto FinishQueue>
void initialize_audio_channel_lists(AudioChannelRecord (&records)[256], AudioChannelNodePool& pool,
    volatile std::uint8_t& pool_guard, AudioChannelQueuePool& queue_pool, volatile std::uint8_t& queue_guard) {
    for (auto& storage : records) {
        auto& record = static_cast<volatile AudioChannelRecord&>(storage);
        const auto pool_flags = pool_guard;
        auto* const active = &storage.active;
        record.active.next = active;
        record.active.previous = active;
        record.active.count = 0;
        if ((pool_flags & 1) == 0) {
            pool_guard = pool_flags | 1;
            initialize_audio_node_pool(pool);
            Register(FinishPool);
        }
        auto* const pending = &storage.pending;
        record.active.pool = &pool;
        record.pending.previous = pending;
        record.pending.count = 0;
        record.pending.next = pending;
        const auto queue_flags = queue_guard;
        if ((queue_flags & 1) == 0) {
            auto& queue = static_cast<volatile AudioChannelNodeQueue&>(queue_pool.queue);
            queue.begin = queue_pool.nodes;
            queue_guard = queue_flags | 1;
            queue.bytes = sizeof(queue_pool.nodes);
            queue.stride = sizeof(AudioChannelNode);
            initialize_audio_node_queue(queue_pool.queue);
            Register(FinishQueue);
        }
        record.pending.pool = &queue_pool;
        record.field_30 = 0;
    }
}

inline void append_audio_queue_node(AudioChannelNodeQueue& storage, AudioChannelNode* node) {
    auto& queue = static_cast<volatile AudioChannelNodeQueue&>(storage);
    auto* const tail = queue.tail;
    queue.tail = node;
    audio_links(tail).next = node;
}

template <auto ReleasePending>
void dispose_audio_channel_lists(AudioChannelRecord (&records)[256]) {
    for (unsigned i = 256; i != 0; --i) {
        auto& record = records[i - 1];
        auto& pending = static_cast<volatile AudioChannelList&>(record.pending);
        auto* sentinel = reinterpret_cast<AudioChannelNode*>(&record.pending);
        auto* current = static_cast<AudioChannelNode*>(pending.previous);
        while (current != sentinel) {
            if (!pending.count) continue;
            auto& node = *static_cast<volatile AudioChannelNode*>(current);
            auto* const previous = node.previous;
            auto* const next = node.next;
            auto* const back = node.previous;
            node.previous = nullptr;
            audio_links(next).previous = back;
            node.next = nullptr;
            audio_links(back).next = next;
            ReleasePending(&current->payload);
            append_audio_queue_node(static_cast<AudioChannelQueuePool*>(pending.pool)->queue, current);
            pending.count = pending.count - 1;
            current = previous;
        }

        auto& active = static_cast<volatile AudioChannelList&>(record.active);
        sentinel = reinterpret_cast<AudioChannelNode*>(&record.active);
        current = static_cast<AudioChannelNode*>(active.previous);
        while (current != sentinel) {
            const auto count = active.count;
            if (!count) continue;
            auto& node = *static_cast<volatile AudioChannelNode*>(current);
            auto* const previous = node.previous;
            auto* const next = node.next;
            audio_links(next).previous = previous;
            auto* const back = node.previous;
            audio_links(back).next = node.next;
            auto& pool = *static_cast<volatile AudioChannelNodePool*>(active.pool);
            node.previous = nullptr;
            node.next = nullptr;
            auto* const head = pool.head;
            active.count = count - 1;
            node.next = head;
            pool.head = current;
            current = previous;
        }
    }
}

}
