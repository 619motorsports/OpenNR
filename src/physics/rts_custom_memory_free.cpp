#include "rts_custom_memory.h"
#include "rts_memory_raw_transport.h"

namespace nr::physics {
namespace {
using raw_memory_detail::State;
using raw_memory_detail::Word;

__declspec(noinline) void query(State* state, RtsMemoryPredicate volatile* slot) {
    __asm {
        mov esi, state
        mov edi, slot
        mov eax, [esi]
        mov ecx, [esi+4]
        mov edx, [esi+8]
        call dword ptr [edi]
        mov [esi], eax
        mov [esi+4], ecx
        mov [esi+8], edx
    }
}

__declspec(noinline) void dispatch_free(State* state, volatile Word* argument_word, volatile Word* operation) {
    __asm {
        mov esi, state
        mov eax, operation
        push eax
        mov eax, argument_word
        push eax
        push offset rts_memory_operation_1000c110
        mov eax, [esi]
        mov ecx, [esi+4]
        mov edx, [esi+8]
        call dword ptr [rts_memory_dispatch_1002bba0]
        add esp, 12
        mov [esi], eax
        mov [esi+4], ecx
        mov [esi+8], edx
    }
}

__declspec(noinline) void release_global(State* state, void* memory, Word flags) {
    __asm {
        mov esi, state
        push flags
        push memory
        mov eax, [esi]
        mov ecx, [esi+4]
        mov edx, [esi+8]
        call rts_custom_global_free_1000cb10
        add esp, 8
        mov [esi], eax
        mov [esi+4], ecx
        mov [esi+8], edx
    }
}

__declspec(noinline) void release_region(State* state, RtsCustomRegion* region) {
    __asm {
        mov esi, state
        push region
        mov eax, [esi]
        mov ecx, [esi+4]
        mov edx, [esi+8]
        call rts_custom_release_region_1000b410
        add esp, 4
        mov [esi], eax
        mov [esi+4], ecx
        mov [esi+8], edx
    }
}

__declspec(noinline) void find_region(State* state, RtsCustomBlock* block) {
    __asm {
        mov esi, state
        push block
        mov eax, [esi]
        mov ecx, [esi+4]
        mov edx, [esi+8]
        call rts_custom_find_region_1000b860
        add esp, 4
        mov [esi], eax
        mov [esi+4], ecx
        mov [esi+8], edx
    }
}

__declspec(noinline) Word lookup_body(State* state, volatile Word* packet) {
    const auto block = packet[1];
    const auto index = reinterpret_cast<volatile std::uint8_t*>(block)[3];
    auto* region = rts_custom_regions_1003f010 + index;
    state->ecx = block;
    state->edx = static_cast<Word>(index) * 96;
    state->eax = reinterpret_cast<Word>(region);
    if (block < reinterpret_cast<Word>(region->begin) || block >= reinterpret_cast<Word>(region->end)) state->eax = 0;
    return 0;
}

__declspec(noinline) Word free_body(State* state, volatile Word* packet) {
    query(state, &rts_memory_direct_enabled_1002bb9c);
    if (static_cast<std::uint8_t>(state->eax)) return 1;
    query(state, &rts_memory_dispatch_enabled_1002bb98);
    if (!static_cast<std::uint8_t>(state->eax)) {
        query(state, &rts_memory_unavailable_1002bb94);
        const auto missing = *reinterpret_cast<volatile Word*>(&rts_custom_missing_provider_1004512c);
        if (missing == 0) *reinterpret_cast<volatile Word*>(&rts_custom_missing_provider_1004512c) = 1;
        state->eax = missing;
        return 0;
    }
    auto* operation = packet - 7;
    operation[1] = packet[1];
    operation[0] = 5;
    for (Word index = 2; index != 7; ++index) operation[index] = 0;
    state->eax = 0;
    state->ecx = reinterpret_cast<Word>(operation);
    state->edx = reinterpret_cast<Word>(packet + 1);
    dispatch_free(state, packet + 1, operation);
    return 0;
}

__declspec(noinline) Word direct_body(State* state, volatile Word* packet) {
    state->eax = packet[1];
    if (state->eax == 0) return 0;
    auto* memory = reinterpret_cast<volatile Word*>(state->eax);
    const auto global = *reinterpret_cast<volatile std::uint8_t*>(&rts_custom_global_mode_10045110);
    state->ecx = (state->ecx & 0xffffff00u) | global;
    if (global != 0) {
        release_global(state, const_cast<Word*>(memory), 0);
        return 0;
    }
    const auto tag = memory[-3];
    auto* header = memory - 3;
    state->edx = tag;
    state->ecx = reinterpret_cast<Word>(header);
    if (tag == 0xbeeff00d) {
        const auto bytes = memory[-1];
        const auto flags = memory[-2];
        const auto allocated = *reinterpret_cast<volatile Word*>(&rts_custom_global_bytes_1003ef7c);
        state->edx = bytes;
        state->eax = flags;
        __asm {
            push flags
            push header
        }
        *reinterpret_cast<volatile Word*>(&rts_custom_global_bytes_1003ef7c) = allocated - bytes;
        __asm {
            mov esi, state
            mov eax, [esi]
            mov ecx, [esi+4]
            mov edx, [esi+8]
            call rts_custom_global_free_1000cb10
            add esp, 8
            mov [esi], eax
            mov [esi+4], ecx
            mov [esi+8], edx
        }
        return 0;
    }
    if (memory[-1] == 0x0abcdef0) {
        state->eax -= 20;
        packet[1] = state->eax;
        return 1;
    }
    packet[1] = state->eax;
    return 2;
}

__declspec(noinline) Word global_body(State* state, volatile Word* packet) {
    auto* memory = reinterpret_cast<void*>(packet[1]);
    __asm {
        mov esi, state
        mov ecx, [esi+4]
        mov edx, [esi+8]
        mov eax, memory
        push eax
        call dword ptr [GlobalFree]
        mov [esi], eax
        mov [esi+4], ecx
        mov [esi+8], edx
    }
    return 0;
}

__declspec(noinline) Word large_body(State* state, volatile Word* packet) {
    const auto enabled = *reinterpret_cast<volatile std::uint8_t*>(&rts_custom_heap_enabled_10045111);
    state->eax = (state->eax & 0xffffff00u) | enabled;
    if (enabled == 0) return 0;
    auto* block = reinterpret_cast<volatile Word*>(packet[1]);
    const auto allocated = *reinterpret_cast<volatile Word*>(&rts_custom_allocated_bytes_10045124);
    const auto bytes = block[0];
    const auto head = *reinterpret_cast<Word* volatile*>(&rts_custom_large_head_1004511c);
    *reinterpret_cast<volatile Word*>(&rts_custom_allocated_bytes_10045124) = allocated - bytes;
    if (head == block) rts_custom_large_head_1004511c = reinterpret_cast<Word*>(block[2]);
    auto* next = reinterpret_cast<volatile Word*>(block[2]);
    if (next != nullptr) next[3] = block[3];
    const auto previous = block[3];
    if (previous != 0) reinterpret_cast<volatile Word*>(previous)[2] = reinterpret_cast<Word>(next);
    const auto flags = block[1];
    state->eax = reinterpret_cast<Word>(block);
    state->ecx = flags;
    state->edx = previous;
    release_global(state, const_cast<Word*>(block), flags);
    return 0;
}

__declspec(noinline) Word region_body(State* state, volatile Word* packet) {
    auto* region = reinterpret_cast<RtsCustomRegion*>(packet[1]);
    const auto flags = region->allocation_flags;
    auto* begin = region->begin;
    state->eax = flags;
    state->ecx = reinterpret_cast<Word>(begin);
    release_global(state, begin, flags);
    state->eax = 0;
    region->allocation_flags = 0;
    region->begin = nullptr;
    region->end = nullptr;
    return 0;
}

__declspec(noinline) Word small_body(State* state, volatile Word* packet) {
    const auto enabled = *reinterpret_cast<volatile std::uint8_t*>(&rts_custom_heap_enabled_10045111);
    state->eax = (state->eax & 0xffffff00u) | enabled;
    if (enabled == 0) return 0;
    const auto memory = packet[1];
    state->eax = memory;
    const auto address = memory - 4u;
    if (address == 0) return 0;
    auto* block = reinterpret_cast<RtsCustomBlock*>(address);
    find_region(state, block);
    auto* region = reinterpret_cast<RtsCustomRegion*>(state->eax);
    if (region == nullptr) return 0;
    const auto tag = block->tag;
    const auto allocated = *reinterpret_cast<volatile Word*>(&rts_custom_allocated_bytes_10045124);
    __asm push block
    state->edx = allocated - (tag & 0xfffffeu) * 2u;
    state->ecx = reinterpret_cast<Word>(region);
    *reinterpret_cast<volatile Word*>(&rts_custom_allocated_bytes_10045124) = state->edx;
    __asm {
        mov esi, state
        mov eax, [esi]
        mov ecx, [esi+4]
        mov edx, [esi+8]
        call RtsCustomRegion::release_block_1000bd50
        mov [esi], eax
        mov [esi+4], ecx
        mov [esi+8], edx
    }
    state->eax = region->allocated_blocks;
    if (state->eax != 0) return 0;
    if ((region->flags & 1) == 0) {
        Word empty = 0;
        auto cursor = reinterpret_cast<Word>(rts_custom_regions_1003f010) + 9u;
        for (Word remaining = 256; remaining != 0; --remaining, cursor += sizeof(RtsCustomRegion)) {
            auto* fields = reinterpret_cast<volatile Word*>(cursor);
            const auto begin = *reinterpret_cast<volatile Word*>(cursor + 0x50);
            if (begin != 0 && *fields == 0) ++empty;
        }
        state->eax = cursor;
        state->ecx = 0;
        state->edx = empty;
        if (empty <= *reinterpret_cast<volatile Word*>(&rts_custom_empty_region_limit_1002b4a0)) return 0;
    }
    release_region(state, region);
    return 0;
}
}

// rts.dll 1000C5B0..1000C631. The helper selects the original true tail.
__declspec(naked) void __cdecl rts_memory_free_1000c5b0(void*) {
    RTS_RAW_SAVE_PACKET
    __asm call free_body
    __asm lea esp, [esp+8]
    __asm test eax, eax
    RTS_RAW_RESTORE_PACKET
    __asm jnz direct_tail
    __asm ret
direct_tail:
    __asm jmp rts_memory_free_direct_1000c200
}

// rts.dll 1000C200..1000C26A. Both tails retain the actual rewritten argument word.
__declspec(naked) void __cdecl rts_memory_free_direct_1000c200(void*) {
    RTS_RAW_SAVE_PACKET
    __asm call direct_body
    __asm lea esp, [esp+8]
    __asm test eax, eax
    __asm jz finished
    __asm cmp eax, 1
    RTS_RAW_RESTORE_PACKET
    __asm jz large_tail
    __asm jmp rts_custom_free_small_1000b710
large_tail:
    __asm jmp rts_custom_free_large_1000b500
finished:
    RTS_RAW_RESTORE_PACKET
    __asm ret
}

// rts.dll 1000CB10/12B, 1000B500/85B, 1000B410/32B, 1000B710/133B.
RTS_RAW_RETURN_ENTRY(rts_custom_global_free_1000cb10, (void*, Word), global_body)
RTS_RAW_RETURN_ENTRY(rts_custom_free_large_1000b500, (Word*), large_body)
RTS_RAW_RETURN_ENTRY(rts_custom_release_region_1000b410, (RtsCustomRegion*), region_body)
RTS_RAW_RETURN_ENTRY(rts_custom_free_small_1000b710, (void*), small_body)

// rts.dll 1000B860..1000B882. The rejected lookup retains block and index*96.
__declspec(naked) RtsCustomRegion* __cdecl rts_custom_find_region_1000b860(RtsCustomBlock*) {
    RTS_RAW_SAVE_PACKET
    __asm call lookup_body
    __asm lea esp, [esp+8]
    RTS_RAW_RESTORE_PACKET
    __asm ret
}
}
