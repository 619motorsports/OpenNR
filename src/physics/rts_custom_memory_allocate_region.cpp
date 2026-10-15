#include "rts_custom_memory.h"

namespace nr::physics {

// rts.dll 0x1000b5e0, 291 bytes. Helper results retain all EAX bits.
std::uint32_t __cdecl rts_custom_allocate_1000b5e0(void** output, std::uint32_t bytes, std::uint32_t flags) {
    void* large = nullptr;
    if (bytes >= 0x2000000) {
        const auto result = rts_custom_allocate_large_1000b480(&large, bytes);
        if (result == 0) return result;
        auto* block = static_cast<volatile std::uint32_t*>(large);
        const auto allocated = *reinterpret_cast<volatile std::uint32_t*>(&rts_custom_allocated_bytes_10045124);
        const auto total = allocated + block[0];
        const auto peak = *reinterpret_cast<volatile std::uint32_t*>(&rts_custom_peak_bytes_10045128);
        *reinterpret_cast<volatile std::uint32_t*>(&rts_custom_allocated_bytes_10045124) = total;
        *reinterpret_cast<volatile std::uint32_t*>(&rts_custom_peak_bytes_10045128) = total > peak ? total : peak;
        auto** target = *reinterpret_cast<void** volatile*>(&output);
        if (target != nullptr) *reinterpret_cast<void* volatile*>(target) = const_cast<std::uint32_t*>(block) + 5;
        return result;
    }
    const auto threshold = *reinterpret_cast<volatile std::uint32_t*>(&rts_custom_large_threshold_1002b4a4);
    const auto current_flags = *reinterpret_cast<volatile std::uint32_t*>(&flags);
    const auto mode = static_cast<std::uint8_t>(bytes >= threshold);
    RtsCustomRegion* region = nullptr;
    RtsCustomBlock* block = nullptr;
    std::uint32_t result;
    if (mode == 0) block = rts_custom_find_free_1000b560(&region, bytes, current_flags);
    if (block != nullptr) {
        result = region->allocate_from_block_1000be80(block, bytes);
    } else {
        // Keep the default-size read inside its native branch.
        volatile std::uint32_t region_bytes = bytes;
        if (mode == 0) region_bytes = *reinterpret_cast<volatile std::uint32_t*>(&rts_custom_region_bytes_1002b49c);
        result = rts_custom_create_region_1000b2b0(&region, region_bytes, mode, current_flags);
        if (result == 1) result = region->allocate_first_block_1000be10(&block, bytes);
    }
    if (result != 0) {
        const auto allocated = *reinterpret_cast<volatile std::uint32_t*>(&rts_custom_allocated_bytes_10045124);
        const auto total = allocated + (block->tag & 0xfffffe) * 2;
        const auto peak = *reinterpret_cast<volatile std::uint32_t*>(&rts_custom_peak_bytes_10045128);
        *reinterpret_cast<volatile std::uint32_t*>(&rts_custom_allocated_bytes_10045124) = total;
        *reinterpret_cast<volatile std::uint32_t*>(&rts_custom_peak_bytes_10045128) = total > peak ? total : peak;
        auto** target = *reinterpret_cast<void** volatile*>(&output);
        if (target != nullptr) *reinterpret_cast<void* volatile*>(target) = reinterpret_cast<std::uint8_t*>(block) + 4;
    }
    return result;
}

}
