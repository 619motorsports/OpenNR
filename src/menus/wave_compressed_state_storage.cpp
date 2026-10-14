#include "wave_compressed_lifetime.h"

#include <cstring>

namespace nr2003::menus {

CompressedWavePoolStorage compressed_wave_storage_00ac6af8{};

void __cdecl initialize_compressed_pool_004f0b10() {
    auto& storage = compressed_wave_storage_00ac6af8;
    auto* entry = reinterpret_cast<std::uint8_t*>(storage.entries);
    storage.begin = entry;
    storage.bytes = 0x5DA0;
    storage.stride = 0x2ED;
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

void __cdecl bind_compressed_pool_004f0b90() {
    compressed_wave_pool_00acc8ac = &compressed_wave_storage_00ac6af8.pool;
}

}
