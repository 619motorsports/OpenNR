#include "rts_custom_memory.h"
#include "rts_memory_raw_transport.h"

namespace nr::physics {

namespace {
using raw_memory_detail::State;
using raw_memory_detail::Word;

template<class Function>
__declspec(noinline) void invoke0(State* state, Function target) {
    __asm {
        mov esi, state
        mov eax, [esi]
        mov ecx, [esi+4]
        mov edx, [esi+8]
        call target
        mov [esi], eax
        mov [esi+4], ecx
        mov [esi+8], edx
    }
}

template<class Function>
__declspec(noinline) void invoke1(State* state, Function target, Word first) {
    __asm {
        mov esi, state
        push first
        mov eax, [esi]
        mov ecx, [esi+4]
        mov edx, [esi+8]
        call target
        add esp, 4
        mov [esi], eax
        mov [esi+4], ecx
        mov [esi+8], edx
    }
}

template<class Function>
__declspec(noinline) void invoke2(State* state, Function target, Word first, Word second) {
    __asm {
        mov esi, state
        push second
        push first
        mov eax, [esi]
        mov ecx, [esi+4]
        mov edx, [esi+8]
        call target
        add esp, 8
        mov [esi], eax
        mov [esi+4], ecx
        mov [esi+8], edx
    }
}

template<class Function>
__declspec(noinline) void invoke4(State* state, Function target, Word first, Word second, Word third, Word last) {
    __asm {
        mov esi, state
        push last
        push third
        push second
        push first
        mov eax, [esi]
        mov ecx, [esi+4]
        mov edx, [esi+8]
        call target
        add esp, 16
        mov [esi], eax
        mov [esi+4], ecx
        mov [esi+8], edx
    }
}

__declspec(noinline) Word operation_body(State* state, volatile Word* packet) {
    auto* operation = reinterpret_cast<Word*>(packet[2]);
    auto* words = reinterpret_cast<volatile std::uint32_t*>(operation);
    std::int32_t result = 0;
    const auto opcode = words[0];
    state->eax = reinterpret_cast<Word>(operation);
    state->ecx = opcode;
    switch (opcode) {
    case 0: {
        const auto value = words[1];
        const auto enabled = value != 0;
        const auto argument = (reinterpret_cast<std::uint32_t>(operation) & 0xffffff00u) | static_cast<std::uint32_t>(enabled);
        state->edx = value;
        state->eax = argument;
        invoke1(state, rts_memory_set_mode_direct_1000c300, argument);
        break;
    }
    case 1:
        invoke1(state, rts_memory_initialize_direct_1000bf10, 0);
        result = static_cast<std::int32_t>(state->eax);
        break;
    case 2: invoke0(state, rts_memory_shutdown_direct_1000bf40); break;
    case 3:
        invoke1(state, rts_memory_trim_direct_1000bf70, 15);
        result = static_cast<std::int32_t>(state->eax);
        break;
    case 4: {
        const auto bytes = words[2];
        auto** target = reinterpret_cast<void**>(words[1]);
        state->ecx = bytes;
        state->edx = reinterpret_cast<Word>(target);
        invoke2(state, rts_memory_allocate_direct_1000c050, state->edx, bytes);
        result = static_cast<std::int32_t>(state->eax);
        break;
    }
    case 5:
        state->eax = words[1];
        invoke1(state, rts_memory_free_direct_1000c200, state->eax);
        break;
    case 6: {
        const auto bytes = words[2];
        auto** target = reinterpret_cast<void**>(words[1]);
        state->ecx = bytes;
        state->edx = reinterpret_cast<Word>(target);
        invoke2(state, rts_memory_resize_direct_1000c290, state->edx, bytes);
        result = static_cast<std::int32_t>(state->eax);
        break;
    }
    case 7:
        state->eax = words[1];
        invoke1(state, rts_memory_query_direct_1000c270, state->eax);
        break;
    case 8: {
        const auto last = words[4];
        const auto third = words[3];
        const auto bytes = words[2];
        auto** target = reinterpret_cast<void**>(words[1]);
        state->ecx = bytes;
        state->edx = reinterpret_cast<Word>(target);
        invoke4(state, rts_memory_allocate_extended_direct_1000c310, state->edx, bytes, third, last);
        result = static_cast<std::int32_t>(state->eax);
        break;
    }
    case 9:
        state->eax = words[1];
        invoke1(state, rts_memory_release_direct_1000c2f0, state->eax);
        break;
    }
    auto* target = reinterpret_cast<std::int32_t*>(packet[1]);
    if (target != nullptr) *reinterpret_cast<volatile std::int32_t*>(target) = result;
    state->eax = reinterpret_cast<Word>(target);
    return 0;
}
}

// rts.dll 1000C110..1000C1CA. The late output pointer replaces only EAX.
RTS_RAW_RETURN_ENTRY(rts_memory_operation_1000c110, (std::int32_t*, Word*), operation_body)

}
