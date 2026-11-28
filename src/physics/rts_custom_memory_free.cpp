#include "rts_custom_memory.h"
#include "rts_memory_raw_transport.h"
#include "rts_persistent_fields.h"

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

// RTS 1000C5B0, complete native frame and outgoing argument homes.
#pragma runtime_checks("", off)
__declspec(naked) void __cdecl rts_memory_free_1000c5b0(void*) {
    __asm {
    native_1000c5b0:
        call	dword ptr [rts_memory_direct_enabled_1002bb9c]
    native_1000c5b6:
        test	al, al
    native_1000c5b8:
        je	native_1000c5bf
    native_1000c5ba:
        jmp	rts_memory_free_direct_1000c200
    native_1000c5bf:
        call	dword ptr [rts_memory_dispatch_enabled_1002bb98]
    native_1000c5c5:
        test	al, al
    native_1000c5c7:
        je	native_1000c5ce
    native_1000c5c9:
        _emit 0e9h
        _emit 022h
        _emit 0
        _emit 0
        _emit 0
    native_1000c5ce:
        call	dword ptr [rts_memory_unavailable_1002bb94]
    native_1000c5d4:
        test	al, al
    native_1000c5d6:
        mov	eax, dword ptr [rts_custom_missing_provider_1004512c]
    native_1000c5db:
        test	eax, eax
    native_1000c5dd:
        jne	native_1000c5e9
    native_1000c5df:
        mov	dword ptr [rts_custom_missing_provider_1004512c], 1h
    native_1000c5e9:
        ret
        _emit 090h
        _emit 090h
        _emit 090h
        _emit 090h
        _emit 090h
        _emit 090h
    native_1000c5f0:
        sub	esp, 1ch
    native_1000c5f3:
        mov	eax, dword ptr [esp + 20h]
    native_1000c5f7:
        _emit 08dh
        _emit 04ch
        _emit 024h
        _emit 0
    native_1000c5fb:
        lea	edx, [esp + 20h]
    native_1000c5ff:
        mov	dword ptr [esp + 4h], eax
    native_1000c603:
        push	ecx
    native_1000c604:
        xor	eax, eax
    native_1000c606:
        push	edx
    native_1000c607:
        push	rts_memory_operation_1000c110
    native_1000c60c:
        mov	dword ptr [esp + 0ch], 5h
    native_1000c614:
        mov	dword ptr [esp + 14h], eax
    native_1000c618:
        mov	dword ptr [esp + 18h], eax
    native_1000c61c:
        mov	dword ptr [esp + 1ch], eax
    native_1000c620:
        mov	dword ptr [esp + 20h], eax
    native_1000c624:
        mov	dword ptr [esp + 24h], eax
    native_1000c628:
        call	dword ptr [rts_memory_dispatch_1002bba0]
    native_1000c62e:
        add	esp, 28h
    native_1000c631:
        ret
    }
}
#pragma runtime_checks("", restore)

// RTS 1000C200, complete native frame and outgoing argument homes.
#pragma runtime_checks("", off)
__declspec(naked) void __cdecl rts_memory_free_direct_1000c200(void*) {
    __asm {
    native_1000c200:
        mov	eax, dword ptr [esp + 4h]
    native_1000c204:
        test	eax, eax
    native_1000c206:
        je	native_1000c21d
    native_1000c208:
        mov	cl, byte ptr [rts_custom_global_mode_10045110]
    native_1000c20e:
        test	cl, cl
    native_1000c210:
        je	native_1000c21e
    native_1000c212:
        push	0h
    native_1000c214:
        push	eax
    native_1000c215:
        call	rts_custom_global_free_1000cb10
    native_1000c21a:
        add	esp, 8h
    native_1000c21d:
        ret
    native_1000c21e:
        mov	edx, dword ptr [eax - 0ch]
    native_1000c221:
        lea	ecx, [eax - 0ch]
    native_1000c224:
        cmp	edx, 0beeff00dh
    native_1000c22a:
        jne	native_1000c24d
    native_1000c22c:
        mov	edx, dword ptr [eax - 4h]
    native_1000c22f:
        mov	eax, dword ptr [eax - 8h]
    native_1000c232:
        push	esi
    native_1000c233:
        mov	esi, dword ptr [rts_custom_global_bytes_1003ef7c]
    native_1000c239:
        sub	esi, edx
    native_1000c23b:
        push	eax
    native_1000c23c:
        push	ecx
    native_1000c23d:
        mov	dword ptr [rts_custom_global_bytes_1003ef7c], esi
    native_1000c243:
        call	rts_custom_global_free_1000cb10
    native_1000c248:
        add	esp, 8h
    native_1000c24b:
        pop	esi
    native_1000c24c:
        ret
    native_1000c24d:
        cmp	dword ptr [eax - 4h], 0abcdef0h
    native_1000c254:
        jne	native_1000c262
    native_1000c256:
        add	eax, -14h
    native_1000c259:
        mov	dword ptr [esp + 4h], eax
    native_1000c25d:
        jmp	rts_custom_free_large_1000b500
    native_1000c262:
        mov	dword ptr [esp + 4h], eax
    native_1000c266:
        jmp	rts_custom_free_small_1000b710
    }
}
#pragma runtime_checks("", restore)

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

