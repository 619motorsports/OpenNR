#include "audio_root.h"

#include <cassert>
#include <cstring>

namespace nr2003::menus {

void check_audio_root_pool() {
    const auto saved = audio_root_storage_00acc8b8;
    auto* const saved_pointer = audio_root_pool_00acc8b0;
    alignas(4) std::uint32_t saved_x87[27];
    __asm { fnsave saved_x87 }
    auto& storage = audio_root_storage_00acc8b8;
    std::memset(&storage, 0xA5, sizeof(storage));
    initialize_audio_root_pool_004f32d0();
    assert(storage.begin == reinterpret_cast<std::uint8_t*>(storage.entries));
    assert(storage.bytes == 0xC0 && storage.stride == 0x18);
    assert(storage.pool.first == &storage.entries[0] && storage.pool.last == &storage.entries[7]);
    for (std::uint32_t index = 0; index < 8; ++index) {
        auto* entry = reinterpret_cast<const std::uint8_t*>(&storage.entries[index]);
        void* link;
        std::memcpy(&link, entry, sizeof(link));
        assert(link == (index == 7 ? nullptr : &storage.entries[index + 1]));
        for (std::uint32_t offset = 4; offset < 0x18; ++offset) assert(entry[offset] == 0xA5);
    }
    bind_audio_root_pool_004f3350();
    assert(audio_root_pool_00acc8b0 == &storage.pool);
    auto* root = allocate_audio_root_004f33b0(0x18);
    assert(root == &storage.entries[0]);
    for (std::uint32_t index = 1; index < 7; ++index) assert(allocate_audio_root_004f33b0(0x18) == &storage.entries[index]);
    assert(allocate_audio_root_004f33b0(0x18) == nullptr);
    const std::uint32_t nan_bits = 0x7FA12345;
    float nan;
    std::memcpy(&nan, &nan_bits, sizeof(nan));
    float listener[31]{};
    assert(initialize_audio_root_004f3360(root, nullptr, listener, 0xDEADBEEF, -1.0f, nan) == root);
    assert(root->table == audio_root_table_006f3c40 && root->references == 0);
    assert(root->listener == listener && root->group == 0xDEADBEEF);
    std::uint32_t gain_bits, offset_bits;
    std::memcpy(&gain_bits, &root->gain, sizeof(gain_bits));
    std::memcpy(&offset_bits, &root->offset, sizeof(offset_bits));
    assert(gain_bits == 0 && offset_bits == nan_bits);
    set_audio_root_gain_004f33f0(root, nullptr, 2.0f);
    set_audio_root_offset_004f3440(root, nullptr, -1.0f);
    std::memcpy(&gain_bits, &root->gain, sizeof(gain_bits));
    std::memcpy(&offset_bits, &root->offset, sizeof(offset_bits));
    assert(gain_bits == 0x3F800000 && offset_bits == 0);
    const auto before = *root;
    using Destroy = AudioRoot* (__fastcall*)(AudioRoot*, void*, std::uint8_t);
    auto destroy = reinterpret_cast<Destroy>(root->table[0]);
    assert(destroy(root, nullptr, 0) == root);
    assert(std::memcmp(root, &before, sizeof(before)) == 0);
    assert(destroy(root, nullptr, 1) == root);
    assert(storage.pool.last == root);
    assert(storage.entries[7].table == reinterpret_cast<void**>(root));
    assert(root->table == audio_root_table_006f3c40);
    assert(allocate_audio_root_004f33b0(0x18) == &storage.entries[7]);
    assert(allocate_audio_root_004f33b0(0x18) == nullptr);
    std::memcpy(&storage, &saved, sizeof(storage));
    audio_root_pool_00acc8b0 = saved_pointer;
    __asm { frstor saved_x87 }
}

}
