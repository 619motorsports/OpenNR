#include "crt_x87.h"

#include <cstring>

namespace nr2003::core {

// NR2003.exe 0x006CFF08; see .local/core/x87-classifier-006cff08-evidence.txt.
// Its caller also uses the ZF result.
std::uint32_t __cdecl crt_x87_classify_006cff08(double value) {
    std::uint64_t bits{};
    std::memcpy(&bits, &value, sizeof(bits));

    const auto high = static_cast<std::uint32_t>(bits >> 32);
    const auto exponent = high & 0x7FF00000U;
    const auto result = exponent == 0x7FF00000U ? high : exponent;
    __asm {
        CMP exponent, 0x7FF00000
    }
    return result;
}

}
