#include "wave_input.h"

#include <cassert>
#include <cstring>

namespace nr2003::menus {

void check_wave_input_primitives() {
    struct Storage { WaveBlock block; std::uint8_t data[32]; std::uint32_t guard; } storage;
    static_assert(offsetof(Storage, data) == 8);
    std::memset(&storage, 0xA5, sizeof(storage));
    const std::uint8_t value = 0x7F;
    assert(initialize_wave_block_004ee1d0(&storage.block, nullptr, 16, &value) == &storage.block);
    assert(storage.block.references == 0 && storage.block.size == 16);
    for (unsigned i = 0; i < 32; ++i) assert(storage.data[i] == (i < 16 ? 0x7F : 0xA5));
    assert(storage.guard == 0xA5A5A5A5);
    const auto saved = storage;
    initialize_wave_block_004ee1d0(&storage.block, nullptr, -1, nullptr);
    assert(storage.block.references == 0 && storage.block.size == -1);
    assert(std::memcmp(storage.data, saved.data, sizeof(storage.data)) == 0);
    initialize_wave_block_004ee1d0(&storage.block, nullptr, 0, nullptr);
    assert(storage.block.size == 0);
    WaveBlock untouched{9, 4};
    WaveBuffer source{&storage.block}, destination{&untouched};
    assert(copy_wave_buffer_004ee120(&destination, nullptr, &source) == &destination);
    assert(destination.block == &storage.block && storage.block.references == 1 && untouched.references == 9);
    assert(copy_wave_buffer_004ee190(&destination, nullptr, &source) == &destination);
    assert(storage.block.references == 2);
    assert(initialize_wave_buffer_004ee1b0(&destination, nullptr, &storage.block) == &destination);
    assert(storage.block.references == 3);
    storage.block.references = UINT32_MAX;
    copy_wave_buffer_004ee120(&destination, nullptr, &source);
    assert(storage.block.references == 0);
    WaveBuffer empty{};
    copy_wave_buffer_004ee190(&destination, nullptr, &empty);
    assert(!destination.block && storage.block.references == 0);
    initialize_wave_buffer_004ee1b0(&destination, nullptr, nullptr);
    assert(!destination.block);

    storage.block.size = 16;
    storage.block.references = 3;
    HMMIO handle = nullptr;
    assert(open_wave_memory_004ede40(&source, &handle));
    char actual[16];
    assert(::mmioRead(handle, actual, sizeof(actual)) == sizeof(actual));
    assert(std::memcmp(actual, storage.data, sizeof(actual)) == 0);
    close_wave_memory_004ee100(&handle);
    assert(!handle && storage.block.references == 3);
    close_wave_memory_004ee100(&handle);
    assert(storage.guard == 0xA5A5A5A5);
}

}
