#include "rts_custom_memory.h"

namespace nr::physics {

// rts.dll 0x1000cb00, 14 bytes. The second argument is unused.
void* __cdecl rts_custom_global_allocate_1000cb00(std::uint32_t bytes, std::uint32_t*) {
    return GlobalAlloc(0, bytes);
}

// rts.dll 0x1000c050, 167 bytes.
std::int32_t __cdecl rts_memory_allocate_direct_1000c050(void** output, std::uint32_t bytes) {
    const auto heap = *reinterpret_cast<volatile std::uint8_t*>(&rts_custom_heap_enabled_10045111);
    const auto global = *reinterpret_cast<volatile std::uint8_t*>(&rts_custom_global_mode_10045110);
    if (heap != 0 && global == 0) {
        return rts_custom_allocate_1000b5e0(output, bytes > 1 ? bytes : 1, 0) != 0;
    }
    if (global != 0) {
        auto* block = GlobalAlloc(0, bytes);
        auto** target = *reinterpret_cast<void** volatile*>(&output);
        *reinterpret_cast<void* volatile*>(target) = block;
        return block != nullptr;
    }
    const auto aligned = (bytes + 15u) & 0xfffffffcu;
    auto* block = static_cast<volatile std::uint32_t*>(rts_custom_global_allocate_1000cb00(aligned, &bytes));
    if (block == nullptr) return 0;
    auto** target = *reinterpret_cast<void** volatile*>(&output);
    block[0] = 0xbeeff00d;
    const auto requested = *reinterpret_cast<volatile std::uint32_t*>(&bytes);
    block[2] = aligned;
    block[1] = requested;
    *reinterpret_cast<void* volatile*>(target) = const_cast<std::uint32_t*>(block) + 3;
    const auto allocated = *reinterpret_cast<volatile std::uint32_t*>(&rts_custom_global_bytes_1003ef7c);
    *reinterpret_cast<volatile std::uint32_t*>(&rts_custom_global_bytes_1003ef7c) = allocated + aligned;
    return 1;
}

// rts.dll 0x1000c530, 107 instruction bytes in two ranges.
std::int32_t __cdecl rts_memory_allocate_1000c530(void** output, std::uint32_t bytes) {
    if (rts_memory_direct_enabled_1002bb9c() != 0) {
        return rts_memory_allocate_direct_1000c050(output, bytes);
    }
    if (rts_memory_dispatch_enabled_1002bb98() == 0) return 0;
    std::uint32_t operation[7] = {
        4, reinterpret_cast<std::uint32_t>(output), bytes, 0, 0, 0, 0
    };
    rts_memory_dispatch_1002bba0(rts_memory_operation_1000c110,
        reinterpret_cast<void**>(&output), operation);
    return reinterpret_cast<std::int32_t>(output);
}

}
