#include "context_protected.h"

#include <cassert>
#include <cstring>

namespace nr2003::network {

void check_context_protected_pool() {
    const auto saved_pool = protected_pool_00f6eafc;
    const auto saved_ready = protected_pool_ready_00f7212a;
    std::uint8_t saved_storage[0x1800];
    std::memcpy(saved_storage, protected_pool_storage_00f70918, sizeof(saved_storage));
    auto* pool = &protected_pool_00f6eafc;
    auto* backing = protected_pool_storage_00f70918;
    std::memset(backing, 0xA5, sizeof(saved_storage));
    initialize_protected_pool_004f6a80(pool, nullptr, backing, 60, 5);
    assert(pool->cell_width == 4 && pool->bucket_count == 0 && pool->buckets == nullptr);
    for (auto byte : protected_pool_storage_00f70918) assert(byte == 0xA5);
    assert(allocate_protected_cell_004f6900(pool) == nullptr);
    initialize_protected_pool_004f6a80(pool, nullptr, backing, 59, 5);
    assert(pool->cell_width == 4 && pool->bucket_count == 0 && pool->buckets == nullptr);
    for (auto byte : protected_pool_storage_00f70918) assert(byte == 0xA5);
    initialize_protected_pool_004f6a80(pool, nullptr, backing, 0x17FF, 5);
    for (std::size_t i = 0x17FC; i < 0x1800; ++i) assert(backing[i] == 0xA5);
    for (std::size_t i = 0; i < 5; ++i) assert(pool->buckets[i].free_count == 304);
    initialize_protected_pool_004f6a80(pool, nullptr, backing, 0x1800, 5);
    assert(pool->cell_width == 4 && pool->bucket_count == 5);
    assert(pool->buckets == reinterpret_cast<ProtectedPoolBucket*>(backing));
    for (std::size_t i = 0; i < 5; ++i) {
        assert(pool->buckets[i].lock == -1);
        assert(pool->buckets[i].free_count == (i == 0 ? 305 : 304));
        const auto cell_index = i == 0 ? 1520 : 1515 + i;
        assert(pool->buckets[i].first == reinterpret_cast<std::uint32_t*>(backing + 60 + cell_index * 4));
    }
    auto* first_bucket_head = pool->buckets[0].first;
    auto* second_bucket_head = pool->buckets[1].first;
    pool->buckets[0].lock = 0;
    auto* skipped_busy = allocate_protected_cell_004f6900(pool);
    assert(skipped_busy == second_bucket_head);
    assert(pool->buckets[0].lock == 0 && pool->buckets[0].first == first_bucket_head);
    assert(pool->buckets[0].free_count == 305 && pool->buckets[1].free_count == 303);
    pool->buckets[0].lock = -1;
    free_protected_cell_004f69a0(pool, nullptr, skipped_busy);
    assert(pool->buckets[1].first == second_bucket_head && pool->buckets[1].free_count == 304);
    std::uint32_t* cells[1521];
    bool seen[1521]{};
    const auto first = reinterpret_cast<std::uintptr_t>(backing + 60);
    for (std::size_t i = 0; i < 1521; ++i) {
        cells[i] = allocate_protected_cell_004f6900(pool);
        const auto address = reinterpret_cast<std::uintptr_t>(cells[i]);
        assert(address >= first && address < first + 1521 * 4 && (address - first) % 4 == 0);
        const auto index = (address - first) / 4;
        assert(!seen[index]);
        seen[index] = true;
    }
    assert(allocate_protected_cell_004f6900(pool) == nullptr);
    for (std::size_t i = 0; i < 5; ++i)
        assert(pool->buckets[i].lock == -1 && pool->buckets[i].free_count == 0 && pool->buckets[i].first == nullptr);
    for (auto* cell : cells) free_protected_cell_004f69a0(pool, nullptr, cell);
    for (std::size_t i = 0; i < 5; ++i) {
        assert(pool->buckets[i].lock == -1);
        assert(pool->buckets[i].free_count == (i == 0 ? 305 : 304));
    }
    std::memset(seen, 0, sizeof(seen));
    for (std::size_t i = 0; i < 1521; ++i) {
        const auto address = reinterpret_cast<std::uintptr_t>(allocate_protected_cell_004f6900(pool));
        assert(address >= first && address < first + 1521 * 4 && (address - first) % 4 == 0);
        const auto index = (address - first) / 4;
        assert(!seen[index]);
        seen[index] = true;
    }
    assert(allocate_protected_cell_004f6900(pool) == nullptr);
    assert(protected_pool_ready_00f7212a == saved_ready);
    std::memcpy(backing, saved_storage, sizeof(saved_storage));
    protected_pool_00f6eafc = saved_pool;
}

}
