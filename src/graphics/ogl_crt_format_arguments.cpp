#include "ogl_crt_format.h"

namespace nr::graphics {

// rend_ogl.dll 1005C0F2, 13 bytes. Reload the cursor after its actual word changes.
std::uint32_t __cdecl ogl_format_argument_1005c0f2(volatile std::uint32_t* volatile cursor) {
    auto word = cursor;
    *word = *word + 4u;
    const auto address = *word;
    return *reinterpret_cast<const volatile std::uint32_t*>(address - 4u);
}

// rend_ogl.dll 1005C0FF, 16 bytes. Read low then high, without a floating-point load.
std::uint64_t __cdecl ogl_format_argument64_1005c0ff(volatile std::uint32_t* volatile cursor) {
    auto word = cursor;
    *word = *word + 8u;
    const auto address = *word;
    const auto low = *reinterpret_cast<const volatile std::uint32_t*>(address - 8u);
    const auto high = *reinterpret_cast<const volatile std::uint32_t*>(address - 4u);
    OglFormatDoubleWord result;
    result.words.low = low;
    result.words.high = high;
    return result.value;
}

// rend_ogl.dll 1005C10F, 14 bytes. Native MOV AX retains the advanced address's upper bits.
std::uint32_t __cdecl ogl_format_argument16_1005c10f(volatile std::uint32_t* volatile cursor) {
    auto word = cursor;
    *word = *word + 4u;
    const auto address = *word;
    const auto value = *reinterpret_cast<const volatile std::uint16_t*>(address - 4u);
    return (address & 0xffff0000u) | value;
}

// rend_ogl.dll 10059E2E, 82 bytes. Only the four native stream words are initialized.
__declspec(noinline) std::int32_t __cdecl format_ogl_effect_name_10059e2e(char*, const char*, ...) {
    OglCrtStream scratch;
    volatile std::uint32_t* packet;
    __asm {
        lea eax, [ebp + 8]
        mov packet, eax
    }
    auto destination = reinterpret_cast<char*>(packet[0]);
    scratch.base = destination;
    scratch.cursor = destination;
    auto arguments = const_cast<const std::uint32_t*>(packet + 2);
    scratch.flags = 0x42;
    // The cursor argument is already pending when the native count word changes.
    __asm { push arguments }
    auto format = packet[1];
    __asm { push format }
    scratch.count = 0x7fffffff;
    auto stream = &scratch;
    std::int32_t result;
    __asm {
        push stream
        call ogl_format_stream_1005b913
        add esp, 0xc
        mov result, eax
    }
    const auto available = static_cast<std::int32_t>(static_cast<std::uint32_t>(scratch.count) - 1u);
    scratch.count = available;
    if (available < 0) ogl_flush_character_1005c6fc(0, &scratch);
    else *reinterpret_cast<volatile std::uint8_t*>(scratch.cursor) &= 0;
    return result;
}

}
