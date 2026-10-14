#include "rts_custom_memory.h"

namespace nr::physics {

// rts.dll 0x1000c5b0, 124 instruction bytes and six internal alignment bytes.
void __cdecl rts_memory_free_1000c5b0(void* memory) {
    if (rts_memory_direct_enabled_1002bb9c() != 0) {
        rts_memory_free_direct_1000c200(memory);
        return;
    }
    if (rts_memory_dispatch_enabled_1002bb98() != 0) {
        std::uint32_t operation[7] = {
            5, reinterpret_cast<std::uint32_t>(memory), 0, 0, 0, 0, 0
        };
        rts_memory_dispatch_1002bba0(rts_memory_operation_1000c110, &memory, operation);
        return;
    }
    rts_memory_unavailable_1002bb94();
    if (rts_custom_missing_provider_1004512c == 0) {
        rts_custom_missing_provider_1004512c = 1;
    }
}

// rts.dll 0x1000c200, 107 bytes. Tags select the original custom release backend.
void __cdecl rts_memory_free_direct_1000c200(void* memory) {
    if (memory == nullptr) return;
    if (rts_custom_global_mode_10045110 != 0) {
        rts_custom_global_free_1000cb10(memory, 0);
        return;
    }
    auto* header = reinterpret_cast<volatile std::uint32_t*>(memory) - 3;
    if (header[0] == 0xbeeff00d) {
        const auto bytes = header[2];
        const auto flags = header[1];
        const auto allocated = rts_custom_global_bytes_1003ef7c;
        rts_custom_global_bytes_1003ef7c = allocated - bytes;
        rts_custom_global_free_1000cb10(const_cast<std::uint32_t*>(header), flags);
        return;
    }
    if (header[2] == 0x0abcdef0) {
        rts_custom_free_large_1000b500(reinterpret_cast<std::uint32_t*>(memory) - 5);
        return;
    }
    rts_custom_free_small_1000b710(memory);
}

// rts.dll 0x1000cb10, 12 bytes. The native backend ignores the second caller argument.
void __cdecl rts_custom_global_free_1000cb10(void* memory, std::uint32_t) {
    GlobalFree(memory);
}

// rts.dll 0x1000b500, 85 bytes.
void __cdecl rts_custom_free_large_1000b500(std::uint32_t* block) {
    if (rts_custom_heap_enabled_10045111 != 0) {
        auto* words = reinterpret_cast<volatile std::uint32_t*>(block);
        const auto allocated = rts_custom_allocated_bytes_10045124;
        rts_custom_allocated_bytes_10045124 = allocated - words[0];
        if (rts_custom_large_head_1004511c == block) {
            rts_custom_large_head_1004511c = reinterpret_cast<std::uint32_t*>(words[2]);
        }
        auto* next = reinterpret_cast<volatile std::uint32_t*>(words[2]);
        if (next != nullptr) next[3] = words[3];
        const auto previous = words[3];
        if (previous != 0) reinterpret_cast<volatile std::uint32_t*>(previous)[2] = reinterpret_cast<std::uint32_t>(next);
        rts_custom_global_free_1000cb10(block, words[1]);
    }
}

// rts.dll 0x1000b410, 32 bytes. Other region fields remain untouched.
void __cdecl rts_custom_release_region_1000b410(RtsCustomRegion* region) {
    rts_custom_global_free_1000cb10(region->begin, region->allocation_flags);
    region->allocation_flags = 0;
    region->begin = nullptr;
    region->end = nullptr;
}

// rts.dll 0x1000b860, 35 bytes. The high tag byte indexes the real 256-row owner.
RtsCustomRegion* __cdecl rts_custom_find_region_1000b860(RtsCustomBlock* block) {
    auto* region = rts_custom_regions_1003f010 + reinterpret_cast<std::uint8_t*>(block)[3];
    const auto address = reinterpret_cast<std::uintptr_t>(block);
    if (address < reinterpret_cast<std::uintptr_t>(region->begin) ||
        address >= reinterpret_cast<std::uintptr_t>(region->end)) return nullptr;
    return region;
}

// rts.dll 0x1000b710, 133 bytes. Preserve the original subtraction before its null check.
void __cdecl rts_custom_free_small_1000b710(void* memory) {
    if (rts_custom_heap_enabled_10045111 == 0) return;
    auto* block = reinterpret_cast<RtsCustomBlock*>(reinterpret_cast<std::uintptr_t>(memory) - 4);
    if (block == nullptr) return;
    auto* region = rts_custom_find_region_1000b860(block);
    if (region == nullptr) return;
    rts_custom_allocated_bytes_10045124 -= (block->tag & 0xfffffe) * 2;
    region->release_block_1000bd50(block);
    if (region->allocated_blocks != 0) return;
    if ((region->flags & 1) == 0) {
        std::uint32_t empty = 0;
        for (const auto& entry : rts_custom_regions_1003f010) {
            if (entry.begin != nullptr && entry.allocated_blocks == 0) ++empty;
        }
        if (empty <= rts_custom_empty_region_limit_1002b4a0) return;
    }
    rts_custom_release_region_1000b410(region);
}

}
