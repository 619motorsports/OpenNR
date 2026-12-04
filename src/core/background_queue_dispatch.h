#pragma once

#include <cstdarg>
#include <cstdint>

namespace nr2003::core::background_queue {
#pragma pack(push, 1)
struct Word { std::uint32_t value; };
#pragma pack(pop)

inline volatile Word& word(void* address) { return *static_cast<volatile Word*>(address); }

using Callback = void (__cdecl*)(std::uint32_t, void*, ...);

// Main 004FB7D0 / Server 004FB2E0. Keep single NULs between names.
template<int (__cdecl* Upper)(int)>
void copy_names(char* target, const char* source) {
    unsigned i = 0;
    for (; i < 0x4000 - 2; ++i) {
        const auto byte = static_cast<signed char>(source[i]);
        if (!byte && (!i || !source[i + 1])) break;
        target[i] = static_cast<char>(Upper(byte));
    }
    target[i] = target[i + 1] = '\0';
}

// Main 004FABF0 / Server 004FA700. The queue banks use separate image storage.
template<auto& Image, unsigned Base, unsigned AddressShift, int (__cdecl* Upper)(int)>
void __cdecl dispatch(std::uint32_t command, void* argument, ...) {
    const auto cell = [](unsigned server) { return Image + (server + AddressShift - Base); };
    switch (command) {
    case 0:
        word(cell(0x00beaeb6)).value = reinterpret_cast<std::uintptr_t>(argument);
        break;
    case 1:
        copy_names<Upper>(reinterpret_cast<char*>(cell(0x00b659a8)), static_cast<const char*>(argument));
        break;
    case 3: {
        std::va_list next;
        va_start(next, argument);
        const auto* const snapshot = va_arg(next, const std::uint8_t*);
        va_end(next);
        copy_names<Upper>(reinterpret_cast<char*>(cell(0x00b699a8)),
                         reinterpret_cast<const char*>(snapshot + 0x4004));
        const auto* const words = reinterpret_cast<const Word*>(snapshot);
        auto count = words[0x1000].value;
        auto& count_cell = word(cell(0x00b6d9a8)).value;
        count_cell = count;
        if (count > 0x1000) count_cell = count = 0x1000;
        auto* const target = reinterpret_cast<Word*>(cell(0x00b3b860));
        for (unsigned i = 0; i < count; ++i) target[i].value = words[i].value;
        break;
    }
    case 5:
        word(argument).value = reinterpret_cast<std::uintptr_t>(cell(0x00b3f8b0));
        word(static_cast<std::uint8_t*>(argument) + 4).value = word(cell(0x00b659a0)).value;
        break;
    case 6:
        word(cell(0x00b659a0)).value = 0;
        break;
    }
}
} // namespace nr2003::core::background_queue
