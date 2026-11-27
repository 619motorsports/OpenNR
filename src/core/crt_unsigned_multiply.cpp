#include "crt_integer_math.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::core {

// NR2003.exe 0x006c69f0 (__allmul).
// Evidence: ev_99f8ba931c7b904273042b9ce3ea4cc02fe610d32ccadf49c0aba64bd076916e;
// ev_c7f54142c106da29a6c1e94940f5d743a13c949ab0332da7e24111106fde4453.
std::uint64_t __stdcall multiply_unsigned64_006c69f0(std::uint64_t left, std::uint64_t right) {
    const auto left_low = static_cast<std::uint32_t>(left);
    const auto left_high = static_cast<std::uint32_t>(left >> 32);
    const auto right_low = static_cast<std::uint32_t>(right);
    const auto right_high = static_cast<std::uint32_t>(right >> 32);
    std::uint64_t result;
    __asm {
        mov eax, left_low
        mul right_low
        mov dword ptr result, eax
        mov dword ptr [result + 4], edx
        mov eax, left_high
        mul right_low
        add dword ptr [result + 4], eax
        mov eax, left_low
        mul right_high
        add dword ptr [result + 4], eax
    }
    return result;
}

}
