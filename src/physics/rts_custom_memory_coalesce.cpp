#include "rts_custom_memory.h"
#include "rts_memory_raw_transport.h"

namespace nr::physics {
namespace {
using raw_memory_detail::State;
using raw_memory_detail::Word;

__declspec(noinline) std::int32_t class_index(State* state, Word byte_count) {
    __asm {
        mov esi, state
        push byte_count
        mov eax, [esi]
        mov ecx, [esi+4]
        mov edx, [esi+8]
        call rts_custom_size_class_1000b3f0
        add esp, 4
        mov [esi], eax
        mov [esi+4], ecx
        mov [esi+8], edx
    }
    return static_cast<std::int32_t>(state->eax);
}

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
void unlink_free(State* state, RtsCustomRegion* region, RtsCustomBlock* block, bool reread_next) {
    auto index = class_index(state, block_size(block));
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
void insert_free(State* state, RtsCustomRegion* region, RtsCustomBlock* block, bool coalesced) {
    const auto size = block_size(block);
    state->eax = size / 2;
    state->edx = coalesced ? size : reinterpret_cast<Word>(block);
    auto index = class_index(state, size);
    const auto initial_index = index;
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
    state->eax = initial_index < 0 ? static_cast<Word>(initial_index) : reinterpret_cast<Word>(entry);
    state->ecx = static_cast<Word>(index);
    state->edx = reinterpret_cast<Word>(coalesced ? successor : block);
}

void merge_tags(RtsCustomBlock* left, const RtsCustomBlock* right) {
    const auto tag = left->tag;
    const std::uint32_t bytes = ((right->tag & 0xfffffe) + (tag & 0xfffffe)) * 2 + 8;
    const auto merged_tag = (((bytes >> 1) ^ tag) & 0xfffffe) ^ tag;
    left->tag = merged_tag;
    write_footer(left, merged_tag);
}

__declspec(noinline) Word class_body(State* state, volatile Word* packet) {
    const auto size = packet[1];
    std::int32_t index = -1;
    for (auto remaining = size >> 4; remaining != 0; remaining >>= 1) ++index;
    state->eax = static_cast<Word>(index > 15 ? 15 : index);
    state->ecx = 0;
    return 0;
}

__declspec(noinline) Word release_body(State* state, volatile Word* packet) {
    auto* region = reinterpret_cast<RtsCustomRegion*>(state->ecx);
    auto* block = reinterpret_cast<RtsCustomBlock*>(packet[1]);
    state->edx = reinterpret_cast<Word>(block);
    const auto tag = block->tag & 0xfffffffe;
    block->tag = tag;
    write_footer(block, tag);
    insert_free(state, region, block, false);
    state->ecx = reinterpret_cast<Word>(region);
    state->edx = reinterpret_cast<Word>(block);
    __asm {
        mov esi, state
        push block
        mov eax, [esi]
        mov ecx, [esi+4]
        mov edx, [esi+8]
        call RtsCustomRegion::coalesce_block_1000baa0
        mov [esi], eax
        mov [esi+4], ecx
        mov [esi+8], edx
    }
    const auto count = region->allocated_blocks - 1;
    region->allocated_blocks = count;
    state->eax = count;
    return 0;
}

__declspec(noinline) Word coalesce_body(State* state, volatile Word* packet) {
    auto* region = reinterpret_cast<RtsCustomRegion*>(state->ecx);
    auto* block = reinterpret_cast<RtsCustomBlock*>(packet[1]);
    state->edx = reinterpret_cast<Word>(block);
    RtsCustomBlock* merged = nullptr;
    auto* next = reinterpret_cast<RtsCustomBlock*>(reinterpret_cast<std::uint32_t*>(block) +
        ((block->tag >> 1) & 0x7fffff) + 2);
    const auto end = region->end;
    if (reinterpret_cast<std::uintptr_t>(next) < reinterpret_cast<std::uintptr_t>(end) &&
        (*reinterpret_cast<const volatile std::uint8_t*>(next) & 1) == 0) {
        unlink_free(state, region, block, false);
        unlink_free(state, region, next, true);
        merge_tags(block, next);
        merged = block;
    }
    if (reinterpret_cast<std::uintptr_t>(block) > reinterpret_cast<std::uintptr_t>(region->begin)) {
        auto* previous = reinterpret_cast<RtsCustomBlock*>(reinterpret_cast<const volatile std::uint32_t*>(block)[-1]);
        if (previous != nullptr && (*reinterpret_cast<const volatile std::uint8_t*>(previous) & 1) == 0) {
            if (merged == nullptr) unlink_free(state, region, block, false);
            unlink_free(state, region, previous, true);
            merge_tags(previous, block);
            merged = previous;
        }
    }
    if (merged != nullptr) {
        insert_free(state, region, merged, true);
    } else {
        state->eax = reinterpret_cast<Word>(end);
        state->ecx = reinterpret_cast<Word>(region);
        state->edx = reinterpret_cast<Word>(block);
    }
    return 0;
}
}

// rts.dll 1000B3F0..1000B40D. ECX ends at zero; EDX retains its entry value.
__declspec(naked) std::int32_t __cdecl rts_custom_size_class_1000b3f0(Word) {
    RTS_RAW_SAVE_PACKET
    __asm call class_body
    __asm lea esp, [esp+8]
    RTS_RAW_RESTORE_PACKET
    __asm ret
}

// rts.dll 1000BD50..1000BE05. The late count replaces only EAX.
__declspec(naked) void __thiscall RtsCustomRegion::release_block_1000bd50(RtsCustomBlock*) {
    RTS_RAW_SAVE_PACKET
    __asm call release_body
    __asm lea esp, [esp+8]
    RTS_RAW_RESTORE_PACKET
    __asm ret 4
}

// rts.dll 1000BAA0..1000BD44. Captured end/cursor and successor survive the helper.
__declspec(naked) void __thiscall RtsCustomRegion::coalesce_block_1000baa0(RtsCustomBlock*) {
    RTS_RAW_SAVE_PACKET
    __asm call coalesce_body
    __asm lea esp, [esp+8]
    RTS_RAW_RESTORE_PACKET
    __asm ret 4
}

}
