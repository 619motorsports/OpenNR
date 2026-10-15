#include "rts_custom_memory.h"

namespace nr::physics {

// rts.dll 1000C270, 26 bytes. This operation releases memory despite its earlier query name.
void __cdecl rts_memory_query_direct_1000c270(void* memory) {
    const auto global = *reinterpret_cast<volatile std::uint8_t*>(&rts_custom_global_mode_10045110);
    if (global != 0) GlobalFree(memory);
    else rts_custom_free_small_1000b710(memory);
}

// rts.dll 1000C290, 96 bytes. A failed global allocation still stores its null output.
std::int32_t __cdecl rts_memory_resize_direct_1000c290(void** output, std::uint32_t bytes) {
    const auto heap = *reinterpret_cast<volatile std::uint8_t*>(&rts_custom_heap_enabled_10045111);
    auto** target = *reinterpret_cast<void** volatile*>(&output);
    const auto requested = *reinterpret_cast<volatile std::uint32_t*>(&bytes);
    if (heap == 0) {
        const auto global = *reinterpret_cast<volatile std::uint8_t*>(&rts_custom_global_mode_10045110);
        if (global == 0) return 0;
        auto* block = GlobalAlloc(0, requested);
        *reinterpret_cast<void* volatile*>(target) = block;
        if (block != nullptr) return 1;
    }
    return rts_custom_allocate_1000b5e0(target, requested > 1 ? requested : 1u, 1) != 0;
}

// rts.dll 1000C2F0, five-byte native tail to the canonical release provider.
void __cdecl rts_memory_release_direct_1000c2f0(void* memory) {
    rts_memory_free_direct_1000c200(memory);
}

// rts.dll 1000C300, 13 bytes. The native argument self-store precedes the visitor tail.
void __cdecl rts_memory_set_mode_direct_1000c300(std::uint32_t argument) {
    auto* slot = reinterpret_cast<volatile std::uint32_t*>(&argument);
    const auto value = *slot;
    *slot = value;
    rts_custom_visit_regions_1000b890();
}

// rts.dll 1000C310, 21 bytes. The final two caller arguments are unused.
std::int32_t __cdecl rts_memory_allocate_extended_direct_1000c310(void** output,
    std::uint32_t bytes, std::uint32_t, std::uint32_t) {
    const auto requested = *reinterpret_cast<volatile std::uint32_t*>(&bytes);
    auto** target = *reinterpret_cast<void** volatile*>(&output);
    rts_memory_allocate_direct_1000c050(target, requested);
    return 0;
}

}
