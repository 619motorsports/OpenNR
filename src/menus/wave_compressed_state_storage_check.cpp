#include "wave_compressed_lifetime.h"

#include <cassert>
#include <cstring>

namespace nr2003::menus {

void check_compressed_pool_storage() {
    const auto saved = compressed_wave_storage_00ac6af8;
    auto* const saved_pointer = compressed_wave_pool_00acc8ac;
    auto& storage = compressed_wave_storage_00ac6af8;
    std::memset(&storage, 0xA5, sizeof(storage));
    initialize_compressed_pool_004f0b10();
    assert(storage.begin == reinterpret_cast<std::uint8_t*>(storage.entries));
    assert(storage.bytes == 0x5DA0 && storage.stride == 0x2ED);
    assert(storage.pool.first == &storage.entries[0]);
    assert(storage.pool.last == &storage.entries[31]);
    for (std::uint32_t index = 0; index < 32; ++index) {
        auto* entry = reinterpret_cast<const std::uint8_t*>(&storage.entries[index]);
        void* link;
        std::memcpy(&link, entry, sizeof(link));
        assert(link == (index == 31 ? nullptr : &storage.entries[index + 1]));
        for (std::uint32_t offset = 4; offset < 0x2ED; ++offset) assert(entry[offset] == 0xA5);
    }
    bind_compressed_pool_004f0b90();
    assert(compressed_wave_pool_00acc8ac == &storage.pool);
    auto* first = allocate_compressed_state_004f0d80(0x2ED);
    assert(first == &storage.entries[0]);
    for (std::uint32_t index = 1; index < 31; ++index) {
        assert(allocate_compressed_state_004f0d80(0x2ED) == &storage.entries[index]);
    }
    assert(allocate_compressed_state_004f0d80(0x2ED) == nullptr);
    assert(storage.pool.first == storage.pool.last);
    void* old_first_link = first->input.block;
    free_compressed_state_004f0da0(first, 0x2ED);
    assert(storage.pool.last == first);
    assert(storage.entries[31].input.block == reinterpret_cast<WaveBlock*>(first));
    assert(first->input.block == old_first_link);
    assert(allocate_compressed_state_004f0d80(0x2ED) == &storage.entries[31]);
    assert(allocate_compressed_state_004f0d80(0x2ED) == nullptr);
    std::memcpy(&storage, &saved, sizeof(storage));
    compressed_wave_pool_00acc8ac = saved_pointer;
}

}
