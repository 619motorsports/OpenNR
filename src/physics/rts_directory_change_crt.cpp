#include "rts_directory_change.h"

namespace nr::physics {

// rts.dll 100181B0, 134 bytes. The drive environment name reuses the incoming pointer word.
std::int32_t __cdecl rts_change_directory_crt_100181b0(const char* path) {
    char directory[264];
    if (SetCurrentDirectoryA(path) != 0 && GetCurrentDirectoryA(261, directory) != 0) {
        const auto first = *reinterpret_cast<const volatile std::uint8_t*>(directory);
        if ((first != '\\' && first != '/') ||
            first != *reinterpret_cast<const volatile std::uint8_t*>(directory + 1)) {
            // The environment name must use the native argument word, not the /GS copy.
            volatile std::uint8_t* name;
            __asm {
                lea eax, [ebp + 8]
                mov name, eax
            }
            name[0] = '=';
            const auto upper = rts_multibyte_upper_1001cbe0(first);
            name[3] = 0;
            name[1] = static_cast<std::uint8_t>(upper);
            name[2] = ':';
            if (SetEnvironmentVariableA(reinterpret_cast<const char*>(const_cast<std::uint8_t*>(name)), directory) == 0) goto failure;
        }
        return 0;
    }
failure:
    rts_dosmaperr(GetLastError());
    return -1;
}

// rts.dll 1001CBE0, 123 bytes. Preserve the two argument-word BYTES passed to the actual locale mapper.
std::uint32_t __cdecl rts_multibyte_upper_1001cbe0(std::uint32_t character) {
    const auto input = *reinterpret_cast<volatile std::uint32_t*>(&character);
    if (input <= 255u) {
        if ((*reinterpret_cast<volatile std::uint8_t*>(rts_mbctype + input + 1u) & 0x20u) == 0x20u)
            return *reinterpret_cast<volatile std::uint8_t*>(rts_mbcasemap + input);
    } else {
        auto* word = reinterpret_cast<volatile std::uint8_t*>(&character);
        word[3] = static_cast<std::uint8_t>(input);
        const auto lead = static_cast<std::uint8_t>(input >> 8);
        word[2] = lead;
        if ((*reinterpret_cast<volatile std::uint8_t*>(rts_mbctype + lead + 1u) & 4u) != 0) {
            std::uint8_t mapped[2];
            const auto codepage = *reinterpret_cast<volatile std::uint32_t*>(&rts_mbcodepage);
            const auto locale = *reinterpret_cast<volatile std::uint32_t*>(&rts_mblcid);
            if (rts_crtLCMapStringA(locale, 512, reinterpret_cast<const char*>(&character) + 2, 2,
                reinterpret_cast<char*>(mapped), 2, codepage, 1) != 0) {
                const auto high = *reinterpret_cast<volatile std::uint8_t*>(mapped);
                const auto low = *reinterpret_cast<volatile std::uint8_t*>(mapped + 1);
                return (static_cast<std::uint32_t>(high) << 8) + low;
            }
        }
    }
    return input;
}

}
