#include "layout_text_methods.h"

namespace nr2003::menus {
// NR2003.exe 005FA9D0..005FA9E5.
__declspec(noinline) std::uint32_t __cdecl layout_text_length_005fa9d0(const std::uint16_t* text) {
    struct Capture { const volatile std::uint16_t* cursor; std::uint32_t count; }; volatile Capture saved;
    saved.cursor = text;
    saved.count = 0;
    while (*saved.cursor) { saved.cursor += 1; ++saved.count; }
    return saved.count;
}

// NR2003.exe 005FA9F0..005FAA17.
__declspec(noinline) std::uint16_t* __cdecl copy_layout_text_005fa9f0(std::uint16_t* output, const std::uint16_t* input) {
    struct Capture { std::uint16_t* output; std::uint16_t value; std::uint32_t delta; }; volatile Capture saved;
    saved.output = output;
    saved.value = *reinterpret_cast<const volatile std::uint16_t*>(input);
    if (saved.value) {
        saved.delta = reinterpret_cast<std::uint32_t>(input) - reinterpret_cast<std::uint32_t>(saved.output);
        do {
            *reinterpret_cast<volatile std::uint16_t*>(saved.output) = saved.value;
            saved.value = *reinterpret_cast<const volatile std::uint16_t*>(saved.delta + reinterpret_cast<std::uint32_t>(saved.output) + 2u);
            saved.output += 1;
        } while (saved.value);
    }
    *reinterpret_cast<volatile std::uint16_t*>(saved.output) = 0;
    return saved.output;
}

static __declspec(noinline) std::uint32_t __cdecl equal_layout_text_body(const std::uint16_t* left, const std::uint16_t* right, std::uint32_t raw) {
    if (left == right) return (raw & 0xFFFFFF00u) | 1u;
    if (!left || !right) return raw & 0xFFFFFF00u;
    auto length = layout_text_length_005fa9d0(left);
    auto second = layout_text_length_005fa9d0(right);
    if (length != second) return second & 0xFFFFFF00u;
    auto first_byte = reinterpret_cast<const volatile std::uint8_t*>(left);
    auto second_byte = reinterpret_cast<const volatile std::uint8_t*>(right);
    std::uint32_t bytes = length * 2u;
    while (bytes) {
        --bytes;
        auto second_value = *second_byte++;
        auto first_value = *first_byte++;
        if (first_value != second_value) return 0;
    }
    return 1;
}

// NR2003.exe 005FAA90..005FAADF. Early returns replace only AL.
__declspec(naked) std::uint32_t __cdecl equal_layout_text_005faa90(const std::uint16_t*, const std::uint16_t*) {
    __asm {
        push eax
        push dword ptr [esp+0Ch]
        push dword ptr [esp+0Ch]
        call equal_layout_text_body
        add esp, 0Ch
        ret
    }
}
}
