#include "audio_root.h"

#include <cstring>

namespace nr2003::menus {

AudioRoot* __cdecl allocate_audio_root_004f33b0(std::uint32_t) {
    auto* first = static_cast<AudioRoot*>(audio_root_pool_00acc8b0->first);
    if (first == audio_root_pool_00acc8b0->last) return nullptr;
    audio_root_pool_00acc8b0->first = first->table;
    return first;
}

void __cdecl free_audio_root_004f33d0(AudioRoot* root, std::uint32_t) {
    auto* last = audio_root_pool_00acc8b0->last;
    audio_root_pool_00acc8b0->last = root;
    std::memcpy(last, &root, sizeof(root));
}

void __cdecl initialize_audio_root_pool_004f32d0() {
    auto& storage = audio_root_storage_00acc8b8;
    auto* entry = reinterpret_cast<std::uint8_t*>(storage.entries);
    storage.begin = entry;
    storage.bytes = 0xC0;
    storage.stride = 0x18;
    do {
        auto* next = entry + storage.stride;
        std::memcpy(entry, &next, sizeof(next));
        entry += storage.stride;
    } while (entry < reinterpret_cast<std::uint8_t*>(storage.entries) + sizeof(storage.entries));
    entry -= storage.stride;
    const std::uint32_t zero = 0;
    std::memcpy(entry, &zero, sizeof(zero));
    storage.pool.first = storage.begin;
    storage.pool.last = entry;
}

void __cdecl bind_audio_root_pool_004f3350() {
    audio_root_pool_00acc8b0 = &audio_root_storage_00acc8b8.pool;
}

}
