#include "rts_custom_memory.h"
#include "rts_memory_allocate_internal.h"

namespace nr::physics {

// rts.dll 0x1000cb00, 14 bytes. The second argument is unused.
void* __cdecl rts_custom_global_allocate_1000cb00(std::uint32_t bytes, std::uint32_t*) {
    return GlobalAlloc(0, bytes);
}

#pragma runtime_checks("", off)
namespace {
using Word = std::uint32_t;
volatile Word* relative(volatile Word* home, std::int32_t bytes) {
    return reinterpret_cast<volatile Word*>(reinterpret_cast<std::uintptr_t>(home) + bytes);
}
void** output_pointer(Word value) { return reinterpret_cast<void**>(value); }

std::int32_t __cdecl allocate_direct_from_home(volatile Word* home) {
    const auto heap = *reinterpret_cast<volatile std::uint8_t*>(&rts_custom_heap_enabled_10045111);
    const auto global = *reinterpret_cast<volatile std::uint8_t*>(&rts_custom_global_mode_10045110);
    if (heap != 0 && global == 0) {
        const auto bytes = home[1];
        const auto amount = bytes > 1 ? bytes : 1;
        *relative(home, -12) = 0;
        *relative(home, -16) = amount;
        const auto target = home[0];
        *relative(home, -20) = target;
        return rts_custom_allocate_1000b5e0(output_pointer(target), amount, 0) != 0;
    }
    if (global != 0) {
        const auto bytes = home[1];
        *relative(home, -12) = bytes;
        *relative(home, -16) = 0;
        auto* block = GlobalAlloc(0, bytes);
        auto** target = output_pointer(home[0]);
        *reinterpret_cast<void* volatile*>(target) = block;
        return block != nullptr;
    }
    const auto bytes = home[1];
    *relative(home, -12) = reinterpret_cast<std::uintptr_t>(home + 1);
    const auto aligned = (bytes + 15u) & 0xfffffffcu;
    *relative(home, -16) = aligned;
    auto* block = static_cast<volatile Word*>(rts_custom_global_allocate_1000cb00(
        aligned, const_cast<Word*>(home + 1)));
    if (block == nullptr) return 0;
    auto** target = output_pointer(home[0]);
    block[0] = 0xbeeff00d;
    const auto requested = home[1];
    block[2] = aligned;
    block[1] = requested;
    *reinterpret_cast<void* volatile*>(target) = const_cast<std::uint32_t*>(block) + 3;
    const auto allocated = *reinterpret_cast<volatile std::uint32_t*>(&rts_custom_global_bytes_1003ef7c);
    *reinterpret_cast<volatile std::uint32_t*>(&rts_custom_global_bytes_1003ef7c) = allocated + aligned;
    return 1;
}
}

// rts.dll 0x1000c050, 167 bytes. Retain the original output and size words.
__declspec(naked) std::int32_t __cdecl rts_memory_allocate_direct_1000c050(void**, std::uint32_t) {
    __asm {
        lea eax, [esp+4]
        sub esp, 10h
        push eax
        call allocate_direct_from_home
        add esp, 14h
        ret
    }
}

// rts.dll 0x1000c530, 107 instruction bytes in two ranges.
std::int32_t __cdecl rts_memory_allocate_from_home(volatile Word* home) {
    if ((*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_direct_enabled_1002bb9c))() != 0) {
        return allocate_direct_from_home(home);
    }
    if ((*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_dispatch_enabled_1002bb98))() == 0) return 0;
    const auto output = home[0];
    const auto bytes = home[1];
    auto* operation = relative(home, -32);
    operation[1] = output;
    operation[3] = 0;
    operation[4] = 0;
    operation[5] = 0;
    operation[6] = 0;
    *relative(home, -36) = reinterpret_cast<std::uintptr_t>(operation);
    *relative(home, -40) = reinterpret_cast<std::uintptr_t>(home);
    *relative(home, -44) = reinterpret_cast<std::uintptr_t>(rts_memory_operation_1000c110);
    operation[0] = 4;
    operation[2] = bytes;
    (*reinterpret_cast<RtsMemoryDispatch volatile*>(&rts_memory_dispatch_1002bba0))(
        rts_memory_operation_1000c110,
        reinterpret_cast<void**>(const_cast<Word*>(home)), const_cast<Word*>(operation));
    return static_cast<std::int32_t>(home[0]);
}

// Both native ranges share S+4 and the seven-word operation at S-28.
__declspec(naked) std::int32_t __cdecl rts_memory_allocate_1000c530(void**, std::uint32_t) {
    __asm {
        lea eax, [esp+4]
        sub esp, 28h
        push eax
        call rts_memory_allocate_from_home
        add esp, 2ch
        ret
    }
}
#pragma runtime_checks("", restore)
}
