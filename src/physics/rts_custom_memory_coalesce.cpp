#include "rts_custom_memory.h"

namespace nr::physics {
namespace {

std::uint32_t block_size(const RtsCustomBlock* block) { return (block->tag & 0xfffffe) * 2; }

RtsCustomBlock* volatile* bucket(RtsCustomRegion* region, std::int32_t index) {
    // Original class -1 accesses offset 0x15, not a fabricated extra array slot.
    return reinterpret_cast<RtsCustomBlock* volatile*>(reinterpret_cast<std::uint8_t*>(region) + 0x19 + index * 4);
}

void write_footer(RtsCustomBlock* block, std::uint32_t tag) {
    auto* words = reinterpret_cast<volatile std::uint32_t*>(block);
    words[((tag >> 1) & 0x7fffff) + 1] = reinterpret_cast<std::uint32_t>(block);
}

// The original repeats this unlink sequence within the coalescing body.
void unlink_free(RtsCustomRegion* region, RtsCustomBlock* block, bool reread_next) {
    auto index = rts_custom_size_class_1000b3f0(block_size(block));
    auto entry = bucket(region, index);
    while (index >= 0 && *entry == block) {
        *entry-- = block->next;
        --index;
    }
    if (region->first_free == block) region->first_free = block->next;
    if (region->last_free == block) region->last_free = block->previous;
    const auto next = block->next;
    if (next != nullptr) next->previous = block->previous;
    const auto previous = block->previous;
    // Original neighbor unlink rereads next after the first possibly aliased store.
    if (previous != nullptr) previous->next = reread_next ? block->next : next;
}

// Shared readable form of the original insertion sequences. No new recovered entry.
void insert_free(RtsCustomRegion* region, RtsCustomBlock* block) {
    const auto size = block_size(block);
    auto index = rts_custom_size_class_1000b3f0(size);
    auto entry = bucket(region, index);
    auto* next = *entry;
    while (next != nullptr && size > block_size(next)) next = next->next;
    if (next == nullptr) {
        block->previous = region->last_free;
    } else {
        block->previous = next->previous;
        next->previous = block;
    }
    block->next = next;
    const auto previous = block->previous;
    if (previous != nullptr) previous->next = block;
    const auto successor = block->next;
    if (region->first_free == successor) region->first_free = block;
    if (region->last_free == block->previous) region->last_free = block;
    while (index >= 0 && *entry == successor) {
        *entry-- = block;
        --index;
    }
}

void merge_tags(RtsCustomBlock* left, const RtsCustomBlock* right) {
    const auto tag = left->tag;
    const std::uint32_t bytes = ((right->tag & 0xfffffe) + (tag & 0xfffffe)) * 2 + 8;
    const auto merged_tag = (((bytes >> 1) ^ tag) & 0xfffffe) ^ tag;
    left->tag = merged_tag;
    write_footer(left, merged_tag);
}

}

// rts.dll 0x1000b3f0, 30 bytes. Sizes below sixteen retain class -1.
std::int32_t __cdecl rts_custom_size_class_1000b3f0(std::uint32_t size) {
    std::int32_t index = -1;
    for (auto remaining = size >> 4; remaining != 0; remaining >>= 1) ++index;
    return index > 15 ? 15 : index;
}

// rts.dll 0x1000bd50, 182 bytes; original thiscall stack cleanup is four bytes.
void __thiscall RtsCustomRegion::release_block_1000bd50(RtsCustomBlock* block) {
    const auto tag = block->tag & 0xfffffffe;
    block->tag = tag;
    write_footer(block, tag);
    insert_free(this, block);
    coalesce_block_1000baa0(block);
    --allocated_blocks;
}

// rts.dll 0x1000baa0, 677 bytes. Coalescing retains original unsigned address comparisons.
void __thiscall RtsCustomRegion::coalesce_block_1000baa0(RtsCustomBlock* block) {
    RtsCustomBlock* merged = nullptr;
    auto* next = reinterpret_cast<RtsCustomBlock*>(reinterpret_cast<std::uint32_t*>(block) +
        ((block->tag >> 1) & 0x7fffff) + 2);
    if (reinterpret_cast<std::uintptr_t>(next) < reinterpret_cast<std::uintptr_t>(end) &&
        (*reinterpret_cast<const volatile std::uint8_t*>(next) & 1) == 0) {
        unlink_free(this, block, false);
        unlink_free(this, next, true);
        merge_tags(block, next);
        merged = block;
    }
    if (reinterpret_cast<std::uintptr_t>(block) > reinterpret_cast<std::uintptr_t>(begin)) {
        auto* previous = reinterpret_cast<RtsCustomBlock*>(reinterpret_cast<const volatile std::uint32_t*>(block)[-1]);
        if (previous != nullptr && (*reinterpret_cast<const volatile std::uint8_t*>(previous) & 1) == 0) {
            if (merged == nullptr) unlink_free(this, block, false);
            unlink_free(this, previous, true);
            merge_tags(previous, block);
            merged = previous;
        }
    }
    if (merged != nullptr) insert_free(this, merged);
}

}
