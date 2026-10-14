#include "audio_backend_two.h"

#include <cstring>

namespace nr2003::menus {

AudioBackend* __cdecl allocate_backend_two_004f3d70(std::uint32_t) {
    auto& storage = backend_two_storage_00acc98c;
    auto* first = static_cast<AudioBackend*>(storage.first);
    if (first == storage.last) return nullptr;
    storage.first = first->table;
    return first;
}

void __cdecl free_backend_two_004f3d90(AudioBackend* backend, std::uint32_t) {
    auto& storage = backend_two_storage_00acc98c;
    auto* last = storage.last;
    storage.last = backend;
    std::memcpy(last, &backend, sizeof(backend));
}

void __cdecl initialize_backend_two_pool_004f3c30() {
    auto& storage = backend_two_storage_00acc98c;
    auto* entry = reinterpret_cast<std::uint8_t*>(storage.entries);
    storage.begin = entry;
    storage.bytes = 8;
    storage.stride = 4;
    do {
        auto* next = entry + storage.stride;
        std::memcpy(entry, &next, sizeof(next));
        entry += storage.stride;
    } while (entry < reinterpret_cast<std::uint8_t*>(storage.entries) + sizeof(storage.entries));
    entry -= storage.stride;
    const std::uint32_t zero = 0;
    std::memcpy(entry, &zero, sizeof(zero));
    storage.first = storage.begin;
    storage.last = entry;
}

}
