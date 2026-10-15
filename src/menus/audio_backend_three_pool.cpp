#include "audio_backend_three.h"

namespace nr2003::menus {

void __cdecl initialize_backend_three_pool_004f4390() {
    auto* pool = static_cast<volatile BackendTwoPoolStorage*>(&backend_three_storage_00acc9bc);
    auto cursor = reinterpret_cast<std::uintptr_t>(backend_three_storage_00acc9bc.entries);
    const auto end = cursor + sizeof(backend_three_storage_00acc9bc.entries);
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

AudioBackend* __cdecl allocate_backend_three_004f44d0(std::uint32_t) {
    auto* pool = static_cast<volatile BackendTwoPoolStorage*>(&backend_three_storage_00acc9bc);
    auto* first = static_cast<AudioBackend*>(pool->first);
    auto* last = pool->last;
    if (first == last) return nullptr;
    pool->first = *reinterpret_cast<void* const volatile*>(first);
    return first;
}

void __cdecl free_backend_three_004f44f0(AudioBackend* backend, std::uint32_t) {
    auto* pool = static_cast<volatile BackendTwoPoolStorage*>(&backend_three_storage_00acc9bc);
    auto* last = pool->last;
    pool->last = backend;
    *static_cast<AudioBackend* volatile*>(last) = backend;
}

}
