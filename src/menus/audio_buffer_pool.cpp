#include "audio_buffer_layout.h"

#include <cstring>

namespace nr2003::menus {

void* __cdecl allocate_backend_two_buffer_004f42b0(std::uint32_t) {
    auto* pool = audio_buffer_pool_00f9ddf0;
    auto* first = pool->first;
    if (first == pool->last) return nullptr;
    std::memcpy(&pool->first, first, 4);
    return first;
}

void __cdecl free_backend_two_buffer_004f42d0(void* buffer, std::uint32_t) {
    auto* pool = audio_buffer_pool_00f9ddf0;
    auto* last = pool->last;
    pool->last = buffer;
    std::memcpy(last, &buffer, 4);
}

void __cdecl free_native_audio_buffer_006c3fd0(void* buffer, std::uint32_t) {
    auto* pool = audio_buffer_pool_00f9ddf0;
    auto* last = pool->last;
    pool->last = buffer;
    std::memcpy(last, &buffer, 4);
}

void __cdecl initialize_audio_buffer_pool_006c3c10() {
    auto& pool = audio_buffer_storage_00f9ddf8;
    auto* entry = reinterpret_cast<std::uint8_t*>(pool.entries);
    pool.begin = entry;
    pool.bytes = 0x13c0;
    pool.stride = 79;
    do {
        auto* next = entry + pool.stride;
        std::memcpy(entry, &next, 4);
        entry += pool.stride;
    } while (entry < reinterpret_cast<std::uint8_t*>(pool.entries) + sizeof(pool.entries));
    entry -= pool.stride;
    const std::uint32_t zero = 0;
    std::memcpy(entry, &zero, 4);
    pool.first = pool.begin;
    pool.last = entry;
}

}