// Preserve an enclosing caller's actual free argument and dispatch output word.
void __cdecl rts_memory_free_from_home(State* state, volatile Word* home) {
    auto* packet = home - 1;
    if (!free_body(state, packet)) return;
    const auto tail = direct_body(state, packet);
    if (tail == 1) large_body(state, packet);
    else if (tail == 2) small_body(state, packet);
}
}


namespace nr::physics {

// RTS 1000C110..1000C1CA, 187 bytes. Complete memory-operation dispatcher.
void __cdecl rts_memory_operation_1000c110(std::int32_t* output, std::uint32_t* operation) {
    using persistent_detail::word;
    auto* const captured = reinterpret_cast<std::uint32_t*>(
        static_cast<std::uintptr_t>(word(&operation)));
    const auto command = word(captured);
    std::uint32_t result = 0;
    switch (command) {
    case 0: {
        const auto enabled = word(captured, 4) != 0;
        // The native packet retains the operation pointer's upper three bytes.
        const auto argument = (reinterpret_cast<std::uintptr_t>(captured) & 0xffffff00u) |
            static_cast<std::uint32_t>(enabled);
        rts_memory_set_mode_direct_1000c300(argument);
        break;
    }
    case 1:
        result = static_cast<std::uint32_t>(rts_memory_initialize_direct_1000bf10(0));
        break;
    case 2:
        rts_memory_shutdown_direct_1000bf40();
        break;
    case 3:
        result = static_cast<std::uint32_t>(rts_memory_trim_direct_1000bf70(15));
        break;
    case 4: {
        const auto bytes = word(captured, 8);
        auto** target = reinterpret_cast<void**>(static_cast<std::uintptr_t>(word(captured, 4)));
        result = static_cast<std::uint32_t>(rts_memory_allocate_direct_1000c050(target, bytes));
        break;
    }
    case 5: {
        auto* memory = reinterpret_cast<void*>(static_cast<std::uintptr_t>(word(captured, 4)));
        rts_memory_free_direct_1000c200(memory);
        break;
    }
    case 6: {
        const auto bytes = word(captured, 8);
        auto** target = reinterpret_cast<void**>(static_cast<std::uintptr_t>(word(captured, 4)));
        result = static_cast<std::uint32_t>(rts_memory_resize_direct_1000c290(target, bytes));
        break;
    }
    case 7: {
        auto* memory = reinterpret_cast<void*>(static_cast<std::uintptr_t>(word(captured, 4)));
        rts_memory_query_direct_1000c270(memory);
        break;
    }
    case 8: {
        const auto fourth = word(captured, 16);
        const auto third = word(captured, 12);
        const auto bytes = word(captured, 8);
        auto** target = reinterpret_cast<void**>(static_cast<std::uintptr_t>(word(captured, 4)));
        result = static_cast<std::uint32_t>(
            rts_memory_allocate_extended_direct_1000c310(target, bytes, third, fourth));
        break;
    }
    case 9: {
        auto* memory = reinterpret_cast<void*>(static_cast<std::uintptr_t>(word(captured, 4)));
        rts_memory_release_direct_1000c2f0(memory);
        break;
    }
    default:
        break;
    }
    auto* target = reinterpret_cast<std::int32_t*>(static_cast<std::uintptr_t>(word(&output)));
    if (target != nullptr) {
        word(target) = result;
    }
}

} // namespace nr::physics
