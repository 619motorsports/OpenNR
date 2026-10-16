#pragma once

#include <cstdint>

namespace nr::physics::raw_memory_detail {
using Word = std::uint32_t;
struct State { Word eax, ecx, edx; };
static_assert(sizeof(State) == 12);
static_assert(sizeof(void*) == 4);
}

// Reserve native dispatch scratch before any transport state.
#define RTS_RAW_SAVE_PACKET \
    __asm sub esp, 1ch \
    __asm push edx \
    __asm push ecx \
    __asm push eax \
    __asm lea eax, [esp+28h] \
    __asm push eax \
    __asm lea eax, [esp+4] \
    __asm push eax

#define RTS_RAW_RESTORE_PACKET \
    __asm pop eax \
    __asm pop ecx \
    __asm pop edx \
    __asm lea esp, [esp+1ch]

#define RTS_RAW_RETURN_ENTRY(name, signature, helper) \
    __declspec(naked) void __cdecl name signature { \
        RTS_RAW_SAVE_PACKET \
        __asm call helper \
        __asm lea esp, [esp+8] \
        RTS_RAW_RESTORE_PACKET \
        __asm ret \
    }
