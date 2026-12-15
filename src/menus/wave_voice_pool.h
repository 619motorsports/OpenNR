#pragma once
#include "../platform/msvc_alias.h"

#include "wave_voice.h"

namespace nr2003::menus {

struct WaveVoicePoolStorage {
    WaveVoicePool pool;
    std::uint8_t* begin;
    std::uint32_t bytes;
    std::uint32_t stride;
    std::uint8_t entries[0x11400];
};
NR_ASSERT_LAYOUT_32((offsetof(WaveVoicePoolStorage, entries) == 0x14), "");
NR_ASSERT_LAYOUT_32((sizeof(WaveVoicePoolStorage) == 0x11414), "");

template <std::uint32_t Stride, class Storage>
void initialize_wave_pool_links(volatile Storage& storage) {
    const auto base = reinterpret_cast<std::uintptr_t>(&storage);
    auto cursor = base + offsetof(Storage, entries);
    const auto end = base + sizeof(Storage);
    std::uint32_t stride = Stride;
    storage.begin = reinterpret_cast<std::uint8_t*>(cursor);
    storage.bytes = sizeof storage.entries;
    storage.stride = stride;
    do {
        *reinterpret_cast<volatile std::uintptr_t*>(cursor) = cursor + stride;
        stride = storage.stride;
        cursor += stride;
    } while (cursor < end);
    cursor -= stride;
    *reinterpret_cast<volatile std::uintptr_t*>(cursor) = 0;
    storage.pool.first = storage.begin;
    storage.pool.last = reinterpret_cast<void*>(cursor);
}

template <class Item, class Pool>
Item* pop_wave_pool_item(volatile Pool& pool) {
    auto* const first = pool.first;
    if (first == pool.last) return nullptr;
    pool.first = *reinterpret_cast<void* volatile*>(first);
    return static_cast<Item*>(first);
}

template <class Item, class Pool>
void return_wave_pool_item(volatile Pool& pool, Item* item) {
    auto* const last = pool.last;
    pool.last = item;
    *reinterpret_cast<Item* volatile*>(last) = item;
}

extern WaveVoicePoolStorage wave_voice_storage_00a57438;

void __cdecl initialize_voice_pool_004ed270();
void __cdecl bind_voice_pool_004ed2f0();
void __cdecl free_wave_voice_004f21b0(WaveVoice*, std::uint32_t);
void check_wave_voice_pool();

}
