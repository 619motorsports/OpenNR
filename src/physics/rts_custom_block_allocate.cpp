#include "rts_custom_memory.h"

namespace nr::physics {
namespace {

RtsCustomBlock* volatile& bucket(RtsCustomRegion* region, std::int32_t index) {
    return *reinterpret_cast<RtsCustomBlock* volatile*>(reinterpret_cast<std::uintptr_t>(region) + 0x19 + index * 4);
}

}

// rts.dll 1000B560, 114 bytes. The flags comparison consumes one byte only.
RtsCustomBlock* __cdecl rts_custom_find_free_1000b560(RtsCustomRegion** output,
    std::uint32_t bytes, std::uint32_t flags) {
    const auto size_class = rts_custom_size_class_1000b3f0(bytes);
    const auto current_flags = *reinterpret_cast<volatile std::uint8_t*>(&flags);
    for (auto& region : rts_custom_regions_1003f010) {
        if (region.begin == nullptr) continue;
        const auto region_flags = region.flags;
        if ((region_flags & 1) != 0 || ((region_flags >> 1) & 1) != current_flags) continue;
        auto* block = bucket(&region, size_class);
        while (block != nullptr) {
            const auto tag = block->tag;
            if ((tag & 0xfffffe) * 2 >= bytes) {
                auto** target = *reinterpret_cast<RtsCustomRegion** volatile*>(&output);
                if (target != nullptr) *reinterpret_cast<RtsCustomRegion* volatile*>(target) = &region;
                return block;
            }
            block = block->next;
        }
    }
    return nullptr;
}

// rts.dll 1000BE10, 100 bytes. The native class helper preserves the aligned request in EDX.
std::uint32_t __thiscall RtsCustomRegion::allocate_first_block_1000be10(RtsCustomBlock** output,
    std::uint32_t bytes) {
    const auto aligned = ((bytes < 8 ? 8u : bytes) + 3u) & 0xfffffffcu;
    const auto size_class = rts_custom_size_class_1000b3f0(aligned);
    auto* block = bucket(this, size_class);
    while (block != nullptr) {
        const auto tag = block->tag;
        if ((tag & 0xfffffe) * 2 >= aligned) {
            allocate_from_block_1000be80(block, aligned);
            auto** target = *reinterpret_cast<RtsCustomBlock** volatile*>(&output);
            *reinterpret_cast<RtsCustomBlock* volatile*>(target) = block;
            return 1;
        }
        block = block->next;
    }
    return 0;
}

// rts.dll 1000BE80, 61 bytes.
std::uint32_t __thiscall RtsCustomRegion::allocate_from_block_1000be80(RtsCustomBlock* block,
    std::uint32_t bytes) {
    split_block_1000b930(block, bytes);
    block->next = nullptr;
    block->previous = nullptr;
    const auto tag = block->tag | 1;
    block->tag = tag;
    auto* footer = reinterpret_cast<RtsCustomBlock* volatile*>(reinterpret_cast<std::uintptr_t>(block) +
        (((tag >> 1) & 0x7fffff) + 1) * 4);
    *footer = block;
    const auto count = allocated_blocks;
    allocated_blocks = count + 1;
    return 1;
}

}
