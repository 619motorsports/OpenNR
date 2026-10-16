#include "session_protected_double.h"
#include "core/game_main.h"

namespace nr2003::network {
__declspec(noinline) std::uint64_t __cdecl fill_double_cycles_words(
    std::uint64_t raw, void* storage, std::uint32_t count) {
    auto* output = static_cast<std::uint8_t*>(storage);
    if (static_cast<std::int32_t>(count) >= 4) {
        auto words = count >> 2;
        count -= words * 4u;
        do {
            raw = core::rdtsc_005cfcfc();
            *reinterpret_cast<volatile std::uint32_t*>(output) = static_cast<std::uint32_t>(raw);
            output += 4;
        } while (--words != 0);
    }
    while (count != 0) {
        raw = core::rdtsc_005cfcfc();
        *static_cast<volatile std::uint8_t*>(output) = static_cast<std::uint8_t>(raw);
        ++output;
        --count;
    }
    return raw;
}

// NR2003.exe 0040C050..0040C08D. The zero-length path retains incoming EDX:EAX.
__declspec(naked) std::uint64_t __stdcall fill_double_cycles_0040c050(void*, std::uint32_t) {
    __asm {
        push ebp
        mov ebp, esp
        push dword ptr [ebp + 0Ch]
        push dword ptr [ebp + 8]
        push edx
        push eax
        call fill_double_cycles_words
        add esp, 10h
        pop ebp
        ret 8
    }
}
}
