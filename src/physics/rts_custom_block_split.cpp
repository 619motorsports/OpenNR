#include "rts_custom_memory.h"

namespace nr::physics {
namespace {

RtsCustomBlock* volatile* bucket(RtsCustomRegion* region, std::int32_t index) {
    return reinterpret_cast<RtsCustomBlock* volatile*>(reinterpret_cast<std::uintptr_t>(region) + 0x19 + index * 4);
}

void write_footer(RtsCustomBlock* block, std::uint32_t tag) {
    *reinterpret_cast<RtsCustomBlock* volatile*>(reinterpret_cast<std::uintptr_t>(block) +
        (((tag >> 1) & 0x7fffff) + 1) * 4) = block;
}

}

// rts.dll 1000B930, 364 bytes. Captured tag and fragment survive native class-helper calls in EDX.
void __thiscall RtsCustomRegion::split_block_1000b930(RtsCustomBlock* block, std::uint32_t bytes) {
    const auto aligned = ((bytes < 8 ? 8u : bytes) + 3u) & 0xfffffffcu;
    const auto original_tag = block->tag;
    const auto original_bytes = (original_tag & 0xfffffe) * 2;
    auto index = rts_custom_size_class_1000b3f0(original_bytes);
    auto entry = bucket(this, index);
    while (index >= 0 && *entry == block) {
        auto* next = block->next;
        *entry = next;
        --index;
        --entry;
    }
    if (first_free == block) first_free = block->next;
    if (last_free == block) last_free = block->previous;
    auto* next = block->next;
    if (next != nullptr) next->previous = block->previous;
    auto* previous = block->previous;
    if (previous != nullptr) previous->next = next;
    if (aligned + 16u >= original_bytes) return;
    const auto tag = (((aligned >> 1) ^ original_tag) & 0xfffffe) ^ original_tag;
    block->tag = tag;
    write_footer(block, tag);
    const auto current_tag = block->tag;
    auto* fragment = reinterpret_cast<RtsCustomBlock*>(reinterpret_cast<std::uintptr_t>(block) +
        (((current_tag >> 1) & 0x7fffff) + 2) * 4);
    const auto fragment_tag = fragment->tag & 0xfffffffeu;
    fragment->tag = ((((original_bytes - aligned - 8u) >> 1) ^ fragment_tag) & 0xfffffe) ^ fragment_tag;
    const auto region_index = reinterpret_cast<volatile std::uint8_t*>(block)[3];
    reinterpret_cast<volatile std::uint8_t*>(fragment)[3] = region_index;
    const auto footer_tag = fragment->tag;
    write_footer(fragment, footer_tag);
    const auto size_tag = fragment->tag;
    const auto fragment_bytes = (size_tag & 0xfffffe) * 2;
    index = rts_custom_size_class_1000b3f0(fragment_bytes);
    entry = bucket(this, index);
    next = *entry;
    while (next != nullptr) {
        const auto next_tag = next->tag;
        if (fragment_bytes <= (next_tag & 0xfffffe) * 2) break;
        next = next->next;
    }
    if (next != nullptr) {
        fragment->previous = next->previous;
        next->previous = fragment;
    } else {
        fragment->previous = last_free;
    }
    fragment->next = next;
    previous = fragment->previous;
    if (previous != nullptr) previous->next = fragment;
    auto* successor = fragment->next;
    auto* first = first_free;
    if (first == successor) first_free = fragment;
    auto* last = last_free;
    previous = fragment->previous;
    if (last == previous) last_free = fragment;
    while (index >= 0 && *entry == successor) {
        *entry = fragment;
        --index;
        --entry;
    }
}

}
