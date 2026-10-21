#include "ogl_startup_profile.h"
#include "ogl_float_conversion.h"
#include "ogl_crt_error.h"

#pragma optimize("", off)
namespace nr::graphics {
// rend_ogl.dll 1005EC6B..1005ECE9. The three trailing arguments are unused.
OglProfileNumber* __cdecl convert_ogl_profile_number_1005ec6b(OglProfileNumber* volatile output, const char* volatile text,
    std::uint32_t, std::uint32_t, std::uint32_t) {
#pragma pack(push, 1)
    struct { OglExtended12 extended; double value; const char* end; } scratch;
#pragma pack(pop)
    static_assert(sizeof(scratch) == 24 && offsetof(decltype(scratch), value) == 12 && offsetof(decltype(scratch), end) == 20);
    std::uint32_t status = 0;
    auto parsed = parse_ogl_extended_100626ca(&scratch.extended, &scratch.end, text, 0, 0, 0, 0);
    if (parsed & 4) { status = 0x200; scratch.value = 0; }
    else {
        auto packed = pack_ogl_double_1005fcba(&scratch.extended, &scratch.value);
        if ((parsed & 2) != 0 || packed == 1) status = 0x80;
        if ((parsed & 1) != 0 || packed == 2) status |= 0x100;
    }
    auto* destination = output;
    const auto consumed = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(scratch.end) - reinterpret_cast<std::uintptr_t>(text));
    // Keep the native x87 load/store, including signaling-NaN and exception behavior.
    auto* value = &scratch.value;
    __asm {
        mov eax, value
        fld qword ptr [eax]
    }
    reinterpret_cast<volatile OglProfileNumber*>(destination)->status = status;
    __asm {
        mov eax, destination
        fstp qword ptr [eax+10h]
    }
    reinterpret_cast<volatile OglProfileNumber*>(destination)->consumed = consumed;
    return destination;
}

// rend_ogl.dll 1005A33B..1005A391. Skip unsigned source bytes using the current locale state.
double __cdecl parse_ogl_profile_number_1005a33b(const char* text) {
    auto* input = reinterpret_cast<const volatile std::uint8_t*>(text);
    for (;;) {
        const auto width = ogl_multibyte_width_10072bac;
        const auto character = *input;
        const auto space = width > 1 ? classify_ogl_character_1005d34b(character, 8)
            : *reinterpret_cast<const volatile std::uint8_t*>(reinterpret_cast<const char*>(ogl_character_types_100729a0) + character * 2) & 8;
        if (space == 0) break;
        ++input;
    }
    const char* source = reinterpret_cast<const char*>(const_cast<const std::uint8_t*>(input));
    const auto size = ogl_strlen_1005d2d0(source);
    OglProfileNumber result;
    return convert_ogl_profile_number_1005ec6b(&result, source, size, 0, 0)->value;
}
}
#pragma optimize("", on)
