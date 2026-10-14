#include "context_protected_values.h"
#include "context_protocol_internal.h"
#include "crt_thread.h"

#include <cassert>
#include <cstring>
#include <initializer_list>

namespace nr2003::network {

void check_context_protected_values() {
    const auto saved_error = GetLastError();
    auto* thread = core::get_thread_data_006cfaf9();
    assert(thread != nullptr && core::crt_heap_mode_00faeb6c == 1);
    const auto saved_thread = *thread;
    const auto saved_pool = protected_pool_00f6eafc;
    const auto saved_ready = protected_pool_ready_00f7212a;
    const auto saved_mask = protected_mask_00f72118;
    const auto saved_fault = protected_fault_00f7212c;
    assert(saved_ready == 0);
    std::uint8_t saved_storage[sizeof(protected_pool_storage_00f70918)];
    std::uint8_t saved_contexts[sizeof(socket_context_storage_00f0d698)];
    std::memcpy(saved_storage, protected_pool_storage_00f70918, sizeof(saved_storage));
    std::memcpy(saved_contexts, socket_context_storage_00f0d698, sizeof(saved_contexts));
    for (const auto& context : socket_context_storage_00f0d698) {
        for (unsigned offset = 0x5A; offset < 0x7E; ++offset) assert(context[offset] == 0);
    }
    alignas(4) std::uint8_t saved_fpu[108];
    __asm {
        lea eax, saved_fpu
        fnsave [eax]
    }
    initialize_protected_contexts_005c2060();
    assert(protected_pool_ready_00f7212a == 1);
    assert(protected_pool_00f6eafc.cell_width == 4 && protected_pool_00f6eafc.bucket_count == 5);
    const auto cell_at = [](std::uint8_t* context, unsigned offset) {
        auto* cell = context_load<std::uint32_t*>(context, offset);
        const auto address = reinterpret_cast<std::uintptr_t>(cell);
        const auto first = reinterpret_cast<std::uintptr_t>(protected_pool_storage_00f70918 + 60);
        assert(address >= first && address <= first + 1520 * 4 && (address - first) % 4 == 0);
        return cell;
    };
    const auto free_count = []() {
        int count = 0;
        for (int index = 0; index < 5; ++index) {
            const auto& bucket = protected_pool_00f6eafc.buckets[index];
            assert(bucket.lock == -1 && bucket.free_count >= 0);
            count += bucket.free_count;
        }
        return count;
    };
    assert(free_count() == 1521 - 44 * 3);
    for (auto& context : socket_context_storage_00f0d698) {
        const auto encoded = *cell_at(context, 0x5A);
        assert(encoded == *cell_at(context, 0x62));
        assert((encoded ^ protected_mask_00f72118) == *cell_at(context, 0x5E));
        assert(reinterpret_cast<CRITICAL_SECTION*>(context + 0x66)->RecursionCount == 0);
    }
    auto* context = primary_socket_context_00f0d698;
    auto* record = context + 0x5A;
    auto* lock = context + 0x66;
    const float values[] = {0.0f, -0.0f, 0.125f, -0.75f, 1.0f, 128.0f};
    for (const auto value : values) {
        std::uint32_t bits = 0;
        std::memcpy(&bits, &value, 4);
        assert(store_protected_float_0051c3f0(record, nullptr, &value) == static_cast<double>(value));
        const auto encoded = *cell_at(context, 0x5A);
        assert((encoded ^ *cell_at(context, 0x62)) == bits);
        assert((encoded ^ protected_mask_00f72118) == *cell_at(context, 0x5E));
        assert(free_count() == 1521 - 44 * 3);
    }
    for (const auto offset : {0x5Au, 0x5Eu, 0x62u}) {
        lock_protected_005f5890(lock);
        auto* previous = cell_at(context, offset);
        const auto value = *previous;
        auto* moved = static_cast<std::uint32_t*>(relocate_protected_0051c5d0(record, nullptr, previous));
        context_store(context, offset, moved);
        assert(moved != previous && *cell_at(context, offset) == value);
        unlock_protected_005f58a0(lock);
        assert(free_count() == 1521 - 44 * 3);
    }
    *cell_at(context, 0x5E) ^= 1;
    const float repaired_value = 0.5f;
    assert(store_protected_float_0051c3f0(record, nullptr, &repaired_value) == 0.5);
    assert(protected_fault_00f7212c != 0);
    assert((*cell_at(context, 0x5A) ^ *cell_at(context, 0x62)) == 0x3F000000);
    assert((*cell_at(context, 0x5A) ^ protected_mask_00f72118) == *cell_at(context, 0x5E));
    destroy_protected_contexts_005c21b0();
    assert(free_count() == 1521);
    std::uint32_t* cells[1521];
    bool seen[1521]{};
    const auto first = reinterpret_cast<std::uintptr_t>(protected_pool_storage_00f70918 + 60);
    for (auto& cell : cells) {
        cell = allocate_protected_cell_004f6900(&protected_pool_00f6eafc);
        const auto address = reinterpret_cast<std::uintptr_t>(cell);
        assert(address >= first && address <= first + 1520 * 4 && (address - first) % 4 == 0);
        const auto index = (address - first) / 4;
        assert(!seen[index]);
        seen[index] = true;
    }
    assert(allocate_protected_cell_004f6900(&protected_pool_00f6eafc) == nullptr);
    for (auto* cell : cells) free_protected_cell_004f69a0(&protected_pool_00f6eafc, nullptr, cell);
    assert(free_count() == 1521);
    assert(std::memcmp(thread, &saved_thread, sizeof(saved_thread)) == 0);
    *thread = saved_thread;
    std::memcpy(socket_context_storage_00f0d698, saved_contexts, sizeof(saved_contexts));
    std::memcpy(protected_pool_storage_00f70918, saved_storage, sizeof(saved_storage));
    protected_pool_00f6eafc = saved_pool;
    protected_pool_ready_00f7212a = saved_ready;
    protected_mask_00f72118 = saved_mask;
    protected_fault_00f7212c = saved_fault;
    __asm {
        lea eax, saved_fpu
        frstor [eax]
    }
    SetLastError(saved_error);
}

}
