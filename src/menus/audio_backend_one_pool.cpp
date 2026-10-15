#include "audio_backend_one.h"

namespace nr2003::menus {

void __cdecl initialize_backend_one_pool_004f4c10() {
    auto* pool = static_cast<volatile BackendTwoPoolStorage*>(&backend_one_storage_00acc9ec);
    auto cursor = reinterpret_cast<std::uintptr_t>(backend_one_storage_00acc9ec.entries);
    const auto end = cursor + sizeof(backend_one_storage_00acc9ec.entries);
    pool->begin = reinterpret_cast<std::uint8_t*>(cursor);
    pool->bytes = 8;
    pool->stride = 4;
    std::uint32_t stride = 4;
    do {
        *reinterpret_cast<void* volatile*>(cursor) = reinterpret_cast<void*>(cursor + stride);
        stride = pool->stride;
        cursor += stride;
    } while (cursor < end);
    cursor -= stride;
    *reinterpret_cast<void* volatile*>(cursor) = nullptr;
    pool->first = pool->begin;
    pool->last = reinterpret_cast<void*>(cursor);
}

AudioBackend* __cdecl allocate_backend_one_004f4d50(std::uint32_t) {
    auto* pool = static_cast<volatile BackendTwoPoolStorage*>(&backend_one_storage_00acc9ec);
    auto* first = static_cast<AudioBackend*>(pool->first);
    auto* last = pool->last;
    if (first == last) return nullptr;
    pool->first = *reinterpret_cast<void* const volatile*>(first);
    return first;
}

void __cdecl free_backend_one_004f4d70(AudioBackend* backend, std::uint32_t) {
    auto* pool = static_cast<volatile BackendTwoPoolStorage*>(&backend_one_storage_00acc9ec);
    auto* last = pool->last;
    pool->last = backend;
    *static_cast<AudioBackend* volatile*>(last) = backend;
}

}
