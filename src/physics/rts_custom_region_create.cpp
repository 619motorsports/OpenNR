#include "rts_custom_memory.h"

namespace nr::physics {
namespace {

template<class T>
T volatile& field(void* object, std::uint32_t offset) {
    return *reinterpret_cast<T volatile*>(reinterpret_cast<std::uintptr_t>(object) + offset);
}

}

// rts.dll 1000B2B0, 318 bytes. Only the native producer fields receive stores.
std::uint32_t __cdecl rts_custom_create_region_1000b2b0(RtsCustomRegion** output,
    std::uint32_t bytes, std::uint8_t mode, std::uint32_t flags) {
    std::uint32_t index = 0;
    for (; index != 256; ++index) {
        if (rts_custom_regions_1003f010[index].begin == nullptr) break;
    }
    if (index == 256) return 0;
    auto* region = rts_custom_regions_1003f010 + index;
    auto allocation = bytes + 8u;
    const auto remainder = allocation & 0xfffu;
    if (remainder != 0) allocation += 0x1000u - remainder;
    RtsCustomBlock* block;
    for (;;) {
        block = static_cast<RtsCustomBlock*>(rts_custom_global_allocate_1000cb00(allocation, &bytes));
        if (block != nullptr) break;
        if (*reinterpret_cast<volatile std::uint8_t*>(&mode) != 0) return 0;
        allocation -= 0x1000u;
        if (allocation <= 0x1000u) return 0;
    }
    block->next = nullptr;
    region->end = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(block) + allocation);
    const auto metadata = field<std::uint32_t>(region, 5);
    block->previous = nullptr;
    const auto next_metadata = ((metadata ^ allocation) & 0x3fffffffu) ^ metadata;
    allocation -= 8;
    region->begin = block;
    const auto tag = block->tag & 0xfffffffeu;
    field<std::uint32_t>(region, 5) = next_metadata;
    const auto next_tag = (((allocation >> 1) ^ tag) & 0xfffffeu) ^ tag;
    block->tag = tag;
    region->first_free = block;
    region->last_free = block;
    block->tag = next_tag;
    field<std::uint8_t>(block, 3) = static_cast<std::uint8_t>(index);
    const auto footer_tag = block->tag;
    field<std::uint32_t>(region, 13) = 0;
    field<RtsCustomBlock*>(block, (((footer_tag >> 1) & 0x7fffff) + 1) * 4) = block;
    const auto size_tag = block->tag;
    const auto size_class = rts_custom_size_class_1000b3f0((size_tag & 0xfffffe) * 2);
    std::int32_t slot = 0;
    if (size_class >= 0) {
        do {
            auto* first = region->first_free;
            field<RtsCustomBlock*>(region, 0x19 + slot * 4) = first;
            ++slot;
        } while (slot != size_class + 1);
    }
    while (slot < 16) field<RtsCustomBlock*>(region, 0x19 + slot++ * 4) = nullptr;
    const auto current_flags = *reinterpret_cast<volatile std::uint8_t*>(&flags);
    const auto previous_flags = region->flags;
    const auto current_mode = *reinterpret_cast<volatile std::uint8_t*>(&mode);
    const auto flag_word = ((static_cast<std::uint8_t>(current_flags * 2) ^ previous_flags) & 2) ^ previous_flags;
    const auto next_flags = static_cast<std::uint8_t>(((flag_word ^ current_mode) & 1) ^ flag_word);
    auto** target = *reinterpret_cast<RtsCustomRegion** volatile*>(&output);
    region->flags = next_flags;
    if (target != nullptr) *reinterpret_cast<RtsCustomRegion* volatile*>(target) = region;
    return 1;
}

}
